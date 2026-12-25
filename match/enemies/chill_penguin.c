/* Chill penguin. */
#include "enemy.h"

extern unsigned short anim_cmd;         /* anim_run's command: 0x8000 more; then part, frame, dx */
extern unsigned short x_posed;          /* X has his talking pose, set once a scene */
extern int penguin_wind;                /* Chill Penguin's blizzard: how hard it pushes X */
extern struct { unsigned short first, count; } type_bands[]; /* per type: palette_set_band's arguments */
extern int type_slots[];                /* objects in a group, by type */
extern int stage_scroll;                /* -> the stage's scroll: +0x18 its left, +0x1C its right */
extern unsigned short camera_free;      /* (word) 0 while a fight holds the camera */
extern int stage_load_boss[];           /* 13 routines */
extern unsigned char stages_done;       /* a bit per stage beaten (0: the intro) */
extern unsigned short camera_sliding;   /* (word) set while it slides there */
extern int drip_set, probe_dy, probe_h, scratch, camera_x, penguin_wind_time, penguin_wind_way,
        ice_set, light_next, room_right, sprites_loaded, vent_frames[];
extern char chill_penguin_script[], boss_bar_frame[];
extern unsigned short land_hit, camera_free_y;
extern void anim_run(struct anim_step *script, struct object *obj);
extern void anim_call(struct anim_step *script, struct object *obj, unsigned short label);
extern int block_picture_copy(unsigned short tile, int at, int layer);
extern void map_copy_area(int x, int y, int w, int h, int to_x, int to_y, int layer);
extern void music_play(int song, int loops), music_stop(void), music_set_volume(int volume, int ms);
extern short layer_render(struct object *obj, int layer, short flags);
extern void anim_goto(struct anim_step *script, struct object *obj, unsigned short label);
extern short hitbox_collide(struct object *a, struct object *b);
extern void meter_draw(int x, int y, int units, int max, struct frame *icon);
extern void object_flash(struct object *obj);
extern short object_hurt_player(struct object *obj);
extern void palette_set_band(int band, int count, int set);
extern void music_set_volume(int volume, int ms);
extern void object_reset(struct object *obj, struct object *spot, int type, struct frame *frame, int hits);

/* the capsule's four parts */
void capsule_draw(struct object *obj)
{
    struct object *part3;
    struct object *part2;
    struct object *part1;
    struct object *me;

    me = obj;
    part1 = &me[1];
    part2 = &me[2];
    part3 = &me[3];
    object_set_frame(me, &stage_frames[drip_set + 17]);
    part1->speed_x = me->speed_x;
    part1->speed_y = me->speed_y;
    part1->x = me->boxes[4];
    part1->y = me->boxes[5];
    object_set_frame(part1, &stage_frames[drip_set + 18]);
    part2->x = me->boxes[4];
    part2->y = me->boxes[5];
    object_set_frame(part2, &stage_frames[drip_set + 23 + (vent_frames[part2->timer >> 2])]);
    part2->timer++;
    if (part2->timer > (short)15)
        part2->timer = 0;
    part3->speed_x = me->speed_x;
    part3->speed_y = me->speed_y;
    part3->x = me->boxes[6];
    part3->y = me->boxes[7];
    object_set_frame(part3, part3->frame);
}

