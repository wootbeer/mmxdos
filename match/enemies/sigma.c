/* Sigma. */
#include "enemy.h"

extern struct { unsigned short first, count; } type_bands[]; /* per type: palette_set_band's arguments */
extern unsigned short x_posed;          /* X has his talking pose, set once a scene */
extern unsigned short anim_cmd;         /* anim_run's command: 0x8000 more; then part, frame, dx */
extern short anim_args;                 /* anim_run's command's arguments (words) */
extern int probe_w;                     /* layer_render's probe: w, then dx at 29F230, h 29F25C, dy 29F234 */
extern unsigned char script_keys;       /* the keys while X walks by himself (types 0A, 0F, 14) */
extern unsigned char sigma_progress;    /* 0x20 Velguarder beaten, 0x40 Sigma beaten, 0x80 Wolf Sigma's here */
extern int type_slots[];                /* objects in a group, by type */
extern unsigned short camera_free;      /* (word) 0 while a fight holds the camera */
extern int scratch, probe_dy, probe_h, probe_dx, flame_set, beam_set, light_next, spike_set,
        camera_target_y, dword_1432FE[];
extern char sigma_script[], boss_bar_frame[], sigma_script3[], sigma_script2[];
extern unsigned short camera_sliding_y, anim_arg_2, land_hit, camera_free_y, sigma_saber_y;
extern unsigned char script_keys2, stages_done_high;
extern void palette_set_band(int band, int count, short set);
extern void anim_goto(struct anim_step *script, struct object *obj, unsigned short label);
extern void anim_run(struct anim_step *script, struct object *obj);
extern int dialog_run(int speaker, unsigned short page);
extern void music_play(int song, int loops), music_stop(void), music_set_volume(int volume, int ms);
extern unsigned short layer_render(struct object *obj, int layer, short flags);
extern void music_set_volume(int volume, int ms);
extern void meter_draw(int x, int y, int units, int max, struct frame *icon);
extern short object_hurt_player(struct object *obj);
extern void object_reset(struct object *obj, struct object *spot, int type, struct frame *frame, int hits);
extern void object_save_box(struct object *obj);
extern void object_step(struct object *obj);
extern void object_aim_at(struct object *obj, int x, int y, int speed);
extern void object_step_back(struct object *obj);
extern void sigma_piece(int dx, int dy, struct frame *frame);
extern int object_face_player();
extern void sigma_flash(struct object *obj, long b, long c);
extern int dword_14333E[][2], dword_143342[][2];

/* the part's colours, white while it's hit */
void sigma_flash(struct object *obj, long b, long c)
{
    long n;
    long n2;
    long type;

    if (obj->flags.hurt && ((unsigned short)obj->count)) {
        if (!(AS_INT(obj->count) & 0x2)) {
            type = obj->type;
            scratch = type;
            palette_set_band(type_bands[type].first + b, c, 3);
        } else {
            n = c << 4;
            n2 = n;
            do {
                palette_set_color(n2, 63, 63, 63);
                n2++;
            } while (n2 != n + 16);
        }
    }
}

/* throws a piece: speed x, y, frame */
void sigma_piece(int dx, int dy, struct frame *frame)
{
    spawner.frame = frame;
    spawner.aim_x = dx;
    spawner.aim_y = dy;
    object_spawn(&spawner, OBJ_DEBRIS_FALLING);
}

