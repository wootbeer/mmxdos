"""Generate the first, mechanical NASM source of MMXRUN.EXE from your copy of the game.

  python3 tools/gen_asm.py [path/to/MMXRUN.EXE] [-o decomp/MMXRUN.ASM]

The output is the game's own code, so it is not kept in the repo: tools/build.py runs this
when decomp/MMXRUN.ASM is missing.

What it does:
  - loads the two LE objects (1: code at 0x10000, 2: data + bss at 0x80000)
  - finds the code by following the flow from the entry point, every fixup that points into
    the code object, and the jump tables the switch statements use
  - writes every decoded instruction as NASM text, with labels for branch targets and for
    every address a fixup points at, so the source can be moved and changed
  - assembles the result, compares each line with the original bytes and writes any line
    NASM encodes differently as bytes (with the labels kept), until all of it matches
Bytes it can't tell are code stay as db lines (with dd label where a fixup is).
"""
import os, re, struct, subprocess, sys, tempfile
from capstone import Cs, CS_ARCH_X86, CS_MODE_32
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
from le import LE

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
md = Cs(CS_ARCH_X86, CS_MODE_32)

SIZE_WORDS = [('xmmword ptr ', 'oword '), ('xword ptr ', 'tword '), ('tbyte ptr ', 'tword '),
              ('qword ptr ', 'qword '), ('dword ptr ', 'dword '), ('word ptr ', 'word '),
              ('byte ptr ', 'byte ')]
RENAME = {'pushal': 'pushad', 'popal': 'popad', 'pushfd': 'pushfd', 'popfd': 'popfd',
          'iretd': 'iretd', 'retf': 'retf', 'ljmp': None, 'lcall': None}
STRING_OPS = {'movsb', 'movsw', 'movsd', 'cmpsb', 'cmpsw', 'cmpsd', 'stosb', 'stosw', 'stosd',
              'lodsb', 'lodsw', 'lodsd', 'scasb', 'scasw', 'scasd', 'insb', 'insw', 'insd',
              'outsb', 'outsw', 'outsd'}


class Image:
    def __init__(self, path):
        self.le = le = LE(path)
        self.objs = le.objects
        self.base = {o['n']: o['base'] for o in le.objects}
        self.code_obj, self.data_obj = 1, 2
        self.code_base = self.base[1]
        code = le.images[1]
        self.code_len = le.objects[0]['vsize']
        self.code_span = len(code)                    # whole pages, as stored in the file
        data = le.images[2]
        self.data_base = self.base[2]
        self.data_init = len(data)                    # bytes stored in the file
        self.data_vsize = le.objects[1]['vsize']
        # fixups: site VA -> target VA
        self.fix = {}
        for o, off, typ, to, toff in le.fixups():
            if typ != 7:
                raise SystemExit('unexpected fixup type %d' % typ)
            self.fix[self.base[o] + off] = self.base[to] + toff
        # the image with fixups applied, as the program sees it once loaded
        self.code = bytearray(code)
        self.data = bytearray(data)
        # a fixup can reach past the last byte stored in the file (into the zeros after it):
        # the source covers it, tools/build.py stores only data_stored bytes
        self.data_stored = len(data)
        last = max((s + 4 for s in self.fix if s >= self.data_base), default=0) - self.data_base
        if last > len(self.data):
            self.data.extend(b'\0' * (last - len(self.data)))
        self.data_init = len(self.data)
        for site, tgt in self.fix.items():
            buf, b = self.buf_of(site)
            struct.pack_into('<I', buf, site - b, tgt)

    def buf_of(self, va):
        if self.code_base <= va < self.code_base + len(self.code):
            return self.code, self.code_base
        if self.data_base <= va < self.data_base + len(self.data):
            return self.data, self.data_base
        raise KeyError(hex(va))

    def in_code(self, va):
        return self.code_base <= va < self.code_base + self.code_len

    def u32(self, va):
        buf, b = self.buf_of(va)
        return struct.unpack_from('<I', buf, va - b)[0]


