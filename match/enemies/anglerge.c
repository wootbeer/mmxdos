/* Anglerge. */
#include "enemy.h"

extern int shake;                       /* the screen shakes this many frames */
extern unsigned short camera_sliding;   /* (word) set while it slides there */
extern unsigned short camera_free;      /* (word) 0 while a fight holds the camera */
extern int camera_target_x;             /* where the camera slides to, 4 pixels a frame */
extern int stage_scroll;                /* -> the stage's scroll: +0x18 its left, +0x1C its right */
extern unsigned short anim_cmd;         /* anim_run's command: 0x8000 more; then part, frame, dx */
extern struct { unsigned short first, count; } type_bands[]; /* per type: palette_set_band's arguments */
extern int type_slots[];                /* objects in a group, by type */
extern int camera_x, ember_set, scratch, anglerge_old_left, anglerge_old_right, dword_140748[];
extern struct anim_step script_14089C[], script_140A28[], script_140950[], script_140758[];
extern void anim_run(struct anim_step *script, struct object *obj);
extern short object_hurt_player(struct object *obj);
extern short spawn_in_view_x(struct object *spot, short again);
extern void palette_set_band(int band, int count, int set);
extern void object_reset(struct object *obj, struct object *spot, int type, struct frame *frame, int hits);
extern void drop_random_item(struct object *obj);
extern void object_flash(struct object *obj);

