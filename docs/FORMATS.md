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

## Palette chunks
Sprite, block and screen files end with a palette chunk (`palette_unpack`, `0x33BC1`): a word,
the first byte in the 768-byte VGA palette (so colour * 3), a word, the number of bytes, then the
bytes, 6-bit R, G, B. Screens set colours 0-127, stages 0-127 or all 256, sprites their own band:
X (`MEGA*.FRS`) 128-159, Zero 176-191, Sigma 208-255, the hearts 192-207.

## FRS: sprites
`frs_unpack` (`0x34AD3`). `tools/show.py X.FRS` puts every frame side by side.
| Size | What |
|---|---|
| word | number of frames |
| per frame: 18 words | header: hitbox left, right, top, bottom (from the hot spot); words 4-15 more boxes (mostly 0); words 16, 17 where the picture's corner is from the hot spot |
| per frame: 2 bytes | width / 8, height |
| per frame: 9 * (width / 8) * height | each row, each group of 8 pixels: a mask byte (bit 7 the first pixel, 1 drawn), then 8 colour bytes |
| | palette chunk |

## BLS: a stage layer's blocks
`bls_unpack` (`0x33FA0`). `tools/show.py X.BLS` shows them 16 to a row.
| Size | What |
|---|---|
| word N | number of blocks |
| 256 * N | the blocks, 16x16 pixels, colour 0 see-through |
| N | an attribute byte for each block (ORed into the layer's table; collision?) |
| word A, A * N | A more tables of a byte a block (0 or 2 of them) |
| word B, 2 * B * N | B tables of a word a block (always 0 in the game's files) |
| | palette chunk |

## SCS: a stage layer's map
`scs_unpack` (`0x3491F`), then `scs_objects` (`0x34A0F`) for layer 1.
| Size | What |
|---|---|
| word W, word H | size in blocks (16 pixels): the screen is 20 x 13 of them |
| 2 * W * H | block numbers, a row at a time |
| word, word | start position, in blocks |
| word N | enemies and objects (0 for layers 0 and 2) |
| per object, 16 bytes | word type; byte (kept in the object), byte; words x, y (blocks); two more pairs of words, in blocks (a range it's active in?); still to name. How many object slots a type takes comes from a table in the game, not the file |

Layer 0 is the background (its own BLS), layer 1 the stage (with the objects), layer 2 the
foreground, drawn with layer 1's blocks. Some layers have an `A` after the number
(`STG3L0A.SCS`). `tools/show.py gamefiles/LVL/STG0` puts the layers of a stage on top of each other
(the background without its scrolling).

| Files | Stage | Music |
|---|---|---|
| `STG0` | the intro highway (Vile) | `OPENING.XMI` |
| `STG1` | Launch Octopus | `OCEAN.XMI` |
| `STG2` | Chill Penguin | `SNOW.XMI` |
| `STG3` | Armored Armadillo | `ROAD.XMI` |
| `STG4` | Flame Mammoth | `FACTORY.XMI` |
| `STG5` | Storm Eagle | `SKY.XMI` |
| `STG6` | Boomer Kuwanger | `TOWER.XMI` |
| `STG7` | Spark Mandrill | `POWER.XMI` |
| `STG8` | Sting Chameleon | `FOREST.XMI` |
| `BOS0`-`BOS3` | Sigma's fortress, 1 to 4 | `UNDER`, `CITY`, `BOSS`, `LAST.XMI` |

The weapons, as the game names them: Homing Torpedo, Shotgun Ice, Rolling Shield, Fire Wave,
Storm Tornado, Boomerang Cutter, Electric Spark, Chameleon Sting.

## The CD
The CD image holds the same `MMX` folder, the installer (`INSTALL.BAT`, `INSTMMX.EXE`), the
Capcom intro animation `CAPCOM.FLI`, and an unrelated demo (`TANGDEMO`). No CD audio.
