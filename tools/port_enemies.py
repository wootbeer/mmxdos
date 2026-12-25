"""The byte-matching C of the enemies and bosses (match/enemies/) as C for the port.

  python3 tools/port_enemies.py      writes port/engine/enemies/

The enemies' source is kept as it is written, with its names and comments. What is different on a machine
with other pointers than the game's is changed in place, and nothing else:

  HOST(p), KEEP(p, v)   a pointer kept in the game's memory is its 32-bit address: read, and set
  INTO(n), AT(p)        a number that's an address as a pointer, and the other way round
  NOTHING               the game's null: its address 0, which can be read
  STACK(type)           a local whose address is passed on: on the game's stack
  FIRST(a, b)           a is worked out before b, as the original does, where it matters
  view_left, view_right the Wide mode's edges (port/wide.c)

Each file's names (batton.h for batton.c) are its variables' places in the game's memory, from decomp/symbols.txt,
and the routines it calls. entries.c is how the rest of the port calls the enemies. mmxdos-check -t tries each
against the original; what it tries them with is from the machine code (tools/port_asm.py).
"""
import glob, os, re, sys
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
from gen_asm import Image, load_aliases, load_symbols, ROOT

SRC = os.path.join(ROOT, 'match', 'enemies')
OUT = os.path.join(ROOT, 'port', 'engine', 'enemies')

TOKEN = re.compile(r'''(?P<skip>\s+|\\\n|/\*.*?\*/|//[^\n]*)|(?P<num>0[xX][0-9A-Fa-f]+[uUlL]*|\d+\.\d*|\d+[uUlL]*)|(?P<id>[A-Za-z_]\w*)
|(?P<str>"(?:\\.|[^"\\])*")|(?P<chr>'(?:\\.|[^'\\])*')|(?P<op>\.\.\.|<<=|>>=|->|\+\+|--|<<|>>|<=|>=|==|!=|&&|\|\||[-+*/%&|^]=|\#\#|[-+*/%&|^~!<>=?:;,.(){}\[\]\#])''', re.X | re.S)

# where the Wide mode moves the edges of what's in view (port/wide.c has the original's): in these, camera_x's place
# in the file (the how-manyeth) and the edge it stands for
EDGES = {'bee_blader.c': {6: 'left', 7: 'right'}, 'boss_door.c': {2: 'left', 3: 'right'}, 'd_rex.c': {4: 'left', 5: 'right'},
         'eagle_wind.c': {3: 'left', 4: 'right'}, 'falling_rocks.c': {2: 'left', 3: 'right'},
         'sigma_door.c': {2: 'left', 3: 'right'}, 'storm_eagle.c': {2: 'left', 3: 'right'},
         'vile_runs.c': {2: 'right', 3: 'right'}, 'zero_leaves.c': {2: 'right'}}

# Where the order in which the original works things out matters, and C leaves it open: said outright.
# (An argument is pushed after those that follow it; go() finds these places.)
ORDER = {
    'breaking_wall.c': [('''            obj->y = (obj->top = (obj->bottom = obj->spawn_y) - 1 + obj->check_top - obj->check_bottom)
                    + obj->bottom >> 1;''', '''            obj->top = (obj->bottom = obj->spawn_y) - 1 + obj->check_top - obj->check_bottom;
            obj->y = obj->top + obj->bottom >> 1;''')],
    'cruiziler.c': [('cruiziler_burst(rand() % w + left, rand() % h + top);',
                     'long y = rand() % h + top;\n{}cruiziler_burst(rand() % w + left, y);')],
    'rangda_bangda.c': [('''                object_aim_at(eye[me->timer], (anim_args & rand()) - anim_arg_2 + player.x,
                        (anim_args & rand()) - anim_arg_2 + player.y, anim_arg_3);''',
                         '''                long y = (anim_args & rand()) - anim_arg_2 + player.y;
                object_aim_at(eye[me->timer], (anim_args & rand()) - anim_arg_2 + player.x, y, anim_arg_3);''')],
    'sigma.c': [('sigma_piece((rand() & 0xF) - 8, (rand() & 7) - 8, &stage_frames[flame_set + 23 + piece]);',
                 '{\n{}    long y = (rand() & 7) - 8;\n{}    sigma_piece((rand() & 0xF) - 8, y, &stage_frames[flame_set + 23 + piece]);\n{}}')],
}

INT, UINT, VOID = ('int', 4, True), ('int', 4, False), ('void',)
WORDS = 'const volatile extern static register unsigned signed char short int long void double float struct union __cdecl'.split()
# these change nothing that what's beside a call of them reads (layer_render: only the probe's own variables)
PURE = {'layer_render', 'object_aim_dir', 'abs_', 'map_attr_at', 'map_get_block', 'solid_at', 'abs', 'dialog_run', 'object_next_x', 'object_next_y'}


class No(Exception):
    pass


class T:                                # a token: its text, and where it's from (None: made)
    __slots__ = 'kind text file s e hide'.split()

    def __init__(self, kind, text, file=None, s=0, e=0, hide=frozenset()):
        self.kind, self.text, self.file, self.s, self.e, self.hide = kind, text, file, s, e, hide

    def __repr__(self):
        return self.text


class Struct:
    def __init__(self, tag):
        self.tag, self.members = tag, {}


def tokens(text, file, s=0, e=None):
    out, e = [], len(text) if e is None else e
    while s < e:
        m = TOKEN.match(text, s, e)
        if not m:
            raise No('%s: what is %r' % (file.name, text[s:s + 20]))
        if m.lastgroup != 'skip':
            out.append(T(m.lastgroup, m.group(), file, m.start(), m.end()))
        s = m.end()
    return out


class Text:                             # a source file, and the changes to it
    def __init__(self, path):
        self.path, self.name = path, os.path.basename(path)
        self.text = open(path).read()
        self.edits = {}                 # (start, end) of what's replaced, or (place, place) for what's put in
        self.order, self.wrapped = 0, set()

    def put(self, s, e, new, close=False):
        """replace s..e; s == e: put in (what opens: the outer first; what closes: the inner first)"""
        if s != e:
            old = self.edits.get(('r', s, e))
            assert old in (None, new), (self.name, self.text[s:e], old, new)
            self.edits['r', s, e] = new
        else:
            k = ('c' if close else 'o', s, new, self.order)
            self.order += 1
            self.edits[k] = new

    def result(self):
        spots = []
        for k, new in self.edits.items():
            if k[0] == 'r':
                spots.append((k[1], 2, 0, k[2], new))
            elif k[0] == 'o':
                spots.append((k[1], 1, k[3], k[1], new))
            else:
                spots.append((k[1], 0, k[3], k[1], new))
        out, at = [], 0
        for s, _, _, e, new in sorted(spots):
            assert s >= at, (self.name, self.text[s - 40:e + 20], new)
            out += [self.text[at:s], new]
            at = e
        return ''.join(out) + self.text[at:]


