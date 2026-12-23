/* Widescreen: the stages drawn again, wider than the game draws them. */
#ifndef WIDE_H
#define WIDE_H
#include "state.h"

#define WIDE_SIDE 64                /* the most on each side: as far as objects live off the screen */
#define WIDE_W (320 + 2 * WIDE_SIDE)

void wide_on(int on);
/* The screen with `side` more pixels left and right, a colour number a pixel. Of those, the first
 * *left and the last *right are nothing: black. 0: there's no stage to be seen, and all of them are */
int wide_indexes(uint8_t *out, int side, int *left, int *right);
void wide_state(state_part *part);
extern uint32_t wide_frames, wide_wrong;    /* frames drawn; pixels of 320 not as the game's */
extern uint8_t wide_wrong_at[320 * 200];
#endif
