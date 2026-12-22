"""Check the C versions of the game's routines (game/) against the original, routine by routine.

  python3 rig/verify.py [-n N] [-s SEED] [name ...]

For each converted routine: N times, a state is made (a stage loaded with the game's own loaders,
then random objects, arguments and so on, for what the routine reads), the original routine runs
on the emulated CPU, the C runs on a copy of the same memory, and the two are compared: every
byte of the 4 MB and, for routines that return something, eax. The first difference is shown.
"""
import argparse, ctypes, os, random, struct, subprocess, sys
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
from machine import Machine, ROOT, MEM_SIZE, SCRATCH

BUILD = os.path.join(ROOT, 'build')
LIB = os.path.join(BUILD, 'libmmxgame.so')
OBJECTS = 0x29D418
OBJ_SIZE = 0xBF


def build():
    src = [os.path.join(ROOT, 'game', f) for f in sorted(os.listdir(os.path.join(ROOT, 'game')))
           if f.endswith('.c')]
    os.makedirs(BUILD, exist_ok=True)
    subprocess.check_call(['gcc', '-O1', '-g', '-fPIC', '-shared', '-fno-strict-aliasing',
                           '-fwrapv', '-Wall', '-o', LIB] + src)
    lib = ctypes.CDLL(LIB)
    lib.rig_call.restype = ctypes.c_uint32
    lib.rig_call.argtypes = [ctypes.c_uint32] * 5
    lib.rig_addr.restype = ctypes.c_uint32
    lib.rig_name.restype = ctypes.c_char_p
    return lib


# ------------------------------------------------------------------ states, per routine
def rnd_obj(m, r, n=None):
    """Random contents for an object of the table; returns its address."""
    n = r.randrange(32) if n is None else n
    obj = OBJECTS + n * OBJ_SIZE
    m.write(obj, bytes(r.randrange(256) for _ in range(OBJ_SIZE)))
    for f in (0x21, 0x25, 0x29, 0x2D, 0x31, 0x35):        # positions: often close together
        if r.random() < 0.7:
            m.w32(obj + f, r.randrange(-64, 64) & 0xFFFFFFFF)
    return obj


def rnd_frame(m, r):
    frame = SCRATCH + 0x100
    m.write(frame, b''.join(struct.pack('<i', r.randrange(-40, 40)) for _ in range(18)))
    return frame


def s_object(m, r):
    return [rnd_obj(m, r)]


def s_set_frame(m, r):
    return [rnd_obj(m, r), rnd_frame(m, r)]


def s_collide(m, r):
    a = rnd_obj(m, r, 0)
    b = rnd_obj(m, r, 1)
    if r.random() < 0.5:                                   # proper boxes, so they often touch
        for o in (a, b):
            x, y = r.randrange(-20, 20), r.randrange(-20, 20)
            w, h = r.randrange(0, 16), r.randrange(0, 16)
            for f, v in ((0x25, x), (0x31, y), (0x21, x - w), (0x29, x + w), (0x2D, y - h),
                         (0x35, y + h)):
                m.w32(o + f, v & 0xFFFFFFFF)
    return [a, b]


def s_face(m, r):
    obj = rnd_obj(m, r)
    m.w32(0x2AFE67 + 0x25, r.choice([m.u32(obj + 0x25), r.randrange(-64, 64) & 0xFFFFFFFF]))
    return [obj]


def s_slots(m, r):
    m.w32(0x2B218C, r.randrange(0, 200))
    m.w32(0x082A90, r.randrange(0, 200))
    return [r.randrange(0, 40), SCRATCH + 0x40]


def s_palette(m, r):
    m.write(0x245110, bytes(r.randrange(64) for _ in range(48 * 16)))
    return [r.choice([-1, r.randrange(-5, 0)] + list(range(16))), r.randrange(16)]


def s_map(m, r):
    x = r.choice([r.randrange(-40, 40), r.randrange(0, 6000), r.randrange(-(1 << 31), 1 << 31)])
    y = r.choice([r.randrange(-40, 40), r.randrange(0, 2000), r.randrange(-(1 << 31), 1 << 31)])
    return [x & 0xFFFFFFFF, y & 0xFFFFFFFF, r.randrange(3)]


STATES = {
    'object_set_frame': s_set_frame, 'object_save_box': s_object, 'object_step': s_object,
    'object_face_player': s_face, 'hitbox_collide': s_collide, 'slot_alloc': s_slots,
    'palette_set_band': s_palette, 'map_attr_at': s_map, 'map_get_block': s_map,
}


# ------------------------------------------------------------------ checking
def diff(a, b):
    if a == b:
        return None
    for i in range(0, len(a), 4096):
        if a[i:i + 4096] != b[i:i + 4096]:
            for j in range(i, i + 4096):
                if a[j] != b[j]:
                    return j


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument('names', nargs='*')
    ap.add_argument('-n', type=int, default=100, help='checks per routine')
    ap.add_argument('-s', type=int, default=1, help='random seed')
    ap.add_argument('--stage', type=int, default=3, help='the stage loaded for the state')
    o = ap.parse_args()
    lib = build()
    m = Machine().boot()
    m.call(m.u32(m.sym('stage_load_maps') + 4 * o.stage))
    m.call(m.u32(m.sym('stage_load_sprites') + 4 * o.stage))
    base = m.snapshot()
    mem = ctypes.create_string_buffer(MEM_SIZE)
    lib.rig_set_memory(mem)
    r = random.Random(o.s)
    failed = 0
    for i in range(lib.rig_count()):
        addr, name = lib.rig_addr(i), lib.rig_name(i).decode()
        if o.names and name not in o.names:
            continue
        if name not in STATES:
            print('%-20s no state maker in rig/verify.py' % name)
            failed += 1
            continue
        returns = m.symbols.get(addr, ('', ''))[0] == name
        bad = None
        for t in range(o.n):
            m.restore(base)
            args = STATES[name](m, r)
            before = m.snapshot()
            eax = m.call(addr, *args)
            want = m.snapshot()
            ctypes.memmove(mem, before, MEM_SIZE)
            got_eax = lib.rig_call(addr, *(args + [0] * (4 - len(args))))
            got = mem.raw
            at = diff(want, got)
            ret_differs = name in RETURNS and eax != got_eax
            # the stack is the original's own business
            if at is not None and m.esp0 - 0x100 <= at < m.esp0 + 0x10:
                at = diff(want[:m.esp0 - 0x100], got[:m.esp0 - 0x100]) or \
                    diff(want[m.esp0 + 0x10:], got[m.esp0 + 0x10:])
            if at is not None or ret_differs:
                bad = (t, args, at, want, got, eax, got_eax, before)
                break
        if bad:
            failed += 1
            t, args, at, want, got, eax, got_eax, before = bad
            print('%-20s DIFFERS on check %d, args %s' % (name, t, [hex(a) for a in args]))
            if at is not None:
                print('    at %#x: original %s, C %s (before %s)' % (
                    at, want[at:at + 8].hex(' '), got[at:at + 8].hex(' '),
                    before[at:at + 8].hex(' ')))
            else:
                print('    returns: original %#x, C %#x' % (eax, got_eax))
        else:
            print('%-20s ok (%d checks)' % (name, o.n))
    sys.exit(1 if failed else 0)


RETURNS = {'hitbox_collide', 'map_attr_at', 'map_get_block'}

if __name__ == '__main__':
    main()
