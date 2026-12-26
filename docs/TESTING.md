# How the port is tested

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
