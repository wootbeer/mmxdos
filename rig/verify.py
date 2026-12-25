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
RAND_SEED = 0x143540          # rand's seed (the C library's, where sub_07297B points)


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


def over_floor(m, r, obj, most=0x30):
    """Puts obj a little above ground: down a column in view, where the map's attribute (the
    game's own map_attr_at) first turns from empty to something. False if the column has none."""
    cx, cy = m.u32(0x29F214), m.u32(0x29F204)
    for _ in range(8):
        x = (cx + r.randrange(0, 0x140)) & 0xFFFFFFFF
        was = None
        for y in range(cy, cy + 0x100, 4):
            a = m.call(0x03622E, x, y & 0xFFFFFFFF, 1) & 0xFFFF
            if was == 0 and a:
                m.w32(obj + 0x25, x)
                m.w32(obj + 0x31, (y - r.randrange(0, most)) & 0xFFFFFFFF)
                return True
            was = a
    return False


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


def counter(r):
    """A frame counter: where most routines' counts end, often."""
    return r.choice([r.randrange(0, 0x1A), r.randrange(0, 0x1A), r.randrange(0, 8),
                     r.randrange(-5, 40)])


def s_type(m, r):
    """An object of a type's own routine: new (not yet on screen) or under way."""
    rnd_lists(m, r)
    obj = rnd_obj(m, r)
    near_cam(m, r, obj, 0x25, 0x31)
    m.write(obj + 0x1B, bytes([r.choice([0, 0x40, 0xC0, 0xC0, 0xC0, 0xC8, r.randrange(256)])]))
    m.write(obj + 0x7D, struct.pack('<h', counter(r)))
    m.w32(obj + 0x1D, rnd_frame(m, r))
    for f in (0x82, 0x86, 0xA2, 0xA6):                   # speeds: often about a cap
        m.w32(obj + f, r.choice([0, 1, -1, 6, 7, 8, 0xB, 0xC, r.randrange(-9, 14)]) & 0xFFFFFFFF)
    m.w32(0x29F168, r.randrange(0, 40))
    m.w32(0x29F198, r.randrange(0, 40))
    m.w32(0x29F134, r.randrange(0, 40))
    m.w32(0x29F160, r.randrange(0, 40))
    m.w32(0x29F188, r.randrange(0, 40))
    m.w32(0x29F090, r.randrange(0, 40))
    for a in (0x29F034, 0x29F01C, 0x29F110, 0x29F114, 0x29F0EC, 0x29F0E8, 0x29F080, 0x29F17C,
              0x29F10C, 0x29F02C, 0x29F014, 0x29F06C, 0x29F0A8,
              0x29F0AC, 0x29F0E4, 0x29F144, 0x29F020,
              0x29F0F0, 0x29F0F8, 0x29F0C8, 0x29F0D4, 0x29F0F4):
        m.w32(a, r.randrange(0, 40))
    m.w32(0x29F19C, r.choice([0, 0, 0, r.randrange(9)]))      # X's weapon
    m.write(obj + 0x7B, struct.pack('<h', counter(r)))
    return [obj]


def s_block(m, r):
    obj, = s_type(m, r)
    m.write(obj + 0x7D, struct.pack('<h', r.randrange(0, 3)))
    m.write(0x2AFE80, bytes([r.randrange(256)]))
    near_cam(m, r, 0x2AFE67, 0x25, 0x31)
    return [obj]


def s_shot_at_x(m, r):
    """A shot close to X, which may hit him."""
    obj, = s_type(m, r)
    m.write(obj + 0x19, bytes([r.choice([0, 1, r.randrange(256)])]))
    for f in (0x21, 0x25, 0x29, 0x2D, 0x31, 0x35):
        m.w32(0x2AFE67 + f, (m.u32(obj + f) + r.randrange(-12, 12)) & 0xFFFFFFFF)
    m.write(0x2AFE82, struct.pack('<H', r.choice([0, 0, 0x20, 0x120, r.randrange(0x10000)])))
    m.write(0x2AFE7C, struct.pack('<h', r.choice([0, 1, 16, r.randrange(-2, 32)])))
    m.w32(0x29F088, r.randrange(0, 40))
    return [obj]


def s_item(m, r):
    """A dropped item, falling or taken, by X or one of his shots."""
    obj, = s_pickup(m, r)
    m.w32(obj, r.randrange(9, 0xE))
    m.write(obj + 0x7B, struct.pack('<h', m.u32(obj) - 9))
    m.write(obj + 0x7D, struct.pack('<h', r.randrange(0, 4)))
    m.write(obj + 0x19, struct.pack('<H', r.choice([0, 0, 3, 5, 5, 9, 1, r.randrange(0x10)])))
    m.write(obj + 0x1B, bytes([r.choice([0, 0xC0, 0xC0, 0xC0])]))
    m.write(obj + 0x79, struct.pack('<h', r.choice([0, 1, 5, 6, 0x27, 0x28, 0x29, 0xC8,
                                                   r.randrange(-3, 0xD0)])))
    m.w32(obj + 0xA2, r.choice([1, 0xFFFFFFFF]))
    for i in range(9):
        m.w32(0x29EBF8 + 4 * i, r.choice([0x1C, 0x1C, 0x1C, 0x1B, 0, r.randrange(0, 0x1E)]))
    m.w32(0x29F1F0, r.choice([9, 10, r.randrange(0, 12)]))
    return [obj]


def s_far_x(m, r):
    """A shot that aims: X anywhere about it, above or below."""
    obj, = s_shot_at_x(m, r)
    m.write(obj + 0x15, struct.pack('<h', r.choice([0, 1, 1, -1])))
    m.w32(0x2AFE8C, (m.u32(obj + 0x25) + r.randrange(-100, 100)) & 0xFFFFFFFF)
    m.w32(0x2AFE98, (m.u32(obj + 0x31) + r.randrange(-60, 60)) & 0xFFFFFFFF)
    return [obj]


def s_zigzag(m, r):
    """Type 0x3E: its count from 0 up, as rand starts it (60 to 109) and counts it down."""
    obj, = s_type(m, r)
    m.write(obj + 0x7D, struct.pack('<h', r.randrange(0, 110)))
    m.w32(0x143540, r.randrange(1 << 32))                     # rand's seed
    m.w32(0x2B2610, r.choice([0, 1]))
    return [obj]


def s_breaking_shot(m, r):
    """Types 0x33 and 0x34: flying, about to break, or among enemies of type 0x47 near it."""
    obj, = s_type(m, r)
    m.write(obj + 0x19, bytes([r.choice([0, 1, 2, 3, r.randrange(256)])]))
    m.write(obj + 0x1B, bytes([r.choice([0, 0xC2, 0xC2, 0xD2, 0xD2])]))
    n = r.randrange(0, 4)
    m.w32(0x29F00C, n)
    for i in range(n):
        e = 0x29F266 + i * OBJ_SIZE
        m.w32(e, r.choice([0x47, 0x47, 0x46]))
        m.write(e + 0x1B, bytes([r.choice([0, 0x80, 0xC0])]))
        for f in (0x21, 0x25, 0x29, 0x2D, 0x31, 0x35):
            m.w32(e + f, (m.u32(obj + f) + r.randrange(-20, 20)) & 0xFFFFFFFF)
    return [obj]


def s_small_aim(m, r):
    """Type 0x2B: its aim, a pixel or two a move (it moves seven times that)."""
    obj, = s_type(m, r)
    for f in (0xA2, 0xA6):
        m.w32(obj + f, r.randrange(-2, 3) & 0xFFFFFFFF)
    return [obj]


