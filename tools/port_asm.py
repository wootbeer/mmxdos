"""Routines that aren't C anywhere yet, read from the program's machine code into C for the port.

  python3 tools/port_asm.py          writes port/engine/enemies_*.c (needs pycparser, capstone and MMXRUN.EXE)
  python3 tools/port_asm.py -p NAME  prints one

The enemies and bosses (045000-070FFF) that game/ doesn't have. The compiler's code is regular enough
to be read back: the stack becomes arguments and locals, the registers expressions, the jumps if,
while and switch. What it can't know is what the author called things: that's from
decomp/symbols.txt, and what's left is a number. mmxdos-check -t tries each against the original.
"""
import os, re, sys
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
from gen_asm import Image, Gen, branch, ends_flow, ROOT
import port_c

FULL = 0xFFFFFFFF
REGS = ('eax', 'ecx', 'edx', 'ebx', 'esp', 'ebp', 'esi', 'edi')
PARTS = {}
for r32, r16, lo, hi in (('eax', 'ax', 'al', 'ah'), ('ecx', 'cx', 'cl', 'ch'), ('edx', 'dx', 'dl', 'dh'),
                         ('ebx', 'bx', 'bl', 'bh'), ('esi', 'si', 0, 0), ('edi', 'di', 0, 0), ('ebp', 'bp', 0, 0)):
    PARTS[r32] = (r32, 0, 32)
    PARTS[r16] = (r32, 0, 16)
    if lo:
        PARTS[lo], PARTS[hi] = (r32, 0, 8), (r32, 8, 8)
SIZES = {'byte': 8, 'word': 16, 'dword': 32}
OBJ = 0xBF
FIELDS = {0x00: 'TYPE', 0x04: 'SPAWN_X', 0x08: 'SPAWN_Y', 0x0C: 'SPAWN_FACING', 0x13: 'WEAPON', 0x15: 'HITS',
          0x17: 'DAMAGE', 0x19: 'STATE', 0x1B: 'FLAGS', 0x1C: 'FLAGS2', 0x1D: 'FRAME', 0x21: 'LEFT', 0x25: 'X', 0x29: 'RIGHT',
          0x2D: 'TOP', 0x31: 'Y', 0x35: 'BOTTOM', 0x39: 'BOXES', 0x69: 'CHECK_RIGHT', 0x6D: 'CHECK_LEFT',
          0x71: 'CHECK_BOTTOM', 0x75: 'CHECK_TOP', 0x79: 'GIVE', 0x7B: 'TIMER', 0x7D: 'STEPS', 0x7F: 'FACING',
          0x82: 'SPEED_X', 0x86: 'SPEED_Y', 0x8A: 'LAST_LEFT', 0x8E: 'LAST_TOP', 0x92: 'LAST_RIGHT',
          0x96: 'LAST_BOTTOM', 0x9A: 'LAST_SPEED_X', 0x9E: 'LAST_SPEED_Y', 0xA2: 'AIM_X', 0xA6: 'AIM_Y',
          0xAA: 'STEP_X', 0xAB: 'STEP_Y', 0xAC: 'FRAC_X', 0xAD: 'FRAC_Y', 0xAF: 'DIR_X', 0xB0: 'DIR_Y',
          0xB1: 'ANIM_STEP', 0xB5: 'ANIM_RETURN', 0xB9: 'ANIM_TIME'}
SIGNED = {'X', 'Y', 'LEFT', 'RIGHT', 'TOP', 'BOTTOM', 'SPEED_X', 'SPEED_Y', 'AIM_X', 'AIM_Y', 'SPAWN_X', 'SPAWN_Y'}
JCC = {'je': 'e', 'jne': 'ne', 'jl': 'l', 'jle': 'le', 'jg': 'g', 'jge': 'ge', 'jb': 'b', 'jbe': 'be', 'ja': 'a',
       'jae': 'ae', 'js': 's', 'jns': 'ns'}
NOT = {'e': 'ne', 'ne': 'e', 'l': 'ge', 'ge': 'l', 'le': 'g', 'g': 'le', 'b': 'ae', 'ae': 'b', 'be': 'a', 'a': 'be'}
C_OP = {'e': '==', 'ne': '!=', 'l': '<', 'ge': '>=', 'le': '<=', 'g': '>', 'b': '<', 'ae': '>=', 'be': '<=', 'a': '>'}


# where the Wide mode moves the edges of what's in view (port/wide.c's list, for the routines still the original's)
EDGES = {0x04F720: 'left', 0x04F727: 'right', 0x05F45B: 'left', 0x05F46C: 'right', 0x0663F5: 'left',
         0x066410: 'right', 0x066F05: 'left', 0x066F12: 'right', 0x0697CC: 'left', 0x0697D7: 'right',
         0x069A03: 'left', 0x069A10: 'right', 0x069DF9: 'right', 0x06A20F: 'right', 0x06A255: 'right',
         0x06F81A: 'left', 0x06F82A: 'right'}


class No(Exception):
    pass


# ------------------------------------------------------------------ expressions, 32 bits all
def C(n):
    return ('c', n & FULL)


def signed(n, bits=32):
    n &= (1 << bits) - 1
    return n - (1 << bits) if n >> (bits - 1) else n


def low(mask):
    """all bits up to the highest"""
    return (1 << mask.bit_length()) - 1


def op(o, a, b):
    if a[0] == 'c' and b[0] == 'c':
        x, y = a[1], b[1]
        r = {'+': x + y, '-': x - y, '*': x * y, '&': x & y, '|': x | y, '^': x ^ y, '<<': x << (y & 31),
             '>>': signed(x) >> (y & 31), '>>u': x >> (y & 31)}.get(o)
        if r is not None:
            return C(r)
    if o == '-' and b[0] == 'c':
        return op('+', a, C(-b[1]))
    if a[0] == 'c' and o in '+*&|^':
        a, b = b, a
    if b[0] == 'c':
        k = b[1]
        if k == 0 and o in ('+', '|', '^', '<<', '>>', '>>u'):
            return a
        if o in '*&' and k == 0:
            return C(0)
        if o == '*' and k == 1:
            return a
        if o == '&' and k == FULL:
            return a
        if o == '+' and a[0] == 'op' and a[1] == '+' and a[3][0] == 'c':
            return op('+', a[2], C(a[3][1] + k))
        if o == '*' and a[0] == 'op' and a[1] == '+' and a[3][0] == 'c' and k >= 0x20:    # (i + 4) * 0x58
            return op('+', op('*', a[2], b), C(a[3][1] * k))
        if o == '*' and a[0] == 'op' and a[1] == '*' and a[3][0] == 'c':
            return op('*', a[2], C(a[3][1] * k))
    if o == '+' and a[0] == 'op' and a[1] == '+' and a[3][0] == 'c':        # the number last
        return op('+', op('+', a[2], b), a[3])
    if o == '+' and b[0] == 'op' and b[1] == '+' and b[3][0] == 'c':
        return op('+', op('+', a, b[2]), b[3])
    if o in '-^' and a == b and pure(a):
        return C(0)
    return ('op', o, a, b)


def zx(n, e):
    if e[0] == 'c':
        return C(e[1] & ((1 << n) - 1))
    if e[0] == 'm' and e[1] <= n:
        return e
    if e[0] in ('zx',) and e[1] <= n or e[0] == 'cmp':
        return e
    return ('zx', n, e)


def sx(n, e):
    if e[0] == 'c':
        return C(signed(e[1], n))
    return ('sx', n, e)


def kids(e):
    k = e[0]
    if k == 'm':
        return (e[2],)
    if k == 'op':
        return (e[2], e[3])
    if k in ('zx', 'sx'):
        return (e[2],)
    if k == 'cmp':
        return (e[3], e[4])
    if k in ('and', 'or'):
        return (e[1], e[2])
    if k == 'not':
        return (e[1],)
    if k == 'call':
        return e[2] + ((e[1],) if isinstance(e[1], tuple) else ())
    return ()


def rebuild(e, f):
    k = e[0]
    if k == 'm':
        return ('m', e[1], f(e[2]))
    if k == 'op':
        return op(e[1], f(e[2]), f(e[3]))
    if k == 'zx':
        return zx(e[1], f(e[2]))
    if k == 'sx':
        return sx(e[1], f(e[2]))
    if k == 'cmp':
        return ('cmp', e[1], e[2], f(e[3]), f(e[4]))
    if k in ('and', 'or'):
        return (k, f(e[1]), f(e[2]))
    if k == 'not':
        return ('not', f(e[1]))
    if k == 'call':
        return ('call', f(e[1]) if isinstance(e[1], tuple) else e[1], tuple(f(x) for x in e[2]))
    return e


def walk(e):
    yield e
    for x in kids(e):
        yield from walk(x)


def pure(e):
    return not any(x[0] in ('m', 'call') for x in walk(e))


def has_call(e):
    return any(x[0] == 'call' for x in walk(e))


def variables(e):
    return [x[1] for x in walk(e) if x[0] == 'v']


def negate(e):
    if e[0] == 'cmp':
        return ('cmp', NOT[e[1]]) + e[2:]
    if e[0] == 'and':
        return ('or', negate(e[1]), negate(e[2]))
    if e[0] == 'or':
        return ('and', negate(e[1]), negate(e[2]))
    if e[0] == 'c':
        return C(not e[1])
    return ('not', e)


def split_sum(e):
    """an address: what's added, and the number"""
    if e[0] == 'c':
        return (), e[1]
    if e[0] == 'op' and e[1] == '+':
        a, x = split_sum(e[2])
        b, y = split_sum(e[3])
        return tuple(sorted(a + b, key=repr)), (x + y) & FULL
    return (e,), 0


OBJECT_AREAS = ((0x29D418, 0x2A1000), (0x2AF800, 0x2B0800))


def in_objects(a):
    return any(x <= a < y for x, y in OBJECT_AREAS)


def may_touch(a, n, b, m):
    """whether n bytes at a and m at b can be the same ones"""
    ta, ka = split_sum(a)
    tb, kb = split_sum(b)
    if ta == tb:
        return not (ka + n <= kb or kb + m <= ka)
    if (not ta and tb and not in_objects(ka) and ka < 0x80000) or (not tb and ta and not in_objects(kb) and kb < 0x80000):
        return False
    return True


# ------------------------------------------------------------------ a routine

class Block:
    def __init__(self, at):
        self.at, self.stmts, self.preds, self.succs = at, [], [], []
        self.end = None         # ('ret', e) ('if', cond) succs [yes, no]; ('go',); ('switch', e, {n: block}, default)
        self.defs, self.phis = {}, {}