# words nasm would not take as a label (its directives, registers and sizes)
RESERVED = set('''bits use16 use32 use64 default section segment absolute extern required static global common cpu
float org equ times incbin db dw dd dq dt resb resw resd resq byte word dword qword tword near far short
strict seg wrt rel abs ptr al ah ax eax bl bh bx ebx cl ch cx ecx dl dh dx edx si esi di edi bp ebp sp esp
cs ds es fs gs ss st0 st1 st2 st3 st4 st5 st6 st7'''.split())


def load_symbols(path=os.path.join(ROOT, 'decomp', 'symbols.txt')):
    """address -> (name, note) from decomp/symbols.txt. A line `ADDRESS name also` gives an address a
    second name (load_aliases): the C has a few, where the original's two views of one place compile
    differently; the assembly keeps the first."""
    out = {}
    if not os.path.exists(path):
        return out
    for n, line in enumerate(open(path), 1):
        line = line.strip()
        if not line or line.startswith('#'):
            continue
        body, _, note = line.partition(';')
        parts = body.split()
        if len(parts) == 3 and parts[2] == 'also':
            continue
        if len(parts) != 2 or not re.match(r'^[A-Za-z_][\w.?$@]*$', parts[1]):
            raise SystemExit('decomp/symbols.txt:%d: want ADDRESS name ; note' % n)
        if parts[1].lower() in RESERVED:
            raise SystemExit('decomp/symbols.txt:%d: nasm keeps the word %s for itself' % (n, parts[1]))
        out[int(parts[0], 16)] = (parts[1], note.strip())
    return out


def load_aliases(path=os.path.join(ROOT, 'decomp', 'symbols.txt')):
    """name -> address, of the second names in decomp/symbols.txt"""
    out = {}
    for line in open(path):
        parts = line.partition(';')[0].split()
        if len(parts) == 3 and parts[2] == 'also' and not line.startswith('#'):
            out[parts[1]] = int(parts[0], 16)
    return out


def decode(img, va):
    off = va - img.code_base
    for ins in md.disasm(bytes(img.code[off:off + 16]), va):
        return ins
    return None


def branch(ins):
    """('call'|'jmp'|'jcc', target) for direct branches."""
    b = ins.bytes
    i = 0
    while b[i] in (0x66, 0x67, 0x2e, 0x3e, 0x26, 0x36, 0x64, 0x65, 0xf2, 0xf3):
        i += 1
    op = b[i]
    if op == 0xE8:
        return 'call', int(ins.op_str, 16)
    if op in (0xE9, 0xEB):
        return 'jmp', int(ins.op_str, 16)
    if 0x70 <= op <= 0x7F or op in (0xE0, 0xE1, 0xE2, 0xE3) or (op == 0x0F and 0x80 <= b[i + 1] <= 0x8F):
        return 'jcc', int(ins.op_str, 16)
    return None, None


def ends_flow(ins):
    b = ins.bytes
    op = b[0]
    if op in (0xC3, 0xC2, 0xCB, 0xCA, 0xCF, 0xE9, 0xEB, 0xEA, 0xF4):
        return True
    if op == 0xFF and ((b[1] >> 3) & 7) in (4, 5):
        return True
    return False


