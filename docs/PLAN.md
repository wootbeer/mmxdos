# Plan

The same path as [mmdos-duo](https://github.com/wootbeer/mmdos-duo): first a decomp that
builds back to the original, then every routine as C checked against the original, then a
native program on that C with the extras.

## 1. Byte-exact decomp (done)
- [x] Read the LE executable inside the DOS/4GW bound EXE (`tools/le.py`)
- [x] Make NASM source from your EXE (`tools/gen_asm.py`), labels for every reference
- [x] Build `MMXRUN.EXE` back from it, fixups made from the source, SHA-1 match (`tools/build.py`)

## 2. Map the program
- [x] Find the rest of the code: the gaps are swept for routines nothing reaches (98.8% of the
      code is instructions, 1,525 routines; the rest is tables in the code)
- [ ] Find the Watcom C library routines and Miles AIL 3.02 and name them. They don't get
      converted: the port has its own. AIL done (its routines print their own names); the C
      library routines the game calls are named, the rest of the library not yet
- [x] Name the game's routines and variables in `decomp/symbols.txt` (the generator reads it, so
      the source reads as names, not addresses). All of the game's own routines, 841 with the libraries' that it calls: start-up, files,
      the unpacker, sound and music, the screens and menus, every stage's loaders, the object
      system (spawning, hitboxes, damage, drawing, animation scripts), the map, the enemies and bosses. Texts are
      named by the generator, after what they say. Some tables only the assembly reads are still `dat_`
- [x] The unpacker for the packed files (`tools/unpack.py`), full screens to PNG (`tools/show.py`)
- [x] Sprites (FRS) and stages (BLS, SCS) in `tools/show.py` ([FORMATS.md](FORMATS.md))
- [ ] The objects list in layer 1's map, the block attributes (collision), the extra BLS tables
- [x] The names from the manual and the game (the Mavericks, weapons, items, screens); the
      routines that load each stage