def s_missile(m, r):
    """Type 0x30: a direction 0-15, a speed up to past 0x20, its timer about 0, X anywhere."""
    obj, = s_far_x(m, r)
    m.w32(obj + 0xA2, r.randrange(16))
    m.w32(obj + 0xA6, r.choice([1, 2, 0x1F, 0x20, r.randrange(0, 0x22)]))
    m.write(obj + 0x7B, struct.pack('<h', r.choice([0, 0, 1, 4])))
    m.write(obj + 0x7D, struct.pack('<h', r.randrange(16)))
    m.write(obj + 0x1B, bytes([r.choice([0, 0xC2, 0xC2, 0xC2])]))
    return [obj]


def s_grenade(m, r):
    """Type 0x14: lobbed at X anywhere; rising or falling, its x speed about 0x10."""
    obj, = s_far_x(m, r)
    m.w32(obj + 0x82, r.choice([0, 0x10, -0x10, 0xF, -0xF, 8, -8, 0x20, r.randrange(-0x40, 0x40)])
          & 0xFFFFFFFF)
    m.w32(obj + 0x86, r.choice([-3, -1, 0, 1, 4, r.randrange(-0x400, 0x400)]) & 0xFFFFFFFF)
    m.write(obj + 0xAA, bytes([r.randrange(256), 0, r.randrange(256)]))
    m.write(obj + 0xAF, bytes([r.choice([0xFF, 0, 1])]))
    m.write(obj + 0x7D, struct.pack('<h', r.choice([0, 3, 4, 6, 7, r.randrange(-3, 10)])))
    return [obj]


def s_enemy_near_x(m, r):
    """An enemy, X anywhere about it, its state bits and counters about where they change."""
    obj, = s_far_x(m, r)
    m.write(obj + 0x19, bytes([r.choice([0, 1, 2, 3, r.randrange(256)])]))
    m.write(obj + 0x7B, struct.pack('<h', r.choice([0, 1, 2, r.randrange(-3, 20)])))
    m.write(obj + 0x1B, bytes([r.choice([0, 0x80, 0xC8, 0xC0, r.randrange(256)])]))
    if r.random() < 0.3:                                     # on the screen's edges
        m.w32(obj + 0x25, (m.u32(0x29F214) + r.choice([-1, 0, 0x13F, 0x140, 0x141, 0x13B, 0x145,
                                                     4, 5, -6])) & 0xFFFFFFFF)
    if r.random() < 0.3:                                     # X at the edge of a reach
        m.w32(0x2AFE8C, (m.u32(obj + 0x25) + r.choice([-0x31, -0x30, 0x30, 0x31, 0x40]))
              & 0xFFFFFFFF)
    return [obj]


def s_walker(m, r):
    """An enemy with hits to take: its hits left about 1, staggering or not."""
    obj, = s_enemy_near_x(m, r)
    m.w32(obj, 0)                                       # its type: its group's size by it
    near_cam(m, r, obj, 4, 8)                           # its spawn spot, about the view
    m.write(obj + 0x15, struct.pack('<h', r.choice([0, 1, 1, 2, 3, -1])))
    m.write(obj + 0x1B, bytes([r.choice([0, 0x80, 0x8A, 0x9A, 0xCA, r.randrange(256)])]))
    m.write(obj + 0x7B, struct.pack('<h', r.choice([0, 4, 5, 6, 0xA, 0xB, 0xC, r.randrange(20)])))
    m.write(obj + 0x7D, struct.pack('<h', r.choice([0, 0x16, 0x17, 0x18, r.randrange(30)])))
    m.w32(0x29F14C, r.randrange(0, 40))
    if r.random() < 0.6:                                # on the ground, the hitbox from a frame
        over_floor(m, r, obj, 0x40)
        m.call(0x0121E9, obj, 0x28A1C8 + r.randrange(60) * 0x58)
    return [obj]


def s_falling_block(m, r):
    """A falling block of 14 parts, falling (often just above ground) or landed (puffing)."""
    obj, = s_enemy_near_x(m, r)
    if r.random() < 0.6:
        over_floor(m, r, obj, 0x40)
    for i in range(14):
        p = obj + i * 0xBF
        if p + 0xBF > 0x29F266 + 32 * 0xBF:
            break
        if i:
            m.w32(p + 0x25, (m.u32(obj + 0x25) + i * 16) & 0xFFFFFFFF)
            m.w32(p + 0x31, m.u32(obj + 0x31))
        # a real frame, and the hitboxes the game's object_set_frame makes of it
        m.call(0x0121E9, p, 0x28A1C8 + r.randrange(60) * 0x58)
    m.write(obj + 0x19, bytes([r.choice([0, 0, 1, r.randrange(256)])]))
    m.write(obj + 0x7D, struct.pack('<h', r.choice([0, 3, 4, 5, r.randrange(-2, 9)])))
    m.write(0x2B261C, struct.pack('<H', r.randrange(4)))
    return [obj]


def s_bomber(m, r):
    """A bomber: anchor, body and three bombs, in any of its states."""
    obj, = s_enemy_near_x(m, r)
    m.w32(obj, 0xF)
    near_cam(m, r, obj, 4, 8)
    body = obj + 0xBF
    m.write(body + 0x1B, bytes([r.choice([0, 0x80, 0x8A, 0xCA, r.randrange(256)])]))
    m.write(body + 0x15, struct.pack('<h', r.choice([0, 1, 4, -1])))
    st = r.choice([0, 1, 2, 4, 8, 9, r.randrange(16)])
    m.write(body + 0x19, bytes([st]))
    # dropping (8, ahead of 2), its count is a bomb's index: 0 to 2
    m.write(body + 0x7B, struct.pack('<h', r.randrange(3) if st & 10 == 8 else
                                     r.choice([0, 1, 2, 3, 4, 5, 6])))
    m.write(obj + 0x7D, struct.pack('<h', r.choice([0, 4, 5, 6, r.randrange(9)])))
    m.w32(body + 0x25, (m.u32(0x2AFE8C) + r.choice([-0x41, -0x40, -0x3F, 0x3F, 0x40, 0x41,
                                                   r.randrange(-0x100, 0x100)])) & 0xFFFFFFFF)
    m.w32(obj + 0x25, m.u32(body + 0x25))
    for i in range(3):
        b = obj + (2 + i) * 0xBF
        m.write(b + 0x1B, bytes([r.choice([0, 0x40, 0xC8, r.randrange(256)])]))
        m.write(b + 0x19, bytes([r.choice([0, 1, r.randrange(256)])]))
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


def s_shot(m, r):
    """A shot, new or under way, hit or deflected."""
    obj, = s_type(m, r)
    m.write(obj + 0x1B, bytes([r.choice([0, 0xC0, 0xC0, 0xD0, 0xE0, r.randrange(256)])]))
    m.write(obj + 0x7D, struct.pack('<h', r.choice([0, 3, 5, 6, r.randrange(-3, 9)])))
    x, y = m.u32(obj + 0x25), m.u32(obj + 0x31)
    for i in range(32):             # no enemies: random ones would crash object_take_shots;
        e = OBJECTS + i * OBJ_SIZE  # the hits are checked in play (run.py -v)
        if e != obj:
            m.write(e + 0x1B, b'\0')
    m.w32(0x2AFEB0, x)
    m.w32(0x2AFEB4, y)
    m.write(obj + 0x13, struct.pack('<h', r.randrange(0, 0x1E)))  # its weapon: weapon_damage
    return [obj]


def s_enemy(m, r):
    """An enemy of a type, its state bits, steps and timer about where they change."""
    obj, = s_type(m, r)
    m.write(obj + 0x19, bytes([r.choice([0, 1, 3, 5, 9, 0x11, r.randrange(256)]),
                               r.randrange(256)]))
    m.write(obj + 0x7B, struct.pack('<h', r.choice([0, 0x1C, 0x1D, 0x1E, r.randrange(-3, 40)])))
    m.w32(0x29F164, r.randrange(0, 40))
    return [obj]


