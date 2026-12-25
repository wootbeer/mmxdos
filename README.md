# Mega Man X DOS Decomp

A decomp of Mega Man X for DOS (Capcom / Rainbow Arts, 1995), and a native port of it
for Windows, Linux, the Steam Deck and Android, in the style of
[mmdos-duo](https://github.com/wootbeer/mmdos-duo) and
[opcarnagedecomp](https://github.com/wootbeer/opcarnagedecomp).

Unofficial fan project, not affiliated with Capcom. **No game files are included.** You need
your own copy of the game.

## Status
The port plays the whole game, from the opening to the credits. Nothing is released yet, and no person has played it
through yet. See [docs/PLAN.md](docs/PLAN.md).

- **Done:** the whole of `MMXRUN.EXE` builds from NASM source back to the original, byte for
  byte (SHA-1 match), with every relocation made from the source.
- **Done:** every routine of the game's own has a name, and so do some 760 of its variables and tables (`decomp/symbols.txt`); the routines still numbered are the C and sound libraries'. The enemies and bosses are in [ENEMIES.md](docs/ENEMIES.md): what each is, and which stages it's in. A test rig (`rig/`) runs the original
  code on an emulated 386 and checks C routines against it: every stage loads with the game's
  own code, and the C routines (`game/`) match the original on every check.
- **Done:** the rig plays the game from `main`: logos, intro, title, stages, with scripted
  input and screenshots, the same every run.
- **Done:** the C runs in the game in the rig (`-c`) and is checked call by call against the
  original (`-v`): 125 routines so far, each the same as the original on 300 random states, and
  checked in play through most of the intro stage, every call the original code still makes to
  them (47 routines; C calling C isn't counted): all 60 shared object types (effects, enemy
  shots, dropped items), X's shots and his being hurt, 23 of the intro's enemies (the battleship
  that ends it, its mid-boss, walkers, the bomber, the swooper, the roller and its rider, the
  car and the armoured car, the crusher that cracks the floor, the crane that drops blocks, the
  wall cannon, the floor that breaks, the falling block, missiles), the energy meters. The C can
  call the original's routines it needs that aren't C yet (`ASM()` in `game/mmx.h`).
- **Done:** the rig records the game's sound: every effect and song by frame, and the effects as
  a WAV. With the C in, the sound log is the same as the original's.
- **Done:** the game's compiler found and run: Watcom C/C++ 10.0a (`wcc386 -3s -s -olsa`), in
  DOSBox. C written in `match/` compiles to the original byte for byte (`tools/wmatch.py`, see
  [BUILDING.md](BUILDING.md)): 506 routines so far, among them the whole of the sound source file
  (start-up, loading, effects, music) and its strings, most of X's, his shots and weapons, and what all objects share.
- **Done:** an app icon for the port, original art (pixel letters, no game graphics):
  `icon/`, drawn by `tools/make_icon.py` (PNGs from 16 to 1024 pixels, and a Windows `.ico`).
- **Playable:** the port ([port/](port)): a native Windows, Linux and Android program that plays from your own
  copy, with music, sound effects, keyboard, gamepad, a settings menu, save states and
  rewind, and optional screen filters, widescreen, game speed, cheats, visual effects, sound extras,
  General MIDI, your own music and art, and fixes for the original's own bugs. 530 routines run as C, among them every enemy and boss, the menus, the opening, the ending and the main loop
  (`game/`, and `port/engine/`, made from `match/` and from the enemies' machine code), and the rest from your `MMXRUN.EXE`. All 13 stages have been played through to the credits, by a program that finds its own way (`tests/play/`), and the music plays note for note as its driver did.
- **Not matching yet:** 25 routines of the C in `match/`; each says at its top how many instructions are off. The port
  has all of them as C that does the same.
- **Next:** play by people on real devices; releases to download.

## Game Files
Copy your installed `MMX` folder into `gamefiles/` (or just `MMXRUN.EXE` for the decomp).

| File | SHA-1 |
|---|---|
| `MMXRUN.EXE` | `f416de3dce75c5e42ff5356a80ee0698ce6e35b7` |

Folder and file names can be in any letter case.

## Building
See [BUILDING.md](BUILDING.md).

## Docs
- [docs/PLAN.md](docs/PLAN.md): the road map and where things are
- [docs/EXE.md](docs/EXE.md): how MMXRUN.EXE is put together
- [docs/FORMATS.md](docs/FORMATS.md): the game's data files

## License
The decomp tools and the port's code are under the GNU GPL 3.0, see [COPYING](COPYING). The
game itself, its code and its data, belong to Capcom and are not part of this.
