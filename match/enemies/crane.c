/* The crane and its crusher. */
#include "enemy.h"

union hit {                             /* layer_render's bits, one by one */
    unsigned short all;
    struct { unsigned short head:1, spikes:1, floor:1, left:1, right:1, h5:1, h6:1, h7:1, h8:1, h9:1, pit:1, h11:1, h12:1, h13:1, h14:1, h15:1; } b;
};
extern struct { unsigned short first, count; } type_bands[]; /* per type: palette_set_band's arguments */
extern int probe_w, probe_dx, probe_h, probe_dy;
extern int crusher_set;                 /* the crane's and the crusher's frames */
extern int shake;                       /* the screen shakes this many frames */
extern struct { unsigned short from, to; } cracks_left[12]; /* a floor block, what it cracks to */
extern struct { unsigned short from, to; } cracks_right[12];
extern unsigned short drop_blocks[8];   /* the blocks it drops the crusher on */
extern void drop_random_item(struct object *obj);
extern unsigned short layer_render(struct object *obj, int layer, int flags);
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
            FLAGS_LOW(crane) |= F_SHOOTABLE | F_DRAWN | F_ON_SCREEN;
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
                FLAGS_LOW(crusher) |= F_SHOOTABLE | F_IN_USE;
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
                        FLAGS_LOW(crusher) &= ~(F_SHOOTABLE | F_IN_USE);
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
            object_spawn(crane, OBJ_EXPLOSION);
            drop_random_item(crane);
            FLAGS(crane) &= F_ON_SCREEN;
            crane->state.all = 0;
            FLAGS(me) = 0;
            obj->flags.in_use = 1;
        } else if (crusher->hits > (short)0) {
            for (i = 0; i < COUNT(cable); i++) {
                if (cable[i]->flags.drawn) {
                    tmp.x = crane->x;
                    tmp.y = crane->last_top;
                    object_spawn(&tmp, OBJ_CRUSHER_DUST);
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
            FLAGS_LOW(crusher) |= F_DRAWN | F_IN_USE;
        }
    }
}

/* the crusher: falls, cracks the floor under it, and comes loose when the crane is gone */
void enemy_06_crusher(struct object *obj)
{
    struct object *me, *body, *p;
    struct object tmp;
    struct object *pieces[8];
    int i, n, speed;
    unsigned short hit, block, side, crack;

    me = obj;
    body = &obj[1];
    probe_w = 6;
    probe_dx = -16;
    probe_h = 3;
    probe_dy = -3;
    push_x = 0;
    push_y = 0;
    if (!body->flags.on_screen && object_despawn_off(body, 0) != 0) {
        obj->state.all = 0;
        FLAGS(obj) = 0;
        return;
    }
    for (i = 0, p = &me[-8]; i < 8; i++, p++)
        pieces[i] = p;
    speed = me->speed_y;
    if (me->hits > (short)0) {
        if (!me->state.b.s0)
            hit = layer_render(me, 1, 3);
        else {
            push_y = speed;
            hit = layer_render(me, 1, 0);
        }
        me->y += push_y;
        object_set_frame(me, &stage_frames[crusher_set + 6]);
        if ((unsigned char)(hit & MET_FLOOR)) {
            sound_play(SND_THUD);
            me->speed_y = speed;
            shake = 15;
            if (rand() % 2)
                me->state.b.s0 = 1;
            block = map_get_block(me->left, me->bottom + 1, 1);
            crack = 0;
            for (i = 0; i < 12; i++)
                if (block == cracks_left[i].from)
                    crack = cracks_left[i].to;
            side = map_get_block(me->left - 16, me->bottom + 1, 1);
            if (crack) {
                if ((crack == (unsigned short)0x239 || crack == (unsigned short)0x23C || crack == (unsigned short)0x23F || crack == (unsigned short)0x242) &&
                    (side == (unsigned short)0x23B || side == (unsigned short)0x23E || side == (unsigned short)0x241 || side == (unsigned short)0x244)) {
                    crack++;
                    side--;
                    map_set_block(me->left - 16, me->bottom + 1, 1, side);
                }
                map_set_block(me->left, me->bottom + 1, 1, crack);
            }
            block = map_get_block(me->left, me->bottom - 15, 1);
            if (block >= (unsigned short)0x239 && block <= (unsigned short)0x23B) {
                block += 3;
                map_set_block(me->left, me->bottom - 15, 1, block);
            } else if (block >= (unsigned short)0x242 && block <= (unsigned short)0x244) {
                block -= 3;
                map_set_block(me->left, me->bottom - 15, 1, block);
            }
            block = map_get_block(me->right, me->bottom + 1, 1);
            crack = 0;
            for (i = 0; i < 12; i++)
                if (block == cracks_right[i].from)
                    crack = cracks_right[i].to;
            side = map_get_block(me->right + 16, me->bottom + 1, 1);
            if (crack) {
                if ((crack == (unsigned short)0x23B || crack == (unsigned short)0x23E || crack == (unsigned short)0x241 || crack == (unsigned short)0x244) &&
                    (side == (unsigned short)0x239 || side == (unsigned short)0x23C || side == (unsigned short)0x23F || side == (unsigned short)0x242)) {
                    crack--;
                    side++;
                    map_set_block(me->right + 16, me->bottom + 1, 1, side);
                }
                map_set_block(me->right, me->bottom + 1, 1, crack);
            }
            side = map_get_block(me->right, me->bottom - 15, 1);
            if (side >= (unsigned short)0x239 && side <= (unsigned short)0x23B) {
                side += 3;
                map_set_block(me->right, me->bottom - 15, 1, side);
            } else if (side >= (unsigned short)0x242 && side <= (unsigned short)0x244) {
                side -= 3;
                map_set_block(me->right, me->bottom - 15, 1, side);
            }
            for (i = 0; i < 4; i++) {
                tmp.x = me->x;
                tmp.y = me->y;
                tmp.facing.all = me->facing.all;
                n = rand() % 3;
                n += crusher_set + 8;
                tmp.frame = &stage_frames[n];
                tmp.aim_x = rand() % 33 - 16;
                tmp.aim_y = -8;
                object_spawn(&tmp, OBJ_DEBRIS);
            }
            if (body->hits <= (short)0)
                FLAGS_LOW(me) &= ~(F_DRAWN | F_IN_USE);
        }
        object_hurt_player(me);
    } else if (!me->state.b.s3) {
        if (me->flags.drawn) {
            object_spawn(me, OBJ_EXPLOSION);
            FLAGS(me) = 0;
            me->last_top = me->y;
            FLAGS_LOW(obj) |= F_IN_USE | F_ON_SCREEN;
        } else {
            for (i = 7; i >= 0; i--) {
                if (pieces[i]->flags.drawn) {
                    tmp.x = me->x;
                    tmp.y = me->last_top;
                    object_spawn(&tmp, OBJ_CRUSHER_DUST);
                    me->last_top -= 8;
                    FLAGS(pieces[i]) = 0;
                    break;
                }
            }
            if (i < 0)
                me->state.b.s3 = 1;
        }
    } else {
        me->state.all = 0;
        FLAGS(me) = 0;
        body->hits = 0;
    }
}
