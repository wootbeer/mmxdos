/* Made by tools/port_enemies.py from match/enemies/spark_mandrill.c: not to be edited. */
/* Spark Mandrill: boss of stage 7. He punches, rushes from wall to wall, leaps, goes along the ceiling, and
 * slams the floor: two sparks run up the walls and along the ceiling. A wall he hits shakes the ground, which
 * throws X off his feet. The Shotgun Ice freezes him for a while. */
#include "enemy.h"

extern struct { unsigned short set, band; } type_bands[]; /* per type: its palette set and its band */
extern int type_slots[];                /* objects in a group, by type */
extern unsigned char stages_done;       /* a bit per stage beaten (0: the intro) */
extern int stage_scroll;                /* -> the stage's scroll: +0x18 its left, +0x1C its right */
extern unsigned short camera_free;      /* (word) 0 while a fight holds the camera */
extern int stage_load_boss[];           /* 13 routines */
extern unsigned short x_posed;          /* X has his talking pose, set once a scene */
extern unsigned short anim_cmd;         /* the command of the script's step anim_run has come to */
extern int probe_w;                     /* layer_render's probe: w, then dx at 29F230, h 29F25C, dy 29F234 */
extern int shake;                       /* the screen shakes this many frames */
extern unsigned short camera_sliding;   /* (word) set while it slides there */
extern int probe_dy, probe_h, spark_set, scratch, light_next, room_right, sprites_loaded;
extern unsigned short camera_free_y, land_hit;
extern char spark_mandrill_script[], boss_bar_frame[], x_frame_75[];
extern void palette_set_band(int set, int band, short unused);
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
#include "spark_mandrill.h"

/* his state */
#define appearing       s0              /* the lights go down, he flickers in and drops */
#define filling         s1              /* his energy fills, he beats his chest */
#define leaping         s2              /* up to the ceiling */
#define hanging         s3              /* goes along the ceiling, till he is over X */
#define falling         s4              /* from the ceiling, or in a leap at X */
#define punching        s5              /* where he stands */
#define rushing         s6              /* fist first, to the wall */
#define slamming        s7              /* his fist on the floor: two sparks run out */
#define resting         s8              /* a moment between moves */
#define frozen          s10             /* by the Shotgun Ice */
#define quaking         s11             /* he hit a wall: the ground shakes */
#define x_shaken        s12             /* X was on the ground then, and is thrown off his feet */
#define x_bounced       s13             /* and has bounced once */
#define freezable       s14             /* the Shotgun Ice would freeze him now */
#define ready           s15             /* this step is over: the script goes on */

