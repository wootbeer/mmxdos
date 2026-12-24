# Decoders for your own music and art
Other people's, unchanged, all free to use with this project's licence:

| File | What | By | License |
|---|---|---|---|
| `stb_vorbis.h` | OGG Vorbis, 1.22, as in SDL2_mixer 2.8.0 | Sean Barrett | public domain or MIT, at its end |
| `dr_flac.h` | FLAC, 0.12.42, as in SDL2_mixer 2.8.0 | David Reid | public domain or MIT-0, at its end |
| `stb_image.h`, `stb_image_write.h` | PNG, 2.28 and 1.16, from Debian's libstb-dev | Sean Barrett | public domain or MIT, at its end |
| `tsf.h` | TinySoundFont 0.9, SF2 and SF3, as in the tinysoundfont Python package 0.3.7 | Bernhard Schelling, from SFZero by Steve Folta | MIT, at its start |
| `minimp3.h`, `minimp3_ex.h` | MP3, as in the minimp3-sys crate 0.3.2 | lieff | CC0 |

`decoders.c`, `mp3.c`, `images.c` and `soundfont.c` build them; `../tracks.c`, `../midi.c` and `../pack.c` use them.
