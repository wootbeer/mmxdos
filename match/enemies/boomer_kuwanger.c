/* Boomer kuwanger: boss of stage 6. */
#include "enemy.h"

extern unsigned short anim_cmd;         /* anim_run's command: 0x8000 more; then part, frame, dx */
extern unsigned short x_posed;          /* X has his talking pose, set once a scene */
extern struct { unsigned short first, count; } type_bands[]; /* per type: palette_set_band's arguments */
extern int type_slots[];                /* objects in a group, by type */
extern int stage_scroll;                /* -> the stage's scroll: +0x18 its left, +0x1C its right */
extern unsigned short camera_free;      /* (word) 0 while a fight holds the camera */
extern int stage_load_boss[];           /* 13 routines */
extern unsigned char stages_done;       /* a bit per stage beaten (0: the intro) */
extern unsigned short camera_sliding;   /* (word) set while it slides there */
extern char boomer_kuwanger_script[], x_frame_72[], x_frame_73[], boomer_kuwanger_script2[],
        boss_bar_frame[];
extern int dword_13BAEC[][2], aim_directions[][2];
extern int boomer_set, probe_dy, probe_h, scratch, light_next, room_right, sprites_loaded;
extern unsigned short land_hit, camera_free_y;
extern void anim_run(struct anim_step *script, struct object *obj);
extern void anim_call(struct anim_step *script, struct object *obj, unsigned short label);
extern void music_play(int song, int loops), music_stop(void), music_set_volume(int volume, int ms);
extern unsigned short layer_render(struct object *obj, int layer, int flags);
extern void object_aim_at(struct object *obj, int x, int y, int speed);
extern void anim_goto(struct anim_step *script, struct object *obj, unsigned short label);
extern void object_step(struct object *obj);
extern short object_aim_dir(struct object *obj, int x, int y);
extern short object_hurt_player(struct object *obj);
extern void meter_draw(int x, int y, int units, int max, struct frame *icon);
extern void object_flash(struct object *obj);
extern void palette_set_band(int band, int count, int set);
extern void music_set_volume(int volume, int ms);
extern void object_reset(struct object *obj, struct object *spot, int type, struct frame *frame, int hits);
extern int object_face_player();

/* whether its middle is in a box (never called) */
long slide_cannon_in_box(struct object *obj, struct object *box)
{
    if (obj->x >= box->boxes[0] && obj->x <= box->boxes[1] && obj->y >= box->boxes[2]
            && obj->y <= box->boxes[3])
        return 1;
    return 0;
}

