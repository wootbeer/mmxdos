"""The byte-matching C (match/) as C for the port.

  python3 tools/port_c.py            writes port/engine/ (needs gcc, pycparser and your MMXRUN.EXE)

match/*.c is the game's source as its compiler wants it: 32-bit pointers, its own variables, its
own stack. This reads it and writes the same routines on the port's block of memory: each variable is
its address (decomp/symbols.txt), a pointer is a 32-bit address, a structure's member an offset, and
the locals that are passed by address are on the game's stack. match/ stays as it is; what's written
isn't edited.

A routine isn't written when it's in game/ already, or when it's in LEAVE. The C calls those through
the interpreter, as the original's calls reach the C. mmxdos-check -v compares every call.

The port's clock only runs between two calls of C, so a routine that waits (for a tick, a key, the
screen), or calls one that does, is written another way (waits_*.c): it goes back to the interpreter at
every call it makes and wherever it waits, and goes on from there later. Its variables, and where it is, are
in a frame on the game's stack, so save states have them.
"""
import glob, os, re, subprocess, sys, tempfile, zlib
from pycparser import c_parser, c_ast as A
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
from gen_asm import Image, load_aliases, load_symbols, ROOT

OUT = os.path.join(ROOT, 'port', 'engine')

# These wait themselves, or are a screen's whole run; what calls them is found.
WAITS = '''main game_loop wait_key wait_key_or_time wait_key_released wait_vretrace palette_fade_in
palette_fade_out picture_show screen_present timer_start timer_stop keyboard_isr keyboard_install
keyboard_remove set_text_mode set_mode_13h set_mode_x'''.split()
# These end the game over a file that isn't right. What calls them doesn't wait.
ERRORS = {'game_exit', 'too_many_sprites', 'install_check', 'open_game_file'}
INTERRUPTS = {'keyboard_isr'}       # an interrupt's: not called
START = {       # what the port adds first
    'sound_play': '    sound_asked((int)p0);       /* for the sound extras */\n',
}
# The original's mistakes, put right when the player asks for it (extras.h). Each routine's:
# what's put first, and what's changed in it. port/README.md tells what each is.
MENDED = {
    # these ask for the flags for "there's music" (2) and "there are effects" (8), which the original never sets. They
    # aren't set here either: the elevator in Boomer Kuwanger's tower would wait for good on 8
    'music_toggle': ('', [('(I32(0x92918) & 2)', '(MENDS || I32(0x92918) & 2)')]),
    'sound_effects_toggle': ('', [('if (I32(0x92918) & 8) {', 'if (MENDS || I32(0x92918) & 8) {'),
                                  ('if ((I32(0x92918) & 8)', 'if ((MENDS || I32(0x92918) & 8)')]),
    'sound_stop': ('', [('(I32(0x92918) & 8)', '(MENDS || I32(0x92918) & 8)')]),
    'object_41_mammoth_oil': ('''    /* a flare has burnt it: the original writes over that, and the oil stays */
    if (MENDS && U16(obj + 0x1B) >> 7 & 1 && U16(obj + 0x19) == 1 && !I32(0x2B25E8 + (uint32_t)I16(obj + 0x79) * 8)) {
        U16(obj + 0x1B) = 0;
        I32(0x2B260C)--;
        return 0;
    }
''', []),
    'player_die': ('''    /* the third ring waits for the second, and none of the balls starts half faded */
    if (MENDS && !I16(0x2AF7AC)) {
        for (uint32_t ball = 0; ball < 30; ball++)
            I32(0x2B0816 + ball * 0xBF + 0xA2) = 0;
    } else if (MENDS && I32(0x90A8C) < 3 && I16(0x2B0816 + 0xBF + 0x7D) < 50)
        I16(0x2B0812) = 0;
''', []),
    'music_stop': ('''    /* the music is off: what's paused ends all the same */
    if (MENDS && U8(0x92918) & 4 && I32(0x29EFD8) && I32(0x2B0364)) {
        U8(0x92918) &= (uint8_t)~4;
        e_music_stop();
        U8(0x92918) |= 4;
        return 0;
    }
''', []),
    'music_play': ('''    /* the music is off: the new song waits, for when it's on again */
    if (MENDS && U8(0x92918) & 4 && I32(0x29EFD8) && I32(0x2B0364)) {
        U8(0x92918) &= (uint8_t)~4;
        e_music_play(p0, p1);
        e_music_toggle();
        return 0;
    }
''', []),
    'save_screen': ('', [       # a space in a name isn't the end of it, and the left key goes back
        ('            v->last = U8(0x9291B);\n            v->held = 2;\n',
         '            v->last = U8(0x9291B);\n            v->held = MENDS ? 0 : 2;\n'),
        ('(v->line > 1)) && ((uint8_t)(U8(0x9291C) & 0x80) ||',
         '(v->line > 1)) && ((!naming(v->cursor) && (uint8_t)(U8(0x9291C) & 0x80)) ||'),
    ]),
}
LEAVE = {
    'game_exit': 'it ends the program', 'too_many_sprites': 'a message, and the end',
    'install_check': 'of no use in the port (port/machine.c)',
    'tornado_update': 'the Wide mode gives it other edges (port/wide.c)',
}

HEADERS = {
    'stdio.h': '''typedef unsigned size_t; typedef struct __iobuf { int a; } FILE;
extern FILE *fopen(const char *, const char *); extern int fclose(FILE *);
extern size_t fread(void *, size_t, size_t, FILE *), fwrite(const void *, size_t, size_t, FILE *);
extern int fseek(FILE *, long, int); extern long ftell(FILE *);
extern int printf(const char *, ...), sprintf(char *, const char *, ...);
''' + '#define NULL 0\n#define SEEK_SET 0\n#define SEEK_CUR 1\n#define SEEK_END 2\n',
    'stdlib.h': '''extern int rand(void), abs(int); extern void srand(unsigned), exit(int);\n''',
    'string.h': '''extern void *memset(void *, int, unsigned), *memcpy(void *, const void *, unsigned);
extern char *strcpy(char *, const char *), *strcat(char *, const char *);
extern unsigned strlen(const char *); extern int strcmp(const char *, const char *);\n''',
    'dos.h': '''extern void _dos_setvect(int, void (*)()); extern void (*_dos_getvect(int))();\n''',
    'i86.h': '', 'conio.h': 'extern int inp(int), outp(int, int);\n',
    'bios.h': 'extern unsigned _bios_timeofday(int, long *);\n', 'math.h': 'extern double sin(double);\n',
}
NATIVE = {'abs', 'memset', 'memcpy', 'strcpy', 'strcat', 'strlen', 'strcmp'}     # engine.h has them


class No(Exception):
    pass


# ------------------------------------------------------------------ types
# ('int', size, signed) ('ptr', T) ('arr', T, n) ('struct', S) ('func', ret, params) ('void',)

class Struct:
    def __init__(self, tag, union):
        self.tag, self.union, self.members, self.size, self.align = tag, union, None, None, 1


INT, UINT = ('int', 4, True), ('int', 4, False)
NAMES = {'char': ('int', 1, False), 'signed char': ('int', 1, True), 'unsigned char': ('int', 1, False),
         'short': ('int', 2, True), 'unsigned short': ('int', 2, False), 'int': INT, 'long': INT, 'signed': INT,
         'unsigned': UINT, 'unsigned int': UINT, 'unsigned long': UINT, 'void': ('void',),
         'short int': ('int', 2, True), 'long int': INT, 'double': ('double',), 'float': ('float',)}


