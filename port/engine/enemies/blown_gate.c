/* Made by tools/port_enemies.py from match/enemies/blown_gate.c: not to be edited. */
/* Blown gate: a gate that blows open, once it's told to: the boss before it in the stage sets its flag
 * spent. It waits for 96 frames, then goes a block at a time from the top. */
#include "enemy.h"

extern void map_copy_area(int x, int y, int w, int h, int to_x, int to_y, int layer);
#include "blown_gate.h"

void enemy_58_blown_gate(struct object *obj)
{
    struct object *me;

    me = obj;
    if (!obj->flags.on_screen) {
        if (me->flags.spent) {
            me->flags.on_screen = 1;
            me->timer = 96;
            me->steps = 0;
        }
    } else if (me->timer > 0) {
        me->timer--;
    } else {
        spawner.x = me->spawn_x;
        spawner.y = me->spawn_y - 8 + ((short)(((unsigned short)me->steps) & 8)) * 2;
        spawner.facing.all = 0;
        if (!(AS_INT(obj->steps) & 0x7)) {
            map_copy_area(me->range_left, me->check_top, 1, (me->steps >> 3) + 1, me->spawn_x - 8,
                    me->spawn_y - 16, 1);
            object_spawn(&spawner, OBJ_SHOT_STOPPED);
        } else {
            switch (((unsigned short)me->steps) & 7) {
            case 4:
                object_spawn(&spawner, OBJ_EXPLOSION);
                break;
            }
        }
        me->steps++;
        if (me->steps > (short)20)
            FLAGS(obj) = 0;
    }
}
