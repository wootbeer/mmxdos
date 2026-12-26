/* The visual effects, drawn over the game's picture: it knows nothing of them. */
#ifndef VISUAL_H
#define VISUAL_H
#include <stdint.h>

enum { VISUAL_SHAKE, VISUAL_RUMBLE, VISUAL_FLASH, VISUAL_SPARKS, VISUAL_MUZZLE, VISUAL_BLASTS, VISUAL_LIGHT,
       VISUAL_BLOOM, VISUAL_SHADOWS, VISUAL_BARS, VISUAL_CALM_FLASHES, VISUAL_CALM_MOTION, VISUALS };
extern int visual[VISUALS];         /* the settings, in their order */
int visual_on(void);                /* any of them */
int visual_ready(void);            /* what's switched on has been noted for the picture shown, or it's all off */
void visual_forget(void);           /* the game is somewhere else: a state was loaded */
/* the 256 colours, 0xFFRRGGBB, before they're used: slowly from dark to light and back */
void visual_calm(uint32_t *colour, float seconds);
/* A picture of w x 200, with `side` pixels before the game's 320; `playing`: it's a stage */
extern float visual_part;           /* the picture is this far from the last one noted to the newest */
void visual_note(void);             /* the game has finished a picture: where things are in it */
void visual_draw(uint32_t *picture, int w, int side, int playing, float seconds);
void visual_move(uint32_t *picture, int w, int h, int times);     /* what of it is a shake: after it, this many times as far */
float visual_rumble(void);          /* how strong a rumble there should be since the last call, 0 to 1 */
#endif