def size(t):
    if t[0] == 'int':
        return t[1]
    if t[0] == 'ptr':
        return 4
    if t[0] == 'arr':
        if t[2] is None:
            raise No('the size of an open array')
        return size(t[1]) * t[2]
    if t[0] == 'struct':
        if t[1].size is None:
            raise No('the size of struct %s' % t[1].tag)
        return t[1].size
    if t[0] == 'double':
        return 8
    if t[0] == 'float':
        return 4
    raise No('the size of %s' % t[0])


def align(t):
    return t[1].align if t[0] == 'struct' else align(t[1]) if t[0] == 'arr' else size(t)


def ctype(t):
    if t[0] == 'int':
        return ('' if t[2] else 'u') + 'int%d_t' % (t[1] * 8)
    if t[0] in ('ptr', 'arr', 'func') or (t[0] == 'struct' and t[1].size <= 4):
        return 'uint32_t'
    if t[0] in ('double', 'float'):
        return t[0]
    raise No('a value of type %s' % t[0])


def macro(t):
    return ('I' if t[0] == 'int' and t[2] else 'U') + '%d' % (size(t) * 8)


class E:
    """an expression: its code and type. kind r: a value; v: a C variable; m: in memory, code its
    address; b: a bitfield in memory, bits (container's size, offset, width, signed)"""
    def __init__(self, code, ty, kind='r', bits=None, se=False, call=False, mem=False, const=None):
        self.code, self.ty, self.kind, self.bits = code, ty, kind, bits
        self.se, self.call, self.mem, self.const = se or call, call, mem, const


# ------------------------------------------------------------------ a file

