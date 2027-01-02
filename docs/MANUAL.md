# Mega Man X DOS: the manual

A native port of Mega Man X for DOS. It needs your own copy of the game; none of it is included.

## Start
1. Copy your whole installed `MMX` folder's files into the folder `gamefiles`, beside the program. The game writes its
   saves (`MMX.GMS`) and options (`MMX.OPT`) there, so use a copy.
2. Run `mmxdos`.

If something is missing, the program says what. The game can also be elsewhere: `mmxdos --game FOLDER`.

- **Windows** 10 or newer, 64-bit. Nothing else to install: `SDL2.dll` is included.
- **Linux**, 64-bit x86 with glibc 2.34 or newer. `libSDL2-2.0.so.0` is included; delete it to use your system's.
- **Steam Deck:** in desktop mode, unpack the Linux package, add your game, and add `mmxdos` to Steam as a non-Steam
  game (`mmxdos.png` can be its picture). It starts in full screen, and the Deck's controls work as a gamepad.
- **Android** 5.0 or newer: the app asks for your game's folder the first time and copies it. Saves are in that copy, and
  are deleted with the app. To get at them, or to add `music` and `pack` folders, open `Mega Man X (DOS)` in the Files app.

## Controls
| | Keyboard | Gamepad |
|---|---|---|
| Move | Arrows | D-pad, left stick |
| Fire (hold to charge) | Space | B, X |
| Jump | Alt | A |
| Dash | Ctrl | Right shoulder |
| Next weapon | Tab | Left shoulder |
| Status screen | Esc | Y, Start |
| Settings | F12 | Back |
| Full screen | F11, Alt+Enter | |

The keys are the game's own, as set in its Options screen. In menus, A and Start confirm and B goes back.

With **Quick keys** on (Settings, Save states):

| | |
|---|---|
| F3 | Start the stage again |
| F4 | Fast forward while held |
| F5, F7 | Save, load |
| F6, F8 | Slot before, after |
| F9 | Screenshot |

With **Rewind** on, hold Backspace to go back. Gamepad buttons can be set to do all of these too.

## Settings
The game waits while the settings are open. Everything is as in the original until you change it.

### Game
- **Game speed:** 50 to 150%. Music and sound keep their pitch
- **Pause in background:** the game waits while another window is in front
- **Skip the opening:** straight to the title
- **Shorter pauses:** at introductions, the stage select, the status screen and when a weapon is won
- **Fire button:** `rapid` fires while held, but the buster can't charge; with `self-charging` the buster charges by
  itself and a press fires. The Fire Wave works as before with both
- **Damage X takes:** original, half, double or one-hit
- **Fix the game's bugs:** see [below](#the-originals-bugs)
- **Start this stage again:** from its beginning, with the lives you have

### Display
- **Widescreen:** up to 64 more pixels on each side. `dimmed` darkens what the original wouldn't show, `bright` doesn't;
  the game plays the same, so enemies may appear or vanish in view near the edges. `wide` **changes play**: enemies
  and shots are active out to the edges, but for boss rooms
- **Picture:** 4:3 as on monitors of the time, stretch, or integer (even pixels, as near to 4:3 as that allows)
- **Filter:** LCD, CRT, curved CRT, scanlines, smooth
- **Brightness, colours:** colours can be set for each stage with `by-stage`
- **Screen rate:** at most 60, 90 or 120 pictures a second, or the highest your screen has. More is smoother with Smooth
  motion, less saves battery
- **Show stage time:** also keeps your best time for each stage (page Best times). Not with cheats or half damage

### Enhanced video
- **Upscale:** 2x, 3x or smooth, before the filter
- **Smooth motion:** stages move as evenly as your screen can show, not at the game's 35 pictures a second. Adds a delay of
  a 35th of a second
