# The game's files

First notes, from looking at the files. They get filled in as the loaders are decompiled.

| Folder | Files | What |
|---|---|---|
| `FRS/` | 135 `*.FRS` | sprite frames (X, enemies, bosses, weapons, items). `MEGA0000-0015.FRS`: X, one per armour / weapon colour set |
| `LVL/` | `*.BLS`, `*.SCS` | stages: `STGnLm` stage n (0-8), layer m (0-2); `BOSnLm` the Sigma fortress; also intro (`OPD`), credits, ending, the suit and weapon-get screens |
| `STAT/` | `*.STS`, `BOSSCRN2.OVS` | full screens: title, options, load / save, weapon select, boss intro, Capcom logo |
| `RAW/` | 114 `*.RAW` | sound effects and voices: 8-bit unsigned PCM, mono, no header |
| `XMI/` | 32 `*.XMI` | music, Miles extended MIDI (XMIDI) |
| `DRV/` | `*.MDI`, `*.DIG`, `SETSOUND.EXE` | Miles AIL 3 sound drivers and setup; `MDI.INI`/`DIG.INI` hold the choice |
| | `MMX.GMS` | saved games (310 bytes) |
| | `MMX.OPT` | options (20 bytes: controls, sound) |

## The packed files
`FRS`, `BLS`, `SCS`, `STS` and `OVS` are packed the same way (`tools/unpack.py`):
- the first byte is `03` in every file; the game skips it (it reads the file to
  `packed_buffer` and unpacks from the byte after)
- the rest is LZSS, the classic Okumura kind (`lzss_byte` at `0x33E81`): a 4096-byte window, all
  zeros at the start, written from `0xFEE`; a flag byte read bit 0 first, 1 a literal byte, 0 a
  reference `b1 b2` to window position `b1 | (b2 & 0xF0) << 4`, `(b2 & 0x0F) + 3` bytes long

## STS, OVS: full screens
Unpacked, 64,388 bytes (`tools/show.py` makes a PNG):
| Offset | Size | What |
|---|---|---|
| 0 | 64000 | 320x200 pixels, a row at a time, one byte a pixel |
| 64000 | 4 | first colour (word), bytes of palette (word): `0, 0x180` |
| 64004 | 384 | 128 colours, 6-bit R, G, B |

Colours 128-255 aren't in the file: the game keeps its own colours there (sprites, the HUD).
`LOADGAME.STS` and `SAVEGAME.STS` are 384 bytes longer: still to look at.

## FRS: sprites
`frs_unpack` (`0x34AD3`) reads a word, the number of frames, then for each frame 18 words of
header (position, size, hot spot, ...; still to name) and its pixels. `DOT.FRS` unpacked shows a
round 6x6 dot in colours `0xE4`/`0xEF`.

## BLS, SCS: stages
Still to look at. `SCS` starts with words that look like a map of block numbers.
## The CD
The CD image holds the same `MMX` folder, the installer (`INSTALL.BAT`, `INSTMMX.EXE`), the
Capcom intro animation `CAPCOM.FLI`, and an unrelated demo (`TANGDEMO`). No CD audio.
