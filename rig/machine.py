"""The original program on an emulated 386 (Unicorn), for the test rig.

The game's two objects are put at their own addresses (code 0x10000, data 0x80000), fixups
applied, the bss zero, so memory addresses are the ones in the decomp and decomp/symbols.txt.
Code runs flat (all segments base 0), as under DOS/4GW.

The Watcom C library routines the game calls are not run: they are done here in Python
(HLE), at their entry points, with the game's stack calling convention (arguments pushed, result
in eax). Files are opened in the game folder, in any letter case. Interrupts and ports are
logged and otherwise ignored for now.
"""
import os, struct, sys
from unicorn import Uc, UcError, UC_ARCH_X86, UC_MODE_32, UC_HOOK_CODE, UC_HOOK_INTR, \
    UC_HOOK_INSN, UC_HOOK_MEM_INVALID
from unicorn.x86_const import *

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
sys.path.insert(0, os.path.join(ROOT, 'tools'))
from le import LE
import gen_asm

MEM_SIZE = 0x00400000          # 4 MB: code, data, bss, the stack, our own bits at the top
RETURN = 0x003FF000            # a call into the game returns here (hlt)
FILES = 0x003F0000             # FILE * handles the HLE fopen gives out
SCRATCH = 0x003E0000           # strings and buffers the rig passes in


class Stop(Exception):
    pass


JUMPED = object()


def flat(code):
    """The C library's string and copy code does push es; mov eax, ds; mov es, eax; ...; pop es.
    There are no segment tables here, and after such a load Unicorn takes the stack to be a
    16-bit one: the next ret goes astray. The loads become mov eax, eax and pop eax (eax isn't in
    use there): as long, and as many instructions, so the game's clock isn't changed."""
    code = bytearray(code)
    at = -1
    while (at := code.find(b'\x06\x8c\xd8\x8e\xc0', at + 1)) >= 0:
        ends = [i for i in (code.find(e, at, at + 32) for e in (b'\x49\x07', b'\x5f\x07')) if i > 0]
        code[at + 3] = 0x89
        code[min(ends) + 1] = 0x58
    return bytes(code)


