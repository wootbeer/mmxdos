# The port

How it works. To play, see the [manual](../docs/MANUAL.md); to build it, [BUILDING.md](../BUILDING.md); how it's
checked against the original, [TESTING.md](../docs/TESTING.md).

The game is made of two kinds of routines, on one block of memory laid out as the original's:
- **530 run as C.** 105 are written by hand ([game/](../game)), 265 are made from the byte-matching source
  ([match/](../match)) by `tools/port_c.py`, and 160, the enemies and bosses, by `tools/port_enemies.py`.
  62 of them wait for something (a tick, a key, a fade): these are in `engine/waits_*.c`, and keep their variables on
  the game's own stack, so a state can be saved in the middle of any.
- **The rest run from your `MMXRUN.EXE`**, on a small 386 interpreter (`cpu.c`): mostly the hand-written assembly that
  draws, fades and unpacks.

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
| `engine/` | made from `match/` by `tools/port_c.py`: change `match/` and run it, don't edit these |
| `engine/enemies/` | made from `match/enemies/` by `tools/port_enemies.py`, but for `port.h`, which tells what it changes |
| `main.c` | the window, the sound device, keyboard, gamepads |
| `settings.c` | the settings: `mmxdos.ini` and the command line |
| `menu.c` | the settings menu |
| `filter.c` | the screen filters |
| `wide.c` | widescreen: draws the stages again, wider |
| `log.c` | the log |
| `phone.c` | what only Android has: the screen's rate, sharing |
| `state.c` | save states and rewind |
| `extras.c` | the cheats, starting a stage again, skipping the opening |
| `rich.c` | the sound extras: channels, stereo, reverb and the rest |
| `tracks.c`, `decoders/` | your own music |
| `midi.c`, `device.c` | the songs on a SoundFont, or sent to a MIDI device |
| `touch.c` | the touch controls |
| `times.c` | the best times |
| `visual.c` | the visual effects |
| `pack.c` | your own art |
| `stretch.c` | the sound at another game speed, at its own pitch |
| `check.c`, `script.c`, `try.c` | `mmxdos-check`: the game without a window, for tests |
| `play.c` | `mmxdos-play`: finds its own way through a stage, for tests (how: at its top) |

The game's clock counts instructions (25 million a second, a fast 486), so the same input always
gives the same game.
