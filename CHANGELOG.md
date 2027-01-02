# Changelog

## 1.1.0 - not released yet

### Added
- Touch controls can be laid out your way: drag each button to its place and set its size (Settings, Touch controls)
- The original's twelve cheat codes, found in its program, in a menu (Settings, Cheats, The game's own cheats)

## 1.0.0 - 2026-12-27

The first release, so this one is compared with the original DOS game: **Added** is what the original didn't have,
**Changed** is what works differently, **Fixed** is the original's own bugs. Later versions are compared with the one before.

### Added
New features. They are optional, and the game looks, sounds and plays as it did until you turn them on.

**Platforms**
- Runs natively on Windows, Linux, the Steam Deck and Android, without DOS or an emulator like DOSBox
- Settings menu (F12), and every setting on the command line
- Portable: settings, save states and screenshots stay in the program's folder

**Picture**
- Widescreen
- Full screen, window sizes, and 4:3, stretched or integer scaling
- Filters: LCD, CRT, curved CRT, scanlines, smooth
- Upscaling: Scale2x, Scale3x, smooth
- Smooth motion, for screens of 60 Hz and more
- Brightness and colour looks
- Energy bars at the screen's edges, small, or hidden
- Screenshots, frame rate display

**Effects**
- Screen shake, sparks, muzzle flash, bigger explosions, flash when hurt
- Light from shots, glow, shadows
- Energy bars over enemies
- Gamepad rumble
- Reduced flashing and reduced motion

**Sound**
- Separate volumes for music, effects, X, other sounds and explosions
- More sounds at once, stereo effects, sound variety, reverb, bass boost, music that makes room for effects

**Your own music and art**
- Music for any stage, boss or screen: OGG, FLAC, MP3 or WAV, with loop points
- Art for sprites, stages and screens, up to 4 times the size; the game's art can be saved to paint over

**Play**
- Save states, rewind, fast forward, carry on where you left off
- Game speed from 50 to 150%
- Skip the opening, shorter pauses, start a stage again, pause in the background
- Rapid or self-charging fire
- Half, double or one-hit damage
- Stage time and best times
- Cheats: energy, lives, weapon energy, weapons, armour, hearts and tanks, Hadouken, go to any stage

**Controls**
- Touch controls
- A button for the previous weapon
- Remappable gamepad buttons (all but the D-pad, Start and Back), and a second key for every action

### Changed
- Modern gamepads work without setup. The original had joysticks and its own controller, set in its Options screen
- General MIDI music plays through a SoundFont, and MT-32 music through any MIDI device. The original needed the
  sound card for it
- X's dust always faces right. The original never sets its direction, so there it's random
- The game doesn't look for the file its installer leaves in the root of the drive
- Ctrl+Alt+Delete no longer restarts the PC

### Fixed
Bugs of the original. Turn on **Fix the game's bugs** (Settings, Game) for these; it's off at first.

- The `-` key turned the music off but never on again
- The `=` key did nothing; it turns the sound effects off and on
- Missing sounds: Launch Octopus, Chill Penguin's slide, Spark Mandrill's sparks, Flame Mammoth's oil, the charged
  Chameleon Sting
- Space couldn't be used in a saved game's name when it was also the fire key
- The left arrow didn't go back in a saved game's name
- X, hurt as he climbed off the top of a ladder, didn't hold on to the next one
- Flame Mammoth's oil never burned up once lit
- Mega Tortoise's grenades couldn't be shot down
- X broke up in two rings instead of three
