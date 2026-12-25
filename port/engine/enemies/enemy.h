/* Made by tools/port_enemies.py from match/enemies/enemy.h: not to be edited. */
/* For the enemies and bosses (045000-070FFF, types 0x10-0x7C). The original seems to have had a
 * source file for each, the enemy's routine after those it calls: endings are shared within one,
 * never between two.
 *
 * An enemy's routine is called every frame: while it's not on screen it waits to come into view
 * and sets itself up, then it plays its part. Its parts are the objects after its own. */
#ifndef ENEMY_H
#define ENEMY_H
#include "port.h"
#define ENEMY                           /* the state word and a block's 0x80 by bits */
#include "mmx.h"

/* a flags word written whole, or its low byte */
#define FLAGS(o) (*(unsigned short *)&(o)->flags)
#define FLAGS_LOW(o) (*(unsigned char *)&(o)->flags)

struct anim_step {                      /* as in main.c: a line of a script anim_run plays */
    PTR_TO(struct frame) frame;
    unsigned short label;               /* 0x8000 and up: only a place to go to */
    unsigned short cmd;
    short args[5];
};
#endif
