/* Sting chameleon: boss of stage 8.
 * Not here yet, as they don't match: enemy_4B_sting_chameleon. */
#include "enemy.h"

extern int drop_set;

/* the tongue (obj) from his mouth: how far up it goes, 0-4 */
void chameleon_tongue(struct object *obj, struct object *b, long c)
{
    switch (c) {
    case 0:
        obj->frame = &stage_frames[drop_set + 34];
        b->frame = &stage_frames[drop_set + 35];
        break;
    case 1:
        obj->frame = &stage_frames[drop_set + 33];
        b->frame = &stage_frames[drop_set + 36];
        break;
    case 2:
        obj->frame = &stage_frames[drop_set + 32];
        b->frame = &stage_frames[drop_set + 37];
        break;
    case 3:
        obj->frame = &stage_frames[drop_set + 33];
        b->frame = &stage_frames[drop_set + 38];
        break;
    case 4:
        obj->frame = &stage_frames[drop_set + 34];
        b->frame = &stage_frames[drop_set + 39];
        break;
    }
    object_set_frame(b, b->frame);
    if (obj->facing.b.left)
        obj->x = b->boxes[4] + obj->frame->boxes[4];
    else
        obj->x = b->boxes[4] - obj->frame->boxes[4];
    obj->y = b->boxes[5] - obj->frame->boxes[5];
    object_set_frame(obj, obj->frame);
}

/* his frame, by how he hangs or stands */
void chameleon_frame(long a, struct object *other, long c)
{
    switch ((unsigned short)other->steps) {
    case 0:
        object_set_frame(other, &stage_frames[drop_set + 23 + c]);
        break;
    case 1:
        object_set_frame(other, &stage_frames[drop_set + 9 + c]);
        break;
    case 2:
        object_set_frame(other, &stage_frames[drop_set + 12 + c]);
        break;
    default:
        return;
    }
}

/* a spike from his tail, at an angle: 0, 30, 45, 60, 90, either side */
void chameleon_spike(long a, struct object *b)
{
    long new;
    long n;

    new = 0;
    spawner.x = b->boxes[4];
    spawner.y = b->boxes[5];
    spawner.facing.all = b->facing.all;
    if (((long)a) < 0)
        n = -a;
    else
        n = a;
    switch (n) {
    case 0:
        spawner.aim_x = 0;
        spawner.aim_y = 8;
        spawner.frame = &stage_frames[drop_set + 44];
        break;
    case 30:
        spawner.aim_x = 3;
        spawner.aim_y = 7;
        spawner.frame = &stage_frames[drop_set + 43];
        break;
    case 45:
        spawner.aim_x = 5;
        spawner.aim_y = 5;
        spawner.frame = &stage_frames[drop_set + 42];
        break;
    case 60:
        spawner.aim_x = 7;
        spawner.aim_y = 3;
        spawner.frame = &stage_frames[drop_set + 41];
        break;
    case 90:
        spawner.aim_x = 8;
        spawner.aim_y = 0;
        spawner.frame = &stage_frames[drop_set + 40];
        break;
    }
    if (((long)a) < 0) {
        spawner.facing.all ^= 0x80;
        spawner.aim_x = -spawner.aim_x;
    }
    if (b->facing.b.left)
        spawner.aim_x = -spawner.aim_x;
    object_spawn(&spawner, 56);
}
