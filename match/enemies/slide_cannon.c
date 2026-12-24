/* Slide cannon: a cannon that slides on the floor, pushing X.
 * Not here yet, as they don't match: enemy_3C_slide_cannon. */
#include "enemy.h"


/* moves both parts; returns 1 at the end of its rail */
long slide_cannon_move(struct object *obj, struct object *other, long c)
{
    long n;
    long n2;
    long n3;

    n = 0;
    obj->x += c;
    obj->speed_x = c;
    obj->last_speed_x = c;
    object_set_frame(obj, obj->frame);
    if (obj->left <= obj->range_right) {
        ;
    } else {
        n2 = obj->range_right - obj->left;
        obj->x += n2;
        obj->speed_x += n2;
        obj->last_speed_x += n2;
        n = 1;
    }
    if (obj->right < obj->range_right) {
        n3 = obj->range_right - obj->right;
        obj->x += n3;
        obj->speed_x += n3;
        obj->last_speed_x += n3;
        n = 1;
    }
    object_set_frame(obj, obj->frame);
    other->x = obj->left + (other->x - other->left);
    object_set_frame(other, other->frame);
    return n;
}