class N:                                # a part of an expression
    def __init__(self, kind, first, last, **kw):
        self.kind, self.first, self.last = kind, first, last
        self.ty = None
        self.reads, self.writes, self.rand = set(), set(), False
        self.__dict__.update(kw)


def isptr(t):
    return t[0] in ('ptr', 'arr')


class File:
    def __init__(self, path, headers):
        self.main = Text(path)
        self.headers = headers          # name -> Text, shared: their changes are the same for all
        self.macros, self.tags, self.scopes = {}, {}, [{}]
        self.used, self.externs, self.defined = [], {}, []
        self.pointers, self.seen, self.members_used = None, {}, set()
        self.casts, self.routines, self.edges, self.last = {}, set(), 0, 0
        self.toks = self.read(self.main)
        self.i = 0

    # ------------------------------------------------------------ reading
    def read(self, f):
        out, on, text = [], [], f.text
        pos = 0
        lines = []
        for m in re.finditer(r'(?:[^\n\\]|\\.|\\\n)*(?:\n|$)', text):
            if m.group():
                lines.append((m.start(), m.end()))
        # a comment that goes over lines is no directive
        buf = None
        for s, e in lines:
            if s < pos:
                continue
            line = text[s:e]
            if line.lstrip().startswith('#'):
                d = tokens(text, f, s, e) if text.find('/*', s, e) < 0 or text.find('*/', s, e) > 0 else None
                if d is None:                               # its comment goes on
                    e = text.index('*/', s) + 2
                    d = tokens(text, f, s, e)
                pos = e
                if buf is not None:
                    out += self.expand(tokens(text, f, buf, s))
                    buf = None
                what = d[1].text
                rest = d[2:]
                if what in ('ifdef', 'ifndef', 'if'):
                    v = self.cond(rest, what) if all(on) else False
                    on.append(v)
                    self.taken = getattr(self, 'taken', [])
                    self.taken.append(v)
                elif what == 'elif':
                    on[-1] = not self.taken[-1] and self.cond(rest, 'if')
                    self.taken[-1] |= on[-1]
                elif what == 'else':
                    on[-1] = not self.taken[-1]
                elif what == 'endif':
                    on.pop()
                    self.taken.pop()
                elif not all(on):
                    pass
                elif what == 'include':
                    if rest[0].kind == 'str':
                        n = rest[0].text[1:-1]
                        out += self.read(self.headers[n])
                elif what == 'define':
                    name, body, args = rest[0], rest[1:], None
                    if body and body[0].text == '(' and body[0].s == name.e:
                        k = [t.text for t in body].index(')')
                        args = [t.text for t in body[1:k] if t.text != ',']
                        body = body[k + 1:]
                    self.macros[name.text] = (args, body)
                elif what == 'undef':
                    self.macros.pop(rest[0].text, None)
                elif what != 'pragma':
                    raise No('#' + what)
            elif all(on):
                if buf is None:
                    buf = s
                # over the end of a comment
                k = s
                while True:
                    a = text.find('/*', k, e)
                    if a < 0:
                        break
                    k = text.index('*/', a) + 2
                    if k > e:
                        e = text.find('\n', k) + 1 or len(text)
                pos = e
            else:
                k = text.find('/*', s, e)
                if k >= 0 and text.find('*/', k) > e:
                    pos = text.index('*/', k) + 2
        if buf is not None:
            out += self.expand(tokens(text, f, buf, len(text)))
        return out

    def cond(self, toks, what):
        if what == 'ifdef':
            return toks[0].text in self.macros
        if what == 'ifndef':
            return toks[0].text not in self.macros
        s = ' '.join(t.text for t in toks)
        m = re.match(r'^(!\s*)?defined \(? ?(\w+) ?\)?$', s)
        if not m:
            raise No('#if ' + s)
        return (m.group(2) in self.macros) != bool(m.group(1))

    def expand(self, toks):
        out, toks = [], list(reversed(toks))
        while toks:
            t = toks.pop()
            m = self.macros.get(t.text) if t.kind == 'id' and t.text not in t.hide else None
            if m is None or (m[0] is not None and not (toks and toks[-1].text == '(')):
                out.append(t)
                continue
            hide = t.hide | {t.text}
            args, body = m
            given = {}
            if args is not None:
                toks.pop()
                parts, deep = [[]], 0
                while True:
                    x = toks.pop()
                    if x.text == ')' and not deep:
                        break
                    if x.text == ',' and not deep:
                        parts.append([])
                        continue
                    deep += (x.text in '([') - (x.text in ')]')
                    parts[-1].append(x)
                given = dict(zip(args, parts))
            new = []
            i = 0
            while i < len(body):
                b = body[i]
                if i + 2 < len(body) and body[i + 1].text == '##':
                    a, c = [''.join(x.text for x in given.get(y.text, [y])) for y in (b, body[i + 2])]
                    new.append(T('id', a + c, hide=hide))
                    i += 3
                    continue
                if b.text in given:
                    new += self.expand(given[b.text])
                else:
                    new.append(T(b.kind, b.text, b.file, b.s, b.e, b.hide | hide))
                i += 1
            toks += reversed(new)
        return out

    # ------------------------------------------------------- declarations
    @property
    def t(self):
        return self.toks[self.i] if self.i < len(self.toks) else T('end', '')

    def next(self, want=None):
        t = self.t
        if want is not None and t.text != want:
            raise No('%s instead of %s at %s' % (t.text, want, self.place(t)))
        self.i += 1
        return t

    @staticmethod
    def place(t):
        return '%s:%d' % (t.file.name, t.file.text.count('\n', 0, t.s) + 1) if t.file else '?'

    def got(self, text):
        if self.t.text == text:
            self.i += 1
            return True
        return False

    def istype(self, t):
        return t.kind == 'id' and (t.text in WORDS or t.text == 'typedef' or (self.find(t.text) or ('',))[0] == 'type')

    def find(self, name):
        for s in reversed(self.scopes):
            if name in s:
                return s[name]
        return None

    def specifiers(self):
        """what's before the names: storage, type"""
        words, ty, storage = [], None, None
        first = self.t
        while self.istype(self.t) and not (ty and self.t.kind == 'id' and self.t.text not in WORDS):
            t = self.next()
            if t.text in ('extern', 'static', 'typedef'):
                storage = t.text
            elif t.text in ('struct', 'union'):
                tag = self.next().text if self.t.kind == 'id' else None
                st = self.tags.get(tag) or Struct(tag)
                if tag:
                    self.tags[tag] = st
                if self.got('{'):
                    self.members(st)
                ty = ('struct', st)
            elif t.text in ('const', 'volatile', 'register', '__cdecl'):
                pass
            elif t.text in WORDS:
                words.append(t.text)
            else:
                ty = self.find(t.text)[1]
        if ty is None:
            if 'void' in words:
                ty = VOID
            elif 'double' in words or 'float' in words:
                ty = ('double',)
            else:
                n = 1 if 'char' in words else 2 if 'short' in words else 4
                ty = ('int', n, 'unsigned' not in words and (n > 1 or 'signed' in words))
        return storage, ty, first, self.toks[self.i - 1]

    def members(self, st):
        while not self.got('}'):
            _, ty, a, b = self.specifiers()
            while not self.got(';'):
                if self.t.text == ':':
                    name, t = None, ty
                else:
                    stars, name, t = self.declarator(ty)
                    if name:
                        self.pointer_edit(a, b, stars, t)
                if self.got(':'):
                    self.next()
                    t = ('bits', t)
                if name:
                    st.members[name.text] = t
                self.got(',')

    def declarator(self, ty):
        """-> the *s, the name, the type"""
        stars = []
        while self.t.text in ('*', 'const', 'volatile', '__cdecl'):
            t = self.next()
            if t.text == '*':
                ty = ('ptr', ty)
                stars.append(t)
        inner = None
        name = None
        if self.t.text == '(' and self.toks[self.i + 1].text in ('*', '__cdecl'):
            self.next()
            at = self.i
            deep = 1
            while deep:
                x = self.next().text
                deep += (x == '(') - (x == ')')
            inner = (at, self.i)
        elif self.t.kind == 'id':
            name = self.next()
        dims, f = [], None
        while True:
            if self.got('['):
                n = None
                while not self.got(']'):
                    n = self.next().text
                dims.append(n)
            elif self.t.text == '(':
                self.next()
                params, names = [], []
                while not self.got(')'):
                    if self.got('...'):
                        params.append(('...',))
                        names.append(None)
                        continue
                    _, pt, a, b = self.specifiers()
                    _, pn, pt = self.declarator(pt)
                    params.append(('ptr', pt[1]) if pt[0] == 'arr' else ('ptr', pt) if pt[0] == 'func' else pt)
                    names.append(pn)
                    self.got(',')
                if params == [VOID]:
                    params, names = [], []
                f = (params, names)
            else:
                break
        if f is not None:
            ty = ('func', ty, f[0], f[1])
        for d in reversed(dims):
            ty = ('arr', ty, d)
        if inner:
            back = self.i
            self.i = inner[0]
            _, name, ty = self.declarator(ty)
            self.i = back
        return stars, name, ty

    def pointer_edit(self, a, b, stars, t):
        """a declaration of pointers that are in the game's memory"""
        while t[0] == 'arr':
            t = t[1]
        if t[0] == 'ptr' and stars:
            assert len(stars) == 1, 'pointers to pointers at ' + self.place(a)
            f = a.file
            s = f.text[a.s:b.e]
            w = re.match(r'(extern\s+)?', s).end()
            if self.pointers is a:                  # the second of the kind
                f.put(stars[0].s, stars[0].e, '')
                return
            self.pointers = a
            f.put(a.s + w, a.s + w, 'PTR_TO(')
            f.put(b.e, stars[0].e, ') ' if f.text[b.e:stars[0].e] != '*' else ')')
        elif self.pointers is a:
            raise No('pointers and others at ' + self.place(a))
        elif t[0] == 'ptr':
            if a.file is self.main:
                raise No('a pointer to a routine in memory at ' + self.place(a))

    def typename(self):
        _, ty, a, b = self.specifiers()
        stars, _, ty = self.declarator(ty)
        return ty, a, self.toks[self.i - 1], stars, b

    # --------------------------------------------------------- expressions
    LEVELS = [('||',), ('&&',), ('|',), ('^',), ('&',), ('==', '!='), ('<', '>', '<=', '>='), ('<<', '>>'), ('+', '-'), ('*', '/', '%')]

    def expr(self):
        a = self.assign()
        while self.t.text == ',':
            op = self.next()
            b = self.assign()
            a = N('bin', a.first, b.last, op=op, a=a, b=b)
        return a

    def assign(self):
        a = self.tern()
        if self.t.kind == 'op' and self.t.text in ('=', '+=', '-=', '*=', '/=', '%=', '&=', '|=', '^=', '<<=', '>>='):
            op = self.next()
            b = self.assign()
            return N('set', a.first, b.last, op=op, a=a, b=b)
        return a

    def tern(self):
        c = self.binary(0)
        if self.got('?'):
            a = self.expr()
            self.next(':')
            b = self.tern()
            return N('tern', c.first, b.last, c=c, a=a, b=b)
        return c

    def binary(self, k):
        if k == len(self.LEVELS):
            return self.unary()
        a = self.binary(k + 1)
        while self.t.kind == 'op' and self.t.text in self.LEVELS[k]:
            op = self.next()
            b = self.binary(k + 1)
            a = N('bin', a.first, b.last, op=op, a=a, b=b)
        return a

    def unary(self):
        t = self.t
        if t.text in ('!', '~', '-', '+', '*', '&', '++', '--'):
            self.next()
            a = self.unary()
            return N('pre', t, a.last, op=t, a=a)
        if t.text == 'sizeof':
            self.next()
            if self.t.text == '(' and self.istype(self.toks[self.i + 1]):
                self.next()
                self.typename()
                return N('num', t, self.next(')'), v=None)
            a = self.unary()
            return N('sizeof', t, a.last, a=a)
        if t.text == '(' and self.istype(self.toks[self.i + 1]):
            self.next()
            ty, a, b, stars, w = self.typename()
            self.next(')')
            x = self.unary()
            return N('cast', t, x.last, to=ty, a=x, named=(a, b, stars, w))
        return self.postfix()

    def postfix(self):
        t = self.next()
        if t.text == '(':
            a = self.expr()
            e = N('paren', t, self.next(')'), a=a)
        elif t.kind == 'num':
            e = N('num', t, t, v=t.text)
        elif t.kind in ('chr', 'str'):
            e = N(t.kind, t, t)
        elif t.kind == 'id':
            e = N('id', t, t, name=t.text)
        else:
            raise No('%s at %s' % (t.text, self.place(t)))
        while True:
            t = self.t
            if t.text == '[':
                self.next()
                i = self.expr()
                e = N('index', e.first, self.next(']'), a=e, i=i)
            elif t.text == '(':
                self.next()
                args = []
                while self.t.text != ')':
                    args.append(self.assign())
                    self.got(',')
                e = N('call', e.first, self.next(')'), f=e, args=args)
            elif t.text in ('.', '->'):
                self.next()
                m = self.next()
                e = N('member', e.first, m, a=e, op=t, m=m)
            elif t.text in ('++', '--'):
                self.next()
                e = N('post', e.first, t, a=e, op=t)
            else:
                return e

    # ------------------------------------------------------------- changes
    def wrap(self, n, before, after):
        a, b = n.first, n.last
        if not a.file or a.file is not b.file:
            raise No('a change across a macro at %s: %s' % (self.place(a if a.file else b), before))
        if (a.s, b.e, before) in a.file.wrapped:        # in a macro that's used again
            return
        a.file.wrapped.add((a.s, b.e, before))
        a.file.put(a.s, a.s, before)
        b.file.put(b.e, b.e, after, True)

    def text_at(self, text):
        if not hasattr(File, 'image'):
            File.image = Image(os.path.join(ROOT, 'gamefiles', 'MMXRUN.EXE'))
        i = self.image.data.find(eval('b' + text) + b'\0')
        if i < 0:
            raise No('%s is not in the game' % text)
        return self.image.data_base + i

    def replace(self, a, b, new):
        if not a.file or a.file is not b.file:
            raise No('a change in a macro at %s: %s' % (self.place(a if a.file else b), new))
        a.file.put(a.s, b.e, new)

    def null(self, n):
        while n.kind == 'paren' or n.kind == 'cast' and n.to[0] == 'ptr':
            n = n.a
        return n if n.kind == 'num' and n.v == '0' else None

    def stored(self, n):
        """whether a pointer read from here is one in the game's memory"""
        while n.kind == 'paren':
            n = n.a
        if n.kind == 'id':
            return self.find(n.name)[0] == 'extern'
        if n.kind == 'index':
            a = n.a
            while a.kind in ('paren', 'index'):
                a = a.a
            return not (a.kind == 'id' and self.find(a.name)[0] == 'local' and a.ty[0] == 'arr')
        return n.kind == 'member' or n.kind == 'pre' and n.op.text == '*'

    def value(self, n, want=None):
        """n where its value is used; want: the type it's for"""
        self.walk(n)
        t = n.ty
        if t[0] == 'func':                              # its address
            self.routines.add(n.name)
            self.replace(n.first, n.last, 'ROUTINE(%s)' % n.name)
            return
        if getattr(n, 'shared', False) is True:
            raise No('%s as a whole at %s' % (self.src(n), self.place(n.first)))
        if want is not None and want[0] == 'ptr':
            z = self.null(n)
            if z is not None and t[0] in ('int', 'ptr'):
                self.replace(z.first, z.last, 'NOTHING')
                return
        if t[0] == 'ptr' and self.lvalue(n) and self.stored(n):
            self.wrap(n, 'HOST(', ')')
        if want is not None:
            if want[0] == 'ptr' and t[0] == 'int':
                self.wrap(n, 'INTO(', ')')
            elif want[0] == 'int' and isptr(t):
                self.wrap(n, 'AT(', ')')

    def lvalue(self, n):
        while n.kind == 'paren':
            n = n.a
        return n.kind in ('id', 'index', 'member') or n.kind == 'pre' and n.op.text == '*'

    def truth(self, n):
        self.value(n)
        if isptr(n.ty):
            self.wrap(n, '(', ' != NOTHING)')

    def flags(self, n, *of):
        for x in of:
            n.reads |= x.reads
            n.writes |= x.writes
            n.rand |= x.rand

    def walk(self, n):
        """its type, the changes in it"""
        k = n.kind
        if k == 'paren':
            self.walk(n.a)
            n.ty = n.a.ty
            self.flags(n, n.a)
        elif k == 'num':
            n.ty = INT if n.v and '.' not in n.v else UINT if n.v is None else ('double',)
        elif k == 'chr':
            n.ty = INT
        elif k == 'str':
            n.ty = ('ptr', ('int', 1, False))
            self.replace(n.first, n.last, 'TEXT(0x%06X, %s)' % (self.text_at(n.first.text), n.first.text))
        elif k == 'id':
            d = self.find(n.name)
            if d is None:
                raise No('%s is not declared at %s' % (n.name, self.place(n.first)))
            n.ty = d[1]
            n.reads = {n.name}
            if d[0] == 'extern':
                if n.name not in self.used:
                    self.used.append(n.name)
                self.seen.setdefault(n.name, []).append(n.first)
                if n.name == 'camera_x' and n.first.file is self.main:
                    k = self.main.text.count('camera_x', 0, n.first.s) + 1
                    if k in EDGES.get(self.main.name, ()):
                        side = EDGES[self.main.name][k]
                        self.main.put(n.first.e, n.first.e, ' %s view_%s' % ('-' if side == 'left' else '+', side), True)
                        self.edges += 1
            elif n.name in self.shared:
                n.shared = True
        elif k == 'index':
            self.value(n.a)
            self.value(n.i)
            n.ty = n.a.ty[1]
            self.flags(n, n.a, n.i)
        elif k == 'member':
            if n.op.text == '->':
                self.value(n.a)
                st = n.a.ty[1]
            else:
                self.walk(n.a)
                st = n.a.ty
                if getattr(n.a, 'shared', False):                   # x.y: x->y
                    self.replace(n.op, n.op, '->')
                    n.a.shared = 'done'
            if st[0] != 'struct' or n.m.text not in st[1].members:
                raise No('no member %s at %s' % (n.m.text, self.place(n.m)))
            n.ty = st[1].members[n.m.text]
            if n.ty[0] == 'bits':
                n.ty = n.ty[1]
            self.flags(n, n.a)
            n.reads.add(n.m.text)
            self.members_used.add(n.m.text)
        elif k == 'pre':
            op = n.op.text
            if op == '!':
                self.value(n.a)
                if isptr(n.a.ty):
                    self.replace(n.op, n.op, '(')
                    self.wrap(n.a, '', ' == NOTHING)')
                n.ty = INT
            elif op == '&':
                self.walk(n.a)
                n.ty = ('ptr', n.a.ty)
                if getattr(n.a, 'shared', False):
                    n.a.shared = 'done'
                    self.replace(n.op, n.op, '')
            elif op == '*':
                self.value(n.a)
                n.ty = n.a.ty[1]
                n.reads.add('*')
            elif op in ('++', '--'):
                self.walk(n.a)
                n.ty = n.a.ty
                n.writes = self.place_of(n.a)
                if n.ty[0] == 'ptr' and self.stored(n.a):
                    raise No('++ of a pointer in memory at ' + self.place(n.first))
            else:
                self.value(n.a)
                n.ty = n.a.ty if n.a.ty[1:2] == (4,) else INT
            self.flags(n, n.a)
        elif k == 'post':
            self.walk(n.a)
            n.ty = n.a.ty
            self.flags(n, n.a)
            n.writes |= self.place_of(n.a)
            if n.ty[0] == 'ptr' and self.stored(n.a):
                raise No('++ of a pointer in memory at ' + self.place(n.first))
        elif k == 'sizeof':
            self.walk(n.a)
            n.ty = UINT
        elif k == 'cast':
            t = n.to
            if t[0] == 'ptr' and t[1][0] == 'ptr' and t[1][1][0] != 'func':
                a, b, stars, w = n.named
                assert len(stars) == 2
                a.file.put(a.s, a.s, 'PTR_TO(')
                a.file.put(w.e, stars[0].e, ')')
            f = n.a
            while f.kind == 'paren':
                f = f.a
            if f.kind == 'id' and self.find(f.name)[1][0] == 'func':        # a routine as one of another kind
                n.routine = f.name
                n.ty = t
                return
            self.value(n.a, t if t[0] == 'ptr' and t[1][0] != 'func' or t[0] == 'int' else None)
            n.ty = t
            self.flags(n, n.a)
        elif k == 'tern':
            self.truth(n.c)
            self.walk(n.a), self.walk(n.b)
            t = n.a.ty if isptr(n.a.ty) else n.b.ty
            if isptr(t):
                t = ('ptr', t[1])
                self.again(n.a, t), self.again(n.b, t)
            n.ty = t if isptr(t) else self.usual(n.a.ty, n.b.ty)
            self.flags(n, n.c, n.a, n.b)
        elif k == 'bin':
            self.binop(n)
        elif k == 'set':
            self.setting(n)
        elif k == 'call':
            self.call(n)
        else:
            raise No(k)

    def again(self, n, want):
        """what value() does after walk()"""
        z = self.null(n)
        if z is not None:
            self.replace(z.first, z.last, 'NOTHING')
        elif n.ty[0] == 'ptr' and self.lvalue(n) and self.stored(n):
            self.wrap(n, 'HOST(', ')')
        elif n.ty[0] == 'int' and want[0] == 'ptr':
            self.wrap(n, 'INTO(', ')')

    @staticmethod
    def usual(a, b):
        return ('double',) if 'double' in (a[0], b[0]) else UINT if UINT in (a, b) else INT

    def clash(self, a, b):
        """whether it matters which of two is first"""
        def meet(x, y):
            return x and y and ('*' in x or '*' in y or x & y)
        return a.rand and b.rand or meet(a.writes, b.reads | b.writes) or meet(b.writes, a.reads)

    def place_of(self, n):
        """what is written when n is: a variable, or a member of anything"""
        while n.kind in ('paren', 'index'):
            n = n.a
        return {n.name} if n.kind == 'id' else {n.m.text} if n.kind == 'member' else {'*'}

    def binop(self, n):
        op = n.op.text
        if op in ('&&', '||'):
            self.truth(n.a), self.truth(n.b)
            n.ty = INT
        elif op == ',':
            self.value(n.a), self.value(n.b)
            n.ty = n.b.ty
        else:
            self.walk(n.a), self.walk(n.b)
            pa, pb = isptr(n.a.ty), isptr(n.b.ty)
            for x, other in (n.a, pb), (n.b, pa):
                if op in ('==', '!=', '<', '>', '<=', '>=') and other and self.null(x) is not None:
                    self.again(x, ('ptr',))
                elif x.ty[0] == 'ptr' and self.lvalue(x) and self.stored(x):
                    self.wrap(x, 'HOST(', ')')
                elif op in ('==', '!=', '<', '>', '<=', '>=') and other and x.ty[0] == 'int':
                    self.wrap(x, 'INTO(', ')')
            if op in ('==', '!=', '<', '>', '<=', '>='):
                n.ty = INT
            elif pa and pb:
                n.ty = INT
            elif pa or pb:
                t = n.a.ty if pa else n.b.ty
                n.ty = ('ptr', t[1])
            elif op in ('<<', '>>'):
                n.ty = n.a.ty if n.a.ty[1:2] == (4,) else INT
            else:
                n.ty = self.usual(n.a.ty, n.b.ty)
            if self.clash(n.a, n.b):
                self.order(n)
        self.flags(n, n.a, n.b)

    def src(self, n):
        a, b = n.first, n.last
        return re.sub(r'\s+', ' ', a.file.text[a.s:b.e]) if a.file and a.file is b.file else '(a macro)'

    def setting(self, n):
        op = n.op.text
        self.walk(n.a)
        t = n.a.ty
        if t[0] == 'ptr' and self.stored(n.a):
            if op == '=':
                self.value(n.b, t)
                self.wrap(n, 'KEEP(', ')')
                f = n.op.file
                s = n.op.s
                while f.text[s - 1] == ' ':
                    s -= 1
                f.put(s, n.op.e, ',')
            else:
                self.value(n.b)
                self.wrap(n, 'KEEP(', ')')
                f = n.op.file
                s = n.op.s
                while f.text[s - 1] == ' ':
                    s -= 1
                f.put(s, n.op.e, ', HOST(%s) %s' % (self.src(n.a), op[0]))
        elif t[0] == 'ptr' and op != '=':
            self.value(n.b)
        else:
            self.value(n.b, t if t[0] in ('ptr', 'int') else None)
        if self.clash(n.a, n.b) if n.a.writes or op != '=' else False:
            self.order(n)
        n.ty = t
        self.flags(n, n.a, n.b)
        n.writes |= self.place_of(n.a)

    def call(self, n):
        f = n.f
        while f.kind == 'paren':
            f = f.a
        name = None
        if f.kind == 'cast':
            self.walk(f)
            t = f.ty[1]
            if getattr(f, 'routine', None):             # as one that returns something else
                tail = '_' + t[1][1].tag if t[1][0] == 'struct' else ''
                tail += ''.join('_short' for q in t[2] if q[0] == 'int' and q[1] == 2)
                self.casts[f.routine + tail] = (f.routine, t)
                self.replace(n.f.first, n.f.last, 'game_' + f.routine + tail)
            else:                                       # the routine an address in the game's memory is of
                if n.args or t[1] != INT:
                    raise No('a call by pointer at ' + self.place(n.first))
                m = n.f.first.file
                m.put(n.first.s, f.a.first.s, 'GAME(AT(' if isptr(f.a.ty) else 'GAME(')
                m.put(f.a.last.e, n.last.e, '))' if isptr(f.a.ty) else ')')
        else:
            if f.kind == 'id' and self.find(f.name) is None:        # it returns an int
                self.scopes[0][f.name] = ('extern', ('func', INT, [], []))
            self.walk(f)
            t = f.ty if f.ty[0] == 'func' else f.ty[1]
            name = f.name if f.kind == 'id' else None
        for i, a in enumerate(n.args):
            self.value(a, t[2][i] if i < len(t[2]) else None)
            x = a
            while x.kind == 'paren':
                x = x.a
            if isptr(a.ty):
                self.passed(x)
        if not t[2] and n.args and name:                # not said what it takes
            t[2].extend(('ptr', a.ty[1]) if isptr(a.ty) else INT for a in n.args)
        n.ty = t[1]
        for i, a in enumerate(n.args):
            for b in n.args[i + 1:]:
                if self.clash(a, b):
                    self.order(n)
        self.flags(n, *n.args)
        if name == 'rand':
            n.rand = True
        else:
            n.reads.add('*')
            if name not in PURE:
                n.writes.add('*')

    def order(self, n):
        a = n.first.s
        line = self.main.text[self.main.text.rfind('\n', 0, a) + 1:]
        if not any(line.lstrip().startswith(old.lstrip().split('\n')[0]) for old, _ in ORDER.get(self.main.name, ())):
            raise No('the order matters at %s: %s' % (self.place(n.first), self.src(n)))

    def passed(self, x):
        """a local whose address goes to a routine"""
        while True:
            if x.kind in ('member', 'index') and x.ty[0] == 'ptr':      # one of its pointers
                return
            if x.kind in ('paren', 'cast', 'member', 'index'):
                if x.kind == 'member' and x.op.text == '->' or x.kind == 'index' and x.a.ty[0] == 'ptr':
                    return
                x = x.a
            elif x.kind == 'pre' and x.op.text == '&':
                x = x.a
            elif x.kind == 'bin' and x.op.text in '+-':
                x = x.a if isptr(x.a.ty) else x.b
            else:
                break
        if x.kind == 'id':
            d = self.find(x.name)
            if d[0] == 'local' and d[1][0] != 'ptr' and x.name not in self.shared:
                self.need.add(x.name)

    # ---------------------------------------------------------- statements
    def statement(self):
        t = self.t
        w = t.text
        if w == '{':
            self.next()
            self.scopes.append({})
            while not self.got('}'):
                self.statement()
            self.scopes.pop()
        elif w == ';':
            self.next()
        elif w in ('if', 'while', 'switch'):
            self.next()
            self.next('(')
            e = self.expr()
            (self.value if w == 'switch' else self.truth)(e)
            self.next(')')
            self.statement()
            if w == 'if' and self.got('else'):
                self.statement()
        elif w == 'do':
            self.next()
            self.statement()
            self.next('while')
            self.next('(')
            self.truth(self.expr())
            self.next(')')
            self.next(';')
        elif w == 'for':
            self.next()
            self.next('(')
            for k, end in enumerate(';;)'):
                if self.t.text != end:
                    e = self.expr()
                    (self.truth if k == 1 else self.value)(e)
                self.next(end)
            self.statement()
        elif w in ('break', 'continue'):
            self.next()
            self.next(';')
        elif w == 'goto':
            self.next(), self.next(), self.next(';')
        elif w == 'return':
            self.next()
            if self.t.text != ';':
                self.value(self.expr(), self.ret)
            self.next(';')
        elif w == 'case':
            self.next()
            self.tern_case()
            self.next(':')
        elif w == 'default':
            self.next()
            self.next(':')
        elif t.kind == 'id' and self.toks[self.i + 1].text == ':':
            self.next(), self.next()
        elif self.istype(t):
            self.locals()
        else:
            e = self.expr()
            if e.kind == 'set' or not (self.lvalue(e)):
                self.walk(e)
            self.next(';')

    def tern_case(self):
        self.walk(self.binary(0))

    def locals(self):
        storage, ty, a, b = self.specifiers()
        names = []
        while True:
            stars, name, t = self.declarator(ty)
            self.scopes[-1][name.text] = (storage if storage == 'extern' else 'local', t)
            if storage == 'extern':
                raise No('a declaration inside at ' + self.place(name))
            names.append(name.text)
            if name.text in self.wanted:
                if t[0] != 'struct' or names[1:] or self.t.text != ';':
                    raise No('%s, passed by address, at %s' % (name.text, self.place(name)))
                self.shared.add(name.text)
                self.main.put(a.s, self.t.e, 'STACK(%s, %s);' % (self.main.text[a.s:b.e], name.text))
            if self.got('='):
                if self.t.text == '{':
                    raise No('a list at ' + self.place(self.t))
                self.value(self.assign(), t)
            if self.got(';'):
                break
            self.next(',')

    def go(self, wanted, skip, kinds):
        """wanted: per routine, the locals that must be in the game's memory; skip: not written;
        kinds: of the routines in all the files"""
        self.kinds = kinds
        self.wants = {}
        while self.i < len(self.toks):
            if self.got(';'):
                continue
            storage, ty, a, b = self.specifiers()
            while not self.got(';'):
                stars, name, t = self.declarator(ty)
                if storage == 'typedef':
                    self.scopes[0][name.text] = ('type', t)
                    self.got(',')
                    continue
                if t[0] != 'func':
                    self.pointer_edit(a, b, stars, t)
                if t[0] == 'func' and not t[2] and self.kinds.get(name.text, VOID)[2:3] not in ((), ([],)):
                    a, b = self.toks[self.i - 2:self.i]     # (): what it takes, from where it is written
                    t = self.kinds[name.text]
                    a.file.put(a.s, b.e, '(%s)' % ', '.join(arg(q, i) for i, q in enumerate(t[2])))
                self.scopes[0][name.text] = ('extern', t)
                if self.t.text != '{':
                    self.got(',')
                    continue
                self.ret = t[1]
                self.scopes.append({p.text: ('local', q) for p, q in zip(t[3], t[2]) if p})
                self.need, self.shared, self.wanted = set(), set(), wanted.get(name.text, ())
                text, used = self.main, list(self.used)
                edits, wrapped = dict(text.edits), set(text.wrapped)
                self.statement()
                self.scopes.pop()
                self.wants[name.text] = self.need
                if name.text in skip:               # with the comment before it
                    text.edits, text.wrapped, self.used = edits, wrapped, used
                    s = text.text.rfind('*/', 0, a.s) + 2
                    if text.text[s:a.s].strip():
                        s = a.s
                    else:
                        s = text.text.rfind('/*', 0, s)
                    text.put(s, self.toks[self.i - 1].e, '')
                else:
                    self.defined.append((name.text, t))
                break
            if not self.defined and self.toks[self.i - 1].file is self.main:
                self.last = self.toks[self.i - 1].e
        self.both = [n for n in self.used if n in self.members_used]
        for n in self.both:                         # a member has the name too: a macro would change that
            for t in self.seen[n]:
                self.replace(t, t, 'the_' + n)


