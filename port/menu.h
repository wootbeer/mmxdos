/* The settings menu. It draws on its own 320 x 240 picture, to go over the game's. */
#ifndef MENU_H
#define MENU_H
#include <stddef.h>
#include <stdint.h>

#define MENU_W 320
#define MENU_H_ 240
enum { MENU_UP, MENU_DOWN, MENU_LEFT, MENU_RIGHT, MENU_PICK, MENU_BACK, MENU_CLEAR };

extern char menu_corner[60];        /* shown in the top corner, "" for nothing */
extern int menu_open;
extern int menu_quit;               /* "Quit the game" was picked */
void menu_show(void);
void menu_press(int what);
int menu_wants_key(void);           /* it waits for a key to set, for menu_key */
void menu_key(int scancode);        /* 0: never mind */
int menu_sound_page(void);
void menu_slot_changed(void);        /* its file is another */
void menu_say(const char *what);     /* a line at the bottom for a while, menu or not */
int menu_saying(void);
const char *stage_name(int i);
int menu_letter(int c, int row);    /* a row of a letter, 5 bits */
void menu_tap(int x, int y);        /* a finger on the menu, at one of its MENU_W x MENU_H_ */
void menu_draw(uint32_t *out);

/* main.c's */
void setting_changed(int i);        /* makes it so */
void state_do(int what);            /* DO_SAVE or DO_LOAD, in the slot set */
void slot_path(char *out, size_t size);
const char *art_text(int saving);               /* the same for the art, or for saving the game's */
void log_share(void);
const char *version(void);
const char *own_music_text(void);         /* what plays, or how to have it */
const char *card_text(void);              /* the SoundFont, or how to have one */
const char *own_key_name(int button);   /* the key the game's own options have for a button, or 0 */
#endif