class Machine:
    def __init__(self, exe=None, gamedir=None):
        exe = exe or os.path.join(ROOT, 'gamefiles', 'MMXRUN.EXE')
        self.gamedir = gamedir or os.path.dirname(os.path.abspath(exe))
        img = gen_asm.Image(exe)           # code and data with the fixups applied
        self.img = img
        self.symbols = gen_asm.load_symbols()
        self.addr = {name: va for va, (name, _) in self.symbols.items()}
        self.uc = uc = Uc(UC_ARCH_X86, UC_MODE_32)
        # the memory is a host buffer, so the C (game/, through ctypes) and a second CPU can
        # share it: see run.py's -c and -v
        import ctypes
        self.mem = ctypes.create_string_buffer(MEM_SIZE)
        uc.mem_map_ptr(0, MEM_SIZE, 7, ctypes.addressof(self.mem))
        uc.mem_write(img.code_base, flat(bytes(img.code)))
        uc.mem_write(img.data_base, bytes(img.data))
        uc.mem_write(RETURN, b'\xf4')      # hlt
        self.esp0 = img.data_base + img.data_vsize - 0x10
        self.files = {}
        self.log = []
        self.trace_io = bool(os.environ.get('RIG_TRACE'))
        self.hle = {}
        for name, fn in HLE.items():
            if name in self.addr:
                self.hle[self.addr[name]] = fn
        for a in self.hle:
            self.trap(a)
        uc.hook_add(UC_HOOK_INTR, self._intr)
        uc.hook_add(UC_HOOK_INSN, self._in, None, 1, 0, UC_X86_INS_IN)
        uc.hook_add(UC_HOOK_INSN, self._out, None, 1, 0, UC_X86_INS_OUT)
        self.ports = {}

    # ------------------------------------------------------------ memory
    def read(self, a, n):
        return bytes(self.uc.mem_read(a, n))

    def write(self, a, data):
        self.uc.mem_write(a, bytes(data))

    def u8(self, a): return self.read(a, 1)[0]
    def u16(self, a): return struct.unpack('<H', self.read(a, 2))[0]
    def u32(self, a): return struct.unpack('<I', self.read(a, 4))[0]
    def w32(self, a, v): self.write(a, struct.pack('<I', v & 0xFFFFFFFF))

    def cstr(self, a, n=260):
        b = self.read(a, n)
        return b[:b.index(0)].decode('latin-1') if 0 in b else b.decode('latin-1')

    def sym(self, name):
        return self.addr[name] if isinstance(name, str) else name

    def snapshot(self):
        return self.mem.raw

    def restore(self, snap):
        import ctypes
        ctypes.memmove(self.mem, snap, MEM_SIZE)
        self.uc.ctl_flush_tb()

    # ------------------------------------------------------------ running
    def call(self, routine, *args, limit=200_000_000):
        """Run a routine of the game with these arguments pushed; returns eax."""
        uc = self.uc
        esp = self.esp0
        for a in reversed(args):
            esp -= 4
            self.w32(esp, a)
        esp -= 4
        self.w32(esp, RETURN)
        uc.reg_write(UC_X86_REG_ESP, esp)
        uc.reg_write(UC_X86_REG_EBP, self.esp0)
        self.stopped = None
        uc.ctl_flush_tb()                  # Unicorn can keep stale translated code otherwise
        try:
            uc.emu_start(self.sym(routine), RETURN, count=limit)
        except UcError as e:
            raise Stop('%s at %#x' % (e, uc.reg_read(UC_X86_REG_EIP)))
        if self.stopped:
            raise self.stopped
        if uc.reg_read(UC_X86_REG_EIP) != RETURN:
            raise Stop('did not return (eip %#x)' % uc.reg_read(UC_X86_REG_EIP))
        return uc.reg_read(UC_X86_REG_EAX)

    def call_on(self, uc, addr, args, esp, limit=50_000_000):
        """Run a routine of the original on a CPU that isn't running, with its stack below esp,
        and put the CPU's registers back; returns eax. The C calls the original this way."""
        regs = (UC_X86_REG_EAX, UC_X86_REG_EBX, UC_X86_REG_ECX, UC_X86_REG_EDX, UC_X86_REG_ESI,
                UC_X86_REG_EDI, UC_X86_REG_EBP, UC_X86_REG_ESP, UC_X86_REG_EIP, UC_X86_REG_EFLAGS)
        saved = [uc.reg_read(r) for r in regs]
        for a in reversed(args):
            esp -= 4
            self.w32(esp, a)
        esp -= 4
        self.w32(esp, RETURN)
        uc.reg_write(UC_X86_REG_ESP, esp)
        try:
            uc.emu_start(addr, RETURN, count=limit)
        except UcError as e:
            raise Stop('%s at %#x, in %#x called from the C' % (e, uc.reg_read(UC_X86_REG_EIP),
                                                                addr))
        if uc.reg_read(UC_X86_REG_EIP) != RETURN:
            raise Stop('%#x, called from the C, did not return' % addr)
        eax = uc.reg_read(UC_X86_REG_EAX)
        for r, v in zip(regs, saved):
            uc.reg_write(r, v)
        return eax

    def asm_callback(self, uc, stack):
        """A ctypes function for the C's rig_asm: runs the original routine on uc, with its
        stack below stack() at the time of the call."""
        import ctypes
        FN = ctypes.CFUNCTYPE(ctypes.c_uint32, ctypes.c_uint32, ctypes.c_uint32,
                              ctypes.POINTER(ctypes.c_uint32))

        def fn(addr, n, args):
            try:
                return self.call_on(uc, addr, [args[i] for i in range(n)], stack())
            except Stop as e:           # can't raise through C: stop the run when it returns
                self.c_error = e
                return 0
        self.c_error = None
        return FN(fn)

    def boot(self):
        """Run the start of main: the pointers it sets before it changes the video mode."""
        main = self.sym('main')
        stop = main
        while self.read(stop, 1) != b'\xe8':      # up to its first call (set_mode_13h)
            stop += 1
        self.uc.reg_write(UC_X86_REG_ESP, self.esp0)
        self.uc.emu_start(main, stop)
        self.call('sound_tables_clear')
        self.call('load_common_assets')   # X's sprites and the shared sounds, as main does
        return self

    def arg(self, n):
        """The nth argument (0-based) of the routine just entered."""
        return self.u32(self.uc.reg_read(UC_X86_REG_ESP) + 4 + 4 * n)

    TRAP = 0xF0

    def trap(self, address):
        """Routines done in Python start with int F0h: an interrupt hook costs nothing until it
        fires, where a code hook would slow all of Unicorn down (with a count limit, ~80x)."""
        self.write(address, bytes([0xCD, self.TRAP]))

    def _code(self, uc, address, size, _):
        fn = self.hle.get(address)
        if fn is None:
            return
        self.hle_at = address
        result = fn(self)
        if result is JUMPED:                # the handler has set eip and the stack itself
            return
        if isinstance(result, Stop):
            uc.emu_stop()
            self.stopped = result
            return
        if result is not None:
            uc.reg_write(UC_X86_REG_EAX, result & 0xFFFFFFFF)
        esp = uc.reg_read(UC_X86_REG_ESP)
        uc.reg_write(UC_X86_REG_EIP, self.u32(esp))
        uc.reg_write(UC_X86_REG_ESP, esp + 4)

    def _intr(self, uc, n, _):
        if n == self.TRAP:
            self._code(uc, uc.reg_read(UC_X86_REG_EIP) - 2, 2, None)
            return
        ax = uc.reg_read(UC_X86_REG_EAX) & 0xFFFF
        if self.trace_io:
            print('int %02Xh ax=%04X at %#x' % (n, ax, uc.reg_read(UC_X86_REG_EIP)))
        self.log.append(('int', n, ax))

    def _in(self, uc, port, size, _):
        if port == 0x3DA:                  # VGA status: flip the retrace bit so waits end
            v = self.ports.get(port, 0) ^ 8
            self.ports[port] = v
            return v
        return 0

    def _out(self, uc, port, size, value, _):
        self.log.append(('out', port, value))

    # ------------------------------------------------------------ files
    def find(self, name):
        path = self.gamedir
        for part in name.replace('\\', '/').split('/'):
            hit = None
            if os.path.isdir(path):
                for c in os.listdir(path):
                    if c.lower() == part.lower():
                        hit = c
                        break
            path = os.path.join(path, hit or part)
        return path


