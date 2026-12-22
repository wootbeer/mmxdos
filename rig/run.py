"""Run the original game from main: whole frames, with input and screenshots.

  python3 rig/run.py [-f FRAMES] [-i SCRIPT] [-s DIR] [-e N]

Time is counted in instructions only (IPS a second), so every run with the same input is the
same. A frame is 1/60 s of that time.

What the game gets from the machine:
- the timer: the callback it registers with AIL_register_timer, called at the frequency it asks
  for (240 Hz);
- the keyboard: the handler it puts on int 9 with _dos_setvect, called with the scan code on
  port 0x60, from the input script;
- VGA: memory at 0xA0000 in four planes (the sequencer's map mask, chain-4 for mode 13h), the
  CRTC start address, the DAC palette; the status port's retrace bit alternates;
- DOS and DPMI calls succeed; the sound library (AIL) is stubbed: the game runs silent.

Input script lines: `<frame> down|up|tap <key>` (a tap holds the key 8 frames); # comments.
`<frame> poke|pokew <address> <value>` (hex) writes a byte or word of the game's memory.
`<frame> every <n> <until> <line>` repeats a line every n frames until a frame.
Keys: esc enter space tab alt ctrl lshift rshift up down left right f1-f10 letters digits.
"""
import argparse, os, struct, sys, zlib
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
from machine import Machine, Stop, RETURN, MEM_SIZE, JUMPED
from unicorn import UcError, UC_HOOK_MEM_WRITE
from unicorn.x86_const import *

SLED = 0x3C0000                  # 64K nops and a ret: a C call takes the original's time here
SLED_LOOP = SLED + 0x10010       # for longer calls: a loop of dec ecx / jnz, then into the nops
SLED_COUNT, SLED_JUMP = SLED + 0x10040, SLED + 0x10044
VGA = 0x3A0000                   # the VGA window, moved: the game's data covers 0xA0000 here
IPS = 25_000_000                 # instructions a second (a fast 486)
FRAME = IPS // 60

SCAN = {'esc': 1, 'enter': 0x1C, 'space': 0x39, 'tab': 0x0F, 'alt': 0x38, 'ctrl': 0x1D,
        'lshift': 0x2A, 'rshift': 0x36, 'up': 0x48, 'down': 0x50, 'left': 0x4B, 'right': 0x4D,
        'backspace': 0x0E}
SCAN.update({'f%d' % i: 0x3A + i for i in range(1, 11)})
for row, first in (('1234567890', 2), ('qwertyuiop', 0x10), ('asdfghjkl', 0x1E),
                   ('zxcvbnm', 0x2C)):
    for i, c in enumerate(row):
        SCAN[c] = first + i
EXTENDED = {'up', 'down', 'left', 'right'}


def read_script(path):
    events = []
    for line in open(path):
        line = line.split('#')[0].split()
        if line:
            events.extend(read_line(line))
    return sorted(events, key=lambda e: e[0])


def read_line(line):
    events = []
    if True:
        frame, what, key = int(line[0]), line[1], line[2].lower()
        if what in ('poke', 'pokew'):
            events.append((frame, (what, int(line[2], 16), int(line[3], 16)), None))
            return events
        if what == 'every':                 # <frame> every <n> <until> <the rest of a line>
            n, until = int(line[2]), int(line[3])
            sub = line[4:]
            for f in range(frame, until, n):
                events.extend(read_line([str(f)] + sub))
            return events
        if what in ('down', 'tap'):
            events.append((frame, key, True))
        if what in ('up',):
            events.append((frame, key, False))
        if what == 'tap':
            events.append((frame + 8, key, False))
    return events


