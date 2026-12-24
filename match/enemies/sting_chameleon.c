/* Sting chameleon: boss of stage 8.
 * Not here yet, as they don't match: chameleon_spike, enemy_4B_sting_chameleon. */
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
