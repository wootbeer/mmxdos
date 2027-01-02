# What was left in the game

Found in the DOS game while decompiling it. None of it is in the game's manual or README. Whether any was known before
hasn't been checked.

## Cheat codes
Twelve, in a table at 083B0A of `MMXRUN.EXE`, read in the game's main loop ([match/main.c](../match/main.c), `cheats`).
They look like the makers' own, for trying things out.

While you play a stage, press **Backspace**, then type the code. The sound of an extra life says it worked. The game looks
at every five keys pressed, whichever they are, so without Backspace the keys you played with get in the way.

In the port, from 1.1.0, they're also in the settings, without typing: **Cheats, The game's own cheats**. The port gives the game the
same keys, so they do the same.

| Code | What it does |
|---|---|
| `XBOD1` | The helmet, on and off |
| `XBOD2` | The legs, on and off |
| `XBOD3` | The body armour, on and off |
| `XBOD4` | The arms, on and off |
| `XBOD5` | The Hadouken, on and off; on, it gives the arms too |
| `XPOWR` | Fills X's energy, the weapons and the sub-tanks |
| `XINVL` | On and off: X's energy is full again when it runs out. X's head is in the corner while it's on |
| `XSTUF` | 10 lives, all weapons, heart tanks, sub-tanks and armour, and the Hadouken |
| `XSTTM` | To the stage's first restart point. Not in the last three stages |
| `XSTTB` | To its last one, mostly the boss's |
| `XLVLF` | Out of the stage, which counts as won |
| `XLVLX` | Out of the stage |

- `XSTUF`, the `XBOD` ones and `XLVLF` are for good: what they do goes into the game's saves. The port's menu asks before
  those.
- `XSTUF` marks the eight Mavericks as beaten: that is how the game knows which weapons X has.
- `XSTTM` and `XSTTB` take X's life to start him again there, and give a life back for it.

## Files that are never loaded
No routine or text in `MMXRUN.EXE` names them. `python3 tools/show.py gamefiles/STAT/EXPLODE.STS` makes a PNG of one; the
pictures are Capcom's, so they aren't here.

**Five screens** in `STAT`, yellow letters on blue, that seem to be from a demo shown before the release:

| File | What it says |
|---|---|
| `EXPLODE.STS` | "Find out in July when Mega Man X Exploads onto the IBM PC." (spelled so) |
| `DESCRIP.STS` | "Mega Man X for the IBM PC CD-ROM. 15 levels of Heavy Metal excitement! 9 awesome weapon types for Maximum firepower! FREE 6 Button controller!" |
| `SUCCEED.STS` | "Will Sigma and his army of Maverick Robots succeed in their plan to Wipe Out the Human Race ??" |
| `SURVIVE.STS` | "Will Mega Man X Survive ??" |
| `CONFIGS.STS` | "Configuration: 486-33Mhz Recommended. Double Speed CD-ROM Drive. VGA Graphic Card. DOS 5.0 or higher. 4 Megs of Memory. 5 Megs of Hard Disk Space. Many Sound Cards Supported." |

The game has 13 stages, not 15, and its README speaks of a four-button controller.

**A sprite**, `FRS/STARS.FRS`: a blue sparkle turning, eight frames.

**A log**, `LOG.BAK`, from a program that writes CDs, started on 28 June 1995 at 14:55. It lists a Sony CDW-900E, a CD
recorder. It was in the copy this project was made from; others may not have it.

## In the code
- The Miles sound library can write every call made to it to a file, by the environment variables `AIL_DEBUG` and
  `AIL_SYS_DEBUG`. It's the library's, not the game's, and wasn't tried.
- Three routines that nothing calls: `objects_in_way` (036098), `slide_cannon_in_box` (04D585) and `sign_unused` (05C8DD).
- Four variables that are set and never read: `start_mode`, `vile_scene`, `beam_count` and `skip_spare`.

No debug menu, sound test, or unused stage or boss was found.