class Routine:
    def __init__(self, tool, va):
        self.t, self.va, self.names = tool, va, {}
        self.count = 0
        self.lift()
        self.clean_up()

    # -------------------------------------------------------- blocks
    def lift(self):
        ins = self.t.gen.ins
        img = self.t.img
        code, todo, starts, jumps = {}, [self.va], {self.va}, {}
        while todo:
            v = todo.pop()
            while v in ins and v not in code:
                i = ins[v]
                code[v] = i
                kind, to = branch(i)
                if kind in ('jmp', 'jcc'):
                    todo.append(to)
                    starts.add(to)
                    starts.add(v + i.size)
                    jumps[v] = to
                if i.mnemonic == 'jmp' and not kind:
                    m = re.search(r'\[(\w+)\*4 \+ (0x[0-9a-f]+)\]', i.op_str)
                    if not m:
                        raise No('jmp ' + i.op_str)
                    tab = int(m.group(2), 16)
                    to = [img.u32(tab + 4 * k) for k in range(self.t.gen.tables[tab])]
                    jumps[v] = (m.group(1), to)
                    todo += to
                    starts.update(to)
                if ends_flow(i):
                    break
                v += i.size
        self.code = code
        self.blocks = {}
        for s in sorted(starts & set(code)):
            b = Block(s)
            b.code = []
            v = s
            while v in code and (v == s or v not in starts):
                b.code.append(code[v])
                last = v
                v += code[v].size
            b.next = v
            b.jump = jumps.get(last)
            b.last = code[last]
            self.blocks[s] = b
        for b in self.blocks.values():
            i = b.last
            if i.mnemonic == 'ret':
                b.to = []
            elif i.mnemonic == 'jmp':
                b.to = list(dict.fromkeys(b.jump[1])) if isinstance(b.jump, tuple) else [b.jump]
            elif b.jump is not None:
                b.to = [b.jump, b.next]
            else:
                b.to = [b.next]
            for x in b.to:
                if x not in self.blocks:
                    raise No('runs off at %#x' % x)
        # a jump two compares share: one for each
        for b in list(self.blocks.values()):
            if b.code[0].mnemonic in JCC:
                came = [p for p in self.blocks.values() if b.at in p.to]
                for n, p in enumerate(came[1:]):
                    c = Block(b.at + (n + 1) * 0x1000000)
                    c.code, c.next, c.jump, c.last, c.to = b.code, b.next, b.jump, b.last, b.to
                    self.blocks[c.at] = c
                    p.to = [c.at if x == b.at else x for x in p.to]
        self.frames()
        self.order = self.rpo()
        for b in self.order:
            b.succs = [self.blocks[x] for x in b.to]
        for b in self.order:
            for s in dict.fromkeys(b.succs):
                s.preds.append(b)
        self.locals()
        self.current = {}
        self.pending = []
        self.done = set()
        for b in self.order:
            self.run(b)
            self.done.add(b.at)
        for b, key, phi in self.pending:
            self.phi_args(b, key, phi)

    def rpo(self):
        out, seen = [], set()

        def go(at):
            stack = [(at, iter(self.blocks[at].to))]
            seen.add(at)
            while stack:
                a, it = stack[-1]
                for x in it:
                    if x not in seen:
                        seen.add(x)
                        stack.append((x, iter(self.blocks[x].to)))
                        break
                else:
                    out.append(self.blocks[a])
                    stack.pop()
        go(self.va)
        return out[::-1]

    def frames(self):
        """where esp and ebp are at each instruction, from the way back at 0"""
        at = {self.va: (0, None)}
        todo = [self.va]
        self.sp = {}
        while todo:
            v = todo.pop()
            sp, bp = at[v]
            for i in self.blocks[v].code:
                self.sp[i.address] = (sp, bp)
                m, o = i.mnemonic, i.op_str
                if m == 'push':
                    sp -= 4
                elif m == 'pop':
                    sp += 4
                    if o == 'ebp':
                        bp = None
                elif m == 'enter':
                    sp -= 4
                    bp = sp
                    sp -= int(o.split(',')[0], 0)
                elif m == 'leave':
                    sp, bp = bp + 4, None
                elif re.match(r'^esp, ', o) and m in ('add', 'sub'):
                    k = int(o[5:], 0)
                    sp += k if m == 'add' else -k
                elif m == 'mov' and o == 'ebp, esp':
                    bp = sp
                elif m == 'mov' and o == 'esp, ebp':
                    sp = bp
                elif re.match(r'^ebp, ', o) and m in ('add', 'sub') and bp is not None:
                    k = int(o[5:], 0)
                    bp += k if m == 'add' else -k
                elif m == 'lea' and o.startswith('ebp, [ebp') and bp is not None:
                    bp += int(o[9:-1].replace(' ', ''), 0)
                elif o.startswith('esp') and m not in ('cmp', 'push'):
                    raise No('%s %s' % (m, o))
            for x in self.blocks[v].to:
                if x not in at:
                    at[x] = (sp, bp)
                    todo.append(x)
                elif at[x] != (sp, bp):
                    raise No('two stacks at %#x: %s %s' % (x, at[x], (sp, bp)))

    def operand(self, text):
        """of a memory operand: bits, base, index, scale, number"""
        m = re.match(r'^(?:(byte|word|dword) ptr )?(?:[cdefgs]s:)?\[(.*)\]$', text)
        if not m:
            return None
        base = index = None
        scale, k = 1, 0
        for part in m.group(2).replace(' - ', ' + -').split(' + '):
            if '*' in part:
                index, s = part.split('*')
                scale = int(s)
            elif part in REGS:
                if base is None:
                    base = part
                else:
                    index = part
            else:
                k += int(part, 0)
        if index in ('ebp', 'esp') and scale == 1:
            base, index = index, base
        return SIZES.get(m.group(1)), base, index, scale, k

    def stack_at(self, i, base):
        sp, bp = self.sp[i.address]
        return sp if base == 'esp' else bp if base == 'ebp' else None

    def locals(self):
        """the locals whose address is used are in memory"""
        self.memory_from, top = None, 0
        for i in self.code.values():
            for o in re.findall(r'(?:\w+ ptr )?\[[^\]]*\]', i.op_str):
                _, base, index, scale, k = self.operand(o)
                f = self.stack_at(i, base)
                if f is None or i.address not in self.sp:
                    continue
                if (i.mnemonic == 'lea' and not i.op_str.startswith('ebp')) or index:
                    if f + k >= 0:
                        raise No('the address of an argument')
                    self.memory_from = min(f + k, self.memory_from or 0)
        self.frame_top = 0
        if self.memory_from is not None:            # up to the saved registers
            self.frame_top = max((self.sp[i.address][0] - 4 for i in self.code.values() if i.mnemonic == 'enter'), default=0)
            self.memory_from &= ~3
        self.frame = -self.memory_from + self.frame_top if self.memory_from is not None else 0

    # -------------------------------------------------------- SSA
    def new(self, hint):
        self.count += 1
        n = 'v%d' % self.count
        self.names[n] = hint
        return ('v', n)

    def write(self, b, key, e):
        self.current.setdefault(b.at, {})[key] = e

    def read(self, b, key):
        cur = self.current.setdefault(b.at, {})
        if key in cur:
            return cur[key]
        if not b.preds and b.at == self.va:
            if key[0] == 's' and key[1] > 0:
                e = ('v', 'a%d' % (key[1] // 4 - 1))
            else:
                e = C(0) if key[0] == 's' or key[1] not in REGS else ('junk',)
        elif len(b.preds) == 1 and b.at != self.va:
            sys.setrecursionlimit(20000)
            e = self.read(b.preds[0], key)
        else:
            e = self.new(key)
            b.phis[e[1]] = []
            cur[key] = e
            if all(p.at in self.done for p in b.preds):
                self.phi_args(b, key, e[1])
            else:
                self.pending.append((b, key, e[1]))
            return e
        cur[key] = e
        return e

    def phi_args(self, b, key, phi):
        args = [(p, self.read(p, key)) for p in b.preds]
        if b.at == self.va:
            raise No('a loop to the start')
        b.phis[phi] = args

    def get(self, b, reg):
        r, at, bits = PARTS[reg]
        if r == 'ebp' and self.sp[self.now.address][1] is not None:
            raise No('ebp as a value at %#x: %s %s' % (self.now.address, self.now.mnemonic, self.now.op_str))
        e = self.read(b, ('r', r))
        return op('>>u', e, C(8)) if at else e

    def put(self, b, reg, v):
        r, at, bits = PARTS[reg]
        if bits < 32:
            old = self.read(b, ('r', r))
            m = ((1 << bits) - 1) << at
            v = op('|', op('&', old, C(~m)), op('<<', zx(bits, v), C(8)) if at else zx(bits, v))
        self.write(b, ('r', r), v)

    def value(self, b, i, text, bits=None):
        """an operand's value and its bits"""
        if text in PARTS:
            return self.get(b, text), PARTS[text][2]
        o = self.operand(text)
        if o:
            size = o[0] or bits
            slot = self.slot(i, o)
            if slot is not None:
                e = self.read(b, ('s', slot & ~3))
                return (op('>>u', e, C((slot & 3) * 8)) if slot & 3 else e), size
            t = self.new('load')
            self.statement(b, ('def', t[1], ('m', size, self.address(b, i, o))))
            for e, side in EDGES.items():
                if i.address <= e < i.address + i.size and o[4] == 0x29F214:
                    return self.keep(b, ('op', '-' if side == 'left' else '+', t, ('g', 'view_' + side))), size
            return t, size
        return C(int(text, 0)), bits

    def slot(self, i, o):
        _, base, index, scale, k = o
        f = self.stack_at(i, base)
        if f is None:
            return None
        if index is None and not (self.memory_from is not None and self.memory_from <= f + k < self.frame_top):
            return f + k
        return None

    def address(self, b, i, o):
        _, base, index, scale, k = o
        f = self.stack_at(i, base) if base else None
        e = C(k)
        if f is not None:
            e = op('+', ('v', 'at'), C(f + k - self.memory_from))
        elif base:
            e = op('+', self.get(b, base), e)
        if index:
            e = op('+', e, op('*', self.get(b, index), C(scale)))
        return e

    def store(self, b, i, text, v, bits):
        if text in PARTS:
            return self.put(b, text, v)
        o = self.operand(text)
        size = o[0] or bits
        slot = self.slot(i, o)
        if slot is not None:
            if size < 32:
                old = self.read(b, ('s', slot & ~3))
                sh = (slot & 3) * 8
                m = ((1 << size) - 1) << sh
                v = op('|', op('&', old, C(~m)), op('<<', zx(size, v), C(sh)))
            self.write(b, ('s', slot & ~3), v)
        else:
            self.statement(b, ('store', size, self.address(b, i, o), v))

    def statement(self, b, s):
        b.stmts.append(s)

    def condition(self, cc, rel):
        if cc is None:
            raise No('a jump on no flags at %#x' % self.now.address)
        kind = cc[0]
        if kind == 'cmp':
            _, bits, a, c = cc
            if rel in ('s', 'ns'):
                raise No('js of a cmp')
            return ('cmp', rel, bits, a, c)
        if kind == 'value':
            _, bits, v, whole = cc
            rel = {'s': 'l', 'ns': 'ge'}.get(rel, rel)
            if whole:
                rel = {'be': 'e', 'a': 'ne'}.get(rel, rel)
            if rel not in ('e', 'ne', 'l', 'ge') and not (whole and rel in ('g', 'le')):
                raise No('j%s of a result' % rel)
            return ('cmp', rel, bits, v, C(0))
        raise No('a jump on no flags')

    # -------------------------------------------------------- the instructions
    def run(self, b):
        cc = None
        if len(b.preds) == 1 and b.at != self.va:
            cc = b.preds[0].cc if b.preds[0].at in self.done else None
        k = 0
        while k < len(b.code):
            i = b.code[k]
            self.now = i
            k += 1
            m, o = i.mnemonic, i.op_str
            a = [x.strip() for x in o.split(', ')] if o else []
            if m in ('enter', 'leave') or (a and a[0] == 'esp') or (a and a[0] == 'ebp' and self.is_frame(i)):
                continue
            # /2, /4, ... of a signed number
            if m == 'cdq':
                w = [(x.mnemonic, x.op_str) for x in b.code[k:k + 3]]
                if w[:2] and w[0] == ('sub', 'eax, edx') and w[1][0] == 'sar' and w[1][1] in ('eax, 1', 'eax'):
                    self.put(b, 'eax', ('op', '/', self.get(b, 'eax'), C(2)))
                    cc = None
                    k += 2
                    continue
                if len(w) == 3 and w[0][0] == 'shl' and w[1] == ('sbb', 'eax, edx') and w[2][0] == 'sar':
                    n = int(w[2][1].split(', ')[1], 0)
                    if w[0][1] != 'edx, %d' % n:
                        raise No('an odd division')
                    self.put(b, 'eax', ('op', '/', self.get(b, 'eax'), C(1 << n)))
                    cc = None
                    k += 3
                    continue
                self.put(b, 'edx', op('>>', self.get(b, 'eax'), C(31)))
            elif m == 'mov':
                v, bits = self.value(b, i, a[1], self.bits(a[0]))
                self.store(b, i, a[0], v, bits)
            elif m == 'push':
                v, _ = self.value(b, i, a[0], 32)
                self.write(b, ('s', self.sp[i.address][0] - 4), v)
            elif m == 'pop':
                self.put(b, a[0], self.read(b, ('s', self.sp[i.address][0])))
            elif m in ('add', 'sub', 'and', 'or', 'xor'):
                bits = self.bits(a[0]) or self.bits(a[1])
                c, _ = self.value(b, i, a[1], bits)
                v, bits = self.value(b, i, a[0], bits)
                r = C(0) if m in ('xor', 'sub') and a[0] == a[1] else \
                    op({'add': '+', 'sub': '-', 'and': '&', 'or': '|', 'xor': '^'}[m], v, c)
                r = self.keep(b, r)
                self.store(b, i, a[0], r, bits)
                cc = ('cmp', bits, v, c) if m == 'sub' else ('value', bits, r, m != 'add')
            elif m in ('inc', 'dec', 'neg', 'not'):
                v, bits = self.value(b, i, a[0])
                r = self.keep(b, op('+', v, C(1)) if m == 'inc' else op('+', v, C(-1)) if m == 'dec' else
                              ('op', '-', C(0), v) if m == 'neg' else op('^', v, C(FULL)))
                self.store(b, i, a[0], r, bits)
                if m != 'not':
                    cc = ('value', bits, r, False)
            elif m in ('shl', 'sar', 'shr'):
                v, bits = self.value(b, i, a[0])
                n, _ = self.value(b, i, a[1] if len(a) > 1 else '1', 8)
                if n[0] != 'c':
                    n = op('&', n, C(31))
                if m == 'sar':
                    v = sx(bits, v) if bits < 32 else v
                elif m == 'shr':
                    v = zx(bits, v) if bits < 32 else v
                r = self.keep(b, op({'shl': '<<', 'sar': '>>', 'shr': '>>u'}[m], v, n))
                self.store(b, i, a[0], r, bits)
                cc = ('value', bits, r, False)
            elif m == 'imul':
                if len(a) == 1:
                    raise No('imul of one')
                x, bits = self.value(b, i, a[-2] if len(a) == 3 else a[0], self.bits(a[0]))
                y, _ = self.value(b, i, a[-1], self.bits(a[0]))
                self.put(b, a[0], op('*', x, y))
                cc = None
            elif m == 'idiv':
                d, bits = self.value(b, i, a[0])
                n = self.get(b, 'eax')
                if bits == 16:
                    n, d = sx(16, n), sx(16, d)
                elif bits != 32:
                    raise No('idiv of bytes')
                n, d = self.keep(b, n), self.keep(b, d)
                r = 'ax' if bits == 16 else 'eax'
                self.put(b, r, ('op', '/', n, d))
                self.put(b, 'dx' if bits == 16 else 'edx', ('op', '%', n, d))
                cc = None
            elif m == 'cwd':
                self.put(b, 'dx', op('>>', sx(16, self.get(b, 'eax')), C(15)))
            elif m == 'cwde':
                self.put(b, 'eax', sx(16, self.get(b, 'eax')))
            elif m in ('movzx', 'movsx'):
                v, bits = self.value(b, i, a[1])
                self.put(b, a[0], (zx if m == 'movzx' else sx)(bits, v))
            elif m == 'lea':
                self.put(b, a[0], self.address(b, i, self.operand(a[1])))
            elif m == 'cmp':
                bits = self.bits(a[0]) or self.bits(a[1])
                x, _ = self.value(b, i, a[0], bits)
                y, _ = self.value(b, i, a[1], bits)
                cc = ('cmp', bits, x, y)
            elif m == 'test':
                bits = self.bits(a[0]) or self.bits(a[1])
                x, _ = self.value(b, i, a[0], bits)
                y, _ = self.value(b, i, a[1], bits)
                cc = ('value', bits, x if a[0] == a[1] else op('&', x, y), True)
            elif m.startswith('set'):
                self.store(b, i, a[0], self.condition(cc, JCC['j' + m[3:]]), 8)
            elif m == 'call':
                self.call(b, i, a[0])
                cc = None
            elif m == 'ret':
                b.end = ('ret', self.read(b, ('r', 'eax')))
            elif m == 'repne scasw':                # a switch by a table of words
                n, table = self.get(b, 'ecx')[1], self.get(b, 'edi')[1]
                img, to = self.t.img, b.jump[1]
                words = [int.from_bytes(img.code[table - img.code_base + 2 * w:][:2], 'little') for w in range(n)]
                b.end = ('switch', zx(16, self.get(b, 'eax')),
                         {w: self.blocks[to[n - 1 - j]] for j, w in list(enumerate(words))[:-1][::-1]}, self.blocks[to[0]])
                break
            elif m == 'jmp':
                if isinstance(b.jump, tuple):
                    b.end = ('switch', self.get(b, b.jump[0]), {n: self.blocks[x] for n, x in enumerate(b.jump[1])}, None)
                else:
                    b.end = ('go',)
            elif m in JCC:
                b.end = ('if', self.condition(cc, JCC[m]))
            elif m == 'nop':
                pass
            else:
                raise No('%s %s at %#x' % (m, o, i.address))
        if b.end is None:
            b.end = ('go',)
        if b.end[0] == 'if' and b.succs[0] is b.succs[1]:
            b.end, b.succs = ('go',), b.succs[:1]
        b.cc = cc

    def is_frame(self, i):
        return self.sp[i.address][1] is not None or i.op_str == 'ebp, esp'

    def keep(self, b, r):
        if r[0] in ('v', 'c'):
            return r
        t = self.new('value')
        self.statement(b, ('def', t[1], r))
        return t

    def bits(self, text):
        if text in PARTS:
            return PARTS[text][2]
        o = self.operand(text)
        return o[0] if o else None

    def call(self, b, i, to):
        sp = self.sp[i.address][0]
        kind, va = branch(i)
        if kind == 'call':
            n, masks = self.t.arguments(va)
            f = va
        else:
            v, _ = self.value(b, i, to, 32)
            f, n = v, None
            j = self.code.get(i.address + i.size)
            n = int(j.op_str[5:], 0) // 4 if j is not None and j.mnemonic == 'add' and j.op_str.startswith('esp') else 0
            if j is not None and j.mnemonic == 'pop' and j.op_str == 'ecx':
                n = 1
            masks = [FULL] * n
        args = []
        for k in range(n):
            e = self.read(b, ('s', sp + 4 * k))
            m = masks[k]
            args.append(e if m == FULL else op('&', e, C(m)))
        t = self.new(('call', f))
        self.statement(b, ('def', t[1], ('call', f, tuple(args))))
        self.write(b, ('r', 'eax'), t)
        for r in ('ecx', 'edx'):
            self.write(b, ('r', r), ('junk',))

    # -------------------------------------------------------- simplifying
    def clean_up(self):
        for b in self.order:
            b.preds = [p for p in self.order if b in p.succs]
        while self.trivial_phis():
            pass
        self.results = None

    def every(self):
        """each expression used: (block, place, expression)"""
        for b in self.order:
            for s in b.stmts:
                if s[0] == 'def':
                    yield s[2]
                else:
                    yield s[2]
                    yield s[3]
            if b.end[0] in ('ret', 'if', 'switch'):
                yield b.end[1]

    def map(self, f, phis=True):
        for b in self.order:
            b.stmts = [('def', s[1], f(s[2])) if s[0] == 'def' else ('store', s[1], f(s[2]), f(s[3])) for s in b.stmts]
            if b.end[0] in ('ret', 'if', 'switch'):
                b.end = (b.end[0], f(b.end[1])) + b.end[2:]
            if phis:
                for p in b.phis:
                    b.phis[p] = [(q, f(e)) for q, e in b.phis[p]]

    def replace(self, what):
        def f(e):
            seen = 0
            while e[0] == 'v' and e[1] in what:
                e = what[e[1]]
                seen += 1
                if seen > 10000:
                    raise No('a circle')
            return rebuild(e, f)
        for k in list(what):            # what they stand for, first
            pass
        self.map(f)

    def trivial_phis(self):
        out = {}
        for b in self.order:
            for p, args in list(b.phis.items()):
                vals = {e for _, e in args if e != ('v', p)}
                real = {e for e in vals if e != ('junk',)}
                if len(vals) == 1 or not vals:
                    out[p] = vals.pop() if vals else ('junk',)
                    del b.phis[p]
                    break
            if out:
                break
        else:
            return False
        self.replace(out)
        return True

    def finish(self, returns):
        """with the bits of eax wanted at the end"""
        self.returns = returns
        for b in self.order:
            if b.end[0] == 'ret':
                b.end = ('ret', op('&', b.end[1], C(returns))) if returns else ('ret', None)
        for turn in range(12):
            before = repr([(b.stmts, b.end[:2], b.phis) for b in self.order])
            self.copies()
            self.wanted()
            while self.trivial_phis():
                pass
            self.inline()
            if repr([(b.stmts, b.end[:2], b.phis) for b in self.order]) == before:
                break

    def copies(self):
        what = {}
        for b in self.order:
            for s in b.stmts:
                if s[0] == 'def' and (s[2][0] in ('v', 'c', 'junk') or
                                      (s[2][0] == 'op' and s[2][1] == '+' and s[2][2][0] == 'v' and s[2][3][0] == 'c')):
                    if s[2] != ('v', s[1]):
                        what[s[1]] = s[2]
        if what:
            for b in self.order:
                b.stmts = [s for s in b.stmts if not (s[0] == 'def' and s[1] in what)]
            self.replace(what)

    def map(self, f, phis=True):
        for b in self.order:
            b.stmts = [('def', s[1], f(s[2])) if s[0] == 'def' else ('store', s[1], f(s[2]), f(s[3])) for s in b.stmts]
            if b.end[0] in ('if', 'switch') or (b.end[0] == 'ret' and b.end[1]):
                b.end = (b.end[0], f(b.end[1])) + b.end[2:]
            if phis:
                for p in b.phis:
                    b.phis[p] = [(q, f(e)) for q, e in b.phis[p]]

    # the bits of each value that matter
    def need(self, e, mask, want):
        k = e[0]
        if k == 'v':
            if mask & ~want.get(e[1], 0):
                want[e[1]] = want.get(e[1], 0) | mask
                self.more.add(e[1])
        elif k == 'op':
            o, a, c = e[1:]
            if o == '&' and c[0] == 'c':
                self.need(a, mask & c[1], want)
            elif o in ('&', '|', '^'):
                self.need(a, mask, want)
                self.need(c, mask, want)
            elif o in ('+', '-', '*'):
                self.need(a, low(mask), want)
                self.need(c, low(mask), want)
            elif o == '<<' and c[0] == 'c':
                self.need(a, low(mask) >> c[1], want)
            elif o == '>>u' and c[0] == 'c':
                self.need(a, (mask << c[1]) & FULL, want)
            elif mask:
                self.need(a, FULL, want)
                self.need(c, FULL, want)
        elif k in ('zx', 'sx'):
            m = (1 << e[1]) - 1
            if k == 'sx' and mask & ~m:
                mask |= 1 << (e[1] - 1)
            self.need(e[2], mask & m, want)
        elif k == 'cmp':
            m = (1 << e[2]) - 1
            self.need(e[3], m, want)
            self.need(e[4], m, want)
        else:
            for x in kids(e):
                self.need(x, FULL, want)

    def less(self, e, mask):
        """the expression, only right in those bits"""
        k = e[0]
        if k == 'junk':
            return C(0)
        if not mask and k not in ('call',) and not has_call(e):
            return C(0)
        if k == 'c':
            return e if e[1] == FULL and mask == FULL else C(e[1] & mask) if mask not in (0xFF, 0xFFFF) else C(e[1] & mask)
        if k == 'op':
            o, a, c = e[1:]
            if o == '&' and c[0] == 'c':
                a = self.less(a, mask & c[1])
                if mask & ~c[1] == 0:
                    return a
                if a[0] == 'm' and (c[1] & mask) == (1 << a[1]) - 1 & mask and a[1] < 32:
                    return a
                return op('&', a, C(c[1] & mask) if mask != FULL else c)
            if o == '|':
                a, c = self.less(a, mask), self.less(c, mask)
                return op('|', a, c)
            if o in ('&', '^'):
                return op(o, self.less(a, mask), self.less(c, mask))
            if o in ('+', '-', '*'):
                a, c = self.less(a, low(mask)), self.less(c, low(mask))
                if c[0] == 'c' and low(mask) != FULL:
                    c = C(signed(c[1], mask.bit_length()))
                return op(o, a, c)
            if o == '<<' and c[0] == 'c':
                return op('<<', self.less(a, low(mask) >> c[1]), c)
            if o == '>>u' and c[0] == 'c':
                a = self.less(a, (mask << c[1]) & FULL)
                if a[0] == 'op' and a[1] == '<<' and a[3] == c and False:
                    return a[2]
                return op('>>u', a, c)
            return op(o, self.less(a, FULL), self.less(c, FULL))
        if k == 'zx':
            m = (1 << e[1]) - 1
            a = self.less(e[2], mask & m)
            return a if not mask & ~m else zx(e[1], a)
        if k == 'sx':
            m = (1 << e[1]) - 1
            if not mask & ~m:
                return self.less(e[2], mask)
            return sx(e[1], self.less(e[2], (mask & m) | 1 << (e[1] - 1)))
        if k == 'cmp':
            m = (1 << e[2]) - 1
            a, c = self.less(e[3], m), self.less(e[4], m)
            if e[4] == ('c', 0) and e[1] in ('e', 'ne') and a[0] == 'cmp':
                return a if e[1] == 'ne' else negate(a)
            return ('cmp', e[1], e[2], a, c)
        return rebuild(e, lambda x: self.less(x, FULL))

    def wanted(self):
        want, self.more = {}, set()
        where = {}
        for b in self.order:
            for s in b.stmts:
                if s[0] == 'def':
                    where[s[1]] = s[2]
                    if has_call(s[2]):
                        self.need(s[2], 0, want)
                else:
                    self.need(s[2], FULL, want)
                    self.need(s[3], (1 << s[1]) - 1, want)
            for p, args in b.phis.items():
                where[p] = args
            if b.end[0] == 'ret' and b.end[1]:
                self.need(b.end[1], self.returns, want)
            elif b.end[0] in ('if', 'switch'):
                self.need(b.end[1], FULL, want)
        while self.more:
            v = self.more.pop()
            w = where.get(v)
            if isinstance(w, list):
                for _, e in w:
                    self.need(e, want[v], want)
            elif w:
                self.need(w, want[v], want)
        self.want = want
        for b in self.order:
            out = []
            for s in b.stmts:
                if s[0] == 'store':
                    out.append(('store', s[1], self.less(s[2], FULL), self.less(s[3], (1 << s[1]) - 1)))
                elif has_call(s[2]):
                    out.append(('def', s[1], self.less(s[2], want.get(s[1], 0) or 1)))
                elif want.get(s[1]):
                    out.append(('def', s[1], self.less(s[2], want[s[1]])))
            b.stmts = out
            b.phis = {p: [(q, self.less(e, want[p])) for q, e in a] for p, a in b.phis.items() if want.get(p)}
            if b.end[0] == 'ret' and b.end[1]:
                b.end = ('ret', self.less(b.end[1], self.returns))
            elif b.end[0] in ('if', 'switch'):
                b.end = (b.end[0], self.less(b.end[1], FULL)) + b.end[2:]

    def inline(self):
        """what's used once goes where it's used"""
        uses, place = {}, {}

        def note(e, b, n):
            for v in variables(e):
                uses[v] = uses.get(v, 0) + 1
                place[v] = (b, n)
        for b in self.order:
            for n, s in enumerate(b.stmts):
                for e in s[2:]:
                    note(e, b, n)
            if b.end[0] in ('ret', 'if', 'switch') and b.end[1]:
                note(b.end[1], b, len(b.stmts))
            for p, args in b.phis.items():
                for q, e in args:
                    note(e, q, len(q.stmts) + 1)
        what = {}
        for b in self.order:
            gone = set()
            for n, s in enumerate(b.stmts):
                if s[0] != 'def':
                    continue
                v, e = s[1], s[2]
                if uses.get(v, 0) != 1:
                    continue
                to, at = place[v]
                if pure(e):
                    what[v] = e
                    gone.add(n)
                elif to is b and self.clear(b, n, at, e, v):
                    what[v] = e
                    gone.add(n)
                    break                       # one at a time: the order matters
            if gone:
                b.stmts = [s for n, s in enumerate(b.stmts) if n not in gone]
                self.replace(what)
                return self.inline()

    def clear(self, b, n, at, e, v):
        """whether what's between leaves the value the same"""
        calls = has_call(e)
        loads = [(x[2], x[1] // 8) for x in walk(e) if x[0] == 'm']
        for s in b.stmts[n + 1:at]:
            if any(has_call(x) for x in s[2:]):
                return False
            if calls:
                return False
            if s[0] == 'store' and any(may_touch(s[2], s[1] // 8, a, k) for a, k in loads):
                return False
        if calls:                               # into what has nothing else that could change
            if at < len(b.stmts):
                s = b.stmts[at]
                parts = s[2:]
            elif at == len(b.stmts):
                parts = (b.end[1],)
            else:
                return False
            for x in parts:
                for y in walk(x):
                    if y[0] == 'm' or (y[0] == 'call'):
                        return False
            return True
        if at < len(b.stmts):                   # a call in the same statement as a load is after it
            return not any(has_call(x) and ('v', v) not in self.in_call(x) for x in b.stmts[at][2:])
        if at == len(b.stmts):
            return not has_call(b.end[1]) or ('v', v) in self.in_call(b.end[1])
        return True

    def in_call(self, e):
        out = set()
        for x in walk(e):
            if x[0] == 'call':
                for y in kids(x):
                    out.update(walk(y))
        return out


class Tool:
    def __init__(self):
        self.img = Image(os.path.join(ROOT, 'gamefiles', 'MMXRUN.EXE'))
        self.gen = Gen(self.img)
        self.gen.trace()
        self.gen.sweep()
        self.gen.clean()
        self.syms = self.gen.symbols
        self.known = {}
        self.arity = {}

    def arguments(self, va):
        """how many a routine takes, and the bits of each that count"""
        if va in self.known:
            return self.known[va]
        if va not in self.arity:
            self.arity[va] = 0
            r = Routine.__new__(Routine)
            r.t, r.va, r.names, r.count = self, va, {}, 0
            n = 0
            seen, todo = set(), [va]
            ins = self.gen.ins
            sp = {va: (0, None)}
            while todo:                         # as frames(), only for the arguments
                v = todo.pop()
                s, bp = sp[v]
                while v in ins and v not in seen:
                    seen.add(v)
                    i = ins[v]
                    m, o = i.mnemonic, i.op_str
                    for w in re.findall(r'\[[^\]]*\]', o):
                        _, base, index, scale, k = r.operand(w)
                        f = s if base == 'esp' else bp if base == 'ebp' else None
                        if f is not None and f + k > 0:
                            n = max(n, (f + k) // 4)
                    if m == 'push':
                        s -= 4
                    elif m == 'pop':
                        s += 4
                    elif m == 'enter':
                        s -= 4
                        bp = s
                        s -= int(o.split(',')[0], 0)
                    elif m == 'mov' and o == 'ebp, esp':
                        bp = s
                    elif m == 'leave':
                        s, bp = bp + 4, None
                    elif m in ('add', 'sub') and o.startswith('esp, '):
                        s += int(o[5:], 0) * (1 if m == 'add' else -1)
                    elif m in ('add', 'sub') and o.startswith('ebp, ') and bp is not None:
                        bp += int(o[5:], 0) * (1 if m == 'add' else -1)
                    k, t = branch(i)
                    if k in ('jmp', 'jcc') and t not in seen:
                        sp[t] = (s, bp)
                        todo.append(t)
                    if ends_flow(i):
                        break
                    v += i.size
            self.arity[va] = n
        return self.arity[va], [FULL] * self.arity[va]



# ------------------------------------------------------------------ back to C

class Shape:
    """a routine's blocks as ifs, loops and switches. Nodes: ('s', text) ('set', var, e) ('store', ...)
    ('if', e, yes, no) ('while', e, body) ('do', body, e) ('loop', body) ('switch', e, [(values, body)], default)
    ('goto', at) ('label', at) ('break',) ('continue',) ('ret', e)"""
    def __init__(self, r):
        self.r = r
        self.entry = r.order[0]
        self.renumber()
        self.switches()
        self.chains()
        while self.both():
            pass
        self.variables()
        self.ret_copies()
        self.renumber()
        self.trees()
        self.labels = set()
        sys.setrecursionlimit(20000)
        body = self.emit(self.entry, None, (None, None, None))
        self.body = self.loops_nice(self.tidy(body, True))

    def loops_nice(self, body):
        count = lambda b, sets=0: Text.tally(Text, b, sets)
        whole = count(body)
        cases = lambda b: None

        def go(b, tail):
            out = []
            for k, x in enumerate(b):
                x = list(x)
                if x[0] == 'if':
                    x[2], x[3] = go(x[2], 0), go(x[3], 0)
                elif x[0] == 'while':
                    x[2] = go(x[2], 0)
                elif x[0] == 'switch':
                    x[2], x[3] = [(ks, go(c, 0)) for ks, c in x[2]], go(x[3], 0)
                    v = x[1][2] if x[1][0] == 'zx' else x[1]            # v = y - k; switch (v)
                    if out and out[-1][0] == 'set' and v == ('v', out[-1][1]) and whole.get(v[1]) == 1 and x[1][0] == 'zx':
                        y = out[-1][2]
                        n = x[1][1]
                        if y[0] == 'op' and y[1] == '+' and y[3][0] == 'c' and not has_call(y):
                            f = -y[3][1] & ((1 << n) - 1)
                            y = y[2]
                            if f < 0x100:
                                x[1] = y if Text.fits(y, n) else zx(n, y)
                                x[2] = [([(q + f) & ((1 << n) - 1) for q in ks], c) for ks, c in x[2]]
                                out.pop()
                elif x[0] == 'do':
                    x[1] = go(x[1], 0)
                    if len(x) == 4:
                        v = x[3]
                        first = out[-1] if out else None
                        inside = count([('do', x[1], x[2])]).get(v, 0)
                        if inside != whole.get(v, 0):           # it's read after the loop too: as it was
                            c = x[2]
                            y = x[1][-1]
                            out.append(('while', C(1), x[1][:-1] + [('if', negate(('cmp', c[1], c[2], y[2], c[4])), [('break',)], []), y]))
                            continue
                        x = x[:3]
                        n = x[2][4]
                        if first and first[0] == 'set' and first[1] == v and n[0] == 'c' and first[2][0] == 'c' and x[2][1] == 'ne' \
                                and first[2] != n:
                            x = ['while', x[2], x[1]]
                out.append(tuple(x))
            return out
        return go(body, 1)

    def renumber(self):
        out, seen = [], set()

        def succs(b):
            e = b.end
            if e[0] == 'switch':
                b.succs = list(dict.fromkeys(list(e[2].values()) + ([e[3]] if e[3] else [])))
            return b.succs
        stack = [(self.entry, iter(succs(self.entry)))]
        seen.add(self.entry)
        while stack:
            b, it = stack[-1]
            for x in it:
                if x not in seen:
                    seen.add(x)
                    stack.append((x, iter(succs(x))))
                    break
            else:
                out.append(b)
                stack.pop()
        self.order = out[::-1]
        self.n = {b: k for k, b in enumerate(self.order)}
        for b in self.order:
            b.preds = []
        for b in self.order:
            for s in b.succs:
                b_in = s.preds
                b_in.append(b)
        for b in self.order:
            for p in b.phis:
                b.phis[p] = [(q, e) for q, e in b.phis[p] if q in b.preds]

    def bare(self, b):
        return not b.stmts and not b.phis and len(b.preds) == 1

    def move_edge(self, to, old, new):
        """to's values from old come from new now; False if new has others for it"""
        for p, args in to.phis.items():
            was = [e for q, e in args if q is old]
            have = [e for q, e in args if q is new]
            if have and was and have[0] != was[0]:
                return False
        for p, args in to.phis.items():
            was = [e for q, e in args if q is old]
            have = [e for q, e in args if q is new]
            to.phis[p] = [(q, e) for q, e in args if q is not old] + ([] if have else [(new, was[0])])
        return True

    def switches(self):
        """the range check before a jump table"""
        for b in self.order:
            if b.end[0] == 'if' and b.end[1][0] == 'cmp' and b.end[1][1] in ('a', 'be') and b.end[1][4][0] == 'c':
                yes = b.end[1][1] == 'a'
                other, s = b.succs if yes else b.succs[::-1]
                if s.end[0] == 'switch' and s.end[3] is None and self.bare(s) and s.end[1] == b.end[1][3]:
                    if any(x is other for x in s.end[2].values()) and not self.move_edge(other, s, b):
                        continue
                    for x in set(s.end[2].values()):
                        if x is not other:
                            self.move_edge(x, s, b)
                    top = b.end[1][4][1]
                    b.end = ('switch', s.end[1], {k: x for k, x in s.end[2].items() if k <= top and x is not other}, other)
        self.renumber()

    def chains(self):
        """a tree of compares of one thing with numbers is a switch"""
        for b in self.order:
            if b not in self.n or b.end[0] != 'if':
                continue
            c = b.end[1]
            if c[0] != 'cmp' or c[4][0] != 'c' or has_call(c):
                continue
            tree, todo = [b], [b]
            while todo:
                x = todo.pop()
                for s in x.succs:
                    d = s.end[1] if s.end[0] == 'if' else None
                    if d and s not in tree and self.bare(s) and d[0] == 'cmp' and d[2:4] == c[2:4] and d[4][0] == 'c':
                        tree.append(s)
                        todo.append(s)
            if len(tree) < 3:
                continue
            bits = c[2]
            top = 1 << bits
            cuts = {0, top >> 1}
            for x in tree:
                k = x.end[1][4][1] & (top - 1)
                cuts |= {k, (k + 1) & (top - 1)}
            cuts = sorted(cuts) + [top]

            def leaf(v):
                x = b
                while True:
                    _, rel, _, _, k = x.end[1]
                    k = k[1] & (top - 1)
                    sv, sk = signed(v, bits), signed(k, bits)
                    hit = {'e': v == k, 'ne': v != k, 'l': sv < sk, 'le': sv <= sk, 'g': sv > sk, 'ge': sv >= sk,
                           'b': v < k, 'be': v <= k, 'a': v > k, 'ae': v >= k}[rel]
                    s = x.succs[0 if hit else 1]
                    if s not in tree:
                        return x, s
                    x = s
            parts = [(lo, hi, *leaf(lo)) for lo, hi in zip(cuts, cuts[1:])]
            size = {}
            for lo, hi, x, s in parts:
                size[s] = size.get(s, 0) + hi - lo
            default = max(size, key=lambda s: size[s])
            cases = {}
            if sum(hi - lo for lo, hi, x, s in parts if s is not default) > 40:
                continue
            for lo, hi, x, s in parts:
                if s is not default:
                    for v in range(lo, hi):
                        cases[v] = s
            if len(cases) < 3:
                continue
            leaves = {(x, s) for x in tree for s in x.succs if s not in tree}
            same = True
            for s in {s for _, s in leaves}:
                for p, args in s.phis.items():
                    if len({repr(e) for q, e in args if q in tree}) > 1:
                        same = False
            if not same:
                continue
            for s in {s for _, s in leaves}:
                for p, args in s.phis.items():
                    e = [e for q, e in args if q in tree][0]
                    s.phis[p] = [(q, x) for q, x in args if q not in tree] + [(b, e)]
            b.end = ('switch', zx(bits, c[3]) if bits < 32 else c[3], cases, default)
            self.renumber()

    def both(self):
        """a && b, a || b"""
        for b in self.order:
            if b.end[0] != 'if':
                continue
            for k in (0, 1):
                s = b.succs[k]
                if s.end[0] != 'if' or not self.bare(s) or s is b:
                    continue
                other = b.succs[1 - k]
                for j in (0, 1):
                    if s.succs[j] is other and s.succs[1 - j] is not other:
                        if not self.move_edge(other, s, b):
                            continue
                        last = s.succs[1 - j]
                        self.move_edge(last, s, b)
                        # to s when: b's condition is (k == 0); then to last when s's is (j == 1)
                        x = b.end[1] if k == 0 else negate(b.end[1])
                        y = s.end[1] if j == 1 else negate(s.end[1])
                        b.end = ('if', ('and', x, y))
                        b.succs = [last, other]
                        if other in (b.succs[0],):
                            b.end, b.succs = ('go',), [other]
                        self.renumber()
                        return True
        return False

    # ---------------------------------------- variables
    def variables(self):
        r = self.r
        live_in, live_out = {b: set() for b in self.order}, {b: set() for b in self.order}
        uses = {}
        for b in self.order:                    # what's read of each statement
            uses[b] = [set(v for e in s[2:] for v in variables(e)) for s in b.stmts]
            uses[b].append(set(variables(b.end[1])) if b.end[0] in ('if', 'switch', 'ret') and b.end[1] else set())
        fixed = {'at'}
        again = True
        while again:
            again = False
            for b in reversed(self.order):
                out = set()
                for s in b.succs:
                    out |= live_in[s] - set(s.phis)
                    for p, args in s.phis.items():
                        for q, e in args:
                            if q is b:
                                out |= set(variables(e))
                live = set(out) | uses[b][-1]
                for s, u in zip(reversed(b.stmts), reversed(uses[b][:-1])):
                    if s[0] == 'def':
                        live.discard(s[1])
                    live |= u
                live |= set(b.phis)
                if live != live_in[b] or out != live_out[b]:
                    live_in[b], live_out[b] = live, out
                    again = True
        clash = {}

        def meet(x, others):
            for y in others:
                if y != x:
                    clash.setdefault(x, set()).add(y)
                    clash.setdefault(y, set()).add(x)
        for b in self.order:
            live = set(live_out[b]) | uses[b][-1]
            for s, u in zip(reversed(b.stmts), reversed(uses[b][:-1])):
                if s[0] == 'def':
                    meet(s[1], live)
                    live.discard(s[1])
                live |= u
            for p in b.phis:
                meet(p, live_in[b] | live)
            # the values going out are set at the end, with all that lives on
            for s in b.succs:
                for p in s.phis:
                    meet(p, live_in[s] - set(s.phis))
        group = {}

        def of(v):
            return group.setdefault(v, [v])

        def join(x, y):
            gx, gy = of(x), of(y)
            if gx is gy:
                return
            if any(b in clash.get(a, ()) for a in gx for b in gy):
                return
            if fixed & set(gx + gy):
                return
            if sum(re.match(r'^a\d+$', v) is not None for v in gx + gy) > 1:
                return
            gx += gy
            for v in gy:
                group[v] = gx
        for b in self.order:
            for p, args in b.phis.items():
                for q, e in args:
                    if e[0] == 'v':
                        join(p, e[1])
        for b in self.order:                    # x = x + 1
            for p, args in b.phis.items():
                for q, e in args:
                    for v in variables(e):
                        if v not in clash.get(p, ()) and e[0] == 'op' and e[2] == ('v', v):
                            join(p, v)
        name = {}
        self.groups = {}

        def rep(v):
            g = of(v)
            k = g[0]
            for a in g:
                if re.match(r'^a\d+$', a):
                    k = a
            self.groups[k] = g
            return k
        f = lambda e: ('v', rep(e[1])) if e[0] == 'v' and e[1] != 'at' else rebuild(e, f)
        extra = 0
        edges = {}
        for b in self.order:
            for q in b.preds:
                copies = []
                for p, args in b.phis.items():
                    for x, e in args:
                        if x is q:
                            e = f(e)
                            if e != ('v', rep(p)):
                                copies.append((rep(p), e))
                if copies:
                    edges[q, b] = copies
        for b in self.order:
            b.stmts = [('set', rep(s[1]), f(s[2])) if s[0] == 'def' else ('store', s[1], f(s[2]), f(s[3])) for s in b.stmts]
            b.stmts = [s for s in b.stmts if not (s[0] == 'set' and s[2] == ('v', s[1]))]
            if b.end[0] in ('if', 'switch') or (b.end[0] == 'ret' and b.end[1]):
                b.end = (b.end[0], f(b.end[1])) + b.end[2:]
            b.phis = {}
        for (q, b), copies in edges.items():
            out = []
            while copies:                       # all at once: what's still read later is set later
                for c in copies:
                    if not any(c[0] in variables(d[1]) for d in copies if d is not c):
                        out.append(('set',) + c)
                        copies.remove(c)
                        break
                else:
                    c = copies[0]
                    extra += 1
                    t = 'x%d' % extra
                    self.groups[t] = [t]
                    out.append(('set', t, ('v', c[0])))
                    g = lambda e: ('v', t) if e == ('v', c[0]) else rebuild(e, g)
                    copies = [(d[0], g(d[1])) for d in copies]
            if len(q.succs) == 1:
                q.stmts += out
            else:
                m = Block(-1 - len(self.order) - extra)
                extra += 1
                m.stmts, m.end, m.succs = out, ('go',), [b]
                q.succs = [m if x is b else x for x in q.succs]
                if q.end[0] == 'switch':
                    q.end = ('switch', q.end[1], {k: m if x is b else x for k, x in q.end[2].items()}, m if q.end[3] is b else q.end[3])
        self.renumber()

    def ret_copies(self):
        again = True
        while again:
            again = False
            for b in self.order:
                if b.end[0] == 'ret' and len(b.preds) > 1 and len(b.stmts) <= 1 and (len(b.preds) <= 4 or not b.stmts):
                    for q in list(b.preds)[1:]:
                        m = Block(b.at)
                        m.stmts, m.end, m.succs = [tuple(list(s)) for s in b.stmts], b.end, []
                        q.succs = [m if x is b else x for x in q.succs]
                        if q.end[0] == 'switch':
                            q.end = ('switch', q.end[1], {k: m if x is b else x for k, x in q.end[2].items()}, m if q.end[3] is b else q.end[3])
                    self.renumber()
                    again = True
                    break

    # ---------------------------------------- loops, and what comes after what
    def trees(self):
        order, n = self.order, self.n
        dom = {self.entry: self.entry}
        again = True
        while again:
            again = False
            for b in order[1:]:
                d = None
                for p in b.preds:
                    if p in dom:
                        if d is None:
                            d = p
                        else:
                            x, y = d, p
                            while x is not y:
                                while n[x] > n[y]:
                                    x = dom[x]
                                while n[y] > n[x]:
                                    y = dom[y]
                            d = x
                if dom.get(b) is not d:
                    dom[b] = d
                    again = True
        self.dom = dom

        def above(a, b):
            while True:
                if a is b:
                    return True
                if b is self.entry:
                    return False
                b = dom[b]
        self.loops = {}
        odd = set()
        for b in order:
            for s in b.succs:
                if n[s] <= n[b]:
                    if not above(s, b):         # into the middle of a loop: a goto
                        odd.add(s)
                        continue
                    body = self.loops.setdefault(s, {s})
                    todo = [b]
                    while todo:
                        x = todo.pop()
                        if x not in body:
                            body.add(x)
                            todo += x.preds
        self.after = {h: [] for h in self.loops}
        self.merges = {b: [] for b in order}
        self.placed = set()
        kept = {}
        for m in order[1:]:
            ways = sum(1 for p in m.preds if n[p] < n[m] or m in odd)
            d = dom[m]
            out = [h for h in self.loops if d in self.loops[h] and m not in self.loops[h]]
            if out:
                h = min(out, key=lambda h: n[h])            # the outermost it leaves
                ends = [x for x in self.loops[h] if h in x.succs]
                if ways > 1 or d is h or d in ends:
                    self.after[h].append(m)
                    self.placed.add(m)
                else:
                    kept.setdefault(h, []).append(m)
            elif ways > 1:
                self.merges[d].append(m)
                self.placed.add(m)

        size = {b: 1 + len(b.stmts) for b in order}     # with all that's below it
        for b in reversed(order[1:]):
            size[dom[b]] += size[b]
        for h, ms in kept.items():                      # a loop's way out goes after it, not in it
            m = max(ms, key=lambda m: size[m])
            if not self.after[h] and size[m] > 3:
                self.after[h].append(m)
                self.placed.add(m)

    def emit(self, b, follow, ctx):
        out = [('label', b)]
        if b in self.loops:
            after = self.after[b]
            nxt = after[0] if after else follow
            body = self.node(b, b, (b, nxt, nxt))
            out.append(('loop', body))
            return out + self.chain(after, follow, ctx)
        return out + self.node(b, follow, ctx)

    def chain(self, blocks, follow, ctx):
        out = []
        for k, m in enumerate(blocks):
            out += self.emit(m, blocks[k + 1] if k + 1 < len(blocks) else follow, ctx)
        return out

    def node(self, b, follow, ctx):
        merges = self.merges[b]
        nxt = merges[0] if merges else follow
        out = list(b.stmts)
        e = b.end
        if e[0] == 'ret':
            out.append(('ret', e[1]))
        elif e[0] == 'go':
            out += self.jump(b.succs[0], nxt, ctx)
        elif e[0] == 'if':
            out.append(('if', e[1], self.jump(b.succs[0], nxt, ctx), self.jump(b.succs[1], nxt, ctx)))
        else:
            groups = {}
            for k, x in e[2].items():
                if x is not e[3]:
                    groups.setdefault(x, []).append(k)
            inside = (ctx[0], None, nxt)
            cases = []
            for x, ks in sorted(groups.items(), key=lambda g: min(g[1])):
                cases.append((sorted(ks), self.jump(x, nxt, inside)))
            default = self.jump(e[3], nxt, inside) if e[3] else []
            out.append(('switch', e[1], cases, default))
        return out + self.chain(merges, follow, ctx)

    def jump(self, t, nxt, ctx):
        if t is nxt:
            return []
        if t is ctx[0]:
            return [('continue',)]
        if t is ctx[2]:
            return [('break',)]
        if t in self.placed or t in self.loops and self.n[t] and t not in self.unplaced(t):
            self.labels.add(t)
            return [('goto', t)]
        return self.emit(t, nxt, ctx)

    def unplaced(self, t):
        """a loop's head that only one block comes to from outside is written there"""
        came = getattr(self, 'came', None)
        if came is None:
            came = self.came = set()
        if t in came:
            return ()
        came.add(t)
        return (t,)

    # ---------------------------------------- making it nicer
    @staticmethod
    def leaves(body):
        while body and body[-1][0] == 'label':
            return False
        if not body:
            return False
        x = body[-1]
        if x[0] in ('ret', 'goto', 'break', 'continue'):
            return True
        if x[0] == 'if':
            return Shape.leaves(x[2]) and Shape.leaves(x[3])
        return False

    def tidy(self, body, end=False):
        out = []
        body = [x for x in body if x[0] != 'label' or x[1] in self.labels]
        while end and body and body[-1] == ('ret', None):
            body = body[:-1]
        for k, x in enumerate(body):
            last = end and k == len(body) - 1
            if x[0] == 'if':
                e, yes, no = x[1], self.tidy(x[2], last), self.tidy(x[3], last)
                if not yes and not no:
                    if has_call(e):
                        out.append(('do_', e))
                    continue
                if not yes or (no and self.weight(yes) > 12 * self.weight(no) and False):
                    e, yes, no = negate(e), no, yes
                if no and self.leaves(no) and not self.leaves(yes) or (no and self.leaves(no) and self.weight(no) * 3 < self.weight(yes)):
                    e, yes, no = negate(e), no, yes
                if yes and no and e[0] == 'cmp' and e[1] == 'e' and e[4] == C(0) and not self.leaves(yes) and not self.leaves(no):
                    e, yes, no = negate(e), no, yes
                if no and self.leaves(yes):
                    out.append(('if', e, yes, []))
                    out += no
                else:
                    out.append(('if', e, yes, no))
            elif x[0] == 'loop':
                b = self.tidy(x[1])
                if b and b[-1] == ('continue',):
                    b = b[:-1]
                if b and b[0][0] == 'if' and b[0][2] == [('break',)] and not b[0][3]:
                    out.append(('while', negate(b[0][1]), b[1:]))
                elif len(b) > 1 and self.stepped(b) and not self.continues(b):
                    out.append(self.stepped(b))
                elif b and b[-1][0] == 'if' and b[-1][2] == [('break',)] and not b[-1][3] and not self.continues(b):
                    out.append(('do', b[:-1], negate(b[-1][1])))
                elif len(b) > 1 and b[-1] == ('break',) and b[-2][0] == 'if' and b[-2][2] == [('continue',)] and not b[-2][3] \
                        and not self.continues(b[:-2]):
                    out.append(('do', b[:-2], b[-2][1]))
                else:
                    out.append(('while', C(1), b))
            elif x[0] == 'switch':
                cases = [(ks, self.tidy(b, last)) for ks, b in x[2]]
                default = self.tidy(x[3], last)
                out.append(('switch', x[1], cases, default))
            else:
                out.append(x)
        return out

    def outside(self):
        """how often each variable is read"""
        return self.reads

    @staticmethod
    def stepped(b):
        """...; if (v + k == n) break; v += k: a do-while, the step first"""
        x, y = b[-2], b[-1]
        if x[0] == 'if' and x[2] == [('break',)] and not x[3] and y[0] == 'set' and x[1][0] == 'cmp' and x[1][2] == 32 \
                and x[1][3] == y[2] and y[2][0] == 'op' and y[2][2] == ('v', y[1]) and y[1] not in variables(x[1][4]):
            c = x[1]
            return ('do', b[:-2] + [y], negate(('cmp', c[1], 32, ('v', y[1]), c[4])), y[1])
        return None

    def continues(self, b):
        for x in b:
            if x[0] == 'continue':
                return True
            if x[0] == 'if' and (self.continues(x[2]) or self.continues(x[3])):
                return True
            if x[0] == 'switch' and any(self.continues(c) for _, c in x[2]) or x[0] == 'switch' and self.continues(x[3]):
                return True
        return False

    def weight(self, b):
        n = 0
        for x in b:
            n += 1
            if x[0] == 'if':
                n += self.weight(x[2]) + self.weight(x[3])
            elif x[0] == 'switch':
                n += sum(self.weight(c) for _, c in x[2]) + self.weight(x[3])
            elif x[0] == 'while':
                n += self.weight(x[2])
            elif x[0] == 'do':
                n += self.weight(x[1])
        return n


# ------------------------------------------------------------------ text

KEYWORDS = set('''auto break case char const continue default do double else enum extern float for goto if int long
register return short signed sizeof static struct switch typedef union unsigned void volatile while at obj M now i j
abs rand memset'''.split())
CALL_NAMES = {'layer_render': 'hit', 'spawn_in_view': 'seen', 'spawn_in_view_x': 'seen', 'object_despawn_off': 'gone', 'object_despawn_off_x': 'gone',
              'rand': 'random', 'object_spawn': 'new', 'object_spawn_at': 'new', 'map_attr_at': 'ground', 'sound_play': 'sample',
              'object_hurt_player': 'hurt', 'object_step': 'done', 'map_get_block': 'block', 'hitbox_collide': 'touch',
              'music_play': 'song', 'dialog_run': 'said', 'object_aim_dir': 'dir', 'abs_': 'size'}


class Text:
    def __init__(self, tool, shape, name, returns, args):
        self.t, self.s, self.name, self.returns, self.args = tool, shape, name, returns, args
        self.r = shape.r
        self.parts = set()
        self.label_names = {}
        self.uses, self.numbers = set(), set()
        self.objects()
        self.votes = {}
        self.named = self.name_all()
        for turn in (0, 1):                     # the first time for the types
            self.parts = set()
            self.final = turn
            text = self.body(self.s.body, 1)
        self.text = text

    # which variables are objects, by the fields used
    def objects(self):
        off, defs, frames = {}, {}, set()

        def see(e, address=False):
            if e[0] == 'm':
                terms, k = split_sum(e[2])
                for x in terms:
                    if x[0] == 'v':
                        off.setdefault(x[1], []).append(k if k < 0x80000000 else k - (1 << 32))
            for x in kids(e):
                see(x)

        def go(body):
            for x in body:
                k = x[0]
                if k == 'set':
                    see(x[2])
                    defs.setdefault(x[1], []).append(x[2])
                elif k == 'store':
                    see(('m', x[1], x[2]))
                    see(x[3])
                elif k in ('if', 'while', 'switch', 'ret', 'do_') and x[1]:
                    see(x[1])
                if k == 'if':
                    go(x[2]); go(x[3])
                elif k == 'while':
                    go(x[2])
                elif k == 'do':
                    go(x[1]); see(x[2])
                elif k == 'switch':
                    for _, c in x[2]:
                        go(c)
                    go(x[3])
        go(self.s.body)
        self.defs = defs
        self.is_object = set()
        for v, ks in off.items():
            good = sum(1 for k in ks if k % OBJ in FIELDS and -OBJ * 40 <= k < OBJ * 60)
            if good >= max(1, len(ks) * 0.7) and v != 'at' and not (len(set(ks)) == 1 and ks[0] == 0):
                self.is_object.add(v)

    def fresh(self, want):
        want = re.sub(r'\W', '_', want.lower())
        if want[:1].isdigit() or not want:
            want = 'n' + want
        if want in KEYWORDS or want in self.t.all_names or re.match(r'^(part|a|b|c|x|v|r)\d*$', want):
            want += '_'
        n, k = want, 1
        while n in self.taken:
            k += 1
            n = '%s%s%d' % (want, '' if want[-1:] != '_' and not want[-1:].isdigit() else 'n', k)
        self.taken.add(n)
        return n

    def name_all(self):
        self.taken = set()
        names = {'at': 'at'}
        for k in range(self.args):
            v = 'a%d' % k
            if k == 0:
                names[v] = 'obj' if v in self.is_object or self.t.updates(self.name) else 'a'
            else:
                names[v] = 'other' if v in self.is_object else 'abcdefgh'[k]
            while names[v] in self.taken:
                names[v] += '2'
            self.taken.add(names[v])
        counters = iter('ijkmnpq')
        for v, es in self.defs.items():
            if v in names:
                continue
            steps = any(e[0] == 'op' and e[1] == '+' and e[2] == ('v', v) and e[3] in (C(1), C(-1)) for e in es)
            starts = any(e[0] == 'c' for e in es)
            if steps and starts and v not in self.is_object:
                c = next(counters, None)
                if c:
                    self.taken.add(c)
                    names[v] = c
                    continue
            want = None
            for e in es:
                want = want or self.hint(e, v in self.is_object)
            names[v] = self.fresh(want or ('part_' if v in self.is_object else 'n'))
        for g in self.s.groups:
            if g not in names:
                names[g] = self.fresh('n')
        return names

    def hint(self, e, self_object=False):
        while e[0] in ('zx', 'sx'):
            e = e[2]
        if e[0] == 'op' and e[3][0] == 'c':
            e = e[2]
            while e[0] in ('zx', 'sx'):
                e = e[2]
        if e[0] == 'call' and not isinstance(e[1], tuple):
            n = self.t.name_of(e[1])
            return CALL_NAMES.get(n, 'got')
        if e[0] == 'm':
            terms, k = split_sum(e[2])
            if not terms:
                n = self.t.names.get(k)
                if n:
                    return n.lower()
                if k and (k - 0x2AFE67) in FIELDS:
                    return 'player_' + FIELDS[k - 0x2AFE67]
                return None
            if ('v', 'at') in terms and self_object:
                return 'part_'
            if len(terms) == 1 and terms[0][0] == 'v' and k < 0x3000 and k % OBJ in FIELDS:
                return FIELDS[k % OBJ]
        return None

    # -------------------------------------------------------- expressions: text, 'i' or 'u', how tight
    def num(self, n, hexed=False):
        s = signed(n)
        if hexed and n < 10:
            hexed = False
        self.numbers.add(n)
        if n in self.t.addresses:
            return self.t.names[n]
        if hexed or n >= 0x100 and n < 0x80000000:
            return '0x%X' % n if n < 0x80000000 or hexed and s < -0x10000 else ('-0x%X' % -s if s < 0 else '0x%X' % s)
        return str(s) if abs(s) < 100 else ('0x%X' % s if s > 0 else '-0x%X' % -s)

    def x(self, e, want=None):
        """text and type; want 'i' or 'u' if the sign matters"""
        s, ty, tight = self.raw(e, want)
        if want and ty != want and ty != 'c':
            s, ty, tight = '(%s)%s' % ('int32_t' if want == 'i' else 'uint32_t', self.paren(s, tight, 14)), want, 14
        return s, ty, tight

    @staticmethod
    def paren(s, tight, need):
        return s if tight >= need else '(%s)' % s

    def raw(self, e, want=None):
        k = e[0]
        if k == 'c':
            if e[1] >= 0x80000000 and want == 'u':
                return '0x%Xu' % e[1], 'u', 20
            s = self.num(e[1])
            return s, 'c' if e[1] < 0x80000000 or want != 'u' else 'i', 20 if s[0] != '-' else 14
        if k == 'v':
            n = self.named[e[1]]
            v = self.votes.setdefault(e[1], {'i': 0, 'u': 0})
            if want and not self.final:
                v[want] += 1
            return n, self.kind(e[1]), 20
        if k == 'm':
            size = e[1]
            if size == 32:
                sg = want or self.field_sign(e[2])
                return '%s(%s)' % ('I32' if sg == 'i' else 'U32', self.address(e[2], 32)), sg, 20
            return 'U%d(%s)' % (size, self.address(e[2], size)), 'i', 20
        if k == 'sx':
            if e[2][0] == 'm' and e[2][1] == e[1]:
                return 'I%d(%s)' % (e[1], self.address(e[2][2], e[1])), 'i', 20
            s, _, t = self.x(e[2])
            return '(int%d_t)%s' % (e[1], self.paren(s, t, 14)), 'i', 14
        if k == 'zx':
            s, _, t = self.x(e[2])
            return '(uint%d_t)%s' % (e[1], self.paren(s, t, 14)), 'i', 14
        if k == 'cmp':
            return self.compare(e)
        if k in ('and', 'or'):
            me = 4 if k == 'and' else 3
            a, c = self.cond(e[1]), self.cond(e[2])
            f = lambda z: self.paren(z[0], z[1], me if z[1] == me else 6)
            return '%s %s %s' % (f(a), '&&' if k == 'and' else '||', f(c)), 'i', me
        if k == 'not':
            s, _, t = self.x(e[1])
            return '!' + self.paren(s, t, 14), 'i', 14
        if k == 'call':
            return self.call(e)
        if k == 'junk':
            return '0', 'c', 20
        if k == 'g':
            return e[1], 'i', 20
        o, a, c = e[1:]
        if o in ('/', '%'):
            s, _, t = self.x(a, 'i')
            z, _, u = self.x(c, 'i')
            return '%s %s %s' % (self.paren(s, t, 13), o, self.paren(z, u, 14)), 'i', 13
        if o in ('>>', '>>u'):
            s, ty, t = self.x(a, 'i' if o == '>>' else 'u')
            z, _, u = self.x(c)
            return '%s >> %s' % (self.paren(s, t, 13), self.paren(z, u, 13)), 'i' if o == '>>' else 'u', 11
        if o == '+' and c[0] == 'c' and signed(c[1]) < 0 and c[1] not in self.t.addresses:
            s, ty, t = self.x(a)
            self.numbers.add(c[1])
            return '%s - %s' % (self.paren(s, t, 12), self.num(-c[1] & FULL)), 'i' if ty == 'c' else ty, 12
        if o == '+' and (self.looks_address(e) or self.is_frame(e)):
            return self.address(e, 0), 'u', 12
        me = {'+': 12, '-': 12, '*': 13, '<<': 11, '&': 8, '|': 6, '^': 7}[o]
        s, ty, t = self.x(a)
        if o == '-' and a == C(0):
            z, tz, u = self.x(c)
            return '-' + self.paren(z, u, 14), 'i' if tz == 'c' else tz, 14
        if c[0] == 'c' and o in '&|^':
            self.numbers.add(c[1])
            inv = ~c[1] & FULL
            z, tz, u = ('~%s' % self.num(inv, True), 'i', 14) if c[1] >= 0x80000000 and inv else (self.num(c[1], True), 'c', 20)
        elif c[0] == 'c' and o == '*' and c[1] in (0x58, OBJ):
            z, tz, u = {0x58: 'FRAME_SIZE', OBJ: 'OBJ_SIZE'}[c[1]], 'c', 20
        else:
            z, tz, u = self.x(c)
        lo = me if o not in ('&', '|', '^', '<<') else 13
        if o in '&|^' and t == me:
            lo = me
        s, z = self.paren(s, t, lo), self.paren(z, u, me + 1 if o not in '&|^' else 13)
        return '%s %s %s' % (s, o, z), 'u' if 'u' in (ty, tz) else 'i', me

    @staticmethod
    def is_frame(e):
        terms, k = split_sum(e)
        return 0x28A1C8 <= k < 0x28A1C8 + 0x58 * 900 and (k - 0x28A1C8) % 0x58 == 0 and any(y[0] == 'op' and y[1] == '*' and y[3] == C(0x58) for y in terms)

    def looks_address(self, e):
        terms, k = split_sum(e)
        return bool(terms) and (k in self.t.addresses or (len(terms) == 1 and terms[0][0] == 'v' and terms[0][1] in self.is_object and k >= OBJ))

    def kind(self, v):
        if not self.final or v == 'at':
            return 'u'
        w = self.votes.get(v, {'i': 0, 'u': 0})
        if re.match(r'^a\d+$', v) or v in self.is_object:
            return 'u'
        return 'i' if w['i'] >= w['u'] and v not in self.is_object else 'u'

    def field_sign(self, a):
        terms, k = split_sum(a)
        if terms and (k % OBJ) in FIELDS and FIELDS[k % OBJ] == 'FRAME':
            return 'u'
        return 'i'

    def compare(self, e):
        _, rel, bits, a, c = e
        sg = None if rel in ('e', 'ne') else 'i' if rel in ('l', 'le', 'g', 'ge') else 'u'
        if c == C(0) and rel in ('e', 'ne') and a[0] in ('op', 'cmp', 'call', 'm', 'zx', 'v') and (bits == 32 or self.fits(a, bits)):
            s, _, t = self.x(a)
            return (s, 'i', t) if rel == 'ne' else ('!' + self.paren(s, t, 14), 'i', 14)
        if bits == 32:
            (s, ts, t), (z, tz, u) = self.x(a, sg), self.x(c, sg)
            if sg == 'u' and ts != 'u' and tz != 'u':
                z += 'u' if c[0] == 'c' else ''
        else:
            f = (sx if sg == 'i' else zx)
            if self.fits(a, bits) and sg != 'i':
                f = lambda n, e: e
            s, _, t = self.x(f(bits, a))
            z, _, u = self.x((sx if sg == 'i' else zx)(bits, c))
        me = 9 if rel in ('e', 'ne') else 10
        return '%s %s %s' % (self.paren(s, t, 11), C_OP[rel], self.paren(z, u, 11)), 'i', me

    @staticmethod
    def fits(e, bits):
        """whether it's never more than so many bits"""
        if e[0] == 'm':
            return e[1] <= bits
        if e[0] == 'op' and e[1] == '&':
            return Text.fits(e[2], bits) or Text.fits(e[3], bits)
        if e[0] == 'c':
            return e[1] < 1 << bits
        if e[0] == 'zx':
            return e[1] <= bits
        return e[0] in ('cmp', 'and', 'or', 'not')

    def cond(self, e):
        s, _, t = self.x(e)
        return s, t

    def address(self, e, size):
        terms, k = split_sum(e)
        t = self.t
        if not terms:
            self.uses.add((k, size // 8))
            return t.address_name(k)
        terms = sorted(terms, key=lambda x: (x[0] != 'v' or x[1] not in self.is_object, x[0] != 'v', repr(x)))
        x = terms[0]
        out = []
        rest = list(terms)
        if x[0] == 'v' and x[1] in self.is_object and signed(k) < 0x4000 and signed(k) > -0x3000:
            n, f = divmod(signed(k), OBJ)
            if 0x39 < f < 0x69 and size:
                fs = 'OBJ_BOXES + 0x%X' % (f - 0x39)
            elif f not in FIELDS and size:
                near = [q for q in FIELDS if q in (f - 1, f - 2) and q not in (0x7F,)]
                fs = 'OBJ_%s + %d' % (FIELDS[near[0]], f - near[0]) if near and f != 0 else '0x%X' % f
            else:
                fs = 'OBJ_' + FIELDS[f] if f in FIELDS and (f or size) else '0x%X' % f if f else ''
            base = self.named[x[1]]
            if n and x[1] == 'a0' and n > 0 and f == 0 and not size:
                self.parts.add(n)
                base = 'part%d' % n
            elif n and x[1] == 'a0' and n > 0:
                self.parts.add(n)
                base = 'part%d' % n
            elif n:
                base += ' %s %sOBJ_SIZE' % ('+' if n > 0 else '-', '%d * ' % abs(n) if abs(n) > 1 else '')
            out = [base]
            for y in rest[1:]:
                s, _, u = self.x(y)
                out.append(self.paren(s, u, 12))
            if fs:
                out.append(fs)
            return ' + '.join(out)
        if k >= 0x28A1C8 and k < 0x28A1C8 + 0x58 * 900 and (k - 0x28A1C8) % 0x58 == 0:      # a frame by number
            for y in rest:
                if y[0] == 'op' and y[1] == '*' and y[3] == C(0x58):
                    n = (k - 0x28A1C8) // 0x58
                    s, _, u = self.x(op('+', y[2], C(n))) if n else self.x(y[2])
                    more = [self.paren(*self.x(z)[::2], 12) for z in rest if z is not y]
                    return ' + '.join(['EFFECT_FRAMES'] + more + ['%s * FRAME_SIZE' % self.paren(s, u, 13)])
        near = t.address_name(k) if k >= 0x10000 and k < 0x80000000 else None
        if size and len(terms) == 1 and x[0] == 'm' and x[1] == 32 and 0 < k < OBJ * 3 and k % OBJ in FIELDS and ('v', 'at') in split_sum(x[2])[0]:
            n, f = divmod(k, OBJ)               # a part, by the table of them
            return self.x(x)[0] + (' + %sOBJ_SIZE' % ('%d * ' % n if n > 1 else '') if n else '') + ' + OBJ_' + FIELDS[f]
        if near:
            out.append(near)
        for y in rest:
            s, _, u = self.x(y)
            out.append(self.paren(s, u, 12))
        s = ' + '.join(out)
        if k and not near:
            f = signed(k)
            s += ' %s 0x%X' % ('+' if f > 0 else '-', abs(f))
        return s

    def call(self, e):
        f, args = e[1], e[2]
        a = []
        for x in args:
            s, ty, t = self.x(x)
            a.append(s)
        if isinstance(f, tuple):
            s = self.x(f)[0]
            return ('ASM(%s, %s)' % (s, ', '.join(a)) if a else 'ASM0(%s)' % s), 'u', 20
        n, how, void = self.t.callee(f)
        if how == 'asm':
            return ('ASM(%s, %s)' % (n, ', '.join(a)) if a else 'ASM0(%s)' % n), 'u', 20
        return '%s(%s)' % (n, ', '.join(a)), 'u', 20

    # -------------------------------------------------------- statements
    def body(self, body, d):
        self.declare(body)
        out, k = [], 0
        while k < len(body):
            x = body[k]
            y = body[k + 1] if k + 1 < len(body) else None
            # i = 0; while (i < n) { ... i++; }
            if x[0] == 'set' and y and y[0] == 'while' and y[1] != C(1) and x[1] in variables(y[1]) and y[2] and not has_call(x[2]):
                z = [w for w in y[2] if w[0] == 'set' and w[1] == x[1]]
                step = z[0] if len(z) == 1 else None
                if step and step[2][0] == 'op' and step[2][1] == '+' and step[2][2] == ('v', x[1]) and step[2][3][0] == 'c' \
                        and not self.s.continues(y[2]) and not any(x[1] in self.tally([w]) for w in y[2][y[2].index(step) + 1:]):
                    a, c = self.stmt(x, 0).strip(), self.stmt(step, 0).strip()[:-1]
                    rest = [w for w in y[2] if w is not step]
                    s, braces = self.block(rest, d) if rest else (' {\n%s}' % ('    ' * d), True)
                    line = '%sfor (%s %s; %s)%s%s' % ('    ' * d, a, self.cond(y[1])[0], c, s, '\n' if braces else '')
                    if self.declared.get(x[1]) == id(x) and self.tally(body[k + 2:]).get(x[1]):
                        line = '    ' * d + self.stmt(x, 0) + line.replace(a, ';', 1)
                    out.append(line)
                    k += 2
                    continue
            out.append(self.stmt(x, d))
            k += 1
        return ''.join(out)

    def declare(self, body):
        """a variable set once, used only after it in the same block, is declared there"""
        if not hasattr(self, 'declared'):
            self.declared = {}
            total = self.tally(self.s.body)

            def go(b):
                for k, x in enumerate(b):
                    if x[0] == 'set' and x[1] not in self.declared and not re.match(r'^a\d+$', x[1]):
                        n = self.tally(b[k:]).get(x[1], 0)
                        if n == total.get(x[1], 0) and x[1] not in variables(x[2]):
                            self.declared[x[1]] = id(x)
                for x in b:
                    for c in self.inner(x):
                        go(c)
            go(self.s.body)

    @staticmethod
    def inner(x):
        if x[0] == 'if':
            return [x[2], x[3]]
        if x[0] == 'while':
            return [x[2]]
        if x[0] == 'do':
            return [x[1]]
        if x[0] == 'switch':
            return [c for _, c in x[2]] + [x[3]]
        return []

    def tally(self, body, sets=1):
        n = {}
        inner = Text.inner

        def add(e):
            for v in variables(e):
                n[v] = n.get(v, 0) + 1

        def go(b):
            for x in b:
                if x[0] == 'set':
                    n[x[1]] = n.get(x[1], 0) + sets
                    add(x[2])
                elif x[0] == 'store':
                    add(x[2])
                    add(x[3])
                elif x[0] in ('if', 'while', 'switch', 'do_') or x[0] == 'ret' and x[1]:
                    add(x[1])
                elif x[0] == 'do':
                    add(x[2])
                for c in inner(x):
                    go(c)
        go(body)
        return n

    def block(self, b, d):
        s = self.body(b, d + 1)
        if len(b) == 1 and s.count('\n') == 1 and b[0][0] not in ('label',) and not (b[0][0] == 'set' and self.declared.get(b[0][1]) == id(b[0]) and not self.unused(b[0])):
            return '\n' + s, False
        return ' {\n' + s + '    ' * d + '}', True

    def reads(self):
        if not hasattr(self, '_reads'):
            self._reads = self.tally(self.s.body, 0)
        return self._reads

    def unused(self, x):
        return x[2][0] == 'call' and not self.reads().get(x[1], 0)

    def label(self, b):
        if b not in self.label_names:
            self.label_names[b] = 'L%d' % (len(self.label_names) + 1)
        return self.label_names[b]

    def stmt(self, x, d):
        p = '    ' * d
        k = x[0]
        if k == 'label':
            return '%s:;\n' % self.label(x[1])
        if k in ('break', 'continue'):
            return p + k + ';\n'
        if k == 'goto':
            return p + 'goto %s;\n' % self.label(x[1])
        if k == 'ret':
            back = '{ FREE(FRAME); return%s; }' if self.r.frame else 'return%s;'
            if x[1] is None:
                return p + back % (' 0' if self.returns else '') + '\n'
            s = self.x(x[1])[0]
            if self.r.frame:
                return p + '{ uint32_t r = %s; FREE(FRAME); return r; }\n' % s
            return p + 'return %s;\n' % s
        if k == 'do_':
            return p + self.x(x[1])[0] + ';\n'
        if k == 'set':
            v, e = x[1], x[2]
            if self.unused(x):
                return p + self.x(e)[0] + ';\n'
            n = self.named[v]
            here = self.declared.get(v) == id(x)
            want = self.kind(v)
            if e[0] == 'op' and e[2] == ('v', v) and e[1] in '+-|&^' and not here:
                if e[3] in (C(1), C(-1)) and e[1] == '+':
                    return '%s%s%s;\n' % (p, n, '++' if e[3] == C(1) else '--')
                return p + self.change(n, e) + '\n'
            s = self.x(e, want if e[0] == 'm' else None)[0]
            return '%s%s%s = %s;\n' % (p, ('int32_t ' if want == 'i' else 'uint32_t ') if here else '', n, s)
        if k == 'store':
            size, a, e = x[1:]
            old = ('m', size, a)
            sg = self.field_sign(a) if size == 32 else 'u'
            if size == 32 and (e[0] == 'c' and e[1] >= 0x80000000):
                sg = 'i'
            left = '%s%d(%s)' % ('U' if sg == 'u' else 'I', size, self.address(a, size))
            if e[0] == 'op' and e[2] == old and e[1] in '+-|&^':
                if e[1] == '+' and e[3][0] == 'c' and signed(e[3][1], size) in (1, -1):
                    return '%s%s%s;\n' % (p, left, '++' if signed(e[3][1], size) == 1 else '--')
                return p + self.change(left, e, size) + '\n'
            if e[0] == 'c':
                self.numbers.add(e[1])
                v = signed(e[1], size) if size == 32 else e[1]
                s = self.num(e[1]) if size == 32 else str(v) if v < 100 else '0x%X' % v
            else:
                s = self.x(e)[0]
            return '%s%s = %s;\n' % (p, left, s)
        if k == 'if':
            c = self.cond(x[1])[0]
            s, braces = self.block(x[2], d)
            if not x[3]:
                return '%sif (%s)%s%s' % (p, c, s, '\n' if braces else '')
            if not braces and x[2][-1][0] == 'if':
                s, braces = ' {\n' + self.body(x[2], d + 1) + p + '}', True
            if len(x[3]) == 1 and x[3][0][0] == 'if':
                z = ' ' + self.stmt(x[3][0], d).lstrip()
                return '%sif (%s)%s%selse%s' % (p, c, s, ' ' if braces else p, z)
            z, more = self.block(x[3], d)
            return '%sif (%s)%s%selse%s%s' % (p, c, s, ' ' if braces else p, z, '\n' if more else '')
        if k == 'while':
            s, braces = self.block(x[2], d) if x[2] else (' {\n%s}' % p, True)
            head = 'for (;;)' if x[1] == C(1) else 'while (%s)' % self.cond(x[1])[0]
            return '%s%s%s%s' % (p, head, s, '\n' if braces else '')
        if k == 'do':
            return '%sdo {\n%s%s} while (%s);\n' % (p, self.body(x[1], d + 1), p, self.cond(x[2])[0])
        if k == 'switch':
            out = '%sswitch (%s) {\n' % (p, self.x(x[1])[0])
            for ks, c in x[2] + ([(None, x[3])] if x[3] else []):
                heads = ['case %s:' % (str(v) if v < 100 else '0x%X' % v) for v in ks] if ks else ['default:']
                line = ''
                for h in heads:
                    if len(line) + len(h) > 80:
                        out += p + line.rstrip() + '\n'
                        line = ''
                    line += h + ' '
                line = line.rstrip()
                own = any(y[0] == 'set' and self.declared.get(y[1]) == id(y) and not self.unused(y) for y in c)
                s = self.body(c, d + 1)
                stop = '' if self.s.leaves(c) else p + '    break;\n'
                out += p + line + (' {\n' if own else '\n') + s + stop + (p + '}\n' if own else '')
            return out + p + '}\n'
        raise No('a statement ' + k)

    def change(self, left, e, size=32):
        o, c = e[1], e[3]
        if o in '+-' and c == C(OBJ) and size == 32:
            return '%s %s= OBJ_SIZE;' % (left, o)
        if o == '+' and c[0] == 'c' and signed(c[1], size) < 0:
            self.numbers.add(c[1])
            return '%s -= %s;' % (left, self.num(-signed(c[1], size)))
        if c[0] == 'c' and o in '&|^':
            self.numbers.add(c[1])
            inv = ~c[1] & ((1 << size) - 1)
            if o == '&' and bin(inv).count('1') < bin(c[1]).count('1'):
                return '%s &= ~%s;' % (left, self.num(inv, True))
            return '%s %s= %s;' % (left, o, self.num(c[1], True))
        return '%s %s= %s;' % (left, o, self.x(c)[0])

    def whole(self):
        ret = 'uint32_t' if self.returns else 'void'
        head = '%s %s(%s)\n{\n' % (ret, self.name, ', '.join('uint32_t ' + self.named['a%d' % k] for k in range(self.args)) or 'void')
        out = ''
        for n in sorted(self.parts):
            out += '    uint32_t part%d = %s + %sOBJ_SIZE;\n' % (n, self.named['a0'], '%d * ' % n if n > 1 else '')
        if self.r.frame:
            head = '#define FRAME 0x%X\n' % self.r.frame + head
            out += '    uint32_t at = LOCALS(FRAME);\n    memset(M + at, 0, FRAME);\n'
        rest = {'i': [], 'u': []}
        t = self.reads()
        for v in t:
            if v not in self.declared and v != 'at' and not re.match(r'^a\d+$', v) and any(True for _ in [0]):
                rest[self.kind(v)].append(self.named[v])
        for k, ty in (('i', 'int32_t'), ('u', 'uint32_t')):
            if rest[k]:
                line = '    %s ' % ty
                for n in rest[k]:
                    if len(line) > 90:
                        out += line.rstrip(' ,') + ';\n'
                        line = '    %s ' % ty
                    line += n + ' = 0, '
                out += line.rstrip(' ,') + ';\n'
        if out:
            out += '\n'
        end = ''
        last = self.s.leaves(self.s.body) and self.s.body[-1][0] == 'ret'
        if self.r.frame and not last:
            end += '    FREE(FRAME);\n'
        if self.returns and not last and not self.s.leaves(self.s.body):
            end += '    return 0;\n'
        return head + out + self.text + end + '}\n' + ('#undef FRAME\n' if self.r.frame else '')


class Project(Tool):
    """names, and what's to be written"""
    def __init__(self):
        super().__init__()
        mmx = open(os.path.join(ROOT, 'game', 'mmx.h')).read()
        inc = open(os.path.join(ROOT, 'port', 'engine', 'engine.inc')).read()
        self.game = {}
        for a, n, ret, args in re.findall(r'X\((0x[0-9A-F]+),\s*(\w+),\s*(\w+),\s*\(([^)]*)\)\)', mmx):
            self.game[int(a, 16)] = (n, ret, 0 if args == 'void' else args.count(',') + 1)
        self.engine = {}
        for a, n, ret, args in re.findall(r'X\((0x[0-9A-F]+),\s*(\w+),\s*(\d),\s*\(([^)]*)\)\)', inc):
            self.engine[int(a, 16)] = (n, int(ret), 0 if args == 'void' else args.count(',') + 1)
        for a, (n, ret, k) in list(self.game.items()) + list(self.engine.items()):
            self.known[a] = (k, [FULL] * k)
        self.names, self.addresses, self.new_names = {}, set(), {}
        for n, a in re.findall(r'#define (\w+)\s+(0x[0-9A-Fa-f]+)\b', mmx):
            a = int(a, 16)
            if a >= 0x80000 and a not in self.names and a < 0x3A0000:
                self.names[a] = n
        taken = set(re.findall(r'#define (\w+)', mmx))
        # a set of sprites by the game's own name for its file (match/stages.c loads them)
        sets = {}
        for n, sprites in re.findall(r'SPRITES(?:_FIRST)?\((\w+), \d+, "(\w+)\.FRS"\)',
                                     open(os.path.join(os.path.dirname(os.path.abspath(__file__)), '..', 'match', 'stages.c')).read()):
            sets.setdefault(n, set()).add(sprites)
        sets = {n: s.pop() + '_SET' for n, s in sets.items() if len(s) == 1}
        for a, (n, note) in sorted(self.syms.items()):
            if a >= 0x80000 and a not in self.names:
                m = sets.get(n, n.upper())
                while m in taken or m in ('M', 'LOCALS', 'FREE'):
                    m += '_'
                taken.add(m)
                self.names[a] = m
                self.new_names[m] = a
        self.addresses = set(self.names)
        self.used_names = set()
        funcs = [f for f in self.gen.funcs if 0x4508B <= f < 0x72000 and f in self.gen.ins]
        self.todo = sorted(f for f in funcs if f not in self.game and f not in self.engine)
        self.table = {}
        for k in range(125):
            self.table.setdefault(self.img.u32(0x82E8E + 4 * k), k)
        self.fnames = {}
        for f in self.todo:
            n = self.syms.get(f, (None,))[0]
            self.fnames[f] = n or ('enemy_%02X_update' % self.table[f] if f in self.table else 'sub_%06X' % f)
        self.all_names = set(n for n, *_ in self.game.values()) | set(n for n, *_ in self.engine.values()) | set(self.fnames.values())
        self.returns = {}

    def updates(self, name):
        return name.startswith('enemy_')

    def name_of(self, f):
        return self.syms.get(f, (self.fnames.get(f, 'sub_%06X' % f),))[0]

    def callee(self, f):
        if f in self.game:
            return self.game[f][0], 'c', self.game[f][1] == 'void'
        if f in self.engine:
            return 'e_' + self.engine[f][0], 'c', not self.engine[f][1]
        if f in self.fnames and f in self.good:
            return self.fnames[f], 'c', not self.returns.get(f)
        n = self.syms.get(f, (None,))[0]
        return ('0x%06X /* %s */' % (f, n) if n else '0x%06X' % f), 'asm', False

    def address_name(self, k):
        if k in self.names:
            return self.names[k]
        f = k - 0x2AFE67
        if 0 <= f < OBJ and f in FIELDS:
            return 'PLAYER + OBJ_' + FIELDS[f]
        if 0 <= f < OBJ:
            return 'PLAYER + 0x%X' % f
        for base, n in ((0x2AF92E, 'SPAWNER'), (0x29F266, 'ENEMIES'), (0x2AFAAC, 'PLAYER_SHOTS')):
            if 0 < k - base < OBJ and k - base in FIELDS:
                return '%s + OBJ_%s' % (n, FIELDS[k - base])
        f = k - 0x28A1C8
        if 0 < f < 0x58 * 700 and f % 0x58 == 0:
            return 'EFFECT_FRAMES + %d * FRAME_SIZE' % (f // 0x58)
        for q in (1, 2, 3, 4):
            if k - q in self.names:
                return '%s + %d' % (self.names[k - q], q)
        return '0x%06X' % k


def one(job):
    f, returns, good, table = job
    p = PROJECT
    p.returns, p.good = table, good
    try:
        r = Routine(p, f)
        r.finish(returns)
        calls = {}
        # what's wanted of what it calls
        for b in r.order:
            for s in b.stmts:
                if s[0] == 'def' and s[2][0] == 'call' and not isinstance(s[2][1], tuple):
                    calls[s[2][1]] = calls.get(s[2][1], 0) | r.want.get(s[1], 0)
            for e in [x for s in b.stmts for x in s[2:]] + ([b.end[1]] if b.end[0] in ('if', 'switch', 'ret') and b.end[1] else []):
                r_calls(e, calls)
        name = p.fnames[f]
        t = Text(p, Shape(r), name, returns, p.arguments(f)[0])
        text = t.whole()
        return f, text, calls, sorted(t.uses), sorted(t.numbers), None, max(t.parts, default=0), len(t.label_names)
    except No as e:
        return f, None, {}, [], [], str(e), 0, 0


def r_calls(e, calls, mask=FULL, inside=False):
    if e[0] == 'call' and not isinstance(e[1], tuple) and inside:
        calls[e[1]] = calls.get(e[1], 0) | mask
    for x in kids(e):
        m = FULL
        if e[0] in ('zx', 'sx'):
            m = (1 << e[1]) - 1
        elif e[0] == 'cmp':
            m = (1 << e[2]) - 1
        elif e[0] == 'op' and e[1] == '&' and e[3][0] == 'c':
            m = e[3][1]
        r_calls(x, calls, m, True)


def main():
    global PROJECT
    import multiprocessing
    p = PROJECT = Project()
    if len(sys.argv) > 2 and sys.argv[1] == '-p':
        f = [a for a, n in p.fnames.items() if n == sys.argv[2] or '%X' % a == sys.argv[2].upper().lstrip('0')][0]
        got = one((f, 0, set(p.todo), {}))
        print(got[1] or got[5])
        return
    good, returns = set(p.todo), {}
    with multiprocessing.Pool(4) as pool:
        for turn in range(4):
            out = pool.map(one, [(f, returns.get(f, 0), good, returns) for f in sorted(p.todo, key=lambda f: -len(p.gen.ins))], 1)
            now, bad = {}, set()
            for f, text, calls, *_ in out:
                for g, m in calls.items():
                    if g in p.fnames and m:
                        now[g] = now.get(g, 0) | (0xFF if m <= 0xFF else 0xFFFF if m <= 0xFFFF else FULL)
                if text is None:
                    bad.add(f)
            if now == returns and good == set(p.todo) - bad:
                break
            returns, good = now, set(p.todo) - bad
    for f, text, calls, uses, nums, why, parts, labels in sorted(out):
        if why:
            print('%06X %s: %s' % (f, p.fnames[f], why))
    print(len(good), 'routines;', sum(x[1].count('\n') for x in out if x[1]), 'lines;', sum(x[7] for x in out), 'labels')
    write(p, sorted(out), returns)


HEAD = """/* Made by tools/port_asm.py from the machine code of MMXRUN.EXE (%s): not to be edited. */
#include "enemies.h"
"""


def write(p, out, returns):
    d = os.path.join(ROOT, 'port', 'engine')
    files, entries, used, tries = {}, [], '', []
    tried = open(os.path.join(d, 'tries.inc')).read()
    kind = int(re.search(r'\{ (\d+), 0x29F266,', tried).group(1))
    for f, text, calls, uses, nums, why, parts, labels in out:
        if why:
            continue
        n, args = p.fnames[f], p.arguments(f)[0]
        note = p.syms.get(f, ('', ''))[1]
        files.setdefault('enemies_%X.c' % (f >> 15 << 3 >> 0 & 0xFF if False else f >> 16), []).append((f, '\n' + ('/* %s */\n' % note if note else '') + text))
        used += text
        m = returns.get(f, 0)
        r = {0: 0, 0xFF: 3, 0xFFFF: 2, FULL: 1}[m]
        sig = re.search(r'^(?:void|uint32_t) \w+(\(.*\))$', text, re.M).group(1)
        entries.append('X(0x%06X, %s, %d, %s, %s)' % (f, n, r, 'uint32_t' if m else 'void', sig))
        nums = sorted({x & FULL for v in nums if v < 0x80000 or v > 0xFFFF0000 for x in (v - 1, v, v + 1)})
        nums = [x for x in nums if x < 0x10000 or x > 0xFFFF0000]
        uses = [(a, s) for a, s in uses if s and a >= 0x80000 and a < 0x3A0000 and not 0x2AFE67 + 0x1D == a]
        isobj = ['%d' % (kind if ('obj' in x or 'other' in x) else 0) for x in sig[1:-1].split(', ')]
        tries.append((n, isobj, uses, nums, parts))
    for old in os.listdir(d):
        if re.match(r'^enemies_[0-9A-F]+\.c$', old):
            os.remove(os.path.join(d, old))
    for name, texts in files.items():
        texts.sort()
        open(os.path.join(d, name), 'w').write(HEAD % ('%06X-' % texts[0][0] + '%06X' % texts[-1][0]) + ''.join(x for _, x in texts))
    with open(os.path.join(d, 'enemies.inc'), 'w') as o:
        o.write('/* Made by tools/port_asm.py: the routines, by address; what they return as in engine.inc */\n')
        o.write('\n'.join(entries) + '\n')
    words = set(re.findall(r'\b[A-Z][A-Z0-9_]+\b', used))
    with open(os.path.join(d, 'names.h'), 'w') as o:
        o.write('/* Made by tools/port_asm.py: names from decomp/symbols.txt the enemies use */\n')
        for n, a in sorted(p.new_names.items(), key=lambda x: x[1]):
            if n in words:
                o.write('#define %-24s 0x%06X\n' % (n, a))
    with open(os.path.join(d, 'tries_enemies.inc'), 'w') as o:
        o.write('/* Made by tools/port_asm.py, for mmxdos-check -t: as tries.inc */\n')
        for n, isobj, uses, nums, parts in tries:
            o.write('static const uint32_t u_%s[] = { %s };\n' % (n, ', '.join('0x%X' % (a << 3 | s) for a, s in uses) or '0'))
            o.write('static const uint32_t n_%s[] = { %s };\n' % (n, ', '.join('0x%X' % x for x in nums) or '0'))
        o.write('static const struct try tries_enemies[] = {\n')
        for n, isobj, uses, nums, parts in tries:
            o.write('    { "%s", { %s }, u_%s, %d, n_%s, %d, %d },\n' % (n, ', '.join(isobj), n, len(uses), n, len(nums), parts))
        o.write('};\n')


if __name__ == '__main__':
    main()
