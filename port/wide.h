/* Widescreen: the stages drawn again, wider than the game draws them. */
#ifndef WIDE_H
#define WIDE_H
#include "state.h"

#define WIDE_SIDE 64                /* the most on each side: as far as objects live off the screen */
#define WIDE_W (320 + 2 * WIDE_SIDE)

enum { WIDE_OFF, WIDE_DIMMED, WIDE_BRIGHT, WIDE_PLAY };
void wide_on(int how);              /* WIDE_PLAY: what's at the sides is active too; it changes the game */
/* The screen with `side` more pixels left and right, as colour numbers.
 * left, right: columns that are black. active: columns next to the 320 where things are active.
 * bright (or 0): 1 at an energy bar's pixels.
 * Returns 0 no stage, 1 a stage, 2 one drawn again here, 3 another screen that wide_large can draw. */
int wide_indexes(uint8_t *out, int side, int *left, int *right, int active[2], uint8_t *bright);
extern int wide_smooth;             /* pictures between the game's own; they're a picture behind it */
enum { WIDE_HUD_USUAL, WIDE_HUD_EDGES, WIDE_HUD_SMALL, WIDE_HUD_NONE };
extern int wide_hud;                /* the energy bars; small: they're for the caller to draw, from these */
#define WIDE_BARS 4
extern struct wide_bar { int x, units, most; } wide_bars[WIDE_BARS];    /* `most` 0: there isn't one */
extern int wide_art;                /* the frames are kept with the art of pack.h, for wide_large */
int wide_ready(void);               /* the picture shown can be drawn in another way, or there's no need */
void wide_forget(void);             /* that art is gone */
/* After wide_indexes gave 2 or 3: the picture k times as large, in these colours, with the player's art. First
 * all but the energy bars, then those over it */
void wide_large(uint32_t *out, int side, int k, const uint32_t *colour, int bars_too);
extern float wide_part;             /* how far the picture is from the last of the game's to this one */
extern void (*wide_finished)(void); /* called at each picture of a stage the game has finished */
void wide_state(state_part *part, int loading);
extern uint32_t wide_frames, wide_wrong;    /* frames drawn; pixels of 320 not as the game's */
extern uint32_t screen_frames, screen_wrong;                /* the same for the other screens, with wide_art */
extern uint8_t wide_wrong_at[320 * 200];
#endif