void enemy_46_chill_penguin(struct object *obj)
{
    int p9;
    struct object *base;
    struct object *me;
    struct object *at[2];
    long p;
    struct object *part4;

    base = obj;
    me = &obj[1];
    part4 = &obj[4];
    at[0] = &obj[2];
    at[1] = &obj[3];
    probe_dy = -20;
    probe_h = 20;
    if (!me->flags.on_screen) {
        if (player.x >= obj->range_left && player.x <= obj->range_right && player.y >= obj->check_top
                && player.y <= obj->check_bottom && (!camera_sliding)) {
            if ((!((unsigned char)(stages_done & DONE(STAGE_CHILL_PENGUIN)))) || stage > 8) {
                scratch = obj->type;
                palette_set_band(type_bands[scratch].first, type_bands[scratch].count, 3);
                palette_set_band(type_bands[scratch].first + 1, type_bands[scratch].count + 1, 3);
                object_reset(me, obj, 70, &stage_frames[ice_set + 9], 33);
                object_reset(base, obj, 70, &stage_frames[ice_set + 29], 0);
                base->x = obj->range_left + 0x90;
                base->y = obj->check_top + 8;
                base->facing.all = 0;
                object_set_frame(base, &stage_frames[ice_set + 29]);
                base->flags.drawn = 1;
                FLAGS_LOW(me) |= F_SHOOTABLE | F_DRAWN | F_ON_SCREEN;
                me->state.all = 0;
                me->state.b.s15 = 1;
                me->weapon = 9;
                me->damage = 6;
                camera_free = 0;
                camera_free_y = 0;
            } else if (player.type == XT_PLAY) {
                FLAGS(base) = 0;
                player.type = XT_BEAM_OUT;
                player.anim_step = 0;
            }
        }
    } else if (me->hits > (short)0) {
        if (me->state.b.s15) {
            anim_run(chill_penguin_script, obj);
            switch (anim_cmd) {
            case 15:
                me->state.b.s10 = 1;
                me->state.b.s13 = 0;
                break;
            case 16:
                me->state.b.s10 = 0;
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
            case 7:
                me->state.b.s13 = 1;
                spawner.x = me->boxes[4];
                spawner.y = me->boxes[5];
                spawner.facing.all = me->facing.all;
                if ((unsigned char)(rand() & 1))
                    object_spawn(&spawner, OBJ_PENGUIN_ICE_BOUNCING);
                else
                    object_spawn(&spawner, OBJ_PENGUIN_ICE_FLYING);
                if (player.x > me->x)
                    me->facing.all = 0;
                else
                    me->facing.all = 0x80;
                break;
            case 6:
                me->state.b.s15 = 0;
                me->state.b.s2 = 1;
                me->steps = 16;
                me->aim_x = 14;
                sound_play(SND_ARMOR_DASH);
                break;
            case 8:
                me->state.b.s15 = 0;
                me->state.b.s3 = 1;
                me->aim_x = (player.x - me->x) / 33;
                me->aim_y = -16;
                break;
            case 11:
                me->state.all &= ~0x8010;
                me->state.b.s4 = 1;
                break;
            case 12:
                me->state.all &= ~0x8020;
                me->state.b.s5 = 1;
                break;
            case 13:
                me->state.all &= ~0x8040;
                me->state.b.s6 = 1;
                me->steps = 0;
                me->timer = 0;
                sound_play(SND_PENGUIN_JUMP);
                break;
            case 9:
                me->state.all &= ~0x8008;
                me->state.b.s3 = 1;
                me->aim_x = (camera_x + 0xA0 - me->x) / 16;
                me->aim_y = -16;
                if (camera_x + 0xA0 < me->x)
                    me->facing.all = 0x80;
                else
                    me->facing.all = 0;
                object_set_frame(me, me->frame);
                break;
            case 10:
                me->state.all &= ~0x8080;
                me->state.b.s7 = 1;
                break;
            case 14:
                me->state.b.s8 = 1;
                penguin_wind_time = 60;
                penguin_wind_way = (me->facing.b.left) ? (-1) : (1);
                penguin_wind = 0;
                if (stage < 9) {
                    block_picture_copy(0, 0x29F, 1);
                    map_copy_area(camera_x, camera_y + 0xD0, 20, 13, camera_x, camera_y, 2);
                } else {
                    block_picture_copy(0, 0x245, 1);
                    map_copy_area(camera_x, camera_y + 0x100, 20, 13, camera_x, camera_y, 2);
                }
                sound_play(SND_PENGUIN_WIND);
                break;
            case 5:
                me->state.b.s10 = 1;
                me->weapon = 9;
                if (player.x > me->x)
                    me->facing.all = 0;
                else
                    me->facing.all = 0x80;
                object_set_frame(me, me->frame);
                scratch = rand() & 0xFF;
                if ((!((unsigned char)(scratch & 3))) && (!me->state.b.s8) && (!at[0]->flags.in_use)
                        && (!at[1]->flags.in_use)
                        && ((camera_x + 0xA0 - me->x < 0) ? (-(camera_x + 0xA0 - me->x)) : (camera_x + 0xA0 - me->x)) < 32) {
                    me->state.b.s10 = 0;
                    anim_call(chill_penguin_script, obj, 0x8005);
                } else if (scratch < 48)
                    anim_call(chill_penguin_script, obj, 0x8001);
                else if (scratch < 80) {
                    me->state.b.s10 = 0;
                    me->weapon = 0;
                    anim_call(chill_penguin_script, obj, 0x8002);
                } else if (scratch < 96) {
                    me->state.b.s10 = 0;
                    anim_call(chill_penguin_script, obj, 0x8003);
                } else if (scratch < 0x90 && (!me->state.b.s8)) {
                    me->state.b.s10 = 0;
                    anim_call(chill_penguin_script, obj, 0x8006);
                } else {
                    anim_call(chill_penguin_script, obj, 0x8007);
                }
                break;
            }
        }
        if (me->flags.hurt && (!me->state.b.s9) && me->count == (short)23) {
            if (me->state.b.s10) {
                *((unsigned char *)(((char *)(&me->state)) + 1)) &= ~0x82;
                me->state.b.s9 = 1;
                me->speed_x = (me->facing.b.left) ? (4) : (-4);
                if (me->speed_y < (-4) || (!me->speed_y))
                    me->speed_y = -4;
                if (weapon == FIRE_WAVE) {
                    me->state.b.s14 = 1;
                    sound_play(SND_PENGUIN_BURNS);
                }
            } else if (me->state.b.s13) {
                me->state.b.s9 = 1;
                me->speed_x = (me->facing.b.left) ? (4) : (-4);
            }
        }
        if (me->state.b.s8) {
            if (penguin_wind_way < 0) {
                if (stage < 9)
                    block_picture_copy((penguin_wind_time & 2) ? (0x29B) : (0x29B + 1), 0x29F, 1);
                else
                    block_picture_copy((penguin_wind_time & 2) ? (0x241) : (0x241 + 1), 0x245, 1);
            } else if (stage < 9)
                block_picture_copy(((unsigned short)(penguin_wind_time & 2)) ? (0x29D) : (0x29D + 1), 0x29F, 1);
            else
                block_picture_copy((penguin_wind_time & 2) ? (0x243) : (0x243 + 1), 0x245, 1);
            if (((penguin_wind < 0) ? (-penguin_wind) : (penguin_wind)) < 4)
                penguin_wind += penguin_wind_way;
            if (at[0]->flags.on_screen)
                at[0]->speed_x += penguin_wind * 2;
            if (at[1]->flags.on_screen)
                at[1]->speed_x += penguin_wind * 2;
            player.state.x.pulled = 1;
            player.speed_x += penguin_wind;
            penguin_wind_time--;
            if (penguin_wind_time <= 0) {
                me->state.b.s8 = 0;
                if (stage < 9) {
                    block_picture_copy(0, 0x29F, 1);
                    map_copy_area(camera_x, camera_y + 0x1A0, 20, 13, camera_x, camera_y, 2);
                } else {
                    block_picture_copy(0, 0x245, 1);
                    map_copy_area(camera_x, camera_y - 0x100, 20, 13, camera_x, camera_y, 2);
                }
            }
        }
        push_x = 0;
        push_y = 0;
        if (me->state.b.s0) {
            me->speed_x = 0;
            if (me->y < obj->check_top) {
                me->speed_y = 4;
                push_y = 4;
                land_hit = 0;
            } else {
                land_hit = layer_render(me, 1, 3);
            }
            me->x += push_x;
            me->y += push_y;
            object_set_frame(me, &stage_frames[ice_set + 9]);
            if ((unsigned char)(land_hit & MET_FLOOR)) {
                me->state.all &= ~0x8001;
                me->state.b.s15 = 1;
            }
        } else if (me->state.b.s1) {
            if (me->steps < (short)4)
                object_set_frame(me, &stage_frames[ice_set]);
            else if (me->steps < (short)8)
                object_set_frame(me, &stage_frames[ice_set + 1]);
            else if (me->steps < (short)12)
                object_set_frame(me, &stage_frames[ice_set + 2]);
            else if (me->steps < (short)16)
                object_set_frame(me, &stage_frames[ice_set + 10]);
            else if (me->steps < (short)42)
                object_set_frame(me, &stage_frames[ice_set + 16]);
            else if (me->steps < (short)44)
                object_set_frame(me, &stage_frames[ice_set + 1]);
            else if (me->steps < (short)46)
                object_set_frame(me, &stage_frames[ice_set + 2]);
            else
                object_set_frame(me, &stage_frames[ice_set]);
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
        } else if (me->state.b.s6) {
            if (me->state.b.s9) {
                land_hit = layer_render(me, 1, 1);
                me->x += push_x;
                *((unsigned char *)(((char *)(&me->state)) + 1)) &= ~0x42;
            }
            object_set_frame(me, &stage_frames[ice_set + 11]);
            me->timer--;
            if (me->timer <= (short)0) {
                spawner.x = me->boxes[4];
                spawner.y = me->boxes[5];
                spawner.facing.all = me->facing.all;
                spawner.aim_x = 4;
                object_spawn(&spawner, OBJ_PENGUIN_BREATH);
                me->timer = 4;
                me->steps++;
            }
            if (me->steps == (short)4) {
                for (p9 = 0; p9 < 2; p9++) {
                    at[p9]->type = 71;
                    at[p9]->spawn_x = me->boxes[4] + ((me->facing.b.left) ? (-(p9 * 32 + 32)) : (p9 * 32 + 32));
                    at[p9]->spawn_y = me->boxes[5];
                    at[p9]->spawn_facing = me->facing.all;
                    at[p9]->flags.in_use = 1;
                }
            }
            if (me->steps == (short)12) {
                me->state.b.s15 = 1;
                me->state.b.s6 = 0;
            }
        } else if (me->state.b.s9) {
            land_hit = layer_render(me, 1, 1);
            me->x += push_x;
            me->y += push_y;
            if (me->state.b.s14 && (!((unsigned char)(me->count & 2))))
                object_set_frame(me, &stage_frames[ice_set + 15]);
            else
                object_set_frame(me, &stage_frames[ice_set + 14]);
            if ((unsigned char)(land_hit & MET_FLOOR)) {
                me->speed_x = 0;
                me->speed_y = 0;
                if ((!me->state.b.s14) || me->count <= (short)0) {
                    *((unsigned char *)(((char *)(&me->state)) + 1)) &= ~0x42;
                    if (me->state.b.s10) {
                        me->state.b.s15 = 1;
                        anim_goto(chill_penguin_script, obj, 0x8000);
                    }
                }
            }
        } else if (me->state.b.s2) {
            me->speed_x = (me->facing.b.left) ? (-me->aim_x) : (me->aim_x);
            land_hit = layer_render(me, 1, 1);
            me->x += push_x;
            me->y += push_y;
            me->steps--;
            if (me->steps <= (short)0) {
                me->aim_x--;
                if (me->aim_x <= 0) {
                    me->state.b.s15 = 1;
                    me->state.b.s2 = 0;
                    me->weapon = 9;
                } else {
                    me->steps = 1;
                }
            }
            if ((unsigned short)(land_hit & MET_LEFT))
                me->facing.all = 0;
            else if ((unsigned char)(land_hit & MET_RIGHT))
                me->facing.all = 0x80;
            object_set_frame(me, &stage_frames[ice_set + 13]);
            if (hitbox_collide(at[0], me) != 0 && at[0]->flags.on_screen)
                at[0]->hits = 0;
            if (hitbox_collide(at[1], me) != 0 && at[1]->flags.on_screen)
                at[1]->hits = 0;
        } else if (me->state.b.s3) {
            me->speed_x = 0;
            me->speed_y = 0;
            push_x = me->aim_x;
            push_y = me->aim_y;
            layer_render(me, 1, 1);
            me->x += push_x;
            me->y += push_y;
            object_set_frame(me, &stage_frames[ice_set + 3]);
            me->state.b.s15 = 1;
            me->state.b.s3 = 0;
        } else if (me->state.b.s4) {
            land_hit = layer_render(me, 1, 1);
            me->x += push_x;
            me->y += push_y;
            if (me->speed_y >= 0) {
                me->state.b.s15 = 1;
                me->state.b.s4 = 0;
                object_set_frame(me, &stage_frames[ice_set + 5]);
            } else {
                object_set_frame(me, (me->speed_y <= (-8)) ? (&stage_frames[ice_set + 4]) : (&stage_frames[ice_set + 5]));
            }
        } else if (me->state.b.s5) {
            land_hit = layer_render(me, 1, 1);
            me->x += push_x;
            me->y += push_y;
            if ((unsigned short)(land_hit & MET_FLOOR)) {
                me->state.b.s15 = 1;
                me->state.b.s5 = 0;
                object_set_frame(me, &stage_frames[ice_set]);
            } else {
                object_set_frame(me, &stage_frames[ice_set + 9]);
            }
        } else if (me->state.b.s7) {
            if (me->facing.b.left)
                me->x = base->boxes[4] + (*((int *)(((char *)stage_frames) + 32 + (ice_set + 6) * 88)));
            else
                me->x = base->boxes[4] - (*((int *)(((char *)stage_frames) + 32 + (ice_set + 6) * 88)));
            me->y = base->boxes[5] - (*((int *)(((char *)stage_frames) + 36 + (ice_set + 6) * 88)));
            object_set_frame(me, &stage_frames[ice_set + 6]);
            me->state.b.s15 = 1;
            me->state.b.s7 = 0;
            me->speed_x = 0;
            me->speed_y = 0;
        }
        if (me->hits <= (short)32)
            meter_draw(0x12C, 56, me->hits, 32, boss_bar_frame);
        if (!me->state.b.s14)
            object_flash(me);
        if (!me->state.b.s6)
            object_hurt_player(me);
    } else if (!me->flags.spent) {
        me->wreck_time = 0;
        me->flags.spent = 1;
        base->flags.drawn = 0;
        if (me->state.b.s8) {
            me->state.b.s8 = 0;
            if (stage < 9)
                block_picture_copy(0, 0x29F, 1);
            else
                block_picture_copy(0, 0x245, 1);
        }
        if (at[0]->flags.on_screen)
            at[0]->hits = 0;
        if (at[1]->flags.on_screen)
            at[1]->hits = 0;
        player.type = XT_SCENE;
        player.anim_step = 0;
        x_posed = 0;
        scratch = obj->type;
        palette_set_band(-1, type_bands[scratch].count, 3);
        palette_set_band(-1, type_bands[scratch].count + 1, 3);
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
        for (p = 0; p < type_slots[obj->type]; p++) {
            FLAGS(&obj[p]) = 0;
            obj[p].state.all = 0;
        }
        if (stage > 8) {
            *((int *)(stage_scroll + 28)) = room_right;
            camera_free = 1;
            camera_free_y = 1;
            part4->flags.spent = 1;
            sprites_loaded = ((int (*)()) stage_load_boss[stage])();
            player.type = XT_PLAY;
            player.anim_step = 0;
            music_play(0, 0);
        } else {
            stages_done |= DONE(STAGE_CHILL_PENGUIN);
            player.type = XT_WIN;
            player.anim_step = 0;
        }
    }
}