class Gen:
    def __init__(self, img):
        self.img = img
        self.ins = {}            # va -> capstone instruction
        self.labels = {}         # va -> name
        self.funcs = set()
        self.tables = {}         # va -> number of dwords (jump tables in the code)
        self.force_db = set()
        self.symbols = load_symbols()

    def owner_ins(self):
        """va of each byte covered by a decoded instruction -> start va."""
        m = {}
        for va, ins in self.ins.items():
            for k in range(ins.size):
                m[va + k] = va
        return m

    def trace(self, seeds=None):
        """Follow the flow from the seeds (first time: the entry point and every code pointer in
        the data), then from every fixup in the decoded code that points at code."""
        img = self.img
        if seeds is None:
            seeds = [img.code_base + img.le.eip]
            # every fixup that lands in the code from the data object is a code pointer
            for site, tgt in img.fix.items():
                if not img.in_code(site) and img.in_code(tgt):
                    seeds.append(tgt)
            self.covered = set()
            self.tried = set()
        todo = list(seeds)
        self.funcs.update(seeds)
        self.tried.update(seeds)
        covered, tried = self.covered, self.tried
        while True:
            while todo:
                va = todo.pop()
                while img.in_code(va) and va not in self.ins:
                    if va in covered:          # lands inside a decoded instruction
                        break
                    ins = decode(img, va)
                    if ins is None:
                        break
                    self.ins[va] = ins
                    for k in range(ins.size):
                        covered.add(va + k)
                    kind, tgt = branch(ins)
                    if kind:
                        if img.in_code(tgt):
                            todo.append(tgt)
                            if kind == 'call':
                                self.funcs.add(tgt)
                    self.jump_table(ins, todo)
                    if ends_flow(ins):
                        break
                    va += ins.size
            # fixups inside decoded instructions that point at code: mov reg, offset f / push f
            new = []
            for site, tgt in img.fix.items():
                if img.in_code(site) and site in covered and img.in_code(tgt) and tgt not in tried \
                        and tgt not in covered and tgt not in self.tables_cover():
                    tried.add(tgt)
                    new.append(tgt)
                    self.funcs.add(tgt)
            if not new:
                break
            todo.extend(new)
        return covered

    # padding the compiler and assembler put between routines
    PADS = [bytes.fromhex(h) for h in ('8d8000000000', '8d9200000000', '8d4000', '8d442000',
                                        '8d7600', '8bc0', '89c0', '90', '00', 'cc')]

    def gaps(self):
        img = self.img
        end = img.code_base + img.code_len
        tc = self.tables_cover()
        out, va = [], img.code_base
        while va < end:
            if va in self.covered or va in tc:
                va += 1
                continue
            s = va
            while va < end and va not in self.covered and va not in tc:
                va += 1
            out.append((s, va))
        return out

    def trial(self, start, end):
        """Decode a routine at start that has to stay inside [start, end): its own branches
        followed, no invalid or unlikely instruction, no fixup cut. dict va -> ins, or None."""
        img = self.img
        got, todo, cov = {}, [start], set()
        while todo:
            va = todo.pop()
            while va not in got:
                if va in self.ins:              # a tail shared with a known routine
                    break
                if not (start <= va < end) or va in cov:
                    return None
                ins = decode(img, va)
                if ins is None or ins.mnemonic in ('hlt', 'in', 'out', 'insb', 'insd', 'outsb', 'outsd',
                                                    'arpl', 'bound', 'into', 'lds', 'les', 'aaa', 'aas',
                                                    'daa', 'das', 'salc', 'fwait'):
                    return None
                if ins.bytes[:2] == b'\0\0':
                    return None
                if va + ins.size > end:
                    return None
                got[va] = ins
                cov.update(range(va, va + ins.size))
                kind, tgt = branch(ins)
                if kind in ('jmp', 'jcc'):
                    todo.append(tgt)
                elif kind == 'call' and not img.in_code(tgt):
                    return None
                if ends_flow(ins):
                    break
                va += ins.size
        for site in img.fix:
            if start - 3 <= site < end:
                inside = [site + k in cov for k in range(4)]
                if any(inside) and not all(inside):
                    return None
        return got

    def sweep(self):
        """Routines nothing in the flow reaches: try each gap from its start, past the padding."""
        img = self.img
        found = 0
        while True:
            new = []
            for s, e in self.gaps():
                va = s
                while va < e:
                    for p in self.PADS:
                        if img.code[va - img.code_base:va - img.code_base + len(p)] == p and va + len(p) <= e:
                            va += len(p)
                            break
                    else:
                        break
                if va >= e or va in self.tried:
                    continue
                self.tried.add(va)
                if self.trial(va, e):
                    new.append(va)
            if not new:
                return found
            found += len(new)
            self.trace(new)

    def tables_cover(self):
        if not hasattr(self, '_tc') or self._tc[0] != len(self.tables):
            s = set()
            for t, n in self.tables.items():
                s.update(range(t, t + 4 * n))
            self._tc = (len(self.tables), s)
        return self._tc[1]

    def jump_table(self, ins, todo):
        """jmp dword [table + reg*4] with the table in the code object."""
        b = ins.bytes
        if not (b[0] == 0xFF and ((b[1] >> 3) & 7) == 4) and not (b[0] == 0x2E and b[1] == 0xFF):
            return
        m = re.search(r'\[(?:\w+ \+ )?\w+\*4 \+ (0x[0-9a-f]+)\]', ins.op_str)
        if not m:
            return
        t = int(m.group(1), 16)
        img = self.img
        if not img.in_code(t):
            return
        n = 0
        while img.in_code(t + 4 * n) and (t + 4 * n) in img.fix and img.in_code(img.fix[t + 4 * n]):
            if n and (t + 4 * n) in self.ins:
                break
            n += 1
        if n:
            self.tables[t] = max(n, self.tables.get(t, 0))
            for k in range(n):
                todo.append(img.u32(t + 4 * k))

    def clean(self):
        """Drop decoded 'instructions' that are really data: those overlapping a jump table, and
        those a fixup's dword crosses the edge of (a real instruction holds its fixups whole)."""
        img = self.img
        drop = set()
        owner = self.owner_ins()
        for t, n in self.tables.items():
            for k in range(t, t + 4 * n):
                if k in owner:
                    drop.add(owner[k])
        for site in img.fix:
            if not img.in_code(site):
                continue
            starts = {owner.get(site + k) for k in range(4)}
            if len(starts) > 1 or None in starts and starts != {None}:
                drop.update(x for x in starts if x is not None)
        for va in drop:
            del self.ins[va]
            self.funcs.discard(va)
        return len(drop)

    # ---------------------------------------------------------------- labels
    def make_labels(self):
        img = self.img
        for va, ins in self.ins.items():
            kind, tgt = branch(ins)
            if kind and img.in_code(tgt):
                self.labels.setdefault(tgt, None)
        for tgt in img.fix.values():
            self.labels.setdefault(tgt, None)
        for t, n in self.tables.items():
            self.labels.setdefault(t, None)
        for va in list(self.labels):
            if va in self.funcs:
                self.labels[va] = 'sub_%06X' % va
            elif self.img.in_code(va):
                self.labels[va] = ('jt_%06X' if va in self.tables else 'loc_%06X') % va
            else:
                self.labels[va] = 'dat_%06X' % va
        for f in self.funcs:
            self.labels[f] = 'sub_%06X' % f
        self.name_strings()
        # our names (decomp/symbols.txt)
        self.notes = {}
        for va, (name, note) in self.symbols.items():
            self.labels[va] = name
            if note:
                self.notes[va] = note

    def name_strings(self):
        """dat_ labels with text at them: str_ and its first letters, and the address if another has them."""
        img, seen = self.img, {}
        for va in sorted(v for v, n in self.labels.items() if n and n.startswith('dat_')):
            at = va - img.data_base
            if not 0 <= at < img.data_stored:
                continue
            end = img.data.find(b'\0', at, at + 200)
            text = bytes(img.data[at:end]) if end > 0 else b''
            if len(text) < 4 or any(c not in b'\t\r\n\x1b' and not 32 <= c < 127 for c in text):
                continue
            word = re.sub(r'[^A-Za-z0-9]+', '_', text.decode('ascii')).strip('_').lower()[:28].strip('_')
            if len(word) < 3:
                continue
            name = 'str_' + word
            if name in seen:
                name += '_%06X' % va
            seen[name] = va
            self.labels[va] = name

    # ---------------------------------------------------------------- text
    def ins_text(self, ins):
        """NASM text for an instruction, or None to write it as bytes."""
        img = self.img
        mn, op = ins.mnemonic, ins.op_str
        if mn in RENAME:
            mn = RENAME[mn]
            if mn is None:
                return None
        kind, tgt = branch(ins)
        if kind:
            if not img.in_code(tgt) or tgt not in self.labels:
                return None
            if mn in ('jecxz', 'jcxz', 'loop', 'loope', 'loopne'):
                return None
            lab = self.labels[tgt]
            if kind == 'call':
                return 'call %s' % lab
            size = 'short' if ins.size == 2 else 'near'
            return '%s %s %s' % (mn, size, lab)
        if mn.split()[-1] in STRING_OPS or (mn.startswith('rep') and mn.split()[-1] in STRING_OPS):
            if ins.bytes[0] in (0x26, 0x2e, 0x36, 0x3e, 0x64, 0x65):
                return None
            return mn
        for a, b in SIZE_WORDS:
            op = op.replace(a, b)
        # segment overrides into the brackets
        op = re.sub(r'\b([cdefgs]s):\[', r'[\1:', op)
        # fixups: replace the target value with its label
        sites = [s for s in range(ins.address, ins.address + ins.size - 3) if s in img.fix]
        for s in sites:
            tgt = img.fix[s]
            lab = self.labels.get(tgt)
            if lab is None:
                return None
            h = '0x%x' % tgt
            if not re.search(r'(?<![\w])' + h + r'(?![\w])', op):
                return None
            op = re.sub(r'(?<![\w])' + h + r'(?![\w])', lab, op, count=1)
        if mn.startswith('f') and 'st(' in op:
            op = re.sub(r'st\((\d)\)', r'st\1', op)
        if mn in ('lcall', 'ljmp') or 'ptr' in op:
            return None
        return (mn + ' ' + op).strip()


