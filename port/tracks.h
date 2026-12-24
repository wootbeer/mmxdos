/* The player's own music in place of the game's songs: OGG, FLAC, MP3 and WAV files. */
#ifndef TRACKS_H
#define TRACKS_H
#include <stdint.h>

/* the folders they may be in, "" for none; xmi: gives the path of a song of the game by its name */
void tracks_folders(const char *first, const char *second);
/* A song of the game starts, `seconds` in: 1 if there is a file for it. `stage` is for the bosses' */
int track_start(const uint8_t *events, uint32_t size, int stage, double seconds);
void track_stop(void);
int track_on(void);
void track_sample(int32_t out[2], int again);   /* the next at 44100 Hz; again: it starts over at its end */
const char *track_name(void);
#endif
