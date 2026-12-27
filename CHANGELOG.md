# Changelog

The first release: everything here is compared with the original DOS game.

## 1.0.0 - 2026-12-27

### Added
All of this is off, or as in the original, until you change it.

**Platforms**
- Native programs for Windows, Linux, the Steam Deck and Android
- Portable: settings, save states and screenshots are kept beside the program
- A settings menu (F12), and every setting on the command line

**Picture**
- Full screen and window sizes; 4:3, stretch or integer scaling
- Widescreen: dimmed or bright sides with unchanged play, or `wide`, where enemies are active out to the edges
- Filters: LCD, CRT, curved CRT, scanlines, smooth
- Upscaling (Scale2x, Scale3x, smooth), smooth motion, a screen rate of 60, 90, 120 or the highest
- Brightness and colour looks, also one for each stage
- Energy bars at the edges, small or off
- Frame rate, stage time and best times
- Screenshots

**Effects**
- Screen shake, gamepad rumble, flash when hurt, sparks, muzzle flash, bigger explosions
- Light from shots, glow, shadows, energy over enemies
- Reduce flashing, reduce motion

**Sound**
- Volumes for music, effects, X, others and explosions
- More channels, stereo, sound variety, reverb, bass boost, music that makes room for effects
- General MIDI with a SoundFont, and MIDI devices such as an MT-32

**Your own files**
- Music for each stage, boss and screen (OGG, FLAC, MP3, WAV), with loop points
- Art for sprites, stages and screens, up to 4 times as large, and saving the game's art to paint over

**Play**
- Save states with pictures, rewind, fast forward, carry on where you left off
- Game speed from 50 to 150%
- Skip the opening, shorter pauses, start a stage again, pause in the background
- Rapid or self-charging fire; half, double or one-hit damage
- Cheats: energy, lives, weapon energy, weapons, armour, tanks, Hadouken, go to any stage

**Controls**
- Gamepads (any that's plugged in) with remappable buttons, a second key for every button, touch controls
- A button or key for the weapon before

### Changed
- X's dust always faces right. The original never sets its direction, so there it's down to chance
- Ctrl+Alt+Delete is no longer passed to the PC, which would restart it
- The game doesn't check for the file its installer leaves in the root of the drive; it checks that `MMXRUN.EXE` is the
  supported version instead

### Fixed
With **Fix the game's bugs** on (Settings, Game). It's off at first, so that the game plays as it was.
- The `-` key turns the music back on as well as off
- The `=` key turns the sound effects off and on; it did nothing
- Sounds that were never loaded are heard: Launch Octopus, Chill Penguin's slide, Spark Mandrill's sparks, Flame
  Mammoth's oil, the charged Chameleon Sting
- Space can be used in a saved game's name when it's also the fire key
- The left arrow goes back in a saved game's name
- X, hurt as he climbs off the top of a ladder, holds on to the next one
- Oil that Flame Mammoth has lit burns up
- Mega Tortoise's grenades can be shot down
- X breaks up in three rings, not two