def bytes_line(img, va, n, labels):
    """db / dd lines for n bytes at va, with fixups as dd label."""
    out = []
    buf, b = img.buf_of(va)
    k = 0
    run = []
    def flush():
        if run:
            out.append('db ' + ','.join('0x%02x' % x for x in run))
            run.clear()
    while k < n:
        if va + k in img.fix and k + 4 <= n:
            flush()
            out.append('dd ' + labels[img.fix[va + k]])
            k += 4
            continue
        run.append(buf[va + k - b])
        k += 1
        if len(run) == 16:
            flush()
    flush()
    return out


def write(gen, path, force_db):
    img = gen.img
    labels = gen.labels
    L = []
    lines = []                       # (va, size) for each emitted source line, for the check
    srcmap = {}                      # source line number (1-based) -> instruction va
    L.append('; MMXRUN.EXE, made by tools/gen_asm.py from your copy of the game. Not for the repo.')
    L.append('bits 32')
    L.append('cpu 486')
    # tools/build.py assembles again with other bases to find the fixups
    L.extend(['%ifndef CODE_BASE', '%%define CODE_BASE 0x%x' % img.code_base, '%endif'])
    L.extend(['%ifndef DATA_BASE', '%%define DATA_BASE 0x%x' % img.data_base, '%endif'])
    L.append('section code start=0 vstart=CODE_BASE align=1')
    code_end = img.code_base + img.code_span
    tc = gen.tables_cover()
    defined = set()
    va = img.code_base
    pending = []                     # labels that fall inside a line: name, va
    notes = getattr(gen, 'notes', {})
    def label_here(v):
        if v in labels and v not in defined:
            if v in notes:
                L.append('; ' + notes[v])
            L.append('%s:' % labels[v])
            defined.add(v)
    while va < code_end:
        label_here(va)
        if va in gen.tables:
            n = gen.tables[va]
            for k in range(n):
                label_here(va + 4 * k)
                L.append('dd %s' % labels[img.u32(va + 4 * k)])
                lines.append((va + 4 * k, 4))
            va += 4 * n
            continue
        ins = gen.ins.get(va)
        if ins is not None:
            text = None if va in force_db else gen.ins_text(ins)
            for k in range(1, ins.size):
                if va + k in labels:
                    pending.append(va + k)
            if text is None:
                L.extend(bytes_line(img, va, ins.size, labels))
                L[-1] += ' ; ' + ins.mnemonic + ' ' + ins.op_str
            else:
                L.append(text)
                srcmap[len(L)] = va
            lines.append((va, ins.size))
            va += ins.size
            continue
        # unknown bytes up to the next instruction, table or label
        e = va + 1
        while e < code_end and e not in gen.ins and e not in gen.tables and e not in labels:
            e += 1
        # never split a fixup
        k = va
        while k < e:
            if k in img.fix and k + 4 > e:
                e = k + 4
            k += 1
        for k in range(va + 1, e):
            if k in labels:
                pending.append(k)
        L.extend(bytes_line(img, va, e - va, labels))
        lines.append((va, e - va))
        va = e
    L.append('section data follows=code vstart=DATA_BASE align=1')
    va = img.data_base
    dend = img.data_base + img.data_init
    marks = sorted(set(v for v in labels if img.data_base <= v < dend) | {dend})
    import bisect
    while va < dend:
        label_here(va)
        i = bisect.bisect_right(marks, va)
        e = min(marks[i] if i < len(marks) else dend, va + 16)
        # keep fixups whole
        k = va
        while k < e:
            if k in img.fix and k + 4 > e:
                e = k + 4
            k += 1
        for k in range(va + 1, e):
            if k in labels:
                pending.append(k)
        L.extend(bytes_line(img, va, e - va, labels))
        va = e
    L.append('section bss nobits vstart=DATA_BASE+0x%x' % (dend - img.data_base))
    bss = sorted(v for v in labels if dend <= v < img.data_base + img.data_vsize)
    va = dend
    for v in bss:
        if v > va:
            L.append('resb 0x%x' % (v - va))
        label_here(v)
        va = v
    end = img.data_base + img.data_vsize
    if end > va:
        L.append('resb 0x%x' % (end - va))
    # labels inside lines, and anything a fixup points at outside both objects
    import bisect
    starts = sorted(d for d in defined)
    for v in pending:
        if v in defined:
            continue
        # nearest defined label at or below
        i = bisect.bisect_right(starts, v) - 1
        base = starts[i]
        L.append('%s equ %s + 0x%x' % (labels[v], labels[base], v - base))
        defined.add(v)
    for v, name in labels.items():
        if v not in defined:
            if img.data_base <= v:
                L.append('%s equ DATA_BASE+0x%x' % (name, v - img.data_base))
            else:
                L.append('%s equ CODE_BASE+0x%x' % (name, v - img.code_base))
    open(path, 'w').write('\n'.join(L) + '\n')
    return lines, srcmap


