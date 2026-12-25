Test rig
========

Runs the original game's code on an emulated 386 ([Unicorn](https://www.unicorn-engine.org/),
`pip install unicorn`) from your `gamefiles/MMXRUN.EXE`, and checks the C versions of its
routines (`game/`) against it.

```
python3 rig/run.py -f 2040 -i tests/highway.txt -s shots -e 60   # play: screenshots in shots/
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
sounds), as the game does at start-up. `verify.py` and `try_stage.py` use this; `run.py`
runs the whole game instead.

The Watcom C library routines the game calls (`fopen`, `fread`, `fseek`, `memset`, ...) are not
run: Python does them at their entry points (files come from the game folder, in any letter
case). Port reads and writes and interrupts are logged; the VGA status port alternates its
retrace bit so waits end. Sound (AIL), the timer and the keyboard
are only there in `run.py`.

`verify.py` builds `game/*.c` into `build/libmmxgame.so` and, for each routine in the
`ROUTINES` list of `game/mmx.h`: loads a stage with the game's own code, makes a state for the
routine (random objects, frames, arguments, palette sets, map positions, in and out of range),
runs the original, runs the C on a copy of the same memory, and compares all 4 MB and the
result. The first difference is printed with the bytes before and after. A routine needs a state
maker in `verify.py` (`STATES`) to be checked. A state the original itself can't run (it reads
unmapped memory, or loops) is one the game never makes, and is skipped; more than one in ten
skipped fails the routine, as its state maker needs fixing (`-w` says where each stopped).
A routine whose map blocks only do something on one stage is checked on that stage (`STAGE`).
Each state gets its own seed for the game's `rand`, so a routine's rolls come up all ways.
`RIG_DUMP=1` prints a failing state's main fields (state, flags, timer, steps), and
`RIG_TRACE=<check>` the addresses the original ran in that check. A state maker can ask for
its own `rand` seed (`m.seed`).

`try_stage.py N` runs `stage_load_maps[N]` and `stage_load_sprites[N]` and checks the blocks
the game made against `tools/unpack.py`'s reading of the BLS file. All 13 stages match.

The game keeps a stage's blocks for mode X: 512 bytes a block, four planes (x mod 4) of 0x80;
each row of a plane is 4 mask bytes (0 drawn, 0xFF transparent) and then 4 colour bytes.

Whole frames: `run.py`
----------------------

Runs the game from `main`: the legal screen, the logos, the intro story, the title menu and the
stages, with input from a script. 30 seconds of game time take about 15 s.

| Option | |
|---|---|
| `-f N` | frames to run (60 a second of game time), default 600 |
| `-i FILE` | input script: `<frame> down\|up\|tap <key>` a line, `#` comments; a tap holds the key 8 frames |
| `-s DIR` | screenshots (PNG) into DIR; they come from your game files, so keep them out of the repo |
| `-e N` | a screenshot every N frames (default 60), and one at the end |
| `-A FILE` | the sound log: a line per sound effect and song event (`frame ms event details`) |
| `-W FILE` | the sound effects as a WAV (8-bit, 11025 Hz, mono); made from your files, keep it out of the repo |
| `-c` | the converted C routines (`game/`) in place of the original |
| `-v` | check them: each call runs the original first, then the C from the same state, and all memory is compared (but the stack below the call) and the result for routines that return one. The run carries on from the original's result, so it is the same run as without `-v` |
| `-n N` | with `-v`: the calls of each routine checked first (default 100); after that every 16th, so an object's later phases are checked too; the rest run the original only |

With `-c` or `-v` it lists the converted routines, how often each was called and, with `-v`,
`ok`, `not called` or the first difference (frame, call, arguments, the address and bytes).

```
python3 rig/run.py -f 2040 -i tests/highway.txt -v      # every routine checked in play
python3 rig/run.py -f 2040 -i tests/highway.txt -c      # same screen hash as the original
```

A C call takes the time the original took: the rig's clock counts emulated instructions, so the
trap leaves through a block of `nop`s ending in `ret` that is that many instructions long. With
`-v` the count is the original's own for that call, so a `-v` run is exactly the original run
(screen, sound log, the instruction it ends on). `-v` saves each routine's average to
`build/costs.json`; `-c` charges those, which keeps the same screens and sounds but can end a few
instructions apart.

How `-v` works: the memory is a host buffer that Unicorn maps (`mem_map_ptr`) and the C works
on directly. A second emulated CPU shares that memory above 0x80000 and has its own copy of the
code without the traps on converted routines. At a converted routine's trap, the original runs
on the second CPU from the same registers, the memory is put back, the C runs, the two are
compared, and the original's memory and registers are kept. The original routine mustn't make a
C library call or an interrupt on the second CPU (none of the converted ones do).

Keys: `esc enter space tab alt ctrl lshift rshift up down left right f1`-`f10`, letters, digits.
The game's own keys (from MMX.OPT): Space fire, Alt jump, Ctrl dash, Tab weapon, Esc status,
the arrows. Space or Esc skips the intro and picks in menus. At the end it prints a hash of the
screen: the same input always gives the same run.

- Time is the instruction count only: 25 million a second, a frame 1/60 s of that.
- The timer: the callback the game gives `AIL_register_timer`, at the frequency it asks
  (240 Hz; every other call is a tick, 120 a second). The keyboard: the handler it puts on
  int 9 with `_dos_setvect`, called with the scan code on port 0x60. Handlers run to their
  `popad; iretd`, which isn't executed: there are no real segments.
- VGA: the window is remapped as the mode and map mask change, so writes go straight to memory:
  in mode 13h a linear buffer, in mode X with one plane selected that plane's buffer, and only
  with several planes selected (a clear) a write hook copies to each. A memory hook slows all
  of Unicorn, even with a range. The CRTC start address and the DAC palette are kept for screenshots. The game's data
  sits over 0xA0000 here (its base in the EXE; DOS/4GW puts it above 1 MB), so the VGA window is
  moved to 0x3A0000 and the game's 5 constants for it are changed to match.
- Sound (`sound.py`): a model of the AIL calls the game makes. It gets a digital and a MIDI
  driver, 8 sample handles and a sequence handle. A sample plays for its length at its rate on
  the rig's clock, then its end-of-sample callback runs. A song plays for the length of its XMI
  events (120 Hz ticks) and loops as asked, so code that waits for a song to end works. Sounds
  and songs are named by matching the loaded data against the RAW and XMI files. Music isn't
  synthesized: the log says which song plays and when. DOS and DPMI calls succeed.
- C library routines are trapped with `int F0h` at their entry: code hooks would make Unicorn
  some 80 times slower.

`tests/` has scripts: `start.txt` (the logos to the first stage), `highway.txt` (the intro
highway: run, jump, shoot, dash), `load.txt` (the LOAD GAME screen, then back to the title and
the intro stage: the saves in MMX.GMS here are empty), `start_game.txt` (to the intro stage) and
`intro.txt` (the intro stage up to the motorbike near its end, past both flying mid-bosses).

Script lines: `<frame> down|up|tap <key>` (a tap holds the key 8 frames),
`<frame> poke|pokew <address> <value>` (hex: a byte or word of the game's memory, for test aids
such as filling X's energy) and `<frame> every <n> <until> <line>` (the line every n frames).
`-p N` prints X's state, place and energy and the camera every N frames.

### C calling the original

A routine in C can call one of the original's that isn't C yet: `ASM(addr, args...)` (in
`game/mmx.h`) goes through `rig_asm`, a function the rig gives the C. `verify.py` runs the
original on its own CPU; `run.py` runs it on the second CPU (the one `-v` checks with, which
`-c` now makes too), below the stack of the C's call. The second CPU does the C library and
sound calls the rig does in Python, as the main one does; under `-v` the C's run of a call
doesn't play its sounds a second time. Calls into drawing routines don't work this way yet:
the second CPU doesn't have the VGA windows.

A routine that keeps something on the original's stack and passes its address on (the meters
build an object there) does the same in C: `rig_stack` is the game's stack pointer at the
call, `LOCALS(n)` takes room below it, and the original's routines the C calls get their stack
below that.

`-c` charges each C call the original's average instructions, so over a long run its clock
drifts from the original's and the game can go differently (the intro stage script ends on
another screen with `-c`); `-v` keeps the original's time exactly.

### Finding inputs: autoplay.py

    python3 -I rig/autoplay.py -i tests/start_game.txt -o out.txt -f 12000

plays on from the end of a script in 120-frame windows. For each window it tries a few input
patterns from one saved state (run right with three jump timings, dash jumps, wait, back off,
turn and fire either way), drops those that lose a life within 90 frames after it, and keeps
the one that gets X furthest; when the camera is held, it fires both ways. It fills X's energy
when it gets low. It writes an ordinary script, which plays the same with run.py: runs are
deterministic, and screenshots and reports don't change them (they wait for a stop the run
makes anyway). `Game.save()` and `Game.load()` hold a whole run: memory, CPU, VGA, ports,
timer and sound.

Next
----

- Get past the intro stage's motorbike. The camera stays held until it's beaten (an event
  object, `sub_05271A`, waits for it), and neither plain nor charged shots hurt it.
- Eleven routines aren't called in play yet: `object_despawn_off_x`, `object_face_player`,
  `object_place`, `palette_set_color`, `spawn_in_view_x`, `object_step_back`, `object_next_x`,
  `object_next_y`, `object_hurt_player_box`, `object_aim_dir`, `map_copy_area`. They may come
  in the Maverick stages; the random checks cover them meanwhile.
- States from real play: record the arguments and memory at each call of a routine while the
  game runs, and check the C on those as well as on random ones.
