/* Spark mandrill: boss of stage 7. */
#include "enemy.h"

extern struct { unsigned short first, count; } type_bands[]; /* per type: palette_set_band's arguments */
extern int type_slots[];                /* objects in a group, by type */
extern unsigned char stages_done;       /* a bit per stage beaten (0: the intro) */
extern int stage_scroll;                /* -> the stage's scroll: +0x18 its left, +0x1C its right */
extern unsigned short camera_free;      /* (word) 0 while a fight holds the camera */
extern int stage_load_boss[];           /* 13 routines */
extern unsigned short x_posed;          /* X has his talking pose, set once a scene */
extern unsigned short anim_cmd;         /* anim_run's command: 0x8000 more; then part, frame, dx */
extern int probe_w;                     /* layer_render's probe: w, then dx at 29F230, h 29F25C, dy 29F234 */
extern int shake;                       /* the screen shakes this many frames */
extern unsigned short camera_sliding;   /* (word) set while it slides there */
extern int probe_dy, probe_h, spark_set, scratch, light_next, room_right, sprites_loaded;
extern unsigned short camera_free_y, land_hit;
extern char spark_mandrill_script[], boss_bar_frame[], x_frame_75[];
extern void palette_set_band(int band, int count, short set);
extern unsigned short layer_render(struct object *obj, int layer, short flags);
extern void anim_goto(struct anim_step *script, struct object *obj, unsigned short label);
extern void music_play(int song, int loops), music_stop(void), music_set_volume(int volume, int ms);
extern void music_set_volume(int volume, int ms);
extern void anim_run(struct anim_step *script, struct object *obj);
extern void anim_call(struct anim_step *script, struct object *obj, unsigned short label);
extern void meter_draw(int x, int y, int units, int max, struct frame *icon);
extern void object_flash(struct object *obj);
extern short object_hurt_player(struct object *obj);
extern void object_reset(struct object *obj, struct object *spot, int type, struct frame *frame, int hits);

