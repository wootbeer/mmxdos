# The port

Mega Man X for DOS as a native program for Windows, Linux and Android (SDL2). It plays from your own copy of
the game: nothing of it is in here.

## How it works
It is one game made of two kinds of routines:
- the ones that are C already run as C: 530. 105 were written for it ([game/](../game)), 265 are made from the
  byte-matching source ([match/](../match)) by `tools/port_c.py`, and 160, the enemies and the bosses, are that
  source as it is written, but for its pointers, by `tools/port_enemies.py` (both in `engine/`);
  62 of them wait for something (a tick, a key, the end of a fade) or call one that does: the menus, the opening,
  the ending, the loaders, the main loop (`engine/waits_*.c`). They go back to the interpreter at every call and wait,
  and keep their variables on the game's own stack, so a save state can be made in the middle of any;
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
| `engine/` | routines made from `match/`: X, his weapons, the objects, the stages, sound. Not edited: change `match/` and run `tools/port_c.py` (needs pycparser and your `MMXRUN.EXE`) |
| `engine/enemies/` | the enemies and bosses ([ENEMIES.md](../docs/ENEMIES.md)): a file each, `match/enemies/` with its names and comments, where only the pointers kept in the game's memory are written another way (`port.h` tells how) and `view_left` and `view_right` move the Wide mode's edges. Not edited, but for `port.h`: change `match/enemies/` and run `tools/port_enemies.py` |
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

