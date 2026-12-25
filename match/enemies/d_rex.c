/* D rex: boss of Sigma 3. */
#include "enemy.h"

extern int type_slots[];                /* objects in a group, by type */
extern int shake_time;                  /* set to 15 when X hits his head */
extern unsigned short anim_cmd;         /* anim_run's command: 0x8000 more; then part, frame, dx */
extern int probe_w;                     /* layer_render's probe: w, then dx at 29F230, h 29F25C, dy 29F234 */
extern struct { unsigned short first, count; } type_bands[]; /* per type: palette_set_band's arguments */
extern unsigned short camera_free;      /* (word) 0 while a fight holds the camera */
extern unsigned short camera_sliding;   /* (word) set while it slides there */
extern unsigned short x_posed;          /* X has his talking pose, set once a scene */
extern int light_next, camera_x, flash_set, frame_count, probe_dy, probe_h, probe_dx, scratch;
extern unsigned char stages_done_high;
extern char d_rex_script[], boss_bar_frame[], x_frame_75[];
extern unsigned short land_hit, camera_free_y;
extern void palette_set_band(int band, int count, short set);
extern unsigned short layer_render(struct object *obj, int layer, short flags);
extern void object_reset(struct object *obj, struct object *spot, int type, struct frame *frame, short hits);
extern void music_set_volume(int volume, int ms);
extern void anim_run(struct anim_step *script, struct object *obj);
extern void object_aim_at(struct object *obj, int x, int y, int speed);
extern void music_play(int song, int loops), music_stop(void), music_set_volume(int volume, int ms);
extern void object_step(struct object *obj);
extern short object_hurt_player(struct object *obj);
extern void anim_goto(struct anim_step *script, struct object *obj, unsigned short label);
extern void object_save_box(struct object *obj);
extern void meter_draw(int x, int y, int units, int max, struct frame *icon);
extern void object_flash(struct object *obj);

