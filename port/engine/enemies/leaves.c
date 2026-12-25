/* Made by tools/port_enemies.py from match/enemies/leaves.c: not to be edited. */
/* Leaves that fly up, 12 of them, where X comes down to this spot. */
#include "enemy.h"

extern struct { unsigned short set, band; } type_bands[]; /* per type: its palette set and its band */
extern int scratch, leaf_set;
extern void palette_set_band(int set, int band, int unused);
extern void object_reset(struct object *obj, struct object *spot, int type, struct frame *frame, int hits);
#include "leaves.h"

void enemy_56_leaves(struct object *obj)
{
    long i;
    struct object *me;

    me = obj;
    if (!obj->flags.on_screen) {
        if (player.y >= obj->spawn_y && player.type == XT_PLAY) {
            scratch = obj->type;
            palette_set_band(type_bands[scratch].set, type_bands[scratch].band, 3);
            object_reset(me, me, 86, &stage_frames[leaf_set], 0);
            me->flags.on_screen = 1;
            me->steps = 0;
        }
    } else {
        for (i = 0; i < 3; i++) {
            spawner.x = me->x - 24 + ((long)rand()) % 49;
            spawner.y = rand() % 25 + me->y;
            spawner.facing.b.left = 0;
            object_spawn(&spawner, OBJ_LEAF);
            me->steps++;
        }
        if (me->steps >= (short)12) {
            me->steps = 0;
            me->flags.in_use = 0;
        }
    }
}
