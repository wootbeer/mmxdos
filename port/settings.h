/* The settings: one table for mmxdos.ini, the command line (--volume 50) and the menu. */
#ifndef SETTINGS_H
#define SETTINGS_H
#include <stddef.h>
#include <stdio.h>

/* the game's buttons, in the order of its own table of keys */
enum { FIRE, JUMP, DASH, WEAPON, STATUS, UP, DOWN, LEFT, RIGHT, BUTTONS };

/* what a gamepad button can do: nothing, FIRE + 1 to STATUS + 1, or this */
#define OPEN_SETTINGS (STATUS + 2)
enum { DO_SAVE = OPEN_SETTINGS + 1, DO_LOAD, DO_REWIND, DO_RESTART, DO_SHOT, DO_FAST, DO_BACK };

enum {
    FULLSCREEN, SCALE, WIDESCREEN, ASPECT, FILTER, BRIGHTNESS, LOOK, SCREEN_RATE, SHOW_FPS, SHOW_TIME,
    UPSCALE, MOTION, HUD, ART, SAVE_ART,
    VOLUME, MUSIC, EFFECTS,
    LEVEL_X, LEVEL_OTHERS, LEVEL_BLASTS, CHANNELS, STEREO, VARIETY, REVERB, BASS, DUCK,      /* in the order of rich.h */
    CARD, DEVICE, OWN_MUSIC,
    SHAKE, RUMBLE, FLASH, SPARKS, MUZZLE, BLASTS, LIGHT, BLOOM, SHADOWS, BARS, CALM_FLASHES, CALM_MOTION,     /* visual.h */
    DEADZONE, PAD_A, PAD_B, PAD_X, PAD_Y, PAD_LEFT, PAD_RIGHT, PAD_LEFT_TRIGGER, PAD_RIGHT_TRIGGER,
    PAD_LEFT_STICK, PAD_RIGHT_STICK,
    TOUCH, TOUCH_SIZE, TOUCH_SHOWN,
    PLACE_FIRE, PLACE_JUMP, PLACE_DASH, PLACE_WEAPON, PLACE_STATUS, PLACE_PAD, PLACE_MENU,
    SLOT, STATE_KEYS, REWIND, CARRY_ON,
    SPEED, AWAY, SKIP_INTRO, QUICK, FIRE_BUTTON, DAMAGE, MENDS_IT,                /* from here in the order of extras.h */
    CHEAT_ENERGY, CHEAT_LIVES, CHEAT_WEAPON_ENERGY, CHEAT_WEAPONS, CHEAT_ARMOUR, CHEAT_TANKS, CHEAT_HADOUKEN,
    KEY_FIRE, KEY_UP = KEY_FIRE + UP, KEY_RIGHT = KEY_FIRE + RIGHT, KEY_BACK,
    SETTINGS
};
enum { AS_4_3, AS_STRETCH, AS_INTEGER };

struct setting {
    const char *name, *label;
    int usual, low, high, step;
    const char *const *words;       /* the values' names, else a number */
    const char *unit;
    int value;                      /* now */
    int filed;                      /* in the file: the command line changes only `value` */
};
extern struct setting settings[SETTINGS];
#define SET(i) (settings[i].value)

/* where a touch button is: its middle in thousandths of the window, its size in percent; 0 for the usual */
#define PLACED(x, y, size) ((size) << 20 | (y) << 10 | (x))
#define PLACED_X(v) ((v) & 1023)
#define PLACED_Y(v) ((v) >> 10 & 1023)
#define PLACED_SIZE(v) ((v) >> 20)
#define LEAST_SIZE 50
#define MOST_SIZE 200

void settings_load(void);
void settings_save(void);           /* if they have changed */
void settings_change(int i, int value);
int settings_find(const char *name);                    /* -1: no such setting */
int settings_read(int i, const char *text);             /* 0: not a value of it */
void settings_text(int i, int value, char *out, size_t size);
void settings_beside(const char *name, char *out, size_t size);  /* a file next to mmxdos.ini */
FILE *file_renew(const char *name);                     /* to write a text file anew, and once it's written: */
int file_renewed(FILE *f, const char *name);            /* 0: it couldn't be, and the old one is still there */
#endif