class File:
    def __init__(self, path, img, syms, run, names):
        self.path, self.img, self.syms, self.run, self.names = path, img, syms, run, names
        self.scopes, self.tags, self.pack = [{}], [{}], 1
        self.volatile, self.waits = set(), set()
        self.uses, self.numbers, self.inside = {}, {}, None
        self.functions, self.calls, self.skipped = {}, {}, {}
        self.paused, self.pre, self.steps = None, [], 0       # a routine that waits: see pausing()
        self.text = subprocess.run(['gcc', '-E', '-P', '-undef', '-nostdinc', '-D__cdecl=', '-D__interrupt=',
                                    '-D__far=', '-I', HDR, '-I', os.path.dirname(path), path], check=True,
                                   capture_output=True, text=True).stdout
        self.tree = c_parser.CParser().parse(self.text, path)

    def address(self, name):
        m = re.match(r'^(?:sub|data|byte|word|dword)_([0-9A-F]{6})$', name)
        if m:
            return int(m.group(1), 16)
        return self.syms.get(name)

    def find(self, name):
        for s in reversed(self.scopes):
            if name in s:
                return s[name]
        raise No('no declaration of ' + name)

    # types
    def type(self, n):
        if isinstance(n, A.TypeDecl):
            return self.type(n.type)
        if isinstance(n, (A.Typename, A.Decl)):
            return self.type(n.type)
        if isinstance(n, A.IdentifierType):
            names = [x for x in n.names if x not in ('const', 'volatile')]
            k = ' '.join(names)
            if k in NAMES:
                return NAMES[k]
            t = self.find(k)
            return t[1]
        if isinstance(n, A.PtrDecl):
            return ('ptr', self.type(n.type))
        if isinstance(n, A.ArrayDecl):
            return ('arr', self.type(n.type), self.number(n.dim) if n.dim is not None else None)
        if isinstance(n, A.FuncDecl):
            ps = [p for p in (n.args.params if n.args else []) if not isinstance(p, A.EllipsisParam)]
            ps = [self.type(p) for p in ps]
            ps = [('ptr', p[1]) if p[0] == 'arr' else ('ptr', p) if p[0] == 'func' else p for p in ps if p != ('void',)]
            return ('func', self.type(n.type), ps)
        if isinstance(n, (A.Struct, A.Union)):
            return ('struct', self.struct(n))
        raise No('the type %s' % type(n).__name__)

    def struct(self, n):
        s = None
        if n.name:
            for t in reversed(self.tags):
                if n.name in t:
                    s = t[n.name]
                    break
        if s is None or (n.decls and s.members is not None):
            s = Struct(n.name, isinstance(n, A.Union))
            if n.name:
                self.tags[-1][n.name] = s
        if n.decls and s.members is None:
            s.members = {}
            at = bit = end = 0          # bit: where in the container at `at`, when in one
            unit = 0
            for d in n.decls:
                if isinstance(d, A.Pragma):
                    continue
                t = self.type(d.type)
                if d.bitsize is not None:
                    w = self.number(d.bitsize)
                    if s.union or unit != size(t) or bit + w > unit * 8:
                        at = 0 if s.union else end
                        unit, bit = size(t), 0
                        end = max(end, at + unit)
                        s.align = max(s.align, min(self.pack, unit))
                    if d.name:
                        s.members[d.name] = (at, t, (unit, bit, w, t[2]))
                    bit += w
                    continue
                unit = 0
                a = min(self.pack, align(t))
                s.align = max(s.align, a)
                at = 0 if s.union else (end + a - 1) // a * a
                if d.name:
                    s.members[d.name] = (at, t, None)
                try:
                    end = max(end, at + size(t))
                except No:
                    end = max(end, at)
            s.size = (end + s.align - 1) // s.align * s.align
        return s

    def number(self, n):
        e = self.expr(n)
        if e.const is None:
            raise No('not a constant')
        return e.const

    # ---------------------------------------------------------- expressions
    def load(self, e):
        """its value"""
        t = e.ty
        if t[0] == 'arr':
            if e.kind != 'm':
                raise No('an array that is a value')
            return E(e.code, ('ptr', t[1]), se=e.se, call=e.call, mem=e.mem, const=e.const)
        if t[0] == 'func':
            return E(e.code, ('ptr', t), const=e.const)
        if e.kind == 'm':
            if t[0] in ('double', 'float'):
                raise No('a double in memory')
            m = 'U%d' % (size(t) * 8) if t[0] == 'struct' and size(t) in (1, 2, 4) else macro(t) if t[0] != 'struct' else None
            if not m:
                raise No('a whole structure as a value')
            return E('%s(%s)' % (m, e.code), t, se=e.se, call=e.call, mem=True)
        if e.kind == 'b':
            unit, off, w, sg = e.bits
            got = '(U%d(%s) >> %d & 0x%X)' % (unit * 8, e.code, off, (1 << w) - 1) if off else \
                  '(U%d(%s) & 0x%X)' % (unit * 8, e.code, (1 << w) - 1)
            if sg:
                got = 'SX(%s, %d)' % (got, w)
            return E('(int32_t)' + got, INT, se=e.se, call=e.call, mem=True)
        return E(e.code, t, se=e.se, call=e.call, mem=e.mem or e.kind == 'v', const=e.const)

    def to(self, e, t):
        """a value as type t, as an assignment or a cast to it does"""
        e = self.load(e)
        if t == ('void',):
            return E('(void)(%s)' % e.code, t, se=e.se, call=e.call)
        if t[0] == 'arr':
            t = ('ptr', t[1])
        if e.ty[0] == 'struct' or t[0] == 'struct':
            if e.ty[0] == t[0] == 'struct':
                return e
            raise No('a structure cast')
        if ctype(e.ty) == ctype(t) and e.const is None:
            return E(e.code, t, se=e.se, call=e.call, mem=e.mem)
        c = e.const
        if c is not None and t[0] == 'int':
            c &= (1 << t[1] * 8) - 1
            if t[2] and c >> (t[1] * 8 - 1):
                c -= 1 << t[1] * 8
        if c is not None and ctype(e.ty) == 'int32_t' and ctype(t) == 'int32_t':
            return E(e.code, t, const=c)
        if t[0] == 'ptr' and c is not None and re.match(r'^(0x)?[0-9A-F]+u?$', e.code):
            return E(e.code, t, const=c)
        return E('(%s)(%s)' % (ctype(t), e.code), t, se=e.se, call=e.call, mem=e.mem, const=c)

    def member(self, base, name):
        s = base.ty[1]
        if s.members is None or name not in s.members:
            raise No('no member %s' % name)
        at, t, bits = s.members[name]
        if base.kind == 'm':
            if base.const is not None:
                code, c = '0x%X' % (base.const + at), base.const + at
            else:
                code, c = '%s + 0x%X' % (self.atom(base.code), at) if at else base.code, None
            return E(code, t, 'b' if bits else 'm', bits, se=base.se, call=base.call, mem=base.mem, const=c)
        v = '(%s >> %d)' % (base.code, at * 8 + (bits[1] if bits else 0)) if at or (bits and bits[1]) else base.code
        if bits:
            return E('(int32_t)(%s & 0x%X)' % (v, (1 << bits[2]) - 1), INT, se=base.se, call=base.call, mem=base.mem)
        if t[0] == 'struct':
            return E(v, t, se=base.se, call=base.call, mem=base.mem)
        return E('(%s)%s' % (ctype(t), v), t, se=base.se, call=base.call, mem=base.mem)

    @staticmethod
    def atom(c):
        if re.match(r'^[\w.]+$', c):
            return c
        if c[0] == '(':
            n = 0
            for i, x in enumerate(c):
                n += (x == '(') - (x == ')')
                if not n:
                    return c if i == len(c) - 1 else '(%s)' % c
        return '(%s)' % c

    def add(self, p, i, sign='+'):
        """a pointer and a number"""
        n = size(p.ty[1]) if p.ty[1] != ('void',) else 1
        flags = dict(se=p.se or i.se, call=p.call or i.call, mem=p.mem or i.mem)
        if i.const is not None:
            k = i.const * n * (1 if sign == '+' else -1)
            if p.const is not None:
                return E('0x%X' % (p.const + k), p.ty, const=p.const + k)
            if not k:
                return p
            return E('(%s %s 0x%X)' % (p.code, '+' if k > 0 else '-', abs(k)), p.ty, **flags)
        return E('(%s %s (uint32_t)(%s)%s)' % (p.code, sign, i.code, ' * 0x%X' % n if n > 1 else ''), p.ty, **flags)

    def deref(self, p):
        if p.ty[0] != 'ptr':
            raise No('* of what is no pointer')
        if p.ty[1][0] == 'func':
            return E(p.code, p.ty[1], const=p.const)
        c = p.code
        if c.startswith('(') and self.atom(c) == c and p.const is None:
            c = c[1:-1]
        return E(c, p.ty[1], 'm', se=p.se, call=p.call, mem=p.mem, const=p.const)

    def expr(self, n):
        f = getattr(self, 'x_' + type(n).__name__, None)
        if not f:
            raise No('an expression %s' % type(n).__name__)
        return f(n)

    def x_Constant(self, n):
        v = n.value
        if n.type == 'string':
            s = eval('b' + v)
            return E('0x%X' % self.string(s), ('arr', NAMES['char'], len(s) + 1), 'm', const=self.string(s))
        if n.type == 'char':
            c = eval('b' + v)[0]
            self.numbers.setdefault(self.inside, set()).add(c)
            return E(str(c), INT, const=c)
        if 'double' in n.type or 'float' in n.type:
            return E(v, ('double',))
        t = v.rstrip('uUlL')
        k = int(t, 0) if not re.match(r'^0\d+$', t) else int(t, 8)
        self.numbers.setdefault(self.inside, set()).add(k)
        u = 'u' in v[len(t):].lower() or k > 0x7FFFFFFF
        t = str(k) if k < 10 else t                             # names.h's 0x8 is the C's 8
        return E(t.replace('0X', '0x') + ('u' if u else ''), UINT if u else INT, const=k)

    def string(self, s):
        i = self.img.data.find(s + b'\0')
        if i >= 0:
            return self.img.data_base + i
        raise No('the string %r is not in the game' % s)

    def x_ID(self, n):
        d = self.find(n.name)
        if d[0] == 'local':
            return E(d[2], d[1], 'v')
        if d[0] == 'slot':
            return E('at + 0x%X' % d[2] if d[2] else 'at', d[1], 'm')
        t = d[1]
        a = self.address(n.name)
        if a is None:
            raise No('no address for ' + n.name)
        if t[0] != 'func':
            self.uses.setdefault(self.inside, {})[a] = t
        return E('0x%X' % a, t, 'r' if t[0] == 'func' else 'm', const=a)

    def x_ArrayRef(self, n):
        a, i = self.load(self.expr(n.name)), self.load(self.expr(n.subscript))
        return self.deref(self.add(a, i))

    def x_StructRef(self, n):
        b = self.expr(n.name)
        if n.type == '->':
            b = self.deref(self.load(b))
        return self.member(b, n.field.name)

    def x_Cast(self, n):
        t = self.type(n.to_type)
        e = self.expr(n.expr)
        r = self.to(e, t)
        if t[0] == 'int' and t[1] < 4 and r.const is None:      # as narrow as it says
            r = E('(%s)%s' % (ctype(t), self.atom(self.load(e).code)), t, se=r.se, call=r.call, mem=r.mem)
        return r

    def x_ExprList(self, n):
        if self.paused:
            for x in n.exprs[:-1]:
                e, pre = self.apart(lambda: self.voided(x))
                self.pre += pre + [self.bare(e) + ';']
            return self.load(self.expr(n.exprs[-1]))
        es = [self.expr(x) for x in n.exprs]
        es = [self.load(e) if e.ty != ('void',) else e for e in es]
        return E('(%s)' % ', '.join(e.code for e in es), es[-1].ty, se=any(e.se for e in es), call=any(e.call for e in es), mem=True)

    def x_TernaryOp(self, n):
        c = self.cond(n.cond)
        a, apre = self.apart(lambda: self.load(self.expr(n.iftrue)))
        b, bpre = self.apart(lambda: self.load(self.expr(n.iffalse)))
        if apre or bpre:
            t = a.ty if a.ty[0] == 'ptr' else b.ty if b.ty[0] == 'ptr' else self.usual(a.ty, b.ty)
            v = self.kept(t)
            self.pre.append(('if', c.code, apre + ['%s = %s;' % (v, self.to(a, t).code)], bpre + ['%s = %s;' % (v, self.to(b, t).code)]))
            return E(v, t)
        t = a.ty if a.ty[0] == 'ptr' else b.ty if b.ty[0] == 'ptr' else self.usual(a.ty, b.ty)
        if t[0] == 'ptr':
            a, b = self.to(a, t), self.to(b, t)
        return E('(%s ? %s : %s)' % (c.code, a.code, b.code), t, const=None if c.const is None else a.const if c.const else b.const, se=c.se or a.se or b.se, call=c.call or a.call or b.call, mem=True)

    @staticmethod
    def usual(a, b):
        if 'double' in (a[0], b[0]):
            return ('double',)
        if a[0] == 'int' and b[0] == 'int':
            return UINT if (a[1] == 4 and not a[2]) or (b[1] == 4 and not b[2]) else INT
        return a

    def cond(self, n):
        return self.load(self.expr(n))

    OPS = {'+': lambda a, b: a + b, '-': lambda a, b: a - b, '*': lambda a, b: a * b, '<<': lambda a, b: a << b,
           '>>': lambda a, b: a >> b, '&': lambda a, b: a & b, '|': lambda a, b: a | b, '^': lambda a, b: a ^ b,
           '/': lambda a, b: int(a / b), '%': lambda a, b: a - b * int(a / b)}

    def x_BinaryOp(self, n):
        a, op = self.load(self.expr(n.left)), n.op
        b, pre = self.apart(lambda: self.load(self.expr(n.right)))
        if pre and op in ('&&', '||'):
            v = self.kept(INT)
            self.pre += ['%s = %s != 0;' % (v, self.atom(a.code)),
                         ('if', v if op == '&&' else '!' + v, pre + ['%s = %s != 0;' % (v, self.atom(b.code))], [])]
            return E(v, INT)
        if pre and a.se:
            v = self.kept(a.ty)
            self.pre.append('%s = %s;' % (v, a.code))
            a = E(v, a.ty)
        self.pre += pre
        flags = dict(se=a.se or b.se, call=a.call or b.call, mem=a.mem or b.mem)
        if op in ('&&', '||'):
            return E('(%s %s %s)' % (a.code, op, b.code), INT, **flags)
        pre = ''
        if b.call or a.call or (b.se and a.mem) or (a.se and b.mem):       # which goes first
            if b.se and not a.se:
                if a.mem:
                    pre, b = '%s %s = %s; ' % (ctype(b.ty), self.temp(), b.code), E('t%d' % self.temps, b.ty)
            elif a.se and (b.se or b.mem):
                pre, a = '%s %s = %s; ' % (ctype(a.ty), self.temp(), a.code), E('t%d' % self.temps, a.ty)
        if op in ('|', '<<', '&') and a.ty == b.ty == INT and None not in (a.const, b.const):    # names of bits
            k = self.OPS[op](a.const, b.const)
            if 0 <= k <= 0x7FFFFFFF:
                return E(str(k) if k < 10 else '0x%X' % k, INT, const=k)
        pa, pb = a.ty[0] == 'ptr', b.ty[0] == 'ptr'
        if op in ('==', '!=', '<', '>', '<=', '>='):
            if pa or pb:
                a, b = self.to(a, ('ptr', ('void',))), self.to(b, ('ptr', ('void',)))
            r = E('(%s %s %s)' % (a.code, op, b.code), INT, **flags)
            if a.const is not None and b.const is not None:
                r.const = int(eval('%d %s %d' % (a.const, op, b.const)))
        elif pa and pb and op == '-':
            s = size(a.ty[1])
            r = E('((int32_t)(%s - %s)%s)' % (a.code, b.code, ' / %d' % s if s > 1 else ''), INT, **flags)
            if a.const is not None and b.const is not None:
                r.const = (a.const - b.const) // s
        elif pa and op in '+-':
            r = self.add(a, b, op)
        elif pb and op == '+':
            r = self.add(b, a)
        elif pa or pb:
            raise No('pointers with ' + op)
        else:
            t = a.ty if op in ('<<', '>>') and a.ty[1] == 4 else INT if op in ('<<', '>>') else self.usual(a.ty, b.ty)
            r = E('(%s %s %s)' % (a.code, op, b.code), t, **flags)
            if a.const is not None and b.const is not None and op in self.OPS and not (op in '/%' and not b.const):
                r.const = self.OPS[op](a.const, b.const)
        if pre:
            return E('({ %s%s; })' % (pre, r.code), r.ty, **flags)
        return r

    def temp(self):
        self.temps += 1
        return 't%d' % self.temps

    def x_UnaryOp(self, n):
        op = n.op
        if op == 'sizeof':
            t = self.type(n.expr) if isinstance(n.expr, A.Typename) else self.expr(n.expr).ty
            return E('%du' % size(t), UINT, const=size(t))
        e = self.expr(n.expr)
        if op == '&':
            if e.ty[0] == 'func':
                return self.load(e)
            if e.kind != 'm':
                raise No('& of what has no address')
            return E(e.code if e.const is not None else self.atom(e.code), ('ptr', e.ty), se=e.se, call=e.call, mem=e.mem, const=e.const)
        if op == '*':
            return self.deref(self.load(e))
        if op in ('++', '--', 'p++', 'p--'):
            if e.kind == 'b':
                raise No('++ of a bitfield')
            place = e.code if e.kind == 'v' else self.load(e).code
            if e.ty[0] == 'ptr':
                k = size(e.ty[1])
                c = '(%s %s= 0x%X)' % (place, op[-1], k)
                if op[0] == 'p':
                    c = '(%s %s 0x%X)' % (c, '-' if op[-1] == '+' else '+', k)
            else:
                c = '(%s%s)' % (place, op[1:]) if op[0] == 'p' else '(%s%s)' % (op, place)
            return E(c, e.ty, se=True, call=e.call, mem=True)
        e = self.load(e)
        t = INT if op == '!' or (e.ty[0] == 'int' and e.ty[1] < 4) else e.ty
        r = E('(%s%s)' % (op, self.atom(e.code)), t, se=e.se, call=e.call, mem=e.mem)
        if e.const is not None and op in '-~+':
            r.const = {'-': -e.const, '~': ~e.const, '+': e.const}[op]
        return r

    def x_Assignment(self, n):
        l, op = self.expr(n.lvalue), n.op
        r, pre = self.apart(lambda: self.expr(n.rvalue))
        if pre and l.se:
            raise No('a place that changes something, and a call')
        self.pre += pre
        if l.ty[0] == 'struct':
            if op != '=':
                raise No('a structure with ' + op)
            if l.kind == 'm' and r.kind == 'm':
                return E('COPY(%s, %s, 0x%X)' % (l.code, r.code, size(l.ty)), ('void',), se=True, call=l.call or r.call)
            if l.kind == 'v':
                r = self.load(r)
                return E('(%s = %s)' % (l.code, r.code), l.ty, se=True, call=r.call)
            if size(l.ty) in (1, 2, 4):
                r = self.load(r)
                pre = '%s %s = %s; ' % (ctype(r.ty), self.temp(), r.code)
                return E('({ %sU%d(%s) = t%d; })' % (pre, size(l.ty) * 8, l.code, self.temps), l.ty, se=True, call=l.call or r.call)
            raise No('a structure from a value')
        r = self.load(r)
        flags = dict(se=True, call=l.call or r.call, mem=True)
        pre = ''
        if r.se and l.kind != 'v' or (r.se and op != '='):
            pre, r = '%s %s = %s; ' % (ctype(r.ty), self.temp(), r.code), E('t%d' % self.temps, r.ty)
        if l.kind == 'b':
            unit, off, w, sg = l.bits
            if op == '=':
                c = 'BITS%d(%s, %d, 0x%X, %s)' % (unit * 8, l.code, off, (1 << w) - 1, r.code)
            else:
                t = self.temp()
                pre += 'uint32_t %s = %s; ' % (t, l.code)
                got = self.load(E(t, l.ty, 'b', l.bits)).code
                c = 'BITS%d(%s, %d, 0x%X, %s %s %s)' % (unit * 8, t, off, (1 << w) - 1, got, op[:-1], r.code)
            return E('({ %s%s; })' % (pre, c) if pre else c, INT, **flags)
        place = l.code if l.kind == 'v' else self.load(l).code
        if l.ty[0] == 'ptr':
            if op == '=':
                r = self.to(r, l.ty)
            elif op in ('+=', '-='):
                k = size(l.ty[1])
                r = E('(uint32_t)(%s) * 0x%X' % (r.code, k), UINT) if r.const is None else E('0x%X' % (r.const * k), UINT)
        elif r.ty[0] == 'ptr':
            r = self.to(r, l.ty)
        c = '%s %s %s' % (place, op, r.code)
        return E('({ %s%s; })' % (pre, c) if pre else '(%s)' % c, l.ty, **flags)

    def x_FuncCall(self, n):
        name = n.name.name if isinstance(n.name, A.ID) else None
        args = []
        for x in reversed(n.args.exprs if n.args else []):      # pushed from the last to the first
            a, pre = self.apart(lambda: self.load(self.expr(x)))
            if pre:
                for i, b in enumerate(args):
                    if b.const is None and (b.mem or b.se):
                        v = self.kept(b.ty)
                        self.pre.append('%s = %s;' % (v, b.code))
                        args[i] = E(v, b.ty)
            self.pre += pre
            args.insert(0, a)
        direct = False
        if name:
            try:
                d = self.find(name)
            except No:                                      # not declared: it returns an int
                d = self.scopes[0][name] = ('extern', ('func', INT, []))
            t = d[1]
            if d[0] == 'extern' and t[0] == 'func':
                direct = True
        if not direct:
            f = self.load(self.expr(n.name))
            t = f.ty[1] if f.ty[0] == 'ptr' else f.ty
            args.insert(0, f)
        if t[0] != 'func':
            raise No('a call of no routine')
        out = []
        for i, a in enumerate(args if direct else args[1:]):
            if a.ty[0] in ('double', 'float'):
                raise No('a double as an argument')
            a = self.to(a, t[2][i]) if i < len(t[2]) else a
            c = a.code
            if ctype(a.ty) not in ('uint32_t', 'int32_t'):
                c = '(uint32_t)%s' % ('(int32_t)' + self.atom(c) if a.ty[0] == 'int' and a.ty[2] else self.atom(c)) if a.ty[0] == 'int' else c
            out.append(E(c, a.ty, se=a.se, call=a.call, mem=a.mem))
        if not direct:
            out.insert(0, args[0])
        pre = ''
        if len(out) > 1 and any(a.se for a in out):             # pushed from the last to the first
            for i in reversed(range(len(out))):
                if out[i].const is None:
                    pre += 'uint32_t %s = %s; ' % (self.temp(), out[i].code)
                    out[i] = E('t%d' % self.temps, out[i].ty)
        codes = [a.code for a in out]
        if direct and name in NATIVE:
            c = 'E_%s(%s)' % (name, ', '.join(codes))
        elif self.paused:
            self.calls.setdefault(self.inside, set()).add(name)
            to = '0x%X /* %s */' % (self.address(name) or self.lost(name), name) if direct else codes.pop(0)
            self.steps += 1
            token = 'T_%d_' % self.steps
            self.pre.append(('call', self.steps, pre, 'STEP%s(%d, %s)' % ('' if codes else '0', self.steps, ', '.join([to] + codes)), token))
            if t[1][0] == 'int' and (t[1][1] < 4 or t[1][2]):
                token = '(%s)%s' % (ctype(t[1]), token)
            return E(token, t[1], se=t[1] == ('void',))
        elif direct:
            self.calls.setdefault(self.inside, set()).add(name)
            if name in self.run:
                c = 'e_%s(%s)' % (name, ', '.join(codes))
            else:
                a = self.address(name)
                if a is None:
                    raise No('no address for the routine ' + name)
                c = 'CALL(0x%X /* %s */%s)' % (a, name, ''.join(', ' + x for x in codes)) if codes else 'CALL0(0x%X /* %s */)' % (a, name)
        else:
            self.calls.setdefault(self.inside, set())
            c = 'CALL(%s, %s)' % (codes[0], ', '.join(codes[1:])) if codes[1:] else 'CALL0(%s)' % codes[0]
        rt = t[1]
        if rt[0] == 'int' and (rt[1] < 4 or rt[2]):
            c = '(%s)%s' % (ctype(rt), c)
        if pre:
            c = '({ %s%s; })' % (pre, c)
        return E(c, rt, se=True, call=True, mem=True)

    @staticmethod
    def lost(name):
        raise No('no address for the routine ' + name)

    # ------------------------------------------------ a routine that waits
    # What has to be done before an expression is worked out is in self.pre: C, or ('call', its number,
    # C first, the call, the name its result goes by), or ('if', condition, then, else).
    def apart(self, f):
        """f(), and what it put in self.pre"""
        kept, self.pre = self.pre, []
        try:
            return f(), self.pre
        finally:
            self.pre = kept

    def kept(self, t):
        """a variable of the frame for a value"""
        self.frame.append((ctype(t), 'k%d' % (len(self.frame) + 1)))
        return 'v->' + self.frame[-1][1]

    def before(self, pre, last, d):
        """the lines of pre, and `last` (one of C) as it is after them"""
        p, out = '    ' * d, []
        for i, x in enumerate(pre):
            if isinstance(x, str):
                out.append(p + x + '\n')
            elif x[0] == 'if':
                out.append('%sif (%s) {\n%s%s}%s\n' % (p, self.bare(x[1]), self.before(x[2], '', d + 1)[0], p,
                           ' else {\n%s%s}' % (self.before(x[3], '', d + 1)[0], p) if x[3] else ''))
            else:
                out.append(p + (('{ %s%s; }' if x[2] else '%s%s;') % (x[2], x[3])) + '\n')
        for i, x in enumerate(pre):             # where a call's result goes
            if isinstance(x, tuple) and x[0] == 'call':
                rest = ''.join(out) + last
                if x[4] not in rest:
                    continue
                after = out[i + 1] if i + 1 < len(out) else last
                simple = i + 1 == len(out) or not isinstance(pre[i + 1], tuple) or pre[i + 1][0] == 'call'
                if simple and rest.count(x[4]) == after.count(x[4]) == 1:
                    if i + 1 < len(out):
                        out[i + 1] = after.replace(x[4], 'RESULT')
                    else:
                        last = last.replace(x[4], 'RESULT')
                else:
                    v = self.kept(UINT)
                    out[i] += p + v + ' = RESULT;\n'
                    out[i + 1:] = [o.replace(x[4], v) for o in out[i + 1:]]
                    last = last.replace(x[4], v)
        return ''.join(out), last

    def wait(self, d):
        self.steps += 1
        return '%sWAIT(%d);\n' % ('    ' * d, self.steps)

    def on_interrupt(self, cond):
        """whether an interrupt changes what the condition is about"""
        found = []

        class Id(A.NodeVisitor):
            def visit_ID(s, i):
                found.append(i.name in self.volatile)
        if cond is not None:
            Id().visit(cond)
        return any(found)

    def pausing(self, n, d):
        """a statement of a routine that waits, where it isn't as any other's"""
        p, k = '    ' * d, type(n).__name__
        if k in ('If', 'Switch'):
            c, pre = self.apart(lambda: self.cond(n.cond).code)
            before, c = self.before(pre, c, d)
            if k == 'Switch':
                return before + '%sswitch (%s) {\n%s%s}\n' % (p, self.bare(c), self.stmt(n.stmt, d), p)
            s = '%sif (%s) {\n%s%s}' % (p, self.bare(c), self.stmt(n.iftrue, d + 1), p)
            if n.iffalse is not None:
                s += ' else {\n%s%s}' % (self.stmt(n.iffalse, d + 1), p)
            return before + s + '\n'
        if k in ('While', 'DoWhile', 'For'):
            if k == 'For' and isinstance(n.init, A.DeclList):
                raise No('a declaration in for')
            start = self.steps
            c, pre = self.apart(lambda: self.cond(n.cond).code) if n.cond is not None else ('', [])
            q, first, last = ['', ''], '', ''
            if k == 'For':
                for i, x in enumerate((n.init, n.next)):
                    if x is not None:
                        q[i], more = self.apart(lambda: self.voided(x))
                        q[i] = self.bare(q[i])
                        if all(isinstance(y, str) for y in more):   # a, b
                            q[i] = ', '.join([y.rstrip(';') for y in more] + [q[i]])
                if self.steps > start and n.init is not None:       # a call in the first part: before the loop
                    self.steps = start
                    first, q[0] = self.stmt(n.init, d), ''
                    start = self.steps
            before, c = self.before(pre, c, d + 1)
            again = self.again
            calls = k == 'For' and n.next is not None and any(
                not isinstance(x, str) for x in self.apart(lambda: self.expr(n.next))[1])
            self.again = 'again%d' % (len(self.agains) + 1) if (k == 'DoWhile' and before) or calls else None
            if self.again:
                self.agains.append(self.again)
            body, label = self.stmt(n.stmt, d + 1), self.again
            self.again = again
            if calls:                       # a call in the last part: after the body
                last = self.stmt(n.next, d + 1)
                q[1] = ''
                if 'goto %s;' % label in body:
                    last = '%s:\n' % label + last
            body += last
            if self.steps == start and self.on_interrupt(n.cond):
                body = self.wait(d + 1) + body if 'continue;' in body else body + self.wait(d + 1)
                body = body.replace('    ' * (d + 1) + ';\n', '')
            if not before:
                if k == 'DoWhile':
                    return '%sdo {\n%s%s} while (%s);\n' % (p, body, p, self.bare(c))
                if k == 'While':
                    return '%swhile (%s) {\n%s%s}\n' % (p, self.bare(c), body, p)
                return first + '%sfor (%s; %s; %s) {\n%s%s}\n' % (p, q[0], self.bare(c), q[1], body, p)
            out = '%s%sif (!%s) {\n%s    break;\n%s}\n' % (before, p + '    ', self.atom(c), p + '    ', p + '    ')
            if k == 'DoWhile':
                if 'goto %s;' % label in body:
                    out = '%s:\n' % label + out
                return '%sfor (;;) {\n%s%s%s}\n' % (p, body, out, p)
            return first + '%sfor (%s; ; %s) {\n%s%s%s}\n' % (p, q[0], q[1], out, body, p)
        if k == 'Continue' and self.again:
            return p + 'goto %s;\n' % self.again
        if k == 'Return':
            if n.expr is None:
                return p + 'GIVE(0);\n'
            e, pre = self.apart(lambda: self.to(self.expr(n.expr), self.ret).code)
            before, e = self.before(pre, e, d)
            return before + p + 'GIVE(%s);\n' % self.bare(e)
        if k in ('Compound', 'Decl', 'DeclList', 'Case', 'Default', 'Break', 'Continue', 'Goto', 'Label'):
            return None
        return self.line(lambda: self.voided(n), d)

    def line(self, f, d):
        c, pre = self.apart(f)
        before, c = self.before(pre, self.bare(c), d)
        return before + ('    ' * d + c + ';\n' if not re.match(r'^(\(\w+\))?(T_\d+_|RESULT)$', c) else '')

    # ---------------------------------------------------------- statements
    def stmt(self, n, d):
        p = '    ' * d
        if self.paused and n is not None and not isinstance(n, A.EmptyStatement):
            s = self.pausing(n, d)
            if s is not None:
                return s
        if n is None or isinstance(n, A.EmptyStatement):
            return p + ';\n'
        k = type(n).__name__
        if k == 'Compound':
            self.scopes.append({})
            self.tags.append({})
            s = ''.join(self.stmt(x, d) for x in (n.block_items or []))
            self.scopes.pop()
            self.tags.pop()
            return s
        if k == 'Decl':
            return self.local(n, d)
        if k == 'DeclList':
            return ''.join(self.local(x, d) for x in n.decls)
        if k == 'If':
            s = '%sif (%s) {\n%s%s}' % (p, self.bare(self.cond(n.cond).code), self.stmt(n.iftrue, d + 1), p)
            if n.iffalse is not None:
                s += ' else {\n%s%s}' % (self.stmt(n.iffalse, d + 1), p)
            return s + '\n'
        if k == 'While':
            return '%swhile (%s) {\n%s%s}\n' % (p, self.bare(self.cond(n.cond).code), self.stmt(n.stmt, d + 1), p)
        if k == 'DoWhile':
            return '%sdo {\n%s%s} while (%s);\n' % (p, self.stmt(n.stmt, d + 1), p, self.bare(self.cond(n.cond).code))
        if k == 'For':
            if isinstance(n.init, A.DeclList):
                raise No('a declaration in for')
            q = [self.bare(self.voided(x)) if x is not None else '' for x in (n.init, None, n.next)]
            q[1] = self.bare(self.cond(n.cond).code) if n.cond is not None else ''
            return '%sfor (%s; %s; %s) {\n%s%s}\n' % (p, q[0], q[1], q[2], self.stmt(n.stmt, d + 1), p)
        if k == 'Switch':
            return '%sswitch (%s) {\n%s%s}\n' % (p, self.bare(self.cond(n.cond).code), self.stmt(n.stmt, d), p)
        if k in ('Case', 'Default'):
            s = p + ('case %s:\n' % self.expr(n.expr).code if k == 'Case' else 'default:\n')
            return s + (''.join(self.stmt(x, d + 1) for x in (n.stmts or [])) or p + '    ;\n')
        if k in ('Break', 'Continue'):
            return p + k.lower() + ';\n'
        if k == 'Goto':
            return p + 'goto %s;\n' % n.name
        if k == 'Label':
            return '%s:\n%s' % (n.name, self.stmt(n.stmt, d) or p + ';\n')
        if k == 'Return':
            back = self.back
            if n.expr is None:
                return p + ('{ BACK; return 0; }\n' if back else 'return 0;\n')
            if self.ret == ('void',):
                raise No('a value from a void routine')
            e = self.to(self.expr(n.expr), self.ret)
            c = '(uint32_t)' + self.atom(e.code) if ctype(e.ty) != 'uint32_t' else self.bare(e.code)
            return p + ('{ uint32_t r = %s; BACK; return r; }\n' % c if back else 'return %s;\n' % c)
        return p + self.bare(self.voided(n)) + ';\n'

    def voided(self, n):
        e = self.expr(n)
        return e.code if e.se else self.load(e).code

    @classmethod
    def bare(cls, c):
        while c[:1] == '(' and cls.atom(c) == c and c[1:2] != '{' and not re.match(r'^\((u?int\d+_t|void)\)', c):
            c = c[1:-1]
        return c

    def local(self, n, d):
        if 'extern' in n.storage or isinstance(n.type, A.FuncDecl) or (n.name is None):
            self.type(n.type)
            if n.name:
                self.scopes[-1][n.name] = ('extern', self.type(n.type))
            return ''
        if 'static' in n.storage:
            raise No('a static local')
        t = self.type(n.type)
        if t[0] in ('arr', 'struct') or n.name in self.addressed:
            at = self.slots
            self.slots += (size(t) + 3) // 4 * 4
            self.scopes[-1][n.name] = ('slot', t, at)
            if n.init is None:
                return ''
            if isinstance(n.init, A.InitList):
                raise No('a list as a start value')
        else:
            v = n.name if n.name not in self.used else '%s_%d' % (n.name, len(self.used))
            if v in ('at', 'M', 'r', 'now') or re.match(r'^t\d+$|^[UIE]\w*\d$', v):
                v += '_'
            self.used.add(v)
            if self.paused:
                self.frame.append((ctype(t), v))
                self.scopes[-1][n.name] = ('local', t, 'v->' + v)
                if n.init is None:              # the frame starts as 0
                    return ''
                return self.line(lambda: self.x_Assignment(A.Assignment('=', A.ID(n.name), n.init)).code, d)
            self.scopes[-1][n.name] = ('local', t, v)
            if n.init is None:
                return '%s%s %s = 0;\n' % ('    ' * d, ctype(t), v)
        if self.paused:
            return self.line(lambda: self.x_Assignment(A.Assignment('=', A.ID(n.name), n.init)).code, d)
        e = self.x_Assignment(A.Assignment('=', A.ID(n.name), n.init))
        if self.scopes[-1][n.name][0] == 'local':
            return '%s%s\n' % ('    ' * d, ctype(t) + ' ' + self.bare(e.code) + ';')
        return '    ' * d + self.bare(e.code) + ';\n'

    def function(self, n):
        name, t = n.decl.name, self.type(n.decl.type)
        self.inside, self.temps, self.slots, self.ret = name, 0, 0, t[1]
        self.used, self.addressed = set(), set()
        outer = self

        class Find(A.NodeVisitor):
            def visit_UnaryOp(s, u):
                if u.op == '&':
                    x = u.expr                  # arrays and structures are there anyway
                    if isinstance(x, A.ID):
                        outer.addressed.add(x.name)
                s.generic_visit(u)
        Find().visit(n.body)
        if self.paused is not None and name in self.pause:
            return self.waiting(n)
        for self.back in (False, True):         # the second time if it has a part of the stack
            self.temps = self.slots = 0
            self.used = set()
            mark, tmark = len(self.scopes), len(self.tags)
            self.scopes.append({})
            try:
                ps, start = self.parameters(n)
                body = self.stmt(n.body, 1)
            finally:
                del self.scopes[mark:], self.tags[tmark:]
            if not self.slots:
                break
        if self.slots:
            start = '    uint32_t at = LOCALS(0x%X);\n' % self.slots + start
            body = (body + '    BACK;\n').replace('BACK;', 'FREE(0x%X);' % self.slots)
        ret = self.ret
        kind = 0 if ret == ('void',) else {4: 1, 2: 2, 1: 3}[size(ret)]
        sig = 'uint32_t e_%s(%s)' % (name, ', '.join(ps) or 'void')
        return sig, start + body, kind, len(ps)

    def waiting(self, n):
        """a routine that waits: its C, what kind of result, how many arguments"""
        name = n.decl.name
        self.paused, self.frame, self.steps, self.agains, self.again = True, [], 0, [], None
        mark, tmark = len(self.scopes), len(self.tags)
        self.scopes.append({})
        try:
            ps, start = self.parameters(n)
            count = len(ps)
            start = ''
            for i, x in enumerate(n.decl.type.args.params if count else []):
                d = self.scopes[-1][x.name]
                if d[0] == 'slot':
                    start += '    U32(at + 0x%X) = ARG(%d);\n' % (d[2], i)
                else:
                    self.frame.append((ctype(d[1]), x.name))
                    self.scopes[-1][x.name] = ('local', d[1], 'v->' + x.name)
                    start += '    v->%s = %sARG(%d);\n' % (x.name, '' if ctype(d[1]) == 'uint32_t' else '(%s)' % ctype(d[1]), i)
            body = self.stmt(n.body, 1)
        finally:
            del self.scopes[mark:], self.tags[tmark:]
            self.paused = False
        out = 'struct %s {\n%s};\n' % (name, ''.join('    %s %s;\n' % f for f in self.frame) or '    int32_t none;\n')
        out += 'const uint32_t z_%s = FRAME(%s, 0x%X);\n' % (name, name, self.slots)
        out += 'void w_%s(uint32_t base)\n{\n    struct %s *v = (struct %s *)(M + base);\n' % (name, name, name)
        if self.slots:
            out += '    uint32_t at = base + ROUND(sizeof *v);\n'
        out += '\n    switch (PLACE(%s)) {\n%s    }\n' % (name, ''.join('    case %d: goto s%d;\n' % (k, k) for k in range(1, self.steps + 1)))
        ret = self.ret
        return out + start.replace('ARG(', 'ARG(%s, ' % name) + body + '    GIVE(0);\n}\n', '', 0 if ret == ('void',) else 1, count

    def parameters(self, n):
        ps, start = [], ''
        for i, p in enumerate(n.decl.type.args.params if n.decl.type.args else []):
            t = self.type(p.type)
            if t == ('void',):
                break
            t = ('ptr', t[1]) if t[0] == 'arr' else ('ptr', t) if t[0] == 'func' else t
            if t[0] == 'struct' or p.name in self.addressed:
                if size(t) > 4:
                    raise No('a big structure as a parameter')
                ps.append('uint32_t p%d' % i)
                self.scopes[-1][p.name] = ('slot', t, self.slots)
                start += '    U32(at + 0x%X) = p%d;\n' % (self.slots, i)
                self.slots += 4
            else:
                plain = ctype(t) == 'uint32_t'
                ps.append('uint32_t %s' % (p.name if plain else 'p%d' % i))
                self.scopes[-1][p.name] = ('local', t, p.name)
                if not plain:
                    start += '    %s %s = (%s)p%d;\n' % (ctype(t), p.name, ctype(t), i)
            self.used.add(p.name)
        return ps, start

    def loops_on(self, n):
        """whether a loop of the routine's goes on until an interrupt sets something"""
        outer, found = self, []

        class Loop(A.NodeVisitor):
            def loop(s, w):
                class Id(A.NodeVisitor):
                    def visit_ID(s, i):
                        if i.name in outer.volatile:
                            found.append(i.name)
                if w.cond is not None:
                    Id().visit(w.cond)
                s.generic_visit(w)
            visit_While = visit_DoWhile = visit_For = loop
        Loop().visit(n.body)
        return found

    def go(self):
        for x in self.tree.ext:
            if isinstance(x, A.Pragma):
                pass                            # Watcom 10.0 packs every structure (-zp1)
            elif isinstance(x, A.Typedef):
                try:
                    self.scopes[0][x.name] = ('type', self.type(x.type))
                except No as e:
                    print('%s: %s: %s' % (self.path, x.name, e))
            elif isinstance(x, A.Decl):
                if x.name is None:
                    self.type(x.type)
                else:
                    self.scopes[0][x.name] = ('extern', self.type(x.type))
                    if 'volatile' in x.quals:
                        self.volatile.add(x.name)
            elif isinstance(x, A.FuncDef):
                self.scopes[0][x.decl.name] = ('extern', self.type(x.decl.type))
                if self.loops_on(x):
                    self.waits.add(x.decl.name)
                try:
                    self.functions[x.decl.name] = self.function(x)
                except No as e:
                    self.skipped[x.decl.name] = str(e)


