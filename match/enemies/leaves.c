/* Leaves: leaves flying up where X lands. */
#include "enemy.h"

extern struct { unsigned short first, count; } type_bands[]; /* per type: palette_set_band's arguments */
extern int scratch, leaf_set;
extern void palette_set_band(int band, int count, int set);
extern void object_reset(struct object *obj, struct object *spot, int type, struct frame *frame, int hits);

/* leaves flying up where X lands */
void enemy_56_leaves(struct object *obj)
{
    long i;
    struct object *me;

    me = obj;
    if (!obj->flags.on_screen) {
        if (player.y >= obj->spawn_y && player.type == XT_PLAY) {
            scratch = obj->type;
            palette_set_band(type_bands[scratch].first, type_bands[scratch].count, 3);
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
