/* OGG and FLAC, with what tracks.c doesn't use left out: files are read by it. */
#include <stdint.h>
#include <stddef.h>
#define STB_VORBIS_NO_PUSHDATA_API
#define STB_VORBIS_NO_STDIO
#include "stb_vorbis.h"
#define DR_FLAC_IMPLEMENTATION
#define DR_FLAC_NO_STDIO
#include "dr_flac.h"
