/* Rangda bangda. */
#include "enemy.h"

extern struct { unsigned short first, count; } type_bands[]; /* per type: palette_set_band's arguments */
extern int rangda_colors;               /* which of its palettes */
extern unsigned short x_posed;          /* X has his talking pose, set once a scene */
extern unsigned short anim_cmd;         /* anim_run's command: 0x8000 more; then part, frame, dx */
extern short anim_args;                 /* anim_run's command's arguments (words) */
extern char aim_directions[];           /* 16 moves at speed 2, x and y dwords */
extern unsigned short camera_free;      /* (word) 0 while a fight holds the camera */
extern unsigned short camera_sliding;   /* (word) set while it slides there */
extern int stages_done;                 /* a bit per stage beaten (0: the intro) */
extern int scratch, spit_set, light_next, probe_dy, probe_h;
extern char rangda_bangda_script[], aim_directions_y[], boss_bar_frame[];
extern unsigned short anim_arg_3, camera_free_y;
extern short anim_arg_2, anim_arg_4;
extern void palette_set_band(int band, int count, short set);
extern void map_copy_area(int x, int y, int w, int h, int to_x, int to_y, int layer);
extern void music_set_volume(int volume, int ms);
extern void anim_goto(struct anim_step *script, struct object *obj, unsigned short label);
extern void anim_run(struct anim_step *script, struct object *obj);
extern void anim_call(struct anim_step *script, struct object *obj, unsigned short label);
extern void object_aim_at(struct object *obj, int x, int y, short speed);
extern short object_aim_dir(struct object *obj, int x, int y);
extern void music_play(int song, int loops), music_stop(void), music_set_volume(int volume, int ms);
extern void meter_draw(int x, int y, int units, int max, struct frame *icon);
extern short object_hurt_player(struct object *obj);
extern void object_reset(struct object *obj, struct object *spot, int type, struct frame *frame, int hits);
extern void rangda_pieces(void);
extern void rangda_flash(struct object *obj);

/* the part's colours, white while it's hit */
void rangda_flash(struct object *obj)
{
    long n;
    long n2;
    long type;

    if (obj->flags.hurt && ((unsigned short)obj->count)) {
        if (!(AS_INT(obj->count) & 0x2)) {
            type = obj->type;
            scratch = type;
            palette_set_band(type_bands[type].first + rangda_colors, type_bands[type].count, 3);
        } else {
            n = type_bands[obj->type].count << 4;
            n2 = n;
            do {
                palette_set_color(n2, 63, 63, 63);
                n2++;
            } while (n2 != n + 16);
        }
    }
}

/* eight pieces */
void rangda_pieces(void)
{
    long i;

    spawner.facing.all = 0;
    for (i = 0; i < 8; i++) {
        spawner.frame = &stage_frames[spit_set + 12 + (rand() & 3)];
        spawner.aim_x = (rand() & 0xC) - 6;
        spawner.aim_y = (rand() & 7) - 5;
        object_spawn(&spawner, OBJ_DEBRIS_FALLING);
    }
    sound_play(SND_HIT_BOSS);
}

