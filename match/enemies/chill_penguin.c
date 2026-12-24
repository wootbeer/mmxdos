/* Chill penguin.
 * Not here yet, as they don't match: enemy_46_chill_penguin. */
#include "enemy.h"

extern int drip_set, vent_frames[];

/* the capsule's four parts */
void capsule_draw(struct object *obj)
{
    struct object *part3;
    struct object *part2;
    struct object *part1;
    struct object *me;

    me = obj;
    part1 = &me[1];
    part2 = &me[2];
    part3 = &me[3];
    object_set_frame(me, &stage_frames[drip_set + 17]);
    part1->speed_x = me->speed_x;
    part1->speed_y = me->speed_y;
    part1->x = me->boxes[4];
    part1->y = me->boxes[5];
    object_set_frame(part1, &stage_frames[drip_set + 18]);
    part2->x = me->boxes[4];
    part2->y = me->boxes[5];
    object_set_frame(part2, &stage_frames[drip_set + 23 + (vent_frames[part2->timer >> 2])]);
    part2->timer++;
    if (part2->timer > (short)15)
        part2->timer = 0;
    part3->speed_x = me->speed_x;
    part3->speed_y = me->speed_y;
    part3->x = me->boxes[6];
    part3->y = me->boxes[7];
    object_set_frame(part3, part3->frame);
}
