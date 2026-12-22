"""Facts about the routines of MMXRUN.EXE, to help name them.

  python3 tools/analyze.py [EXE] routine ADDR     callers, callees, strings, globals of one routine
  python3 tools/analyze.py [EXE] strings PATTERN   routines that use a string matching PATTERN
  python3 tools/analyze.py [EXE] ail               the Miles AIL routines, named by their trace strings
  python3 tools/analyze.py [EXE] unnamed [N]       the unnamed routines most called, with a hint each
  python3 tools/analyze.py [EXE] dis ADDR...       the code of routines, with names and strings
  python3 tools/analyze.py [EXE] list FROM TO      the routines from one address to another, in order

A routine is taken to run from its start to the next routine's start.
"""
import bisect, os, re, sys
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import gen_asm as G

ROOT = G.ROOT


class Program:
    def __init__(self, exe):
        self.img = img = G.Image(exe)
        self.gen = gen = G.Gen(img)
        gen.trace()
        gen.sweep()
        gen.clean()
        self.starts = sorted(gen.funcs)
        self.symbols = G.load_symbols()
        self.calls = {}       # routine -> set of routines it calls
        self.callers = {}
        self.strs = {}        # routine -> [strings]
        self.globals = {}     # routine -> set of data addresses
        for va, ins in gen.ins.items():
            f = self.owner(va)
            if f is None:
                continue
            kind, tgt = G.branch(ins)
            if kind == 'call':
                self.calls.setdefault(f, set()).add(tgt)
                self.callers.setdefault(tgt, set()).add(f)
            for s in range(va, va + ins.size - 3):
                t = img.fix.get(s)
                if t is None or img.in_code(t):
                    continue
                st = self.string_at(t)
                if st:
                    self.strs.setdefault(f, []).append((t, st))
                else:
                    self.globals.setdefault(f, set()).add(t)

    def owner(self, va):
        i = bisect.bisect_right(self.starts, va) - 1
        return self.starts[i] if i >= 0 else None

    def end(self, f):
        i = bisect.bisect_right(self.starts, f)
        return self.starts[i] if i < len(self.starts) else self.img.code_base + self.img.code_len

    def string_at(self, va):
        img = self.img
        if not (img.data_base <= va < img.data_base + img.data_init):
            return None
        buf, b = img.buf_of(va)
        o = va - b
        e = buf.find(b'\0', o)
        s = bytes(buf[o:e if e >= 0 else o + 80])[:80]
        if len(s) >= 3 and all(32 <= c < 127 or c in (9, 10, 13) for c in s):
            return s.decode('latin-1')
        return None

    def pretty(self, ins):
        def sub(m):
            v = int(m.group(0), 16)
            if v in self.symbols:
                return self.symbols[v][0]
            st = self.string_at(v) if not self.img.in_code(v) else None
            if st:
                return '%s %r' % (m.group(0), st[:30])
            if v in self.gen.funcs:
                return 'sub_%06X' % v
            return m.group(0)
        return (ins.mnemonic + ' ' + re.sub(r'0x[0-9a-f]{5,}', sub, ins.op_str)).replace(' ptr ', ' ')

    def name(self, va):
        if va in self.symbols:
            return self.symbols[va][0]
        return 'sub_%06X' % va


def main():
    args = sys.argv[1:]
    exe = os.path.join(ROOT, 'gamefiles', 'MMXRUN.EXE')
    if args and args[0].upper().endswith('.EXE'):
        exe = args.pop(0)
    p = Program(exe)
    cmd = args[0] if args else 'unnamed'
    if cmd == 'routine':
        f = p.owner(int(args[1], 16))
        print('%s  %06X-%06X' % (p.name(f), f, p.end(f)))
        print('called by:', ', '.join(p.name(c) for c in sorted(p.callers.get(f, ()))))
        print('calls:    ', ', '.join(p.name(c) for c in sorted(p.calls.get(f, ()))))
        for t, s in p.strs.get(f, []):
            print('string %06X %r' % (t, s))
        print('globals:  ', ' '.join('%06X' % g for g in sorted(p.globals.get(f, ()))))
    elif cmd == 'strings':
        rx = re.compile(args[1], re.I)
        for f in p.starts:
            hits = [s for _, s in p.strs.get(f, []) if rx.search(s)]
            if hits:
                print('%06X %-24s %s' % (f, p.name(f), ' | '.join(hits[:6])))
    elif cmd == 'dis':
        for a in args[1:]:
            f = p.owner(int(a, 16))
            print('==== %s  %06X-%06X  callers %d' % (p.name(f), f, p.end(f), len(p.callers.get(f, ()))))
            va = f
            while va < p.end(f):
                ins = p.gen.ins.get(va)
                if ins is None:
                    va += 1
                    continue
                print('  %06X  %s' % (va, p.pretty(ins)))
                va += ins.size
    elif cmd == 'list':
        lo, hi = int(args[1], 16), int(args[2], 16)
        for f in p.starts:
            if lo <= f < hi:
                print('%06X %5d bytes %3d callers  %s' % (f, p.end(f) - f,
                                                       len(p.callers.get(f, ())), p.name(f)))
    elif cmd == 'ail':
        for f, n in sorted(ail_names(p).items()):
            print('%06X %s' % (f, n))
    elif cmd == 'unnamed':
        n = int(args[1]) if len(args) > 1 else 40
        rows = sorted((len(p.callers.get(f, ())), f) for f in p.starts if f not in p.symbols)
        for k, f in reversed(rows[-n:]):
            hint = ' | '.join(s for _, s in p.strs.get(f, [])[:3])
            print('%06X %3d callers  %4d bytes  %s' % (f, k, p.end(f) - f, hint))


def ail_names(p):
    """AIL API routines print their name in a trace: 'AIL_xxx(0x%X,...)'"""
    out = {}
    for f in p.starts:
        for _, s in p.strs.get(f, []):
            m = re.match(r'^(AIL_\w+)\(', s)
            if m:
                out.setdefault(f, m.group(1))
    return out


if __name__ == '__main__':
    main()
