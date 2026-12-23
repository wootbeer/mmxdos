"""Build MMXRUN.EXE from decomp/MMXRUN.ASM and check it against the original.

  python3 tools/build.py [--exe gamefiles/MMXRUN.EXE]

The assembly is not in the repo: it is the game's own code. When decomp/MMXRUN.ASM is missing it
is made first from your copy of the game with tools/gen_asm.py (needs: pip install capstone).
Needs Python 3 and NASM 2.15 or newer.

How the EXE is put together:
  - the two objects come from the assembly. It is assembled three times, the second time with
    the code moved and the third with the data moved: every dword that moves with an object is
    a fixup to it. That set must be the same as the original's.
  - the DOS/4GW extender stub and the LE header and tables come from your EXE (the extender is
    Rational Systems' code, the tables are the linker's). The fixup records are written again
    from the assembly's fixups, in the order your EXE has them.
Output: build/MMXRUN.EXE, and its SHA-1 is compared with the original's.
"""
import hashlib, os, struct, subprocess, sys
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
from le import LE

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
SHA1 = 'f416de3dce75c5e42ff5356a80ee0698ce6e35b7'
SHIFT_CODE, SHIFT_DATA = 0x01000000, 0x02000000


def nasm(src, out, defs=()):
    cmd = ['nasm', '-f', 'bin', '-w-all', '-o', out] + ['-D%s=%#x' % d for d in defs] + [src]
    r = subprocess.run(cmd, capture_output=True, text=True)
    if r.returncode:
        sys.stderr.write(r.stderr[:4000])
        raise SystemExit('nasm failed on %s' % src)
    return open(out, 'rb').read()


def orig_records(le):
    """The original fixup records: per page, a list of (offset in page, target obj, target off)."""
    d, L = le.d, le.le
    pages = []
    for p in range(1, le.pagecount + 1):
        a = struct.unpack_from('<I', d, L + le.fixpage + (p - 1) * 4)[0]
        b = struct.unpack_from('<I', d, L + le.fixpage + p * 4)[0]
        q, end, recs = L + le.fixrec + a, L + le.fixrec + b, []
        while q < end:
            src, flg = d[q], d[q + 1]
            if src != 7 or flg & ~0x50:
                raise SystemExit('fixup record kind %02x %02x not handled' % (src, flg))
            off = struct.unpack_from('<h', d, q + 2)[0]
            q += 4
            if flg & 0x40:
                tobj = struct.unpack_from('<H', d, q)[0]; q += 2
            else:
                tobj = d[q]; q += 1
            if flg & 0x10:
                toff = struct.unpack_from('<I', d, q)[0]; q += 4
            else:
                toff = struct.unpack_from('<H', d, q)[0]; q += 2
            recs.append((off, tobj, toff))
        pages.append(recs)
    return pages


def encode(off, tobj, toff):
    flg = 0x10 if toff > 0xFFFF else 0
    if tobj > 0xFF:
        flg |= 0x40
    r = struct.pack('<BBh', 7, flg, off)
    r += struct.pack('<H', tobj) if flg & 0x40 else bytes([tobj])
    r += struct.pack('<I', toff) if flg & 0x10 else struct.pack('<H', toff)
    return r


def main():
    args = sys.argv[1:]
    exe = os.path.join(ROOT, 'gamefiles', 'MMXRUN.EXE')
    if '--exe' in args:
        exe = args[args.index('--exe') + 1]
    asm = os.path.join(ROOT, 'decomp', 'MMXRUN.ASM')
    path = os.path.join(ROOT, 'build', 'MMXRUN.EXE')
    if os.path.exists(path):        # so that a build that fails leaves no old one to be taken for it
        os.remove(path)
    if not os.path.exists(asm):
        print('decomp/MMXRUN.ASM is missing: making it from', exe)
        subprocess.check_call([sys.executable, os.path.join(ROOT, 'tools', 'gen_asm.py'), exe, '-o', asm])
    le = LE(exe)
    o1, o2 = le.objects
    cbase, dbase = o1['base'], o2['base']
    cspan = o1['pages'] * le.pagesize
    dstored = (o2['pages'] - 1) * le.pagesize + le.lastpage
    out = os.path.join(ROOT, 'build')
    os.makedirs(out, exist_ok=True)
    tmp = os.path.join(out, 'obj')
    os.makedirs(tmp, exist_ok=True)
    a = nasm(asm, os.path.join(tmp, 'a.bin'))
    b = nasm(asm, os.path.join(tmp, 'b.bin'), [('CODE_BASE', cbase + SHIFT_CODE)])
    c = nasm(asm, os.path.join(tmp, 'c.bin'), [('DATA_BASE', dbase + SHIFT_DATA)])
    if not (len(a) == len(b) == len(c)) or len(a) < cspan + dstored:
        raise SystemExit('the objects are not the size of the original: code %#x, data %#x, assembled %#x'
                         % (cspan, dstored, len(a)))
    # the fixups: (object, offset) -> (target object, target offset)
    fix = {}
    img = bytearray(a)
    for i in range(len(a) - 3):
        va, vb, vc = (struct.unpack_from('<I', x, i)[0] for x in (a, b, c))
        if vb - va == SHIFT_CODE and vc == va:
            tobj, toff = 1, va - cbase
        elif vc - va == SHIFT_DATA and vb == va:
            tobj, toff = 2, va - dbase
        else:
            continue
        obj, off = (1, i) if i < cspan else (2, i - cspan)
        fix[(obj, off)] = (tobj, toff)
        struct.pack_into('<I', img, i, toff)     # the file holds the offset; the loader adds the base
    code, data = bytes(img[:cspan]), bytes(img[cspan:cspan + dstored])
    want = {(o, off): (to, toff) for o, off, _, to, toff in le.fixups()}
    if fix != want:
        miss = sorted(set(want) - set(fix))[:5]
        extra = sorted(set(fix) - set(want))[:5]
        raise SystemExit('the fixups differ from the original: missing %s, extra %s' % (miss, extra))
    # the fixup records, in the original's order
    pages = orig_records(le)
    recs, table = bytearray(), [0]
    for p, page in enumerate(pages):
        obj = 1 if p < o1['pages'] else 2
        pbase = (p - (0 if obj == 1 else o1['pages'])) * le.pagesize
        for off, tobj, toff in page:
            got = fix.get((obj, pbase + off))
            if got != (tobj, toff):
                raise SystemExit('fixup at object %d %#x: assembly says %s' % (obj, pbase + off, got))
            recs += encode(off, tobj, toff)
        table.append(len(recs))
    L = le.le
    exe_bytes = bytearray(le.d[:le.datapages])
    struct.pack_into('<%dI' % len(table), exe_bytes, L + le.fixpage, *table)
    exe_bytes[L + le.fixrec:L + le.fixrec + len(recs)] = recs
    exe_bytes += code[:cspan] + data
    open(path, 'wb').write(exe_bytes)
    sha = hashlib.sha1(exe_bytes).hexdigest()
    print('build/MMXRUN.EXE  %d bytes  sha1 %s  %s' % (len(exe_bytes), sha,
          'matches the original' if sha == SHA1 else 'DIFFERS from the original (%s)' % SHA1))
    print('%d fixups, code %#x bytes, data %#x bytes (+%#x bss)' % (len(fix), o1['vsize'], dstored,
                                                                     o2['vsize'] - dstored))
    if sha != SHA1:
        sys.exit(1)


if __name__ == '__main__':
    main()