/* NOT YET MATCHING: 29 of 1285 instructions differ. */
void enemy_79_rangda_bangda(struct object *obj)
{
    struct object *wall[4];
    struct object *side[2];
    long n;
    long dir;
    long i;
    long random;
    long total;
    struct object *me;

    me = obj;
    for (n = 0; n < 2; n++)
        side[n] = &obj[n + 1];
    for (n = 0; n < 4; n++)
        wall[n] = &obj[n + 3];
    if (!me->flags.on_screen) {
        if (player.x > obj->range_left && (!camera_sliding)) {
            scratch = obj->type;
            palette_set_band(-1, type_bands[scratch].count, 3);
            palette_set_band(type_bands[scratch].first + 6, type_bands[scratch].count + 1, 3);
            object_reset(me, obj, 0x79, &stage_frames[spit_set], 33);
            FLAGS_LOW(me) |= F_DRAWN | F_ON_SCREEN;
            me->state.all = 0;
            *((unsigned char *)(((char *)(&me->state)) + 1)) |= 0xC0;
            me->weapon = 7;
            me->damage = 6;
            me->x = obj->spawn_x & 0xFFFFFFF0;
            me->y = obj->spawn_y;
            me->facing.all = 0;
            object_set_frame(me, &stage_frames[spit_set + 3]);
            side[0]->type = 0x79;
            FLAGS_LOW(side[0]) |= F_DRAWN | F_ON_SCREEN;
            side[0]->state.all = 0;
            side[0]->weapon = 7;
            side[0]->hits = 0;
            side[0]->damage = 6;
            side[0]->count = 0;
            side[0]->flags.spent = 1;
            side[0]->x = (obj->spawn_x & 0xFFFFFFF0) - 60;
            side[0]->y = obj->spawn_y - 44;
            side[0]->facing.all = 0;
            object_set_frame(side[0], &stage_frames[spit_set]);
            side[1]->type = 0x79;
            FLAGS_LOW(side[1]) |= F_DRAWN | F_ON_SCREEN;
            side[1]->state.all = 0;
            side[1]->weapon = 7;
            side[1]->hits = 0;
            side[1]->count = 0;
            side[1]->damage = 6;
            side[1]->flags.spent = 1;
            side[1]->x = (obj->spawn_x & 0xFFFFFFF0) + 60;
            side[1]->y = obj->spawn_y - 44;
            side[1]->facing.all = 0;
            object_set_frame(side[1], &stage_frames[spit_set]);
            wall[0]->type = 0x79;
            FLAGS(wall[0]) = 0;
            wall[0]->state.all = 0;
            wall[0]->x = obj->range_left - 96;
            wall[0]->y = obj->check_top;
            wall[0]->facing.all = 0;
            wall[0]->right = obj->range_left + 95;
            wall[1]->type = 0x79;
            FLAGS(wall[1]) = 0;
            wall[1]->state.all = 0;
            wall[1]->x = obj->range_left - 96;
            wall[1]->y = obj->check_top + 80;
            wall[1]->facing.all = 0;
            wall[2]->type = 0x79;
            FLAGS(wall[2]) = 0;
            wall[2]->state.all = 0;
            wall[2]->x = obj->range_right + 96;
            wall[2]->y = obj->check_top;
            wall[2]->facing.all = 0x80;
            wall[2]->left = obj->range_right - 95;
            wall[3]->type = 0x79;
            FLAGS(wall[3]) = 0;
            wall[3]->state.all = 0;
            wall[3]->x = obj->range_right + 96;
            wall[3]->y = obj->check_top + 80;
            wall[3]->facing.all = 0x80;
            camera_free = 0;
            camera_free_y = 0;
        }
    } else if (me->hits > (short)0 || side[0]->hits > (short)0 || side[1]->hits > (short)0) {
        if (me->hits <= (short)0 && me->flags.hurt && (!me->state.b.s14)) {
            FLAGS_LOW(me) &= ~(F_SHOOTABLE | F_DRAWN | F_HURT);
            me->state.b.s14 = 1;
            me->count = 0;
            scratch = obj->type;
            palette_set_band(type_bands[scratch].first + rangda_colors, type_bands[scratch].count, 3);
            spawner.x = me->x;
            spawner.y = me->y;
            rangda_pieces();
            *((unsigned char *)(&me->state)) = 0;
            *((unsigned char *)(((char *)(&me->state)) + 1)) &= 0x40;
            me->state.b.s15 = 1;
            anim_goto(rangda_bangda_script, obj, 0x8007);
        }
        if (side[0]->hits <= (short)0 && side[0]->flags.hurt && (!side[0]->flags.spent)) {
            FLAGS_LOW(side[0]) &= ~(F_SHOOTABLE | F_DRAWN | F_SPENT | F_HURT);
            side[0]->flags.spent = 1;
            side[0]->count = 0;
            scratch = obj->type;
            palette_set_band(type_bands[scratch].first + rangda_colors, type_bands[scratch].count, 3);
            spawner.x = side[0]->x;
            spawner.y = side[0]->y;
            rangda_pieces();
            *((unsigned char *)(&me->state)) = 0;
            *((unsigned char *)(((char *)(&me->state)) + 1)) &= 0x40;
            me->state.b.s15 = 1;
            anim_goto(rangda_bangda_script, obj, 0x8000);
        }
        if (side[1]->hits <= (short)0 && side[1]->flags.hurt && (!side[1]->flags.spent)) {
            FLAGS_LOW(side[1]) &= ~(F_SHOOTABLE | F_DRAWN | F_SPENT | F_HURT);
            side[1]->flags.spent = 1;
            side[1]->count = 0;
            scratch = obj->type;
            palette_set_band(type_bands[scratch].first + rangda_colors, type_bands[scratch].count, 3);
            spawner.x = side[1]->x;
            spawner.y = side[1]->y;
            rangda_pieces();
            *((unsigned char *)(&me->state)) = 0;
            *((unsigned char *)(((char *)(&me->state)) + 1)) &= 0x40;
            me->state.b.s15 = 1;
            anim_goto(rangda_bangda_script, obj, 0x8000);
        }
        if (me->state.b.s15) {
            anim_run(rangda_bangda_script, obj);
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
                me->state.all &= ~0x8001;
                me->state.b.s0 = 1;
                me->steps = 0;
                break;
            case 3:
                me->state.all &= ~0x8002;
                me->state.b.s1 = 1;
                me->steps = 0;
                break;
            case 4:
                player.type = XT_PLAY;
                music_play(7, 0);
                break;
            case 5:
                if (side[0]->hits <= (short)0 && side[1]->hits <= (short)0)
                    random = 0xA0;
                else if (me->hits <= (short)0)
                    random = rand() % 0xA0;
                else
                    random = rand() & 0xFF;
                if (random < 32)
                    anim_call(rangda_bangda_script, obj, 0x8001);
                else if (random < 80)
                    anim_call(rangda_bangda_script, obj, 0x8002);
                else if (random < 0x70)
                    anim_call(rangda_bangda_script, obj, 0x8003);
                else if (random < 0xA0)
                    anim_call(rangda_bangda_script, obj, 0x8004);
                else
                    anim_call(rangda_bangda_script, obj, 0x8005);
                break;
            case 6:
                me->state.all &= ~0x8004;
                me->state.b.s2 = 1;
                me->steps = 0;
                if (side[1]->hits <= (short)0)
                    me->timer = 0;
                else if (side[0]->hits <= (short)0)
                    me->timer = 1;
                else
                    me->timer = (unsigned short)(rand() & 1);
                object_set_frame(side[me->timer], &stage_frames[spit_set + 1]);
                scratch = obj->type;
                palette_set_band(anim_args + type_bands[scratch].first + 3, type_bands[scratch].count,
                        1);
                rangda_colors = anim_args + 3;
                break;
            case 7:
                me->state.all &= ~0x8008;
                me->state.b.s3 = 1;
                me->steps = 0;
                side[me->timer]->flags.shootable = 0;
                object_set_frame(side[me->timer], &stage_frames[spit_set + 1]);
                break;
            case 8:
                me->state.all &= ~0x8010;
                me->state.b.s4 = 1;
                object_aim_at(side[me->timer], (anim_args & rand()) - anim_arg_2 + player.x,
                        (anim_args & rand()) - anim_arg_2 + player.y, anim_arg_3);
                side[me->timer]->timer = side[me->timer]->steps;
                side[me->timer]->wreck_time = anim_arg_4;
                break;
            case 9:
                me->state.all &= ~0x8020;
                me->state.b.s5 = 1;
                me->steps = 0;
                dir = object_aim_dir(side[me->timer], player.x, player.y);
                n = dir - 1;
                if (anim_args == (short)1) {
                    n = rand() % 3;
                    n += dir - 2;
                } else if (anim_args == (short)2) {
                    n = rand() & 1;
                    n += dir - 2;
                }
                side[me->timer]->steps = n & 0xF;
                side[me->timer]->timer = anim_args;
                side[me->timer]->wreck_time = anim_arg_2;
                break;
            case 10:
                me->state.all &= ~0x8040;
                me->state.b.s6 = 1;
                me->steps = 0;
                object_set_frame(me, &stage_frames[spit_set + 4]);
                break;
            case 11:
                me->state.all &= ~0x8080;
                me->state.b.s7 = 1;
                me->steps = 0;
                me->flags.shootable = 0;
                me->x = obj->spawn_x & 0xFFFFFFF0;
                break;
            case 12:
                *((unsigned char *)(((char *)(&me->state)) + 1)) &= ~0x81;
                me->state.b.s8 = 1;
                if ((unsigned char)(rand() & 1))
                    me->aim_x = 4;
                else
                    me->aim_x = -4;
                me->aim_y = -4;
                me->steps = 0;
                break;
            case 13:
                *((unsigned char *)(((char *)(&me->state)) + 1)) &= ~0x82;
                me->state.b.s9 = 1;
                me->steps = 0;
                FLAGS_LOW(wall[0]) |= F_SOLID | F_DRAWN;
                FLAGS_LOW(wall[1]) |= F_SOLID | F_DRAWN;
                FLAGS_LOW(wall[2]) |= F_SOLID | F_DRAWN;
                FLAGS_LOW(wall[3]) |= F_SOLID | F_DRAWN;
                break;
            case 14:
                if (side[0]->hits > (short)0 || side[1]->hits > (short)0) {
                    *((unsigned char *)(((char *)(&me->state)) + 1)) &= ~0x84;
                    me->state.b.s10 = 1;
                    me->steps = 0;
                } else {
                    anim_goto(rangda_bangda_script, obj, 0x8006);
                }
                break;
            }
        }
        probe_dy = -12;
        probe_h = 12;
        push_x = 0;
        push_y = 0;
        if (me->state.b.s0) {
            scratch = obj->type;
            me->steps++;
            if (me->steps < (short)4) {
                palette_set_band(57, 3, 1);
                palette_set_band(type_bands[scratch].first, type_bands[scratch].count, 1);
            } else if (me->steps < (short)8) {
                palette_set_band(58, 3, 1);
                palette_set_band(type_bands[scratch].first + 1, type_bands[scratch].count, 1);
            } else if (me->steps < (short)12) {
                palette_set_band(59, 3, 1);
                palette_set_band(type_bands[scratch].first + 2, type_bands[scratch].count, 1);
            } else if (me->steps < (short)16) {
                palette_set_band(60, 3, 1);
                palette_set_band(type_bands[scratch].first + 5, type_bands[scratch].count, 1);
                rangda_colors = 5;
            } else {
                me->state.b.s0 = 0;
                me->state.b.s15 = 1;
            }
        } else if (me->state.b.s1) {
            me->steps++;
            if (me->steps > (short)63) {
                me->state.b.s1 = 0;
                me->state.b.s15 = 1;
                player.type = XT_PLAY;
                me->state.b.s14 = 0;
                side[0]->flags.spent = 0;
                side[1]->flags.spent = 0;
            }
            if (me->hits > (short)32 && me->steps > (short)7) {
                me->hits = 1;
                sound_play(SND_ENERGY);
            } else if (me->hits < (short)12) {
                me->hits++;
                sound_play(SND_ENERGY);
            } else if (side[0]->hits < (short)10) {
                side[0]->hits++;
                sound_play(SND_ENERGY);
            } else if (side[1]->hits < (short)10) {
                side[1]->hits++;
                sound_play(SND_ENERGY);
            }
        } else if (me->state.b.s2) {
            me->steps++;
            if (me->steps < (short)8)
                object_set_frame(side[me->timer], &stage_frames[spit_set + 1]);
            else if (me->steps < (short)16) {
                object_set_frame(side[me->timer], &stage_frames[spit_set + 2]);
            } else {
                me->state.b.s2 = 0;
                me->state.b.s15 = 1;
                side[me->timer]->flags.shootable = 1;
            }
        } else if (me->state.b.s3) {
            me->steps++;
            if (me->steps < (short)8)
                object_set_frame(side[me->timer], &stage_frames[spit_set + 1]);
            else if (me->steps < (short)16) {
                object_set_frame(side[me->timer], &stage_frames[spit_set]);
            } else {
                me->state.b.s3 = 0;
                me->state.b.s15 = 1;
                side[me->timer]->count = 0;
                scratch = obj->type;
                palette_set_band(type_bands[scratch].first + rangda_colors, type_bands[scratch].count,
                        3);
            }
        } else if (me->state.b.s4) {
            if (side[me->timer]->steps > (short)0) {
                side[me->timer]->x += side[me->timer]->aim_x;
                side[me->timer]->y += side[me->timer]->aim_y;
                side[me->timer]->steps--;
            } else if (side[me->timer]->wreck_time > 0)
                side[me->timer]->wreck_time--;
            else if (side[me->timer]->timer > (short)0) {
                side[me->timer]->x -= side[me->timer]->aim_x;
                side[me->timer]->y -= side[me->timer]->aim_y;
                side[me->timer]->timer--;
            } else {
                me->state.b.s4 = 0;
                me->state.b.s15 = 1;
                if (me->timer == (short)0)
                    side[0]->x = (obj->spawn_x & 0xFFFFFFF0) - 60;
                else
                    side[1]->x = (obj->spawn_x & 0xFFFFFFF0) + 60;
                side[me->timer]->y = obj->spawn_y - 44;
            }
            object_set_frame(side[me->timer], side[me->timer]->frame);
        } else if (me->state.b.s5) {
            me->steps++;
            if (me->steps == (short)4) {
                spawner.x = side[me->timer]->x;
                spawner.y = side[me->timer]->y;
                for (i = 0; i < side[me->timer]->timer; i++) {
                    spawner.aim_x = (*((int *)(aim_directions + side[me->timer]->steps * 8))) * 5;
                    spawner.aim_y = (*((int *)(aim_directions_y + side[me->timer]->steps * 8))) * 5;
                    object_spawn(&spawner, OBJ_RANGDA_SHOT);
                    side[me->timer]->steps = (unsigned short)(side[me->timer]->steps + 1 & 0xF);
                }
            } else if (me->steps >= side[me->timer]->wreck_time) {
                me->state.b.s5 = 0;
                me->state.b.s15 = 1;
            }
        } else if (me->state.b.s6) {
            me->steps++;
            if (me->steps < (short)6)
                object_set_frame(obj, &stage_frames[spit_set + 4]);
            else if (me->steps < (short)12)
                object_set_frame(me, &stage_frames[spit_set + 5]);
            else if (me->steps < (short)18)
                object_set_frame(me, &stage_frames[spit_set + 6]);
            else if (me->steps < (short)20)
                object_set_frame(me, &stage_frames[spit_set + 5]);
            else if (me->steps < (short)26) {
                me->y += 2;
                object_set_frame(me, &stage_frames[spit_set + 6]);
            } else if (me->steps < (short)28) {
                me->flags.shootable = 1;
                object_set_frame(me, &stage_frames[spit_set + 7]);
            } else if (me->steps < (short)30) {
                object_set_frame(me, &stage_frames[spit_set + 8]);
            } else {
                me->state.b.s6 = 0;
                me->state.b.s15 = 1;
                object_set_frame(obj, &stage_frames[spit_set + 6]);
            }
        } else if (me->state.b.s7) {
            if (me->y < obj->spawn_y) {
                me->y++;
                object_set_frame(me, &stage_frames[spit_set + 6]);
            } else if (me->y > obj->spawn_y) {
                me->y--;
                object_set_frame(me, &stage_frames[spit_set + 6]);
            } else {
                me->steps++;
                if (me->steps < (short)6)
                    object_set_frame(me, &stage_frames[spit_set + 5]);
                else if (me->steps < (short)12)
                    object_set_frame(me, &stage_frames[spit_set + 4]);
                else if (me->steps < (short)18)
                    object_set_frame(me, &stage_frames[spit_set + 3]);
                else if (me->steps < (short)20) {
                    object_set_frame(me, &stage_frames[spit_set + 4]);
                } else {
                    me->state.b.s7 = 0;
                    me->state.b.s15 = 1;
                    object_set_frame(me, &stage_frames[spit_set + 3]);
                }
            }
        } else if (me->state.b.s8) {
            me->x += me->aim_x;
            me->y += me->aim_y;
            object_set_frame(me, &stage_frames[spit_set + 6]);
            if (me->aim_x < 0 && me->left <= wall[0]->right || me->aim_x > 0 && me->right >= wall[2]->left) {
                me->aim_x = -me->aim_x;
                me->steps++;
            }
            if (me->aim_y < 0 && me->top <= obj->check_top || me->aim_y > 0
                    && obj->check_bottom + 8 <= me->bottom) {
                me->aim_y = -me->aim_y;
                me->steps++;
            }
            if ((obj->spawn_x & 0xFFFFFFF0) - 3 < me->x && (obj->spawn_x & 0xFFFFFFF0) + 3 > me->x
                    && me->steps > (short)5) {
                *((unsigned char *)(((char *)(&me->state)) + 1)) &= ~0x81;
                me->state.b.s15 = 1;
                me->x = obj->spawn_x & 0xFFFFFFF0;
            }
        } else if (me->state.b.s9) {
            wall[0]->x += 2;
            object_set_frame(wall[0], &stage_frames[spit_set + 16]);
            wall[1]->x += 2;
            object_set_frame(wall[1], &stage_frames[spit_set + 16]);
            wall[2]->x -= 2;
            object_set_frame(wall[2], &stage_frames[spit_set + 16]);
            wall[3]->x -= 2;
            object_set_frame(wall[3], &stage_frames[spit_set + 16]);
            me->steps++;
            if (me->steps >= (short)48) {
                me->state.b.s9 = 0;
                me->state.b.s15 = 1;
            }
        } else if (me->state.b.s10) {
            wall[0]->x -= 2;
            object_set_frame(wall[0], &stage_frames[spit_set + 16]);
            wall[1]->x -= 2;
            object_set_frame(wall[1], &stage_frames[spit_set + 16]);
            wall[2]->x += 2;
            object_set_frame(wall[2], &stage_frames[spit_set + 16]);
            wall[3]->x += 2;
            object_set_frame(wall[3], &stage_frames[spit_set + 16]);
            me->steps++;
            if (me->steps >= (short)48) {
                me->state.b.s10 = 0;
                me->state.b.s15 = 1;
                FLAGS_LOW(wall[0]) &= ~(F_SOLID | F_DRAWN);
                FLAGS_LOW(wall[1]) &= ~(F_SOLID | F_DRAWN);
                FLAGS_LOW(wall[2]) &= ~(F_SOLID | F_DRAWN);
                FLAGS_LOW(wall[3]) &= ~(F_SOLID | F_DRAWN);
            }
        }
        if (me->hits < (short)0)
            me->hits = 0;
        if (side[0]->hits < (short)0)
            side[0]->hits = 0;
        if (side[1]->hits < (short)0)
            side[1]->hits = 0;
        total = me->hits + side[0]->hits + side[1]->hits;
        if (total <= 32)
            meter_draw(0x12C, 56, total, 32, boss_bar_frame);
        rangda_flash(me);
        rangda_flash(side[0]);
        rangda_flash(side[1]);
        object_hurt_player(me);
        if (side[0]->flags.shootable)
            object_hurt_player(side[0]);
        if (side[1]->flags.shootable)
            object_hurt_player(side[1]);
    } else if (!me->flags.spent) {
        me->wreck_time = 0;
        me->flags.spent = 1;
        me->flags.drawn = 0;
        side[0]->flags.drawn = 0;
        side[1]->flags.drawn = 0;
        map_copy_area(obj->range_left + 0x60, obj->check_bottom + 0x60, 6, 1, obj->range_left + 0x60,
                obj->check_bottom + 0x20, 1);
        player.type = XT_SCENE;
        player.anim_step = 0;
        x_posed = 0;
        music_set_volume(0, 0x3E8);
    } else if (me->wreck_time < 0x60) {
        if (me->wreck_time < 0x50 && me->wreck_time > 0x2F) {
            light_next = (79 - me->wreck_time >> 1) + 32;
            if (me->wreck_time == 56)
                sound_play(SND_BIG_EXPLOSION);
        } else if (me->wreck_time < 0x30) {
            spawner.x = obj->spawn_x + ((rand() & 0x7F) - 64);
            spawner.y = obj->spawn_y + ((rand() & 0x4F9) - 64);
            object_spawn(&spawner, OBJ_EXPLOSION);
        }
        me->wreck_time++;
    } else if (me->wreck_time < 0x80) {
        light_next = (me->wreck_time - 96 >> 1) + 32;
        me->wreck_time++;
    } else {
        light_next = 15;
        FLAGS(obj) = 0;
        stages_done |= DONE(STAGE_SIGMA_2);
        player.type = XT_WIN;
        player.anim_step = 0;
    }
}
