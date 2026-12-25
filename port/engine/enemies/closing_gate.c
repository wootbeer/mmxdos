/* Made by tools/port_enemies.py from match/enemies/closing_gate.c: not to be edited. */
/* Closing gate: a gate that shuts behind X. */
#include "enemy.h"

extern void map_copy_area(int x, int y, int w, int h, int to_x, int to_y, int layer);
#include "closing_gate.h"

/* shuts, a block every 4 frames, once X is past it */
void enemy_6F_closing_gate(struct object *obj)
{
    struct object *me;

    me = obj;
    if (!me->flags.on_screen) {
        if (player.x > me->range_right && me->range_right + 17 > player.x && player.y > me->check_top) {
            me->flags.on_screen = 1;
            me->steps = 0;
            sound_play(SND_DOOR_SHUTS);
        }
    } else {
        if (!(AS_INT(me->steps) & 0x3))
            map_copy_area(me->range_left, me->check_bottom - 15, 1, (me->steps >> 2) + 1, me->spawn_x - 8,
                    me->spawn_y - 16, 1);
        me->steps++;
        if (me->steps > (short)8)
            FLAGS(me) = 0;
    }
}