def tries(entries, files, run):
    """what mmxdos-check -t tries each routine with: tries.inc"""
    kinds, tags = {}, []

    def tag(t):                     # a pointer's: 0 for what isn't one
        if t[0] != 'ptr':
            return 0
        t = t[1]
        n = t[1].tag or 'struct' if t[0] == 'struct' else {'func': 'routine'}.get(t[0], str(size(t)) if t[0] in ('int', 'ptr') else 'void')
        if n not in tags:
            tags.append(n)
        return tags.index(n) + 1

    def fields(t, at, deep=0):
        """the numbers in it: (address, bytes)"""
        if t[0] == 'int':
            return [(at, t[1])]
        if t[0] == 'arr' and t[2]:
            if t[1][0] == 'int' and t[1][1] == 1:       # text: longer than its place, it'd never be
                return []
            return [x for i in range(min(t[2], 12)) for x in fields(t[1], at + i * size(t[1]), deep + 1)]
        if t[0] == 'struct' and t[1].members:
            return [x for m, mt, b in t[1].members.values() for x in fields(mt, at + m, deep + 1)]
        return []

    things, out = {}, []
    for f in files:
        for name, d in f.scopes[0].items():
            if d[0] == 'extern' and d[1][0] != 'func':
                a, t = f.address(name), d[1]
                if a:
                    try:
                        e, n = (t[1], t[2] or 1) if t[0] == 'arr' else (t, 1)
                        while e[0] == 'arr':
                            e, n = e[1], n * (e[2] or 1)
                        k = tag(('ptr', e))
                        things[k, a] = (size(e), max(n, things.get((k, a), (0, 0))[1]))
                    except No:
                        pass
    for f in files:
        for name in f.functions:
            if name not in run:
                continue
            p = [tag(t) for t in f.scopes[0][name][1][2]]
            use = set()
            for a, t in f.uses.get(name, {}).items():
                use |= set(fields(t, a))
            nums = set(f.numbers.get(name, ()))
            nums = sorted(x & 0xFFFFFFFF for x in nums | {x + 1 for x in nums} | {x - 1 for x in nums})
            out.append((name, p, sorted(use), nums))
    inside = {}
    for f in files:
        for tg in f.tags[0].values():
            if tg.members and tg.tag in tags:
                inside[tags.index(tg.tag) + 1] = sorted(set(fields(('struct', tg), 0)))
    with open(os.path.join(OUT, 'tries.inc'), 'w') as o:
        o.write('/* Made by tools/port_c.py, for mmxdos-check -t: what each routine takes and uses. */\n')
        o.write('static const struct thing things[] = {      /* what is there to point at: kind, address, size, count */\n')
        for (k, a), (s, n) in sorted(things.items()):
            o.write('    { %d, 0x%X, %d, %d },\n' % (k, a, s, n))
        o.write('};\n')
        for k, v in sorted(inside.items()):
            o.write('static const uint32_t in_%d[] = { %s };\n' % (k, ', '.join('0x%X' % (a << 3 | s) for a, s in v)))
        o.write('static const struct { const uint32_t *fields; int count; } insides[] = { %s };\n' %
                ', '.join('{ in_%d, %d }' % (k, len(inside[k])) if k in inside else '{ 0, 0 }' for k in range(len(tags) + 1)))
        for name, p, use, nums in out:
            o.write('static const uint32_t u_%s[] = { %s };\n' % (name, ', '.join('0x%X' % (a << 3 | s) for a, s in use) or '0'))
            o.write('static const uint32_t n_%s[] = { %s };\n' % (name, ', '.join('0x%X' % x for x in nums) or '0'))
        o.write('static const struct try tries[] = {\n')
        for name, p, use, nums in out:
            o.write('    { "%s", { %s }, u_%s, %d, n_%s, %d },\n' % (name, ', '.join(map(str, p)) or '0', name, len(use), name, len(nums)))
        o.write('};\n')


