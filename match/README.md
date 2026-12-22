# C that compiles to the original

Routines written to compile, with the game's own compiler (Watcom C/C++ 10.0a), to the bytes of
`MMXRUN.EXE`. Check them with:

```
python3 tools/wmatch.py match/*.c
```

See [BUILDING.md](../BUILDING.md) for what it needs. `mmx.h` declares what they use, by the
names in `decomp/symbols.txt`; the conventions are in its first comment.

| Routine | Address | File |
|---|---|---|
| `sound_play_then` | 018AB5 | `sound.c` |
| `sound_replay` | 018AE7 | `sound.c` |
| `ship_engine` | 05268E | `ship.c` |