def png(path, w, h, rgb):
    raw = b''.join(b'\0' + rgb[y * w * 3:(y + 1) * w * 3] for y in range(h))

    def chunk(t, d):
        return struct.pack('>I', len(d)) + t + d + struct.pack('>I', zlib.crc32(t + d))
    open(path, 'wb').write(b'\x89PNG\r\n\x1a\n' + chunk(b'IHDR', struct.pack('>IIBBBBB', w, h, 8, 2, 0, 0, 0))
                           + chunk(b'IDAT', zlib.compress(raw, 6)) + chunk(b'IEND', b''))


SOUND_CALLS = {
    'AIL_install_DIG_INI', 'AIL_install_MDI_INI', 'AIL_allocate_sample_handle',
    'AIL_allocate_sequence_handle', 'AIL_init_sample', 'AIL_set_sample_address',
    'AIL_set_sample_playback_rate', 'AIL_set_sample_volume', 'AIL_set_sample_type',
    'AIL_register_EOS_callback', 'AIL_start_sample', 'AIL_end_sample', 'AIL_sample_status',
    'AIL_init_sequence', 'AIL_start_sequence', 'AIL_set_sequence_loop_count',
    'AIL_set_sequence_volume', 'AIL_sequence_volume', 'AIL_sequence_status', 'AIL_end_sequence',
    'AIL_stop_sequence', 'AIL_resume_sequence'}



