/* What the settings can add to the sound: all of it only heard, the game's own is the same. */
#ifndef RICH_H
#define RICH_H
#include <stdint.h>

enum { RICH_X, RICH_OTHERS, RICH_BLASTS, RICH_CHANNELS, RICH_STEREO, RICH_VARIETY, RICH_REVERB, RICH_BASS, RICH_DUCK, RICHES };
extern int rich_sound;               /* the number of the sound the game asks for */
extern int rich[RICHES];            /* the settings, in their order */
int rich_on(void);                  /* any of them */

/* A sound's own: whose, how loud on each side, how fast */
struct manner { int x, blast; float side[2], speed; };
void rich_manner(struct manner *m, uint32_t from);      /* from: the object that makes it, 0 for none */

/* sounds past the game's eight, or past their time; `data` is copied */
void rich_voice(const uint8_t *data, uint32_t size, double at, double step, int volume, const struct manner *m);
void rich_silence(void);            /* no more of those, and nothing left in the reverb */
void rich_effect(float to[2], double value, const struct manner *m);    /* adds one, by its manner */
void rich_mix(float effects[2], const int32_t song[2], int16_t out[2]);
#endif
