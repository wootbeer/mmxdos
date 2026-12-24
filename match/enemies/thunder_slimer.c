/* Thunder slimer: stage 7's mid-boss.
 * Not here yet, as they don't match: enemy_70_thunder_slimer. */
#include "enemy.h"

extern int slimer_bob[];                /* how far down it hangs, 8 steps */
extern int foam_set, frame_count;
extern unsigned short slimer_arm_frames[];
extern void object_spawn_at(struct object *obj, struct object *from, int dx, int dy, struct frame *frame);

/* its five parts */
void slimer_draw(struct object *obj)
{
    struct object *me;
    struct object *part1;
    struct object *part2;
    struct object *part3;
    struct object *part4;

    me = obj;
    part1 = &me[1];
    part2 = &me[2];
    part3 = &me[3];
    part4 = &me[4];
    object_set_frame(part4, &stage_frames[foam_set + 36 + part4->timer]);
    me->x = part4->boxes[4];
    me->y = part4->boxes[5];
    if ((!me->state.b.s1) || part4->x != me->spawn_x)
        me->y += slimer_bob[frame_count >> 1 & 7];
    object_set_frame(me, &stage_frames[foam_set]);
    if (part1->steps < (short)12)
        part1->timer = slimer_arm_frames[((part1->steps >> 1)) * 2];
    else
        part1->timer = 0;
    object_spawn_at(part1, me, 0, 0, &stage_frames[foam_set + 1 + part1->timer]);
    object_spawn_at(part2, me, 0, 0, &stage_frames[foam_set + 5 + part2->timer]);
    object_spawn_at(part3, me, 0, 0, &stage_frames[foam_set + 5 + part3->timer]);
    part3->facing.all = 0x80;
}