- **Energy bars:** original, at the edges (needs widescreen), small, or off
- **Your own art:** see [below](#your-own-art)

### Effects
Screen shake, gamepad rumble, a flash when hurt, sparks, muzzle flash, bigger explosions, light from shots, glow,
shadows, energy over enemies. **Reduce flashing** softens the game's flashes as well as these, and **Reduce motion**
takes out all shaking, the game's own sideways shake too.

### Sound, Sound extras
- **Volumes:** all, music, effects, X's sounds, other sounds, explosions
- **More channels:** the original plays eight sounds at once and drops the rest; this plays them all
- **Stereo effects, Sound variety, Reverb, Bass boost, Music makes room**
- **Music card, Your own music:** see below

### Gamepad, Keyboard, Touch controls
- **Gamepad:** what each button does, and the stick's dead zone. The D-pad, Start and Back are fixed. `weapon-back` is the
  previous weapon, which the original doesn't have
- **Keyboard:** a second key for each button. The game's own keys go on working
- **Touch controls:** `auto` shows them until a key or gamepad is used. Tap the settings to change them: a row, then the left
  or right of its value. **Move and size the buttons:** drag a button to its new place, or tap it and use `-` and `+`. `RESET`
  puts all of them back

### Save states
Nine slots, apart from the game's own saves. **Rewind** keeps up to 128 MB, a minute or more. **Carry on next time** starts
where you were when you closed the game. Save states hold data of the game, so don't share them.

### Cheats
Never lose energy (falling still costs a life) or lives; full weapon energy; all weapons, armour, hearts and tanks; the
Hadouken at any energy. What they give is gone when you switch them off, and isn't in the game's saves. While a part or
tank is given, the real one can't be found. **Go to** starts any stage; what you win there is kept.

**The game's own cheats** are twelve codes its makers left in, here without typing: everything at once, full energy,
each armour part, the halfway mark, the boss, and winning or leaving the stage. Parts, the Hadouken, everything at
once and a win are for good: they go into the game's saves, so those ask first. With a keyboard they can be typed too:
Backspace, then the code.

### About
The version, and a log to copy or share when you report a problem. It has your settings and hardware, but no names or
folders.

## The original's bugs
With **Fix the game's bugs** on:
- `-` turns the music off and on. In the original it never comes back
- `=` turns the sound effects off and on. In the original it does nothing
- Sounds the original never loaded are heard: Launch Octopus, Chill Penguin's slide, Spark Mandrill's sparks, Flame
  Mammoth's oil as it lands, the charged Chameleon Sting
- Space works in a saved game's name also when it's the fire key; Enter ends the name
- The left arrow goes back in a saved game's name
- X, hurt as he climbs off the top of a ladder, holds on to the next one
- Oil that Flame Mammoth has lit burns up. In the original it can be lit again and again
- Mega Tortoise's grenades can be shot down, with two shots
- X breaks up in three rings, not two

## Your own art
1. Switch on **Save the game's art** and play. Each sprite, block and screen seen is saved as a PNG in a folder named `art`,
   beside `mmxdos.ini`.
2. Copy those you want to change, and `colours.txt`, into a folder named `pack` beside `mmxdos.ini`. Paint them. Keep the
   files' names; folder names don't matter.
3. Switch on **Your own art**. Off and on again shows your latest changes.

A picture can have its original size, or exactly 2, 3 or 4 times that, with see-through parts. Fades, flashes and X's
weapon colours apply to painted art too. Upscale and the smooth filter are left out while art is in use.

The files in `art` are Capcom's pictures: share only what you've drawn yourself.

## Your own music
Put OGG, FLAC, MP3 or WAV files in a folder named `music` beside `mmxdos.ini`, and switch on **Your own music**. A song
without a file stays the game's.

| File names (small letters) | |
|---|---|
| `highway` `launchoctopus` `chillpenguin` `armoredarmadillo` `flamemammoth` `stormeagle` `boomerkuwanger` `sparkmandrill` `stingchameleon` | the stages |
| `sigma.1` to `sigma.4` | the fortress |
| `boss`, or `boss.chillpenguin` and so on | the boss fights |
| `title` `select` `select.sigma` `weapon` `clear` `zero` `ending` `credits` | the rest |
| `snow`, `op_boss`, `shigma_a`... | any song, by its file in the game's `XMI` folder |

Songs start over at their end, or at their loop: `LOOPSTART` and `LOOPLENGTH` (or `LOOPEND`) tags in samples, or a WAV's
own loop.

**General MIDI:** put a SoundFont (`.sf2`, `.sf3`) in the `music` folder and set **Music card** to `general-midi`. Free
ones are GeneralUser GS, FluidR3 GM and TimGM6mb; none is included.

**MT-32 and other MIDI devices:** set **Music card** to `midi-device`, and **MIDI device** to its number. It can be real, or
a program such as [Munt](https://sourceforge.net/projects/munt/), with your own ROMs. On Linux, join the port to a program
with `aconnect`. Not on Android.

## Files
Settings (`mmxdos.ini`), save states, screenshots, best times and the log are kept beside the program, so the folder can be
moved as it is. If it can't be written to, they are in your user folder instead (`%APPDATA%\mmxdos` or
`~/.local/share/mmxdos`). They also stay there if there are any from before; an empty file named `portable.txt` beside the
program changes that.

## Command line
Every setting works on the command line, for that run only: `mmxdos --aspect integer --music 50`. `mmxdos --help` lists them.

| | |
|---|---|
| `--game FOLDER` | where the game is |
| `--stage NAME` | a new game, straight in a stage: `chillpenguin`, `sigma.2`, or 0 to 12 |
| `--load SLOT` | go on from a save state |
| `--mute` | no sound |
| `--original` | run every routine from `MMXRUN.EXE` |

## Help
Report problems at https://github.com/wootbeer/mmxdos/issues, with the log from the About page. Please don't attach game
files or save states.
