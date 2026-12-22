"""Compile C with Watcom C/C++ 10.0a, the game's own compiler, and check it byte for byte.

  python3 tools/wmatch.py match/sound.c [match/ship.c ...] [-o "-3r -s -d1+"] [-v]

Each file is compiled with wcc386 in DOSBox. Every function in the object is then looked up by
name in decomp/symbols.txt (sub_XXXXXX and data_, byte_, word_, dword_XXXXXX names are their own address), and its bytes are compared
with the game's: the object's relocations are resolved first, to the addresses symbols.txt gives
the names they refer to. -v prints both listings of a function that differs.

Needs DOSBox (apt install dosbox) and Watcom 10.0a, from your own copy: the folder that holds
BINB, BIN and H (on the 10.0a CD it is WATCOM). Say where it is with WATCOM_DIR, or put it at
watcom/ in the repo (it is not committed). The DOS-hosted compiler (BINB\\WCC386.EXE) is used,
under DOS/4GW from BIN.

How the game was compiled, as far as the matches show: wcc386 -3r -s -d1+ (register calling by
default, no stack checks, line numbers with stack frames), the game's own routines declared
__syscall (arguments on the stack, the caller pops them, ebx/esi/edi kept) and the Miles sound
library's AIL_ routines __cdecl (they may change ebx). See match/mmx.h.
"""
import argparse, os, re, shutil, struct, subprocess, sys, tempfile
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
from gen_asm import Image, load_symbols, ROOT

OPTS = '-3r -s -d1+'
EXE = os.path.join(ROOT, 'gamefiles', 'MMXRUN.EXE')


def watcom_dir():
    for d in (os.environ.get('WATCOM_DIR'), os.path.join(ROOT, 'watcom')):
        if d and os.path.isfile(os.path.join(d, 'BINB', 'WCC386.EXE')):
            return d
    raise SystemExit('Watcom 10.0a not found: set WATCOM_DIR to the folder with BINB, BIN and H')


def compile_c(src, opts):
    """src -> the .OBJ's bytes, and the compiler's messages"""
    if not shutil.which('dosbox'):
        raise SystemExit('needs DOSBox: apt install dosbox')
    work = tempfile.mkdtemp(prefix='wmatch')
    try:
        shutil.copy(src, os.path.join(work, 'SRC.C'))
        conf = os.path.join(work, 'dosbox.conf')
        with open(conf, 'w') as f:
            f.write('[cpu]\ncore=dynamic\ncycles=max\n[dosbox]\nmemsize=64\n[mixer]\nnosound=true\n'
                    '[speaker]\npcspeaker=false\n[autoexec]\n'
                    'mount w "%s"\nmount c "%s"\nmount d "%s"\nc:\n'
                    'set WATCOM=W:\\\nset PATH=W:\\BINB;W:\\BIN;Z:\\\nset INCLUDE=D:\\;W:\\H\n'
                    'wcc386 %s -zq -i=D:\\ SRC.C -fo=SRC.OBJ > OUT.TXT\nexit\n'
                    % (watcom_dir(), work, os.path.dirname(os.path.abspath(src)), opts))
        env = dict(os.environ, SDL_VIDEODRIVER='dummy', SDL_AUDIODRIVER='dummy')
        subprocess.run(['timeout', '300', 'dosbox', '-conf', conf, '-noconsole'], env=env,
                       stdout=subprocess.DEVNULL, stderr=subprocess.DEVNULL)
        out = os.path.join(work, 'OUT.TXT')
        msgs = open(out, encoding='latin-1').read() if os.path.exists(out) else ''
        obj = os.path.join(work, 'SRC.OBJ')
        if not os.path.exists(obj):
            raise SystemExit('%s did not compile:\n%s' % (src, msgs))
        return open(obj, 'rb').read(), msgs
    finally:
        shutil.rmtree(work, ignore_errors=True)