/* boss of stage 7 */
void enemy_71_spark_mandrill(struct object *obj)
{
    struct object *me;
    struct object *part1;
    struct object *part2;
    struct object *part3;
    long room;
    long gap;
    long n;
    long i;
    long x;

    me = obj;
    part1 = &obj[1];
    part2 = &obj[2];
    part3 = &obj[3];
    probe_dy = -32;
    probe_h = 32;
    if (!me->flags.on_screen) {
        if (player.x >= obj->range_left && player.x <= obj->range_right && player.y >= obj->check_top
                && player.y <= obj->check_bottom && (!camera_sliding)) {
            if ((!((unsigned char)(stages_done & DONE(STAGE_SPARK_MANDRILL)))) || stage > 8) {
                scratch = obj->type;
                palette_set_band(type_bands[scratch].first, type_bands[scratch].count, 3);
                palette_set_band(type_bands[scratch].first + 2, type_bands[scratch].count + 2, 3);
                object_reset(me, obj, 0x71, &stage_frames[spark_set], 33);
                me->flags.on_screen = 1;
                me->state.all = 0;
                me->state.b.s15 = 1;
                me->weapon = 10;
                me->damage = 6;
                part1->damage = 4;
                part2->damage = 4;
                camera_free = 0;
                camera_free_y = 0;
            } else if (player.type == XT_PLAY) {
                FLAGS(me) = 0;
                player.type = XT_BEAM_OUT;
                player.anim_step = 0;
                return;
            }
        }
    } else if (me->hits > (short)0) {
        if (me->state.b.s15) {
            anim_run(spark_mandrill_script, obj);
            switch (anim_cmd) {
            case 6:
                me->state.b.s14 = 1;
                break;
            case 7:
                me->state.b.s14 = 0;
                break;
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
            case 8:
                me->state.all &= ~0xC004;
                me->state.all |= 0x4004;
                me->speed_y = -15;
                me->steps = 0;
                break;
            case 9:
                me->state.all &= ~0x8008;
                me->state.b.s3 = 1;
                me->steps = 0;
                break;
            case 10:
                me->state.all &= ~0x8010;
                me->state.b.s4 = 1;
                me->aim_x = 0;
                me->speed_y = 0;
                object_set_frame(me, &stage_frames[spark_set + 1]);
                break;
            case 11:
                me->state.all &= ~0xC010;
                me->state.all |= 0x4010;
                me->aim_x = (player.x - me->x) / 27;
                me->speed_y = -14;
                object_set_frame(me, &stage_frames[spark_set + 6]);
                break;
            case 12:
                me->state.all &= ~0xC020;
                me->state.b.s5 = 1;
                me->steps = 0;
                break;
            case 13:
                me->state.all &= ~0x8040;
                me->state.b.s6 = 1;
                object_set_frame(me, &stage_frames[spark_set + 11]);
                break;
            case 14:
                me->state.all &= ~0xC080;
                me->state.b.s7 = 1;
                me->steps = 0;
                break;
            case 15:
                *((unsigned char *)(((char *)(&me->state)) + 1)) &= ~0x81;
                me->state.b.s8 = 1;
                me->steps = 0;
                break;
            case 5:
                me->state.b.s14 = 1;
                if (player.x > me->x) {
                    me->facing.all = 0;
                    room = obj->range_right - me->x;
                } else {
                    me->facing.all = 0x80;
                    room = me->x - obj->range_left;
                }
                x = player.x - me->x;
                gap = (x < 0) ? (-x) : (x);
                object_set_frame(me, me->frame);
                scratch = rand() & 0xFF;
                if (scratch < 0x40 && room < 40 && (!player.flags.hurt))
                    anim_call(spark_mandrill_script, obj, 0x8003);
                else if (scratch < 0x60)
                    anim_call(spark_mandrill_script, obj, 0x8002);
                else if (scratch < 0x80 && gap > 80)
                    anim_call(spark_mandrill_script, obj, 0x8004);
                else if (scratch < 0xA0 && gap < 40)
                    anim_call(spark_mandrill_script, obj, 0x8003);
                else if (scratch < 0xC0 && room > 48 && (!part1->flags.on_screen)
                        && (!part2->flags.on_screen))
                    anim_call(spark_mandrill_script, obj, 0x8005);
                else if (scratch < 0xF0 && room > 48)
                    anim_call(spark_mandrill_script, obj, 0x8001);
                else
                    obj->anim_step++;
                break;
            }
        }
        if (me->flags.hurt && weapon == SHOTGUN_ICE && me->state.b.s14 && (!me->state.b.s10)
                && me->count == (short)23) {
            if ((unsigned char)(me->state.all & 0xC))
                object_set_frame(me, &stage_frames[spark_set + 1]);
            else
                object_set_frame(me, &stage_frames[spark_set + 2]);
            me->state.all = 0;
            me->state.b.s10 = 1;
            me->speed_x = 0;
            me->speed_y = 0;
            me->steps = 0;
            scratch = obj->type;
            palette_set_band(type_bands[scratch].first + 1, type_bands[scratch].count, 3);
        }
        probe_w = 16;
        push_x = 0;
        push_y = 0;
        if (me->state.b.s0) {
            me->steps++;
            if (me->steps < (short)16)
                light_next = 15 - me->steps;
            else if (me->steps < (short)48) {
                if ((unsigned char)(me->steps & 2))
                    me->flags.drawn = 0;
                else
                    me->flags.drawn = 1;
            } else if (me->steps < (short)64) {
                light_next = me->steps - 48;
                FLAGS_LOW(me) |= F_SHOOTABLE | F_DRAWN;
                object_set_frame(me, &stage_frames[spark_set + 1]);
            } else {
                light_next = 15;
                me->speed_x = 0;
                land_hit = layer_render(me, 1, 3);
                me->x += push_x;
                me->y += push_y;
                object_set_frame(me, &stage_frames[spark_set + 1]);
                if ((unsigned short)(land_hit & MET_FLOOR)) {
                    me->state.b.s0 = 0;
                    me->state.b.s15 = 1;
                    sound_play(SND_BOSS_LANDS);
                    shake = 8;
                }
            }
        } else if (me->state.b.s1) {
            if (me->steps < (short)4)
                object_set_frame(me, &stage_frames[spark_set + 2]);
            else if (me->steps < (short)6)
                object_set_frame(me, &stage_frames[spark_set + 3]);
            else if (me->steps < (short)8)
                object_set_frame(me, &stage_frames[spark_set + 4]);
            else if (me->steps < (short)10)
                object_set_frame(me, &stage_frames[spark_set + 3]);
            else if (me->steps < (short)14)
                object_set_frame(me, &stage_frames[spark_set + 2]);
            else if (me->steps < (short)16)
                object_set_frame(me, &stage_frames[spark_set + 7]);
            else if (me->steps < (short)20)
                object_set_frame(me, &stage_frames[spark_set + 8]);
            else if (me->steps < (short)22)
                object_set_frame(me, &stage_frames[spark_set + 7]);
            else if (me->steps < (short)24)
                object_set_frame(me, &stage_frames[spark_set + 2]);
            else if (me->steps < (short)26)
                object_set_frame(me, &stage_frames[spark_set + 7]);
            else if (me->steps < (short)30)
                object_set_frame(me, &stage_frames[spark_set + 8]);
            else if (me->steps < (short)32)
                object_set_frame(me, &stage_frames[spark_set + 7]);
            else if (me->steps < (short)34)
                object_set_frame(me, &stage_frames[spark_set + 2]);
            else
                object_set_frame(me, &stage_frames[spark_set + 5]);
            me->steps++;
            if (me->steps > (short)63) {
                me->state.b.s15 = 1;
                me->state.b.s1 = 0;
            }
            if (me->hits > (short)32) {
                me->hits = 1;
                sound_play(SND_ENERGY);
            } else if (me->hits < (short)32) {
                me->hits++;
                sound_play(SND_ENERGY);
            }
        } else if (me->state.b.s10) {
            me->count = 2;
            me->speed_x = 0;
            land_hit = layer_render(me, 1, 1);
            me->y += push_y;
            me->steps++;
            if (me->steps < (short)48) {
                if ((unsigned short)(land_hit & MET_FLOOR)) {
                    object_set_frame(me, &stage_frames[spark_set + 2]);
                    if (push_y > 0) {
                        sound_play(SND_BOSS_LANDS);
                        shake = 8;
                    }
                } else {
                    object_set_frame(me, me->frame);
                }
            } else if (me->steps < (short)64) {
                if (me->steps == (short)48) {
                    scratch = obj->type;
                    palette_set_band(type_bands[scratch].first, type_bands[scratch].count, 3);
                    for (n = 0; n < 6; n++) {
                        spawner.x = (rand() & 0xF) + me->x - 8;
                        spawner.y = (rand() & 0xF) + me->y - 8;
                        spawner.aim_x = (rand() & 0xF) - 8;
                        spawner.aim_y = (rand() & 3) - 3;
                        spawner.frame = &stage_frames[spark_set + 20 + (rand() & 1)];
                        object_spawn(&spawner, OBJ_DEBRIS_FALLING);
                    }
                    sound_play(SND_MANDRILL_SPARK);
                }
                object_set_frame(me, &stage_frames[spark_set + 5]);
            } else {
                *((unsigned char *)(((char *)(&me->state)) + 1)) &= ~0xC4;
                *((unsigned char *)(((char *)(&me->state)) + 1)) |= 0xC0;
                anim_goto(spark_mandrill_script, obj, 0x8007);
                me->count = 1;
            }
        } else if (me->state.b.s2) {
            if (me->steps < (short)2) {
                object_set_frame(me, &stage_frames[spark_set + 5]);
                me->steps++;
            } else {
                me->speed_x = 0;
                land_hit = layer_render(me, 1, 1);
                me->y += push_y;
                if ((unsigned short)(land_hit & 0x20)) {
                    me->state.b.s15 = 1;
                    me->state.b.s2 = 0;
                    me->steps = 0;
                    object_set_frame(me, &stage_frames[spark_set + 1]);
                    shake = 8;
                } else {
                    object_set_frame(me, &stage_frames[spark_set + 6]);
                }
            }
        } else if (me->state.b.s3) {
            me->steps++;
            if (me->steps < (short)4)
                object_set_frame(me, &stage_frames[spark_set + 1]);
            else if (me->steps < (short)8)
                object_set_frame(me, &stage_frames[spark_set + 16]);
            else if (me->steps < (short)12) {
                object_set_frame(me, &stage_frames[spark_set + 15]);
            } else {
                if (me->steps < (short)16)
                    object_set_frame(me, &stage_frames[spark_set + 14]);
                else if (me->steps < (short)20)
                    object_set_frame(me, &stage_frames[spark_set + 15]);
                else if (me->steps < (short)24)
                    object_set_frame(me, &stage_frames[spark_set + 16]);
                else if (me->steps < (short)28) {
                    object_set_frame(me, &stage_frames[spark_set + 17]);
                } else {
                    me->x += (me->facing.b.left) ? (-48) : (48);
                    object_set_frame(me, &stage_frames[spark_set + 14]);
                    me->steps = 12;
                }
                object_set_frame(me, me->frame);
                if (me->facing.b.left && (me->left < player.x || obj->range_left + 32 >= me->x)
                        || (!me->facing.b.left) && (me->right > player.x || obj->range_right - 32 <= me->x)) {
                    me->state.b.s15 = 1;
                    me->state.b.s3 = 0;
                    if (obj->range_left + 32 > me->x)
                        me->x = obj->range_left + 32;
                    if (obj->range_right - 32 < me->x)
                        me->x = obj->range_right - 32;
                    object_set_frame(me, &stage_frames[spark_set + 1]);
                }
            }
        } else if (me->state.b.s4) {
            push_x = me->aim_x;
            me->speed_x = 0;
            land_hit = layer_render(me, 1, 1);
            me->x += push_x;
            me->y += push_y;
            object_set_frame(me, me->frame);
            if ((unsigned short)(land_hit & MET_FLOOR)) {
                me->state.b.s15 = 1;
                me->state.b.s4 = 0;
                me->steps = 0;
                sound_play(SND_BOSS_LANDS);
                shake = 8;
            }
        } else if (me->state.b.s5) {
            me->steps++;
            if (me->steps < (short)3)
                object_set_frame(me, &stage_frames[spark_set + 7]);
            else if (me->steps == (short)3) {
                object_set_frame(me, &stage_frames[spark_set + 8]);
                if (me->facing.b.left && me->left < obj->range_left || (!me->facing.b.left)
                        && me->right > obj->range_right) {
                    me->state.b.s11 = 1;
                    shake = 24;
                    sound_play(SND_MANDRILL_PUNCH);
                }
            } else if (me->steps < (short)6)
                object_set_frame(me, &stage_frames[spark_set + 8]);
            else if (me->steps < (short)8) {
                object_set_frame(me, &stage_frames[spark_set + 7]);
            } else {
                me->state.b.s15 = 1;
                me->state.b.s5 = 0;
                me->steps = 0;
                object_set_frame(me, &stage_frames[spark_set + 2]);
            }
        } else if (me->state.b.s6) {
            push_x = (me->facing.b.left) ? (-12) : (12);
            me->speed_x = 0;
            land_hit = layer_render(me, 1, 1);
            me->x += push_x;
            object_set_frame(me, &stage_frames[spark_set + 11]);
            if ((unsigned short)(land_hit & MET_SIDE)) {
                me->state.all &= ~0x8840;
                *((unsigned char *)(((char *)(&me->state)) + 1)) |= 0x88;
                me->steps = 0;
                shake = 16;
                object_set_frame(me, &stage_frames[spark_set + 2]);
                sound_play(SND_MANDRILL_PUNCH);
            }
        } else if (me->state.b.s7) {
            me->steps++;
            if (me->steps < (short)4)
                object_set_frame(me, &stage_frames[spark_set + 9]);
            else if (me->steps < (short)12) {
                object_set_frame(me, &stage_frames[spark_set + 10]);
                if (me->steps == (short)4) {
                    FLAGS_LOW(part1) |= F_DRAWN | F_ON_SCREEN;
                    part1->x = me->boxes[4];
                    part1->y = me->boxes[5];
                    part1->aim_x = -10;
                    part1->aim_y = 0;
                    part1->steps = 0;
                    FLAGS_LOW(part2) |= F_DRAWN | F_ON_SCREEN;
                    part2->x = me->boxes[4];
                    part2->y = me->boxes[5];
                    part2->aim_x = 10;
                    part2->aim_y = 0;
                    part2->steps = 0;
                    sound_play(SND_FLOOR_SHOT);
                    shake = 4;
                }
            } else {
                me->state.b.s15 = 1;
                me->state.b.s7 = 0;
                me->steps = 0;
            }
        } else if (me->state.b.s8) {
            if (me->steps < (short)2)
                object_set_frame(me, &stage_frames[spark_set + 2]);
            else if (me->steps < (short)4)
                object_set_frame(me, &stage_frames[spark_set + 3]);
            else if (me->steps < (short)6)
                object_set_frame(me, &stage_frames[spark_set + 4]);
            else if (me->steps < (short)8) {
                object_set_frame(me, &stage_frames[spark_set + 3]);
            } else {
                me->state.b.s15 = 1;
                me->state.b.s8 = 0;
                object_set_frame(me, &stage_frames[spark_set + 2]);
            }
            me->steps++;
        }
        if (me->hits <= (short)32)
            meter_draw(0x12C, 56, me->hits, 32, boss_bar_frame);
        if (!me->state.b.s10)
            object_flash(me);
        object_hurt_player(me);
    } else if (!me->flags.spent) {
        me->wreck_time = 0;
        me->flags.spent = 1;
        me->steps = 0;
        FLAGS(part1) = 0;
        FLAGS(part2) = 0;
        player.type = XT_SCENE;
        player.anim_step = 0;
        x_posed = 0;
        music_set_volume(0, 0x3E8);
    } else if (me->steps < (short)16) {
        if (me->steps < (short)2)
            object_set_frame(me, &stage_frames[spark_set + 12]);
        else
            object_set_frame(me, &stage_frames[spark_set + 13]);
        me->steps++;
        if (me->steps >= (short)16) {
            scratch = obj->type;
            palette_set_band(-1, type_bands[scratch].count, 3);
            palette_set_band(-1, type_bands[scratch].count + 2, 3);
        }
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
        for (i = 0; i < type_slots[obj->type]; i++) {
            FLAGS(&obj[i]) = 0;
            obj[i].state.all = 0;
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
            stages_done |= DONE(STAGE_SPARK_MANDRILL);
            player.type = XT_WIN;
            player.anim_step = 0;
        }
    }
    if (me->state.b.s11) {
        if ((!me->state.b.s12) && (!shake))
            me->state.b.s11 = 0;
        else if (me->state.b.s12 && player.flags.hurt) {
            *((unsigned char *)(((char *)(&me->state)) + 1)) &= ~0x38;
            player.type = XT_PLAY;
            player.frame = x_frames;
            player.speed_x = 0;
            player.speed_y = 0;
            x_posed = 0;
        } else if (player.type != XT_SCENE && (!player.flags.hurt) && shake
                && ((!((unsigned short)(player.status.all & X_OFF_GROUND)))
                || ((unsigned short)(player.status.all & X_SLIDING)))) {
            me->state.b.s12 = 1;
            me->state.b.s13 = 0;
            player.type = XT_SCENE;
            player.speed_x = 0;
            player.speed_y = -6;
            player.y -= 12;
            object_set_frame(&player, x_frame_75);
            x_posed = 1;
        } else if (me->state.b.s12) {
            push_y = player.speed_y;
            push_x = 0;
            land_hit = layer_render(&player, 1, 0);
            if ((unsigned short)(land_hit & MET_FLOOR)) {
                if (!me->state.b.s13) {
                    player.speed_y = -4;
                    me->state.b.s13 = 1;
                } else {
                    *((unsigned char *)(((char *)(&me->state)) + 1)) &= ~0x38;
                    player.type = XT_PLAY;
                    player.frame = x_frames;
                    player.speed_x = 0;
                    player.speed_y = 0;
                    x_posed = 0;
                }
            }
        }
        object_set_frame(&player, player.frame);
    }
    if (part1->flags.on_screen) {
        part1->x += part1->aim_x;
        part1->y += part1->aim_y;
        if (part1->aim_x < 0 && obj->range_left + 8 >= part1->x) {
            part1->x = obj->range_left + 8;
            part1->aim_x = 0;
            part1->aim_y = -10;
        } else if ((!part1->aim_x) && part1->y <= obj->check_top) {
            part1->y = obj->check_top;
            part1->aim_x = 10;
            part1->aim_y = 0;
        } else if (part1->aim_x > 0 && part1->x >= obj->range_right)
            FLAGS(part1) = 0;
        part1->steps++;
        object_set_frame(part1, &stage_frames[spark_set + 18 + (part1->steps >> 1 & 1)]);
        object_hurt_player(part1);
    }
    if (part2->flags.on_screen) {
        part2->x += part2->aim_x;
        part2->y += part2->aim_y;
        if (part2->aim_x > 0 && obj->range_right - 8 <= part2->x) {
            part2->x = obj->range_right - 8;
            part2->aim_x = 0;
            part2->aim_y = -10;
        } else if ((!part2->aim_x) && part2->y <= obj->check_top) {
            part2->y = obj->check_top;
            part2->aim_x = -10;
            part2->aim_y = 0;
        } else if (part2->aim_x < 0 && part2->x <= obj->range_left)
            FLAGS(part2) = 0;
        part2->steps++;
        object_set_frame(part2, &stage_frames[spark_set + 18 + (part2->steps >> 1 & 1)]);
        object_hurt_player(part2);
    }
}
