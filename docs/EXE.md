# MMXRUN.EXE

- 1,588,083 bytes, SHA-1 `f416de3dce75c5e42ff5356a80ee0698ce6e35b7`.
- Watcom C/C++32 (the run-time says 1988-1994, so 10.0 or 10.0a), 32-bit flat model, linked
  with the DOS/4GW Professional extender bound in (Rational Systems, 1990-1993).
- Sound and music: Miles Audio Interface Library (AIL) 3.02, with the `.MDI`/`.DIG` drivers in
  `DRV/` picked by `SETSOUND.EXE` (`MDI.INI`, `DIG.INI`).
- No debug info and no symbol names: every name in the decomp is ours.

## Layout of the file
| Offset | What |
|---|---|
| `0x00000` | DOS/4GW stub (MZ), then its `BW` blocks |
| `0x25214` | the game's own MZ stub; its `e_lfanew` points at the LE header |
| `0x270CC` | LE header, object table, page table, fixup tables |
| `0x58214` | data pages (counted from the game's MZ stub, `0x25214 + 0x33000`) |

LE pages are `0x1000` bytes, 300 of them, the last one `0x95F` bytes.

## Objects
| # | Base | Size | Pages | What |
|---|---|---|---|---|
| 1 | `0x010000` | `0x067A8B` | 1-104 | code (the source's `section code`) |
| 2 | `0x080000` | `0x234970` | 105-300 | data: `0xC395F` bytes in the file, the rest bss (`section data`, `section bss`) |

Entry point `0x73290` (Watcom's start-up), stack at the end of object 2.

All 22,569 fixups are 32-bit offsets (LE source type 7). In the file the fixed-up dword holds
the offset in the target object; the loader adds the object's base. One fixup at the very end of
the data reaches past the last byte stored in the file, into the zeros after it.

## Rough map of the code
From the strings each part refers to. To be refined as routines get named.

| From | To | What |
|---|---|---|
| `0x10000` | ~`0x37000` | the game (title, menus, stages, enemies and bosses: file names of every stage, sprite and sound) |
| ~`0x37000` | ~`0x43000` | Miles AIL 3.02 |
| ~`0x43000` | `0x77A8B` | more game code (`0x528E0` loads game files), the Watcom C library and start-up |

## The decomp source
`tools/gen_asm.py` writes `decomp/MMXRUN.ASM` from your EXE:
- code is found by following the flow from the entry point, every fixup into the code, and the
  jump tables of the switch statements (`jmp [cs:reg*4 + table]`)
- every reference to an address in the program is a label (`sub_`, `loc_`, `jt_`, `dat_` + the
  address), so the source can be changed and moved
- an instruction NASM encodes differently from the original (other but equal forms of the same
  instruction) is written as bytes, with its text in a comment

`tools/build.py` assembles it three times: as is, with the code moved and with the data moved.
Every dword that moves with an object is a fixup to that object, and that set has to equal the
original's. The DOS/4GW stub and the LE header and tables come from your EXE; the fixup records
are written again from the source's fixups, in the order the original linker put them.

After the flow, the gaps are tried from their start (past the padding between routines) as
routines of their own; one is kept when it decodes cleanly inside its gap (or jumps into a known
routine's tail). 98.8% of the code is decoded as instructions, 1,525 routines; the rest is data
in the code (tables), kept as bytes.

Names come from `decomp/symbols.txt`; everything else is named by its address.