# ---------------------------------------------------------------- the C library, in Python
def _fopen(m):
    name, mode = m.cstr(m.arg(0)), m.cstr(m.arg(1))
    path = m.find(name)
    try:
        f = open(path, mode.replace('t', '') if 'b' in mode else mode + 'b')
    except OSError:
        return 0
    h = FILES + 0x40 * (len(m.files) + 1)
    m.files[h] = f
    return h


def _fclose(m):
    f = m.files.pop(m.arg(0), None)
    if f:
        f.close()
    return 0


def _fread(m):
    buf, size, n, h = m.arg(0), m.arg(1), m.arg(2), m.arg(3)
    data = m.files[h].read(size * n)
    m.write(buf, data)
    return len(data) // size if size else 0


def _fwrite(m):
    buf, size, n, h = m.arg(0), m.arg(1), m.arg(2), m.arg(3)
    m.files[h].write(m.read(buf, size * n))
    return n


def _fseek(m):
    h, off, whence = m.arg(0), struct.unpack('<i', struct.pack('<I', m.arg(1)))[0], m.arg(2)
    m.files[h].seek(off, whence)
    return 0


def _ftell(m):
    return m.files[m.arg(0)].tell()


def _strcat(m):
    d, s = m.arg(0), m.arg(1)
    a, b = m.cstr(d), m.cstr(s)
    m.write(d + len(a), b.encode('latin-1') + b'\0')
    return d


def _memset(m):
    d, c, n = m.arg(0), m.arg(1), m.arg(2)
    m.write(d, bytes([c & 0xFF]) * n)
    return d


def _puts(m):
    print('[game] ' + m.cstr(m.arg(0)))
    return 0


def _printf(m):
    print('[game] ' + c_format(m, m.cstr(m.arg(0), 400), 1).rstrip())
    return 0


def _exit(m):
    return Stop('the game exited with %d' % m.arg(0))


def c_format(m, fmt, first):
    """C printf formatting, with the arguments on the game's stack from arg(first) on."""
    import re
    out, n = [], first

    def conv(t):
        nonlocal n
        flags, width, prec, kind = t.group(1), t.group(2), t.group(3) or '', t.group(5)
        if kind == '%':
            return '%'
        v = m.arg(n)
        n += 1
        if kind == 's':
            v, kind = m.cstr(v), 's'
        elif kind == 'c':
            v, kind = chr(v & 0xFF), 'c'
        elif kind in 'di':
            v, kind = struct.unpack('<i', struct.pack('<I', v))[0], 'd'
        elif kind == 'u':
            kind = 'd'
        return ('%' + flags + width + prec + kind) % v
    return re.sub(r'%([-+ 0#]*)(\d*)(\.\d+)?([hlL]?)([diuxXcs%])', conv, fmt)


def _sprintf(m):
    text = c_format(m, m.cstr(m.arg(1), 400), 2)
    m.write(m.arg(0), text.encode('latin-1') + b'\0')
    return len(text)


def _nothing(m):
    return None


HLE = {'__restore_ds': _nothing,      # segments are flat here: DS is already right
       'fopen': _fopen, 'fclose': _fclose, 'fread': _fread, 'fwrite': _fwrite, 'fseek': _fseek,
       'ftell': _ftell, 'strcat': _strcat, 'memset': _memset, 'puts': _puts, 'printf': _printf,
       'exit': _exit, 'sprintf': _sprintf}
