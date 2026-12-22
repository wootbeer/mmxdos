# Plan

The same path as [mmdos-duo](https://github.com/wootbeer/mmdos-duo): first a decomp that
builds back to the original, then every routine as C checked against the original, then a
native program on that C with the extras.

## 1. Byte-exact decomp (done)
- [x] Read the LE executable inside the DOS/4GW bound EXE (`tools/le.py`)
- [x] Make NASM source from your EXE (`tools/gen_asm.py`), labels for every reference
- [x] Build `MMXRUN.EXE` back from it, fixups made from the source, SHA-1 match (`tools/build.py`)

## 2. Map the program
- [ ] Find the rest of the code (routines reached only through tables or pointers), so all of
      it is instructions
- [ ] Find the Watcom C library routines (by matching Watcom 10.0's `clib3r`) and Miles AIL 3.02;
      name them. They don't get converted: the port has its own
- [ ] Name the game's routines and variables, a symbol file the generator reads
      (`decomp/symbols.txt`), so the source reads as names, not addresses
- [ ] The unpacker for the `03` files; then tools that show sprites, stages and screens
      ([FORMATS.md](FORMATS.md))

## 3. The game as C
- [ ] A test rig that runs the original code (a 386 flat-model interpreter with the DOS/4GW,
      VGA, keyboard, timer and AIL calls it makes) and checks a C routine call by call against it
- [ ] Convert the game's routines to C, the way mmdos-duo did ([its CONVERTING.md](https://github.com/wootbeer/mmdos-duo/blob/main/docs/CONVERTING.md))

## 4. The port
SDL2, CMake; Windows, Linux, Steam Deck, Android. The original's look and play by default.
- [ ] Video: VGA mode 13h (320x200) and the palette to a window, full screen, scaling, filters
- [ ] Input: keyboard, gamepad on every screen, remapping, touch on Android
- [ ] Sound: the RAW effects and XMI music without AIL (an OPL/General MIDI synth, soundfont)
- [ ] Saves in `MMX.GMS` as the original, settings in an ini, portable mode

## 5. Extras (off by default)
Ideas from our other ports; pick and order them:
- Widescreen (more of the stage on each side), integer scaling, CRT / LCD / scanline filters
- Save states, rewind, quick restart of a stage
- Higher frame rate with interpolation, game speed
- Replacement packs for sprites and music, custom music per stage
- Cheats and a stage select; fixes for the original's bugs, each a setting
