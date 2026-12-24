/* Wall cannon: a cannon that slides on a wall.
 * Not here yet, as they don't match: effect_rider_update, enemy_3A_wall_cannon. */
#include "enemy.h"


void wall_cannon_down(struct object *obj, long b)
{
    obj->y += b;
    object_set_frame(obj, obj->frame);
    if (obj->bottom > obj->check_bottom)
        obj->y = obj->check_bottom - (obj->bottom - obj->y);
}

void wall_cannon_up(struct object *obj, long b)
{
    obj->y -= b;
    object_set_frame(obj, obj->frame);
    if (obj->top < obj->check_top)
        obj->y = obj->check_top + (obj->y - obj->top);
}