def s_group(m, r):
    obj = OBJECTS + r.randrange(24) * OBJ_SIZE
    s_type(m, r)
    m.write(obj, bytes(r.randrange(256) for _ in range(OBJ_SIZE)))
    m.w32(obj, 0x14 + r.randrange(4))
    m.write(obj + 0x1B, bytes([r.choice([0, 0x80, 0xC0])]))
    m.w32(obj + 0xB1, 0)                            # the script from its start
    near_cam(m, r, obj, 4, 8)
    rnd_cams(m, r)
    # what anim_run left last time, if this step leaves the commands as they are
    m.write(0x2AF792, struct.pack('<Hhhh', r.randrange(1, 9) | r.choice([0, 0x8000]),
                                  r.randrange(0, 8), r.randrange(0, 20), r.randrange(-4, 5)))
    return [obj]


def s_roller(m, r):
    """A roller and its rider: idle on its script, rolling or turning, about its range's ends."""
    obj, = s_walker(m, r)
    m.w32(obj, r.choice([0x11, 0x12]))
    rider = obj + OBJ_SIZE
    m.write(rider + 0x15, struct.pack('<h', r.choice([0, 1, 4, -1])))
    m.write(obj + 0x19, struct.pack('<H', r.choice([0, 0x20, 0x40, 0x60]) |
                                    r.choice([0, 0x4000, 0x8000, 0xC000])))
    m.write(obj + 0x7D, struct.pack('<h', r.choice([0, 3, 4, 7, 8, 0xB, 0xC, 0xF, 0x10,
                                                    0x20, 0x3F, r.randrange(0x40)])))
    m.w32(obj + 0xB1, r.randrange(4))
    m.write(obj + 0xB9, bytes([r.randrange(3), 0]))
    x = m.u32(obj + 0x25)
    m.w32(obj + 0x69, (r.choice([x, m.u32(obj + 0x29)]) + r.randrange(-6, 6)) & 0xFFFFFFFF)
    m.w32(obj + 0x6D, (r.choice([x, m.u32(obj + 0x21)]) + r.randrange(-6, 6)) & 0xFFFFFFFF)
    m.w32(0x29F140, r.randrange(0, 40))
    return [obj]


def s_crusher(m, r):
    """A crusher on its column of eight (the objects before it), falling, landing or beaten."""
    src, = s_walker(m, r)
    obj = OBJECTS + r.randrange(8, 31) * OBJ_SIZE
    m.write(obj, bytes(m.read(src, OBJ_SIZE)))
    m.w32(obj, 6)
    m.write(obj + 0x19, bytes([r.choice([0, 1, 8, 9, r.randrange(256)])]))
    m.write(obj + 0x1B, bytes([r.choice([0x80, 0x88, 0xC8, r.randrange(256)])]))
    m.w32(obj + 0x86, r.choice([0, 1, 2, 4, 8, r.randrange(-8, 16)]) & 0xFFFFFFFF)
    body = obj + OBJ_SIZE
    m.write(body + 0x1B, bytes([r.choice([0, 0x80, 0x88, 0x88, 0xC8, r.randrange(256)])]))
    m.write(body + 0x15, struct.pack('<h', r.choice([0, 1, 4, -1])))
    for k in range(8):
        m.write(obj - (8 - k) * OBJ_SIZE + 0x1B, bytes([r.choice([0, 8, 0xC8, 0x80])]))
    if r.random() < 0.7:            # crackable floor under its edges, as where the game has it
        floor = [0x44, 0x49, 0x4A, 0x4D, 0x4F, 0x50, 0x53] + list(range(0x239, 0x245))
        top = (m.u32(obj + 0x35) + 0x10) & ~0xF          # the floor's row, a little below it
        d = (top - r.randrange(0, 8) - m.u32(obj + 0x35))  # its feet just above that row
        for f in (0x2D, 0x31, 0x35):
            m.w32(obj + f, (m.u32(obj + f) + d) & 0xFFFFFFFF)
        for x in (m.u32(obj + 0x21), m.u32(obj + 0x29)):
            for dx in (-0x10, 0, 0x10):
                for dy in (0, 0x10):
                    m.call(0x036312, (x + dx) & 0xFFFFFFFF, (top + dy) & 0xFFFFFFFF, 1,
                           r.choice(floor))
                m.call(0x036312, (x + dx) & 0xFFFFFFFF, (top - 0x10) & 0xFFFFFFFF, 1,
                       r.choice([0, 0, r.randrange(0x239, 0x245)]))
    return [obj]


def s_swooper(m, r):
    """A swooper and its body, in any of its moves, about the ends of its range and of them."""
    obj, = s_enemy_near_x(m, r)
    m.w32(obj, 0xE)
    near_cam(m, r, obj, 4, 8)
    body = obj + OBJ_SIZE
    if r.random() < 0.8:                                # in view, mostly
        m.w32(body + 0x25, (m.u32(0x29F214) + r.randrange(0x10, 0x130)) & 0xFFFFFFFF)
        m.w32(body + 0x31, (m.u32(0x29F204) + r.randrange(0x10, 0xD0)) & 0xFFFFFFFF)
    m.write(body + 0x1B, bytes([r.choice([0, 0x8A, 0x8A, 0xCA, 0xCA, r.randrange(256)])]))
    m.write(body + 0x15, struct.pack('<h', r.choice([0, 1, 2, 2, 2, -1])))
    m.write(body + 0x19, bytes([r.choice([0, 0x40, 1, 1, 1, 2, 4, 8, 0x10, 0x10, 0x20, 0x42,
                                          0x44, r.randrange(256)])]))
    m.write(body + 0x7D, struct.pack('<h', r.choice([0, 1, 4, 5, 7, 7, 8, 8, 9, 0xC, 0xD, 0xF,
                                                     0x10, 0x11, -1, r.randrange(-3, 20),
                                                     r.randrange(20)])))
    m.w32(body + 0xA2, r.choice([-3, -1, 0, 1, 2, r.randrange(-8, 8)]) & 0xFFFFFFFF)
    m.w32(body + 0xA6, r.choice([-3, -1, 0, 1, 2, r.randrange(-8, 8)]) & 0xFFFFFFFF)
    m.write(obj + 0x19, bytes([r.randrange(256)]))
    m.write(obj + 0x7D, struct.pack('<h', r.randrange(0, 5)))
    bx = m.u32(body + 0x25)
    m.w32(obj + 0x6D, (bx + r.choice([-1, 0, 1] + [-50] * 9)) & 0xFFFFFFFF)
    m.w32(obj + 0x69, (bx + r.choice([-1, 0, 1] + [50] * 9)) & 0xFFFFFFFF)
    m.w32(0x29F15C, r.randrange(0, 40))
    if r.random() < 0.4:                                # X on it, so it touches him
        m.call(0x0121E9, body, 0x28A1C8 + r.randrange(60) * 0x58)
        for f in (0x21, 0x25, 0x29, 0x2D, 0x31, 0x35):
            m.w32(0x2AFE67 + f, m.u32(body + f))
        m.write(0x2AFE82, b'\0\0')
        m.w32(0x2AFE67, r.choice([3, 0x11, 0x15]))     # a state X can be hurt in
    return [obj]


def s_car(m, r):
    """A car of nine objects: driving, bouncing, wrecked, about to turn; often on the ground."""
    src, = s_walker(m, r)
    obj = OBJECTS + r.randrange(0, 23) * OBJ_SIZE
    car = obj + 4 * OBJ_SIZE
    m.write(car, bytes(m.read(src, OBJ_SIZE)))
    m.w32(obj, r.choice([2, 2, 3]))
    m.w32(car, 2)
    m.write(obj + 0x19, bytes([r.choice([0, 4, r.randrange(256)])]))
    m.write(car + 0x19, bytes([r.choice([0, 8, 0x20, 0x28, 1, 9, r.randrange(256)])]))
    m.write(car + 0x1B, bytes([r.choice([0, 0x8B, 0xAB, 0xCB, r.randrange(256)])]))
    m.write(car + 0x15, struct.pack('<h', r.choice([0, 1, 4, -1])))
    m.write(car + 0x7D, struct.pack('<h', r.choice([0, 2, 3, 5, 6, 7, -1, r.randrange(10)])))
    m.w32(car + 0x82, r.choice([-2, -1, 0, 1, 2, r.randrange(-8, 8)]) & 0xFFFFFFFF)
    m.w32(car + 0x0F, r.choice([0, 0xA, 0xB, 0xC, -1]) & 0xFFFFFFFF)
    for w in (2, 3):
        m.write(obj + w * OBJ_SIZE + 0x7B, struct.pack('<h', r.randrange(2)))
    m.w32(0x29F198, r.randrange(0, 40))
    m.w32(0x2AFE9C, (m.u32(car + 0x35) + r.choice([-1, 0, 1, r.randrange(-40, 40)]))
          & 0xFFFFFFFF)
    return [obj]


