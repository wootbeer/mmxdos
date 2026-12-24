/* Crag man: a stone man: falls as a rock, then stands up.
 * Not here yet, as they don't match: enemy_35_crag_man. */
#include "enemy.h"

extern int dragonfly_set;

/* its five parts */
void tombot_draw(struct object *obj)
{
    struct object *part1;
    struct object *part2;
    struct object *part3;
    struct object *part4;

    part1 = &obj[1];
    part2 = &obj[2];
    part3 = &obj[3];
    part4 = &obj[4];
    object_set_frame(part1, part1->frame);
    obj->x = part1->x;
    obj->y = part1->y;
    obj->facing.all = part1->facing.all;
    object_set_frame(obj, obj->frame);
    part2->x = part1->x;
    part2->y = part1->y;
    part2->facing.all = part1->facing.all;
    object_set_frame(part2, part2->frame);
    object_set_frame(part3, &stage_frames[dragonfly_set + 3]);
    part4->x = part3->x;
    part4->y = part3->y;
    part4->facing.all = part3->facing.all;
    object_set_frame(part4, &stage_frames[dragonfly_set + 4 + (part1->timer >> 2) % 3]);
}

/* throws a piece: speed x, y, frame */
void crag_man_piece(int dx, int dy, struct frame *frame)
{
    spawner.frame = frame;
    spawner.aim_x = dx;
    spawner.aim_y = dy;
    object_spawn(&spawner, 40);
}
