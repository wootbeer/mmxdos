/* The crane and its crusher.
 * Not here yet, as it doesn't match: enemy_06_crusher. */
#include "enemy.h"

extern struct { unsigned short first, count; } type_bands[]; /* per type: palette_set_band's arguments */
extern int crusher_set;                 /* the crane's and the crusher's frames */
extern unsigned short drop_blocks[8];   /* the blocks it drops the crusher on */
extern void drop_random_item(struct object *obj);
extern short object_hurt_player(struct object *obj);
extern void palette_set_band(int band, int count, int set);
extern void object_reset(struct object *obj, struct object *spot, int type, struct frame *frame, int hits);
extern short spawn_in_view(struct object *spot);
extern short object_despawn_off(struct object *obj, struct object *group);

/* goes along its rail with a crusher on a cable of eight pieces, drops it where the floor can crack and hauls it up again */
void enemy_05_crane(struct object *obj)
{
    struct object *me, *crusher, *crane, *left, *right;
    struct object tmp;
    struct object *cable[8];
    int i, j, dy, type;
    unsigned short a, b;

    me = obj;
    crusher = &obj[9];
    crane = &obj[10];
    left = &obj[11];
    right = &obj[12];
    for (i = 0; i < 8; i++)
        cable[i] = &obj[i + 1];
    if (object_despawn_off(crane, obj) != 0) {
        obj->flags.in_use = 1;
        return;
    }
    if (!crane->flags.on_screen) {
        if (spawn_in_view(obj) != 0) {
            type = obj->type;
            palette_set_band(type_bands[type].first, type_bands[type].count, 3);
            object_reset(crane, obj, 5, &stage_frames[crusher_set], 4);
            crane->state.all = 0;
            FLAGS_LOW(crane) |= 0x8A;
            crane->weapon = 1;
            crane->damage = 4;
            object_reset(me, obj, 5, &stage_frames[crusher_set + 2], 0);
            me->flags.drawn = 1;
            object_reset(crusher, obj, 6, &stage_frames[crusher_set + 6], 4);
            crusher->weapon = 1;
            crusher->damage = 4;
        }
        return;
    }
    if (crane->hits > (short)0) {
        if (crusher->hits > (short)0) {
            for (i = 0; i < 8; i++)
                cable[i]->flags.drawn = 0;
            crusher->flags.drawn = 1;
        }
        object_set_frame(crane, &stage_frames[crusher_set]);
        if (!crusher->state.b.s2) {
            crusher->flags.drawn = 0;
            if (crane->x > obj->range_right)
                crane->facing.all = 0x80;
            else if (crane->x < obj->range_left)
                crane->facing.all = 0;
            crane->y += (unsigned char)(crane->timer & 1) ? -1 : 1;
            crane->x += crane->facing.b.left ? -1 : 1;
            object_set_frame(crane, &stage_frames[crusher_set + 1]);
            crane->timer++;
            if ((crane->x & 0xFFF0) == crane->x) {
                if (rand() % 3 == 0) {
                    for (dy = 0; dy != 160; dy += 8) {
                        a = map_get_block(crane->left, crane->bottom + 1 + dy, 1);
                        b = map_get_block(crane->right, crane->bottom + 1 + dy, 1);
                        for (j = 0; j < COUNT(drop_blocks); j++)
                            if (drop_blocks[j] == a)
                                break;
                        for (i = 0; i < COUNT(drop_blocks); i++)
                            if (drop_blocks[i] == b)
                                break;
                        if (j < 8 && i < 8) {
                            crane->steps = 0;
                            crusher->state.all |= 6;
                            crusher->x = crane->x;
                            crusher->y = crane->y;
                            left->x = crane->x;
                            left->y = crane->y;
                            left->facing.all = 0x80;
                            right->x = crane->x;
                            right->y = crane->y;
                            right->facing.all = 0;
                        }
                    }
                }
            }
        } else if (crusher->state.b.s1) {
            if (crane->steps >= (short)0 && crane->steps <= (short)3) {
                object_set_frame(crane, &stage_frames[crusher_set]);
                crane->steps++;
            } else if (crane->steps >= (short)4 && crane->steps <= (short)7) {
                if (crane->steps == (short)4)
                    crane->facing.all ^= 0x80;
                crusher->flags.drawn = 0;
                object_set_frame(crane, &stage_frames[crusher_set + 1]);
                crane->steps++;
            } else if (crane->steps >= (short)8 && crane->steps <= (short)19) {
                if (crane->steps == (short)8)
                    crane->facing.all ^= 0x80;
                left->flags.drawn = 1;
                right->flags.drawn = 1;
                object_set_frame(crane, &stage_frames[crusher_set]);
                object_set_frame(left, &stage_frames[crusher_set + 11 + ((crane->steps >> 2) - 2)]);
                object_set_frame(right, &stage_frames[crusher_set + 11 + ((crane->steps >> 2) - 2)]);
                crane->steps++;
            } else {
                crusher->state.b.s1 = 0;
                FLAGS_LOW(crusher) |= 0x42;
                left->flags.drawn = 0;
                right->flags.drawn = 0;
            }
        } else if (crusher->state.b.s0) {
            if (crusher->hits > (short)0) {
                if (crusher->speed_y > 0) {
                    crane->y += crusher->speed_y;
                    object_set_frame(crane, crane->frame);
                    crusher->speed_y--;
                } else {
                    if (crane->y > obj->spawn_y)
                        crane->y--;
                    else
                        crane->y = obj->spawn_y;
                    object_set_frame(crane, &stage_frames[crusher_set]);
                    crusher->y -= 2;
                    if (crusher->y <= crane->y) {
                        crusher->x = crane->x;
                        crusher->y = crane->y;
                    }
                    object_set_frame(crusher, &stage_frames[crusher_set + 6]);
                    if (crane->y == obj->spawn_y && crusher->y == crane->y) {
                        crusher->state.all &= ~5;
                        FLAGS_LOW(crusher) &= ~0x42;
                    }
                }
            }
        }
        if (crusher->hits > (short)0) {
            if (crusher->y - crane->y > 64) {
                crane->y += crusher->y - crane->y - 64;
                object_set_frame(crane, crane->frame);
            }
            if (crane->y - obj->spawn_y > 128)
                crusher->state.b.s0 = 1;
            for (i = 0; i < 8; i++) {
                if (crane->y + i * 8 < crusher->y) {
                    cable[i]->flags.drawn = 1;
                    cable[i]->x = crane->x;
                    cable[i]->y = crane->y + i * 8;
                    cable[i]->facing.all = crane->facing.all;
                    object_set_frame(cable[i], &stage_frames[crusher_set + 7]);
                }
            }
        }
        me->x = crane->x;
        me->y = crane->y;
        me->timer++;
        if (me->timer > (short)3)
            me->timer = 0;
        object_set_frame(me, &stage_frames[crusher_set + 2 + me->timer]);
        crane->last_top = crane->y;
        object_hurt_player(crane);
    } else if (!crane->state.b.s3) {
        if (crane->flags.drawn) {
            object_spawn(crane, 0);
            drop_random_item(crane);
            FLAGS(crane) &= 0x80;
            crane->state.all = 0;
            FLAGS(me) = 0;
            obj->flags.in_use = 1;
        } else if (crusher->hits > (short)0) {
            for (i = 0; i < COUNT(cable); i++) {
                if (cable[i]->flags.drawn) {
                    tmp.x = crane->x;
                    tmp.y = crane->last_top;
                    object_spawn(&tmp, 5);
                    crane->last_top += 8;
                    FLAGS(cable[i]) = 0;
                    break;
                }
            }
            if (i >= 8)
                crane->state.b.s3 = 1;
        } else
            crane->state.b.s3 = 1;
    } else {
        FLAGS(crane) = 0;
        FLAGS(left) = 0;
        FLAGS(right) = 0;
        if (crusher->hits > (short)0) {
            if (!(unsigned char)(crusher->state.all & 6)) {
                crusher->x = obj->x;
                crusher->y = obj->y;
                object_set_frame(crusher, &stage_frames[crusher_set + 6]);
            }
            crusher->state.all = 0;
            FLAGS_LOW(crusher) |= 0x48;
        }
    }
}