## Build
Linux: `apt install cmake gcc libsdl2-dev`, then
```
cmake -S port -B build/port && cmake --build build/port
build/port/mmxdos
```
Windows: the same with [MSYS2](https://www.msys2.org/) (MinGW-w64, SDL2), or from Linux with
`port/mingw.cmake`. `SDL2.dll` goes beside `mmxdos.exe`.

`port/package.sh` packs a build as a zip or a tar.gz, without any of the game's files.

Steam Deck: the Linux build. In desktop mode, unpack it, put your game in its `gamefiles`, and add `mmxdos` to Steam as a
non-Steam game (`mmxdos.png` is its picture). It starts in full screen there, and the Deck's controls are a gamepad.

Android: `android/build.sh` makes `android/build/mmxdos.apk` with the Android SDK's own tools and SDL 2's source; what
it needs is at its top. It asks for the game's folder when it's first started and copies it into the app, so saves are
in the app's own copy, and go with it if it's removed. Android's Files app has the app's folder as a place of its own,
`Mega Man X (DOS)`: copy your `music` and `pack` folders in there, or the saves out.

The music needs `SAMPLE.OPL` from the game's folder (its instruments); without it there are only the
effects.

All of your copy's files are needed; if one is missing, the program says which. Your game goes in a folder named `gamefiles` beside the program, or say where it is with
`--game FOLDER`. `--help` lists the rest. Saves (`MMX.GMS`) and options (`MMX.OPT`) are written there,
as the original does.

## Controls
The keys are the game's own, as set in its Options: Space fire, Alt jump, Ctrl dash, Tab weapon, Esc
the status screen, and the arrows. F11 or Alt+Enter: full screen. F12: the settings.

Gamepad (it follows the game's options too): A jump, B and X fire, right shoulder dash, left
shoulder weapon, Y and Start the status screen, the D-pad or left stick, Back the settings. In menus
A and Start pick, and B is Esc.

## Settings
F12, or Back on a gamepad. The game waits while they're open. As they come, the game looks, sounds and
plays as the original.
- **Game:**
  - Speed, 50 to 150%. Music and sound go with it and keep their pitch
  - Pause in background: the game waits while another window is in front
  - Skip the opening: straight to the title. The opening still comes if you leave the title alone
  - Shorter pauses: a quarter of those at the Mavericks' introductions, the stage select, the status screen
    and when a weapon is won. The opening's and the ending's stay, as they're for reading
  - Fire button: `rapid` shoots on while it's held, and then the buster doesn't charge; with `self-charging` the
    buster charges by itself, and a press fires what's charged. The Fire Wave stays as it is with both, since
    it needs the button held
  - Damage X takes: half, double, or `one-hit`: any hit is the last. A fall costs a life as ever
  - Fix the game's bugs: mistakes of the original put right, see [below](#the-originals-bugs)
  - Start this stage again, from its beginning, with the lives you have
- **Display:** full screen, the window's size, and the picture: 4:3 (as on the monitors of the time),
  stretch, or integer (every pixel the same whole size, as near to 4:3 as that allows)
  - Widescreen (off as it comes): more of the stage left and right, up to 64 pixels a side, as much as the
    window or screen has room for. `dimmed` darkens what the original wouldn't show, `bright` doesn't. The
    game plays the same: enemies still come and go where they did, so near the edges some appear or vanish
    in view. `wide` **changes play**: enemies and shots are active out to the edges. It goes only as far as
    the camera could, so nothing beyond a door wakes early, and boss rooms stay as with `dimmed`. Two kinds
    of enemies that need the same colours aren't both woken: one waits until the original's distance.
    Past a stage's ends, and beside menus and cutscenes, it's black
  - Filter (none as it comes): LCD, CRT, curved CRT, scanlines, smooth
  - Brightness, and colours: vivid, warm, cool, cinematic, muted, grey, or by stage: one of those for each
  - Screen rate: 60, 90 or 120 pictures a second at most, or the highest the screen can. On Android it asks the phone for
    that rate too, for those that keep games at 60. More is smoother with Smooth motion on; less saves battery. `own`
    leaves the screen as it's set
  - Show frame rate: the game's own pictures a second, and the window's
  - Show stage time: since the stage was picked, over all its lives, without the time in menus. A saved state keeps it.
    While it's on, each stage's best is kept too, in `mmxdos-times.txt` beside `mmxdos.ini`, and shown beside the time
    and on the page Best times. Not with a cheat on in the stage, or half damage
- **Enhanced video**, all off as it comes:
  - Upscale: 2x and 3x (Scale2x and Scale3x) or smooth, before any of the filters
  - Smooth motion: the stages move as evenly as your screen can show, not in the game's 35 pictures a second.
    Its pictures are a 35th of a second behind the original's, no more. The game itself runs just the same
  - Energy bars: the original's, at the edges in widescreen, small (thin lines in the corners), or off
- **Effects**, all off as they come:
  - Screen shake (soft, strong) and gamepad rumble: explosions, X hurt, a boss beaten
  - Flash when hurt, sparks from hits, muzzle flash, and bigger explosions with a ring and sparks
  - Light from shots, in each weapon's colour, from the buster charging and from explosions
  - Glow (soft, strong): what's bright shines a little over what's round it
  - Shadows: X and the enemies on the ground below them
  - Energy over enemies: a small bar over one that's hit, for a moment
  - Reduce flashing: colours go slowly from one to the next, and the effects' own flashes are fainter
  - Reduce motion: no shaking, the game's own sideways shake taken out too
- **Sound:** volume, the music's and the effects' own, and one each for X's sounds, everyone else's
  and explosions
- **Sound extras**, all off as they come:
  - More channels: the game plays eight sounds at once and leaves out any more (the mine cart in Armored
    Armadillo's stage fills them all); with this they are heard
  - Stereo effects: a sound comes from where it's made on the screen
  - Sound variety: each a little higher or lower, louder or softer
  - Reverb (room, hall, cave), bass boost, and music that makes room for the effects
  - Music card: Sound Blaster, General MIDI or a MIDI device, see below
  - Your own music, see below
- **Gamepad:** what each button does, and the stick's dead zone. The D-pad, Start and Back stay as they are.
  `weapon-back` goes to the weapon before; the original only has the next. Try it on the left trigger
- **Touch controls:** a pad and buttons over the picture; `auto` shows them from the first touch until a key or a
  gamepad is used. Their size, and how solid they are. The settings can be tapped too: a row, then the left or right
  of its value
- **Keyboard:** a second key for each of the game's buttons, the arrows too. The game's own keys go on
  working; its Options change those. There's one for the weapon before too
- **Save states:** nine slots, each with its picture. They keep the whole game at any moment, and are
  apart from the game's own saves. Two extras here are off until you turn them on:
  - Quick keys: F3 start the stage again, F4 fast forward while held (four times as fast), F5 save, F7 load, F6 and F8 the slot before and after,
    F9 a screenshot: a PNG of the window, in a folder named `screenshots` beside `mmxdos.ini`
  - Rewind: hold Backspace to go back. It keeps up to 128 MB, a minute or more

  - Carry on next time: the game starts where you were when you closed it, or when Android did. In `mmxdos-last.state`

  Gamepad buttons can be set to save, load, rewind, fast forward, start again and take a screenshot too.
- **Cheats**, all off as they come: never lose energy (falling still costs a life), never lose lives, full
  weapon energy, all weapons, all armour parts, all Heart Tanks and Sub-Tanks, the Hadouken at any energy
  and without its capsule. What they give isn't yours: it's gone when you switch them off, and never in the
  game's own saves. While a part or tank is given, the real one can't be found, so switch it off for that.
  `Go to` starts any stage at once, the four Sigma stages too; what you win there is kept

- **About:** the version, and the log: what the program ran into, your settings, the screen, the sound and the gamepad, with
  no folders or names in it. Copy it (on Android, share it) to go with a problem you report. It's also in
  `mmxdos-log.txt`, beside `mmxdos.ini`; that's written too when the program can't go on

### The original's bugs
They stay as they are, unless you switch on Fix the game's bugs. Then:
- `-` turns the music off, and on again. In the original it never comes back. A stage begun without the music has its own song
  when it's on again, not what's left of the last stage's
- `=` turns the sound effects off and on. In the original it does nothing, and sounds that should be cut short aren't
- Sounds the original plays without having loaded them are heard: Launch Octopus, Chill Penguin's slide, Spark
  Mandrill's sparks, Flame Mammoth's oil as it lands, the charged Chameleon Sting
- A space in a saved game's name is a space. With Space as the fire button, it ends the name there; now Enter does
- The left arrow goes back in a saved game's name. It does nothing in the original
- Hurt while climbing off the top of a ladder, X holds on to the next one. In the original he lets go of it
- Oil that Flame Mammoth has lit burns up, as he does it to be. It stays, and can be lit again and again
- Mega Tortoise's grenades can be shot down: two shots, as they take. In the original the second only looks as if it did
- X breaks up in three rings, not two with the third hidden behind the second

The `-` and `=` keys fail because the original never sets its own flags for "there's music" and "there are effects". The fix
doesn't set them either: the elevator in Boomer Kuwanger's tower would then wait for ever.

These are in the routines that are C, so not with `--original`. Known, and left as it is, since it would make the game harder: the
explosions of grenades and bombs hurt X only in their first moment, though the code to go on is there.

### Your own art
Paint over the game's sprites, scenery, menus and pictures:
1. Switch on Save the game's art and play. Each picture seen goes as a PNG into a folder named `art`, beside
   `mmxdos.ini`: `x` (him and his shots), `effects`, `bars`, and for each stage `chillpenguin-sprites`,
   `chillpenguin-blocks` (the stage, 16 x 16 a block) and `chillpenguin-back` (what's behind it). For the title, the menus and
   what's between the stages: `screens-pictures` (whole ones, 320 x 200), `screens-sprites` (the letters too),
   `screens-blocks` and `screens-back`. One of each, once.
2. Copy those you want to change, and `colours.txt`, into a folder named `pack`, beside `mmxdos.ini` or in the game's
   folder. Paint them. Keep the name; how the folders in it are named doesn't matter.
3. Switch on Your own art. Files are read as it's switched on, so off and on again shows what you've changed.

A file can be the size it was, or exactly 2, 3 or 4 times that, with see-through parts and soft edges. When the
game changes colours (fades, a hurt enemy's flash, X with another weapon) the painted ones change alike:
`colours.txt` has what they were. The blocks and frames meet without a gap, so mind the edges. While there are
files to use, Upscale and the smooth filter are left out.

The files in `art` are Capcom's pictures. Don't share them; share only what you've drawn.

### Your own music
Put files in a folder named `music`, beside `mmxdos.ini` or in the game's folder, and switch on Your own
music. OGG, FLAC, MP3 and WAV play; a song without a file stays the game's. The settings page says what's playing.

| Names (small letters) | |
|---|---|
| `highway` `launchoctopus` `chillpenguin` `armoredarmadillo` `flamemammoth` `stormeagle` `boomerkuwanger` `sparkmandrill` `stingchameleon` | the stages |
| `sigma.1` to `sigma.4` | the fortress |
| `boss`, or `boss.chillpenguin` and so on for one of them | the Mavericks' fights |
| `title` `select` `select.sigma` `weapon` `clear` `zero` `ending` `credits` | the rest |
| `snow`, `op_boss`, `shigma_a`... | any song by the name of its file in the game's `XMI` folder |

A file starts over at its end, or goes back to its loop: the tags `LOOPSTART` and `LOOPLENGTH` (or `LOOPEND`), in
samples, in an OGG or FLAC, or a WAV's own loop.

### General MIDI
The original could also play its songs on a General MIDI box (Roland's Sound Canvas, in `run.bat`). For that, put a
SoundFont, a `.sf2` or `.sf3` file, in the `music` folder (the first by name is taken) and set Music card to
General MIDI. Free ones are TimGM6mb, FluidR3 GM and GeneralUser GS; none comes with the port. Files of your own
music still come first.

### MT-32, and other MIDI devices
`run.bat` also has a Roland MT-32. Set Music card to `midi-device`, and MIDI device to its number (its name is
shown below): the songs' notes go to it, and it plays them. A real MT-32 or Sound Canvas on a MIDI cable will do, or a
program that acts as one: with your own MT-32 ROMs that's [Munt](https://sourceforge.net/projects/munt/), which adds
itself to Windows' MIDI devices. On Linux the devices are the kernel's (`/dev/snd/midi*`), and the number after
them is a port of ALSA's to join to a program with `aconnect`. Volume and Music set how loud it's told to play; the other sound settings don't reach it. Not on Android.

### Where they are kept
They are kept in `mmxdos.ini`, beside the program, and so are save states, screenshots, best times and the log: the
folder can be moved as it is, or kept on a stick. If that folder can't be written to (`Program Files`, say), they are in
your user folder instead (Windows: `%APPDATA%\mmxdos`, Linux: `~/.local/share/mmxdos`). They stay there too if there are
any from an earlier version; move them beside the program, or put an empty file named `portable.txt` there, to change
that. On Android they are in the app's own folder. Every setting works on the command line too, for that run only: `mmxdos --aspect integer
--music 50`. `--help` lists them. `--stage chillpenguin` (or its number, 0 to 12; `sigma.1` to `sigma.4`) starts a new
game straight in that stage, and `--load 3` goes on from save state 3. Save states (`mmxdos-1.state` to `-9`) are beside `mmxdos.ini`; they hold
the game's data, so don't share them.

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
  are the same as the rig's too (screen, memory, sounds).
- `tests/play/stage0.txt` to `stage12.txt` play every stage through on the port, boss and all, the last one on to the
  credits (`mmxdos-check gamefiles 25000 -i tests/play/stage2.txt -c`). `mmxdos-play` found the keys, by trying:
  no person has played them yet. Only stage 2 is without help. The others have lines marked `# aid` that give X some
  energy (or, for the last two bosses that need one, a weapon's) at a few places, and one that takes most of it, for
  Vile to win their first fight as the story has it. The fortress stages start with all weapons and armour.
- In all of those, over 400,000 frames, with `-v`: each routine's first 40 calls and every 64th after that, the C
  against the original. One thing differs: the dust X raises
  when he dashes or slides down a wall (`player_ground`, `player_air`). The original never sets which way it faces and
  takes what's left on the stack; here it always faces right. `-w` over the same stages: not a pixel differs. In six of the boss fights: a state saved plays on to the
  same, the art accounts for every pixel, and the effects, smooth motion, moved bars and sound extras leave the game's
  memory the same (but for the marks `mmxdos` puts in the code to be called there).
- `tests/keys.txt` presses Ctrl, Alt and Delete when they aren't among the game's keys. The original hands them to the
  PC's BIOS; the port goes on.
- `tests/weapons.txt` fires every weapon, plain and charged, and tries the Hadouken; with `-v`, no difference.
- Those play-throughs and the scripts in `tests/` run 90% of the lines of the C, and all but 26 of its 574 functions. What
  they don't reach was only tried with `-t`, below.
- The 13 stages' first 40 seconds were run with GCC's address and bounds checks on, some with every extra on, and the program with
  damaged settings, saves, states, music and art: no errors.
- The music was compared with the original in DOSBox, by what its driver writes to the sound chip
  (DOSBox can record it): eight songs, the first 27 to 33 seconds of each with loops and fades. Every
  note, instrument, voice and volume is the same. Played on `opl.c`, the
  loudness is typically within 0.2 dB, and `opl.c` against DOSBox's chip within about 0.5 dB by pitch range.
- `-W FILE` records the sound of a run as a WAV.
- Both test programs run in one go up to the script's first key, so the game's timer, and with it the
  opening, starts only then. The window doesn't: its game starts about 10 seconds sooner than
  `tests/highway.txt`'s.
- `-w FILE` draws the stages wide as well and compares the middle with the game's own picture: in the
  2,400-frame runs of all 13 stages and in `tests/intro.txt`, over 11,000 frames, not a pixel
  differs, and the game's own data is the same with it on.
- `-a FILE` is `-w` with the `wide` setting's play.
- `-S FRAME FILE` saves a state, plays on, loads it and plays the same again, then once more after
  rewinding: in all 13 stages not a byte differs.
- With every extra off, 1,800 frames of all 13 stages end with the same memory, byte for byte, as before there
  were any. `-X 0110...` switches them on in the order of `extras.h`, `-G FRAME STAGE` goes to a stage.
- With Fix the game's bugs off, all 13 stages' whole play-throughs (`tests/play/`, nearly 430,000 frames) end with the same
  memory and the same list of sounds as before it was there; with it on, all are still won. Oil burns up in
  them twice, six grenades are shot down, and one ladder is held on to.
- With every sound extra off, 1,800 frames of all 13 stages also sound the same, sample for sample, as before
  there were any; with them on, the game's memory is the same as without.
  Sound variety is a new throw of the dice each time, so a state played on twice isn't heard quite the same.
- With every effect off, 1,900 frames of all 13 stages end with the same memory and the same picture as before
  there were any; with all of them on (`-V 0110...`, in the order of `visual.h`) the memory is the same too.
- With smooth motion and the bars moved (`-I FILE`, `-H N`) the memory is the same in all 13 stages, and each of
  the game's own pictures is drawn as it draws them, to the pixel.
- `-D` saves the art of each of the 13 stages and `-P` draws them again from those files alone: not a pixel
  differs, and the game's memory is the same.
- The same for the other screens: in over 60,000 frames of the logos, the opening, the title, options, load, save,
  stage select, introductions, status and weapon screens, the ending and the credits, the art accounts for every pixel.
- With General MIDI (`-F FOLDER`) the memory is the same in all 13 stages, and a saved state plays on to the same.
- `-v` checks each call of a C routine against the original from the same state, and the calls inside
  it as well: about 200 are called in the first 25 seconds of the 13 stages, and all agree.
- `-C` leaves the routines that wait to the original, and `-L FILE` writes down every call of a C routine, so a run with
  `-c -L` and one with `-C -L` can be compared (without the lines that start with `>` or `library`; an address on the
  stack may differ, and so may the address of a file's name). The opening, title, options, load, save, stage select,
  status and weapon screens, the ending with its credits and all 13 stages with their bosses' halves were: the C makes
  the same calls in the same order. Where a screen runs as fast as it can, or an animation is timed, it can make a
  turn more or less, as on a faster machine.
- `-t TIMES` tries each routine in `engine/` that many times from the game as it is, with what it takes
  and uses set to other values, original against C. Over 150,000 tries from all 13 stages, none differs;
  89% of the lines in `engine/` have been run. What the original does with a variable it never set
  isn't followed: it gets 0.
- `-t -LIVES` does it for the enemies the way they live: each is woken with X near, then called 240 times,
  each time from where the last call left it, with things happening to it in between (X moves, it's hit, its
  state or step changes). For the enemies, build it with `cmake -DBOUNDS=ON`: some of what's tried the game never
  does (a fourth bomb of three), and there the original goes on with whatever is on its stack; the C is stopped
  instead, and the try left out or named as `past the end of an array`. Over 290,000 tries, no difference; in
  100,000 calls of lives, five places that no play comes to (an array's end, a set of sprites that isn't one). What they are tried with is from the machine code
  (`tools/port_asm.py`).
  Loading files and the dialogue are left out of it.
- Still the original's: most of the hand-written assembly (the screen, fades, unpacking), and what isn't in `match/` yet.
- With the C on, a long run ends elsewhere than the original's: the C takes none of the game's clock,
  as on a faster machine.

The game quits at the stage select unless it's in the folder its installer noted in the root of the drive
(`\CPXPC001.HPF`). The port has no such drive and knows your `MMXRUN.EXE` by its SHA-1, so it leaves that check out.

It writes to the game folder as the game does: give it a copy.

## Not there yet
- Releases to download
- Play by a person, on a PC, a Steam Deck and a phone: only programs and an Android emulator have run it so far
- The hand-written assembly (drawing, fades, unpacking) as C: it runs from your `MMXRUN.EXE` on the interpreter
