/* The songs: the player of the XMI files and the sound chip it plays them on. */
#ifndef MUSIC_H
#define MUSIC_H
#include <stdint.h>

/* opl.c: a Yamaha YMF262 (OPL3), as on a Sound Blaster Pro 2 or 16 */
#define OPL_RATE 49716
void opl_reset(void);
void opl_write(int reg, int value);             /* 0x100 to 0x1FF: the second half */
void opl_sample(int32_t out[2]);                /* left, right: 16 bits and more */

/* music.c */
int music_open(const char *instruments);        /* SAMPLE.OPL; 0: no such file, no music */
void music_start(const uint8_t *events, uint32_t size, uint32_t loops);     /* loops 0: for ever */
void music_loops(uint32_t loops);
void music_stop(void);
void music_pause(int on);
void music_volume(int to, int ms);              /* 0 to 127 */
int music_heard(void);                          /* its volume now, as it fades; -1: paused */
void music_midi(void);                          /* tells midi.c how the song is now */
double music_passed(void);                      /* seconds of it so far */
void music_tick(void);                          /* 120 a second */
extern void (*music_wrote)(int reg, int value); /* for tests: every write to the chip */
#endif
