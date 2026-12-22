"""Check the C versions of the game's routines (game/) against the original, routine by routine.

  python3 rig/verify.py [-n N] [-s SEED] [name ...]

For each converted routine: N times, a state is made (a stage loaded with the game's own loaders,
then random objects, arguments and so on, for what the routine reads), the original routine runs
on the emulated CPU, the C runs on a copy of the same memory, and the two are compared: every
byte of the 4 MB and, for routines that return something, eax. The first difference is shown.
"""
import argparse, ctypes, os, random, struct, subprocess, sys
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
from machine import Machine, ROOT, MEM_SIZE, SCRATCH, Stop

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
    lib.rig_call.argtypes = [ctypes.c_uint32] * 9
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


def rnd_cams(m, r):
    for a in (0x29F214, 0x29F204, 0x29F20C, 0x29F208):
        m.w32(a, r.randrange(-100, 400) & 0xFFFFFFFF)
    if r.random() < 0.2:
        m.write(0x29F1B8, bytes([m.u8(0x29F1B8) | 8]))


def near_cam(m, r, obj, fx, fy):
    """Positions around the screen's edges, where the answers change."""
    cx, cy = m.u32(0x29F214), m.u32(0x29F204)
    m.w32(obj + fx, (cx + r.choice([-0x41, -0x40, -0x21, -0x20, 0, 0x13F, 0x15F, 0x160,
                                    0x17F, 0x180, r.randrange(-200, 600)])) & 0xFFFFFFFF)
    m.w32(obj + fy, (cy + r.choice([-0x41, -0x40, -0x21, -0x20, 0, 0xC7, 0xE7, 0xE8, 0x107,
                                    0x108, r.randrange(-200, 400)])) & 0xFFFFFFFF)


def s_view(m, r):
    rnd_cams(m, r)
    spot = rnd_obj(m, r)
    near_cam(m, r, spot, 4, 8)
    return [spot, r.choice([0, 1, 0x10000])]


def s_despawn(m, r):
    rnd_cams(m, r)
    obj = rnd_obj(m, r, r.randrange(16))
    near_cam(m, r, obj, 0x25, 0x31)
    group = 0
    if r.random() < 0.6:
        group = rnd_obj(m, r, 20)
        m.w32(group, r.randrange(0, 40))          # a type: its slot count from type_slots
    return [obj, group]


def s_hurt(m, r):
    obj = rnd_obj(m, r, 3)
    player = 0x2AFE67
    m.write(player, bytes(r.randrange(256) for _ in range(0xBF)))
    m.w32(player, r.choice([3, 0x11, 0x15, 0, 4]))
    m.write(0x2AFE82, bytes([r.choice([0, 0x20, 0x100 & 0xFF, 1]), r.choice([0, 1, 0])]))
    m.write(0x2AF790, bytes([r.randrange(256)]))
    for o in (obj, player):
        x, y = r.randrange(-20, 20), r.randrange(-20, 20)
        w, h = r.randrange(0, 16), r.randrange(0, 16)
        for f, v in ((0x25, x), (0x31, y), (0x21, x - w), (0x29, x + w), (0x2D, y - h),
                     (0x35, y + h)):
            m.w32(o + f, v & 0xFFFFFFFF)
    return [obj]


def s_aim(m, r):
    obj = rnd_obj(m, r)
    x = (m.u32(obj + 0x25) + r.choice([0, r.randrange(-300, 300), r.randrange(-5, 5)])) & 0xFFFFFFFF
    y = (m.u32(obj + 0x31) + r.choice([0, r.randrange(-300, 300), r.randrange(-5, 5)])) & 0xFFFFFFFF
    return [obj, x, y, r.choice([1, 2, 3, 4, 6, 8, r.randrange(1, 40)])]


def s_place(m, r):
    return [rnd_obj(m, r, 1), rnd_obj(m, r, 2), rnd_frame(m, r)]


def s_reset(m, r):
    return [rnd_obj(m, r, 1), rnd_obj(m, r, 2), r.randrange(0x60), rnd_frame(m, r),
            r.randrange(0, 0x40)]


def s_spawn_at(m, r):
    return [rnd_obj(m, r, 1), rnd_obj(m, r, 2), r.randrange(-40, 40) & 0xFFFFFFFF,
            r.randrange(-40, 40) & 0xFFFFFFFF, rnd_frame(m, r)]


