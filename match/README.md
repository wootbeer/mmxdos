# C that compiles to the original

Routines written to compile, with the game's own compiler (Watcom C/C++ 10.0a), to the bytes of
`MMXRUN.EXE`. Check them with:

```
python3 tools/wmatch.py match/*.c match/enemies/*.c
```

See [BUILDING.md](../BUILDING.md) for what it needs. `mmx.h` declares what they use, by the
names in `decomp/symbols.txt`; how the game was compiled is in its first comment. `names.h` has the
numbers they share: keys, flags, X's states, stages, weapons, sounds, the objects that are let out, frames.
The names are from the manual and the game's texts where those have one, or else say what the thing does. An
enemy's file names its own state bits at the top (`#define walking s1`, used as `me->state.b.walking`).

The game's structures use bitfields, and the code shows it: a one-bit test compiles to a byte
`test`, which neither a `char` nor a `short` does (`mmx.h` has `struct object_flags`,
`struct upgrades`; `struct keys` is a one-byte parameter of bits). A test of several bits at
once (`test word [x], 0x210`, `test byte [x], 0x82`) comes from reading a 16-bit word as an
int: `AS_INT` in `mmx.h`. On a 16-bit value in a register or a local it is a cast of the
result instead: `(short)(hit & 4)`.

One file here is one of the game's source files, its routines in the order the game has them,
so that the compiler lays them out as the original (it shares code between neighbours: a
routine can end by jumping into the one before). A file can be started with some of its
routines: each is checked at its own address.

What an interrupt sets is `volatile`: the keys (`keys_held`, `scan_code`...), `skip_key`, the
timer's `ticks`. The compiler reads those each time and keeps every store, which the original
shows. Tests of the keys are of a byte, `KEY` in `mmx.h`.

The locals are `long`, not `int`: both are 32 bits, but where two registers would do equally well
the compiler can choose differently for one and the other, and several routines only match with
`long`.

Sums a routine repeats (`set + 16`) are written out where they are used: the compiler works them out
once, at the top, by itself. Keeping them in locals gives them other registers.

`x = c ? a : b;` and `if (c) x = a; else x = b;` aren't the same to the compiler either: the first gives
the value a temporary of its own (`player_air`, matched by the second).

**The game comes from the first Watcom 10.0, not 10.0a.** 10.0a compiles the routines below to the
game's bytes, but its C library is not quite the game's: in the module `timeutil` 10.0a tests the
summer time rule for being empty before it works out the dates, and the game does not. Watcom's notes
on 10.0a (`A_LEVEL/README.A` on its CD) list that test as a fix to `localtime()`.

That is not what keeps the last routines from matching. The pre-release of 10.0 ("Limited
Availability", March 1994) and 10.0a (September 1994) come before and after the game's compiler. The
pre-release matches 485 of the 506 that 10.0a does, and no others. On the nearest misses (`text_run`,
`ending`, `save_screen`, `maverick_intro`, `object_take_shots`, `player_update`) the two come equally
close, and on none does the pre-release come closer. So the rest is more likely in how the C is written:
the compiler's own temporaries coming after the locals on the stack (`ending`, `save_screen`,
`status_screen`, `object_take_shots`).

What a function returns matters after the call too. `layer_render`, `object_despawn_off` and others
return a `short`, and a test of it is a short's: `if ((short)(land_hit & 4))`. Said so, the compiler
keeps the result in ax and puts what follows in edx; with an `int` it takes eax again (`player_door`
and `object_5A_slimer_foam`, matched by it).

The enemies (`enemies/`) had a source file each, it seems: routines share an ending only within an
enemy and what it calls, and the routines here only match compiled that way. What they are like:
the object also under a second name (`me = obj;`), a pointer to each of its parts taken at the top
(`part1 = &obj[1];`), `if (!obj->flags.on_screen)` first, and a value given inside the next
expression (`obj->top = (obj->y = n - 1) + ...`).