/* boss of Sigma 3 */
void enemy_7A_d_rex(struct object *obj)
{
    struct object *me;
    struct object *part1;
    struct object *part2;
    struct object *part3;
    long n;
    long random;
    long i;

    me = obj;
    part1 = &obj[1];
    part2 = &obj[2];
    part3 = &obj[3];
    if (!me->flags.on_screen) {
        if (player.x > obj->range_left && (!camera_sliding)) {
            scratch = obj->type;
            palette_set_band(type_bands[scratch].first, type_bands[scratch].count, 3);
            palette_set_band(type_bands[scratch].first + 1, type_bands[scratch].count + 1, 3);
            palette_set_band(type_bands[scratch].first + 2, type_bands[scratch].count + 2, 3);
            object_reset(me, obj, 0x7A, &stage_frames[flash_set], 33);
            FLAGS_LOW(me) |= F_SHOOTABLE | F_DRAWN | F_ON_SCREEN;
            me->flags.list_2 = 1;
            me->state.all = 0;
            me->state.b.s15 = 1;
            me->weapon = 6;
            me->damage = 4;
            me->facing.all = 0;
            me->speed_x = 0;
            me->speed_y = 0;
            me->steps = 0;
            me->timer = 0;
            object_reset(part3, obj, 0x7A, &stage_frames[flash_set + 3], 1);
            FLAGS_LOW(part3) |= F_SOLID | F_SHOOTABLE | F_DRAWN | F_ON_SCREEN;
            part3->state.all = 0;
            part3->weapon = 0;
            part3->damage = 6;
            part3->facing.all = 0;
            part3->speed_x = 0;
            part3->speed_y = 0;
            part3->steps = 0;
            part3->timer = 0;
            part1->damage = 8;
            part2->timer = 0x80;
            camera_free = 0;
            camera_free_y = 0;
        }
    } else if (me->hits > (short)0) {
        if (me->state.b.s15) {
            anim_run(d_rex_script, obj);
            switch (anim_cmd) {
            case 1:
                if (player.type == XT_PLAY) {
                    player.type = XT_SHOW;
                    obj->anim_step++;
                    music_play(1, 0);
                }
                break;
            case 2:
                me->state.b.s15 = 0;
                me->state.b.s1 = 1;
                me->steps = 0;
                break;
            case 3:
                me->state.b.s15 = 0;
                me->state.b.s0 = 1;
                me->steps = 0;
                break;
            case 4:
                player.type = XT_PLAY;
                *((unsigned char *)(&part3->state)) |= 9;
                part3->steps = 0;
                music_play(7, 0);
                break;
            case 5:
                me->state.b.s15 = 0;
                me->state.b.s2 = 1;
                me->steps = 0;
                break;
            case 6:
                me->state.b.s15 = 0;
                me->state.b.s3 = 1;
                me->steps = 0;
                part3->state.all &= ~0xA;
                part3->state.b.s1 = 1;
                part3->steps = 0;
                break;
            case 7:
                me->state.b.s15 = 0;
                me->state.b.s4 = 1;
                me->steps = 0;
                break;
            case 8:
                me->state.b.s15 = 0;
                me->state.b.s5 = 1;
                me->steps = 0;
                me->aim_x = (camera_x + 0xA0 > me->x) ? (2) : (-2);
                if (me->hits < (short)16)
                    me->aim_x += me->aim_x;
                break;
            case 9:
                me->state.b.s15 = 0;
                me->state.b.s6 = 1;
                me->steps = 0;
                me->aim_x = (camera_x + 0xA0 > me->x) ? (2) : (-3);
                if (me->hits < (short)16)
                    me->aim_x += me->aim_x;
                break;
            case 10:
                me->state.all &= ~0x8080;
                me->state.b.s7 = 1;
                me->steps = 0;
                break;
            case 11:
                if (me->x < obj->spawn_x) {
                    me->state.all &= ~0x8020;
                    me->state.b.s5 = 1;
                    me->steps = 0;
                    me->aim_x = 2;
                    if (me->hits < (short)16)
                        me->aim_x = 4;
                }
                part3->state.all &= ~0xE;
                part3->state.b.s3 = 1;
                if (me->hits < (short)16)
                    part3->aim_x = 4;
                else
                    part3->aim_x = 2;
                break;
            case 12:
                if (part3->x == me->x) {
                    *((unsigned char *)(((char *)(&me->state)) + 1)) &= ~0x81;
                    me->state.b.s8 = 1;
                    me->steps = 0;
                    obj->anim_step++;
                }
                break;
            case 13:
                *((unsigned char *)(((char *)(&me->state)) + 1)) &= ~0x82;
                me->state.b.s9 = 1;
                me->steps = 0;
                part1->flags.drawn = 1;
                part1->x = me->boxes[10];
                part1->y = me->boxes[11];
                part1->facing.all = 0;
                object_set_frame(part1, &stage_frames[flash_set + 4]);
                part2->x = me->boxes[10];
                part2->y = me->boxes[11];
                part2->facing.all = 0;
                break;
            case 14:
                *((unsigned char *)(((char *)(&me->state)) + 1)) &= ~0x84;
                me->state.b.s10 = 1;
                me->steps = 0;
                part2->timer = 0;
                object_aim_at(part1, player.x, player.y, 14);
                sound_play(SND_FLOOR_SHOT);
                break;
            case 15:
                *((unsigned char *)(((char *)(&me->state)) + 1)) &= ~0x88;
                me->state.b.s11 = 1;
                me->steps = 0;
                me->aim_x = 2;
                if (me->hits < (short)16)
                    me->aim_x = 4;
                part3->state.all &= ~0xE;
                part3->state.b.s3 = 1;
                if (me->hits < (short)16)
                    part3->aim_x = 4;
                else
                    part3->aim_x = 2;
                break;
            case 16:
                *((unsigned char *)(((char *)(&me->state)) + 1)) &= ~0x90;
                me->state.b.s12 = 1;
                me->steps = 0;
                me->timer = 0;
                me->damage = 10;
                me->speed_y = 0;
                break;
            }
        }
        n = frame_count & 0x7F;
        if (n < 4)
            me->frame = &stage_frames[flash_set + 1];
        else if (n < 8)
            me->frame = &stage_frames[flash_set + 2];
        else if (n < 12)
            me->frame = &stage_frames[flash_set + 1];
        else
            me->frame = &stage_frames[flash_set];
        probe_dy = -12;
        probe_h = 12;
        probe_dx = -16;
        probe_w = 16;
        push_x = 0;
        push_y = 0;
        if (me->state.b.s1) {
            part3->speed_x = 0;
            if (part3->y < obj->check_top) {
                part3->speed_y++;
                if (part3->speed_y > probe_w)
                    part3->speed_y = probe_w;
                push_y = part3->speed_y;
                land_hit = 0;
            } else {
                land_hit = layer_render(part3, 1, 3);
            }
            part3->y += push_y;
            object_set_frame(part3, &stage_frames[flash_set + 3]);
            if ((unsigned short)(land_hit & MET_FLOOR)) {
                part3->timer++;
                if (part3->timer == (short)1)
                    part3->speed_y = -6;
                else if (part3->timer == (short)2)
                    part3->speed_y = -2;
                else
                    part3->timer = 2;
            }
            me->steps++;
            if (me->steps > (short)11) {
                me->speed_y++;
                if (me->speed_y > probe_w)
                    me->speed_y = probe_w;
                me->y += me->speed_y;
                object_set_frame(me, me->frame);
                if (me->speed_y > 0 && me->bottom >= part3->top) {
                    me->timer++;
                    if (me->timer > (short)2) {
                        me->state.all &= ~0x8002;
                        me->state.b.s15 = 1;
                        me->steps = 0;
                        me->timer = 0;
                        me->speed_y = 0;
                        part3->timer = 0;
                        me->y += part3->top - me->bottom;
                        object_set_frame(me, me->frame);
                    } else if (me->timer == (short)1) {
                        me->speed_y = -7;
                        sound_play(SND_D_REX_ENGINE);
                    } else {
                        me->speed_y = -4;
                        sound_play(SND_D_REX_ENGINE);
                    }
                }
            }
        } else if (me->state.b.s0) {
            me->steps++;
            if (me->steps > (short)63) {
                me->state.b.s0 = 0;
                me->state.b.s15 = 1;
                player.type = XT_PLAY;
            }
            if (me->hits > (short)32 && me->steps > (short)7) {
                me->hits = 1;
                sound_play(SND_ENERGY);
            } else if (me->hits < (short)32) {
                me->hits++;
                sound_play(SND_ENERGY);
            }
        } else if (me->state.b.s2) {
            me->steps++;
            if (me->steps == (short)1) {
                me->y--;
                object_set_frame(me, me->frame);
                spawner.x = me->boxes[4];
                spawner.y = me->boxes[5];
                spawner.facing.all = 0;
                object_spawn(&spawner, OBJ_D_REX_VENT);
                spawner.x = me->boxes[6];
                spawner.y = me->boxes[7];
                object_spawn(&spawner, OBJ_D_REX_VENT);
                spawner.x = me->boxes[8];
                spawner.y = me->boxes[9];
                object_spawn(&spawner, OBJ_D_REX_VENT_2);
            } else if (me->steps < (short)4) {
                me->y++;
                object_set_frame(me, me->frame);
            } else {
                me->state.b.s2 = 0;
                me->state.b.s15 = 1;
                me->steps = 0;
            }
        } else if ((unsigned char)(me->state.all & 0xC)) {
            if (obj->check_top + 42 < me->y) {
                me->y -= 2;
                object_set_frame(me, me->frame);
            } else {
                me->state.b.s3 = 0;
                me->state.b.s15 = 1;
                me->steps = 0;
                me->y = obj->check_top + 40;
                object_set_frame(me, me->frame);
            }
        } else if (me->state.b.s4) {
            me->steps++;
            if (me->steps > (short)15) {
                me->state.b.s4 = 0;
                me->state.b.s15 = 1;
                if (part2->timer < (short)0x80)
                    random = rand() % 0xA0;
                else
                    random = rand() & 0xFF;
                if (random < 72)
                    anim_goto(d_rex_script, obj, 0x8003);
                else if (random < 0xA0)
                    anim_goto(d_rex_script, obj, 0x8004);
                else
                    anim_goto(d_rex_script, obj, 0x8005);
            }
        } else if (me->state.b.s5) {
            me->x += me->aim_x;
            object_set_frame(me, me->frame);
            if (me->aim_x < 0 && obj->range_left + 80 >= me->x) {
                me->state.b.s5 = 0;
                me->state.b.s15 = 1;
                me->steps = 0;
                me->x = obj->range_left + 80;
            } else if (me->aim_x > 0 && me->x >= obj->spawn_x) {
                me->state.all &= ~0x8020;
                me->state.b.s15 = 1;
                me->steps = 0;
                me->x = obj->spawn_x;
            }
            if (((me->x - part3->x < 0) ? (-(me->x - part3->x)) : (me->x - part3->x)) <= 32
                    && (((me->x - player.x < 0) ? (-(me->x - player.x)) : (me->x - player.x)) <= 32
                    || ((part3->x - player.x < 0) ? (-(part3->x - player.x)) : (part3->x - player.x)) <= 32)) {
                me->state.all &= ~0x8020;
                me->state.b.s15 = 1;
                me->steps = 0;
                anim_goto(d_rex_script, obj, 0x8006);
            }
        } else if (me->state.b.s6) {
            me->x += me->aim_x;
            me->y++;
            object_set_frame(me, me->frame);
            if (obj->check_bottom - 56 <= me->y || obj->range_left + 48 >= me->x || me->x >= obj->spawn_x) {
                me->state.all &= ~0x8040;
                me->state.b.s15 = 1;
                me->steps = 0;
            }
        } else if (me->state.b.s7) {
            me->x -= me->aim_x;
            me->y--;
            object_set_frame(me, me->frame);
            if (obj->check_top + 40 >= me->y) {
                me->state.all &= ~0x8080;
                me->state.b.s15 = 1;
                me->steps = 0;
                me->y = obj->check_top + 40;
                object_set_frame(me, me->frame);
            }
        } else if (me->state.b.s8) {
            me->y++;
            object_set_frame(me, me->frame);
            if (part3->y - 64 <= me->y) {
                *((unsigned char *)(((char *)(&me->state)) + 1)) &= ~0x81;
                me->state.b.s15 = 1;
                me->steps = 0;
                me->y = part3->y - 64;
                object_set_frame(me, me->frame);
            }
        } else if (me->state.b.s9) {
            scratch = obj->type;
            if (me->steps < (short)24 || me->steps >= (short)64) {
                if (!((unsigned char)(me->steps & 6))) {
                    palette_set_band(type_bands[scratch].first + 2, type_bands[scratch].count, 3);
                    palette_set_band(type_bands[scratch].first + 3, type_bands[scratch].count + 1, 3);
                } else {
                    palette_set_band(type_bands[scratch].first, type_bands[scratch].count, 3);
                    palette_set_band(type_bands[scratch].first + 1, type_bands[scratch].count + 1, 3);
                }
            } else if ((unsigned char)(me->steps & 2)) {
                palette_set_band(type_bands[scratch].first + 2, type_bands[scratch].count, 3);
                palette_set_band(type_bands[scratch].first + 3, type_bands[scratch].count + 1, 3);
            } else {
                palette_set_band(type_bands[scratch].first, type_bands[scratch].count, 3);
                palette_set_band(type_bands[scratch].first + 1, type_bands[scratch].count + 1, 3);
            }
            me->steps++;
            if (me->steps < (short)16)
                object_set_frame(part1, &stage_frames[flash_set + 4 + (me->steps >> 1 & 1)]);
            else if (me->steps < (short)32) {
                part2->flags.drawn = 1;
                object_set_frame(part2, &stage_frames[flash_set + 8 + (me->steps >> 1 & 1)]);
                object_set_frame(part1, &stage_frames[flash_set + 6 + (me->steps >> 1 & 1)]);
            } else if (me->steps < (short)48) {
                object_set_frame(part2, &stage_frames[flash_set + 8 + ((me->steps >> 1 & 1) + 2)]);
                object_set_frame(part1, &stage_frames[flash_set + 6 + (me->steps >> 1 & 1)]);
            } else if (me->steps < (short)64) {
                if ((unsigned char)(me->steps & 2))
                    part2->flags.drawn = 1;
                else
                    part2->flags.drawn = 0;
                object_set_frame(part2, &stage_frames[flash_set + 15]);
                object_set_frame(part1, &stage_frames[flash_set + 12 + (me->steps >> 2 & 1)]);
            } else if (me->steps < (short)80) {
                if ((unsigned char)(me->steps & 2))
                    part2->flags.drawn = 1;
                else
                    part2->flags.drawn = 0;
                object_set_frame(part2, &stage_frames[flash_set + 16]);
                object_set_frame(part1, &stage_frames[flash_set + 12 + ((me->steps >> 2 & 1) + 2)]);
            } else {
                *((unsigned char *)(((char *)(&me->state)) + 1)) &= ~0x82;
                me->state.b.s15 = 1;
                me->steps = 0;
                palette_set_band(type_bands[scratch].first, type_bands[scratch].count, 3);
                palette_set_band(type_bands[scratch].first + 1, type_bands[scratch].count + 1, 3);
            }
            object_hurt_player(part1);
        } else if (me->state.b.s10) {
            part1->x += part1->aim_x;
            part1->y += part1->aim_y;
            object_step(part1);
            part2->x = part1->x;
            part2->y = part1->y;
            me->steps++;
            if ((unsigned char)(me->steps & 2))
                part2->flags.drawn = 1;
            else
                part2->flags.drawn = 0;
            object_set_frame(part2, &stage_frames[flash_set + 16]);
            object_set_frame(part1, &stage_frames[flash_set + 12 + ((me->steps >> 2 & 1) + 2)]);
            if (camera_x - 48 > part1->x || camera_x + 0x170 < part1->x) {
                *((unsigned char *)(((char *)(&me->state)) + 1)) &= ~0x84;
                me->state.b.s15 = 1;
                me->steps = 0;
                part1->flags.drawn = 0;
                part2->flags.drawn = 0;
            }
            object_hurt_player(part1);
        } else if (me->state.b.s11) {
            if (part3->x - me->aim_x > me->x) {
                me->x += me->aim_x;
                object_set_frame(me, me->frame);
            } else if (part3->x + me->aim_x < me->x) {
                me->x -= me->aim_x;
                object_set_frame(me, me->frame);
            } else {
                *((unsigned char *)(((char *)(&me->state)) + 1)) &= ~0x88;
                me->state.b.s15 = 1;
                me->steps = 0;
                me->x = part3->x;
                object_set_frame(me, me->frame);
            }
        } else if (me->state.b.s12) {
            me->speed_y++;
            if (me->speed_y > 16)
                me->speed_y = 16;
            me->y += me->speed_y;
            object_set_frame(me, me->frame);
            if (me->speed_y > 0 && me->bottom >= part3->top) {
                me->timer++;
                if (me->timer > (short)2) {
                    *((unsigned char *)(((char *)(&me->state)) + 1)) &= ~0x90;
                    me->state.b.s15 = 1;
                    me->steps = 0;
                    me->timer = 0;
                    me->damage = 4;
                    me->speed_y = 0;
                    me->y += part3->top - me->bottom;
                    object_set_frame(me, me->frame);
                } else if (me->timer == (short)1) {
                    me->speed_y = -7;
                    sound_play(SND_D_REX_ENGINE);
                } else {
                    me->speed_y = -4;
                    sound_play(SND_D_REX_ENGINE);
                }
            }
        }
        object_save_box(part3);
        if (part3->state.b.s0) {
            if (part3->state.b.s1) {
                part3->steps++;
                if (part3->steps > (short)31) {
                    part3->state.all &= ~0x6;
                    part3->state.b.s2 = 1;
                    part3->steps = 0;
                    part3->aim_x = (camera_x + 0xA0 > part3->x) ? (2) : (-2);
                    if (me->hits < (short)16)
                        part3->aim_x += part3->aim_x;
                }
            } else if (part3->state.b.s2) {
                push_y = 0;
                push_x = part3->aim_x;
                part3->speed_x = 0;
                land_hit = layer_render(part3, 1, 1);
                part3->x += push_x;
                object_set_frame(part3, &stage_frames[flash_set + 3]);
                if ((unsigned short)(land_hit & MET_SIDE)) {
                    part3->state.all &= ~0x1006;
                    part3->state.all |= 0x1002;
                    part3->steps = 0;
                    shake_time = 35;
                    sound_play(SND_HEAVY_LANDING);
                }
            } else if (part3->state.b.s3) {
                if (me->x - part3->aim_x > part3->x)
                    part3->speed_x = part3->aim_x;
                else
                    part3->speed_x = (me->x + part3->aim_x < part3->x) ? (-part3->aim_x) : (me->x - part3->x);
                part3->x += part3->speed_x;
                object_set_frame(part3, &stage_frames[flash_set + 3]);
            }
        }
        part3->last_speed_x = part3->speed_x;
        part2->timer++;
        if (me->hits <= (short)32)
            meter_draw(0x12C, 56, me->hits, 32, boss_bar_frame);
        object_flash(me);
        object_hurt_player(me);
        if (player.bottom > part3->top)
            object_hurt_player(part3);
    } else if (!me->flags.spent) {
        me->wreck_time = 0;
        me->flags.spent = 1;
        part1->flags.drawn = 0;
        part2->flags.drawn = 0;
        shake_time = 0;
        music_set_volume(0, 0x3E8);
    } else if (me->wreck_time < 96) {
        if (me->wreck_time > 79) {
            me->flags.drawn = 0;
            part3->flags.drawn = 0;
        } else if (me->wreck_time > 47) {
            light_next = (79 - me->wreck_time >> 1) + 32;
            if (me->wreck_time == 56)
                sound_play(SND_BIG_EXPLOSION);
        } else if ((unsigned char)(me->wreck_time & 1)) {
            spawner.x = me->x + ((rand() & 0x3F) - 32);
            spawner.y = me->y + ((rand() & 0x3F) - 32);
            object_spawn(&spawner, OBJ_EXPLOSION);
        } else {
            spawner.x = part3->x + ((rand() & 0x3F) - 32);
            spawner.y = part3->y + ((rand() & 0x3F) - 32);
            object_spawn(&spawner, OBJ_EXPLOSION);
        }
        me->wreck_time++;
    } else if (me->wreck_time < 0x80) {
        light_next = (me->wreck_time - 96 >> 1) + 32;
        me->wreck_time++;
    } else {
        light_next = 15;
        for (i = 0; i < type_slots[obj->type]; i++) {
            FLAGS(&obj[i]) = 0;
            obj[i].state.all = 0;
        }
        stages_done_high |= 8;
        player.type = XT_WIN;
        player.anim_step = 0;
    }
    if (part3->state.b.s12) {
        if (!shake_time) {
            if (part3->state.b.s13) {
                *((unsigned char *)(((char *)(&part3->state)) + 1)) &= ~0x60;
                player.type = XT_PLAY;
                player.frame = x_frames;
                player.speed_x = 0;
                player.speed_y = 0;
                x_posed = 0;
            }
            part3->state.b.s12 = 0;
        } else if (part3->state.b.s13) {
            push_y = player.speed_y;
            if (!part3->state.b.s14)
                push_x = (player.facing.b.left) ? (1) : (-1);
            land_hit = layer_render(&player, 1, 0);
            player.x += push_x;
            if (((unsigned short)(land_hit & MET_FLOOR)) && (!part3->state.b.s14)) {
                player.speed_y = -4;
                part3->state.b.s14 = 1;
            }
            object_set_frame(&player, player.frame);
        } else if (player.type != XT_SCENE && (!player.flags.hurt)
                && ((!((unsigned short)(player.status.all & X_OFF_GROUND)))
                || ((unsigned short)(player.status.all & X_SLIDING))) && shake_time > 18) {
            part3->state.b.s13 = 1;
            part3->state.b.s14 = 0;
            player.type = XT_SCENE;
            player.speed_x = 0;
            player.speed_y = -6;
            player.y -= 12;
            object_set_frame(&player, x_frame_75);
            x_posed = 1;
        }
        object_set_frame(&player, player.frame);
    }
}