def index(b, i):
    if b[i] & 0x80:
        return ((b[i] & 0x7F) << 8) | b[i + 1], i + 2
    return b[i], i + 1


def name(b, i):
    n = b[i]
    return b[i + 1:i + 1 + n].decode('latin-1'), i + 1 + n


class Omf:
    """The parts of a Watcom OMF object needed here: segments, publics, externals, data and
    relocations (fixups)."""

    def __init__(self, data):
        self.lnames, self.segs, self.exts, self.pubs = [None], [None], [None], []
        self.data = {}                  # segment index -> bytearray
        self.fixups = []                # (seg, offset, self-relative, kind, index, disp)
        threads = {}
        last = None                     # (seg, offset) of the last LEDATA
        i = 0
        while i < len(data):
            typ = data[i]
            ln = struct.unpack_from('<H', data, i + 1)[0]
            rec = data[i + 3:i + 3 + ln - 1]
            i += 3 + ln
            big = typ & 1
            if typ == 0x96:                                       # LNAMES
                j = 0
                while j < len(rec):
                    s, j = name(rec, j)
                    self.lnames.append(s)
            elif typ in (0x98, 0x99):                             # SEGDEF
                j = 1 + (4 if big else 2)
                nm, j = index(rec, j)
                self.segs.append(self.lnames[nm])
            elif typ in (0x8C, 0xB4):                             # EXTDEF, LEXTDEF
                j = 0
                while j < len(rec):
                    s, j = name(rec, j)
                    _, j = index(rec, j)
                    self.exts.append(s)
            elif typ in (0x90, 0x91, 0xB6, 0xB7):                 # PUBDEF, LPUBDEF
                _, j = index(rec, 0)
                seg, j = index(rec, j)
                if seg == 0:
                    j += 2
                while j < len(rec):
                    s, j = name(rec, j)
                    off = struct.unpack_from('<I' if big else '<H', rec, j)[0]
                    j += 4 if big else 2
                    _, j = index(rec, j)
                    self.pubs.append((s, seg, off))
            elif typ in (0xA0, 0xA1):                             # LEDATA
                seg, j = index(rec, 0)
                off = struct.unpack_from('<I' if big else '<H', rec, j)[0]
                j += 4 if big else 2
                buf = self.data.setdefault(seg, bytearray())
                body = rec[j:]
                if len(buf) < off + len(body):
                    buf.extend(b'\0' * (off + len(body) - len(buf)))
                buf[off:off + len(body)] = body
                last = (seg, off)
            elif typ in (0x9C, 0x9D):                             # FIXUPP
                j = 0
                while j < len(rec):
                    b0 = rec[j]
                    if not b0 & 0x80:                             # a THREAD
                        method = (b0 >> 2) & 7
                        j += 1
                        idx = None
                        if method < 4:
                            idx, j = index(rec, j)
                        threads[('F' if b0 & 0x40 else 'T', b0 & 3)] = (method, idx)
                        continue
                    locat = (b0 << 8) | rec[j + 1]
                    j += 2
                    rel = not (locat & 0x4000)
                    kind = (locat >> 10) & 0xF
                    at = locat & 0x3FF
                    fd = rec[j]
                    j += 1
                    if fd & 0x80:
                        pass                                      # frame from a thread
                    elif (fd >> 4) & 7 < 4:
                        _, j = index(rec, j)
                    if fd & 0x08:
                        tm, ti = threads[('T', fd & 3)]
                        tm &= 3
                    else:
                        tm = fd & 3
                        ti, j = index(rec, j)
                    disp = 0
                    if not fd & 0x04:
                        disp = struct.unpack_from('<I' if big else '<H', rec, j)[0]
                        j += 4 if big else 2
                    self.fixups.append((last[0], last[1] + at, rel, kind, tm, ti, disp))


