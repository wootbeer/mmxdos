/* The settings menu. It draws on its own 320 x 240 picture, to go over the game's. */
#ifndef MENU_H
#define MENU_H
#include <stdint.h>

#define MENU_W 320
#define MENU_H_ 240
enum { MENU_UP, MENU_DOWN, MENU_LEFT, MENU_RIGHT, MENU_PICK, MENU_BACK, MENU_CLEAR };

extern int menu_open;
extern int menu_quit;               /* "Quit the game" was picked */
void menu_show(void);
void menu_press(int what);
int menu_wants_key(void);           /* it waits for a key to set, for menu_key */
void menu_key(int scancode);        /* 0: never mind */
int menu_sound_page(void);
void menu_draw(uint32_t *out);

/* main.c's */
void setting_changed(int i);        /* makes it so */
const char *own_key_name(int button);   /* the key the game's own options have for a button, or 0 */
#endif
