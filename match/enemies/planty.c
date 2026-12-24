/* Planty.
 * Not here yet, as they don't match: enemy_36_planty. */
#include "enemy.h"


/* its seed, from an offset */
void planty_throw(struct object *obj, long b, long c, long d)
{
    obj->x += b;
    obj->y += c;
    obj->aim_y = d;
    object_spawn(obj, 37);
    obj->x -= b;
    obj->y -= c;
}
