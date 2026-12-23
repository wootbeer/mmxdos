# The port

Mega Man X for DOS as a native program for Windows and Linux (SDL2). It plays from your own copy of
the game: nothing of it is in here.

## How it works
It is one game made of two kinds of routines:
- the ones that are C already ([game/](../game)) run as C;
- the rest run from your `MMXRUN.EXE`, on a small 386 interpreter (`cpu.c`).

So the whole game plays now, and the second part shrinks as more routines become C. Both work on
the same memory, laid out as the original's.

| File | |
|---|---|
| `cpu.c` | the interpreter: the instructions the game uses, 32-bit and flat |
| `exe.c` | reads `MMXRUN.EXE` (it has to be the version with SHA-1 `f416de3d...`) |
| `machine.c` | DOS, the C library, the timer and the keyboard; the game's clock |
| `vga.c` | mode 13h, the stages' scrolling mode, the palette |
| `sound.c` | the sound library: mixes the effects and the music |
| `music.c` | plays the XMI songs, the way the game's own sound driver does |
| `opl.c` | the sound chip they play on: a Yamaha OPL3, as on a Sound Blaster Pro 2 or 16 |
| `cgame.c` | the C routines, by address |
| `main.c` | the window, the sound device, keyboard, gamepads |
| `check.c`, `script.c` | `mmxdos-check`: the game without a window, for tests |

The game's clock counts instructions (25 million a second, a fast 486), so the same input always
gives the same game.

## Build
Linux: `apt install cmake gcc libsdl2-dev`, then
```
cmake -S port -B build/port && cmake --build build/port
build/port/mmxdos
```
Windows: the same with [MSYS2](https://www.msys2.org/) (MinGW-w64, SDL2), or from Linux with
`port/mingw.cmake`. `SDL2.dll` goes beside `mmxdos.exe`.

The music needs `SAMPLE.OPL` from the game's folder (its instruments); without it there are only the
effects.

Your game goes in a folder named `gamefiles` beside the program, or say where it is with
`--game FOLDER`. `--help` lists the rest. Saves (`MMX.GMS`) and options (`MMX.OPT`) are written there,
as the original does.

## Controls
The keys are the game's own, as set in its Options: Space fire, Alt jump, Ctrl dash, Tab weapon, Esc
the status screen, and the arrows. F11 or Alt+Enter: full screen.

Gamepad (it follows the game's options too): A jump, B and X fire, right shoulder dash, left
shoulder weapon, Y and Start the status screen, the D-pad or left stick. In menus A and Start pick,
and B is Esc.

## Checked against the original
`mmxdos-check` runs an input script and prints the same hash of the screen as the test rig
([rig/](../rig)), which runs the original on another emulator:
```
build/port/mmxdos-check gamefiles 2040 -i tests/highway.txt      # screen d143081ea807
python3 rig/run.py -f 2040 -i tests/highway.txt                  # the same
```
- `tests/intro.txt`, 6,600 frames (110 seconds, nearly all of the intro stage): the screen, all of the
  game's memory and all 932 sounds are the same as the rig's.
- `tests/stage.py N` makes a script for each of the 13 stages; the first 20 seconds or so of every one
  are the same as the rig's too (screen, memory, sounds). Nobody has played them through yet.
- The music was compared with the original in DOSBox, by what its driver writes to the sound chip
  (DOSBox can record it): eight songs, the first 27 to 33 seconds of each with loops and fades. Every
  note, instrument, voice and volume is the same. Played on `opl.c`, the
  loudness is typically within 0.2 dB, and `opl.c` against DOSBox's chip within about 0.5 dB by pitch range.
- `-W FILE` records the sound of a run as a WAV.
- `-v` checks each call of a C routine against the original from the same state.
- With the C on, a long run ends elsewhere than the original's: the C takes none of the game's clock,
  as on a faster machine.

It writes to the game folder as the game does: give it a copy.

## Not there yet
- Music for a Roland MT-32 or General MIDI, which the game could also use
- Settings, and the extras in [docs/PLAN.md](../docs/PLAN.md)
- Android
