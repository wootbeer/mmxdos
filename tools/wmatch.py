"""Compile C with Watcom C/C++ 10.0a, the game's own compiler, and check it byte for byte.

  python3 tools/wmatch.py match/sound.c [match/ship.c ...] [-o "-3s -s -olsa"] [-v]

Each file is compiled with wcc386: on Windows, or with Wine, Watcom's own Windows build of it
(BINNT), else the DOS one in DOSBox; both give the same code. Every function in the object is then looked up by
name in decomp/symbols.txt (sub_XXXXXX and data_, byte_, word_, dword_XXXXXX names are their own address), and its bytes are compared
with the game's: the object's relocations are resolved first, to the addresses symbols.txt gives
the names they refer to. -v prints both listings of a function that differs.

Needs Watcom 10.0a, from your own copy: the folder that holds BINNT, BINB, BIN and H (on the
10.0a CD it is WATCOM). Say where it is with WATCOM_DIR, or put it at watcom/ in the repo (it is
not committed). Away from Windows it also needs Wine with 32-bit support (much the faster) or
DOSBox (apt install dosbox).

How the game was compiled, as far as the matches show: wcc386 -3s -s -olsa (stack calling, no
stack checks, loop optimization, for size, relaxed aliasing: the size option is what gives the stack
frames, ebp being the shorter way to the arguments, and enter). No instruction scheduling (-or),
no -oe and no debug information (-d1+ turns the loop optimization off). Whether -oi and -om were
on isn't settled: no matching routine so far compiles differently with them. The Miles sound library's
AIL_ routines are __cdecl (they may change ebx). See match/mmx.h.
"""
import argparse, os, re, shutil, struct, subprocess, sys, tempfile
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
from gen_asm import Image, load_aliases, load_symbols, ROOT

OPTS = '-3s -s -olsa'
EXE = os.path.join(ROOT, 'gamefiles', 'MMXRUN.EXE')


def watcom_dir():
    for d in (os.environ.get('WATCOM_DIR'), os.path.join(ROOT, 'watcom')):
        if d and os.path.isfile(os.path.join(d, 'BINB', 'WCC386.EXE')):
            return d
    raise SystemExit('Watcom 10.0a not found: set WATCOM_DIR to the folder with BINB, BIN and H')


def compile_nt(exe, src, opts):
    """compile_c with Watcom's Windows compiler (BINNT), run as it is or by Wine: the same code
    as the DOS one's, some ten times as fast"""
    win = os.name == 'nt'

    def path(p):
        p = os.path.abspath(p)
        return p if win else 'Z:' + p.replace('/', '\\')
    work = tempfile.mkdtemp(prefix='wmatch')
    try:
        shutil.copy(src, os.path.join(work, 'SRC.C'))
        keep = os.environ if win else ('PATH', 'HOME', 'WINEPREFIX')
        env = {k: os.environ[k] for k in keep if k in os.environ}
        env.update(WATCOM=path(watcom_dir()),
                   INCLUDE=path(os.path.dirname(os.path.abspath(src))) + ';' +
                   path(os.path.join(ROOT, 'match')) + ';' +
                   path(os.path.join(watcom_dir(), 'H')))
        r = subprocess.run(([] if win else ['wine']) + [exe] + opts.split() +
                           ['-zq', 'SRC.C', '-fo=SRC.OBJ'], env=env, cwd=work, timeout=300,
                           stdin=subprocess.DEVNULL, stdout=subprocess.PIPE,
                           stderr=subprocess.STDOUT if win else subprocess.DEVNULL)
        msgs = r.stdout.decode('latin-1')
        obj = os.path.join(work, 'SRC.OBJ')
        if not os.path.exists(obj):
            raise SystemExit('%s did not compile:\n%s' % (src, msgs))
        with open(obj, 'rb') as f:
            return f.read(), msgs
    finally:
        shutil.rmtree(work, ignore_errors=True)