The intro's enemies are written another way than the rest: a `short` compared with `(short)3`, a word's
bit tested as `(unsigned char)(steps & 1)`, `/ 8` where others shift, and, in some files, no
prototype that agrees with the others' (`palette_set_band`'s third argument an `int` here, a `short`
there).

Most of the big enemies that don't match yet are off only by where the compiler keeps a local: which of
its variables shares a stack slot with which, or the order of the slots. What decides that is how the
original's source named and reused its variables, which the machine code doesn't tell; `rt_55j.c` has
every instruction right but for that. One variable for all of a routine's loops isn't one slot: the
compiler splits it, and gives each loop another place than it would give a variable of its own
(`enemy_0B_falling_block`, matched by it).

A 16-bit field loaded with `& 0xFFFF` matters too: without it the last `short` loaded stays in its
register, with it all of them go to the stack (`palette_zones`, matched by it).

What did move some of them: a `short` local instead of a `long` one also changes where the
compiler puts its temporaries (`dialog_box_open`, matched by it), and one variable used for several
loops (`stage_select`, closer by it). The game isn't C++: `wpp386` loses many of the routines that
`wcc386` matches.

| File | Routines | Addresses | |
|---|---|---|---|
| `sound.c` | 17: start-up, loading, effects, music | 0186B7-018F8D | the whole file, and its strings |
| `player.c` | 8: X on a ladder, rubble, the buster's charge and its sound, X hurt, his frame after a big shot, X on the ground | 018F8E-01AE0E | the first of X's files, whole |
| `update.c` | 5: a solid enemy at a pixel, shooting, a frame's shooting form, the charge sparkles, X held | 01B55A-01BA57 | the second of X's files, from 01AE0F: its map attributes are 32 bits wide (`ATTR_INT`), player.c's 16; `player_update` (01AE0F, X's main routine) is written, two instructions off |
| `sprite.c` | 9: the sprite lists, the energy bars | 01BA58-01BEBC | the lists the frame's sprites go in |
| `xstates.c` | 16: X beaming in and landing, dropped in, standing, posed, talking, beaming out, gone, getting a part, shown, winning, frozen, at a boss door, stunned (types 4-7, 9-0D, 0E-11, 13, 16); `cos_deg`, `sin_deg` | 01BEBD-01D12B | X's states other than play, by `player.type` (`player_types`, 082D92): the whole file |
| `shots.c` | 7: X firing (`shot_fire`), the shots' frame, the weapon's energy bar, the plain shot, the charges | in 01D581-01E322 | X's shots, by `shot_types` (082DEE). Written but not matching: `object_take_shots` (01D12C, only stack places differ) |
| `weapons.c` | 18: the special weapons' shots, plain and charged | 01E323-02154E | whole |
| `objects.c` | 35: running, touching and drawing the objects, items dropped, platforms, aimed flight, X hurt, objects in and out of view, the energy and life capsules | 02154F-023025 | whole |
| `effects.c` | 108: the objects others spawn (types 0-0x6E): explosions, debris, enemy shots, items | 023026-028CD4 | the whole file |
| `stages.c` | 49: each stage's maps, music, sounds and sprites, its boss's; X's frames, the weapons' frames and sounds | 02C944-03365B | the whole file, and its strings |
| `main.c` | 60 of 67: main and the game's loop, reading files, the timer, the keyboard, the camera, dialogs, animation scripts, the bosses' poses, X's new weapons | 010010-0186B6 | the whole file is written; the big screens (stage select, status, a boss's introduction) and a few small routines are off by registers and stack slots |
| `menus.c` | 24 of 27: the options and MMX.OPT, text, pictures, the opening, the options menu, the credits, saved games | 028CD5-02C943 | the ending and the save screen have a few locals in other places on the stack, `text_run` is one jump off |
| `ship.c` | 1: the battleship's engine sound | 05268E | |
| `enemies/` | 146 of 161: a file for each enemy or boss | in 045000-070FFF | all of them are written; the 15 that don't match say above them how far off they are (`NOT YET MATCHING`) |
