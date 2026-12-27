/* Controls on a touch screen: a pad on the left, buttons on the right, over the picture. */
#ifndef TOUCH_H
#define TOUCH_H
#include <SDL.h>

enum { TOUCH_FIRE, TOUCH_JUMP, TOUCH_DASH, TOUCH_WEAPON, TOUCH_STATUS, TOUCH_UP, TOUCH_DOWN, TOUCH_LEFT, TOUCH_RIGHT,
       TOUCH_MENU, TOUCHES };       /* up to TOUCH_RIGHT as the game's buttons in settings.h */

/* What the fingers hold: a bit each. The window is w x h; `size` in percent; `menu`: a menu of the game's */
unsigned touch_held(int w, int h, int size, int menu);
void touch_finger(SDL_FingerID id, float x, float y, int down);     /* x and y 0 to 1 */
void touch_let_go(void);

/* Moving the buttons, by a finger (or the mouse) on the screen: while it's on, the menu is hidden */
extern int touch_moving;
void touch_move_start(void);
void touch_move(SDL_FingerID id, float x, float y, uint32_t type, int w, int h);    /* type: SDL_FINGERDOWN... */
void touch_move_draw(SDL_Renderer *r, int w, int h);
void touch_draw(SDL_Renderer *r, int w, int h, int size, int opacity, int menu, unsigned held);
#endif