def s_foot_rider(m, r):
    """The rider on foot: dropping, walking, mounting, settling or on his script; the counters
    about each move's end, him often on the ground where the roller's state put it."""
    obj, = s_roller(m, r)
    st = r.choice([0, 1, 2, 2, 4, 4, 8, 0x10, 0x10])
    m.write(obj + 0x19, struct.pack('<H', st | r.choice([0, 0x4000, 0x8000, 0xC000])))
    ends = {4: 0x27, 8: 0xF, 0x10: 0xF}
    end = ends.get(st, 0xF)
    m.write(obj + 0x7D, struct.pack('<h', r.choice([end - 1, end, end + 1, 4, 8, 0xB, 0xC,
                                                    r.randrange(0x30)])))
    rider = obj + OBJ_SIZE
    m.write(rider + 0x7D, struct.pack('<h', r.choice([0x1E, 0x1F, 0x20, r.randrange(0x22)])))
    if r.random() < 0.5:                                # on the ground, as the roller
        for f in range(0x21, 0x39, 4):
            m.w32(rider + f, m.u32(obj + f))
    return [obj]


def s_crane(m, r):
    """A crane of 13 objects carrying its crusher: patrolling (on block boundaries), letting
    go, hauling up, wrecked; its cable's pieces shown or not."""
    rnd_cams(m, r)
    obj = OBJECTS + r.randrange(0, 19) * OBJ_SIZE
    crusher, crane = obj + 9 * OBJ_SIZE, obj + 10 * OBJ_SIZE
    m.w32(obj, 5)
    near_cam(m, r, obj, 4, 8)
    m.w32(crane + 0x25, (m.u32(0x29F214) + r.randrange(0x10, 0x130)) & 0xFFFFFFFF)
    if r.random() < 0.6:
        m.w32(crane + 0x25, (m.u32(crane + 0x25) & ~0xF) - r.choice([0, 1, -1]))          # on a block boundary
    sy = m.u32(0x29F204) + r.randrange(0x10, 0x60)
    m.w32(obj + 8, sy & 0xFFFFFFFF)
    m.w32(crane + 0x31, (sy + r.choice([0, 0, 1, -1, 0x80, 0x81, r.randrange(0, 0xA0)]))
          & 0xFFFFFFFF)
    m.call(0x0121E9, crane, 0x28A1C8 + r.randrange(60) * 0x58)
    m.write(crane + 0x1B, bytes([r.choice([0, 0x8A, 0x8A, 0xCA, r.randrange(256)])]))
    m.write(crane + 0x15, struct.pack('<h', r.choice([0, 4, 4, 4, -1])))
    m.write(crane + 0x19, bytes([r.choice([0, 0, 8, r.randrange(256)])]))
    m.write(crane + 0x7D, struct.pack('<h', r.choice([0, 3, 4, 7, 8, 0x13, 0x14, r.randrange(0x16)])))
    m.write(crane + 0x7B, struct.pack('<h', r.randrange(4)))
    m.write(crusher + 0x15, struct.pack('<h', r.choice([0, 4, 4, -1])))
    m.write(crusher + 0x19, bytes([r.choice([0, 0, 0, 1, 2, 4, 5, 6, r.randrange(256)])]))
    m.w32(crusher + 0x25, m.u32(crane + 0x25))
    m.w32(crusher + 0x31, (m.u32(crane + 0x31) + r.choice([0, 2, 0x20, 0x3F, 0x40, 0x40, 0x41, 0x41, 0x42, 0x50,
                                                             r.randrange(-4, 0x60)])) & 0xFFFFFFFF)
    m.w32(crusher + 0x86, r.choice([0, 0, 1, 3, -1]) & 0xFFFFFFFF)
    for k in range(1, 9):
        m.write(obj + k * OBJ_SIZE + 0x1B, bytes([r.choice([0, 8, 0xC8])]))
    x = m.u32(crane + 0x25)
    m.w32(obj + 0x69, (x + r.choice([-1, 0, 1, 60])) & 0xFFFFFFFF)
    m.w32(obj + 0x6D, (x + r.choice([-1, 0, 1, -60])) & 0xFFFFFFFF)
    m.write(obj + 0x7B, struct.pack('<h', r.randrange(5)))
    m.w32(0x29F134, r.randrange(0, 40))
    if r.random() < 0.6:            # patrolling onto a block boundary, over drop blocks
        m.write(crusher + 0x19, b'\0')
        m.write(crane + 0x7F, bytes([r.choice([0, 0x80])]))
        step = -1 if m.u8(crane + 0x7F) & 0x80 else 1
        x = (m.u32(0x29F214) + r.randrange(0x20, 0x120)) & ~0xF
        m.w32(crane + 0x25, (x - step) & 0xFFFFFFFF)
        m.w32(obj + 0x69, (x + 60) & 0xFFFFFFFF)
        m.w32(obj + 0x6D, (x - 60) & 0xFFFFFFFF)
        m.call(0x0121E9, crane, 0x28A1C8 + (m.u32(0x29F134) + 1) * 0x58)   # the frame it takes
        blocks = [m.u16(0x13D8A4 + 2 * i) for i in range(8)]
        b = m.u32(crane + 0x35)
        for e in (0x21, 0x29):
            for dx in (-0x10, 0, 0x10):
                for dy in range(-0x10, 0xB0, 0x10):
                    m.call(0x036312, (m.u32(crane + e) + dx) & 0xFFFFFFFF,
                           (b + dy) & 0xFFFFFFFF, 1, r.choice(blocks + [0]))
    return [obj]