# match/ words these otherwise since a build that saved their frames: here they keep the old frames, so
# that build's saved states still load
FRAMES = {
    'player_talk': [('int16_t hit;\n    int32_t n;', 'int32_t hit;'), ('(int16_t)RESULT', '(int32_t)RESULT'),
                    ('if ((int16_t)(v->hit & 4))', 'if (v->hit & 4)'), ('v->n', 'v->hit')],
}


def frames(name, text):
    for old, new in FRAMES.get(name, ()):
        if old not in text:
            raise SystemExit('%s: no "%s"' % (name, old))
        text = text.replace(old, new)
    return text


def mended(name, body):
    first, changes = MENDED.get(name, ('', []))
    for a, b in changes:
        assert body.count(a) == 1, (name, a)
        body = body.replace(a, b)
    return first + body


def main():
    global HDR
    HDR = tempfile.mkdtemp(prefix='port_c')
    for h, text in HEADERS.items():
        open(os.path.join(HDR, h), 'w').write(text)
    img = Image(os.path.join(ROOT, 'gamefiles', 'MMXRUN.EXE'))
    syms = {}
    for a, (name, note) in load_symbols().items():
        syms.setdefault(name, a)
    names = {a: n for n, a in syms.items()}
    syms.update(load_aliases())
    game = set(re.findall(r'X\(0x[0-9A-F]+,\s*(\w+),', open(os.path.join(ROOT, 'game', 'mmx.h')).read()))
    paths = sorted(glob.glob(os.path.join(ROOT, 'match', '*.c')))
    every = set()
    first = [File(p, img, syms, every, names) for p in paths]
    for f in first:
        for x in f.tree.ext:
            if isinstance(x, A.FuncDef):
                every.add(x.decl.name)
    calls, bad = {}, {}
    for f in first:
        f.go()
        calls.update({k: f.calls.get(k, set()) for k in f.functions})
        bad.update(f.skipped)
    waits = set(WAITS)
    for f in first:
        waits |= f.waits
    while True:
        more = {k for k, c in calls.items() if k not in waits and c & (waits - ERRORS)}
        if not more:
            break
        waits |= more
    addresses = {n: a for n, a in ((n, first[0].address(n)) for n in every) if a}
    run = every - waits - set(bad) - game - set(LEAVE)
    run = {n for n in run if n in addresses}
    pause = {n for n in (every & waits) - game - set(LEAVE) - INTERRUPTS if n in addresses}
    if not os.path.isdir(OUT):
        os.makedirs(OUT)
    entries, files, paused, texts = [], [], [], []
    for p in paths:
        f = File(p, img, syms, run, names)
        f.paused, f.pause = False, pause
        f.go()
        bad.update(f.skipped)
        base = os.path.basename(p)
        out = ['/* Made by tools/port_c.py from match/%s, which has the comments: not to be edited. */\n'
               '#include "engine.h"\n' % base]
        n = 0
        for name, (sig, body, kind, count) in f.functions.items():
            if name in run:
                body = START.get(name, '') + mended(name, body)
                out.append('\n%s\n{\n%s    return 0;\n}\n' % (sig, body))
                entries.append((addresses[name], name, kind, count, sig))
                n += 1
        if n:
            open(os.path.join(OUT, base), 'w').write(''.join(out))
            files.append(base)
        out = ['/* Made by tools/port_c.py from match/%s, which has the comments: not to be edited. */\n'
               '#include "waits.h"\n' % base]
        plain = list(out)
        for name, (text, _, kind, count) in f.functions.items():
            if name in pause:
                text = frames(name, text)
                plain.append('\n' + text)
                out.append('\n' + mended(name, text))
                paused.append((addresses[name], name, count))
        if len(out) > 1:
            open(os.path.join(OUT, 'waits_' + base), 'w').write(''.join(out))
            texts += plain              # what's mended doesn't change the frames
    entries.sort()
    paused.sort()
    with open(os.path.join(OUT, 'waits.inc'), 'w') as o:
        o.write('/* Made by tools/port_c.py: the routines that wait, by address; their arguments */\n')
        o.write('#define WAITS_MADE 0x%Xu     /* another number when a frame may be another */\n' % zlib.crc32(''.join(texts).encode()))
        for a, name, count in paused:
            o.write('X(0x%06X, %s, (%s))\n' % (a, name, ', '.join(['uint32_t'] * count) or 'void'))
    with open(os.path.join(OUT, 'engine.inc'), 'w') as o:
        o.write('/* Made by tools/port_c.py: the routines, by address; what they return: 0 nothing, 1 32 bits, 2 16, 3 8 */\n')
        for a, name, kind, count, sig in entries:
            o.write('X(0x%06X, %s, %d, (%s))\n' % (a, name, kind, sig[sig.index('(') + 1:-1]))
    tries(entries, first, run)
    print('%d routines in %d files' % (len(entries), len(files)))
    print('%d that wait' % len(paused))
    print('in game/: %d' % len(every & game))
    for k, v in sorted(bad.items()):
        if True:
            print('not written: %s: %s' % (k, v))


if __name__ == '__main__':
    main()
