"""Load a stage with the game's own loaders on the emulated CPU, and check what they made.

  python3 rig/try_stage.py [stage 0-12]

Runs stage_load_maps[n] and stage_load_sprites[n] from a fresh machine, then compares the blocks
of layer 1 in the game's memory with tools/unpack.py's reading of the same BLS file.
"""
import os, struct, sys, time
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
from machine import Machine, ROOT
sys.path.insert(0, os.path.join(ROOT, 'tools'))
from unpack import unpack
import show

NAMES = ['STG0', 'STG1', 'STG2', 'STG3', 'STG4', 'STG5', 'STG6', 'STG7', 'STG8',
         'BOS0', 'BOS1', 'BOS2', 'BOS3']


def planar(block):
    """A 16x16 block as the game keeps it for mode X: four planes (x % 4) of 0x80 bytes; in a
    plane, each row is 4 mask bytes (0 drawn, 0xFF transparent) and then 4 colour bytes."""
    out = bytearray(512)
    for i, c in enumerate(block):
        r, x = divmod(i, 16)
        at = (x % 4) * 0x80 + r * 8 + x // 4
        out[at] = 0 if c else 0xFF
        out[at + 4] = c
    return bytes(out)


def main():
    n = int(sys.argv[1]) if len(sys.argv) > 1 else 0
    m = Machine().boot()
    maps = m.u32(m.sym('stage_load_maps') + 4 * n)
    sprites = m.u32(m.sym('stage_load_sprites') + 4 * n)
    t = time.time()
    m.call(maps)
    m.call(sprites)
    print('stage %d (%s) loaded in %.1f s; %d port writes, %d interrupts' % (
        n, NAMES[n], time.time() - t, sum(1 for l in m.log if l[0] == 'out'),
        sum(1 for l in m.log if l[0] == 'int')))
    # layer 1: its record, then its blocks (the record's first dword)
    rec = m.u32(m.sym('layer_table') + 4)
    blocks_at = m.u32(rec)
    bls = show.find(os.path.join(m.gamedir, 'LVL', NAMES[n] + 'L1.BLS'))
    blocks = show.read_bls(unpack(open(bls, 'rb').read()))[0]
    got = m.read(blocks_at, 512 * len(blocks))
    same = got == b''.join(planar(b) for b in blocks)
    print('layer 1: %d blocks at %#x, %s tools/unpack.py' % (len(blocks), blocks_at,
          'the same as' if same else 'DIFFERENT from'))
    sys.exit(0 if same else 1)


if __name__ == '__main__':
    main()
