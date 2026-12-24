/* SoundFonts (SF2, and SF3 with its OGG samples); ../midi.c plays them. */
#define STB_VORBIS_HEADER_ONLY
#define STB_VORBIS_NO_PUSHDATA_API
#define STB_VORBIS_NO_STDIO
#include "stb_vorbis.h"
#define TSF_IMPLEMENTATION
#define TSF_NO_STDIO
#include "tsf.h"
