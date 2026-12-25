/* Made by tools/port_enemies.py from match/enemies/boomer_kuwanger.c: not to be edited. */
/* Boomer Kuwanger, the boss of stage 6: dashes at X, vanishes and comes up somewhere else, throws his horns
 * as a boomerang, and close by he grabs X with them and throws him at the ceiling. */
#include "enemy.h"

extern unsigned short anim_cmd;         /* the command of the script's step anim_run has come to */
extern unsigned short x_posed;          /* X has his talking pose, set once a scene */
extern struct { unsigned short set, band; } type_bands[]; /* per type: its palette set and its band */
extern int type_slots[];                /* objects in a group, by type */
extern int stage_scroll;                /* -> the stage's scroll: +0x18 its left, +0x1C its right */
extern unsigned short camera_free;      /* (word) 0 while a fight holds the camera */
extern int stage_load_boss[];           /* 13 routines */
extern unsigned char stages_done;       /* a bit per stage beaten (0: the intro) */
extern unsigned short camera_sliding;   /* (word) set while it slides there */
extern char boomer_kuwanger_script[], x_frame_72[], x_frame_73[], boomer_kuwanger_script2[],
        boss_bar_frame[];
extern int boomer_kuwanger_entry[][2];  /* x, y: the 36 places he is seen at as he comes in */
extern int aim_directions[][2];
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
extern void palette_set_band(int set, int band, int unused);
extern void music_set_volume(int volume, int ms);
extern void object_reset(struct object *obj, struct object *spot, int type, struct frame *frame, int hits);
extern int object_face_player();
#include "boomer_kuwanger.h"

/* his state */
#define flitting     s0                 /* comes in: seen at one place after another */
#define filling      s1                 /* poses, his energy bar fills */
#define dashing      s2                 /* at X, for timer frames or till a wall */
#define knocked_back s3                 /* slides back from a hit */
#define grabbing     s4                 /* with his horns; X caught is thrown up */
#define vanishing    s5                 /* fades out, and in again at another place */
#define throwing     s6                 /* his horns, as a boomerang */
#define coming_home  s11                /* his horns fly straight back to him */
#define horns_out    s12                /* they are in the air */
#define full_dash    s13                /* a dash all the way to X; knocked back in it, he dashes again */
#define exposed      s14                /* a hit now knocks him back */
#define ready        s15                /* the step is over: the script goes on */

/* whether its middle is in a box (never called) */
long slide_cannon_in_box(struct object *obj, struct object *box)
{
    if (obj->x >= box->points[0] && obj->x <= box->points[1] && obj->y >= box->points[2]
            && obj->y <= box->points[3])
        return 1;
    return 0;
}

