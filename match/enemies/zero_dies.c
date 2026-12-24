/* Zero dies: the last talk with Zero.
 * Not here yet, as they don't match: enemy_77_zero_dies. */
#include "enemy.h"

extern void object_spawn_at(struct object *obj, struct object *from, int dx, int dy, struct frame *frame);

/* as vile_seat, in the fight */
void vile_seat2(struct object *obj)
{
    struct object *part3;
    struct object *part2;
    struct object *part1;

    part1 = &obj[1];
    part2 = &obj[2];
    part3 = &obj[3];
    part2->x = part1->x;
    part2->y = part1->top - part2->frame->boxes[3];
    part2->facing.all = part1->facing.all;
    object_set_frame(part2, part2->frame);
    object_spawn_at(obj, part2, 0, 0, obj->frame);
    object_spawn_at(part3, part2, 0, 0, part3->frame);
}