- [x] The enemies, bosses and what else is placed in the stages, by type ([ENEMIES.md](ENEMIES.md))
- [ ] The other object types (X's weapons, effects, items): `object_init_table` by type

## 3. The game as C
- [x] A test rig that runs the original code and checks C routines against it (`rig/`): the
      game's code on an emulated 386 (Unicorn), its C library calls done in Python; every stage
      loads with the game's own loaders; each converted routine is run both ways from the same
      states and all of memory compared
- [x] The rig runs whole frames (`rig/run.py`): timer, keyboard, VGA, input scripts,
      screenshots, deterministic; it plays from the logos to the stages
- [x] The rig runs the C in place of the original while the game plays (`-c`), and checks each
      call against the original from the same state (`-v`)
- [x] Sound recorded (`-A`): every sound effect and song event, by frame; the effects as a WAV
      (`-W`); C calls take the original's time, so a `-v` run's sound log is the original's
- [x] The game's compiler: Watcom C/C++ 10.0a, `wcc386 -3s -s -olsa`, the Miles routines `__cdecl`. `tools/wmatch.py` compiles `match/*.c` with it
      (in DOSBox) and checks each routine byte for byte against the EXE
- [ ] Routines written to match the original byte for byte (`match/`), one file per source
      file of the game: 506 so far, the sound file whole (0186B7-018F8D), most of X's files, his weapons'
      shots, what all objects share, and all but two of the object types (022B2F-028CD4), the
      stages' loaders, whole (02C944-03365B); every enemy and boss is written, 146 of 161 matching
- [ ] More test scripts, so every converted routine is called in play: 548 of 574 functions are, and 90% of the lines
- [ ] Tag `byte-exact-asm` on 1d00adf: the assembly rebuilds `MMXRUN.EXE` exactly, before any feature
- [ ] Tag `byte-match-final` once the C in `match/` is done, before the first feature goes in.
      Features go in a folder of their own; `decomp/` and `match/` stay the game as it was
- [x] The byte-matching C runs in the port too: `tools/port_c.py` turns `match/` into `port/engine/` (203
      routines that aren't in `game/` and don't wait), each tried against the original (`mmxdos-check -t`)
- [x] All 120 enemy and boss types as C in the port: `match/enemies/` with its names and comments, by
      `tools/port_enemies.py` (160 routines with their helpers, `port/engine/enemies/`), each tried against the original
- [x] Names for the enemies, their helpers and most of their variables ([ENEMIES.md](ENEMIES.md)); a few are marked not sure
- [x] Names in the C that matches (`match/`): each enemy's state bits, parts and tables, and the numbers they all
      share (`match/names.h`: keys, flags, stages, weapons, sounds, objects, X's and the effects' frames)
- [x] The same names in the port's enemies: they are now that same source, no longer read back from the machine code
- [x] The routines that wait as C (menus, opening, ending, loaders, the main loop): 62, written by `tools/port_c.py` so
      that they can stop at any call or wait and go on later, save states and rewind too
- [ ] Convert the game's routines to C (`game/`), the way mmdos-duo did. 125 routines so far:
      objects (frames, hitboxes, movement, aiming, spawning and removing, hurting X, riding
      platforms, checkpoints, spawning by type, dropping items), all 60 shared object types
      (effects, enemy shots, the items enemies drop, the energy pickup), X's buster shot and
      his being hurt, 23 of the 120 enemy types (the intro's battleship, mid-boss, walker, bomber, swooper,
      roller and its rider, car, armoured car, wall cannon (both kinds), crusher, crane, breaking floor, falling block, missiles and shots, a bomb, the
      scripted groups), the meters, the
      sprite lists, the
      animation scripts' jumps, collision, the palette, the map. The C calls what is still assembly
      through the rig (`ASM()`); in the port those calls go away as the routines become C ([its CONVERTING.md](https://github.com/wootbeer/mmdos-duo/blob/main/docs/CONVERTING.md))

## 4. The port
SDL2, CMake; Windows, Linux, Steam Deck, Android. The original's look and play by default.
In [port/](../port): the routines that are C run as C, the rest from the player's `MMXRUN.EXE` on a
small 386 interpreter, so the whole game plays while the rest is converted.
- [x] The machine: EXE loader, interpreter, DOS files, timer, keyboard; the same screen, memory and
      sounds as the test rig over the intro stage (`mmxdos-check`)
- [x] Video: mode 13h and the scrolling mode to a 4:3 window, full screen
- [x] Video: scaling choices (4:3, stretch, integer)
- [x] Video: filters
- [x] Input: keyboard, gamepad by the game's own key options
- [x] Input: remapping, stick dead zone
- [x] Input: touch
- [x] Sound effects
- [x] Music: the XMI songs on an OPL3, with the game's own instruments; the same chip writes as the
      original's driver
- [x] Music: General MIDI with a SoundFont, as the original could
- [x] Music: MT-32, as the original could: on a MIDI device, real or a program (Munt)
- [x] Saves in `MMX.GMS` as the original
- [x] Settings: the menu (F12), `mmxdos.ini`, the command line, portable mode
- [ ] The test programs start the game's timer on time, not at the script's first key (moves every
      script and its reference)
- [x] Every stage starts and runs as on the rig (`tests/stage.py`)
- [x] Play every stage through on the port (by `mmxdos-play`, `tests/play/`)
- [ ] The same by a person, on Windows and on a phone
- [x] Android: the app, with the folder picker (`android/`); runs on a phone
- [ ] A Windows build and an Android APK to download. They build and pack from a fresh clone; the APK needs a signing key of
      its own first, kept safe, as updates have to be signed with the same one

## 5. Extras
Taken from [mmdos-duo](https://github.com/wootbeer/mmdos-duo) and
[opcarnagedecomp](https://github.com/wootbeer/opcarnagedecomp). Every one is off by default and
in the settings, so the game looks, sounds and plays like the original until you turn it on.
Settings in `mmxdos.ini`, every setting also on the command line (`--widescreen 1`), kept beside the
program, or in the user folder when that can't be written to.

### Settings menu
- F12, Back/Select on a gamepad, Android's Back or MENU on touch. The game waits while it's open
- Pages: Game, Display, Enhanced video, Sound, Effects, Controls, Save states, Cheats, About

### Display
- 4:3, Stretch or Integer scaling; full screen (F11, Alt+Enter)
- [x] Screen filters: LCD, CRT, CRT curved, Scanlines, Smooth (after xBR)
- [x] Colour looks (Vivid, Warm, Cool, Cinematic, Muted, Grey), brightness
- [x] A look for each stage
- [x] Frame rate counter

### Enhanced video
- [x] A renderer that rebuilds the picture from the game's tiles, map and sprites, so it can draw
  more than the original; screens it can't rebuild stay as the original draws them
- [x] Widescreen, play unchanged: Dimmed or Bright sides
- [x] Widescreen, Wide (**changes play**:
  enemies and shots active out to the edges; boss rooms stay as with Dimmed, as there's nothing beyond their walls)
- [x] HUD: Default, Edge (the energy bars at the widescreen edges), small or none
- [x] Interpolation for 120/144 Hz displays and slow game speeds
- [x] Upscale 2x-4x (Scale2x/3x or smooth) before the filter
- [x] Replacement packs: PNGs named by the hash of each tile and sprite, with a dump mode to paint over
- [x] The same for the menus, the title and the pictures between the stages

### Game
- [x] Game speed 50%-150%, music and sound together at the same pitch
- [x] Skip the logos and the opening
- [x] Shorter pauses on the other screens
- [x] Fire button: rapid, or self-charging
- [x] Damage X takes: half, double, one hit; fast forward while held (F4); pause in background
- [x] Best time of each stage
- [x] Stage time in the corner; screenshots (F9, any gamepad button set to it)
- [x] Go to any stage, the Sigma stages too (on the Cheats page)
- [x] Fixes for the original's bugs, each listed in the manual

### Save states
- [x] Save and load (F5, F7, any gamepad button set to it), slots (F6, F8)
- [x] Restart the stage (F3, the Game page, any gamepad button set to it)
- [x] Carry on where you left off when the program starts again
- [x] Rewind while held (Backspace, any gamepad button set to it); 0.4 to 2.5 MB of memory a second

### Sound
- [x] Music the way the original played it on each card: OPL (AdLib/Sound Blaster), General MIDI
  with a soundfont (Sound Canvas), MT-32 (with your own ROMs), the three `run.bat` offers
- [x] Volume, and a level each for Music, Sound effects, X's sounds and other sounds
- [x] A level for Explosions
- [x] More channels, so sounds aren't left out; stereo by where they're made
- [x] Reverb, bass boost, sound variety, music lower under the effects
- [x] Your own music: OGG/MP3/FLAC/WAV for each screen, stage and boss (named by stage or
  Maverick: `chillpenguin`, `sparkmandrill`, ...; `sigma.1` to `sigma.4`), with loop points

### Effects (opcarnage style, all off by default)
- [x] Screen shake, rumble, damage flash
- [x] Muzzle flash on the X-Buster, sparks where something is hit, bigger explosions
- [x] Lighting from shots and charge, bloom on bright colours, shadows
- [x] Energy over the enemies hit
- [x] Accessibility: Reduce flashing, Reduce motion

### Controls
- [x] Gamepad on every screen: A jump, B/X fire (hold to charge), dash on the right shoulder (the
  original's "press forward twice" kept too), the next weapon on the left, Y and Start the status screen,
  Back the settings. In menus A/Start confirm and B goes back
- [x] Remappable keys and buttons, stick dead zone
- [x] Touch controls (auto, always, off; size and opacity), in the settings menu too
- [x] Screen rate for 90/120 Hz phones, and a limit to save battery
- [x] The weapon before, on a button or key of your choice

### Cheats
- [x] God mode, infinite lives, unlimited weapon energy, all weapons, all armour parts, all Heart
  Tanks and Sub-Tanks, Hadouken whenever. All off by default, and not kept in the game's saves.

### Platforms and release
- [x] Windows, Linux, Steam Deck, Android APK with the folder picker launcher (`port/package.sh`, `android/build.sh`)
- [x] The app's folder in Android's Files app, for music, art and saves
- [x] About page with credits; a log to copy, or to share on Android
- [ ] Releases to download (the packages, README, manual and changelog are ready), which Obtainium can follow for updates on Android