def s_anim(m, r):
    script = 0x3E1000
    n = r.randrange(1, 12)
    m.write(script, bytes(r.randrange(256) for _ in range(18 * n)))
    at = r.randrange(n)
    label = r.randrange(0x10000)
    for i in range(at):                           # the label first appears at step `at`
        if m.u16(script + i * 18 + 4) == label:
            m.write(script + i * 18 + 4, struct.pack('<H', label ^ 1))
    m.write(script + at * 18 + 4, struct.pack('<H', label))
    return [script, rnd_obj(m, r), label | (r.randrange(2) << 16)]


def s_set_block(m, r):
    return s_map(m, r) + [r.randrange(0x10000) | (r.randrange(2) << 20)]


def s_copy_layer(m, r):
    return [r.randrange(3), r.randrange(3)]


def s_color(m, r):
    return [r.randrange(256), r.randrange(0x40), r.randrange(0x40), r.randrange(0x40) | 0x100]


def s_near(m, r):
    rnd_cams(m, r)
    obj = rnd_obj(m, r)
    near_cam(m, r, obj, 0x25, 0x31)
    m.write(0x29F1B8, bytes([r.choice([0, 8, 0x13, r.randrange(256)])]))
    return [obj]


def s_checkpoint(m, r):
    obj = rnd_obj(m, r)
    px, py = m.u32(0x2AFE8C), m.u32(0x2AFE98)
    if r.random() < 0.7:                        # a box around X, or just off it
        for f, v in ((0x6D, px - r.randrange(-2, 40)), (0x69, px + r.randrange(-2, 40)),
                     (0x75, py - r.randrange(-2, 40)), (0x71, py + r.randrange(-2, 40))):
            m.w32(obj + f, v & 0xFFFFFFFF)
    return [obj]


def s_ride(m, r):
    platform, rider = s_collide(m, r)
    if r.random() < 0.7:                        # the rider came from above
        m.w32(rider + 0x96, (m.u32(platform + 0x8E) - r.randrange(-3, 20)) & 0xFFFFFFFF)
    if r.random() < 0.5:
        m.w32(platform + 0x9A, r.randrange(-8, 9) & 0xFFFFFFFF)
    m.w32(rider + 0x1D, rnd_frame(m, r))
    return [platform, rider]


def s_hurt_box(m, r):
    obj, = s_hurt(m, r)
    if r.random() < 0.7:                        # the second box, near X
        x, y = r.randrange(-20, 20), r.randrange(-20, 20)
        w, h = r.randrange(0, 16), r.randrange(0, 16)
        for i, v in enumerate((x - w, x + w, y - h, y + h)):
            m.w32(obj + 0x39 + 4 * i, v & 0xFFFFFFFF)
    return [obj]


def s_aim_dir(m, r):
    obj, x, y, _ = s_aim(m, r)
    if r.random() < 0.5:                        # one of the 16 directions, far off
        i = r.randrange(16)
        k = r.randrange(1, 60)
        x = (m.u32(obj + 0x25) + k * m.u32(0x82B1A + 8 * i)) & 0xFFFFFFFF
        y = (m.u32(obj + 0x31) + k * m.u32(0x82B1E + 8 * i)) & 0xFFFFFFFF
    return [obj, x, y]


def s_copy_area(m, r):
    sx, sy, layer = s_map(m, r)
    dx, dy, _ = s_map(m, r)
    if r.random() < 0.7:
        sx, sy, dx, dy = (r.randrange(-20, 2000) for _ in range(4))
    return [sx & 0xFFFFFFFF, sy & 0xFFFFFFFF, r.choice([0, 1, 2, 5, r.randrange(-2, 12)]) & 0xFFFFFFFF,
            r.choice([0, 1, 3, r.randrange(-2, 12)]) & 0xFFFFFFFF, dx & 0xFFFFFFFF, dy & 0xFFFFFFFF,
            layer]


LISTS = {'sprite_list_0': (0x29F004, 0x10), 'sprite_list_1': (0x29F000, 0x38),
         'sprite_list_2': (0x29EFF8, 0x38), 'sprite_list_3': (0x29EFFC, 0x60),
         'sprite_list_4': (0x29F008, 0x60)}


def rnd_lists(m, r):
    for count, room in LISTS.values():
        m.w32(count, r.choice([0, 1, room - 1, room, room + 1, r.randrange(room)]))
    rnd_cams(m, r)


