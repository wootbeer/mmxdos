# Mega Man X DOS

A decompilation of Mega Man X for DOS (Capcom / Rainbow Arts, 1995), and a native port of it for Windows,
Linux, the Steam Deck and Android.

Out of the box it looks, sounds and plays like the original. The new features are optional and off until you
switch them on.

**No game files are included.** You need your own copy of the game. This is an unofficial fan project, not
affiliated with or endorsed by Capcom.

## Features
**From the original**
- The whole game, from the opening to the credits, with its own saves and options
- Its music for the Sound Blaster (OPL3), General MIDI (with a SoundFont) and the MT-32 (on a MIDI device)
- Keyboard and gamepad. Modern gamepads work without setup

**New, and optional**
- **Picture:** widescreen, integer scaling, CRT, LCD and scanline filters, upscaling, colour looks, smooth motion for
  fast screens, screenshots
- **Effects:** screen shake, rumble, sparks, muzzle flash, light from shots, glow, shadows, energy over enemies,
  and settings to reduce flashing and motion
- **Sound:** separate volumes, more sounds at once, stereo, reverb, bass boost
- **Your own music and art:** OGG, FLAC, MP3 or WAV for any song; PNGs for sprites, stages and screens
- **Play:** save states, rewind, fast forward, game speed, rapid or self-charging fire, stage restart, best times,
  damage settings, cheats, any stage
- **Controls:** touch, with a layout of your own, remappable gamepad buttons, a second key for every action
- **Bug fixes:** nine of the original's bugs, with one switch

The [manual](docs/MANUAL.md) explains all of it. The [changelog](CHANGELOG.md) lists what's added, changed and
fixed since the original.

## Install
Download it from the [Releases](https://github.com/wootbeer/mmxdos/releases) page, or [build it](BUILDING.md).

| | Needs | Install |
|---|---|---|
| **Windows** | Windows 10 or newer, 64-bit. Nothing else to install | Unzip, copy your game into `gamefiles`, run `mmxdos.exe` |
| **Linux** | 64-bit x86, glibc 2.34 or newer (Ubuntu 22.04, Debian 12, Fedora 35...). SDL2 is included | Unpack, copy your game into `gamefiles`, run `./mmxdos` |
| **Steam Deck** | SteamOS 3 | As Linux, in desktop mode; then add `mmxdos` to Steam as a non-Steam game. Don't force a compatibility tool |
| **Android** | Android 5.0 or newer | Install the APK. It asks for your game's folder the first time |

`F12` opens the settings (Back on a gamepad, MENU on touch).

### Game files
Copy your whole installed `MMX` folder; letter case doesn't matter. One version of the game is supported:

| File | SHA-1 |
|---|---|
| `MMXRUN.EXE` | `f416de3dce75c5e42ff5356a80ee0698ce6e35b7` |

The game writes its saves and options there, so use a copy, not your only one.

## The decompilation
- `MMXRUN.EXE` builds from generated assembly back to the original, byte for byte. The assembly is made from your
  own copy and isn't in this repository.
- Every routine of the game has a name ([symbols.txt](decomp/symbols.txt)).
- 506 routines in [match/](match) compile to the original's exact bytes with its own compiler, Watcom C/C++
  10.0a. 25 more do the same thing but aren't byte-exact yet; each says so at its top.
- The port runs 530 routines as C. The rest, mostly hand-written assembly, runs from your `MMXRUN.EXE` on a
  small built-in 386 interpreter.

## Known limits
- All 13 stages were won, on to the credits, by an automated player; play by people has only begun.
- Rumble and the Steam Deck haven't been tried on real hardware yet.

Found a bug? Open an [issue](https://github.com/wootbeer/mmxdos/issues) with the log from the settings' About page.

## Documents
- [Manual](docs/MANUAL.md): controls, settings, your own music and art
- [Changelog](CHANGELOG.md)
- [Building](BUILDING.md): the port, the packages and the decompilation
- [What was left in the game](docs/SECRETS.md): its makers' cheat codes, unused screens
- [How the port works](port/README.md), and [how it's tested](docs/TESTING.md)
- [Plan](docs/PLAN.md), [the EXE](docs/EXE.md), [file formats](docs/FORMATS.md), [enemies](docs/ENEMIES.md)

## Licence
This project's own work is under the [GNU GPL 3.0](COPYING). What it uses by others is in
[LICENSES.txt](port/decoders/LICENSES.txt).

The C in `match/`, `game/` and `port/engine/` was reconstructed from the game's program. The licence covers our work
on it, and gives no rights to the game: Mega Man X, its code, art, music and names belong to Capcom. Don't share
game files, save states or art saved from the game here or in issues.
