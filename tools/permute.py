"""Search for the way of writing a routine that compiles to the original.

  python3 tools/permute.py match/weapons.c sting_update [-t 120] [-j 4] [-o best.c]

For a routine of match/ that has the right instructions but some registers or stack slots the
other way round. Which of two equal registers Watcom picks depends on things that don't change
the meaning: the order and the types (int or long) of the locals, which counter a loop uses, the
order of two statements. This makes such edits at random, compiles each in the routine's real
place in the file (what comes before it matters too), and keeps those that bring it no further
from the game's code. The best is written to -o whenever it improves; 0 is a match.

An edit may change what the routine does (two statements exchanged, a counter that is still
needed): only a match shows that it doesn't. Tidy what it finds by hand, then check it with
tools/wmatch.py. Needs what wmatch.py needs; with DOSBox it is too slow to be of use.
"""
import argparse, contextlib, difflib, io, os, random, re, shutil, tempfile, time
from concurrent.futures import ThreadPoolExecutor
import sys
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import wmatch
from gen_asm import Image, load_symbols

PLACE = r'-?[\w.]+(?:\[[^\[\]]*\])?(?:\.\w+)*'
COUNTER = ('int ', 'long ', 'unsigned ')


def split(text, name):
    """the file before the routine, the routine, the rest"""
    m = re.search(r'\n[a-z][\w *]*\b%s\([^;{}]*\)\n\{' % name, text)
    if not m:
        raise SystemExit('no routine %s there' % name)
    a = m.start() + 1
    b = text.index('\n}\n', a) + 3
    return text[:a], text[a:b], text[b:]


def locals_of(f):
    """the routine's first block of plain declarations, and what it declares, one by one"""
    m = re.search(r'\{\n((?:    [a-z][^=(){}]*;[^\n]*\n)+)', f)
    if not m:
        return '', []
    out = []
    for line in m.group(1).splitlines():
        line = re.sub(r'/\*.*?\*/', '', line).strip().rstrip(';')
        t = re.match(r'((?:unsigned |signed |struct \w+|union \w+|char|short|int|long)+)\s*(.*)$', line)
        if not t:
            return '', []
        out += ['%s %s' % (t.group(1).strip(), v) for v in re.split(r',\s*', t.group(2))]
    return m.group(1), out


def declare(f, block, names):
    return f.replace(block, ''.join('    %s;\n' % x for x in names), 1)


def edit(f):
    block, names = locals_of(f)
    body = f.index(block) + len(block)
    counters = [x.split()[-1] for x in names
                if x.startswith(COUNTER) and not re.search(r'[*\[]|char|short', x)]

    def pick(rx):
        m = [x for x in re.finditer(rx, f) if x.start() >= body]
        return random.choice(m) if m else None
    kind = random.choice('ooootttttlllllssax')
    if kind == 'o' and len(names) > 1:                  # two declarations exchanged
        a, b = random.sample(range(len(names)), 2)
        names[a], names[b] = names[b], names[a]
        return declare(f, block, names)
    if kind == 't':                                     # a local of another type
        to = {'int': ['long'] * 4 + ['unsigned', 'short'], 'long': ['int', 'int', 'unsigned', 'short'],
              'unsigned': ['int', 'long'], 'short': ['int', 'long', 'unsigned short'],
              'unsigned short': ['short'], 'char': ['unsigned char'], 'unsigned char': ['char']}
        i = [i for i, x in enumerate(names) if x.rsplit(' ', 1)[0] in to and '[' not in x and '*' not in x]
        if i:
            i = random.choice(i)
            t, v = names[i].rsplit(' ', 1)
            names[i] = random.choice(to[t]) + ' ' + v
            return declare(f, block, names)
    if kind == 'l':                                     # a loop with another counter, or its own
        m = pick(r'(?m)^( *)(?:\} else )?for \((\w+) = ')
        if not m:
            return None
        end = f.index('\n', m.start()) + 1
        while True:                                     # to the end of the loop, by its indent
            line = f[end:f.index('\n', end)]
            deep = len(line) - len(line.lstrip())
            if line.strip() and deep <= len(m.group(1)) and line.strip() != '}':
                break
            end += len(line) + 1
            if line.strip() == '}' and deep <= len(m.group(1)):
                break
        others = [x for x in counters if x != m.group(2)]
        new = next((x for x in ('i_', 'j_', 'k_', 'm_') if x not in f), None)
        if new and (random.random() < .35 or not others):
            names.append(random.choice(['int', 'long', 'long']) + ' ' + new)
        elif others:
            new = random.choice(others)
        else:
            return None
        return declare(f[:m.start()] + re.sub(r'(?<![.\w>])%s\b' % m.group(2), new, f[m.start():end]) +
                       f[end:], block, names)
    if kind == 's':                                     # two statements exchanged
        no = r'(?!return|break|continue|else|case|goto|if|for|do|while)'
        m = pick(r'(?m)^( +)%s([^\n;{}]*;)\n\1%s([^\n;{}]*;)\n' % (no, no))
        return m and '%s%s%s\n%s%s\n%s' % (f[:m.start()], m[1], m[3], m[1], m[2], f[m.end():])
    if kind == 'a':                                     # x++ as x += 1
        m = pick(r'(?m)^( +)(%s)(\+\+|--);' % PLACE)
        return m and '%s%s%s %s= 1;%s' % (f[:m.start()], m[1], m[2], m[3][0], f[m.end():])
    if kind == 'x':                                     # a test of some bits, in other words
        m = pick(r'AS_INT\(([\w.]+)\) & (0x\w+|\d+)')
        if m:
            w = m[1] + ('.all' if m[1].endswith('flags') else '')
            how = random.choice(['(unsigned short)(%s & %s)', '(unsigned short)((int)%s & %s)', '(short)(%s & %s)'])
            return f[:m.start()] + how % (w, m[2]) + f[m.end():]
    return None