/* NOT YET MATCHING: 109 of 1238 instructions differ, 64 of them only in a local's stack slot. */
void enemy_5B_anglerge(struct object *obj)
{
    struct object *me;
    struct object *part4;
    long p;
    long m;
    struct object *part;
    long t;
    long flip;
    long n;
    struct object *part1;
    struct object *part2;
    struct object *part3;
    long dir;
    long side;
    long step;
    struct object *tent[4][3];
    long k;

    me = obj;
    part1 = &obj[1];
    part2 = &obj[2];
    part3 = &obj[3];
    part4 = &obj[4];
    for (n = 0; n < 4; n++) {
        part = &obj[n * 3 + 5];
        for (k = 0; k < 3; k++)
            tent[n][k] = &part[k];
    }
    if (!me->flags.on_screen) {
        if (!spawn_in_view_x(obj, 0))
            return;
        scratch = obj->type;
        palette_set_band(type_bands[scratch].first, type_bands[scratch].count, 3);
        palette_set_band(type_bands[scratch].first + 1, type_bands[scratch].count + 1, 3);
        object_reset(me, obj, 0x5B, &stage_frames[ember_set], 64);
        me->spawn_x = me->x;
        me->spawn_y = me->y;
        me->y += 64;
        object_set_frame(me, me->frame);
        FLAGS_LOW(me) |= F_SHOOTABLE | F_DRAWN | F_ON_SCREEN;
        me->weapon = 5;
        me->damage = 4;
        part1->flags.drawn = 1;
        part1->frame = &stage_frames[ember_set + 1];
        part1->x = me->boxes[4];
        part1->y = me->boxes[5];
        part1->steps = 0;
        part2->flags.drawn = 1;
        part2->frame = &stage_frames[ember_set + 4];
        part3->flags.drawn = 1;
        part3->frame = &stage_frames[ember_set + 9];
        part3->steps = 0;
        FLAGS_LOW(part4) |= F_SHOOTABLE | F_DRAWN;
        part4->frame = &stage_frames[ember_set + 8];
        part4->weapon = 5;
        part4->hits = 6;
        part4->damage = 4;
        anglerge_old_left = *((int *)(stage_scroll + 24));
        anglerge_old_right = *((int *)(stage_scroll + 28));
        *((int *)(stage_scroll + 28)) = me->range_left + 0x140;
        sound_play(SND_ANGLERGE_WALL);
    } else {
        if ((!me->state.b.s1) || (!me->state.b.s6)) {
            if (!me->state.b.s6) {
                shake = 15;
                me->y -= 2;
                for (p = 0; p < 17; p++)
                    obj[p].flags.list_0 = 1;
                if (me->y <= me->spawn_y) {
                    me->y = me->spawn_y;
                    me->state.b.s6 = 1;
                    me->weapon = 7;
                    part4->weapon = 7;
                    for (p = 0; p < 17; p++)
                        obj[p].flags.list_0 = 0;
                    for (n = 0; n < 4; n++) {
                        tent[n][0]->steps = 0;
                        tent[n][0]->y = me->boxes[2];
                        FLAGS(tent[n][0]) = 0;
                        tent[n][0]->weapon = 3;
                        tent[n][0]->hits = 0;
                        if (n % 2 == 0)
                            tent[n][0]->x = me->boxes[0];
                        else
                            tent[n][0]->x = me->boxes[1];
                        for (k = 0; k < 3; k++)
                            tent[n][k]->damage = 2;
                    }
                }
            }
            if (!me->state.b.s1) {
                if (camera_x == me->range_left) {
                    me->state.b.s1 = 1;
                    *((int *)(stage_scroll + 24)) = me->range_left;
                    me->state.b.s2 = 1;
                } else {
                    camera_sliding = 1;
                    camera_free = 0;
                    camera_target_x = me->range_left;
                }
            }
            object_set_frame(me, me->frame);
            part1->x = me->boxes[4];
            part1->y = me->boxes[5];
            object_set_frame(part1, part1->frame);
            part2->x = me->boxes[6];
            part2->y = me->boxes[7];
            object_set_frame(part2, part2->frame);
            part3->x = me->boxes[8];
            part3->y = me->boxes[9];
            object_set_frame(part3, part3->frame);
            part4->x = part3->boxes[4];
            part4->y = part3->boxes[5];
            object_set_frame(part4, part4->frame);
            return;
        }
        if (me->hits > (short)0 && (!me->state.b.s2)) {
            if ((!player.flags.hurt) && player.y >= me->check_top && player.y <= me->check_bottom
                    && player.x < part2->x && me->timer < (short)0x70) {
                if (me->state.b.s7)
                    player.speed_x -= 3;
                else
                    player.speed_x += 3;
                player.state.x.pulled = 1;
            }
            if (part2->timer < (short)0x80 && (!((unsigned char)(part2->timer & 3)))) {
                if (me->state.b.s7) {
                    spawner.x = part2->x - 16;
                    spawner.y = part2->y - 8;
                    spawner.aim_x = me->range_left + (rand() & 0x3F);
                    spawner.aim_y = part2->y + ((rand() & 0x3F) - 32);
                } else {
                    spawner.x = me->range_left + (rand() & 0x3F);
                    spawner.y = part2->y + ((rand() & 0x3F) - 32);
                    spawner.aim_x = part2->x - 16;
                    spawner.aim_y = part2->y - 8;
                }
                object_spawn(&spawner, OBJ_ANGLERGE_SUCTION);
                if (!((unsigned char)(part2->timer & 7)))
                    sound_play(SND_SUCTION);
            }
            part2->steps = part2->timer % 12;
            part2->frame = &stage_frames[ember_set + 4 + part2->steps / 3];
            part2->timer++;
            if (part2->timer >= (short)0x90)
                me->state.b.s3 = 1;
        } else if (me->state.b.s2) {
            if (me->steps < (short)10) {
                me->steps++;
                me->timer = 0;
                if ((unsigned char)(rand() & 0x20))
                    me->state.b.s0 = 1;
                else
                    me->state.b.s0 = 0;
            } else {
                if (me->timer % 2 == 0) {
                    t = me->timer / 2;
                    for (n = 0; n < 4; n++) {
                        anim_cmd = 0;
                        flip = 0;
                        if (t < 10) {
                            tent[n][0]->flags.drawn = 1;
                            tent[n][0]->frame = &stage_frames[ember_set + 31 + (n >> 1) * 7];
                            if (!(t & 3))
                                tent[n][0]->x++;
                            else if ((t & 3) == 2)
                                tent[n][0]->x--;
                            tent[n][1]->flags.drawn = 1;
                            if (t < 7)
                                tent[n][1]->frame = &stage_frames[ember_set + 12 + (t & 1) + (n >> 1) * 6];
                            else
                                tent[n][1]->frame = &stage_frames[(n >> 1) * 6 + (ember_set + 14)];
                        } else if (t < 16) {
                            tent[n][0]->frame = &stage_frames[(t - 10) / 2 + 1 + (ember_set + 31) + n / 2 * 7];
                            tent[n][1]->flags.drawn = 1;
                            tent[n][1]->frame = &stage_frames[ember_set + 17 + n / 2 * 6];
                            if (t == 15) {
                                tent[n][0]->flags.shootable = 1;
                                tent[n][0]->flags.hurt = 0;
                                tent[n][0]->weapon = 3;
                                tent[n][0]->hits = 2;
                                tent[n][2]->flags.drawn = 1;
                                tent[n][2]->facing.b.left = 1;
                                if (n / 2 == 0)
                                    tent[n][2]->frame = &stage_frames[ember_set + 27];
                                else
                                    tent[n][2]->frame = &stage_frames[ember_set + 25];
                            }
                            tent[n][0]->anim_step = 0;
                        } else {
                            for (k = 0; k < 3; k++)
                                tent[n][k]->facing.b.left = 0;
                            dir = n >> 1;
                            side = dir;
                            if (me->state.b.s0) {
                                if (!(n & 1))
                                    anim_run(script_140758, tent[n][0]);
                                else
                                    anim_run(script_14089C, tent[n][0]);
                            } else if (!(n & 1))
                                anim_run(script_140950, tent[n][0]);
                            else
                                anim_run(script_140A28, tent[n][0]);
                            if (tent[n][0]->hits <= (short)0 && tent[n][0]->flags.drawn) {
                                anim_cmd = 8;
                                spawner.x = tent[n][0]->x;
                                spawner.y = tent[n][0]->y;
                                spawner.frame = tent[n][0]->frame;
                                object_spawn(&spawner, OBJ_EXPLOSION);
                            }
                            if (t == 16) {
                                tent[n][0]->x = tent[n][0]->boxes[8];
                                tent[n][0]->y = tent[n][0]->boxes[9];
                                tent[n][0]->frame = &stage_frames[ember_set + 29];
                                tent[n][1]->frame = &stage_frames[ember_set + 17 + side * 6];
                                tent[n][2]->frame = &stage_frames[ember_set + 26];
                            }
                            switch (anim_cmd) {
                            case 1:
                                tent[n][0]->frame = &stage_frames[ember_set + 29];
                                tent[n][1]->frame = &stage_frames[ember_set + 17 + side * 6];
                                tent[n][2]->frame = &stage_frames[ember_set + 26];
                                tent[n][0]->x -= 11;
                                tent[n][0]->steps = 0;
                                break;
                            case 2:
                                tent[n][0]->frame = &stage_frames[ember_set + 30];
                                tent[n][1]->frame = &stage_frames[side * 6 + (ember_set + 15)];
                                tent[n][2]->frame = &stage_frames[ember_set + 28];
                                if (!side) {
                                    tent[n][0]->y -= 11;
                                } else {
                                    flip = 1;
                                    tent[n][0]->y += 11;
                                }
                                tent[n][0]->steps = 0;
                                break;
                            case 3:
                                tent[n][0]->frame = &stage_frames[ember_set + 30];
                                tent[n][1]->frame = &stage_frames[(1 - side) * 6 + (ember_set + 15)];
                                tent[n][2]->frame = &stage_frames[ember_set + 24];
                                if (!side) {
                                    flip = 1;
                                    tent[n][0]->y += 11;
                                } else {
                                    tent[n][0]->y -= 11;
                                }
                                tent[n][0]->steps = 0;
                                break;
                            case 5:
                                dir = 1 - side;
                            case 4:
                                step = tent[n][0]->steps;
                                tent[n][0]->facing.b.left = 0;
                                tent[n][2]->facing.b.left = 0;
                                switch (step) {
                                case 0:
                                    object_set_frame(tent[n][0], tent[n][0]->frame);
                                    tent[n][0]->x = tent[n][0]->boxes[4];
                                    tent[n][0]->frame = &stage_frames[dir * 7 + (ember_set + 35) + step];
                                    tent[n][1]->frame = &stage_frames[ember_set + 16 + dir * 6];
                                    tent[n][2]->frame = &stage_frames[ember_set + 26];
                                    break;
                                case 1:
                                    tent[n][0]->frame = &stage_frames[dir * 7 + (step + (ember_set + 35))];
                                    tent[n][1]->frame = &stage_frames[dir * 6 + (ember_set + 15)];
                                    tent[n][2]->frame = &stage_frames[ember_set + 26];
                                    break;
                                case 2:
                                    tent[n][0]->frame = &stage_frames[dir * 7 + (ember_set + 35 + step)];
                                    tent[n][0]->frame = &stage_frames[ember_set + 30];
                                    tent[n][1]->frame = &stage_frames[dir * 6 + (ember_set + 15)];
                                    if (!dir) {
                                        tent[n][0]->y -= 22;
                                        tent[n][2]->frame = &stage_frames[ember_set + 27];
                                    } else {
                                        flip = 1;
                                        tent[n][0]->y += 22;
                                        tent[n][2]->frame = &stage_frames[ember_set + 25];
                                    }
                                    break;
                                }
                                tent[n][0]->steps++;
                                if (tent[n][0]->steps >= (short)3) {
                                    tent[n][0]->steps = 0;
                                    tent[n][0]->anim_step++;
                                }
                                break;
                            case 7:
                                dir = 1 - side;
                            case 6:
                                flip = 1;
                                step = tent[n][0]->steps;
                                tent[n][0]->facing.b.left = 1;
                                tent[n][2]->facing.b.left = 0;
                                switch (step) {
                                case 0:
                                    object_set_frame(tent[n][0], tent[n][0]->frame);
                                    if (!dir)
                                        tent[n][0]->y = tent[n][0]->boxes[5];
                                    else
                                        tent[n][0]->y = tent[n][0]->boxes[7];
                                    tent[n][0]->frame = &stage_frames[ember_set + 35 + (2 - step) + (1 - dir) * 7];
                                    tent[n][1]->frame = &stage_frames[ember_set + 16 + dir * 6];
                                    if (!dir)
                                        tent[n][2]->frame = &stage_frames[ember_set + 28];
                                    else
                                        tent[n][2]->frame = &stage_frames[ember_set + 24];
                                    break;
                                case 1:
                                    tent[n][0]->frame = &stage_frames[(1 - dir) * 7 + (ember_set + 35 + (2 - step))];
                                    tent[n][1]->frame = &stage_frames[ember_set + 17 + dir * 6];
                                    if (!dir)
                                        tent[n][2]->frame = &stage_frames[ember_set + 28];
                                    else
                                        tent[n][2]->frame = &stage_frames[ember_set + 24];
                                    break;
                                case 2:
                                    tent[n][0]->x -= 22;
                                    tent[n][0]->frame = &stage_frames[ember_set + 35 + (2 - step) + (1 - dir) * 7];
                                    tent[n][1]->frame = &stage_frames[ember_set + 17 + dir * 6];
                                    if (!dir)
                                        tent[n][2]->frame = &stage_frames[ember_set + 27];
                                    else
                                        tent[n][2]->frame = &stage_frames[ember_set + 25];
                                    break;
                                }
                                tent[n][0]->steps++;
                                if (tent[n][0]->steps >= (short)3) {
                                    tent[n][0]->steps = 0;
                                    tent[n][0]->anim_step++;
                                }
                                break;
                            case 8:
                                FLAGS(tent[n][0]) = 0;
                                tent[n][0]->facing.all = 0;
                                tent[n][0]->frame = &stage_frames[ember_set + 31 + side * 7];
                                tent[n][0]->hits = 0;
                                FLAGS(tent[n][1]) = 0;
                                tent[n][1]->facing.all = 0;
                                FLAGS(tent[n][2]) = 0;
                                tent[n][2]->facing.all = 0;
                                if (!(n & 1))
                                    tent[n][0]->x = me->boxes[0] + 1;
                                else
                                    tent[n][0]->x = me->boxes[1] + 1;
                                tent[n][0]->y = me->boxes[2];
                                break;
                            }
                            if (tent[n][0]->flags.drawn) {
                                object_hurt_player(tent[n][0]);
                                object_hurt_player(tent[n][1]);
                                object_hurt_player(tent[n][2]);
                            }
                        }
                        object_set_frame(tent[n][0], tent[n][0]->frame);
                        if (flip) {
                            tent[n][1]->x = tent[n][0]->boxes[6];
                            tent[n][1]->y = tent[n][0]->boxes[7];
                            tent[n][2]->x = tent[n][0]->boxes[4];
                            tent[n][2]->y = tent[n][0]->boxes[5];
                        } else {
                            tent[n][1]->x = tent[n][0]->boxes[4];
                            tent[n][1]->y = tent[n][0]->boxes[5];
                            tent[n][2]->x = tent[n][0]->boxes[6];
                            tent[n][2]->y = tent[n][0]->boxes[7];
                        }
                        object_set_frame(tent[n][1], tent[n][1]->frame);
                        object_set_frame(tent[n][2], tent[n][2]->frame);
                    }
                }
                me->timer++;
                k = 0;
                for (m = 0; m < 4; m++) {
                    if (tent[m][0]->flags.drawn)
                        k = 1;
                }
                if (!k) {
                    me->state.b.s3 = 1;
                    me->steps = 0;
                    me->timer = 0;
                }
            }
        }
    }
    if (me->hits <= (short)0) {
        if (!me->state.b.s4) {
            part4->flags.shootable = 0;
            part4->hits = 0;
            me->state.b.s4 = 1;
            me->aim_x = 0;
            sound_play(SND_SUB_BLAST);
        }
        if (!(me->aim_x & 2))
            me->flags.drawn = 1;
        else
            me->flags.drawn = 0;
        if (!(me->aim_x & 3)) {
            n = me->x - 30 + (rand() & 0x3F);
            k = me->y - 10 + (rand() & 0xF);
            spawner.x = n;
            spawner.y = k;
            object_spawn(&spawner, OBJ_EXPLOSION);
        }
        if (me->aim_x == 51 && me->state.b.s2 && (!me->state.b.s3))
            me->aim_x = 47;
        me->aim_x++;
        if (me->aim_x == 52)
            drop_random_item(part1);
        else if (me->aim_x == 56)
            drop_random_item(part2);
        else if (me->aim_x == 60)
            drop_random_item(me);
        else if (me->aim_x > 63) {
            *((int *)(stage_scroll + 24)) = anglerge_old_left;
            *((int *)(stage_scroll + 28)) = anglerge_old_right;
            for (n = 0; n < type_slots[obj->type]; n++) {
                FLAGS(&obj[n]) = 0;
                obj[n].state.all = 0;
            }
            camera_free = 1;
            return;
        }
    } else {
        object_hurt_player(me);
    }
    part1->frame = &stage_frames[ember_set + 1 + dword_140748[part1->steps / 8]];
    part1->steps++;
    part1->steps &= 0x1F;
    part3->frame = &stage_frames[ember_set + 9 + part3->steps / 11];
    part3->steps++;
    part3->steps %= (short)33;
    if (part4->hits <= (short)0 && (part4->flags.drawn || part4->state.b.s5)) {
        if (!part4->state.b.s4) {
            *((unsigned char *)(&part4->state)) |= 0x30;
            part4->steps = 0;
            object_spawn(part3, OBJ_EXPLOSION);
            part4->aim_x = -4;
            part4->aim_y = -4;
            part3->aim_x = -4;
            part3->aim_y = -4;
        }
        part4->x += part4->aim_x;
        part4->y += part4->aim_y;
        part4->aim_y++;
        part3->x += part3->aim_x;
        part3->y += part3->aim_y;
        part3->aim_y++;
        if (part4->steps / 2 % 2)
            part4->flags.drawn = 1;
        else
            part4->flags.drawn = 0;
        part4->steps++;
        if (part4->steps >= (short)25) {
            part4->state.b.s5 = 0;
            FLAGS_LOW(part4) &= ~(F_DRAWN | F_HURT);
            FLAGS_LOW(part3) &= ~(F_DRAWN | F_HURT);
        }
    } else {
        object_hurt_player(part4);
    }
    object_set_frame(me, me->frame);
    part1->x = me->boxes[4];
    part1->y = me->boxes[5];
    object_set_frame(part1, part1->frame);
    part2->x = me->boxes[6];
    part2->y = me->boxes[7];
    object_set_frame(part2, part2->frame);
    if (!part4->state.b.s5) {
        part3->x = me->boxes[8];
        part3->y = me->boxes[9];
    }
    object_set_frame(part3, part3->frame);
    part4->x = part3->boxes[4];
    part4->y = part3->boxes[5];
    object_set_frame(part4, part4->frame);
    if (me->hits > (short)0 && me->state.b.s3) {
        me->state.b.s3 = 0;
        if ((!me->state.b.s2) || (!((unsigned char)(rand() & 3)))) {
            me->state.b.s2 = 1;
            me->state.b.s7 = 0;
        } else {
            me->state.b.s2 = 0;
            if (!((unsigned char)(rand() & 0x80)))
                me->state.b.s7 = 1;
            else
                me->state.b.s7 = 0;
        }
        part2->timer = 0;
    }
    if (me->flags.hurt && me->hits > (short)0)
        object_flash(me);
}