/* the group: he (obj), his horns as a boomerang, the after-image of his dash; gate: the next spot */
void enemy_4C_boomer_kuwanger(struct object *obj)
{
    long high;
    struct object *me;
    struct object *horns;
    struct object *trail;
    struct object *gate;
    long random;
    long low;
    long dir;
    long i;

    me = obj;
    horns = &obj[1];
    trail = &obj[2];
    gate = &obj[3];
    if (!me->flags.on_screen) {
        if (player.x >= obj->range_left && player.x <= obj->range_right && player.y >= obj->check_top
                && player.y <= obj->check_bottom && (!camera_sliding)) {
            if ((!((unsigned char)(stages_done & DONE(STAGE_BOOMER_KUWANGER))))
                    || stage > STAGE_STING_CHAMELEON) {
                scratch = obj->type;
                palette_set_band(type_bands[scratch].set, type_bands[scratch].band, 3);
                palette_set_band(type_bands[scratch].set + 1, type_bands[scratch].band + 1, 3);
                object_reset(me, obj, 76, &stage_frames[boomer_set], 33);
                FLAGS(me) |= F_SHOOTABLE | F_ON_SCREEN | F_LIST_2;
                me->state.all = 0;
                me->state.b.ready = 1;
                me->weapon = 13;
                me->damage = 4;
                me->facing.all = 0;
                horns->damage = 2;
                camera_free = 0;
                camera_free_y = 0;
            } else if (player.type == XT_PLAY) {
                FLAGS(me) = 0;
                player.type = XT_BEAM_OUT;
                player.anim_step = 0;
            }
        }
    } else if (me->hits > (short)0) {
        trail->flags.drawn = 0;
        if (me->state.b.ready) {
            anim_run(boomer_kuwanger_script, obj);
            switch (anim_cmd) {
            case 1:                     /* waits till X can act, then holds him */
                if (player.type == XT_PLAY) {
                    player.type = XT_SCENE;
                    player.anim_step = 0;
                    x_posed = 0;
                    obj->anim_step++;
                    music_play(1, 0);
                }
                break;
            case 2:                     /* comes in */
                me->state.b.ready = 0;
                me->state.b.flitting = 1;
                me->steps = 0;
                me->aim_x = me->x;
                me->aim_y = me->y;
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
            case 6:                     /* dashes at X, all the way */
                me->state.all &= ~(BIT(ready) | BIT(exposed) | BIT(full_dash) | BIT(dashing));
                me->state.all |= BIT(exposed) | BIT(full_dash) | BIT(dashing);
                me->timer = ((player.x - me->x < 0) ? (-(player.x - me->x)) : (player.x - me->x)) / 12;
                me->steps = 0;
                sound_play(SND_KUWANGER_DASH);
                break;
            case 7:                     /* dashes: all the way or some of it */
                me->state.all &= ~(BIT(ready) | BIT(exposed) | BIT(dashing));
                me->state.all |= BIT(exposed) | BIT(dashing);
                me->timer = ((player.x - me->x < 0) ? (-(player.x - me->x)) : (player.x - me->x)) / 12;
                if ((unsigned char)(rand() & 3)) {
                    me->state.b.full_dash = 0;
                    me->timer >>= 1;
                    if (me->timer > (short)0)
                        me->timer += rand() % me->timer;
                    else
                        me->timer = 1;
                } else {
                    me->state.b.full_dash = 1;
                }
                me->steps = 0;
                sound_play(SND_KUWANGER_DASH);
                break;
            case 8:                     /* grabs */
                me->state.all &= ~(BIT(ready) | BIT(grabbing));
                me->state.b.grabbing = 1;
                me->steps = 0;
                break;
            case 9:                     /* vanishes */
                me->state.all &= ~(BIT(ready) | BIT(exposed) | BIT(vanishing));
                me->state.all |= BIT(exposed) | BIT(vanishing);
                me->steps = 0;
                break;
            case 10:                    /* throws his horns */
                me->state.all &= ~(BIT(ready) | BIT(throwing));
                me->state.b.throwing = 1;
                me->steps = 0;
                break;
            case 5:                     /* after 16 frames, chooses an attack */
                me->state.b.exposed = 0;
                object_face_player(me);
                if (me->timer > (short)15) {
                    random = rand() & 0xFF;
                    if (me->state.b.horns_out) {
                        if ((!me->state.b.coming_home) && random < 0xE0)
                            anim_call(boomer_kuwanger_script, me, 0x8001); /* dash */
                        else
                            me->timer = 0;
                    } else if (((player.y - me->y < 0) ? (-(player.y - me->y)) : (player.y - me->y)) < 48) {
                        if (random < 0x70)
                            anim_call(boomer_kuwanger_script, me, 0x8001); /* dash */
                        else if (random < 0xC0
                                && ((me->x - player.x < 0) ? (-(me->x - player.x))
                                    : (me->x - player.x)) >= 64)
                            anim_call(boomer_kuwanger_script, me, 0x8004); /* throw */
                        else if (random < 0xE0)
                            anim_call(boomer_kuwanger_script, me, 0x8003); /* vanish */
                        else
                            me->timer = 0;
                    } else if (random < 0x30)
                        anim_call(boomer_kuwanger_script, me, 0x8001); /* dash */
                    else if (random < 0xD0)
                        anim_call(boomer_kuwanger_script, me, 0x8004); /* throw */
                    else if (random < 0xE0)
                        anim_call(boomer_kuwanger_script, me, 0x8003); /* vanish */
                    else
                        me->timer = 0;
                }
                if (me->timer < (short)16) {
                    me->state.b.exposed = 1;
                    if (me->state.b.horns_out) {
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
        if (me->flags.hurt && me->state.b.exposed && me->count == (short)22) {
            me->state.all &= ~(BIT(ready) | BIT(throwing) | BIT(vanishing) | BIT(grabbing)
                    | BIT(knocked_back) | BIT(dashing));
            me->state.b.knocked_back = 1;
            me->steps = ((rand() & 3) >> 1) + 8;
        }
        probe_dy = -12;
        probe_h = 12;
        push_x = 0;
        push_y = 0;
        if (me->state.b.flitting) {
            me->flags.drawn = 1;
            if (me->steps < (short)72) {
                me->x = me->aim_x + boomer_kuwanger_entry[me->steps >> 1][0];
                me->y = me->aim_y + boomer_kuwanger_entry[me->steps >> 1][1];
                if (me->steps < (short)24)
                    me->facing.all = 0;
                else
                    me->facing.all = 0x80;
                object_set_frame(me, &stage_frames[boomer_set]);
                me->steps++;
            } else {
                me->state.b.flitting = 0;
                me->state.b.ready = 1;
            }
        } else if (me->state.b.filling) {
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
                me->state.all &= ~(BIT(ready) | BIT(filling));
                me->state.b.ready = 1;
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
        } else if (me->state.b.knocked_back) {
            if (me->state.b.horns_out)
                object_set_frame(me, &stage_frames[boomer_set + 32]);
            else
                object_set_frame(me, &stage_frames[boomer_set + 31]);
            me->speed_x = 0;
            push_x = (me->facing.b.left) ? (3) : (-3);
            land_hit = layer_render(me, 1, 1);
            me->x += push_x;
            object_set_frame(me, HOST(me->frame));
            me->steps--;
            if (me->steps < (short)1 || ((unsigned short)(land_hit & MET_SIDE))) {
                me->state.all &= ~(BIT(ready) | BIT(knocked_back));
                me->state.b.ready = 1;
                me->timer = 6;
                if (me->state.b.full_dash)
                    anim_goto(boomer_kuwanger_script, me, 0x8005); /* dash, all the way */
            }
        } else if (me->state.b.dashing) {
            if (me->state.b.horns_out) {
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
            object_set_frame(me, HOST(me->frame));
            if ((unsigned char)(me->timer & 1)) {
                if (me->facing.b.left)
                    trail->x = me->x + 28;
                else
                    trail->x = me->x - 28;
                trail->y = me->y;
                trail->facing.all = me->facing.all;
                trail->flags.drawn = 1;
                if (me->state.b.horns_out)
                    object_set_frame(trail, &stage_frames[boomer_set + 16 + (me->steps - 2 >> 1)]);
                else
                    object_set_frame(trail, &stage_frames[boomer_set + 14 + (me->steps - 2 >> 1)]);
            }
            me->timer--;
            if (me->timer < (short)1 || ((unsigned short)(land_hit & MET_SIDE))
                    || 34 > ((player.x - me->x < 0) ? (-(player.x - me->x)) : (player.x - me->x))
                    && (!((unsigned char)(rand() & 3)))) {
                me->state.all &= ~(BIT(ready) | BIT(full_dash) | BIT(dashing));
                me->state.b.ready = 1;
                me->timer = 0;
                if ((!me->state.b.horns_out) && (!player.flags.hurt)
                        && ((player.x - me->x < 0) ? (-(player.x - me->x)) : (player.x - me->x)) < 34
                        && ((player.y - me->y < 0) ? (-(player.y - me->y)) : (player.y - me->y)) < 34
                        && ((unsigned char)(rand() & 3)))
                    anim_goto(boomer_kuwanger_script, me, 0x8002); /* grab */
            }
        } else if (me->state.b.grabbing) {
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
                    && ((player.x - me->points[4] < 0) ? (-(player.x - me->points[4]))
                            : (player.x - me->points[4])) < 10
                    && ((player.y - me->points[5] < 0) ? (-(player.y - me->points[5]))
                            : (player.y - me->points[5])) < 10) {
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
                    player.x = me->points[4];
                    player.y = me->points[5];
                }
            } else {
                me->steps++;
                if (me->steps > (short)19) {
                    me->state.all &= ~(BIT(ready) | BIT(grabbing));
                    me->state.b.ready = 1;
                    me->timer = 0;
                }
            }
        } else if (me->state.b.vanishing) {
            if (me->steps < (short)2)
                object_set_frame(me, &stage_frames[boomer_set + 27]);
            else if (me->steps < (short)4)
                object_set_frame(me, &stage_frames[boomer_set + 28]);
            else if (me->steps < (short)6)
                object_set_frame(me, &stage_frames[boomer_set + 29]);
            else if (me->steps < (short)8) {
                object_set_frame(me, &stage_frames[boomer_set + 30]);
                me->state.b.exposed = 0;
                if (me->steps == (short)7)
                    sound_play(SND_KUWANGER_STEP);
            } else if (me->steps < (short)22) {
                me->flags.shootable = 0;
                if (!((unsigned char)(me->steps & 1)))
                    FLAGS_LOW(me) ^= F_DRAWN;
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
                    FLAGS_LOW(me) ^= F_DRAWN;
            } else if (me->steps < (short)48) {
                FLAGS_LOW(me) |= F_SHOOTABLE | F_DRAWN;
                me->state.b.exposed = 1;
            } else if (me->steps < (short)50)
                object_set_frame(me, &stage_frames[boomer_set + 29]);
            else if (me->steps < (short)52)
                object_set_frame(me, &stage_frames[boomer_set + 28]);
            else if (me->steps < (short)54) {
                object_set_frame(me, &stage_frames[boomer_set + 27]);
            } else {
                me->state.all &= ~(BIT(ready) | BIT(vanishing));
                me->state.b.ready = 1;
                me->timer = 0;
                if ((!me->state.b.horns_out) && (!player.flags.hurt)
                        && ((player.x - me->x < 0) ? (-(player.x - me->x)) : (player.x - me->x)) < 34
                        && ((player.y - me->y < 0) ? (-(player.y - me->y)) : (player.y - me->y)) < 34
                        && ((unsigned char)(rand() & 3)))
                    anim_goto(boomer_kuwanger_script, me, 0x8002); /* grab */
            }
            me->steps++;
        } else if (me->state.b.throwing) {
            if (me->steps < (short)2)
                object_set_frame(me, &stage_frames[boomer_set + 18]);
            else if (me->steps < (short)4)
                object_set_frame(me, &stage_frames[boomer_set + 19]);
            else if (me->steps < (short)6)
                object_set_frame(me, &stage_frames[boomer_set + 20]);
            else if (me->steps < (short)8) {
                object_set_frame(me, &stage_frames[boomer_set + 21]);
                if (me->steps == (short)6) {
                    *((unsigned char *)(((char *)(&me->state)) + 1)) |= ((BIT(exposed)
                            | BIT(horns_out)) >> 8);
                    horns->flags.drawn = 1;
                    horns->x = me->points[4];
                    horns->y = me->points[5];
                    horns->facing.all = me->facing.all;
                    horns->timer = 2;
                    horns->anim_step = 0;
                    object_aim_at(horns, player.x, player.y, 8);
                }
            } else if (me->steps < (short)10) {
                object_set_frame(me, &stage_frames[boomer_set + 20]);
            } else {
                me->state.all &= ~(BIT(ready) | BIT(throwing));
                me->state.b.ready = 1;
                me->timer = 0;
            }
            me->steps++;
        }
        if (me->state.b.horns_out) {
            anim_run(boomer_kuwanger_script2, horns);
            switch (anim_cmd) {
            case 1:                     /* they fly where X was */
                horns->x += horns->aim_x;
                horns->y += horns->aim_y;
                object_step(horns);
                horns->steps--;
                if (horns->steps < (short)1) {
                    horns->count = object_aim_dir(horns, horns->x + horns->aim_x,
                            horns->y + horns->aim_y) - 1;
                    horns->anim_step++;
                }
                break;
            case 2:                     /* they turn towards him, a step a frame */
                dir = object_aim_dir(horns, me->points[6], me->points[7]) + 7 - horns->count & 0xF;
                if (dir < 8)
                    horns->count = (unsigned short)(horns->count - 1 & 0xF);
                else if (dir > 8) {
                    horns->count = (unsigned short)(horns->count + 1 & 0xF);
                } else {
                    object_aim_at(horns, me->points[6], me->points[7], 8);
                    me->state.b.coming_home = 1;
                    if (me->state.b.dashing) {
                        me->state.all &= ~(BIT(ready) | BIT(dashing));
                        me->state.b.ready = 1;
                        me->timer = 0;
                        anim_goto(boomer_kuwanger_script, me, 0x8000); /* back to choosing */
                    }
                    horns->anim_step++;
                }
                if (!me->state.b.coming_home) {
                    horns->x += aim_directions[horns->count][0] * 3;
                    horns->y += aim_directions[horns->count][1] * 3;
                }
                if (((horns->x - me->x < 0) ? (-(horns->x - me->x)) : (horns->x - me->x)) < 28
                        && ((horns->y - me->y < 0) ? (-(horns->y - me->y)) : (horns->y - me->y)) < 28) {
                    *((unsigned char *)(((char *)(&me->state)) + 1)) &= ~((BIT(horns_out)
                            | BIT(coming_home)) >> 8);
                    horns->flags.drawn = 0;
                }
                break;
            case 4:                     /* home, and he has it again */
                horns->x += horns->aim_x;
                horns->y += horns->aim_y;
                object_step(horns);
                horns->steps--;
                if (horns->steps < (short)1) {
                    *((unsigned char *)(((char *)(&me->state)) + 1)) &= ~((BIT(horns_out)
                            | BIT(coming_home)) >> 8);
                    horns->flags.drawn = 0;
                }
                break;
            }
            object_set_frame(horns, &stage_frames[boomer_set + 33 + (horns->timer >> 1)]);
            horns->timer++;
            if (horns->timer > (short)15)
                horns->timer = 0;
            if (!((unsigned char)(horns->timer & 7)))
                sound_play(SND_BOOMERANG);
            object_hurt_player(horns);
        }
        if (player.type == XT_SHOW && ((!me->state.b.grabbing) || me->steps >= (short)12)) {
            push_y = -12;
            push_x = 0;
            land_hit = layer_render(&player, 1, 0);
            player.y += push_y;
            object_set_frame(&player, x_frame_73);
            if ((unsigned short)(land_hit & MET_CEILING)) {     /* the ceiling */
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
        if (!((unsigned char)(me->state.all & (BIT(vanishing) | BIT(grabbing)))))
            object_hurt_player(me);
    } else if (!me->flags.spent) {
        me->wreck_time = 0;
        me->flags.spent = 1;
        FLAGS(horns) = 0;
        FLAGS(trail) = 0;
        player.type = XT_SCENE;
        player.anim_step = 0;
        x_posed = 0;
        scratch = obj->type;
        palette_set_band(-1, type_bands[scratch].band, 1);
        palette_set_band(-1, type_bands[scratch].band + 1, 1);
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
        for (i = 0; i < type_slots[obj->type]; i++) {
            FLAGS(&obj[i]) = 0;
            obj[i].state.all = 0;
        }
        if (stage > STAGE_STING_CHAMELEON) {
            *((int *)INTO((stage_scroll + 28))) = room_right;     /* in Sigma 1: the way on */
            camera_free = 1;
            camera_free_y = 1;
            gate->flags.spent = 1;     /* it blows open */
            sprites_loaded = GAME(stage_load_boss[stage]);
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
