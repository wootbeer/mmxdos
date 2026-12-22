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
`FRS`, `BLS`, `SCS`, `STS` and `OVS` all start with the byte `03` and look LZ-packed (runs of
two-byte back references such as `11 0F 23 0F 35 0F`). The unpacker is in the EXE; finding it is
an early task, as everything the port draws comes through it.

## The CD
The CD image holds the same `MMX` folder, the installer (`INSTALL.BAT`, `INSTMMX.EXE`), the
Capcom intro animation `CAPCOM.FLI`, and an unrelated demo (`TANGDEMO`). No CD audio.
