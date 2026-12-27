# Building

## The port
**Linux:**
```
sudo apt install cmake gcc libsdl2-dev
cmake -S port -B build/port
cmake --build build/port
```
Put your game in `gamefiles/` here, or beside the program, and run `build/port/mmxdos`.

**Windows:** the same in [MSYS2](https://www.msys2.org/) (MinGW-w64 and SDL2), or from Linux with
`-DCMAKE_TOOLCHAIN_FILE=port/mingw.cmake`. `SDL2.dll` goes beside `mmxdos.exe`. Visual Studio's compiler isn't
supported.

**Android:** `android/build.sh`, with the SDK's own tools and SDL2's source; its top says what it needs. Without a `KEY`
it signs with a test key. For releases, always use the same key of your own: Android only installs an update that's
signed as the last one was.

### Packages
None has any of the game's files in it.
```
port/sdl.sh /path/to/SDL2-2.30.11 build/sdl
SDL2_SO=build/sdl/libSDL2-2.0.so.0 port/package.sh linux build/port dist
SDL2_DLL=/path/to/SDL2.dll port/package.sh windows build/win dist
```
The version is in `port/VERSION`; raise it, and add to `CHANGELOG.md`, for each release.

The Linux package needs glibc 2.34 or newer, and `port/sdl.sh` builds the SDL2 in it to need no more than that.

## The decomp
Needs Python 3, [NASM](https://www.nasm.us/) 2.15 or newer, the capstone module
(`pip install capstone`) and your `MMXRUN.EXE` in `gamefiles/`.
```
python tools/build.py
```
The assembly is the game's own code, so it isn't in the repo: the first run makes
`decomp/MMXRUN.ASM` from your EXE with `tools/gen_asm.py`. Then it builds `build/MMXRUN.EXE` and
checks that it matches the original byte for byte. Works the same on Windows, Linux and WSL.

To make the assembly again (after a change to `gen_asm.py`), delete `decomp/MMXRUN.ASM` and run
the build again, or run `python tools/gen_asm.py gamefiles/MMXRUN.EXE` yourself.

## Tools
- `tools/le.py EXE` prints the LE header, the objects and the fixups of the EXE
- `tools/gen_asm.py EXE` makes `decomp/MMXRUN.ASM`
- `tools/build.py` builds and checks `build/MMXRUN.EXE`
- `tools/unpack.py FILE...` unpacks the game's packed files (FRS, BLS, SCS, STS, OVS)
- `tools/show.py FILE...` PNGs of screens (STS), sprites (FRS), blocks (BLS) and whole stages
  (`gamefiles/LVL/STG0`); needs `pip install pillow`. They are your game's pictures: keep them to
  yourself

- `tools/analyze.py routine ADDR` what a routine calls, who calls it, its strings; `dis ADDR` its
  code with names; `strings PATTERN`; `unnamed` the most-called routines without a name

Names go in `decomp/symbols.txt` (`ADDRESS name ; note`). After a change there, delete
`decomp/MMXRUN.ASM` and build again.

## Test rig and C
Needs Python 3, gcc and `pip install unicorn`.

```
python3 rig/verify.py
```

builds `game/*.c` and checks every converted routine against the original (see
[rig/README.md](rig/README.md)). To convert a routine: write it in `game/`, add it to the
`ROUTINES` list in `game/mmx.h`, add a state maker for it in `rig/verify.py`, and run the check.

## Byte-matching C (Watcom)
The game was compiled with Watcom C/C++ 10.0 (the EXE's run-time banner is of 1988-1994, and C
written for 10.0a compiles to the same bytes; the game's
C library is that of the first 10.0, see `match/README.md`). `match/` holds routines written that way;
`tools/wmatch.py` compiles them with the game's compiler and checks each one byte for byte
against your EXE, with its relocations resolved from `decomp/symbols.txt`:

```
python3 tools/wmatch.py match/*.c
```

Needs Watcom 10.0a from your own copy: the folder that holds `BINNT`, `BINB`, `BIN` and `H` (on
the 10.0a CD it is `WATCOM`). Point `WATCOM_DIR` at it, or put it (or a link to it) at `watcom/`
here; it is not committed. On Windows its own Windows compiler is run; elsewhere the same through
Wine if it is there (with 32-bit support), else the DOS one in DOSBox (`apt install dosbox`),
which gives the same code but takes far longer. `-v` prints both
listings of a routine that differs.

When a routine has the right instructions but registers or stack slots the other way round,
`tools/permute.py` tries small edits that don't change its meaning (the order and types of the
locals, which counter a loop uses) until it matches:

```
python3 tools/permute.py match/weapons.c sting_update -t 120
```

The options: `wcc386 -3s -s -olsa`: the stack calling convention (and so the C library built
for it), no stack checks, loop optimization, optimizing for size (which is what gives the
routines their stack frames and `enter`) and relaxed aliasing (`-oa`: it decides which register
a value goes through in a dozen routines). Not `-or` (it reorders stores), `-oe` (a routine that
matches no longer does) or debug information (`-d1+` turns the loop optimization off). `-oi` and
`-om` aren't settled: nothing matching so far compiles differently with them. The Miles AIL routines are `__cdecl` ([match/mmx.h](match/mmx.h)).

`match/` and `game/` are two sides of the same work: `game/` is C the rig runs and checks by
behaviour, `match/` is C that compiles to the original.