def ctext(t):
    """a type as C"""
    if t[0] == 'int':
        return ('' if t[2] else 'unsigned ') + {1: 'char', 2: 'short', 4: 'int'}[t[1]] if t != UINT else 'unsigned'
    if t[0] == 'ptr':
        return 'void *' if t[1][0] == 'func' or t[1][0] == 'struct' and not t[1][1].tag else ctext(t[1]) + ' *'
    return 'void' if t == VOID else '%s %s' % ('union' if t[1].tag in ('hit', 'attr') else 'struct', t[1].tag)


def arg(t, i):
    s = ctext(t)
    return s + ('' if s[-1] == '*' else ' ') + 'p%d' % i


class Writer:
    def __init__(self):
        self.syms, self.natives = {}, set()
        for a, (n, _) in load_symbols().items():
            self.syms.setdefault(n, a)
        self.syms.update(load_aliases())
        self.engine = {n: args for n, args in re.findall(r'X\(0x[0-9A-F]+, (\w+), \d, \((.*?)\)\)', open(os.path.join(OUT, '..', 'engine.inc')).read())}
        self.native = {n: (r, args) for n, r, args in re.findall(r'X\(0x[0-9A-F]+,\s*(\w+),\s*(\w+),\s*\((.*?)\)\)',
                                                                  open(os.path.join(ROOT, 'game', 'mmx.h')).read().split('#define ENEMY_ROUTINES')[0])}

    def address(self, name):
        m = re.match(r'^(?:sub|data|byte|word|dword)_([0-9A-F]{6})$', name)
        a = int(m.group(1), 16) if m else self.syms.get(name)
        if a is None:
            raise No('no address for ' + name)
        return a

    def wrapper(self, name, t, to):
        """to(), of the types it is declared with, for a routine that's called with addresses"""
        ret, ps = t[1], t[2]
        given = ['AT(p%d)' % i if q[0] == 'ptr' else '(uint32_t)p%d' % i for i, q in enumerate(ps)]
        if any(q[0] not in ('ptr', 'int') for q in ps):
            raise No('what %s takes' % name)
        if name in self.engine or name in self.native:
            n = self.engine.get(name) or self.native[name][1]
            n = 0 if n == 'void' else n.count(',') + 1
            call = '%s(%s)' % (('e_' if name in self.engine else 'n_') + name, ', '.join(given[:n]))
            void = name in self.native and self.native[name][0] == 'void'
            if n > len(given):
                raise No('%s takes %d' % (name, n))
        else:
            call = 'CALL(0x%06X%s)' % (self.address(name), ''.join(', ' + g for g in given)) if given else 'CALL0(0x%06X)' % self.address(name)
            void = False
        out = 'static inline %s%s(%s)' % (ctext(ret) + ('' if ret[0] == 'ptr' else ' '), to, ', '.join('void *p%d' % i if q[0] == 'ptr' else arg(q, i) for i, q in enumerate(ps)) or 'void')
        if ret == VOID:
            return out + ' { %s; }\n' % call
        if void:
            return out + ' { %s; return 0; }\n' % call          # no one looks at it
        if ret[0] == 'struct':
            return out + ' { %s r; r.all = (unsigned short)%s; return r; }\n' % (ctext(ret), call)
        return out + ' { return %s; }\n' % ('INTO(%s)' % call if ret[0] == 'ptr' else '(%s)%s' % (ctext(ret), call))

    def header(self, f, mine):
        """the names a file uses"""
        guard = f.main.name
        data, calls = [], []
        for n in f.used:
            t = f.scopes[0][n][1]
            if n in mine:
                continue
            if t[0] == 'func':
                calls.append(n)
            else:
                data.append((self.address(n), n))
        out = '/* Made by tools/port_enemies.py: where what %s uses is in the game. */\n' % guard
        for a, n in sorted(data):
            out += '#define %-24s IN_GAME(%s, 0x%06X)\n' % ('the_' + n if n in f.both else n, n, a)
        extra = ''
        for n in sorted(f.routines):
            extra += '#define AT_%-21s 0x%06X\n' % (n, self.address(n))
        out += ('\n' if extra else '') + extra
        natives = [n for n in dict.fromkeys(calls + [r for r, _ in f.casts.values()]) if n in self.native]
        if calls or f.casts:
            out += '\n'
        self.natives |= set(natives)
        words = []
        for n in calls:
            if n in STD and n != 'rand':
                continue
            out += self.wrapper(n, f.scopes[0][n][1], 'game_' + n)
            words.append(n)
        for n, (r, t) in sorted(f.casts.items()):
            out += self.wrapper(r, t, 'game_' + n)
        for n in words:
            out += '#define %-24s game_%s\n' % (n, n)
        return out


