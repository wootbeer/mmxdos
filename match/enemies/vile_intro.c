/* Vile intro: Vile in his ride armor, at the end of the intro.
 * Not here yet, as they don't match: enemy_17_vile_intro. */
#include "enemy.h"

extern int block_set;                   /* these: where a kind's frames start in stage_frames */
extern void object_spawn_at(struct object *obj, struct object *from, int dx, int dy, struct frame *frame);
extern void object_aim_at(struct object *obj, int x, int y, int speed);
extern void object_step(struct object *obj);
extern short hitbox_collide(struct object *a, struct object *b);

/* Vile and his arm on the ride armor, where it is now */
void vile_seat(struct object *obj)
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

/* the shot that holds X; returns 1 when it has him */
short vile_catch_shot(struct object *obj)
{
    long v1;

    v1 = obj->steps >> 1;
    if (!v1) {
        obj->steps++;
        return 0;
    }
    if (!obj->flags.drawn)
        obj->state.b.s0 = 0;
    if (v1 == 1) {
        if (obj->steps == (short)2) {
            obj->x = obj->boxes[0];
            obj->y = obj->boxes[2];
            object_aim_at(obj, player.x, player.y, 4);
        }
        obj->frame = &stage_frames[block_set + 7];
        obj->steps++;
    } else {
        if (v1 == 2) {
            obj->frame = &stage_frames[block_set + 8];
            obj->steps++;
            goto L2;
        }
        if (v1 == 3) {
            obj->frame = &stage_frames[block_set + 7];
            obj->steps++;
        } else {
            obj->steps = 6;
            obj->frame = &stage_frames[block_set + 8];
        }
    }
L2:
    ;
    obj->x += obj->aim_x;
    obj->y += obj->aim_y;
    object_step(obj);
    object_set_frame(obj, obj->frame);
    if (((unsigned char)(hitbox_collide(&player, obj) & 2)) != 0) {
        obj->flags.drawn = 0;
        obj->state.b.s0 = 0;
        player.type = 5;
        object_spawn(&player, 15);
        return 1;
    }
    return 0;
}