/* boss of stage 6 */
void enemy_4C_boomer_kuwanger(struct object *obj)
{
    long high;
    struct object *me;
    struct object *part1;
    struct object *part2;
    struct object *part3;
    long random;
    long low;
    long dir;
    long j;

    me = obj;
    part1 = &obj[1];
    part2 = &obj[2];
    part3 = &obj[3];
    if (!me->flags.on_screen) {
        if (player.x >= obj->range_left && player.x <= obj->range_right && player.y >= obj->check_top
                && player.y <= obj->check_bottom && (!camera_sliding)) {
            if ((!((unsigned char)(stages_done & DONE(STAGE_BOOMER_KUWANGER)))) || stage > 8) {
                scratch = obj->type;
                palette_set_band(type_bands[scratch].first, type_bands[scratch].count, 3);
                palette_set_band(type_bands[scratch].first + 1, type_bands[scratch].count + 1, 3);
                object_reset(me, obj, 76, &stage_frames[boomer_set], 33);
                FLAGS(me) |= F_SHOOTABLE | F_ON_SCREEN | F_LIST_2;
                me->state.all = 0;
                me->state.b.s15 = 1;
                me->weapon = 13;
                me->damage = 4;
                me->facing.all = 0;
                part1->damage = 2;
                camera_free = 0;
                camera_free_y = 0;
            } else if (player.type == XT_PLAY) {
                FLAGS(me) = 0;
                player.type = XT_BEAM_OUT;
                player.anim_step = 0;
            }
        }
    } else if (me->hits > (short)0) {
        part2->flags.drawn = 0;
        if (me->state.b.s15) {
            anim_run(boomer_kuwanger_script, obj);
            switch (anim_cmd) {
            case 1:
                if (player.type == XT_PLAY) {
                    player.type = XT_SCENE;
                    player.anim_step = 0;
                    x_posed = 0;
                    obj->anim_step++;
                    music_play(1, 0);
                }
                break;
            case 2:
                me->state.b.s15 = 0;
                me->state.b.s0 = 1;
                me->steps = 0;
                me->aim_x = me->x;
                me->aim_y = me->y;
                break;
            case 3:
                me->state.b.s15 = 0;
                me->state.b.s1 = 1;
                me->steps = 0;
                break;
            case 4:
                player.type = XT_PLAY;
                music_play(2, 0);
                break;
            case 6:
                me->state.all &= ~0xE004;
                me->state.all |= 0x6004;
                me->timer = ((player.x - me->x < 0) ? (-(player.x - me->x)) : (player.x - me->x)) / 12;
                me->steps = 0;
                sound_play(SND_KUWANGER_DASH);
                break;
            case 7:
                me->state.all &= ~0xC004;
                me->state.all |= 0x4004;
                me->timer = ((player.x - me->x < 0) ? (-(player.x - me->x)) : (player.x - me->x)) / 12;
                if ((unsigned char)(rand() & 3)) {
                    me->state.b.s13 = 0;
                    me->timer >>= 1;
                    if (me->timer > (short)0)
                        me->timer += rand() % me->timer;
                    else
                        me->timer = 1;
                } else {
                    me->state.b.s13 = 1;
                }
                me->steps = 0;
                sound_play(SND_KUWANGER_DASH);
                break;
            case 8:
                me->state.all &= ~0x8010;
                me->state.b.s4 = 1;
                me->steps = 0;
                break;
            case 9:
                me->state.all &= ~0xC020;
                me->state.all |= 0x4020;
                me->steps = 0;
                break;
            case 10:
                me->state.all &= ~0x8040;
                me->state.b.s6 = 1;
                me->steps = 0;
                break;
            case 5:
                me->state.b.s14 = 0;
                object_face_player(me);
                if (me->timer > (short)15) {
                    random = rand() & 0xFF;
                    if (me->state.b.s12) {
                        if ((!me->state.b.s11) && random < 0xE0)
                            anim_call(boomer_kuwanger_script, me, 0x8001);
                        else
                            me->timer = 0;
                    } else if (((player.y - me->y < 0) ? (-(player.y - me->y)) : (player.y - me->y)) < 48) {
                        if (random < 0x70)
                            anim_call(boomer_kuwanger_script, me, 0x8001);
                        else if (random < 0xC0
                                && ((me->x - player.x < 0) ? (-(me->x - player.x)) : (me->x - player.x)) >= 64)
                            anim_call(boomer_kuwanger_script, me, 0x8004);
                        else if (random < 0xE0)
                            anim_call(boomer_kuwanger_script, me, 0x8003);
                        else
                            me->timer = 0;
                    } else if (random < 0x30)
                        anim_call(boomer_kuwanger_script, me, 0x8001);
                    else if (random < 0xD0)
                        anim_call(boomer_kuwanger_script, me, 0x8004);
                    else if (random < 0xE0)
                        anim_call(boomer_kuwanger_script, me, 0x8003);
                    else
                        me->timer = 0;
                }
                if (me->timer < (short)16) {
                    me->state.b.s14 = 1;
                    if (me->state.b.s12) {
                        if (me->timer < (short)3 || me->timer > (short)5)
                            object_set_frame(me, &stage_frames[boomer_set + 6]);
                        else
                            object_set_frame(me, &stage_frames[boomer_set + 7]);
                    } else if (me->timer < (short)3 || me->timer > (short)5)
                        object_set_frame(me, &stage_frames[boomer_set]);
                    else
                        object_set_frame(me, &stage_frames[boomer_set + 1]);
                    me->timer++;
                }
                break;
            }
        }
        if (me->flags.hurt && me->state.b.s14 && me->count == (short)22) {
            me->state.all &= ~0x807C;
            me->state.b.s3 = 1;
            me->steps = ((rand() & 3) >> 1) + 8;
        }
        probe_dy = -12;
        probe_h = 12;
        push_x = 0;
        push_y = 0;
        if (me->state.b.s0) {
            me->flags.drawn = 1;
            if (me->steps < (short)72) {
                me->x = me->aim_x + dword_13BAEC[me->steps >> 1][0];
                me->y = me->aim_y + dword_13BAEC[me->steps >> 1][1];
                if (me->steps < (short)24)
                    me->facing.all = 0;
                else
                    me->facing.all = 0x80;
                object_set_frame(me, &stage_frames[boomer_set]);
                me->steps++;
            } else {
                me->state.b.s0 = 0;
                me->state.b.s15 = 1;
            }
        } else if (me->state.b.s1) {
            if (me->steps < (short)8)
                object_set_frame(me, &stage_frames[boomer_set]);
            else if (me->steps < (short)16)
                object_set_frame(me, &stage_frames[boomer_set + 1]);
            else if (me->steps < (short)20)
                object_set_frame(me, &stage_frames[boomer_set + 2]);
            else if (me->steps < (short)22)
                object_set_frame(me, &stage_frames[boomer_set + 3]);
            else if (me->steps < (short)26)
                object_set_frame(me, &stage_frames[boomer_set + 4]);
            else
                object_set_frame(me, &stage_frames[boomer_set + 5]);
            me->steps++;
            if (me->steps > (short)63) {
                me->state.all &= ~0x8002;
                me->state.b.s15 = 1;
                me->weapon = 13;
                player.type = XT_PLAY;
            }
            if (me->hits > (short)32 && me->steps > (short)7) {
                me->hits = 1;
                sound_play(SND_ENERGY);
            } else if (me->hits < (short)32) {
                me->hits++;
                sound_play(SND_ENERGY);
            }
        } else if (me->state.b.s3) {
            if (me->state.b.s12)
                object_set_frame(me, &stage_frames[boomer_set + 32]);
            else
                object_set_frame(me, &stage_frames[boomer_set + 31]);
            me->speed_x = 0;
            push_x = (me->facing.b.left) ? (3) : (-3);
            land_hit = layer_render(me, 1, 1);
            me->x += push_x;
            object_set_frame(me, me->frame);
            me->steps--;
            if (me->steps < (short)1 || ((unsigned short)(land_hit & MET_SIDE))) {
                me->state.all &= ~0x8008;
                me->state.b.s15 = 1;
                me->timer = 6;
                if (me->state.b.s13)
                    anim_goto(boomer_kuwanger_script, me, 0x8005);
            }
        } else if (me->state.b.s2) {
            if (me->state.b.s12) {
                if (me->steps < (short)2)
                    object_set_frame(me, &stage_frames[boomer_set + 11]);
                else
                    object_set_frame(me, &stage_frames[boomer_set + 12 + (me->steps - 2 >> 1)]);
            } else if (me->steps < (short)2)
                object_set_frame(me, &stage_frames[boomer_set + 8]);
            else
                object_set_frame(me, &stage_frames[boomer_set + 9 + (me->steps - 2 >> 1)]);
            me->steps++;
            if (me->steps > (short)5)
                me->steps = 2;
            me->speed_x = 0;
            push_x = (me->facing.b.left) ? (-12) : (12);
            land_hit = layer_render(me, 1, 1);
            me->x += push_x;
            object_set_frame(me, me->frame);
            if ((unsigned char)(me->timer & 1)) {
                if (me->facing.b.left)
                    part2->x = me->x + 28;
                else
                    part2->x = me->x - 28;
                part2->y = me->y;
                part2->facing.all = me->facing.all;
                part2->flags.drawn = 1;
                if (me->state.b.s12)
                    object_set_frame(part2, &stage_frames[boomer_set + 16 + (me->steps - 2 >> 1)]);
                else
                    object_set_frame(part2, &stage_frames[boomer_set + 14 + (me->steps - 2 >> 1)]);
            }
            me->timer--;
            if (me->timer < (short)1 || ((unsigned short)(land_hit & MET_SIDE))
                    || 34 > ((player.x - me->x < 0) ? (-(player.x - me->x)) : (player.x - me->x))
                    && (!((unsigned char)(rand() & 3)))) {
                me->state.all &= ~0xA004;
                me->state.b.s15 = 1;
                me->timer = 0;
                if ((!me->state.b.s12) && (!player.flags.hurt)
                        && ((player.x - me->x < 0) ? (-(player.x - me->x)) : (player.x - me->x)) < 34
                        && ((player.y - me->y < 0) ? (-(player.y - me->y)) : (player.y - me->y)) < 34
                        && ((unsigned char)(rand() & 3)))
                    anim_goto(boomer_kuwanger_script, me, 0x8002);
            }
        } else if (me->state.b.s4) {
            if (me->steps < (short)2)
                object_set_frame(me, &stage_frames[boomer_set + 23]);
            else if (me->steps < (short)6)
                object_set_frame(me, &stage_frames[boomer_set + 24]);
            else if (me->steps < (short)10)
                object_set_frame(me, &stage_frames[boomer_set + 25]);
            else if (me->steps < (short)12)
                object_set_frame(me, &stage_frames[boomer_set + 24]);
            else
                object_set_frame(me, &stage_frames[boomer_set + 26]);
            if (player.type != XT_SHOW && me->steps > (short)3 && me->steps < (short)6
                    && ((player.x - me->boxes[4] < 0) ? (-(player.x - me->boxes[4])) : (player.x - me->boxes[4])) < 10 && ((player.y - me->boxes[5] < 0) ? (-(player.y - me->boxes[5])) : (player.y - me->boxes[5])) < 10) {
                player.type = XT_SHOW;
                player.steps = me->steps;
                me->timer = 0;
                sound_play(SND_KUWANGER_THROW);
            }
            if (player.type == XT_SHOW) {
                me->timer++;
                if (me->timer > (short)2)
                    object_set_frame(&player, x_frame_73);
                else
                    object_set_frame(&player, x_frame_72);
                if ((me->steps++) < (short)12) {
                    player.x = me->boxes[4];
                    player.y = me->boxes[5];
                }
            } else {
                me->steps++;
                if (me->steps > (short)19) {
                    me->state.all &= ~0x8010;
                    me->state.b.s15 = 1;
                    me->timer = 0;
                }
            }
        } else if (me->state.b.s5) {
            if (me->steps < (short)2)
                object_set_frame(me, &stage_frames[boomer_set + 27]);
            else if (me->steps < (short)4)
                object_set_frame(me, &stage_frames[boomer_set + 28]);
            else if (me->steps < (short)6)
                object_set_frame(me, &stage_frames[boomer_set + 29]);
            else if (me->steps < (short)8) {
                object_set_frame(me, &stage_frames[boomer_set + 30]);
                me->state.b.s14 = 0;
                if (me->steps == (short)7)
                    sound_play(SND_KUWANGER_STEP);
            } else if (me->steps < (short)22) {
                me->flags.shootable = 0;
                if (!((unsigned char)(me->steps & 1)))
                    FLAGS_LOW(me) ^= 8;
            } else if (me->steps < (short)32) {
                me->flags.drawn = 0;
                if (me->steps == (short)31) {
                    if ((rand() & 0xFF) < 0x60) {
                        low = player.x - 31;
                        if (low < me->range_left + 20)
                            low = me->range_left + 20;
                        high = player.x + 31;
                        if (high > me->range_right - 20)
                            high = me->range_right - 20;
                    } else {
                        low = me->range_left + 20;
                        high = me->range_right - 20;
                    }
                    me->x = rand() % (low - high + 1) + low;
                    object_face_player(me);
                    object_set_frame(me, &stage_frames[boomer_set + 30]);
                    sound_play(SND_KUWANGER_STEP);
                }
            } else if (me->steps < (short)46) {
                if (!((unsigned char)(me->steps & 1)))
                    FLAGS_LOW(me) ^= 8;
            } else if (me->steps < (short)48) {
                FLAGS_LOW(me) |= F_SHOOTABLE | F_DRAWN;
                me->state.b.s14 = 1;
            } else if (me->steps < (short)50)
                object_set_frame(me, &stage_frames[boomer_set + 29]);
            else if (me->steps < (short)52)
                object_set_frame(me, &stage_frames[boomer_set + 28]);
            else if (me->steps < (short)54) {
                object_set_frame(me, &stage_frames[boomer_set + 27]);
            } else {
                me->state.all &= ~0x8020;
                me->state.b.s15 = 1;
                me->timer = 0;
                if ((!me->state.b.s12) && (!player.flags.hurt)
                        && ((player.x - me->x < 0) ? (-(player.x - me->x)) : (player.x - me->x)) < 34
                        && ((player.y - me->y < 0) ? (-(player.y - me->y)) : (player.y - me->y)) < 34
                        && ((unsigned char)(rand() & 3)))
                    anim_goto(boomer_kuwanger_script, me, 0x8002);
            }
            me->steps++;
        } else if (me->state.b.s6) {
            if (me->steps < (short)2)
                object_set_frame(me, &stage_frames[boomer_set + 18]);
            else if (me->steps < (short)4)
                object_set_frame(me, &stage_frames[boomer_set + 19]);
            else if (me->steps < (short)6)
                object_set_frame(me, &stage_frames[boomer_set + 20]);
            else if (me->steps < (short)8) {
                object_set_frame(me, &stage_frames[boomer_set + 21]);
                if (me->steps == (short)6) {
                    *((unsigned char *)(((char *)(&me->state)) + 1)) |= 0x50;
                    part1->flags.drawn = 1;
                    part1->x = me->boxes[4];
                    part1->y = me->boxes[5];
                    part1->facing.all = me->facing.all;
                    part1->timer = 2;
                    part1->anim_step = 0;
                    object_aim_at(part1, player.x, player.y, 8);
                }
            } else if (me->steps < (short)10) {
                object_set_frame(me, &stage_frames[boomer_set + 20]);
            } else {
                me->state.all &= ~0x8040;
                me->state.b.s15 = 1;
                me->timer = 0;
            }
            me->steps++;
        }
        if (me->state.b.s12) {
            anim_run(boomer_kuwanger_script2, part1);
            switch (anim_cmd) {
            case 1:
                part1->x += part1->aim_x;
                part1->y += part1->aim_y;
                object_step(part1);
                part1->steps--;
                if (part1->steps < (short)1) {
                    part1->count = object_aim_dir(part1, part1->x + part1->aim_x,
                            part1->y + part1->aim_y) - 1;
                    part1->anim_step++;
                }
                break;
            case 2:
                dir = object_aim_dir(part1, me->boxes[6], me->boxes[7]) + 7 - part1->count & 0xF;
                if (dir < 8)
                    part1->count = (unsigned short)(part1->count - 1 & 0xF);
                else if (dir > 8) {
                    part1->count = (unsigned short)(part1->count + 1 & 0xF);
                } else {
                    object_aim_at(part1, me->boxes[6], me->boxes[7], 8);
                    me->state.b.s11 = 1;
                    if (me->state.b.s2) {
                        me->state.all &= ~0x8004;
                        me->state.b.s15 = 1;
                        me->timer = 0;
                        anim_goto(boomer_kuwanger_script, me, 0x8000);
                    }
                    part1->anim_step++;
                }
                if (!me->state.b.s11) {
                    part1->x += aim_directions[part1->count][0] * 3;
                    part1->y += aim_directions[part1->count][1] * 3;
                }
                if (((part1->x - me->x < 0) ? (-(part1->x - me->x)) : (part1->x - me->x)) < 28
                        && ((part1->y - me->y < 0) ? (-(part1->y - me->y)) : (part1->y - me->y)) < 28) {
                    *((unsigned char *)(((char *)(&me->state)) + 1)) &= ~0x18;
                    part1->flags.drawn = 0;
                }
                break;
            case 4:
                part1->x += part1->aim_x;
                part1->y += part1->aim_y;
                object_step(part1);
                part1->steps--;
                if (part1->steps < (short)1) {
                    *((unsigned char *)(((char *)(&me->state)) + 1)) &= ~0x18;
                    part1->flags.drawn = 0;
                }
                break;
            }
            object_set_frame(part1, &stage_frames[boomer_set + 33 + (part1->timer >> 1)]);
            part1->timer++;
            if (part1->timer > (short)15)
                part1->timer = 0;
            if (!((unsigned char)(part1->timer & 7)))
                sound_play(SND_BOOMERANG);
            object_hurt_player(part1);
        }
        if (player.type == XT_SHOW && ((!me->state.b.s4) || me->steps >= (short)12)) {
            push_y = -12;
            push_x = 0;
            land_hit = layer_render(&player, 1, 0);
            player.y += push_y;
            object_set_frame(&player, x_frame_73);
            if ((unsigned short)(land_hit & 0x20)) {
                player.flags.hurt = 1;
                if (upgrades.body)
                    player.hits -= 2;
                else
                    player.hits -= 4;
                player.type = XT_PLAY;
            }
        }
        if (me->hits <= (short)32)
            meter_draw(0x12C, 56, me->hits, 32, boss_bar_frame);
        object_flash(me);
        if (!((unsigned char)(me->state.all & 0x30)))
            object_hurt_player(me);
    } else if (!me->flags.spent) {
        me->wreck_time = 0;
        me->flags.spent = 1;
        FLAGS(part1) = 0;
        FLAGS(part2) = 0;
        player.type = XT_SCENE;
        player.anim_step = 0;
        x_posed = 0;
        scratch = obj->type;
        palette_set_band(-1, type_bands[scratch].count, 1);
        palette_set_band(-1, type_bands[scratch].count + 1, 1);
        music_set_volume(0, 0x3E8);
    } else if (me->wreck_time < 96) {
        spawner.x = me->x + ((rand() & 0x7F) - 64);
        spawner.y = me->y + ((rand() & 0x3F) - 32);
        object_spawn(&spawner, OBJ_EXPLOSION);
        if (me->wreck_time < 32)
            light_next = (31 - me->wreck_time >> 1) + 16;
        else if (me->wreck_time == 48)
            me->flags.drawn = 0;
        else if (me->wreck_time >= 64)
            light_next = (me->wreck_time - 64 >> 1) + 16;
        me->wreck_time++;
    } else {
        light_next = 15;
        for (j = 0; j < type_slots[obj->type]; j++) {
            FLAGS(&obj[j]) = 0;
            obj[j].state.all = 0;
        }
        if (stage > 8) {
            *((int *)(stage_scroll + 28)) = room_right;
            camera_free = 1;
            camera_free_y = 1;
            part3->flags.spent = 1;
            sprites_loaded = ((int (*)()) stage_load_boss[stage])();
            player.type = XT_PLAY;
            player.anim_step = 0;
            music_play(0, 0);
        } else {
            stages_done |= DONE(STAGE_BOOMER_KUWANGER);
            player.type = XT_WIN;
            player.anim_step = 0;
        }
    }
}