class Scorer:
    def __init__(self, path, name, before, after, jobs):
        self.name, self.before, self.after = name, before, after
        self.img, self.syms = Image(wmatch.EXE), load_symbols()
        self.dir = tempfile.mkdtemp(prefix='permute')
        for h in ('mmx.h', 'names.h'):
            shutil.copy(os.path.join(os.path.dirname(os.path.abspath(path)), h), self.dir)
        self.pool = ThreadPoolExecutor(jobs)
        self.compile = wmatch.compile_c

    def build(self, job):
        n, f = job
        src = os.path.join(self.dir, 's%d.c' % n)
        with open(src, 'w') as out:
            out.write(self.before + f + self.after)
        try:
            return self.compile(src, wmatch.OPTS)
        except (SystemExit, Exception):
            return None                                 # it doesn't compile

    def __call__(self, fs):
        return [self.rate(r) if r else 9999 for r in self.pool.map(self.build, enumerate(fs))]

    def rate(self, built):
        wmatch.compile_c = lambda *_: (built[0], '')
        text = io.StringIO()
        with contextlib.redirect_stdout(text):
            wmatch.check('', wmatch.OPTS, self.syms, self.img, True)
        ours, game, here = [], [], None
        for line in text.getvalue().splitlines():
            m = re.match(r'  (\w+) +[0-9A-F]{6} ', line)
            if m:
                if here:
                    break
                here = m.group(1) == self.name and line
            elif here and '<>' in line:
                for side, l in zip(line.split('<>'), (ours, game)):
                    side = re.sub(r'^\s*[0-9A-F]{6} ', '', side).strip()
                    l.append(re.sub(r'^(j\w+|call) 0x\w+', r'\1', side))    # (as far as it goes)
        if not here:
            return 9999
        if 'DIFFERS' not in here:
            return 0

        def lines(a, b):
            return sum(1 for x in difflib.unified_diff(a, b, n=0, lineterm='')
                       if x[0] in '+-' and x[1:].strip('+- '))
        slots = [[re.sub(r'ebp [-+] 0x\w+', 'slot', x) for x in l] for l in (ours, game)]
        # stack slots count least; what is left when nothing does is an address in a neighbour that
        # hasn't its size yet
        return round(lines(*slots) + lines(ours, game) / 10, 2)


def main():
    ap = argparse.ArgumentParser(description=__doc__.split('\n')[0])
    ap.add_argument('file')
    ap.add_argument('routine')
    ap.add_argument('-t', type=float, default=120, help='seconds (default 120)')
    ap.add_argument('-j', type=int, default=os.cpu_count() or 1, help='compilers at a time')
    ap.add_argument('-o', help='where the best goes (default ROUTINE.best.c in build/)')
    ap.add_argument('--seed', type=int)
    a = ap.parse_args()
    random.seed(a.seed)
    out = a.o or os.path.join(wmatch.ROOT, 'build', a.routine + '.best.c')
    before, now, after = split(open(a.file).read(), a.routine)
    score = Scorer(a.file, a.routine, before, after, a.j)
    try:
        at = best = score([now])[0]
        print('%s: %s to begin with' % (a.routine, best))
        first, seen, tries, stuck, start = now, {now}, 0, 0, time.time()
        top = first
        while best and time.time() - start < a.t:
            batch = []
            for _ in range(4000):
                f = now
                for _ in range(random.choice([1, 1, 1, 2, 2, 3])):
                    f = edit(f) or f
                if f not in seen:
                    seen.add(f)
                    batch.append(f)
                if len(batch) == 4 * a.j:
                    break
            if not batch:
                break
            tries += len(batch)
            s, f = min(zip(score(batch), batch), key=lambda x: (x[0], random.random()))
            if s <= at:
                at, now, stuck = s, f, 0
            else:
                stuck += 1
                if stuck > 12:                          # back to the best
                    at, now, stuck = best, top, 0
            if s < best:
                best, top = s, f
                os.makedirs(os.path.dirname(os.path.abspath(out)), exist_ok=True)
                with open(out, 'w') as o:
                    o.write(top)
                print('%s after %d tries: %s' % (best, tries, out), flush=True)
        print('match' if not best else 'no match in %d tries; best %s' % (tries, best))
    finally:
        shutil.rmtree(score.dir, ignore_errors=True)


if __name__ == '__main__':
    main()