/* boss of stage 7 */
void enemy_71_spark_mandrill(struct object *obj)
{
    struct object *me;
    struct object *left_spark;          /* along the floor to the left, up the wall, back along the ceiling */
    struct object *right_spark;         /* the same to the right */
    struct object *gate;                /* after his own objects: in Sigma's stages it blows open */
    long room;                          /* to the wall he faces */
    long gap;                           /* to X */
    long n;
    long i;
    long dx;

    me = obj;
    left_spark = &obj[1];
    right_spark = &obj[2];
    gate = &obj[3];
    probe_dy = -32;
    probe_h = 32;
    if (!me->flags.on_screen) {
        if (player.x >= obj->range_left && player.x <= obj->range_right && player.y >= obj->check_top
                && player.y <= obj->check_bottom && (!camera_sliding)) {
            if ((!((unsigned char)(stages_done & DONE(STAGE_SPARK_MANDRILL))))
                    || stage > STAGE_STING_CHAMELEON) {
                scratch = obj->type;
                palette_set_band(type_bands[scratch].set, type_bands[scratch].band, 3);
                palette_set_band(type_bands[scratch].set + 2, type_bands[scratch].band + 2, 3);
                object_reset(me, obj, 0x71, &stage_frames[spark_set], 33);
                me->flags.on_screen = 1;
                me->state.all = 0;
                me->state.b.ready = 1;
                me->weapon = 10;
                me->damage = 6;
                left_spark->damage = 4;
                right_spark->damage = 4;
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
        if (me->state.b.ready) {
            anim_run(spark_mandrill_script, obj);
            switch (anim_cmd) {
            case 6:                     /* he can be frozen from now on */
                me->state.b.freezable = 1;
                break;
            case 7:                     /* not any more */
                me->state.b.freezable = 0;
                break;
            case 1:                     /* once X can move: he poses, the music */
                if (player.type == XT_PLAY) {
                    player.type = XT_SCENE;
                    player.anim_step = 0;
                    x_posed = 0;
                    obj->anim_step++;
                    music_play(1, 0);
                }
                break;
            case 2:                     /* he appears */
                me->state.b.ready = 0;
                me->state.b.appearing = 1;
                me->steps = 0;
                break;
            case 3:                     /* his energy fills */
                me->state.b.ready = 0;
                me->state.b.filling = 1;
                me->steps = 0;
                break;
            case 4:                     /* the fight starts */
                player.type = XT_PLAY;
                music_play(2, 0);
                break;
            case 8:                     /* leaps up to the ceiling */
                me->state.all &= ~(BIT(leaping) | BIT(freezable) | BIT(ready));
                me->state.all |= BIT(leaping) | BIT(freezable);
                me->speed_y = -15;
                me->steps = 0;
                break;
            case 9:                     /* goes along it, till he is over X */
                me->state.all &= ~(BIT(hanging) | BIT(ready));
                me->state.b.hanging = 1;
                me->steps = 0;
                break;
            case 10:                    /* drops */
                me->state.all &= ~(BIT(falling) | BIT(ready));
                me->state.b.falling = 1;
                me->aim_x = 0;
                me->speed_y = 0;
                object_set_frame(me, &stage_frames[spark_set + 1]);
                break;
            case 11:                    /* leaps at X */
                me->state.all &= ~(BIT(falling) | BIT(freezable) | BIT(ready));
                me->state.all |= BIT(falling) | BIT(freezable);
                me->aim_x = (player.x - me->x) / 27;
                me->speed_y = -14;
                object_set_frame(me, &stage_frames[spark_set + 6]);
                break;
            case 12:                    /* punches */
                me->state.all &= ~(BIT(punching) | BIT(freezable) | BIT(ready));
                me->state.b.punching = 1;
                me->steps = 0;
                break;
            case 13:                    /* rushes to the wall */
                me->state.all &= ~(BIT(rushing) | BIT(ready));
                me->state.b.rushing = 1;
                object_set_frame(me, &stage_frames[spark_set + 11]);
                break;
            case 14:                    /* slams the floor */
                me->state.all &= ~(BIT(slamming) | BIT(freezable) | BIT(ready));
                me->state.b.slamming = 1;
                me->steps = 0;
                break;
            case 15:                    /* rests */
                *((unsigned char *)(((char *)(&me->state)) + 1)) &= ~((BIT(resting) | BIT(ready)) >> 8);
                me->state.b.resting = 1;
                me->steps = 0;
                break;
            case 5:                     /* turns to X and chooses what to do next */
                me->state.b.freezable = 1;
                if (player.x > me->x) {
                    me->facing.all = 0;
                    room = obj->range_right - me->x;
                } else {
                    me->facing.all = 0x80;
                    room = me->x - obj->range_left;
                }
                dx = player.x - me->x;
                gap = (dx < 0) ? (-dx) : (dx);
                object_set_frame(me, HOST(me->frame));
                scratch = rand() & 0xFF;
                if (scratch < 0x40 && room < 40 && (!player.flags.hurt))
                    anim_call(spark_mandrill_script, obj, 0x8003);
                else if (scratch < 0x60)
                    anim_call(spark_mandrill_script, obj, 0x8002);
                else if (scratch < 0x80 && gap > 80)
                    anim_call(spark_mandrill_script, obj, 0x8004);
                else if (scratch < 0xA0 && gap < 40)
                    anim_call(spark_mandrill_script, obj, 0x8003);
                else if (scratch < 0xC0 && room > 48 && (!left_spark->flags.on_screen)
                        && (!right_spark->flags.on_screen))
                    anim_call(spark_mandrill_script, obj, 0x8005);
                else if (scratch < 0xF0 && room > 48)
                    anim_call(spark_mandrill_script, obj, 0x8001);
                else
                    obj->anim_step++;
                break;
            }
        }
        if (me->flags.hurt && the_weapon == SHOTGUN_ICE && me->state.b.freezable && (!me->state.b.frozen)
                && me->count == (short)23) {
            if ((unsigned char)(me->state.all & (BIT(leaping) | BIT(hanging))))
                object_set_frame(me, &stage_frames[spark_set + 1]);
            else
                object_set_frame(me, &stage_frames[spark_set + 2]);
            me->state.all = 0;
            me->state.b.frozen = 1;
            me->speed_x = 0;
            me->speed_y = 0;
            me->steps = 0;
            scratch = obj->type;
            palette_set_band(type_bands[scratch].set + 1, type_bands[scratch].band, 3);
        }
        probe_w = 16;
        push_x = 0;
        push_y = 0;
        if (me->state.b.appearing) {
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
                    me->state.b.appearing = 0;
                    me->state.b.ready = 1;
                    sound_play(SND_BOSS_LANDS);
                    shake = 8;
                }
            }
        } else if (me->state.b.filling) {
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
                me->state.b.ready = 1;
                me->state.b.filling = 0;
            }
            if (me->hits > (short)32) {
                me->hits = 1;
                sound_play(SND_ENERGY);
            } else if (me->hits < (short)32) {
                me->hits++;
                sound_play(SND_ENERGY);
            }
        } else if (me->state.b.frozen) {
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
                    object_set_frame(me, HOST(me->frame));
                }
            } else if (me->steps < (short)64) {
                if (me->steps == (short)48) {
                    scratch = obj->type;
                    palette_set_band(type_bands[scratch].set, type_bands[scratch].band, 3);
                    for (n = 0; n < 6; n++) {
                        spawner.x = (rand() & 0xF) + me->x - 8;
                        spawner.y = (rand() & 0xF) + me->y - 8;
                        spawner.aim_x = (rand() & 0xF) - 8;
                        spawner.aim_y = (rand() & 3) - 3;
                        KEEP(spawner.frame, &stage_frames[spark_set + 20 + (rand() & 1)]);
                        object_spawn(&spawner, OBJ_DEBRIS_FALLING);
                    }
                    sound_play(SND_MANDRILL_SPARK);
                }
                object_set_frame(me, &stage_frames[spark_set + 5]);
            } else {
                *((unsigned char *)(((char *)(&me->state)) + 1)) &= ~((BIT(frozen) | BIT(freezable)
                        | BIT(ready)) >> 8);
                *((unsigned char *)(((char *)(&me->state)) + 1)) |= (BIT(freezable) | BIT(ready)) >> 8;
                anim_goto(spark_mandrill_script, obj, 0x8007);
                me->count = 1;
            }
        } else if (me->state.b.leaping) {
            if (me->steps < (short)2) {
                object_set_frame(me, &stage_frames[spark_set + 5]);
                me->steps++;
            } else {
                me->speed_x = 0;
                land_hit = layer_render(me, 1, 1);
                me->y += push_y;
                if ((unsigned short)(land_hit & MET_CEILING)) {   /* the ceiling */
                    me->state.b.ready = 1;
                    me->state.b.leaping = 0;
                    me->steps = 0;
                    object_set_frame(me, &stage_frames[spark_set + 1]);
                    shake = 8;
                } else {
                    object_set_frame(me, &stage_frames[spark_set + 6]);
                }
            }
        } else if (me->state.b.hanging) {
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
                object_set_frame(me, HOST(me->frame));
                if (me->facing.b.left && (me->left < player.x || obj->range_left + 32 >= me->x)
                        || (!me->facing.b.left) && (me->right > player.x || obj->range_right - 32 <= me->x)) {
                    me->state.b.ready = 1;
                    me->state.b.hanging = 0;
                    if (obj->range_left + 32 > me->x)
                        me->x = obj->range_left + 32;
                    if (obj->range_right - 32 < me->x)
                        me->x = obj->range_right - 32;
                    object_set_frame(me, &stage_frames[spark_set + 1]);
                }
            }
        } else if (me->state.b.falling) {
            push_x = me->aim_x;
            me->speed_x = 0;
            land_hit = layer_render(me, 1, 1);
            me->x += push_x;
            me->y += push_y;
            object_set_frame(me, HOST(me->frame));
            if ((unsigned short)(land_hit & MET_FLOOR)) {
                me->state.b.ready = 1;
                me->state.b.falling = 0;
                me->steps = 0;
                sound_play(SND_BOSS_LANDS);
                shake = 8;
            }
        } else if (me->state.b.punching) {
            me->steps++;
            if (me->steps < (short)3)
                object_set_frame(me, &stage_frames[spark_set + 7]);
            else if (me->steps == (short)3) {
                object_set_frame(me, &stage_frames[spark_set + 8]);
                if (me->facing.b.left && me->left < obj->range_left || (!me->facing.b.left)
                        && me->right > obj->range_right) {
                    me->state.b.quaking = 1;
                    shake = 24;
                    sound_play(SND_MANDRILL_PUNCH);
                }
            } else if (me->steps < (short)6)
                object_set_frame(me, &stage_frames[spark_set + 8]);
            else if (me->steps < (short)8) {
                object_set_frame(me, &stage_frames[spark_set + 7]);
            } else {
                me->state.b.ready = 1;
                me->state.b.punching = 0;
                me->steps = 0;
                object_set_frame(me, &stage_frames[spark_set + 2]);
            }
        } else if (me->state.b.rushing) {
            push_x = (me->facing.b.left) ? (-12) : (12);
            me->speed_x = 0;
            land_hit = layer_render(me, 1, 1);
            me->x += push_x;
            object_set_frame(me, &stage_frames[spark_set + 11]);
            if ((unsigned short)(land_hit & MET_SIDE)) {
                me->state.all &= ~(BIT(rushing) | BIT(quaking) | BIT(ready));
                *((unsigned char *)(((char *)(&me->state)) + 1)) |= (BIT(quaking) | BIT(ready)) >> 8;
                me->steps = 0;
                shake = 16;
                object_set_frame(me, &stage_frames[spark_set + 2]);
                sound_play(SND_MANDRILL_PUNCH);
            }
        } else if (me->state.b.slamming) {
            me->steps++;
            if (me->steps < (short)4)
                object_set_frame(me, &stage_frames[spark_set + 9]);
            else if (me->steps < (short)12) {
                object_set_frame(me, &stage_frames[spark_set + 10]);
                if (me->steps == (short)4) {
                    FLAGS_LOW(left_spark) |= F_DRAWN | F_ON_SCREEN;
                    left_spark->x = me->points[4];
                    left_spark->y = me->points[5];
                    left_spark->aim_x = -10;
                    left_spark->aim_y = 0;
                    left_spark->steps = 0;
                    FLAGS_LOW(right_spark) |= F_DRAWN | F_ON_SCREEN;
                    right_spark->x = me->points[4];
                    right_spark->y = me->points[5];
                    right_spark->aim_x = 10;
                    right_spark->aim_y = 0;
                    right_spark->steps = 0;
                    sound_play(SND_FLOOR_SHOT);
                    shake = 4;
                }
            } else {
                me->state.b.ready = 1;
                me->state.b.slamming = 0;
                me->steps = 0;
            }
        } else if (me->state.b.resting) {
            if (me->steps < (short)2)
                object_set_frame(me, &stage_frames[spark_set + 2]);
            else if (me->steps < (short)4)
                object_set_frame(me, &stage_frames[spark_set + 3]);
            else if (me->steps < (short)6)
                object_set_frame(me, &stage_frames[spark_set + 4]);
            else if (me->steps < (short)8) {
                object_set_frame(me, &stage_frames[spark_set + 3]);
            } else {
                me->state.b.ready = 1;
                me->state.b.resting = 0;
                object_set_frame(me, &stage_frames[spark_set + 2]);
            }
            me->steps++;
        }
        if (me->hits <= (short)32)
            meter_draw(0x12C, 56, me->hits, 32, boss_bar_frame);
        if (!me->state.b.frozen)
            object_flash(me);
        object_hurt_player(me);
    } else if (!me->flags.spent) {
        me->wreck_time = 0;
        me->flags.spent = 1;
        me->steps = 0;
        FLAGS(left_spark) = 0;
        FLAGS(right_spark) = 0;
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
            palette_set_band(-1, type_bands[scratch].band, 3);
            palette_set_band(-1, type_bands[scratch].band + 2, 3);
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
        if (stage > STAGE_STING_CHAMELEON) {
            *((int *)INTO((stage_scroll + 28))) = room_right;
            camera_free = 1;
            camera_free_y = 1;
            gate->flags.spent = 1;
            sprites_loaded = GAME(stage_load_boss[stage]);
            player.type = XT_PLAY;
            player.anim_step = 0;
            music_play(0, 0);
        } else {
            stages_done |= DONE(STAGE_SPARK_MANDRILL);
            player.type = XT_WIN;
            player.anim_step = 0;
        }
    }
    if (me->state.b.quaking) {
        if ((!me->state.b.x_shaken) && (!shake))
            me->state.b.quaking = 0;
        else if (me->state.b.x_shaken && player.flags.hurt) {
            *((unsigned char *)(((char *)(&me->state)) + 1)) &= ~((BIT(quaking) | BIT(x_shaken)
                    | BIT(x_bounced)) >> 8);
            player.type = XT_PLAY;
            KEEP(player.frame, x_frames);
            player.speed_x = 0;
            player.speed_y = 0;
            x_posed = 0;
        } else if (player.type != XT_SCENE && (!player.flags.hurt) && shake
                && ((!((unsigned short)(player.status.all & X_OFF_GROUND)))
                || ((unsigned short)(player.status.all & X_SLIDING)))) {
            me->state.b.x_shaken = 1;
            me->state.b.x_bounced = 0;
            player.type = XT_SCENE;
            player.speed_x = 0;
            player.speed_y = -6;
            player.y -= 12;
            object_set_frame(&player, x_frame_75);
            x_posed = 1;
        } else if (me->state.b.x_shaken) {
            push_y = player.speed_y;
            push_x = 0;
            land_hit = layer_render(&player, 1, 0);
            if ((unsigned short)(land_hit & MET_FLOOR)) {
                if (!me->state.b.x_bounced) {
                    player.speed_y = -4;
                    me->state.b.x_bounced = 1;
                } else {
                    *((unsigned char *)(((char *)(&me->state)) + 1)) &= ~((BIT(quaking) | BIT(x_shaken)
                            | BIT(x_bounced)) >> 8);
                    player.type = XT_PLAY;
                    KEEP(player.frame, x_frames);
                    player.speed_x = 0;
                    player.speed_y = 0;
                    x_posed = 0;
                }
            }
        }
        object_set_frame(&player, HOST(player.frame));
    }
    if (left_spark->flags.on_screen) {
        left_spark->x += left_spark->aim_x;
        left_spark->y += left_spark->aim_y;
        if (left_spark->aim_x < 0 && obj->range_left + 8 >= left_spark->x) {
            left_spark->x = obj->range_left + 8;
            left_spark->aim_x = 0;
            left_spark->aim_y = -10;
        } else if ((!left_spark->aim_x) && left_spark->y <= obj->check_top) {
            left_spark->y = obj->check_top;
            left_spark->aim_x = 10;
            left_spark->aim_y = 0;
        } else if (left_spark->aim_x > 0 && left_spark->x >= obj->range_right)
            FLAGS(left_spark) = 0;
        left_spark->steps++;
        object_set_frame(left_spark, &stage_frames[spark_set + 18 + (left_spark->steps >> 1 & 1)]);
        object_hurt_player(left_spark);
    }
    if (right_spark->flags.on_screen) {
        right_spark->x += right_spark->aim_x;
        right_spark->y += right_spark->aim_y;
        if (right_spark->aim_x > 0 && obj->range_right - 8 <= right_spark->x) {
            right_spark->x = obj->range_right - 8;
            right_spark->aim_x = 0;
            right_spark->aim_y = -10;
        } else if ((!right_spark->aim_x) && right_spark->y <= obj->check_top) {
            right_spark->y = obj->check_top;
            right_spark->aim_x = -10;
            right_spark->aim_y = 0;
        } else if (right_spark->aim_x < 0 && right_spark->x <= obj->range_left)
            FLAGS(right_spark) = 0;
        right_spark->steps++;
        object_set_frame(right_spark, &stage_frames[spark_set + 18 + (right_spark->steps >> 1 & 1)]);
        object_hurt_player(right_spark);
    }
}