def listing(lst, srcmap):
    """instruction va -> the bytes NASM made for its line."""
    got = {}
    rx = re.compile(r'^\s*(\d+) [0-9A-F]{8} ([0-9A-F\[\]()]+)-?(?:\s|$)')
    for line in open(lst, errors='replace'):
        m = rx.match(line)
        if not m:
            continue
        n = int(m.group(1))
        if n in srcmap:
            # [xxxxxxxx] is a reference to another section: NASM lists it unresolved, so those
            # bytes are left out here (the whole-image compare checks them)
            h = re.sub(r'\[[0-9A-F]+\]', lambda mm: '..' * ((len(mm.group(0)) - 2) // 2), m.group(2))
            h = re.sub(r'[()]', '', h)
            got[srcmap[n]] = got.get(srcmap[n], '') + h
    return got


def same(listed, want):
    if len(listed) != 2 * len(want):
        return False
    for i, b in enumerate(want):
        h = listed[2 * i:2 * i + 2]
        if h != '..' and int(h, 16) != b:
            return False
    return True


def assemble(src, out, srcmap=None):
    """The assembled bytes, or the set of instruction addresses on lines NASM refused."""
    r = subprocess.run(['nasm', '-f', 'bin', '-w-all', '-o', out, '-l', out + '.lst', src],
                       capture_output=True, text=True)
    if r.returncode:
        bad = set()
        for m in re.finditer(r':(\d+): (?:error|fatal)', r.stderr):
            n = int(m.group(1))
            if srcmap and n in srcmap:
                bad.add(srcmap[n])
        if not bad:
            sys.stderr.write(r.stderr[:4000])
            raise SystemExit('nasm failed')
        return bad
    return open(out, 'rb').read()


def original_bytes(img):
    """The file's two objects as one blob: code pages then initialised data (fixup sites = VA)."""
    return bytes(img.code) + bytes(img.data)


def main():
    args = sys.argv[1:]
    out = os.path.join(ROOT, 'decomp', 'MMXRUN.ASM')
    if '-o' in args:
        i = args.index('-o'); out = args[i + 1]; del args[i:i + 2]
    exe = args[0] if args else os.path.join(ROOT, 'gamefiles', 'MMXRUN.EXE')
    img = Image(exe)
    gen = Gen(img)
    covered = gen.trace()
    swept = gen.sweep()
    print('%d routines found by sweeping the gaps' % swept)
    dropped = gen.clean()
    if dropped:
        print('%d decoded instructions were data' % dropped)
    gen.make_labels()
    os.makedirs(os.path.dirname(out), exist_ok=True)
    want = original_bytes(img)
    force = set()
    tmp = tempfile.mkdtemp()
    for rnd in range(12):
        lines, srcmap = write(gen, out, force)
        got = assemble(out, os.path.join(tmp, 'out.bin'), srcmap)
        if isinstance(got, set):
            print('round %d: NASM refused %d lines' % (rnd, len(got)))
            force |= got
            continue
        made = listing(os.path.join(tmp, 'out.bin.lst'), srcmap)
        # first make every line the original length (a shorter line moves everything after it,
        # so the bytes of later branches can't be judged yet), then compare the bytes
        bad = [va for va, n in lines if va in made and len(made[va]) != 2 * n]
        if not bad:
            for va, n in lines:
                o = va - img.code_base
                if va in made and not same(made[va], want[o:o + n]):
                    bad.append(va)
        if len(got) != len(want):
            print('size differs: got %#x want %#x' % (len(got), len(want)))
        print('round %d: %d instructions, %d lines differ' % (rnd, len(gen.ins), len(bad)))
        if not bad and got == want:
            break
        if not bad:
            # find the first differing byte
            i = next(i for i in range(min(len(got), len(want))) if got[i] != want[i])
            raise SystemExit('mismatch at %#x outside the checked lines' % (img.code_base + i))
        force.update(b for b in bad if b in gen.ins)
        if not any(b in gen.ins for b in bad):
            raise SystemExit('lines that are not instructions differ: %s' % [hex(b) for b in bad[:10]])
    else:
        raise SystemExit('did not converge')
    code_bytes = sum(i.size for i in gen.ins.values())
    print('code: %d of %d bytes decoded as instructions (%.1f%%), %d routines, %d jump tables, %d written as bytes'
          % (code_bytes, img.code_len, 100.0 * code_bytes / img.code_len, len(gen.funcs), len(gen.tables), len(force)))
    print('wrote', out)


if __name__ == '__main__':
    main()