def s_sprite_list(m, r):
    rnd_lists(m, r)
    obj = rnd_obj(m, r)
    near_cam(m, r, obj, 0x25, 0x31)
    return [m.u32(0x29F214), m.u32(0x29F204), obj, rnd_frame(m, r)]


def s_draw(m, r):
    rnd_lists(m, r)
    obj = rnd_obj(m, r)
    near_cam(m, r, obj, 0x25, 0x31)
    m.w32(obj + 0x1D, rnd_frame(m, r))
    return [obj, r.choice([0, 1, 2, 3, 4, 0x10002, r.randrange(1 << 32)])]


def s_spawn(m, r):
    for i in range(32):                             # some free, some in use
        o = OBJECTS + i * OBJ_SIZE
        m.write(o + 0x1B, bytes([r.choice([0, 0x40, 0xC0, 0x80])]))
    if r.random() < 0.1:                            # none free
        for i in range(32):
            m.write(OBJECTS + i * OBJ_SIZE + 0x1B, bytes([0x40]))
    m.write(0x29F1B8, bytes([r.choice([0, 0, 0, 8, 0x13])]))
    parent = 0x2AFE67                               # X, or another object
    if r.random() < 0.5:
        parent = OBJECTS + r.randrange(32) * OBJ_SIZE
    m.w32(parent + 0x1D, rnd_frame(m, r))
    m.w32(0x143540, r.randrange(1 << 32))
    return [parent, r.randrange(0x60)]


def s_drop(m, r):
    m.w32(0x143540, r.randrange(1 << 32))           # rand's seed
    return [rnd_obj(m, r)]


def s_type(m, r):
    """An object of a type's own routine: new (not yet on screen) or under way."""
    rnd_lists(m, r)
    obj = rnd_obj(m, r)
    near_cam(m, r, obj, 0x25, 0x31)
    m.write(obj + 0x1B, bytes([r.choice([0, 0x40, 0xC0, 0xC8, r.randrange(256)])]))
    m.write(obj + 0x7D, struct.pack('<h', r.choice([0, 1, 2, 3, 7, 0x17, 0x18, r.randrange(-5, 40)])))
    m.w32(obj + 0x1D, rnd_frame(m, r))
    for f in (0x82, 0x86, 0xA2, 0xA6):
        m.w32(obj + f, r.choice([0, 1, -1, r.randrange(-9, 9)]) & 0xFFFFFFFF)
    m.w32(0x29F168, r.randrange(0, 40))
    return [obj]


def s_meter(m, r):
    rnd_lists(m, r)
    return [r.choice([0x10, 0x20, 0xA0, 0xA1, 0x120, r.randrange(-20, 300)]) & 0xFFFFFFFF,
            r.choice([0x18, 0x50, r.randrange(-20, 200)]) & 0xFFFFFFFF,
            r.choice([0, 1, 16, 32, r.randrange(-3, 40)]) & 0xFFFFFFFF,
            r.choice([16, 32, r.randrange(0, 40)]), rnd_frame(m, r)]


def s_rider(m, r):
    obj = OBJECTS + r.randrange(31) * OBJ_SIZE
    s_type(m, r)
    m.write(obj, bytes(r.randrange(256) for _ in range(2 * OBJ_SIZE)))
    m.write(obj + 0x1B, bytes([r.choice([0, 8, 0xC8, r.randrange(256)])]))
    m.write(obj + 0x7D, struct.pack('<h', r.choice([-1, 0, 1, 2, 3, 4])))
    m.write(obj + 0x19, bytes([r.choice([0, 1, r.randrange(256)])]))
    near_cam(m, r, obj, 0x25, 0x31)
    m.w32(0x29F168, r.randrange(0, 40))
    return [obj]


