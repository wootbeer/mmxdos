/* The screen filters: how the game's 320 x 200 picture gets to the window. */
#ifndef FILTER_H
#define FILTER_H
#include <SDL.h>

enum { FILTER_NONE, FILTER_LCD, FILTER_CRT, FILTER_CURVED, FILTER_SCANLINES, FILTER_SMOOTH };

enum { UP_NONE, UP_2X, UP_3X, UP_SMOOTH };       /* made larger first: the filter is over that */

/* `ready`, or 0: the picture made larger already, `times` as large. Then `up` is nothing.
 * Draws a picture of w x h pixels in `to`; whole: its pixels are a whole size there */
void filter_draw(SDL_Renderer *r, const uint32_t *picture, int w, int h, int filter, int up, const uint32_t *ready, int times, SDL_Rect to, int whole);
void filter_reset(void);            /* the textures are gone */
void smooth(const uint32_t *in, int w, int h, uint32_t *out);   /* 4 times as large */
#endif
