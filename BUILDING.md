# Building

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