def check(path, opts, syms, img, verbose):
    obj, msgs = compile_c(path, opts)
    for line in msgs.splitlines():
        if line.strip():
            print('  ' + line)
    o = Omf(obj)
    by_name = {}
    for va, (n, _) in syms.items():
        by_name.setdefault(n, va)

    def address(n):
        for s in (n, n.lstrip('_'), n.rstrip('_')):
            if s in by_name:
                return by_name[s]
            m = re.match(r'^(?:sub|data|byte|word|dword)_([0-9A-Fa-f]{6})$', s)
            if m:
                return int(m.group(1), 16)
        return None
    # where each segment of the object is in the game: from a public in it that has a name
    base = {}
    for n, seg, off in o.pubs:
        va = address(n)
        if va is not None and seg not in base:
            base[seg] = va - off
    funcs = sorted((off, n) for n, seg, off in o.pubs if o.segs[seg] == '_TEXT')
    text = next(s for s, n in enumerate(o.segs) if n == '_TEXT')
    code = bytearray(o.data.get(text, b''))
    unknown = set()
    wild = set()
    for seg, off, rel, kind, tm, ti, disp in o.fixups:
        if seg != text:
            continue
        if tm == 2:                                               # an external, by name
            n = o.exts[ti]
            tgt = address(n)
        elif tm == 0:                                             # a segment of this object
            n = o.segs[ti]
            tgt = base.get(ti)
        else:
            n, tgt = 'group %d' % ti, None
        size = 4 if kind in (9, 13) else 2 if kind in (1, 5) else 1 if kind == 0 else None
        if tgt is None or size is None:
            unknown.add(n)
            wild.update(range(off, off + (size or 4)))
            continue
        addend = int.from_bytes(code[off:off + size], 'little')
        v = tgt + disp + addend
        if rel:
            v -= base[text] + off + size
        code[off:off + size] = (v & ((1 << 8 * size) - 1)).to_bytes(size, 'little')
    ok = True
    for k, (off, n) in enumerate(funcs):
        end = funcs[k + 1][0] if k + 1 < len(funcs) else len(code)
        mine = code[off:end]
        va = base[text] + off
        theirs = img.code[va - img.code_base:va - img.code_base + len(mine)]
        diff = [j for j in range(len(mine)) if mine[j] != theirs[j] and off + j not in wild]
        where = address(n)
        if where != va:
            print('  %-24s at %06X here, symbols.txt has %s' % (
                n, va, '%06X' % where if where else 'no such name'))
            ok = False
        elif diff:
            print('  %-24s %06X  %d bytes: DIFFERS at +%#x' % (n, va, len(mine), diff[0]))
            ok = False
            if verbose:
                from capstone import Cs, CS_ARCH_X86, CS_MODE_32
                md = Cs(CS_ARCH_X86, CS_MODE_32)
                for title, b in (('compiled', mine), ('original', theirs)):
                    print('    ' + title)
                    for ins in md.disasm(bytes(b), va):
                        print('      %06X  %-24s %s %s' % (ins.address, ins.bytes.hex(' '),
                                                       ins.mnemonic, ins.op_str))
        else:
            print('  %-24s %06X  %d bytes  match%s' % (
                n, va, len(mine), ' (%d relocation bytes unchecked)' % len(
                    [j for j in wild if off <= j < end]) if any(off <= j < end for j in wild)
                else ''))
    if unknown:
        print('  names not in symbols.txt (their relocations unchecked): ' +
              ', '.join(sorted(unknown)))
    return ok


def main():
    ap = argparse.ArgumentParser(description=__doc__.split('\n')[0])
    ap.add_argument('files', nargs='+')
    ap.add_argument('-o', default=OPTS, help='wcc386 options (default %s)' % OPTS)
    ap.add_argument('--exe', default=EXE)
    ap.add_argument('-v', action='store_true', help='print both listings when a function differs')
    a = ap.parse_args()
    img, syms = Image(a.exe), load_symbols()
    ok = True
    for f in a.files:
        print(f)
        ok &= check(f, a.o, syms, img, a.v)
    sys.exit(0 if ok else 1)


if __name__ == '__main__':
    main()