def s_armoured_car(m, r):
    """An armoured car of nine objects: driving, turning (each step of it), the gunner rising
    and firing, wrecked; X ahead of it, behind it or about 0x40 behind."""
    src, = s_walker(m, r)
    obj = OBJECTS + r.randrange(0, 23) * OBJ_SIZE
    car = obj + 4 * OBJ_SIZE
    m.write(car, bytes(m.read(src, OBJ_SIZE)))
    m.w32(obj, r.choice([1, 1, 2]))
    m.w32(car, 1)
    m.write(obj + 0x19, bytes([r.choice([0, 0, 4, 4, 5, 1, 3, r.randrange(256)])]))
    m.write(car + 0x19, bytes([r.choice([0, 0, 0, 1, 2, 5, 6, 0x10, 0x11, 0x20, r.randrange(256)])]))
    m.write(car + 0x1B, bytes([r.choice([0, 0x8A, 0xAA, 0xAA, 0xAA, 0xCA, r.randrange(256)])]))
    m.write(car + 0x15, struct.pack('<h', r.choice([0, 1, 5, 5, -1])))
    m.write(car + 0x7D, struct.pack('<h', r.choice([0, 1, 2, 3, 4, 4, 5, 5, 0xA, 0xB, 0xC, -1,
                                                    r.randrange(16)])))
    m.write(car + 0x7F, bytes([r.choice([0, 0x80])]))
    m.w32(car + 0x82, r.choice([-3, -3, -2, -1, 0, 1, 2, 3, 3, r.randrange(-8, 8)]) & 0xFFFFFFFF)
    m.w32(car + 0x0F, r.choice([0, 0xA, 0xB, 0xC, -1]) & 0xFFFFFFFF)
    m.w32(car + 0x86, r.choice([0, 1, 2, 4, 8, r.randrange(-8, 8)]) & 0xFFFFFFFF)
    gunner, shot = obj + 6 * OBJ_SIZE, obj + 7 * OBJ_SIZE
    m.write(gunner + 0x7D, struct.pack('<h', r.choice([0, 2, 3, 4, 0xB, 0xC, 0xD])))
    m.write(shot + 0x1B, bytes([r.choice([0, 0x40, r.randrange(256)])]))
    for w in (2, 3, 8):
        m.write(obj + w * OBJ_SIZE + 0x7B, struct.pack('<h', r.randrange(2)))
        m.write(obj + w * OBJ_SIZE + 0x7D, struct.pack('<h', r.randrange(2)))
    m.w32(0x29F198, r.randrange(0, 40))
    if r.random() < 0.15:         # seeds whose first roll is 64 (mod 128; he stays down) or a
        m.seed = r.choice([126704, 2890435, 3143843, 3397251,      # multiple of 128 (he rises)
                           3017139, 3270547, 3523955, 3777363, 6541094, 6794502, 7047910, 7301318])
    x = m.u32(car + 0x25)
    x = x - (1 << 32) if x & 0x80000000 else x
    near = r.random() < 0.3       # X just where the car decides to turn, or the turret to move
    if near:
        m.write(car + 0x7D, struct.pack('<h', r.choice([4, 5, 9])))
        m.write(car + 0x19, bytes([r.choice([0, 0x10])]))
        m.write(obj + 0x19, bytes([r.choice([0, 4])]))
    if near and r.random() < 0.6:                     # 0x40 or 0x41 behind it
        dx = r.choice([0x40, 0x41]) * (1 if m.u8(car + 0x7F) & 0x80 else -1)
    else:
        dx = r.choice([-0x41, -0x40, 0x40, 0x41, -1, 0, 1, r.randrange(-0x60, 0x60),
                       m.u32(car + 0x21) - x, m.u32(car + 0x29) - x,
                       m.u32(car + 0x21) - x, m.u32(car + 0x29) - x])
    m.w32(0x2AFE8C, (x + dx) & 0xFFFFFFFF)
    m.w32(0x2AFE9C, (m.u32(car + 0x35) + r.choice([-1, 0, 1, r.randrange(-40, 40)]))
          & 0xFFFFFFFF)
    return [obj]


def s_wall_cannon(m, r):
    """A wall cannon of four objects (type 0x1A, or 0x67 in a wall that opens): appearing,
    rising, the hatch opening and shutting, recoiling, settling, at any step of its script
    (0-17), destroyed, and the wall opening at any of its steps."""
    src, = s_walker(m, r)
    obj = OBJECTS + r.randrange(0, 27) * OBJ_SIZE
    body, barrel, recoil = obj + OBJ_SIZE, obj + 2 * OBJ_SIZE, obj + 3 * OBJ_SIZE
    m.write(body, bytes(m.read(src, OBJ_SIZE)))
    for p in (obj, barrel, recoil):
        m.write(p, bytes(m.read(src, OBJ_SIZE)))
        m.write(p + 0x7B, bytes(r.randrange(256) for _ in range(4)))
    m.w32(obj, r.choice([0x1A, 0x67]))
    m.w32(body, 0x1A)
    cx, cy = m.u32(0x29F214), m.u32(0x29F204)
    for f, base in ((0x3D, cx), (0x45, cy), (0x04, cx), (0x08, cy), (0x6D, cx), (0x75, cy),
                    (0x39, cx)):
        m.w32(obj + f, (base + r.randrange(0, 0xC0)) & 0xFFFFFFFF)
    m.w32(obj + 0x21, (cx + r.randrange(0x20, 0xC0)) & 0xFFFFFFFF)
    m.w32(obj + 0x29, (cx + r.randrange(0x20, 0xC0)) & 0xFFFFFFFF)
    m.w32(obj + 0x2D, (cy + r.randrange(0, 0x60)) & 0xFFFFFFFF)
    m.w32(obj + 0xA2, r.randrange(1, 4))
    m.write(obj + 0x1B, bytes([r.choice([0x40, 0x48, 0xC8, 0, r.randrange(256)])]))
    m.write(body + 0x1B, bytes([r.choice([0, 0x8A, 0x8A, 0x8A, 0x8A, 0x88, 0x80, r.randrange(256)])]))
    m.write(body + 0x15, struct.pack('<h', r.choice([0, 1, 0x10, 0x10, 0x10, -1])))
    m.write(body + 0x19, bytes([r.choice([0, 0, 0, 0, 0, 0, 1, 2, 4, 8, 0x10, 0x12,
                                          r.randrange(256)])]))
    m.write(body + 0x7B, struct.pack('<h', r.choice([0, 2, 3, 5, 6, r.randrange(-2, 8)])))
    m.write(body + 0x7D, struct.pack('<h', r.choice([0, 3, 4, 5, r.randrange(-2, 8)])))
    m.write(obj + 0x7B, struct.pack('<h', r.choice([0, 1, 2])))
    m.write(obj + 0x7D, struct.pack('<h', r.choice([0, 1, 3, 4, 5, -1, 27, 31, 35,
                                                   4 * r.randrange(9) + r.randrange(4),
                                                   4 * r.randrange(9) + r.randrange(4)])))
    m.write(barrel + 0x7D, struct.pack('<h', r.choice([0, 2, 3, 4, 5, 6, -1])))
    m.write(recoil + 0x7D, struct.pack('<h', r.choice([0, 1, 2, -1])))
    m.w32(obj + 0xB1, r.randrange(18))           # a step of its script
    m.write(obj + 0xB9, bytes([r.choice([0, 0, 1, r.randrange(4)]), 0]))
    m.w32(0x29F188, r.randrange(0, 40))
    # half the time, one of its states just as it's about to end
    mode = r.choice(['rise', 'open', 'shut', 'recoil', 'settle', 'shake', 'wall', None, None])
    if mode is None:
        return [obj]
    m.write(body + 0x1B, bytes([0x8A]))
    m.write(body + 0x15, struct.pack('<h', 0x10))
    w16 = lambda a, *v: m.write(a, struct.pack('<h', r.choice(v)))
    if mode == 'rise':
        m.write(body + 0x19, bytes([1]))
        w16(body + 0x7D, 3, 4, 5)
    elif mode in ('open', 'shut'):
        m.write(body + 0x19, bytes([2 if mode == 'open' else 0x10]))
        w16(obj + 0x7D, 3, 4, 5) if mode == 'open' else w16(obj + 0x7D, -1, 0, 1)
    elif mode == 'recoil':
        m.write(body + 0x19, bytes([4]))
        w16(barrel + 0x7D, 2, 3, 4, 5, 6)
    elif mode == 'settle':
        m.write(body + 0x19, bytes([8]))
        w16(barrel + 0x7D, -1, 0, 1)
        w16(recoil + 0x7D, -1, 0, 1)
    elif mode == 'shake':                         # the script's command 8 (step 8 or 12)
        m.write(body + 0x19, bytes([0]))
        m.w32(obj + 0xB1, r.choice([8, 12]))
        m.write(obj + 0xB9, bytes([0, 0]))
        w16(body + 0x7B, 2, 3, 4, 5, 6)
    else:                                         # the wall opening, at a step where it widens
        m.w32(obj, 0x67)
        m.write(body + 0x15, struct.pack('<h', 0))
        m.write(body + 0x1B, bytes([r.choice([0x80, 0x88])]))
        m.write(obj + 0x1B, bytes([0x40]))
        w16(obj + 0x7D, *[4 * k - 1 for k in range(10)])
    return [obj]


_seeds = {}


