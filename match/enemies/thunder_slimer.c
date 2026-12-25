/* Thunder slimer: stage 7's mid-boss. */
#include "enemy.h"

extern int type_slots[];                /* objects in a group, by type */
extern int stage_scroll;                /* -> the stage's scroll: +0x18 its left, +0x1C its right */
extern unsigned short camera_free;      /* (word) 0 while a fight holds the camera */
extern unsigned short anim_cmd;         /* anim_run's command: 0x8000 more; then part, frame, dx */
extern unsigned char stages_done;       /* a bit per stage beaten (0: the intro) */
extern unsigned short anim_args;        /* anim_run's command's arguments (words) */
extern struct { unsigned short first, count; } type_bands[]; /* per type: palette_set_band's arguments */
extern unsigned short camera_sliding;   /* (word) set while it slides there */
extern int camera_target_x;             /* where the camera slides to, 4 pixels a frame */
extern int slimer_bob[];                /* how far down it hangs, 8 steps */
extern int foam_set, frame_count, probe_dy, probe_h, room_right, scratch, camera_target_y,
        camera_x;
extern unsigned short camera_free_y, land_hit, camera_sliding_y, slimer_arm_frames[], data_141734[];
extern char thunder_slimer_script[];
extern void object_spawn_at(struct object *obj, struct object *from, int dx, int dy, struct frame *frame);
extern void palette_set_band(int band, int count, short set);
extern unsigned short layer_render(struct object *obj, int layer, short flags);
extern void object_reset(struct object *obj, struct object *spot, int type, struct frame *frame, short hits);
extern void anim_run(struct anim_step *script, struct object *obj);
extern void anim_call(struct anim_step *script, struct object *obj, unsigned short label);
extern void slimer_draw(struct object *obj);
extern short object_hurt_player(struct object *obj);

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

