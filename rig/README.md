Test rig
========

Runs the original game's code on an emulated 386 ([Unicorn](https://www.unicorn-engine.org/),
`pip install unicorn`) from your `gamefiles/MMXRUN.EXE`, and checks the C versions of its
routines (`game/`) against it.

```
python3 rig/verify.py            # every converted routine, 100 states each
python3 rig/verify.py -n 1000 hitbox_collide
python3 rig/try_stage.py 3       # load a stage with the game's own loaders
```

How it works
------------

`machine.py` puts the game's two objects at their own addresses (code 0x10000, data 0x80000),
with the fixups applied and the bss zeroed, so addresses are the ones in `decomp/symbols.txt`.
Segments are flat, as under DOS/4GW. `boot()` runs the start of `main`, which points the
layers and frame tables at their memory, then `load_common_assets` (X's sprites and the shared
sounds), as the game does at start-up.

The Watcom C library routines the game calls (`fopen`, `fread`, `fseek`, `memset`, ...) are not
run: Python does them at their entry points (files come from the game folder, in any letter
case). Port reads and writes and interrupts are logged; the VGA status port alternates its
retrace bit so waits end. Sound (AIL), the timer and the keyboard aren't emulated yet.

`verify.py` builds `game/*.c` into `build/libmmxgame.so` and, for each routine in the
`ROUTINES` list of `game/mmx.h`: loads a stage with the game's own code, makes a state for the
routine (random objects, frames, arguments, palette sets, map positions, in and out of range),
runs the original, runs the C on a copy of the same memory, and compares all 4 MB and the
result. The first difference is printed with the bytes before and after. A routine needs a state
maker in `verify.py` (`STATES`) to be checked.

`try_stage.py N` runs `stage_load_maps[N]` and `stage_load_sprites[N]` and checks the blocks
the game made against `tools/unpack.py`'s reading of the BLS file. All 13 stages match.

The game keeps a stage's blocks for mode X: 512 bytes a block, four planes (x mod 4) of 0x80;
each row of a plane is 4 mask bytes (0 drawn, 0xFF transparent) and then 4 colour bytes.

Next
----

- The timer, keyboard and VGA, to run whole frames of the game rather than single routines,
  with input scripts and screenshots, as in mmdos-duo's rig.
- States from real play: record the arguments and memory at each call of a routine while the
  game runs, and check the C on those as well as on random ones.