def rand_seeds(test, n=6):
    """Seeds for the game's rand whose first rolls (a list of 4) pass test; found once."""
    if test not in _seeds:
        found, s = [], 0
        while len(found) < n:
            s += 7919
            v, rolls = s, []
            for _ in range(4):
                v = (v * 0x41C64E6D + 0x3039) & 0xFFFFFFFF
                rolls.append((v >> 16) & 0x7FFF)
            if test(rolls):
                found.append(s)
        _seeds[test] = found
    return _seeds[test]


ROLL_SHOT = lambda rolls: rolls[0] % 0x46 == 0
ROLL_BURST = lambda rolls: rolls[0] % 0x1E == 0
ROLL_SENT = lambda rolls: rolls[0] & 0xFF == 0


def s_midboss(m, r):
    """The intro's mid-boss (enemy 7 or 8, 21 objects): waiting for X at its arena, the camera
    sliding, appearing, dropping in, fighting (bobbing, hit, firing each kind of shot), and
    each step of its crash through the floor; X under it or not."""
    obj = OBJECTS + r.randrange(0, 12) * OBJ_SIZE
    body = obj + OBJ_SIZE
    rnd_cams(m, r)
    m.write(obj, bytes(r.randrange(256) for _ in range(21 * OBJ_SIZE)))
    m.w32(obj, r.choice([7, 8]))
    spot = r.choice([0, 0, 1, 1, 2])
    m.write(body + 0x19, bytes([r.choice([0, spot + 1, spot + 1]) | r.choice([0, 0x10, 0x10, 0x20])]))
    m.write(body + 0x1A, bytes([r.choice([0, r.randrange(256)])]))
    ax = (0xA70, 0xCF0, 0xA70)[spot]                 # its arena's x
    m.w32(0x29F214, (ax - r.randrange(0x40, 0x100)) & 0xFFFFFFFF)   # the camera there
    m.w32(0x29F204, r.randrange(0, 0x100))
    m.write(0x82AD4, struct.pack('<h', r.choice([0, 0, 1])))
    for f, v in ((0x04, ax + r.randrange(-0x40, 0x40)), (0x08, r.randrange(0x60, 0x120)),
                 (0x71, r.randrange(0x60, 0x120)), (0x75, r.randrange(0x60, 0x120))):
        m.w32(obj + f, v & 0xFFFFFFFF)
    bx, by = ax + r.randrange(-0x40, 0x40), r.randrange(0x40, 0x140)
    m.w32(body + 0x25, bx)
    m.w32(body + 0x31, by)
    m.call(0x0121E9, body, 0x28A1C8 + r.randrange(60) * 0x58)
    m.w32(body + 0x82, r.randrange(-3, 4) & 0xFFFFFFFF)
    m.w32(body + 0x86, r.randrange(-3, 4) & 0xFFFFFFFF)
    phase = r.choice(['wait', 'wait', 'fight', 'fight', 'fight', 'beaten', 'beaten', 'beaten'])
    if phase == 'wait':
        m.write(body + 0x1B, bytes([r.choice([0, 0x40, 0x08])]))
        m.write(body + 0x7B, struct.pack('<h', r.choice([0, 0, 1, 1, 2])))
        m.w32(body + 0x31, (m.u32(obj + 8) + r.choice([-4, -2, -1, 0, 1])) & 0xFFFFFFFF)
        px = ax + r.choice([-1, 0, 0x10, 0x20, 0x21, r.randrange(-0x40, 0x60)])
    else:
        m.write(body + 0x1B, bytes([r.choice([0x8A, 0xAA, 0x8B, 0xCA])]))
        px = bx + r.randrange(-0x30, 0x30)
    if phase == 'fight':
        w = r.choice([1, 2, 3, 0x10, 0x20])
        m.w32(body + 0x0F, w)
        m.write(body + 0x15, struct.pack('<h', r.choice([w, w, w - 1, 0])))
        m.write(body + 0x7B, struct.pack('<h', r.choice([0, 3, 4, 5])))
        m.write(body + 0xB0, bytes([r.randrange(2)]))
        m.w32(body + 0x31, (m.u32(obj + r.choice([0x71, 0x75])) + r.choice([-1, 0, 1])) & 0xFFFFFFFF)
        for p, flags in ((2, [0, 0x40]), (3, [0, 0x40]), (0x12, [0, 0x40]), (0x14, [0, 0x40])):
            m.write(obj + p * OBJ_SIZE + 0x1B, bytes([r.choice(flags)]))
        m.write(obj + 3 * OBJ_SIZE + 0x7B, struct.pack('<h', r.choice([0, 0, 1, 0xA])))
        roll = r.choice([None, None, ROLL_SHOT, ROLL_BURST, ROLL_SENT])
        if roll:
            m.seed = r.choice(rand_seeds(roll))
    elif phase == 'beaten':
        es = r.randrange(0, 40)
        m.w32(0x29F168, es)
        m.write(body + 0x7D, struct.pack('<h', r.choice([0, 1, 2, 3, 4, 5, 5, 6, -1])))
        if r.random() < 0.7 and over_floor(m, r, body, 4):      # about to land
            m.call(0x0121E9, body, 0x28A1C8 + (es + r.randrange(3)) * 0x58)
            bx, by = m.u32(body + 0x25), m.u32(body + 0x31)
            m.write(body + 0x7D, struct.pack('<h', r.choice([0, 2, 3, 4])))
        m.w32(body + 0x0F, r.choice([0, 0, -1]) & 0xFFFFFFFF)
        m.write(body + 0x7B, struct.pack('<h', r.choice([0, 3, 4, 5])))
        m.w32(body + 0x86, r.choice([0, 2, 4, -5]) & 0xFFFFFFFF)
    m.w32(0x2AFE8C, px & 0xFFFFFFFF)
    m.w32(0x2AFE98, (m.u32(body + 0x2D) + r.choice([-1, 0, 1, 0x10, -0x20])) & 0xFFFFFFFF)
    if phase == 'beaten' and r.random() < 0.5:     # X under it, his box in its
        px, py = m.u32(body + 0x25), m.u32(body + 0x31)
        m.w32(0x2AFE8C, px)
        m.w32(0x2AFE98, py)
        for f, d in ((0x21, -8), (0x29, 8), (0x2D, -0x10), (0x35, 0x10)):
            m.w32(0x2AFE67 + f, (px if f < 0x2D else py) + d & 0xFFFFFFFF)
    m.write(0x2AFE7C, struct.pack('<h', 0x10))
    if phase != 'beaten':
        m.w32(0x29F168, r.randrange(0, 40))
    return [obj]