/* NOT YET MATCHING: 18 of 2632 instructions differ. */
void enemy_7C_sigma(struct object *obj)
{
    struct object *base;
    struct object *me;
    int c0;
    int c1;
    int c2;
    struct object *body;
    long random;
    struct object *hands[2];
    int c4;

    me = obj;
    body = &obj[1];
    base = body;
    hands[0] = &obj[2];
    hands[1] = &obj[3];
    if (!obj->flags.on_screen) {
        if (obj->check_bottom + 1 >= player.bottom) {
            scratch = obj->type;
            palette_set_band(type_bands[scratch].first, type_bands[scratch].count, 3);
            palette_set_band(type_bands[scratch].first + 1, type_bands[scratch].count + 1, 3);
            palette_set_band(type_bands[scratch].first + 3, type_bands[scratch].count + 3, 3);
            palette_set_band(type_bands[scratch].first + 4, type_bands[scratch].count + 4, 3);
            object_reset(obj, obj, 0x7C, &stage_frames[flame_set + 3], 33);
            FLAGS_LOW(obj) |= F_SHOOTABLE | F_ON_SCREEN;
            obj->state.all = 0;
            obj->state.b.s15 = 1;
            obj->weapon = 10;
            obj->damage = 6;
            body->flags.list_0 = 1;
            body->frame = &stage_frames[beam_set + 3];
            hands[0]->type = obj->type;
            hands[1]->type = obj->type;
            player.type = XT_SHOW;
            player.anim_step = 0;
            camera_free = 0;
            camera_free_y = 0;
            camera_sliding_y = 1;
            camera_target_y = obj->check_top;
            music_set_volume(0, 0x3E8);
            sigma_saber_y = 0;
        }
    } else if (!((unsigned char)(sigma_progress & 0x20))) {
        if ((!obj->flags.spent) && obj->hits <= (short)0) {
            obj->flags.spent = 1;
            obj->state.all = 0x8000;
            player.type = XT_SCENE;
            player.anim_step = 0;
            x_posed = 0;
            anim_goto(sigma_script, obj, 0x8009);
        }
        if (me->state.b.s15) {
            anim_run(sigma_script, obj);
            switch (anim_cmd) {
            case 1:
                if (!camera_sliding_y) {
                    *((unsigned char *)(((char *)(&me->state)) + 1)) &= ~0x80;
                    me->state.b.s0 = 1;
                    me->steps = 0;
                    obj->anim_step++;
                }
                break;
            case 2:
                me->state.all &= ~0x8004;
                me->state.b.s2 = 1;
                me->steps = 0;
                me->aim_x = me->x;
                me->aim_y = me->y;
                music_play(3, 0);
                break;
            case 3:
                if (dialog_run(anim_args, anim_arg_2) & 0x8000) {
                    me->steps = 0;
                    obj->anim_step++;
                }
                break;
            case 4:
                me->state.all &= ~0x8002;
                me->state.b.s1 = 1;
                me->steps = 0;
                break;
            case 5:
                player.type = XT_PLAY;
                music_play(2, 0);
                break;
            case 6:
                me->state.all &= ~0x8008;
                me->state.b.s3 = 1;
                me->steps = 0;
                break;
            case 7:
                me->state.all &= ~0x8010;
                me->state.b.s4 = 1;
                me->speed_x = (((me->facing.b.left) ? (player.x - 64) : (player.x + 64)) - me->x) / 17;
                me->speed_y = -9;
                me->steps = 0;
                break;
            case 8:
                me->state.all &= ~0x8010;
                me->state.b.s4 = 1;
                me->steps = 0;
                me->speed_x = (me->facing.b.left) ? (-18) : (18);
                me->speed_y = -10;
                break;
            case 9:
                me->state.all &= ~0x8020;
                me->state.b.s5 = 1;
                me->steps = 0;
                break;
            case 10:
                me->state.all &= ~0x8040;
                me->state.b.s6 = 1;
                random = me->speed_x / 4;
                random = -random;
                me->speed_x = random;
                me->speed_y = -6;
                me->steps = 0;
                break;
            case 11:
                me->state.all &= ~0x8080;
                me->state.b.s7 = 1;
                me->steps = 0;
                if (me->facing.b.left) {
                    random = player.x - 64 - me->x;
                    me->timer = ((random < 0) ? (-random) : (random)) / 6;
                } else {
                    random = player.x + 64 - me->x;
                    me->timer = ((random < 0) ? (-random) : (random)) / 6;
                }
                break;
            case 12:
                me->state.all &= ~0x8100;
                me->state.b.s8 = 1;
                me->aim_x = (player.x - me->x) / 19;
                me->steps = 0;
                break;
            case 13:
                me->state.all &= ~0x8200;
                me->state.b.s9 = 1;
                me->steps = 0;
                break;
            case 14:
                me->state.all &= ~0xA000;
                me->state.b.s13 = 1;
                me->steps = 0;
                me->speed_y = -10;
                me->aim_x = (me->facing.b.left) ? (6) : (-6);
                break;
            case 15:
                me->state.all &= ~0xC000;
                me->state.b.s14 = 1;
                me->steps = 0;
                break;
            }
        }
        probe_dy = -16;
        probe_h = 16;
        probe_dx = -16;
        probe_w = 16;
        push_x = 0;
        push_y = 0;
        if (me->state.b.s0) {
            me->steps++;
            if (me->steps == (short)3) {
                map_set_block(0x80, 0xD0, 1, 0x33);
                map_set_block(0xB0, 0xD0, 1, 0x36);
            } else if (me->steps == (short)7) {
                map_set_block(0x90, 0xD0, 1, 0x34);
                map_set_block(0xA0, 0xD0, 1, 0x35);
                player.type = XT_SCRIPTED;
                player.anim_step = 0;
                script_keys = 0;
                script_keys2 = 0;
            } else if (me->steps > (short)7) {
                if (obj->range_left + 48 < player.x) {
                    script_keys = K_LEFT;
                } else {
                    me->state.b.s0 = 0;
                    me->state.b.s15 = 1;
                    me->steps = 0;
                    script_keys = 0;
                    player.type = XT_SCENE;
                    player.facing.all = 0;
                    player.anim_step = 0;
                    x_posed = 0;
                }
            }
        } else if (me->state.b.s2) {
            me->flags.drawn = 1;
            body->flags.drawn = 1;
            if (me->steps < (short)32) {
                me->y = me->aim_y + dword_1432FE[me->steps >> 1];
                me->facing.all = 0x80;
                body->x = me->x + 8;
                body->y = me->bottom - stage_frames[beam_set + 3].bottom;
                body->facing.all = 0x80;
                object_set_frame(me, &stage_frames[flame_set + 3]);
                object_set_frame(body, &stage_frames[beam_set]);
                me->steps++;
            } else {
                me->state.b.s2 = 0;
                me->state.b.s15 = 1;
                me->steps = 0;
            }
        } else if (me->state.b.s1) {
            me->steps++;
            if (me->steps < (short)8) {
                body->y -= 32;
                object_set_frame(body, &stage_frames[beam_set]);
            } else if (me->steps < (short)8) {
                body->y -= 32;
                object_set_frame(body, &stage_frames[beam_set]);
            } else if (me->steps < (short)32) {
                if (me->steps == (short)8) {
                    body->flags.drawn = 0;
                    sound_play(SND_SIGMA_CLOAK);
                }
                object_set_frame(me, &stage_frames[flame_set + (me->steps >> 2 & 1)]);
            } else if (me->steps < (short)36)
                object_set_frame(me, &stage_frames[flame_set + 2]);
            else if (me->steps < (short)64) {
                if (((short)(me->steps & 0xF)) < (short)2)
                    object_set_frame(me, &stage_frames[flame_set + 5]);
                else
                    object_set_frame(me, &stage_frames[flame_set + 3 + (me->steps >> 2 & 1)]);
            } else if (me->steps < (short)68) {
                object_set_frame(me, &stage_frames[flame_set + 2]);
            } else {
                me->state.b.s1 = 0;
                me->state.b.s15 = 1;
                me->steps = 0;
            }
            if (me->hits > (short)32 && me->steps > (short)31) {
                me->hits = 1;
                sound_play(SND_ENERGY);
            } else if (me->hits < (short)32) {
                me->hits++;
                sound_play(SND_ENERGY);
            }
        } else if (me->state.b.s3) {
            object_face_player(me);
            me->steps++;
            if (me->steps < (short)8)
                object_set_frame(me, &stage_frames[flame_set + 2]);
            else if (me->steps < (short)12)
                object_set_frame(me, &stage_frames[flame_set + 3]);
            else if (me->steps < (short)20) {
                object_set_frame(me, &stage_frames[flame_set + 2]);
            } else {
                me->state.b.s3 = 0;
                me->state.b.s15 = 1;
                me->steps = 0;
                random = rand() & 0xFF;
                if (((player.y - me->y < 0) ? (-(player.y - me->y)) : (player.y - me->y)) > 40 || random < 32)
                    anim_goto(sigma_script, obj, 0x8002);
                else if (random < 0x70)
                    anim_goto(sigma_script, obj, 0x8001);
                else if (random < 0xC0)
                    anim_goto(sigma_script, obj, 0x8005);
                else if (random < 0xE0)
                    anim_goto(sigma_script, obj, 0x8006);
                else
                    anim_goto(sigma_script, obj, 0x8007);
            }
        } else if (me->state.b.s4) {
            if (me->steps < (short)2) {
                object_set_frame(me, &stage_frames[flame_set + 3]);
                me->steps++;
            } else if (me->steps < (short)4) {
                object_set_frame(me, &stage_frames[flame_set + 6]);
                me->steps++;
            } else {
                land_hit = layer_render(me, 1, 1);
                me->x += push_x;
                me->y += push_y;
                if ((unsigned short)(land_hit & MET_SIDE)) {
                    me->state.b.s15 = 1;
                    me->state.b.s4 = 0;
                    object_set_frame(me, &stage_frames[flame_set + 11]);
                    anim_goto(sigma_script, obj, 0x8003);
                } else if ((unsigned short)(land_hit & MET_FLOOR)) {
                    me->speed_x = 0;
                    me->steps++;
                    if (me->steps < (short)7) {
                        object_set_frame(me, &stage_frames[flame_set + 9]);
                    } else {
                        me->state.b.s15 = 1;
                        me->state.all &= ~0x1010;
                        object_set_frame(me, &stage_frames[flame_set + 2]);
                    }
                } else if (me->speed_y <= 0)
                    object_set_frame(me, &stage_frames[flame_set + 7]);
                else
                    object_set_frame(me, &stage_frames[flame_set + 8]);
            }
        } else if (me->state.b.s5) {
            me->steps++;
            if (me->steps < (short)12) {
                object_set_frame(me, &stage_frames[flame_set + 11 + (me->steps >> 2)]);
            } else {
                me->state.b.s5 = 0;
                me->state.all |= 0x1010;
                me->steps = 4;
                if (me->facing.b.left) {
                    me->facing.all = 0;
                    me->speed_x = 18;
                } else {
                    me->facing.all = 0x80;
                    me->speed_x = -18;
                }
                random = player.y - me->y;
                if (random <= (-8))
                    me->speed_y = -12;
                else if (random < 32)
                    me->speed_y = -8;
                else
                    me->speed_y = -4;
            }
        } else if (me->state.b.s6) {
            land_hit = layer_render(me, 1, 1);
            me->x += push_x;
            me->y += push_y;
            me->steps++;
            object_set_frame(me, &stage_frames[flame_set + 15 + (me->steps >> 1 & 7)]);
            if ((unsigned short)(land_hit & MET_FLOOR)) {
                me->speed_x = 0;
                me->state.b.s15 = 1;
                me->state.b.s6 = 0;
                object_set_frame(me, &stage_frames[flame_set + 2]);
            }
        } else if (me->state.b.s7) {
            push_x = (me->facing.b.left) ? (-6) : (6);
            me->speed_x = 0;
            land_hit = layer_render(me, 1, 1);
            me->x += push_x;
            me->y += push_y;
            object_set_frame(me, &stage_frames[(me->steps >> 1) + (flame_set + 6)]);
            me->steps++;
            if (me->steps > (short)9)
                me->steps = 0;
            me->timer--;
            if (me->timer <= (short)0 || ((unsigned char)(land_hit & MET_SIDE))) {
                me->state.b.s15 = 1;
                me->state.b.s7 = 0;
                object_set_frame(me, &stage_frames[flame_set + 2]);
            }
        } else if (me->state.b.s8) {
            me->steps++;
            if (me->steps < (short)4)
                object_set_frame(me, &stage_frames[(me->steps >> 1) + (flame_set + 3)]);
            else if (me->steps < (short)16) {
                object_set_frame(me, &stage_frames[flame_set + 5]);
                if (!((unsigned char)(me->steps & 1))) {
                    spawner.x = me->boxes[4];
                    spawner.y = me->boxes[5];
                    spawner.facing.all = me->facing.all;
                    spawner.aim_x = me->aim_x;
                    spawner.aim_y = 7;
                    object_spawn(&spawner, OBJ_VELGUARDER_FLAME);
                }
            } else if (me->steps < (short)24) {
                object_set_frame(me, &stage_frames[flame_set + 3 + (me->steps >> 1 & 1)]);
            } else {
                me->state.b.s8 = 0;
                me->state.b.s15 = 1;
                me->steps = 0;
                sound_play(SND_BURNING);
            }
        } else if (me->state.b.s9) {
            me->steps++;
            if (me->steps < (short)32) {
                object_set_frame(me, &stage_frames[1 - (me->steps >> 2 & 1) + flame_set]);
                if (((unsigned short)(me->steps & 7)) == (unsigned short)6) {
                    spawner.x = me->boxes[4];
                    spawner.y = me->boxes[5];
                    spawner.facing.all = me->facing.all;
                    spawner.aim_x = (player.x - me->x) / 19;
                    spawner.aim_y = -8;
                    object_spawn(&spawner, OBJ_VELGUARDER_FLAME_2);
                }
            } else {
                me->state.b.s9 = 0;
                me->state.b.s15 = 1;
                me->steps = 0;
            }
        } else if (me->state.b.s13) {
            push_x = me->aim_x;
            me->speed_x = 0;
            land_hit = layer_render(me, 1, 1);
            me->x += push_x;
            me->y += push_y;
            object_set_frame(me, &stage_frames[flame_set + 14]);
            if ((unsigned short)(land_hit & MET_FLOOR)) {
                me->state.b.s13 = 0;
                me->state.b.s15 = 1;
                me->steps = 0;
            } else if ((unsigned short)(land_hit & MET_SIDE))
                me->aim_x = -me->aim_x;
        } else if (me->state.b.s14) {
            me->flags.drawn = 0;
            me->steps++;
            if (me->steps == (short)1) {
                spawner.facing.all = me->facing.all;
                spawner.x = me->x;
                spawner.y = me->y;
                for (c2 = 0; c2 < 5; c2++)
                    sigma_piece((rand() & 0xF) - 8, (rand() & 7) - 8, &stage_frames[flame_set + 23 + c2]);
                sound_play(SND_BREAK);
            } else if (me->steps < (short)32) {
                spawner.x = me->x + ((rand() & 0x3F) - 32);
                spawner.y = me->y + ((rand() & 0x3F) - 32);
                object_spawn(&spawner, OBJ_EXPLOSION);
            } else {
                me->flags.spent = 0;
                me->state.all = 0;
                me->state.b.s15 = 1;
                me->hits = 33;
                me->steps = 0;
                obj->anim_step = 0;
                music_set_volume(0, 0x3E8);
                sigma_progress |= 0x20;
            }
        }
        if (me->hits <= (short)32)
            meter_draw(0x12C, 56, me->hits, 32, boss_bar_frame);
        sigma_flash(me, 0, 11);
        if (object_hurt_player(me) && me->state.b.s12) {
            me->state.b.s15 = 1;
            me->state.all &= ~0x1010;
            anim_goto(sigma_script, obj, 0x8004);
        }
    } else if (!((unsigned char)(sigma_progress & 0x40))) {
        if ((!obj->flags.spent) && obj->hits <= (short)0) {
            obj->flags.spent = 1;
            obj->state.all = 0x8000;
            player.type = XT_SCENE;
            player.anim_step = 0;
            x_posed = 0;
            anim_goto(sigma_script2, obj, 0x8009);
        }
        if (me->state.b.s15) {
            anim_run(sigma_script2, obj);
            switch (anim_cmd) {
            case 1:
                object_reset(me, obj, 0x7C, &stage_frames[beam_set], 33);
                me->weapon = 18;
                me->damage = 10;
                me->state.all &= ~0x8001;
                me->state.b.s0 = 1;
                me->steps = 0;
                body->flags.list_0 = 0;
                player.type = XT_SCRIPTED;
                player.anim_step = 0;
                script_keys = 0;
                script_keys2 = 0;
                obj->anim_step++;
                break;
            case 2:
                me->state.all &= ~0x8004;
                me->state.b.s2 = 1;
                me->steps = 0;
                me->aim_x = me->x;
                me->aim_y = me->y;
                music_play(1, 0);
                break;
            case 3:
                if (dialog_run(anim_args, anim_arg_2) & 0x8000) {
                    me->steps = 0;
                    obj->anim_step++;
                }
                break;
            case 4:
                me->state.all &= ~0x8002;
                me->state.b.s1 = 1;
                me->steps = 0;
                break;
            case 5:
                player.type = XT_PLAY;
                music_play(7, 0);
                break;
            case 6:
                me->state.all &= ~0x8008;
                me->state.b.s3 = 1;
                me->steps = 0;
                break;
            case 7:
                me->state.all &= ~0x8010;
                me->state.b.s4 = 1;
                me->steps = 0;
                break;
            case 8:
                me->state.all &= ~0x8020;
                me->state.b.s5 = 1;
                me->steps = 0;
                me->damage = 14;
                sound_play(SND_ROLLING);
                break;
            case 9:
                if ((rand() & 0xFF) < 0x50) {
                    me->state.all &= ~0x8040;
                    me->state.b.s6 = 1;
                    me->steps = 0;
                    me->weapon = 0;
                }
                break;
            case 10:
                me->state.all &= ~0x8080;
                me->state.b.s7 = 1;
                me->steps = 0;
                break;
            case 11:
                if (player.y > me->y) {
                    me->state.all &= ~0x8100;
                    me->state.b.s8 = 1;
                    me->steps = 0;
                } else {
                    anim_goto(sigma_script2, obj, 0x8003);
                }
                break;
            case 12:
                me->state.all &= ~0x8200;
                me->state.b.s9 = 1;
                me->steps = 0;
                me->aim_x = player.x;
                me->aim_y = player.y;
                break;
            case 13:
                me->state.all &= ~0xC000;
                me->state.b.s14 = 1;
                me->steps = 0;
                music_set_volume(0, 0x3E8);
                object_set_frame(me, &stage_frames[beam_set + 15]);
                player.type = XT_SCRIPTED;
                player.anim_step = 0;
                script_keys = 0;
                script_keys2 = 0;
                sound_play(SND_BIG_EXPLOSION);
                break;
            }
        }
        probe_dy = -16;
        probe_h = 16;
        probe_dx = -16;
        probe_w = 16;
        push_x = 0;
        push_y = 0;
        if (me->state.b.s0) {
            if (obj->range_left + 52 < player.x)
                script_keys = K_LEFT;
            else if (obj->range_left + 44 > player.x) {
                script_keys = K_RIGHT;
            } else {
                me->state.b.s0 = 0;
                me->state.b.s15 = 1;
                me->steps = 0;
                script_keys = 0;
                player.type = XT_SCENE;
                player.facing.all = 0;
                player.anim_step = 0;
                x_posed = 0;
            }
        } else if (me->state.b.s2) {
            me->flags.drawn = 1;
            if (me->steps < (short)32) {
                me->y = dword_1432FE[me->steps >> 1] + me->aim_y;
                me->facing.all = 0x80;
                object_set_frame(me, &stage_frames[beam_set]);
                me->steps++;
            } else {
                me->state.b.s2 = 0;
                me->state.b.s15 = 1;
                me->steps = 0;
            }
        } else if (me->state.b.s1) {
            me->steps++;
            if (me->steps < (short)2) {
                object_set_frame(me, &stage_frames[beam_set]);
                body->x = me->x;
                body->y = me->y;
                body->facing.all = me->facing.all;
                object_set_frame(body, &stage_frames[beam_set + 2]);
            } else if (me->steps < (short)64) {
                if ((unsigned char)(me->steps & 1))
                    body->x++;
                if (!((unsigned char)(me->steps & 2))) {
                    body->flags.drawn = 1;
                    if ((unsigned char)(me->steps & 1))
                        body->y--;
                    object_set_frame(body, &stage_frames[beam_set + 2]);
                } else {
                    body->flags.drawn = 0;
                }
                if (me->steps < (short)8)
                    object_set_frame(me, &stage_frames[beam_set + 1]);
                else if (me->steps < (short)12)
                    object_set_frame(me, &stage_frames[beam_set + 3]);
                else if (me->steps < (short)16) {
                    object_set_frame(me, &stage_frames[beam_set + 4]);
                    if (me->steps == (short)12)
                        sound_play(SND_SABER);
                } else if (me->steps < (short)18)
                    object_set_frame(me, &stage_frames[beam_set + 5]);
                else if (me->steps < (short)20)
                    object_set_frame(me, &stage_frames[beam_set + 6]);
                else
                    object_set_frame(me, &stage_frames[beam_set + 7]);
            } else {
                me->state.b.s1 = 0;
                me->state.b.s15 = 1;
                me->steps = 0;
                body->flags.drawn = 0;
            }
            if (me->hits > (short)32 && me->steps > (short)31) {
                me->hits = 1;
                sound_play(SND_ENERGY);
            } else if (me->hits < (short)32) {
                me->hits++;
                sound_play(SND_ENERGY);
            }
        } else if (me->state.b.s3) {
            object_face_player(me);
            me->steps++;
            if (me->steps < (short)4) {
                object_set_frame(me, &stage_frames[beam_set + 7]);
            } else {
                me->steps++;
                if (me->steps < (short)8) {
                    object_set_frame(me, &stage_frames[beam_set + 8]);
                } else {
                    me->steps++;
                    if (me->steps < (short)12) {
                        object_set_frame(me, &stage_frames[beam_set + 7]);
                    } else {
                        me->state.b.s3 = 0;
                        me->state.b.s15 = 1;
                        me->steps = 0;
                        random = rand() & 0xFF;
                        if (player.y - me->y < (-40) || random < 0x80)
                            anim_goto(sigma_script2, obj, 0x8002);
                        else if (random < 0xD0)
                            anim_goto(sigma_script2, obj, 0x8001);
                        else
                            anim_goto(sigma_script2, obj, 0x8005);
                    }
                }
            }
        } else if (me->state.b.s4) {
            push_x = (me->facing.b.left) ? (-8) : (8);
            me->speed_x = 0;
            land_hit = layer_render(me, 1, 1);
            me->x += push_x;
            me->y += push_y;
            object_set_frame(me, &stage_frames[beam_set + 12]);
            if ((unsigned short)(land_hit & MET_SIDE)) {
                me->state.all &= ~0x8010;
                me->state.b.s15 = 1;
                me->steps = 0;
                anim_goto(sigma_script2, obj, 0x8000);
            } else {
                random = me->x - player.x;
                if (((random < 0) ? (-random) : (random)) < 40) {
                    me->state.all &= ~0x8010;
                    me->state.b.s15 = 1;
                    me->steps = 0;
                }
            }
        } else if (me->state.b.s5) {
            me->steps++;
            if (me->steps < (short)4)
                object_set_frame(me, &stage_frames[beam_set + 13]);
            else if (me->steps < (short)8)
                object_set_frame(me, &stage_frames[beam_set + 10]);
            else if (me->steps < (short)16) {
                object_set_frame(me, &stage_frames[beam_set + 11]);
            } else {
                me->state.b.s5 = 0;
                me->state.b.s15 = 1;
                me->steps = 0;
                me->damage = 10;
            }
        } else if (me->state.b.s6) {
            object_face_player(me);
            object_set_frame(me, &stage_frames[beam_set + 9]);
            me->steps++;
            if (me->steps > (short)39) {
                me->state.b.s6 = 0;
                me->state.b.s15 = 1;
                me->steps = 0;
                me->weapon = 18;
            }
        } else if (me->state.b.s7) {
            if (me->steps <= (short)0) {
                push_x = (me->facing.b.left) ? (-8) : (8);
                push_y = -1;
                land_hit = layer_render(me, 1, 0);
                me->x += push_x;
                me->y += push_y;
                object_set_frame(me, &stage_frames[beam_set + 12]);
                if ((unsigned short)(land_hit & MET_SIDE))
                    me->steps++;
            } else if ((me->steps++) < (short)4) {
                object_set_frame(me, &stage_frames[beam_set + 14]);
            } else {
                me->state.b.s7 = 0;
                me->state.b.s15 = 1;
                me->steps = 0;
                if (me->facing.b.left)
                    me->facing.all = 0;
                else
                    me->facing.all = 0x80;
                object_set_frame(me, &stage_frames[beam_set + 12]);
            }
        } else if (me->state.b.s8) {
            if (me->steps <= (short)0) {
                push_x = (me->facing.b.left) ? (-8) : (8);
                push_y = 2;
                land_hit = layer_render(me, 1, 0);
                me->x += push_x;
                me->y += push_y;
                object_set_frame(me, &stage_frames[beam_set + 12]);
                if ((unsigned short)(land_hit & MET_FLOOR)) {
                    me->state.b.s8 = 0;
                    me->state.b.s15 = 1;
                    me->steps = 0;
                } else if ((unsigned short)(land_hit & MET_SIDE))
                    me->steps++;
            } else if ((me->steps++) < (short)4) {
                object_set_frame(me, &stage_frames[beam_set + 14]);
            } else {
                me->state.b.s8 = 0;
                me->state.b.s15 = 1;
                me->steps = 0;
                if (me->facing.b.left)
                    me->facing.all = 0;
                else
                    me->facing.all = 0x80;
                object_set_frame(me, &stage_frames[beam_set + 12]);
                anim_goto(sigma_script2, obj, 0x8004);
            }
        } else if (me->state.b.s9) {
            me->steps++;
            if (me->steps < (short)4)
                object_set_frame(me, &stage_frames[beam_set + 8]);
            else if (me->steps < (short)6) {
                object_set_frame(me, &stage_frames[beam_set + 7]);
                if (me->steps == (short)5) {
                    spawner.x = me->boxes[4];
                    spawner.y = me->boxes[5];
                    spawner.aim_x = me->aim_x;
                    spawner.aim_y = me->aim_y + 64;
                    object_spawn(&spawner, OBJ_SIGMA_SHOT);
                }
            } else if (me->steps < (short)10)
                object_set_frame(me, &stage_frames[beam_set + 8]);
            else if (me->steps < (short)12) {
                object_set_frame(me, &stage_frames[beam_set + 7]);
                if (me->steps == (short)11) {
                    spawner.x = me->boxes[4];
                    spawner.y = me->boxes[5];
                    spawner.aim_x = me->aim_x;
                    spawner.aim_y = me->aim_y + 32;
                    object_spawn(&spawner, OBJ_SIGMA_SHOT);
                }
            } else if (me->steps < (short)16)
                object_set_frame(me, &stage_frames[beam_set + 8]);
            else if (me->steps < (short)18) {
                object_set_frame(me, &stage_frames[beam_set + 7]);
                if (me->steps == (short)17) {
                    spawner.x = me->boxes[4];
                    spawner.y = me->boxes[5];
                    spawner.aim_x = me->aim_x;
                    spawner.aim_y = me->aim_y;
                    object_spawn(&spawner, OBJ_SIGMA_SHOT);
                }
            } else if (me->steps < (short)22)
                object_set_frame(me, &stage_frames[beam_set + 8]);
            else if (me->steps < (short)24) {
                object_set_frame(me, &stage_frames[beam_set + 7]);
                if (me->steps == (short)23) {
                    spawner.x = me->boxes[4];
                    spawner.y = me->boxes[5];
                    spawner.aim_x = me->aim_x;
                    spawner.aim_y = me->aim_y - 20;
                    object_spawn(&spawner, OBJ_SIGMA_SHOT);
                }
            } else if (me->steps < (short)28)
                object_set_frame(me, &stage_frames[beam_set + 8]);
            else if (me->steps < (short)30) {
                object_set_frame(me, &stage_frames[beam_set + 7]);
                if (me->steps == (short)29) {
                    spawner.x = me->boxes[4];
                    spawner.y = me->boxes[5];
                    spawner.aim_x = me->aim_x;
                    spawner.aim_y = me->aim_y - 40;
                    object_spawn(&spawner, OBJ_SIGMA_SHOT);
                }
            } else {
                me->state.b.s9 = 0;
                me->state.b.s15 = 1;
                me->steps = 0;
            }
        } else if (me->state.b.s14) {
            if (obj->range_left + 52 < player.x)
                script_keys = K_LEFT;
            else if (obj->range_left + 44 > player.x) {
                script_keys = K_RIGHT;
            } else {
                script_keys = 0;
                player.type = XT_SCENE;
                player.facing.all = 0;
                player.anim_step = 0;
                x_posed = 0;
            }
            if (me->steps < (short)96) {
                spawner.x = me->x + ((rand() & 0x7F) - 64);
                spawner.y = me->y + ((rand() & 0x3F) - 32);
                object_spawn(&spawner, OBJ_EXPLOSION);
            }
            if (me->steps > (short)63 && me->steps < (short)96)
                light_next = (95 - me->steps >> 1) + 32;
            else if (me->steps == (short)96) {
                palette_set_band(type_bands[scratch].first + 5, type_bands[scratch].count, 3);
                palette_set_band(type_bands[scratch].first + 10, type_bands[scratch].count + 1, 3);
                palette_set_band(0x28, 4, 3);
                palette_set_band(0x29, 5, 3);
                palette_set_band(0x2A, 6, 3);
                palette_set_band(0x2B, 7, 3);
                me->x = obj->range_left + 143;
                me->y = obj->check_top + 44;
                me->facing.all = 0;
                object_set_frame(me, &stage_frames[spike_set + 43]);
                base->flags.drawn = 1;
                base->x = obj->range_left + 143;
                base->y = obj->check_bottom + 6;
                base->facing.all = 0;
                object_set_frame(base, &stage_frames[spike_set + 47]);
                FLAGS_LOW(hands[0]) |= F_SOLID | F_DRAWN;
                hands[0]->facing.all = 0;
                *((unsigned short *)hands[0]->_0d) = 16;
                hands[0]->x = obj->range_left + 44 + dword_14333E[*((unsigned short *)hands[0]->_0d)][0];
                hands[0]->y = obj->check_top + 96 + dword_143342[*((unsigned short *)hands[0]->_0d)][0];
                object_set_frame(hands[0], &stage_frames[spike_set]);
                FLAGS_LOW(hands[1]) |= F_SOLID | F_DRAWN;
                hands[1]->facing.all = 0;
                *((unsigned short *)hands[1]->_0d) = 16;
                hands[1]->x = obj->range_right - 45 + dword_14333E[*((unsigned short *)hands[1]->_0d)][0];
                hands[1]->y = obj->check_top + 96 + dword_143342[*((unsigned short *)hands[1]->_0d)][0];
                object_set_frame(hands[1], &stage_frames[spike_set]);
            } else if (me->steps >= (short)112 && me->steps < (short)144)
                light_next = (me->steps - 112 >> 1) + 32;
            else if (me->steps > (short)143) {
                light_next = 15;
                me->flags.spent = 0;
                me->state.all = 0;
                me->state.b.s15 = 1;
                me->hits = 33;
                me->steps = 0;
                obj->anim_step = 0;
                music_set_volume(0, 0x3E8);
                sigma_progress |= 0x40;
            }
            me->steps++;
        }
        if (me->hits <= (short)32)
            meter_draw(0x12C, 56, me->hits, 32, boss_bar_frame);
        sigma_flash(me, 3, 14);
        object_hurt_player(me);
    } else if (!((unsigned char)(sigma_progress & 0x80))) {
        if (obj->hits <= (short)0) {
            obj->state.all = 0;
            obj->steps = 0;
            player.type = XT_SCENE;
            player.anim_step = 0;
            x_posed = 0;
            sigma_progress |= 0x80;
        }
        if (me->state.b.s15) {
            anim_run(sigma_script3, obj);
            switch (anim_cmd) {
            case 1:
                me->weapon = 19;
                me->damage = 10;
                me->steps = 0;
                hands[0]->state.all = 0;
                hands[0]->damage = 8;
                hands[1]->state.all = 0;
                hands[1]->damage = 8;
                break;
            case 2:
                me->state.all &= ~0x8002;
                me->state.b.s1 = 1;
                me->steps = 0;
                music_play(5, 1);
                break;
            case 3:
                me->state.all &= ~0x8001;
                me->state.b.s0 = 1;
                me->steps = 0;
                break;
            case 4:
                player.type = XT_PLAY;
                music_play(6, 0);
                break;
            case 5:
                random = rand() & 0xFF;
                if (random < 1)
                    anim_goto(sigma_script3, obj, 0x8001);
                else if (random < 2)
                    anim_goto(sigma_script3, obj, 0x8002);
                break;
            case 6:
                me->state.all &= ~0x8004;
                me->state.b.s2 = 1;
                me->steps = 0;
                break;
            case 7:
                me->state.all &= ~0x8008;
                me->state.b.s3 = 1;
                me->steps = 0;
                me->timer = (unsigned short)(rand() & 1);
                break;
            case 9:
                me->state.all &= ~0x8010;
                me->state.b.s4 = 1;
                me->steps = 0;
                me->timer = (unsigned short)(rand() & 1);
                break;
            }
        }
        probe_dy = -16;
        probe_h = 16;
        probe_dx = -16;
        probe_w = 16;
        push_x = 0;
        push_y = 0;
        if (me->state.b.s1) {
            if (base->y > me->y) {
                base->y--;
                object_set_frame(base, &stage_frames[spike_set + 47]);
            } else {
                me->steps++;
                if (me->steps < (short)16) {
                    object_set_frame(me, &stage_frames[spike_set + 43 + (me->steps >> 2)]);
                    if (me->steps == (short)12)
                        sound_play(SND_LIGHTNING);
                } else if (me->steps == (short)17) {
                    palette_set_band(type_bands[scratch].first + 6, type_bands[scratch].count, 3);
                    palette_set_band(0x2C, 4, 3);
                    palette_set_band(0x2D, 5, 3);
                    palette_set_band(0x2E, 6, 3);
                    palette_set_band(0x2F, 7, 3);
                } else if (me->steps == (short)33) {
                    palette_set_band(type_bands[scratch].first + 7, type_bands[scratch].count, 3);
                    palette_set_band(0x34, 4, 3);
                    palette_set_band(0x35, 5, 3);
                    palette_set_band(0x36, 6, 3);
                    palette_set_band(0x37, 7, 3);
                } else if (me->steps == (short)49) {
                    palette_set_band(type_bands[scratch].first + 8, type_bands[scratch].count, 3);
                    palette_set_band(0x38, 4, 3);
                    palette_set_band(0x39, 5, 3);
                    palette_set_band(0x3A, 6, 3);
                    palette_set_band(0x3B, 7, 3);
                } else if (me->steps == (short)65) {
                    palette_set_band(type_bands[scratch].first + 9, type_bands[scratch].count, 3);
                    palette_set_band(0x3C, 4, 3);
                    palette_set_band(0x3D, 5, 3);
                    palette_set_band(0x3E, 6, 3);
                    palette_set_band(0x3F, 7, 3);
                } else if (me->steps > (short)79) {
                    me->state.all &= ~0x8002;
                    me->state.b.s15 = 1;
                    me->steps = 0;
                }
            }
        } else if (me->state.b.s0) {
            me->steps++;
            if (me->steps >= (short)2 && me->steps >= (short)64) {
                me->state.all &= ~0x8001;
                me->state.b.s15 = 1;
                me->steps = 0;
            }
            if (me->hits > (short)32 && me->steps > (short)31) {
                me->hits = 1;
                sound_play(SND_ENERGY);
            } else if (me->hits < (short)32) {
                me->hits++;
                sound_play(SND_ENERGY);
            }
        } else if (me->state.b.s2) {
            if ((unsigned char)(me->steps & 2))
                object_set_frame(me, &stage_frames[spike_set + 46]);
            else
                object_set_frame(me, &stage_frames[spike_set + 43]);
            me->steps++;
            if (me->steps > (short)31) {
                me->state.all &= ~0x8004;
                me->state.b.s15 = 1;
                me->steps = 0;
            }
        } else if (me->state.b.s3) {
            me->steps++;
            if (me->steps < (short)114) {
                if ((unsigned char)(me->steps & 1)) {
                    spawner.x = me->boxes[4];
                    spawner.y = me->boxes[5];
                    spawner.aim_x = ((me->steps >> 1) - 28) * 3;
                    if (me->timer)
                        spawner.aim_x = -spawner.aim_x;
                    spawner.aim_y = obj->check_bottom;
                    object_spawn(&spawner, OBJ_WOLF_SIGMA_FLAME);
                }
            } else {
                me->state.all &= ~0x8008;
                me->state.b.s15 = 1;
                me->steps = 0;
            }
        } else if (me->state.b.s4) {
            if (me->steps < (short)65) {
                if (!((unsigned char)(me->steps & 7))) {
                    spawner.x = me->boxes[4];
                    spawner.y = me->boxes[5];
                    spawner.aim_x = (me->steps >> 1 << 3) - 128;
                    if (me->timer)
                        spawner.aim_x = -spawner.aim_x;
                    spawner.aim_y = obj->check_bottom;
                    object_spawn(&spawner, OBJ_WOLF_SIGMA_SHOT);
                }
                me->steps++;
            } else {
                me->state.all &= ~0x8010;
                me->state.b.s15 = 1;
                me->steps = 0;
            }
        }
        for (c1 = 0; c1 < 2; c1++) {
            object_save_box(hands[c1]);
            if (hands[c1]->state.b.s8) {
                if (hands[c1]->wreck_time < 12) {
                    object_set_frame(hands[c1], &stage_frames[spike_set + (hands[c1]->wreck_time >> 2)]);
                    hands[c1]->wreck_time++;
                } else {
                    hands[c1]->x += hands[c1]->aim_x;
                    hands[c1]->y += hands[c1]->aim_y;
                    object_step(hands[c1]);
                    object_set_frame(hands[c1], &stage_frames[spike_set + 2]);
                    if ((--hands[c1]->steps) <= (short)0) {
                        hands[c1]->state.b.s8 = 0;
                        hands[c1]->state.b.s9 = 1;
                    }
                }
            } else if (hands[c1]->state.b.s9) {
                if ((--hands[c1]->steps) > (-32))
                    object_set_frame(hands[c1], &stage_frames[spike_set + 2]);
                else if (hands[c1]->timer > (short)0) {
                    hands[c1]->x -= hands[c1]->aim_x;
                    hands[c1]->y -= hands[c1]->aim_y;
                    object_step_back(hands[c1]);
                    object_set_frame(hands[c1], &stage_frames[spike_set + 2]);
                    hands[c1]->timer--;
                } else {
                    hands[c1]->state.b.s9 = 0;
                    hands[c1]->state.b.s10 = 1;
                    hands[c1]->steps = 11;
                }
            } else if (hands[c1]->state.b.s10) {
                if ((++hands[c1]->steps) < (short)12)
                    object_set_frame(hands[c1], &stage_frames[(hands[c1]->steps >> 2) + spike_set]);
                else if (hands[c1]->steps == (short)12) {
                    spawner.x = hands[c1]->boxes[6];
                    spawner.y = hands[c1]->boxes[7];
                    spawner.aim_y = obj->check_top;
                    object_spawn(&spawner, OBJ_WOLF_HAND_BEAM_UP);
                    spawner.x = hands[c1]->boxes[4];
                    spawner.y = hands[c1]->boxes[5];
                    spawner.aim_y = obj->check_bottom + 1;
                    object_spawn(&spawner, OBJ_WOLF_HAND_BEAM_DOWN);
                } else if (hands[c1]->steps > (short)63) {
                    hands[c1]->state.b.s10 = 0;
                    hands[c1]->steps = 0;
                }
            } else {
                if (!c1) {
                    *((unsigned short *)hands[c1]->_0d) = (*((unsigned short *)hands[c1]->_0d)) - 1 & 0x3F;
                    hands[c1]->x = obj->range_left + 44 + dword_14333E[*((unsigned short *)hands[c1]->_0d)][0];
                } else {
                    *((unsigned short *)hands[c1]->_0d) = (*((unsigned short *)hands[c1]->_0d)) + 1 & 0x3F;
                    hands[c1]->x = obj->range_right - 45 + dword_14333E[*((unsigned short *)hands[c1]->_0d)][0];
                }
                hands[c1]->y = obj->check_top + 96 + dword_143342[*((unsigned short *)hands[c1]->_0d)][0];
                object_set_frame(hands[c1], &stage_frames[spike_set]);
                random = rand() & 0xFF;
                if (player.type != XT_PLAY)
                    random = 0xFF;
                if (random < 1) {
                    hands[c1]->state.b.s8 = 1;
                    hands[c1]->wreck_time = 0;
                    object_aim_at(hands[c1], player.x, player.y, 10);
                    hands[c1]->timer = hands[c1]->steps;
                } else if (random < 3) {
                    hands[c1]->state.b.s10 = 1;
                    hands[c1]->steps = 0;
                }
            }
            hands[c1]->speed_x = hands[c1]->left - hands[c1]->last_left;
            hands[c1]->speed_y = hands[c1]->top - hands[c1]->last_top;
            hands[c1]->last_speed_x = hands[c1]->speed_x;
            if (player.bottom > hands[c1]->last_top)
                object_hurt_player(hands[c1]);
        }
        if (me->hits <= (short)32)
            meter_draw(0x12C, 56, me->hits, 32, boss_bar_frame);
        sigma_flash(me, 9, 11);
        object_hurt_player(me);
    } else if (!obj->flags.spent) {
        obj->wreck_time = 0;
        obj->flags.spent = 1;
        music_set_volume(0, 0x3E8);
    } else if (obj->wreck_time < 188) {
        if (obj->wreck_time > 95) {
            push_x = 0;
            push_y = 0;
            obj->speed_x = 0;
            land_hit = layer_render(obj, 1, 1);
            obj->x += push_x;
            obj->y += push_y;
            object_set_frame(obj, &stage_frames[spike_set + 46]);
            body->x = obj->x;
            body->y = obj->y;
            object_set_frame(body, &stage_frames[spike_set + 47]);
        }
        if ((me->wreck_time & 3) == 3) {
            spawner.x = me->x + ((rand() & 0x3F) - 32);
            spawner.y = me->y + ((rand() & 0x3F) - 32);
            object_spawn(&spawner, OBJ_EXPLOSION);
        }
        for (c0 = 0; 2 > c0; c0++) {
            push_x = 0;
            push_y = 0;
            hands[c0]->speed_x = 0;
            land_hit = layer_render(hands[c0], 1, 1);
            hands[c0]->x += push_x;
            hands[c0]->y += push_y;
            object_set_frame(hands[c0], &stage_frames[spike_set]);
            if (((unsigned short)(land_hit & MET_FLOOR)) && (me->wreck_time & 3) == c0) {
                spawner.x = hands[c0]->x + ((rand() & 0x3F) - 32);
                spawner.y = (rand() & 0x3F) - 32 + hands[c0]->y;
                object_spawn(&spawner, OBJ_EXPLOSION);
            }
        }
        me->wreck_time++;
    } else if (obj->wreck_time < 189) {
        FLAGS(hands[0]) = 0;
        FLAGS(hands[1]) = 0;
        dialog_run(0x13, 0);
        sound_play(SND_BIG_EXPLOSION);
        obj->wreck_time++;
    } else if (obj->wreck_time < 192) {
        if ((obj->wreck_time & 3) == 3) {
            spawner.x = obj->x + ((rand() & 0x3F) - 32);
            spawner.y = obj->y + ((rand() & 0x3F) - 32);
            object_spawn(&spawner, OBJ_EXPLOSION);
        }
        me->wreck_time++;
        if (me->wreck_time > 191)
            me->wreck_time = 190;
        if (dialog_run(0x13, 1) & 0x8000)
            me->wreck_time = 192;
    } else if (obj->wreck_time < 224) {
        if ((unsigned char)(obj->wreck_time & 1)) {
            spawner.x = obj->x + ((rand() & 0x7F) - 64);
            spawner.y = obj->y + ((rand() & 0x3F) - 32);
            object_spawn(&spawner, OBJ_EXPLOSION);
        }
        light_next = (223 - me->wreck_time >> 1) + 32;
        me->wreck_time++;
    } else {
        for (c4 = 0; c4 < type_slots[obj->type]; c4++) {
            FLAGS(&obj[c4]) = 0;
            obj[c4].state.all = 0;
        }
        stages_done_high |= 0x10;
        player.type = XT_BEAM_OUT_WALK;
        player.anim_step = 1;
    }
}