class Game(Machine):
    def __init__(self, **kw):
        super().__init__(**kw)
        self.vectors = {}
        self.timer = None             # (callback, frequency)
        self.instructions = 0
        self.seq = [0] * 8
        self.seq[2], self.seq[4] = 0xF, 0x0E      # all planes, chain-4 (mode 13h)
        self.seq_i = self.gc_i = self.crtc_i = 0
        self.gc = [0] * 9
        self.crtc = [0] * 0x19
        self.dac = bytearray(768)
        self.dac_w = self.dac_r = 0
        self.retrace = 0
        self.mode = 3
        self.key_port = 0
        self.unknown = {}
        self.IPS = IPS
        self.pending_callbacks = []
        from sound import Sound
        self.sound = Sound(self)
        for name in ('_dos_getvect', '_dos_setvect'):
            self.hook_hle(name, getattr(self, '_' + name.lstrip('_')))
        for va, (name, _) in self.symbols.items():
            if name.startswith('AIL_') and not name.startswith('AIL_API_'):
                self.hook_hle(name, self._ail)
        self.vga_hook = None          # on only while several planes are written: see _vga_map
        self.move_vga()
        self._vga_setup()
        self.write(SLED, b'\x90' * 0x10000 + b'\xc3')
        # push ecx; mov ecx, [count]; L: dec ecx; jnz L; pop ecx; jmp [where in the nops]
        self.write(SLED_LOOP, b'\x51\x8b\x0d' + SLED_COUNT.to_bytes(4, 'little') +
                   b'\x49\x75\xfd\x59\xff\x25' + SLED_JUMP.to_bytes(4, 'little'))

    def hook_hle(self, name, fn):
        a = self.sym(name)
        self.trap(a)
        self.hle[a] = fn

    def move_vga(self):
        """The game's data sits at 0x80000-0x2B4970 here (its base in the EXE; DOS/4GW puts it
        above 1 MB), over the VGA window. So the window moves to VGA, and the game's own
        constants for it (mov reg, 0xA0000 / mov [x], 0xA0000 or 0xA3F00) are changed to match."""
        code = bytearray(self.read(0x10000, len(self.img.code)))
        found = 0
        for i in range(len(code) - 4):
            v = int.from_bytes(code[i:i + 4], 'little')
            if 0xA0000 <= v < 0xB0000 and (code[i - 1] in (0xBB, 0xBF) or        # mov ebx/edi
                                          code[i - 6:i - 4] == b'\xc7\x05'):     # mov [x], imm
                if (0x10000 + i) not in self.img.fix:
                    code[i:i + 4] = (v - 0xA0000 + VGA).to_bytes(4, 'little')
                    found += 1
        self.write(0x10000, code)
        assert found == 5, found

    # ---------------------------------------------------------- the C (game/)
    def use_c(self, verify, checks=100):
        """-c: the converted routines run as C (game/, built by verify.py), on this memory.
        -v: each call runs the original first, on a second CPU that has its own clean copy of
        the code and shares the rest of the memory; then the memory goes back, the C runs, and
        the two are compared (all memory but the stack below the call). The game carries on
        from the original's result, so a -v run is the same run as without the C."""
        import ctypes
        from verify import build
        from unicorn import Uc, UC_ARCH_X86, UC_MODE_32, UC_HOOK_INTR
        lib = build()
        lib.rig_set_memory(self.mem)
        self.lib, self.verify, self.checks = lib, verify, checks
        self.counts, self.failures = {}, {}
        self.costs = {}                 # instructions per routine, from -v runs: for -c
        self.cost_file = os.path.join(os.path.dirname(os.path.dirname(os.path.abspath(
            __file__))), 'build', 'costs.json')
        if not verify and os.path.exists(self.cost_file):
            import json
            self.costs = {k: tuple(v) for k, v in json.load(open(self.cost_file)).items()}
        if True:
            # the second CPU: code below 0x80000 its own (as now: C library traps and the moved
            # VGA, but no traps on the converted routines), the rest shared
            self.uc2 = uc2 = Uc(UC_ARCH_X86, UC_MODE_32)
            uc2.mem_map(0, 0x80000)
            uc2.mem_write(0, self.read(0, 0x80000))
            uc2.mem_map_ptr(0x80000, MEM_SIZE - 0x80000, 7, ctypes.addressof(self.mem) + 0x80000)

            def outside(uc, n, _):
                # the C library and the sound routines the rig does in Python, as on the main CPU
                if n == self.TRAP:
                    addr = uc.reg_read(UC_X86_REG_EIP) - 2
                    if addr in self.hle:
                        main, self.uc = self.uc, uc
                        try:
                            self._code(uc, addr, 2, None)
                        finally:
                            self.uc = main
                        return
                raise Stop('the original %s made an interrupt (int %02Xh): the second CPU '
                           'does not do those' % (self.checking, n))
            uc2.hook_add(UC_HOOK_INTR, outside)
            from unicorn import UC_HOOK_CODE
            self.count2 = 0

            def count(uc, a, size, _):
                self.count2 += 1
            if verify:
                uc2.hook_add(UC_HOOK_CODE, count)   # the original's instructions, for its time
            # the C's calls to the original run there too, below the stack of the C's call
            self.c_esp = self.esp0
            self.rig_stack = ctypes.c_uint32.in_dll(lib, 'rig_stack')
            self.asm_fn = self.asm_callback(uc2, lambda: self.rig_stack.value)
            lib.rig_set_asm(self.asm_fn)
        self.returns = {lib.rig_name(i).decode() for i in range(lib.rig_count())
                        if lib.rig_returns(i)}
        for i in range(lib.rig_count()):
            addr, name = lib.rig_addr(i), lib.rig_name(i).decode()
            self.counts[name] = 0
            self.trap(addr)
            self.hle[addr] = (lambda a, n: (lambda m: self._c_call(a, n)))(addr, name)

    def _c_call(self, addr, name):
        import ctypes
        uc = self.uc
        esp = uc.reg_read(UC_X86_REG_ESP)
        args = [self.u32(esp + 4 + 4 * i) for i in range(8)]
        self.counts[name] += 1
        self.c_esp = esp
        self.rig_stack.value = esp
        if not self.verify:
            r = self.lib.rig_call(addr, *args)
            if self.c_error:
                raise Stop('%s: %s' % (name, self.c_error))
            if name in self.returns:
                uc.reg_write(UC_X86_REG_EAX, r)
            total, calls = self.costs.get(name, (0, 0))
            return self.take_time(total // calls if calls else 20)
        # the original, on the second CPU, from this state
        uc2 = self.uc2
        regs = (UC_X86_REG_EAX, UC_X86_REG_EBX, UC_X86_REG_ECX, UC_X86_REG_EDX, UC_X86_REG_ESI,
                UC_X86_REG_EDI, UC_X86_REG_EBP, UC_X86_REG_ESP, UC_X86_REG_EFLAGS)
        for r in regs:
            uc2.reg_write(r, uc.reg_read(r))
        n = self.counts[name]           # the first calls, then every 16th: an object's later
        check = n <= self.checks or n % 16 == 0     # phases come after its first calls
        before = self.mem.raw if check else None
        self.checking = name
        ret = self.u32(esp)
        uc2.ctl_flush_tb()
        self.count2 = 0
        uc2.emu_start(addr, ret, count=50_000_000)
        spent = self.count2
        total, calls = self.costs.get(name, (0, 0))
        self.costs[name] = (total + spent, calls + 1)
        if uc2.reg_read(UC_X86_REG_EIP) != ret:
            raise Stop('the original %s did not return' % name)
        if check:
            want = self.mem.raw
            ctypes.memmove(self.mem, before, MEM_SIZE)
            import copy             # the C's run of the call mustn't play its sounds again
            sound_g, self.sound.g = self.sound.g, None
            sound = copy.deepcopy(self.sound)
            self.sound.g = sound_g
            pending = list(self.pending_callbacks)
            self.rig_stack.value = esp
            got_eax = self.lib.rig_call(addr, *args)
            self.sound, self.sound.g, self.pending_callbacks = sound, sound_g, pending
            got = self.mem.raw
            if self.c_error:
                raise Stop('%s: %s' % (name, self.c_error))
            low = esp - 0x2000          # the original's own stack below the call: not compared
            at = None
            if want != got:
                for a in range(0, MEM_SIZE, 4096):
                    if want[a:a + 4096] != got[a:a + 4096]:
                        at = next(j for j in range(a, a + 4096) if want[j] != got[j])
                        if not (low <= at < esp):
                            break
                        at = None
            eax = uc2.reg_read(UC_X86_REG_EAX)
            if at is None and name in self.returns and got_eax != eax:
                at = 'eax'
            if at is not None and name not in self.failures:
                f = self.instructions // FRAME
                if at == 'eax':
                    self.failures[name] = 'frame %d, call %d, args %s: returns %#x, C %#x' % (
                        f, self.counts[name], [hex(a) for a in args], eax, got_eax)
                else:
                    self.failures[name] = ('frame %d, call %d, args %s: at %#x original %s, C %s '
                                           '(before %s)' % (
                        f, self.counts[name], [hex(a) for a in args], at,
                        want[at:at + 8].hex(' '), got[at:at + 8].hex(' '),
                        before[at:at + 8].hex(' ')))
            ctypes.memmove(self.mem, want, MEM_SIZE)   # carry on from the original's result
        for r in regs:
            if r != UC_X86_REG_ESP:
                uc.reg_write(r, uc2.reg_read(r))
        return self.take_time(spent)

    def take_time(self, n):
        """Leaves a C call through the sled: n - 2 nops and a ret, so the call takes the n
        instructions the original took (the trap is one, the ret one) and the rig's clock,
        which counts instructions, stays with the original's."""
        n = max(2, n)
        if n <= 0x10000 + 1:
            self.uc.reg_write(UC_X86_REG_EIP, SLED + 0x10000 - (n - 2))
            return JUMPED
        # longer (a stage loading, say): the loop, k times round (2 each), then r nops; with
        # push, mov, pop, jmp and the ret that is 2k + r + 5 after the trap
        k = (n - 6 - 0x100) // 2
        r = n - 6 - 2 * k
        self.w32(SLED_COUNT, k)
        self.w32(SLED_JUMP, SLED + 0x10000 - r)
        self.uc.reg_write(UC_X86_REG_EIP, SLED_LOOP)
        return JUMPED

    # ---------------------------------------------------------- HLE: vectors, AIL
    def _dos_getvect(self, m):
        n = m.arg(0)
        self.uc.reg_write(UC_X86_REG_EDX, 0)
        return self.vectors.get(n, 0)

    def _dos_setvect(self, m):
        self.vectors[m.arg(0)] = m.arg(1)
        return 0

    def _ail(self, m):
        name = self.symbols[self.hle_at][0]
        if name in SOUND_CALLS:
            return self.sound.call(name, m.arg)
        if name == 'AIL_register_timer':
            self.timer = [m.arg(0), 0]
            return 1
        if name == 'AIL_set_timer_frequency':
            self.timer[1] = m.arg(1)
        elif name == 'AIL_set_timer_period':
            self.timer[1] = 1_000_000 // max(1, m.arg(1))
        self.unknown[name] = self.unknown.get(name, 0) + 1
        return 0

    # ---------------------------------------------------------- interrupts and ports
    def _intr(self, uc, n, _):
        if n == self.TRAP:
            return super()._intr(uc, n, _)
        eax = uc.reg_read(UC_X86_REG_EAX)
        ah, al = (eax >> 8) & 0xFF, eax & 0xFF
        if n == 0x10 and ah == 0:
            self.mode = al & 0x7F
            if self.mode == 0x13:
                self.seq[2], self.seq[4] = 0xF, 0x0E
                self._vga_map()
        elif n == 0x21 and ah == 0x4C:
            self.stopped = Stop('the game exited (%d)' % al)
            uc.emu_stop()
        key = 'int %02Xh ax=%04X' % (n, eax & 0xFFFF)
        self.unknown[key] = self.unknown.get(key, 0) + 1
        uc.reg_write(UC_X86_REG_EFLAGS, uc.reg_read(UC_X86_REG_EFLAGS) & ~1)   # CF: success

    def _in(self, uc, port, size, _):
        if port == 0x3DA:
            self.retrace ^= 9
            return self.retrace
        if port == 0x60:
            return self.key_port
        if port == 0x3C9:
            v = self.dac[self.dac_r % 768]
            self.dac_r += 1
            return v
        if port == 0x3C5:
            return self.seq[self.seq_i & 7]
        if port == 0x3D5:
            return self.crtc[self.crtc_i % 0x19]
        return 0

    def _out(self, uc, port, size, value, _):
        if size == 2 and port in (0x3C4, 0x3CE, 0x3D4):
            self._out(uc, port, 1, value & 0xFF, _)
            self._out(uc, port + 1, 1, value >> 8, _)
            return
        if port == 0x3C4: self.seq_i = value
        elif port == 0x3C5:
            self.seq[self.seq_i & 7] = value
            if self.seq_i & 7 in (2, 4):
                self._vga_map()
        elif port == 0x3CE: self.gc_i = value
        elif port == 0x3CF: self.gc[self.gc_i % 9] = value
        elif port == 0x3D4: self.crtc_i = value
        elif port == 0x3D5: self.crtc[self.crtc_i % 0x19] = value
        elif port == 0x3C8: self.dac_w = value * 3
        elif port == 0x3C7: self.dac_r = value * 3
        elif port == 0x3C9:
            self.dac[self.dac_w % 768] = value & 0x3F
            self.dac_w += 1

    # VGA memory. The window at VGA is remapped as the mode and the map mask change, so most
    # writes go straight to memory: a write hook makes all of Unicorn slow, even with a range.
    # - chain-4 (mode 13h): the window is a linear buffer
    # - mode X, one plane in the map mask: the window is that plane's buffer
    # - mode X, several planes: a scratch window with a write hook copying to each plane
    def _vga_setup(self):
        import ctypes
        self.linear = ctypes.create_string_buffer(0x10000)
        self.plane_bufs = [ctypes.create_string_buffer(0x10000) for _ in range(4)]
        self.multi = ctypes.create_string_buffer(0x10000)
        self.uc.mem_unmap(VGA, 0x10000)
        self.mapped = None
        self._vga_map()

    def _vga_map(self):
        import ctypes
        if self.seq[4] & 8:
            want = ('linear',)
        else:
            mask = self.seq[2] & 0xF
            want = ('plane', [1, 2, 4, 8].index(mask)) if mask in (1, 2, 4, 8) else ('multi', mask)
        if want == self.mapped:
            return
        was = self.mapped
        if was is not None:
            self.uc.mem_unmap(VGA, 0x10000)
        if self.vga_hook is not None:
            self.uc.hook_del(self.vga_hook)
            self.vga_hook = None
        if was is not None and (was[0] == 'linear') != (want[0] == 'linear'):
            if want[0] == 'linear':                 # planes -> linear
                for p in range(4):
                    self.linear[p::4] = self.plane_bufs[p].raw[:0x4000]
            else:                                   # linear -> planes
                for p in range(4):
                    ctypes.memmove(self.plane_bufs[p], self.linear.raw[p::4], 0x4000)
        buf = {'linear': lambda: self.linear, 'plane': lambda: self.plane_bufs[want[1]],
               'multi': lambda: self.multi}[want[0]]()
        self.uc.mem_map_ptr(VGA, 0x10000, 7, ctypes.addressof(buf))
        if want[0] == 'multi':
            self.vga_hook = self.uc.hook_add(UC_HOOK_MEM_WRITE, self._vga_write,
                                             begin=VGA, end=VGA + 0xFFFF)
        self.mapped = want

    def _vga_write(self, uc, access, address, size, value, _):
        off = (address - VGA) & 0xFFFF
        data = value.to_bytes(8, 'little', signed=value < 0)[:size]
        mask = self.seq[2] & 0xF
        for p in range(4):
            if mask & (1 << p):
                self.plane_bufs[p][off:off + size] = data

    # ---------------------------------------------------------- the screen
    def screen(self):
        start = (self.crtc[0x0C] << 8) | self.crtc[0x0D]
        if self.seq[4] & 8:
            idx = (self.linear.raw * 2)[start * 4:start * 4 + 64000]
        else:
            planes = [p.raw * 2 for p in self.plane_bufs]       # doubled: wraps around
            idx = bytearray(64000)
            for y in range(200):
                row = (start + y * 80) & 0xFFFF
                line = idx[y * 320:(y + 1) * 320]
                for p in range(4):
                    line[p::4] = planes[p][row:row + 80]
                idx[y * 320:(y + 1) * 320] = line
        rgb = bytearray(64000 * 3)
        for ch in range(3):
            table = bytes(min(255, self.dac[i * 3 + ch] * 255 // 63) for i in range(256))
            rgb[ch::3] = bytes(idx).translate(table)
        return bytes(rgb)

    # ---------------------------------------------------------- running
    def instructions_now(self):
        return self.instructions          # the start of the slice running: 1/240 s at most off

    def interrupt(self, handler, iret, args=()):
        """Run a handler now, as an interrupt would, and come back. An interrupt handler is run
        up to its iretd (popad; iretd), which isn't executed: there are no real segments."""
        uc = self.uc
        ctx = uc.context_save()
        esp = uc.reg_read(UC_X86_REG_ESP) - 0x40
        if iret:
            code = self.read(handler, 0x400)
            until = handler + code.index(b'\x61\xcf') + 1
        else:
            until = RETURN
        for a in reversed(args):
            esp -= 4
            self.w32(esp, a)
        esp -= 4
        self.w32(esp, RETURN)
        uc.reg_write(UC_X86_REG_ESP, esp)
        uc.emu_start(handler, until, count=5_000_000)
        uc.context_restore(ctx)

    def begin(self, events=()):
        """Start main with these input events (frame, key, down), sorted by frame."""
        esp = self.esp0 - 4
        self.w32(esp, RETURN)
        self.uc.reg_write(UC_X86_REG_ESP, esp)
        self.eip = self.sym('main')
        self.events = list(events)
        self.next_tick = None
        self.stopped = None

    def save(self):
        """The whole state of a run, for load(): memory, the CPU, the hardware and the sound."""
        import copy
        sound_g, self.sound.g = self.sound.g, None
        state = dict(mem=self.mem.raw, ctx=self.uc.context_save(), eip=self.eip,
                     vga=[b.raw for b in [self.linear, self.multi] + self.plane_bufs],
                     sound=copy.deepcopy(self.sound), events=list(self.events),
                     fields={k: copy.deepcopy(getattr(self, k)) for k in self.SAVED})
        self.sound.g = sound_g
        return state

    SAVED = ('instructions', 'next_tick', 'timer', 'vectors', 'pending_callbacks', 'seq', 'seq_i',
             'gc', 'gc_i', 'crtc', 'crtc_i', 'dac', 'dac_r', 'dac_w', 'mode', 'retrace',
             'key_port', 'stopped')

    def load(self, state):
        import copy, ctypes
        ctypes.memmove(self.mem, state['mem'], len(state['mem']))
        for buf, raw in zip([self.linear, self.multi] + self.plane_bufs, state['vga']):
            ctypes.memmove(buf, raw, len(raw))
        for k, v in state['fields'].items():
            setattr(self, k, copy.deepcopy(v))
        self.sound = copy.deepcopy(state['sound'])
        self.sound.g = self
        self.events = list(state['events'])
        self.mapped = None              # map the VGA window for the loaded mode and mask
        self.uc.mem_unmap(VGA, 0x10000)
        self.uc.mem_map(VGA, 0x10000)
        self.mapped = ('none',)
        self._vga_map()
        self.uc.context_restore(state['ctx'])
        self.eip = state['eip']
        self.uc.ctl_flush_tb()

    def run(self, frames, events=(), shots=None, every=60, log=print, report=None,
            report_every=60):
        self.begin(events)
        return self.advance(frames, shots, every, log, report, report_every)

    def advance(self, frames, shots=None, every=60, log=print, report=None, report_every=60):
        """Run on to a frame. Screenshots and reports don't stop the run: they wait for a stop
        it makes anyway (the timer's, at least 240 a second). The game's clock is the
        instruction count at a stop, so an extra stop would change the game (when sounds end,
        for one)."""
        uc = self.uc
        eip = self.eip
        end = frames * FRAME
        events = self.events
        next_tick = self.next_tick
        next_shot = (self.instructions // (every * FRAME) + 1) * every * FRAME if shots else None
        next_report = ((self.instructions // (report_every * FRAME) + 1) * report_every * FRAME
                       if report else None)
        while self.instructions < end and not self.stopped:
            if self.timer and self.timer[1]:
                period = IPS // self.timer[1]
                if next_tick is None:
                    next_tick = self.instructions + period
            else:
                period, next_tick = None, None
            stop_at = min(x for x in (end, next_tick) if x is not None)
            if events:
                stop_at = min(stop_at, events[0][0] * FRAME)
            due = self.sound.next_due()
            if due is not None and due > self.instructions:
                stop_at = min(stop_at, due)
            n = max(1, stop_at - self.instructions)
            try:
                uc.emu_start(eip, RETURN, count=n)
            except UcError as e:
                raise Stop('%s at %#x' % (e, uc.reg_read(UC_X86_REG_EIP)))
            eip = uc.reg_read(UC_X86_REG_EIP)
            self.instructions += n          # Unicorn doesn't say how many ran: count the slice
            if eip == RETURN:
                log('main returned')
                break
            if self.stopped:
                break
            while events and events[0][0] * FRAME <= self.instructions:
                _, key, down = events.pop(0)
                if isinstance(key, tuple):              # poke / pokew
                    what, a, v = key
                    self.write(a, v.to_bytes(1 if what == 'poke' else 2, 'little'))
                    continue
                code = SCAN[key]
                handler = self.vectors.get(9)
                if handler:
                    if key in EXTENDED:
                        self.key_port = 0xE0
                        self.interrupt(handler, True)
                    self.key_port = code | (0 if down else 0x80)
                    self.interrupt(handler, True)
            for cb, h in self.pending_callbacks + self.sound.update():
                self.interrupt(cb, False, (h,))       # a sample has ended
            self.pending_callbacks = []
            if next_tick is not None and self.instructions >= next_tick:
                next_tick += period
                self.interrupt(self.timer[0], False)
            if report and self.instructions >= next_report:
                report(self)
                next_report += report_every * FRAME
            if shots and self.instructions >= next_shot:
                f = self.instructions // FRAME
                png(os.path.join(shots, 'f%06d.png' % f), 320, 200, self.screen())
                next_shot += every * FRAME
        self.eip, self.next_tick = eip, next_tick
        if self.stopped:
            log(str(self.stopped))
        if shots:
            png(os.path.join(shots, 'f%06d.png' % (self.instructions // FRAME)), 320, 200,
                self.screen())
        return self.instructions // FRAME


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument('-f', type=int, default=600, help='frames to run (60 a second)')
    ap.add_argument('-i', help='input script')
    ap.add_argument('-s', help='screenshot folder')
    ap.add_argument('-e', type=int, default=60, help='a screenshot every N frames')
    ap.add_argument('-p', type=int, help="print X's state, place, energy and the camera every N frames")
    ap.add_argument('-A', help='write the sound log (sound effects and songs) to this file')
    ap.add_argument('-W', help='write the sound effects as a WAV to this file (from your files)')
    ap.add_argument('-c', action='store_true', help='the C (game/) in place of the original')
    ap.add_argument('-v', action='store_true', help='check each call of the C against the original')
    ap.add_argument('-n', type=int, default=100, help='with -v: the calls of each routine checked first; then every 16th')
    o = ap.parse_args()
    g = Game()
    if o.c or o.v:
        g.use_c(o.v, o.n)
    if o.s:
        os.makedirs(o.s, exist_ok=True)
    import time
    t = time.time()
    def report(g):
        P = 0x2AFE67
        i32 = lambda a: g.u32(a) - (1 << 32) * (g.u32(a) >> 31)
        print('frame %5d  X state %2d  x %5d y %4d  energy %2d  status %04x  camera %5d %4d' % (
            g.instructions // FRAME, i32(P), i32(P + 0x25), i32(P + 0x31), g.u16(0x2AFE7C),
            g.u16(0x2AFE82), i32(0x29F214), i32(0x29F204)))
    f = g.run(o.f, read_script(o.i) if o.i else (), o.s, o.e,
              report=report if o.p else None, report_every=o.p or 60)
    import hashlib
    print('%d frames in %.1f s; mode %#x; eip %#x; screen %s' % (
        f, time.time() - t, g.mode, g.uc.reg_read(UC_X86_REG_EIP),
        hashlib.sha1(g.screen()).hexdigest()[:12]))
    if o.v:
        import json
        json.dump(g.costs, open(g.cost_file, 'w'), indent=1)
    if o.A:
        open(o.A, 'w').write('# frame ms event details\n' + '\n'.join(g.sound.log) + '\n')
        print('sound log: %d events' % len(g.sound.log))
    if o.W:
        g.sound.mix(o.W, f)
    if o.c or o.v:
        for name, n in sorted(g.counts.items()):
            state = g.failures.get(name, 'ok' if o.v else '')
            if o.v and not n:
                state = 'not called'
            print('  %-20s %6d calls  %s' % (name, n, state))
        if g.failures:
            print('C DIFFERS from the original in %d routine(s)' % len(g.failures))
    print('not emulated:', ', '.join('%s x%d' % kv for kv in sorted(g.unknown.items())))


if __name__ == '__main__':
    main()