def main():
    paths = sorted(glob.glob(os.path.join(SRC, '*.c')))
    w = Writer()

    def read(p, wanted=None):
        heads = {n: Text(os.path.join(SRC if n == 'enemy.h' else os.path.dirname(SRC), n)) for n in ('enemy.h', 'mmx.h', 'names.h')}
        f = File(p, heads)
        for n, t in STD.items():
            f.scopes[0][n] = ('type' if n == 'FILE' else 'extern', t)
        f.go(wanted or {}, w.native, kinds)
        return f

    files, bad, kinds = [], 0, {}
    for p in paths:                                 # what each routine takes
        try:
            found = read(p).defined
        except No:
            continue
        for n, t in found:
            if all(q[0] == 'int' or q[1][0] == 'struct' and q[1][1].tag in ('object', 'frame') for q in t[2]):
                kinds[n] = t
    for p in paths:
        try:
            f = read(p)
            if any(f.wants.values()):
                f = read(p, f.wants)
            files.append(f)
        except No as e:
            bad += 1
            print('%s: %s' % (os.path.basename(p), e))
    if bad:
        raise SystemExit(1)
    mine = {n: t for f in files for n, t in f.defined}
    if not os.path.isdir(OUT):
        os.makedirs(OUT)
    want, entries, n = {'port.h'}, [], 0
    for h in ('enemy.h', 'mmx.h'):
        text = files[0].headers[h].result().replace('#pragma pack(1)\n', '').replace('#pragma pack()\n', '')
        text = text.replace('#include <stdlib.h>\n', '').replace('#include "names.h"', '#include "../../../match/names.h"')
        text = re.sub(r'#include <.*>\n', '', text)
        if h == 'enemy.h':
            text = text.replace('#define ENEMY_H\n', '#define ENEMY_H\n#include "port.h"\n')
        old = '#define AS_INT(w) (*(int *)&(w))\n'
        assert (h == 'mmx.h') == (old in text)
        text = text.replace(old, '#define AS_INT(w) WORD_OF(w)\n')
        write(h, '/* Made by tools/port_enemies.py from match/%s: not to be edited. */\n' % ('enemies/' + h if h == 'enemy.h' else h) + text, want)
    for f in files:
        name = f.main.name
        if f.edges != len(EDGES.get(name, ())):
            raise SystemExit('%s: not all its edges' % name)
        if not f.defined:
            continue
        s = f.last                          # after the last declaration, and what's said of it
        while True:
            m = re.compile(r'[ \t]*(/\*.*?\*/)?[ \t]*\n', re.S).match(f.main.text, s)
            s = m.end()
            break
        f.main.put(s, s, '#include "%s"\n' % name.replace('.c', '.h'))
        text = f.main.result()
        for old, new in ORDER.get(name, ()):
            if old not in text:
                raise SystemExit('%s: no %s' % (name, old))
            text = re.sub(r'^( *)' + re.escape(old.lstrip()), lambda m: m.group(1) + new.lstrip().replace('{}', m.group(1)), text, flags=re.M)
        text = re.sub(r'[ \t]+$', '', re.sub(r'\n{3,}', '\n\n', text), flags=re.M)
        write(name, '/* Made by tools/port_enemies.py from match/enemies/%s: not to be edited. */\n' % name + text, want)
        write(name.replace('.c', '.h'), w.header(f, mine), want)
        entries += [(w.address(d), d, t) for d, t in f.defined]
    entries.sort()
    out = '/* Made by tools/port_enemies.py: how the rest of the port calls the enemies. */\n#include "port.h"\n\nstruct object;\nstruct frame;\n'
    out += '#define X(address, name, returns, args) uint32_t e_##name args;\n#include "../enemies.inc"\n#undef X\n'
    inc = '/* Made by tools/port_enemies.py: the enemies\' routines, by address; what they return as in engine.inc */\n'
    for a, d, t in entries:
        ps = t[2]
        kind = 0 if t[1] == VOID else {4: 1, 2: 2, 1: 3}[t[1][1] if t[1][0] == 'int' else 4]
        args = ', '.join('uint32_t p%d' % i for i in range(len(ps))) or 'void'
        given = ', '.join('INTO(p%d)' % i if q[0] == 'ptr' else '(%s)p%d' % (ctext(q), i) for i, q in enumerate(ps))
        out += '\nextern %s%s(%s);\n' % (ctext(t[1]) + ('' if t[1][0] == 'ptr' else ' '), d, ', '.join(arg(q, i) for i, q in enumerate(ps)) or 'void')
        out += 'uint32_t e_%s(%s) { ' % (d, args) + ('%s(%s); return 0; }\n' if t[1] == VOID else 'return (uint32_t)%s(%s); }\n') % (d, given)
        inc += 'X(0x%06X, %s, %d, (%s))\n' % (a, d, kind, args)
    out += '\n/* and how they call the routines in game/ */\n'
    heads = '/* Made by tools/port_enemies.py: the routines in game/ the enemies call, by entries.c */\n'
    for n in sorted(w.natives):
        ret, args = w.native[n]
        given = ', '.join(x.split()[-1] for x in args.split(',')) if args != 'void' else ''
        out += 'extern %s %s(%s);\n%s n_%s(%s) { %s%s(%s); }\n' % (ret, n, args, ret, n, args, '' if ret == 'void' else 'return ', n, given)
        heads += '%s n_%s(%s);\n' % (ret, n, args)
    write('natives.h', heads, want)
    write('entries.c', out, want)
    write('../enemies.inc', inc, set())
    for old in os.listdir(OUT):
        if old not in want:
            os.remove(os.path.join(OUT, old))
    print('%d routines in %d files' % (len(entries), len(want) // 2))


def write(name, text, want):
    want.add(name)
    open(os.path.join(OUT, name), 'w').write(text)


V, C = ('ptr', VOID), ('ptr', ('int', 1, False))
STD = {'rand': ('func', INT, [], []), 'abs': ('func', INT, [INT], [None]), 'memset': ('func', V, [V, INT, UINT], [None] * 3),
       'memcpy': ('func', V, [V, V, UINT], [None] * 3), 'FILE': VOID}

if __name__ == '__main__':
    main()