def s_battleship(m, r):
    """The battleship (enemy 0x13, its group of 37): X before or past its spot, the camera
    sliding there, loading, rising, sinking, afloat, keeping up with X, its hatch in each
    state, each step of its script, the cars and Vile in and out of use; its engine sound
    there or not."""
    rnd_cams(m, r)
    obj = OBJECTS + r.randrange(0, 4) * OBJ_SIZE
    ship, hatch, deck = obj, obj + OBJ_SIZE, obj + 2 * OBJ_SIZE
    m.write(obj, bytes(r.randrange(256) for _ in range(3 * OBJ_SIZE)))
    m.w32(obj, 0x13)
    cx, cy = m.u32(0x29F214), m.u32(0x29F204)
    sx = cx + r.randrange(-0x40, 0x100)
    m.w32(ship + 4, sx & 0xFFFFFFFF)
    m.w32(0x2AFE8C, (sx + r.choice([-1, 0, 1, 0x20, -0x20])) & 0xFFFFFFFF)
    m.w32(0x29F214, (sx + r.choice([-1, 0, 1, -0x20])) & 0xFFFFFFFF)
    m.write(0x82AD4, struct.pack('<h', r.choice([0, 0, 1])))
    m.write(ship + 0x1B, bytes([r.choice([0, 0x80, 0x80, 0x80, 0xC0, r.randrange(256)])]))
    m.write(ship + 0x19, bytes([r.choice([0, 0, 0, 1, 2, 4, 4, 8, 0x44, 0x84, 0xC4,
                                          r.randrange(256)])]))
    m.write(ship + 0x1A, bytes([r.choice([0, 1, 0x80])]))
    m.write(ship + 0x7B, struct.pack('<h', r.choice([0, 0, 1, 2, 3])))
    m.write(ship + 0x7D, struct.pack('<h', r.choice([0, 1, 0xE, 0xF, 0x10])))
    m.w32(ship + 0x31, r.choice([0, 1, 0x4E, 0x4F, 0x50, 0x51, -1]) & 0xFFFFFFFF)
    m.w32(ship + 0x25, (cx + r.choice([-9, -8, 0, 7, 8, 9, r.randrange(-0x200, 0x200)]))
          & 0xFFFFFFFF)
    m.w32(ship + 0xA2, r.choice([-4, -3, 0, 3, 4]) & 0xFFFFFFFF)
    m.w32(ship + 0xB1, r.randrange(39))          # a step of its script
    m.write(ship + 0xB9, bytes([0, 0]))
    m.write(hatch + 0x19, bytes([r.choice([0, 0, 0, 1, 2, 4, 8, 0x10, 0x20, r.randrange(256)])]))
    m.write(hatch + 0x1C, bytes([r.choice([0, 8])]))
    for p in (hatch, deck):
        m.w32(p + 0xA6, r.choice([-1, 0, 1, 0x2F, 0x30, 0x31, 0x3F, 0x40, 0x41]) & 0xFFFFFFFF)
    car_size = m.u32(0x83086)
    m.w32(0x2B262C, r.randrange(3))
    for i in range(3):
        c = obj + (3 + i * car_size) * OBJ_SIZE
        m.write(c + 0x19, bytes([r.choice([0, 2, 4, r.randrange(256)])]))
        m.write(c + 0x1A, bytes([r.choice([0, 0x80])]))
        m.write(c + 0x1B, bytes([r.choice([0, 0x40])]))
    vile = obj + (3 + 3 * car_size) * OBJ_SIZE
    ride = vile + m.u32(0x830DE) * OBJ_SIZE
    for p in (vile, ride):
        m.write(p + 0x19, bytes([r.randrange(256)]))
        m.write(p + 0x80, bytes([r.randrange(256)]))
    m.write(0x13CE9E, struct.pack('<h', r.choice([0, 1])))
    m.w32(0x13CEA0, r.choice([0, 7, 8, 9]))
    m.w32(0x29F154, r.randrange(0, 40))
    mode = r.choice(['script', 'script', 'script', 'slide', 'hatch', None, None])
    if mode == 'script':                         # a step of its script, nothing else going
        if r.random() < 0.5:                     # a step for each of its 17 commands
            m.w32(ship + 0xB1, r.choice([32, 7, 9, 0, 15, 17, 18, 8, 8, 8, 3, 16, 19, 22, 23,
                                         12, 26, 28, 6]))
        m.write(ship + 0x1B, bytes([0x80]))
        m.write(ship + 0x19, bytes([r.choice([0, 4, 0x40, 0x80])]))
        m.write(hatch + 0x19, bytes([0]))
        m.write(0x82AD4, struct.pack('<h', r.choice([0, 0, 1])))
        m.w32(ship + 0x25, (m.u32(0x29F214) + r.choice([-9, -8, -1, 0, 1, 7, 8, 9])) & 0xFFFFFFFF)
        for p in (vile, ride):
            m.write(p + 0x80, bytes([r.choice([0, 1, 4, 5, 0xFF])]))
        for i in range(3):
            c = obj + (3 + i * car_size) * OBJ_SIZE
            m.write(c + 0x1A, bytes([r.choice([0, 0, 0x80])]))
            m.write(c + 0x1B, bytes([r.choice([0, 0, 0x40])]))
        if m.u32(ship + 0xB1) == 8:              # command 8: to the camera, just about there
            m.write(0x82AD4, struct.pack('<h', 0))
            m.w32(ship + 0xA2, 0)                # (it moves before its script runs)
            m.w32(ship + 0x25, (m.u32(0x29F214) + r.choice([-9, -8, -7, 7, 8, 9])) & 0xFFFFFFFF)
    elif mode == 'hatch':                        # the hatch at the end of a move
        m.write(ship + 0x1B, bytes([0x80]))
        m.write(ship + 0x19, bytes([r.choice([0, 4, 0x40, 0x80])]))
        hs = r.choice([1, 2, 4, 8, 0x10, 0x20])
        m.write(hatch + 0x19, bytes([hs]))
        aim = {1: [0x2F, 0x30], 2: [0, 1], 0x10: [0x3F, 0x40], 0x20: [0x30, 0x31]}.get(hs, [0])
        m.w32(hatch + 0xA6, r.choice(aim))
        m.w32(deck + 0xA6, r.choice(aim))
    elif mode == 'slide':                        # the camera sliding to it: the screen shakes
        m.write(ship + 0x1B, bytes([0]))
        m.write(ship + 0x19, bytes([1]))
        m.write(0x82AD4, struct.pack('<h', 1))
        m.w32(0x2AFE8C, (sx + 1) & 0xFFFFFFFF)
        m.write(ship + 0x7D, struct.pack('<h', r.choice([0, 0, 1, 0xF])))
    return [obj]


def s_breaking_floor(m, r):
    """A breaking floor: waiting for X (him about its range and its top), puffing, crumbling,
    breaking out of the map or falling; its blocks and edge blocks seeded where it looks."""
    rnd_cams(m, r)
    obj = OBJECTS + r.randrange(0, 30) * OBJ_SIZE
    m.write(obj, bytes(r.randrange(256) for _ in range(3 * OBJ_SIZE)))
    m.w32(obj, 0xD)
    cx, cy = m.u32(0x29F214), m.u32(0x29F204)
    sx = (cx + r.randrange(0x20, 0x100)) & ~0xF
    sy = (cy + r.randrange(0x20, 0xA0)) & ~0xF
    m.w32(obj + 4, sx & 0xFFFFFFFF)
    m.w32(obj + 8, sy & 0xFFFFFFFF)
    m.write(obj + 0x1B, bytes([r.choice([0, 0, 0x80, 0x88, r.randrange(256)])]))
    m.write(obj + 0x7B, struct.pack('<h', r.choice([0, 0, 1, 0x17, 0x18, 0x18, 0x19, 0x23, 0x24,
                                                    0x24, 0x25, 0x30, -1])))
    m.write(obj + 0x7D, struct.pack('<h', r.choice([0, 1, 1, 2])))
    px = sx + r.randrange(-0x20, 0x40)
    m.w32(0x2AFE8C, px & 0xFFFFFFFF)
    m.w32(obj + 0x6D, (px + r.choice([-1, 0, 1, -20])) & 0xFFFFFFFF)
    m.w32(obj + 0x69, (px + r.choice([-1, 0, 1, 20])) & 0xFFFFFFFF)
    m.w32(0x2AFE98, (sy + r.choice([-1, 0, 1, -0x20])) & 0xFFFFFFFF)
    m.write(0x2AFEE7, bytes([r.choice([0, 0, 0x20, 0x40, 1, 0x1F])]))
    m.w32(0x29F168, r.randrange(0, 40))
    for i in range(3):
        m.call(0x0121E9, obj + i * OBJ_SIZE, 0x28A1C8 + r.randrange(60) * 0x58)
    # its blocks where it puffs and crumbles, and the blocks its edges are patched from
    breaks = [m.u16(0x13E6E8 + 2 * i) for i in range(12)]
    lefts = [m.u16(0x13E700 + 6 * i) for i in range(14)]
    rights = [m.u16(0x13E754 + 6 * i) for i in range(16)]
    for y in range(sy - 0x10, sy + 0x60, 0x10):
        for x, kinds in ((sx - 0x10, lefts + breaks), (sx, breaks), (sx + 0x10, breaks),
                         (sx + 0x20, rights + breaks), (sx + 0x30, breaks)):
            if r.random() < 0.7:
                m.call(0x036312, x & 0xFFFFFFFF, y & 0xFFFFFFFF, 1, r.choice(kinds + [0]))
    return [obj]