def s_pickup(m, r):
    obj, = s_type(m, r)
    m.write(0x2AFE67, struct.pack('<I', r.choice([3, 0x11, 0])))
    for o in [obj, 0x2AFE67] + [0x2AFAAC + i * OBJ_SIZE for i in range(3)]:
        x, y = r.randrange(-20, 20), r.randrange(-20, 20)
        w, h = r.randrange(0, 16), r.randrange(0, 16)
        for f, v in ((0x25, x), (0x31, y), (0x21, x - w), (0x29, x + w), (0x2D, y - h),
                     (0x35, y + h)):
            m.w32(o + f, v & 0xFFFFFFFF)
        if o != obj:
            m.write(o + 0x1B, bytes([r.choice([0, 0x80, 0xC0])]))
    m.write(obj + 0x7D, struct.pack('<h', r.choice([0, 0, 1, 1, r.randrange(-3, 3)])))
    m.write(obj + 0x79, struct.pack('<h', r.choice([0, 1, 5, 6, r.randrange(-3, 9)])))
    m.write(obj + 0x7B, struct.pack('<h', r.choice([0, 7, 8, 0xB, 0xC, r.randrange(-3, 20)])))
    m.w32(0x29F19C, r.choice([0, 7, r.randrange(9)]))
    mx = r.choice([16, 32, r.randrange(8, 33)])
    m.w32(0x82AD8, mx)
    m.write(0x2AFE7C, struct.pack('<h', r.choice([mx, mx - 1, 0, r.randrange(0, mx + 2)])))
    m.w32(0x29F1CC, r.choice([0, 1, 4, r.randrange(0, 9)]))
    for i in range(8):
        m.w32(0x29EC20 + 4 * i, r.choice([0xE, 0xD, 0, r.randrange(0, 0x10)]))
    return [obj]


STATES = {
    'effect_rider_update': s_rider, 'energy_pickup_update': s_pickup,
    'sprite_list_4': s_sprite_list, 'meter_draw': s_meter,
    'type_01_update': s_type, 'type_04_update': s_type, 'type_06_update': s_type,
    'type_07_update': s_type,
    'sprite_single': s_sprite_list, 'drop_random_item': s_drop, 'object_spawn': s_spawn,
    'sprite_list_0': s_sprite_list, 'sprite_list_1': s_sprite_list,
    'sprite_list_2': s_sprite_list, 'sprite_list_3': s_sprite_list, 'object_draw': s_draw,
    'object_hurt_player_box': s_hurt_box, 'object_aim_dir': s_aim_dir,
    'map_copy_area': s_copy_area,
    'object_step_back': s_object, 'object_next_x': s_object, 'object_next_y': s_object,
    'object_near_view': s_near, 'checkpoint_touch': s_checkpoint, 'object_ride': s_ride,
    'map_set_block': s_set_block, 'copy_layer': s_copy_layer, 'palette_set_color': s_color,
    'object_hurt_player': s_hurt, 'object_aim_at': s_aim, 'object_place': s_place,
    'object_reset': s_reset, 'object_spawn_at': s_spawn_at, 'spawn_in_view': s_view,
    'spawn_in_view_x': s_view, 'object_despawn_off': s_despawn,
    'object_despawn_off_x': s_despawn, 'anim_call': s_anim, 'anim_goto': s_anim,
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
    # the C's calls to the original run on m's CPU, on m's memory: copied in and out of mem
    def asm(addr, n, args):
        ctypes.memmove(m.mem, mem, MEM_SIZE)
        try:
            eax = m.call_on(m.uc, addr, [args[i] for i in range(n)], stack.value)
        except Stop as e:
            m.c_error = e
            eax = 0
        ctypes.memmove(mem, m.mem, MEM_SIZE)
        return eax
    m.c_error = None
    asm_fn = ctypes.CFUNCTYPE(ctypes.c_uint32, ctypes.c_uint32, ctypes.c_uint32,
                              ctypes.POINTER(ctypes.c_uint32))(asm)
    lib.rig_set_asm(asm_fn)
    stack = ctypes.c_uint32.in_dll(lib, 'rig_stack')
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
            stack.value = m.esp0 - 4            # m.call's: the return address there
            got_eax = lib.rig_call(addr, *(args + [0] * (8 - len(args))))
            got = mem.raw
            if m.c_error:
                print('%-20s the original it called stopped: %s' % (name, m.c_error))
                m.c_error = None
                bad = (t, args, None, want, got, eax, got_eax, before)
                break
            at = diff(want, got)
            ret_differs = lib.rig_returns(i) and eax != got_eax
            # the stack is the original's own business
            if at is not None and m.esp0 - 0x2000 <= at < m.esp0 + 0x10:
                at = diff(want[:m.esp0 - 0x2000], got[:m.esp0 - 0x2000]) or \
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


if __name__ == '__main__':
    main()
