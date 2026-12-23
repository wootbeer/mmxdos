# C that compiles to the original

Routines written to compile, with the game's own compiler (Watcom C/C++ 10.0a), to the bytes of
`MMXRUN.EXE`. Check them with:

```
python3 tools/wmatch.py match/*.c
```

See [BUILDING.md](../BUILDING.md) for what it needs. `mmx.h` declares what they use, by the
names in `decomp/symbols.txt`; how the game was compiled is in its first comment.

The game's structures use bitfields, and the code shows it: a one-bit test compiles to a byte
`test`, which neither a `char` nor a `short` does (`mmx.h` has `struct object_flags`,
`struct upgrades`; `struct keys` is a one-byte parameter of bits). A test of several bits at
once (`test word [x], 0x210`, `test byte [x], 0x82`) comes from reading a 16-bit word as an
int: `AS_INT` in `mmx.h`.

One file here is one of the game's source files, its routines in the order the game has them,
so that the compiler lays them out as the original (it shares code between neighbours: a
routine can end by jumping into the one before). A file can be started with some of its
routines: each is checked at its own address.

| File | Routines | Addresses | |
|---|---|---|---|
| `sound.c` | 17: start-up, loading, effects, music | 0186B7-018F8D | the whole file, and its strings |
| `player.c` | 9: rubble, the buster's charge and its sound, X hurt; X's frame after a big shot, a solid enemy at a pixel, shooting, a frame's shooting form, the charge sparkles | 018F8E-019409, 01A3A9-01A3E9, 01B55A-01B9C7 | X's file, in part; `player_climb` (01940A, the right size) and `player_air` (019798, four instructions off) are written but not yet matching |
| `ship.c` | 1: the battleship's engine sound | 05268E | |