def s_x_hurt(m, r):
    m.write(0x2AFE67, bytes(r.randrange(256) for _ in range(OBJ_SIZE)))
    m.write(0x2AFEE0, struct.pack('<h', r.choice([0, 1, 2, 0x2F, 0x30, 0x3D, 0x3E, 0x40,
                                                   r.randrange(-2, 0x42)])))
    m.write(0x2AF790, bytes([r.randrange(256)]))
    m.write(0x82ACB, bytes([r.randrange(256)]))
    return []


# routines checked on another stage than --stage's: where their map blocks do something
STAGE = {'enemy_06_crusher': 2, 'enemy_05_crane': 2}     # cracking floor, drop blocks

STATES = {
    'object_05_crusher_dust': s_type, 'object_08_shot_stopped': s_type, 'object_0E_ride_armor_dust': s_type,
    'object_0F_stun_field': s_block, 'object_10_gun_volt_shell': s_type, 'object_1D_gun_volt_flash': s_type,
    'object_1E_gun_volt_trail': s_type, 'object_11_gun_volt_floor_shot': s_type, 'object_12_ground_spark_shot': s_type,
    'object_15_tortoise_smoke': s_type, 'object_16_hotarion_trail': s_type, 'object_17_ray_bit_bolt': s_type,
    'object_18_batton_ring': s_type, 'object_19_snowball_mark': s_type, 'object_1A_snowball_piece': s_type,
    'object_1B_snow_shooter_shot': s_shot_at_x, 'object_1F_grenade_explosion': s_shot_at_x, 'object_20_metall_shot': s_far_x,
    'object_25_planty_seedling': s_type, 'object_26_crag_man_rock': s_type, 'object_27_crag_man_rock_thrown': s_far_x,
    'object_28_debris_falling': s_type, 'object_29_wall_cannon_wave': s_type, 'object_2A_slide_cannon_shot': s_type,
    'object_2B_ray_trap_ray': s_small_aim, 'object_2C_ray_trap_ray_end': s_type, 'object_2D_cart_landing': s_type,
    'object_36_nothing': s_type, 'object_37_chameleon_ceiling_spike': s_type, 'object_38_chameleon_dart': s_type,
    'object_39_scrap_robo_shot': s_type, 'object_3A_factory_fire_spark': s_type,
    'object_3B_factory_fire_piece': s_type, 'object_3C_lava_steam': s_type, 'object_3D_armadillo_shot': s_type,
    'object_3E_leaf': s_zigzag, 'object_3F_oil_flame': s_zigzag,
    'enemy_04_shot': s_enemy_near_x, 'enemy_0A_falling_piece': s_enemy_near_x,
    'enemy_09_missile': s_enemy_near_x, 'enemy_00_spiky': s_walker,
    'enemy_02_car': s_car, 'enemy_06_crusher': s_crusher, 'enemy_0E_jamminger': s_swooper, 'enemy_0B_falling_block': s_falling_block, 'enemy_12_ball_de_voux': s_roller,
    'enemy_11_roller_rider': s_foot_rider,
    'enemy_05_crane': s_crane, 'enemy_0D_breaking_floor': s_breaking_floor,
    'enemy_01_gun_car': s_armoured_car, 'enemy_1A_gun_volt': s_wall_cannon,
    'enemy_07_bee_blader': s_midboss, 'enemy_13_battleship': s_battleship, 'enemy_0F_bomb_been': s_bomber,
    'object_14_tortoise_grenade': s_grenade, 'object_24_capsule_drop_2': s_type,
    'object_33_penguin_ice_bouncing': s_breaking_shot, 'object_30_octopus_missile': s_missile,
    'object_34_penguin_ice_flying': s_breaking_shot, 'object_35_penguin_breath': s_shot_at_x,
    'object_31_octopus_missile_puff': s_type, 'object_32_sea_attacker_missile': s_far_x,
    'object_21_gulpfer_burst_1': s_type, 'object_22_gulpfer_burst_2': s_type, 'object_23_capsule_drop': s_type, 'object_1C_snow_shooter_puff': s_type,
    'item_update': s_item, 'object_13_turn_cannon_shot': s_shot_at_x, 'object_2E_torpedo_trail': s_type, 'object_2F_buster_mark': s_type,
    'object_00_explosion': s_type, 'object_02_debris_turning': s_type, 'object_03_debris_flickering': s_type,
    'buster_shot_update': s_shot, 'player_hurt': s_x_hurt, 'scripted_group_update': s_group, 'bomb_update': s_enemy,
    'effect_rider_update': s_rider, 'energy_pickup_update': s_pickup,
    'sprite_list_4': s_sprite_list, 'meter_draw': s_meter,
    'object_01_debris': s_type, 'object_04_smoke': s_type, 'object_06_missile_trail': s_type,
    'object_07_piece_landing': s_type,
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
    ap.add_argument('-w', dest='why', action='store_true', help='say why states were skipped')
    ap.add_argument('--stage', type=int, default=3, help='the stage loaded for the state')
    o = ap.parse_args()
    lib = build()
    m = Machine().boot()
    booted = m.snapshot()
    bases = {}
    def stage_base(n):
        """The state after the game's own loaders have loaded stage n."""
        if n not in bases:
            m.restore(booted)
            m.call(m.u32(m.sym('stage_load_maps') + 4 * n))
            m.call(m.u32(m.sym('stage_load_sprites') + 4 * n))
            bases[n] = m.snapshot()
        return bases[n]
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
        skipped = 0
        for t in range(o.n):
            m.restore(stage_base(STAGE.get(name, o.stage)))
            args = STATES[name](m, r)
            seed = m.__dict__.pop('seed', None)     # a state maker can ask for one
            m.w32(RAND_SEED, r.getrandbits(32) if seed is None else seed)  # rand varies by state
            before = m.snapshot()
            if os.environ.get('RIG_TRACE') == str(t):      # the original's path, for debugging
                from unicorn import UC_HOOK_CODE
                seen = []
                m.uc.hook_add(UC_HOOK_CODE, lambda uc, a, sz, ud: seen.append(a),
                              begin=addr, end=addr + 0x1000)
            try:
                eax = m.call(addr, *args)
            except Stop as e:       # a state the game never makes: the original can't run it
                if o.why:
                    print("    skipped:", e)
                skipped += 1
                continue
            want = m.snapshot()
            if os.environ.get('RIG_TRACE') == str(t):
                print('    the original ran:', ' '.join('%06X' % a for a in sorted(set(seen))))
            ctypes.memmove(mem, before, MEM_SIZE)
            stack.value = m.esp0 - 4 * (len(args) + 1)   # m.call's: the return address there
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
                if os.environ.get('RIG_DUMP'):
                    a = args[0]
                    for f in (0x19, 0x1B, 0x7B, 0x7D):
                        print('    obj +%#x: %s' % (f, before[a + f:a + f + 2].hex(' ')))
                print('    at %#x: original %s, C %s (before %s)' % (
                    at, want[at:at + 8].hex(' '), got[at:at + 8].hex(' '),
                    before[at:at + 8].hex(' ')))
            else:
                print('    returns: original %#x, C %#x' % (eax, got_eax))
        elif skipped > o.n // 10:
            failed += 1
            print('%-20s %d of %d states the original could not run: fix its state maker'
                  % (name, skipped, o.n))
        else:
            print('%-20s ok (%d checks%s)' % (name, o.n - skipped,
                                               ', %d states skipped' % skipped if skipped else ''))
    sys.exit(1 if failed else 0)


if __name__ == '__main__':
    main()
