/* Rt 55j.
 * Not here yet, as they don't match: scripted_group_update, enemy_49_rt_55j. */
#include "enemy.h"


/* an object over another's box */
void rt_55j_box(struct object *a, struct object *other)
{
    other->top = a->boxes[2];
    other->bottom = a->boxes[3];
    other->left = a->boxes[0];
    other->right = a->boxes[1];
    other->x = (other->left + other->right) / 2;
    other->y = (other->top + other->bottom) / 2;
    other->facing.all = a->facing.all;
}
