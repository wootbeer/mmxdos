/* What the original doesn't have, all off as it comes: the cheats, starting a stage again, going to any,
 * and less waiting. */
#ifndef EXTRAS_H
#define EXTRAS_H
#include "state.h"

enum { X_SKIP, X_QUICK, X_FIRE, X_DAMAGE, X_MENDS, X_ENERGY, X_LIVES, X_WEAPON_ENERGY, X_WEAPONS, X_ARMOUR, X_TANKS, X_HADOUKEN, EXTRAS };
extern int extra[EXTRAS];
enum { FIRE_USUAL, FIRE_RAPID, FIRE_CHARGES };      /* X_FIRE: held, it shoots on; let go, it charges */
void extras_start(void);            /* after machine_start; without it the game is the original's */
void extras_changed(void);          /* some of `extra` changed, or a state was loaded */
void extras_weapon_back(void);    /* the weapon key, about to be pressed, goes to the weapon before */
int extras_go(int stage);           /* to a stage's start, -1: this one's; 0: no stage is being played */
/* The original's own cheat codes (docs/SECRETS.md), by their place in its table: typed for the player */
enum { CODE_HELMET, CODE_LEGS, CODE_BODY, CODE_ARMS, CODE_WIN, CODE_LEAVE, CODE_FILL, CODE_HALFWAY, CODE_BOSS, CODE_UNBEATABLE,
       CODE_ALL, CODE_HADOUKEN, CODES };
int extras_playing(void);           /* a stage, so a code can be typed */
void extras_code(int code);
int extras_code_on(int code);       /* X has that part, or the Hadouken; -1: it isn't one of those */
void extras_begin(int stage);       /* before anything has run: a new game, straight in that stage */
#define NOT_MINE -1
#define LEFT_IT -2                  /* the routine isn't run: it has returned */
int extras_hook(uint32_t address);  /* the byte that was there, or those */
enum { DAMAGE_USUAL, DAMAGE_HALF, DAMAGE_DOUBLE, DAMAGE_ONE };        /* X_DAMAGE: what a hit costs X */
int extras_cleared(int *stage);     /* the time a stage was cleared in, once; 0: none, -1: with a cheat's help */
/* X_MENDS, the original's mistakes put right: in the routines themselves (MENDED in tools/port_c.py, MENDS in game/),
 * and sound.c's missing sounds */
int naming(int cursor);             /* on the save screen: a name is being written, so space is a letter */
int naming_now(void);
int extras_stage(void);
int extras_time(void);              /* of the stage so far, in ticks of 1/120 s; -1: there is none */
void extras_timer(int before);      /* around the game's timer routine */
void extras_state(state_part *part, int loading);
#endif