def compile_c(src, opts):
    """src -> the .OBJ's bytes, and the compiler's messages"""
    if os.name == 'nt' or shutil.which('wine'):
        nt = os.path.join(watcom_dir(), 'BINNT', 'WCC386.EXE')
        if os.path.isfile(nt):
            return compile_nt(nt, src, opts)
    if not shutil.which('dosbox'):
        raise SystemExit('needs DOSBox: apt install dosbox')
    work = tempfile.mkdtemp(prefix='wmatch')
    try:
        shutil.copy(src, os.path.join(work, 'SRC.C'))
        for h in ('mmx.h', 'names.h'):                              # for the files in its folders
            if os.path.exists(os.path.join(ROOT, 'match', h)):
                shutil.copy(os.path.join(ROOT, 'match', h), work)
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
    by_name.update(load_aliases())

    def address(n):
        for s in (n, n.lstrip('_'), n.rstrip('_'), n + '_'):
            if s in by_name:
                return by_name[s]
            m = re.match(r'^(?:sub|data|byte|word|dword)_([0-9A-Fa-f]{6})$', s)
            if m:
                return int(m.group(1), 16)
        return None
    text = next(s for s, n in enumerate(o.segs) if n == '_TEXT')
    code = bytearray(o.data.get(text, b''))
    # each routine goes where symbols.txt has it, so a file can hold some of the routines of a
    # source file; the other segments go where a public in them with a name puts them
    funcs = sorted((off, n, address(n)) for n, seg, off in o.pubs if seg == text)
    base = {}
    for n, seg, off in o.pubs:
        va = address(n)
        if va is not None and seg != text and seg not in base:
            base[seg] = va - off

    def text_va(x):
        at = [f for f in funcs if f[0] <= x]
        if not at or at[-1][2] is None:
            return None
        return at[-1][2] + x - at[-1][0]
    spread = len({va - off for off, _, va in funcs if va is not None}) > 1
    unknown = set()
    wild = set()
    placed = []
    fixed = set()                   # where there is a relocation
    for seg, off, rel, kind, tm, ti, disp in o.fixups:
        if seg != text:
            continue
        fixed.add(off)
        size = 4 if kind in (9, 13) else 2 if kind in (1, 5) else 1 if kind == 0 else None
        addend = int.from_bytes(code[off:off + (size or 4)], 'little')
        site = text_va(off)
        if tm == 2:                                               # an external, by name
            n = o.exts[ti]
            tgt = address(n)
            tgt = None if tgt is None else tgt + disp + addend
        elif tm == 0 and ti == text:                              # a routine of this file
            n = 'a routine of this file'
            tgt = text_va(disp + addend)
        elif tm == 0:                                             # another segment of it
            n = o.segs[ti]
            if ti not in base and not rel and size == 4 and site is not None:
                # no name in it (strings, say): placed by the game's own reference to it here
                base[ti] = img.u32(site) - disp - addend
                placed.append(ti)
            tgt = None if ti not in base else base[ti] + disp + addend
        else:
            n, tgt = 'group %d' % ti, None
        if tgt is None or size is None or site is None:
            unknown.add(n)
            wild.update(range(off, off + (size or 4)))
            continue
        v = tgt - (site + size) if rel else tgt
        code[off:off + size] = (v & ((1 << 8 * size) - 1)).to_bytes(size, 'little')
    # a jump from one routine into another (shared endings), and some calls within the file, have no
    # relocation: point them where that place is in the game
    from capstone import Cs, CS_ARCH_X86, CS_MODE_32
    if len(funcs) > 1:
        for k, (off, n, va) in enumerate(funcs):
            end = funcs[k + 1][0] if k + 1 < len(funcs) else len(code)
            for i in Cs(CS_ARCH_X86, CS_MODE_32).disasm(bytes(code[off:end]), off):
                if not (i.mnemonic[0] == 'j' or i.mnemonic == 'call') or \
                        not i.op_str.startswith('0x') or i.address + i.size - 4 in fixed:
                    continue
                to = int(i.op_str, 16)
                at = i.address + i.size
                if off <= to < end or not 0 <= to < len(code) or None in (va, text_va(to)):
                    continue
                size = 1 if i.size == 2 else 4
                v = text_va(to) - text_va(i.address) - i.size
                if size == 4 or -128 <= v < 128:
                    code[at - size:at] = (v & ((1 << 8 * size) - 1)).to_bytes(size, 'little')
    ok = True
    # a switch's jump table comes before its routine: it's the next one's, not the end of this one
    table = {off for seg, off, rel, kind, tm, ti, disp in o.fixups
             if seg == text and not rel and kind in (9, 13) and tm == 0 and ti == text}
    parts = []
    for k, (off, n, va) in enumerate(funcs):
        end = funcs[k + 1][0] if k + 1 < len(funcs) else len(code)
        at = end
        while at - 4 in table and at - 4 > off:
            at -= 4
        parts.append((off, at, n, va))
        if at < end and k + 1 < len(funcs) and funcs[k + 1][2] is not None:
            parts.append((at, end, '(its table)', funcs[k + 1][2] - (end - at)))
    for off, end, n, va in parts:
        mine = code[off:end]
        if va is None:
            print('  %-24s not in symbols.txt' % n)
            ok = False
            continue
        theirs = img.code[va - img.code_base:va - img.code_base + len(mine)]
        diff = [j for j in range(len(mine)) if mine[j] != theirs[j] and off + j not in wild]
        if diff:
            print('  %-24s %06X  %d bytes: DIFFERS at +%#x' % (n, va, len(mine), diff[0]))
            ok = False
            if verbose:
                md = Cs(CS_ARCH_X86, CS_MODE_32)
                cols = [['%06X %s %s' % (i.address, i.mnemonic, i.op_str)
                         for i in md.disasm(bytes(b), va)] for b in (mine, theirs)]
                print('    %-50s %s' % ('compiled', 'original'))
                for k in range(max(map(len, cols))):
                    a, b = (c[k] if k < len(c) else '' for c in cols)
                    print('    %-50s %s %s' % (a[:50], '  ' if a == b else '<>', b))
        elif n != '(its table)' or verbose:
            print('  %-24s %06X  %d bytes  match%s' % (
                n, va, len(mine), ' (%d relocation bytes unchecked)' % len(
                    [j for j in wild if off <= j < end]) if any(off <= j < end for j in wild)
                else ''))
    for seg in placed:                  # its bytes (strings, say) as the game's
        data = o.data.get(seg, b'')
        try:
            theirs = bytes(img.data[base[seg] - img.data_base:base[seg] - img.data_base + len(data)])
        except Exception:
            theirs = b''
        same = theirs == bytes(data)
        print('  %-24s %06X  %d bytes  %s' % ('(%s)' % o.segs[seg], base[seg], len(data),
                                          'match' if same else 'DIFFERS'))
        ok &= same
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