/* stage 7's mid-boss */
void enemy_70_thunder_slimer(struct object *obj)
{
    long n;
    struct object *me;
    struct object *part1;
    struct object *part2;
    struct object *part3;
    struct object *part4;
    struct object *part5;

    me = obj;
    part1 = &obj[1];
    part2 = &obj[2];
    part3 = &obj[3];
    part4 = &obj[4];
    part5 = &obj[5];
    probe_dy = -32;
    probe_h = 32;
    if (!me->flags.on_screen) {
        if ((!me->flags.drawn) && obj[-2].flags.on_screen) {
            *((unsigned char *)(&obj->spawn_x)) &= 0xF0;
            scratch = obj->type;
            palette_set_band(type_bands[scratch].first, type_bands[scratch].count, 3);
            palette_set_band(type_bands[scratch].first + 1, type_bands[scratch].count + 1, 3);
            palette_set_band(type_bands[scratch].first + 3, type_bands[scratch].count + 3, 3);
            object_reset(obj, obj, 0x70, &stage_frames[foam_set], 48);
            object_spawn_at(part4, obj, 0, 0, &stage_frames[foam_set + 36]);
            part4->flags.drawn = 1;
            part4->timer = 0;
            part4->speed_x = 0;
            part4->speed_y = 0;
            push_y = -1;
            push_x = 0;
            layer_render(part4, 1, 0);
            part4->y += push_y;
            me->flags.drawn = 1;
            me->state.all = 0;
            me->state.b.s15 = 1;
            me->weapon = 3;
            me->damage = 6;
            me->timer = 0;
            part1->flags.drawn = 1;
            part1->timer = 0;
            part2->flags.drawn = 1;
            part2->timer = 0;
            part3->flags.drawn = 1;
            part3->timer = 0;
            slimer_draw(obj);
        }
        if (player.x >= obj->range_left && player.x <= obj->range_right && player.y >= obj->check_top
                && player.y <= obj->check_bottom) {
            if (obj->range_left - 32 != camera_x && (!camera_sliding) || obj->check_top - 16 != camera_y
                    && (!camera_sliding_y)) {
                camera_free = 0;
                camera_free_y = 0;
                camera_sliding = 1;
                camera_target_x = obj->range_left - 32;
                camera_sliding_y = 1;
                camera_target_y = obj->check_top - 16;
                player.type = XT_SHOW;
            } else if ((!camera_sliding) && (!camera_sliding_y)) {
                FLAGS_LOW(me) |= F_SHOOTABLE | F_ON_SCREEN;
                camera_free = 0;
                camera_free_y = 0;
                *((int *)(stage_scroll + 24)) = obj->range_left - 32;
                *((int *)(stage_scroll + 28)) = obj->range_left + 0x120;
                player.type = XT_PLAY;
            }
        }
    } else if (me->hits > (short)0) {
        if (me->state.b.s15) {
            anim_run(thunder_slimer_script, obj);
            switch (anim_cmd) {
            case 2:
                me->state.all &= ~0x8002;
                me->state.b.s1 = 1;
                me->steps = 0;
                break;
            case 3:
                me->state.all &= ~0x8004;
                me->state.b.s2 = 1;
                me->aim_x = 0;
                break;
            case 4:
                me->state.all &= ~0x8008;
                me->state.b.s3 = 1;
                me->aim_x = player.x - part4->x >> 4;
                if (me->aim_x > 8)
                    me->aim_x = 8;
                else if (me->aim_x < (-8))
                    me->aim_x = -8;
                part4->speed_y = 0;
                break;
            case 8:
                me->state.all &= ~0x8080;
                me->state.b.s7 = 1;
                me->aim_x = (player.x - me->x) / 21;
                part4->speed_y = -10;
                break;
            case 5:
                me->state.all &= ~0xC010;
                me->state.all |= 0x4010;
                me->steps = 0;
                sound_play(SND_SLIMER_FOAM);
                break;
            case 6:
                me->state.all &= ~0x8020;
                me->state.b.s5 = 1;
                me->steps = 0;
                sound_play(SND_LIGHTNING);
                break;
            case 7:
                me->state.all &= ~0xC040;
                me->state.b.s6 = 1;
                me->steps = 0;
                sound_play(SND_SLIMER_FOAM);
                break;
            case 9:
                *((unsigned char *)(((char *)(&me->state)) + 1)) &= ~0x81;
                me->state.b.s8 = 1;
                part1->steps = 64 - anim_args;
                break;
            case 1:
                scratch = rand() & 0xFF;
                if (me->state.b.s14) {
                    if (scratch < 0x80 || (!((unsigned char)(stages_done & DONE(STAGE_STORM_EAGLE)))) && scratch < 0xA0)
                        anim_call(thunder_slimer_script, obj, 0x8003);
                    else
                        anim_call(thunder_slimer_script, obj, 0x8004);
                } else if (scratch < 80 || (!((unsigned char)(stages_done & DONE(STAGE_STORM_EAGLE)))) && scratch < 0x80)
                    anim_call(thunder_slimer_script, obj, 0x8001);
                else if (scratch < 0xF0)
                    anim_call(thunder_slimer_script, obj, 0x8002);
                else
                    obj->anim_step++;
                break;
            }
        }
        if (me->flags.hurt && ((unsigned short)me->count)) {
            scratch = obj->type;
            if (!((unsigned char)(me->count & 2)))
                palette_set_band(type_bands[scratch].first, type_bands[scratch].count, 3);
            else
                palette_set_band(type_bands[scratch].first + 2, type_bands[scratch].count, 3);
        }
        push_x = 0;
        push_y = 0;
        if (me->state.b.s8) {
            if (part1->steps == (short)11) {
                *((unsigned char *)(((char *)(&me->state)) + 1)) &= ~0x81;
                me->state.b.s15 = 1;
            }
        } else if (me->state.b.s1) {
            part1->steps = 12;
            n = (((unsigned char)((*(unsigned char *)&frame_count) & 1)) != 0) + 1;
            if (part4->x != obj->spawn_x) {
                if (part4->x < obj->spawn_x) {
                    part4->x += n;
                    if (part4->x >= obj->spawn_x)
                        part4->x = obj->spawn_x;
                } else {
                    part4->x -= n;
                    if (part4->x <= obj->spawn_x)
                        part4->x = obj->spawn_x;
                }
            } else {
                if (me->steps < (short)12) {
                    part2->timer = me->steps >> 1;
                    part3->timer = me->steps >> 1;
                } else if (me->steps < (short)48) {
                    scratch = obj->type;
                    palette_set_band(type_bands[scratch].first + 2, type_bands[scratch].count, 3);
                } else {
                    scratch = obj->type;
                    palette_set_band(type_bands[scratch].first, type_bands[scratch].count, 3);
                    part2->timer = 5 - (me->steps - 48 >> 1);
                    part3->timer = 5 - (me->steps - 48 >> 1);
                }
                me->steps++;
                if (me->steps > (short)59) {
                    me->state.all &= ~0x8002;
                    me->state.b.s15 = 1;
                    me->steps = 0;
                }
            }
        } else if (me->state.b.s2) {
            if (!me->aim_x) {
                if (player.x < part4->x)
                    me->aim_x = -1;
                else
                    me->aim_x = 1;
                if (((player.x - part4->x < 0) ? (-(player.x - part4->x)) : (player.x - part4->x)) >= 96)
                    me->steps = 52;
                else if (((player.x - part4->x < 0) ? (-(player.x - part4->x)) : (player.x - part4->x)) >= 64)
                    me->steps = 40;
                else
                    me->steps = 28;
            }
            me->steps--;
            if (me->steps > (short)15) {
                push_y = 0;
                push_x = me->aim_x;
                if ((unsigned char)((*(unsigned char *)&frame_count) & 1))
                    push_x <<= 1;
                part4->speed_x = 0;
                land_hit = layer_render(part4, 1, 0);
                part4->x += push_x;
            } else if (me->steps == (short)15) {
                if (!((unsigned char)(stages_done & DONE(STAGE_STORM_EAGLE)))) {
                    scratch = obj->type;
                    palette_set_band(type_bands[scratch].first + 2, type_bands[scratch].count, 3);
                }
            } else if (me->steps == (short)7) {
                spawner.x = me->boxes[4];
                spawner.y = me->boxes[5];
                spawner.facing.all = me->facing.all;
                if (!((unsigned char)(stages_done & DONE(STAGE_STORM_EAGLE)))) {
                    object_spawn(&spawner, OBJ_SLIMER_FLASH);
                    object_spawn(&spawner, OBJ_SLIMER_FOAM);
                } else {
                    object_spawn(&spawner, OBJ_SLIMER_SPLASH);
                }
            } else if (me->steps == (short)3) {
                scratch = obj->type;
                palette_set_band(type_bands[scratch].first, type_bands[scratch].count, 3);
            } else if (me->steps <= (short)0) {
                if (me->aim_x < 0 && player.x > part4->x || me->aim_x > 0 && player.x < part4->x) {
                    me->state.all &= ~0x8004;
                    me->state.b.s15 = 1;
                    part1->steps = 12;
                } else {
                    me->aim_x = 0;
                }
            }
        } else if ((unsigned short)(me->state.all & 0x88)) {
            push_y = 0;
            push_x = me->aim_x;
            part4->speed_x = 0;
            land_hit = layer_render(part4, 1, 1);
            part4->x += push_x;
            part4->y += push_y;
            if ((unsigned short)(land_hit & MET_FLOOR)) {
                me->state.all &= ~0x8088;
                me->state.b.s15 = 1;
                me->steps = 0;
            }
        } else if ((unsigned short)(me->state.all & 0x50)) {
            part4->timer = data_141734[((me->steps >> 1 & 3)) * 2];
            if ((!me->state.b.s6) && me->steps < (short)8) {
                push_y = 4;
                push_x = 0;
                part4->speed_x = 0;
                land_hit = layer_render(part4, 1, 1);
                part4->x += push_x;
                part4->y += push_y;
            }
            me->steps++;
            if (me->steps > (short)31) {
                me->state.all &= ~0x8050;
                me->state.b.s15 = 1;
                me->steps = 0;
                part1->steps = 12;
            }
        } else if (me->state.b.s5) {
            push_y = -4;
            push_x = 0;
            part4->speed_y = 0;
            part4->speed_x = 0;
            land_hit = layer_render(part4, 1, 0);
            part4->y += push_y;
            if ((unsigned short)(land_hit & 0x20)) {
                me->state.all &= ~0x8020;
                me->state.b.s15 = 1;
                me->steps = 0;
            }
        }
        part1->steps++;
        if (part1->steps > (short)63)
            part1->steps = 0;
        slimer_draw(obj);
        me->timer--;
        if (me->timer < (short)0) {
            if ((!me->state.b.s1) || part4->x != obj->spawn_x) {
                spawner.x = me->boxes[6];
                spawner.y = me->boxes[7];
                spawner.aim_y = -4;
                spawner.aim_x = -4;
                object_spawn(&spawner, OBJ_SLIMER_FOAM_TRAP);
                spawner.aim_x = -1;
                object_spawn(&spawner, OBJ_SLIMER_FOAM_TRAP);
                spawner.x = me->boxes[8];
                spawner.y = me->boxes[9];
                spawner.aim_x = 4;
                object_spawn(&spawner, OBJ_SLIMER_FOAM_TRAP);
                spawner.aim_x = 1;
                object_spawn(&spawner, OBJ_SLIMER_FOAM_TRAP);
                me->timer = 0x80;
            } else {
                me->timer = 0;
            }
        }
        object_hurt_player(me);
    } else if (!me->flags.spent) {
        me->wreck_time = 0;
        me->flags.spent = 1;
        sound_play(SND_SLIMER_DIES);
    } else if (me->wreck_time < 96) {
        if ((unsigned char)(me->wreck_time & 1)) {
            spawner.x = me->boxes[6];
            spawner.y = me->boxes[7];
            spawner.aim_x = (rand() & 3) - 4;
        } else {
            spawner.x = me->boxes[8];
            spawner.y = me->boxes[9];
            spawner.aim_x = 4 - (rand() & 3);
        }
        spawner.aim_y = (rand() & 3) - 4;
        object_spawn(&spawner, OBJ_SLIMER_DROP);
        if (!(me->wreck_time & 3)) {
            spawner.x = me->x + ((rand() & 0x3F) - 32);
            spawner.y = me->y + ((rand() & 0x3F) - 32);
            object_spawn(&spawner, OBJ_EXPLOSION);
        }
        me->wreck_time++;
    } else {
        for (n = 0; n < type_slots[obj->type]; n++) {
            FLAGS(&obj[n]) = 0;
            obj[n].state.all = 0;
        }
        *((int *)(stage_scroll + 28)) = room_right;
        camera_free = 1;
        camera_free_y = 1;
        part5->flags.spent = 1;
    }
}
