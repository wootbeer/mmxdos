/* Made by tools/port_enemies.py from match/enemies/armored_armadillo.c: not to be edited. */
/* Armored Armadillo: boss of stage 3.
 *
 * He crashes in through the ceiling, rolled up. Then he goes round: he jumps, curls up and rolls, bouncing off
 * the walls, the floor and the ceiling; stands on guard; fires from his head; stands on guard again. On guard,
 * a shot that comes near makes him hide behind his arms. A hit he wasn't guarded from knocks him back, and he
 * goes on with the roll or the shots. The Electric Spark takes his armor, and with it his guard. */
#include "enemy.h"

extern unsigned short armadillo_armor;  /* Armored Armadillo has his armor (Electric Spark takes it) */
extern struct object player_shots[5];   /* X's three shots */
extern unsigned short anim_cmd;         /* the command of the script's step anim_run has come to */
extern unsigned short x_posed;          /* X has his talking pose, set once a scene */
extern int shake;                       /* the screen shakes this many frames */
extern short armadillo_guard;           /* frames left of his guard, when a shot is near */
extern struct { unsigned short set, band; } type_bands[]; /* per type: its palette set and its band */
extern int type_slots[];                /* objects in a group, by type */
extern int stage_scroll;                /* -> the stage's scroll: +0x18 its left, +0x1C its right */
extern unsigned short camera_free;      /* (word) 0 while a fight holds the camera */
extern int stage_load_boss[];           /* 13 routines */
extern unsigned char stages_done;       /* a bit per stage beaten (0: the intro) */
extern unsigned short camera_sliding;   /* (word) set while it slides there */
extern int probe_dy, probe_h, camera_x, wheel_set, scratch, light_next, room_right,
        sprites_loaded;
extern char armored_armadillo_script[], boss_bar_frame[];
extern unsigned short land_hit, camera_free_y;
extern void anim_run(struct anim_step *script, struct object *obj);
extern void music_play(int song, int loops), music_stop(void), music_set_volume(int volume, int ms);
extern unsigned short layer_render(struct object *obj, int layer, short flags);
extern void map_copy_area(int x, int y, int w, int h, int to_x, int to_y, int layer);
extern void anim_goto(struct anim_step *script, struct object *obj, unsigned short label);
extern void meter_draw(int x, int y, int units, int max, struct frame *icon);
extern void object_flash(struct object *obj);
extern short object_hurt_player(struct object *obj);
extern void palette_set_band(int set, int band, int unused);
extern void music_set_volume(int volume, int ms);
extern void object_reset(struct object *obj, struct object *spot, int type, struct frame *frame, int hits);
extern short armadillo_shot_near(struct object *obj, long mask);
#include "armored_armadillo.h"

/* his state */
#define ready        s0                 /* this step is over, the script may go on */
#define arriving     s1                 /* rolled up, through the ceiling, to the floor */
#define taunting     s2                 /* raises an arm as his energy fills */
#define landing      s3                 /* uncurls in the air, down to the floor */
#define short_roll   s4                 /* the roll ends at the first wall or floor he meets */
#define hopping      s5                 /* leaves the floor, for a frame */
#define rising       s6                 /* till he comes down again */
#define curling      s7                 /* rolls up, down to the floor */
#define rolling      s8                 /* bounces about the room */
#define firing       s9                 /* a shot from his head */
#define struck       s10                /* knocked back by a hit */
#define shocked      s11                /* by the Electric Spark: his armor breaks off */
#define guarding     s15                /* stands, and guards against shots */

/* whether one of X's shots is close, to guard against; not always: rand() must have a bit of the mask */
short armadillo_shot_near(struct object *obj, long mask)
{
    long i;

    if ((!armadillo_armor) || the_weapon == ELECTRIC_SPARK || (!(mask & rand())))
        return 0;
    for (i = 0; i < 3; i++) {
        if (player_shots[i].flags.on_screen && obj->left - 20 <= player_shots[i].right
                && obj->right + 20 >= player_shots[i].left && player_shots[i].bottom >= obj->top
                && player_shots[i].top <= obj->bottom)
            return 1;
    }
    return 0;
}

/* boss of stage 3. NOT YET MATCHING: 10 of 1226 instructions differ. */
void enemy_48_armored_armadillo(struct object *obj)
{
    struct object *gate;                /* what comes after him in the Sigma stages: the way out */
    struct object *me;
    long i;

    me = obj;
    gate = &obj[1];
    probe_dy = -32;
    probe_h = 32;
    if (!me->flags.on_screen) {
        if (player.x >= obj->range_left && player.x <= obj->range_right && player.y >= obj->check_top
                && player.y <= obj->check_bottom && (!camera_sliding)) {
            if ((!((unsigned char)(stages_done & DONE(STAGE_ARMORED_ARMADILLO))))
                || stage > STAGE_STING_CHAMELEON) {
                scratch = obj->type;
                palette_set_band(type_bands[scratch].set, type_bands[scratch].band, 3);
                palette_set_band(type_bands[scratch].set + 1, type_bands[scratch].band + 1, 3);
                object_reset(me, obj, 72, &stage_frames[wheel_set + 21], 33);
                FLAGS_LOW(me) |= F_SHOOTABLE | F_DRAWN | F_ON_SCREEN;
                me->state.all = 0;
                me->state.b.ready = 1;
                me->weapon = 0;
                me->damage = 6;
                camera_free = 0;
                camera_free_y = 0;
                armadillo_armor = 1;
                armadillo_guard = 0;
            } else if (player.type == XT_PLAY) {
                FLAGS(me) = 0;
                player.type = XT_BEAM_OUT;
                player.anim_step = 0;
            }
        }
    } else if (me->hits > (short)0) {
        if (me->state.b.ready) {
            anim_run(armored_armadillo_script, obj);
            switch (anim_cmd) {
            case 1:                     /* X stops, and the music starts */
                if (player.type == XT_PLAY) {
                    player.type = XT_SCENE;
                    player.anim_step = 0;
                    x_posed = 0;
                    obj->anim_step++;
                    music_play(1, 0);
                }
                break;
            case 2:                     /* crashes in through the ceiling */
                me->state.all &= ~(BIT(ready) | BIT(arriving));
                me->state.b.arriving = 1;
                me->steps = 0;
                break;
            case 3:                     /* taunts X as his energy fills */
                me->state.all &= ~(BIT(ready) | BIT(taunting));
                me->state.b.taunting = 1;
                me->steps = 0;
                break;
            case 4:                     /* the fight starts; the first roll is a short one */
                me->state.b.short_roll = 1;
                player.type = XT_PLAY;
                music_play(2, 0);
                break;
            case 5:                     /* comes down to the floor */
                me->state.all &= ~(BIT(ready) | BIT(landing));
                me->state.b.landing = 1;
                me->steps = 0;
                break;
            case 13:                    /* stands on guard */
                me->state.all &= ~(BIT(ready) | BIT(guarding));
                me->state.b.guarding = 1;
                me->weapon = 11;
                me->steps = ((unsigned short)(rand() & 7)) + 8;
                break;
            case 6:                     /* leaves the floor */
                me->state.all &= ~(BIT(ready) | BIT(hopping));
                me->state.b.hopping = 1;
                me->weapon = 11;
                me->aim_y = -4;
                break;
            case 7:                     /* goes on up */
                me->state.all &= ~(BIT(ready) | BIT(rising));
                me->state.b.rising = 1;
                break;
            case 8:                     /* curls up and falls */
                me->state.all &= ~(BIT(ready) | BIT(curling));
                me->state.b.curling = 1;
                me->steps = 0;
                if (armadillo_armor)
                    me->weapon = 0;
                else
                    me->weapon = 11;
                break;
            case 9:                     /* rolls; if X is off to a side, half the time a short roll */
                me->state.all &= ~(BIT(ready) | BIT(rolling));
                me->state.b.rolling = 1;
                me->aim_y = 0;
                me->steps = 0;
                if (((player.x - camera_x - 0xA0 < 0) ? (-(player.x - camera_x - 0xA0))
                     : (player.x - camera_x - 0xA0)) >= 100 && ((unsigned char)(rand() & 1)))
                    me->state.b.short_roll = 1;
                break;
            case 10:                    /* opens his helmet, for 2 to 5 shots */
                object_set_frame(me, (armadillo_armor) ? (&stage_frames[wheel_set + 5])
                                 : (&stage_frames[wheel_set + 13]));
                me->weapon = 11;
                me->timer = ((unsigned short)(rand() & 3)) + 3;
                break;
            case 11:                    /* the next shot, or on if there are no more */
                me->timer--;
                if (me->timer > (short)0) {
                    me->state.all &= ~(BIT(ready) | BIT(firing));
                    me->state.b.firing = 1;
                    me->steps = 0;
                } else {
                    obj->anim_step++;
                }
                break;
            case 12:                    /* shuts it */
                object_set_frame(me, (armadillo_armor) ? (&stage_frames[wheel_set])
                                 : (&stage_frames[wheel_set + 12]));
                break;
            }
        }
        if (me->flags.hurt && (me->state.b.guarding || the_weapon == ELECTRIC_SPARK) && me->count == (short)22) {
            if (armadillo_armor && the_weapon == ELECTRIC_SPARK) {
                me->state.all &= ~(BIT(ready) | BIT(shocked));
                me->state.b.shocked = 1;
                me->weapon = 11;
                me->steps = 32;
            } else if (!me->state.b.rolling) {
                me->state.all &= ~(BIT(ready) | BIT(struck));
                me->state.b.struck = 1;
                if (armadillo_armor && the_weapon != ELECTRIC_SPARK)
                    me->weapon = 0;
                else
                    me->weapon = 11;
                me->speed_x = (me->facing.b.left) ? (4) : (-4);
                me->speed_y = (!me->speed_y) ? (-8) : (0);
            }
        }
        push_x = 0;
        push_y = 0;
        if (me->state.b.arriving) {
            if (me->y < obj->check_top) {
                me->speed_y++;
                push_y = me->speed_y;
                if (me->bottom < obj->check_top && me->bottom + push_y >= obj->check_top) {
                    map_copy_area(obj->spawn_x - 16, obj->spawn_y - 16, 3, 2, obj->spawn_x - 16,
                            obj->spawn_y + 16, 1);
                    for (i = 0; i < 6; i++) {
                        spawner.x = (rand() & 0x1F) + obj->spawn_x - 8;
                        spawner.y = (rand() & 0xF) + obj->check_top - 8;
                        spawner.facing.all = 0;
                        spawner.aim_x = 0;
                        spawner.aim_y = 0;
                        object_spawn(&spawner, OBJ_SMOKE);
                    }
                    shake = 15;
                    sound_play(SND_HEAVY_LANDING);
                }
                land_hit = 0;
            } else {
                land_hit = layer_render(me, 1, 3);
            }
            me->x += push_x;
            me->y += push_y;
            object_set_frame(me, &stage_frames[wheel_set + 21 + (me->steps >> 1)]);
            me->steps++;
            if (me->steps > (short)7)
                me->steps = 0;
            if ((unsigned short)(land_hit & MET_FLOOR)) {
                me->state.all &= ~(BIT(ready) | BIT(arriving));
                me->state.b.ready = 1;
                me->speed_y = -8;
            }
        } else if (me->state.b.taunting) {
            if (me->steps < (short)8)
                object_set_frame(me, &stage_frames[wheel_set]);
            else if (me->steps < (short)12)
                object_set_frame(me, &stage_frames[wheel_set + 2]);
            else if (me->steps < (short)16)
                object_set_frame(me, &stage_frames[wheel_set + 3]);
            else if (me->steps < (short)48)
                object_set_frame(me, &stage_frames[wheel_set + 4]);
            else
                object_set_frame(me, &stage_frames[wheel_set]);
            me->steps++;
            if (me->steps > (short)63) {
                me->state.all &= ~(BIT(ready) | BIT(taunting));
                me->state.b.ready = 1;
                me->weapon = 11;
                player.type = XT_PLAY;
            }
            if (me->hits > (short)32 && me->steps > (short)7) {
                me->hits = 1;
                sound_play(SND_ENERGY);
            } else if (me->hits < (short)32) {
                me->hits++;
                sound_play(SND_ENERGY);
            }
        } else if (me->state.b.landing) {
            land_hit = layer_render(me, 1, 3);
            me->x += push_x;
            me->y += push_y;
            if (me->speed_y < (-1))
                object_set_frame(me, (armadillo_armor) ? (&stage_frames[wheel_set + 9])
                                 : (&stage_frames[wheel_set + 17]));
            else if (me->speed_y < 2)
                object_set_frame(me, (armadillo_armor) ? (&stage_frames[wheel_set + 8])
                                 : (&stage_frames[wheel_set + 16]));
            else
                object_set_frame(me, (armadillo_armor) ? (&stage_frames[wheel_set + 10])
                                 : (&stage_frames[wheel_set + 18]));
            if ((unsigned short)(land_hit & MET_FLOOR)) {
                if (armadillo_armor)
                    object_set_frame(me, &stage_frames[wheel_set]);
                else
                    object_set_frame(me, &stage_frames[wheel_set + 12]);
                me->state.all &= ~(BIT(ready) | BIT(landing));
                me->state.b.ready = 1;
            }
        } else if (me->state.b.struck) {
            land_hit = layer_render(me, 1, 1);
            me->x += push_x;
            me->y += push_y;
            object_set_frame(me, (armadillo_armor) ? (&stage_frames[wheel_set + 11])
                             : (&stage_frames[wheel_set + 19]));
            if ((unsigned short)(land_hit & MET_FLOOR)) {
                me->state.b.ready = 1;
                me->state.b.struck = 0;
                me->weapon = 11;
                object_set_frame(me, (armadillo_armor) ? (&stage_frames[wheel_set])
                                 : (&stage_frames[wheel_set + 12]));
                if ((unsigned char)(rand() & 1))
                    anim_goto(armored_armadillo_script, obj, 0x8000);
                else
                    anim_goto(armored_armadillo_script, obj, 0x8001);
            }
        } else if (me->state.b.shocked) {
            if ((unsigned char)(me->steps & 2))
                object_set_frame(me, &stage_frames[wheel_set + 25]);
            else
                object_set_frame(me, &stage_frames[wheel_set + 11]);
            if (!((unsigned char)(me->steps & 7)))
                sound_play(SND_ROLLING);
            if (!(me->steps--)) {
                me->state.all &= ~(BIT(ready) | BIT(shocked));
                me->state.b.ready = 1;
                me->weapon = 11;
                armadillo_armor = 0;
                object_set_frame(me, &stage_frames[wheel_set + 12]);
                spawner.x = me->x;
                spawner.y = me->y;
                spawner.facing.all = me->facing.all;
                KEEP(spawner.frame, &stage_frames[wheel_set + 26]);
                spawner.aim_x = (spawner.facing.b.left) ? (8) : (-8);
                spawner.aim_y = -4;
                object_spawn(&spawner, OBJ_DEBRIS_FALLING);
                KEEP(spawner.frame, &stage_frames[wheel_set + 27]);
                spawner.aim_x = (spawner.facing.b.left) ? (8) : (-8);
                spawner.aim_y = -4;
                object_spawn(&spawner, OBJ_DEBRIS_FALLING);
                KEEP(spawner.frame, &stage_frames[wheel_set + 28]);
                spawner.aim_x = (spawner.facing.b.left) ? (8) : (-8);
                spawner.aim_y = -4;
                object_spawn(&spawner, OBJ_DEBRIS_FALLING);
                KEEP(spawner.frame, &stage_frames[wheel_set + 29]);
                spawner.aim_x = (spawner.facing.b.left) ? (-8) : (8);
                spawner.aim_y = -4;
                object_spawn(&spawner, OBJ_DEBRIS_FALLING);
            }
        } else if (me->state.b.hopping) {
            if (player.x < me->x)
                me->facing.all = 0x80;
            else
                me->facing.all = 0;
            push_y = me->aim_y;
            me->speed_x = 0;
            me->speed_y = 0;
            land_hit = layer_render(me, 1, 3);
            me->x += push_x;
            me->y += push_y;
            object_set_frame(me, (armadillo_armor) ? (&stage_frames[wheel_set + 7])
                             : (&stage_frames[wheel_set + 20]));
            me->state.all &= ~(BIT(ready) | BIT(hopping));
            me->state.b.ready = 1;
        } else if (me->state.b.rising) {
            land_hit = layer_render(me, 1, 3);
            me->x += push_x;
            me->y += push_y;
            if (armadillo_armor)
                object_set_frame(me, &stage_frames[wheel_set + 7]);
            else
                object_set_frame(me, &stage_frames[wheel_set + 20]);
            if (me->speed_y >= 0) {
                me->state.all &= ~(BIT(ready) | BIT(rising));
                me->state.b.ready = 1;
            }
        } else if (me->state.b.curling) {
            land_hit = layer_render(me, 1, 3);
            me->x += push_x;
            me->y += push_y;
            scratch = (me->steps++) >> 1;
            switch (scratch) {
            case 0:
                object_set_frame(me, (armadillo_armor) ? (&stage_frames[wheel_set + 11])
                                 : (&stage_frames[wheel_set + 19]));
                break;
            case 1:
                object_set_frame(me, (armadillo_armor) ? (&stage_frames[wheel_set + 7])
                                 : (&stage_frames[wheel_set + 20]));
                break;
            case 2:
                object_set_frame(me, (armadillo_armor) ? (&stage_frames[wheel_set + 8])
                                 : (&stage_frames[wheel_set + 16]));
                break;
            default:
                object_set_frame(me, (armadillo_armor) ? (&stage_frames[wheel_set + 9])
                                 : (&stage_frames[wheel_set + 17]));
                if ((unsigned short)(land_hit & MET_FLOOR)) {
                    me->state.all &= ~(BIT(ready) | BIT(curling));
                    me->state.b.ready = 1;
                }
                break;
            }
        } else if (me->state.b.rolling) {
            push_x = (me->facing.b.left) ? (-8) : (8);
            push_y = me->aim_y;
            land_hit = layer_render(me, 1, 0);
            me->x += push_x;
            me->y += push_y;
            object_set_frame(me, &stage_frames[wheel_set + 21 + ((me->steps++) >> 1)]);
            if (me->steps > (short)7)
                me->steps = 0;
            if ((unsigned short)(land_hit & (MET_FLOOR | MET_SIDE | MET_CEILING))) {
                if ((unsigned short)(land_hit & MET_CEILING)) {    /* the ceiling */
                    spawner.x = me->x;
                    spawner.y = me->top;
                    me->aim_y = 7;
                } else if (me->state.b.short_roll || (!((unsigned char)(rand() & 3)))
                        && ((unsigned short)(land_hit & MET_FLOOR))) {
                    me->state.b.short_roll = 0;
                    if ((unsigned short)(land_hit & MET_SIDE))
                        me->speed_x = (me->facing.b.left) ? (8) : (-8);
                    if ((unsigned short)(land_hit & MET_LEFT)) {
                        spawner.x = me->left;
                        spawner.y = me->y;
                    } else if ((unsigned short)(land_hit & MET_RIGHT)) {
                        spawner.x = me->right;
                        spawner.y = me->y;
                    } else if ((unsigned short)(land_hit & MET_FLOOR)) {
                        spawner.x = me->x;
                        spawner.y = me->bottom;
                    }
                    me->state.b.ready = 1;
                    me->state.b.rolling = 0;
                    me->weapon = 11;
                    me->speed_y -= 8;
                } else if ((unsigned short)(land_hit & MET_FLOOR)) {
                    spawner.x = me->x;
                    spawner.y = me->bottom;
                    me->aim_y = -7;
                } else if ((unsigned short)(land_hit & MET_SIDE)) {
                    if (!me->aim_y)
                        me->aim_y = -7;
                    spawner.x = ((unsigned short)(land_hit & MET_LEFT)) ? (me->left) : (me->right);
                    spawner.y = me->y;
                    me->facing.all ^= 0x80;
                }
                spawner.facing.all = 0;
                spawner.aim_x = 0;
                spawner.aim_y = 0;
                object_spawn(&spawner, OBJ_SMOKE);
                scratch = (rand() & 3) + 2;
                for (i = 0; i < scratch; i++) {
                    spawner.aim_x = (rand() & 0x1F) - 16;
                    spawner.aim_y = -8;
                    KEEP(spawner.frame, &stage_frames[wheel_set + 33 + rand() % 3]);
                    object_spawn(&spawner, OBJ_DEBRIS_FALLING);
                }
                shake = 15;
                sound_play(SND_HEAVY_LANDING);
            }
        } else if (me->state.b.firing) {
            if (player.x < me->x)
                me->facing.all = 0x80;
            else
                me->facing.all = 0;
            if (me->steps < (short)2) {
                if (armadillo_armor)
                    object_set_frame(me, &stage_frames[wheel_set + 5]);
                else
                    object_set_frame(me, &stage_frames[wheel_set + 13]);
            } else {
                object_set_frame(me, (armadillo_armor) ? (&stage_frames[wheel_set + 6])
                                 : (&stage_frames[wheel_set + 14]));
            }
            me->steps++;
            if (me->steps == (short)2) {
                spawner.x = me->points[4];
                spawner.y = me->points[5];
                spawner.facing.all = me->facing.all;
                spawner.aim_x = 4;
                object_spawn(&spawner, OBJ_ARMADILLO_SHOT);
                sound_play(SND_ARMADILLO_SHOT);
            } else if (me->steps > (short)23) {
                me->state.b.ready = 1;
                me->state.b.firing = 0;
                if (armadillo_armor)
                    object_set_frame(me, &stage_frames[wheel_set + 5]);
                else
                    object_set_frame(me, &stage_frames[wheel_set + 13]);
            }
            if (me->count > (short)0 && armadillo_shot_near(me, 3) != 0 || me->count <= (short)0
                    && armadillo_shot_near(me, 3) != 0) {
                me->state.b.ready = 1;
                me->state.b.firing = 0;
                me->weapon = 0;
                me->speed_x = (me->facing.b.left) ? (4) : (-4);
                armadillo_guard = 4;
                anim_goto(armored_armadillo_script, obj, 0x8005);
            }
        } else if (me->state.b.guarding) {
            land_hit = layer_render(me, 1, 3);
            me->x += push_x;
            me->y += push_y;
            if (player.x < me->x)
                me->facing.all = 0x80;
            else
                me->facing.all = 0;
            me->weapon = 11;
            if (armadillo_armor) {
                if (armadillo_guard) {
                    if (the_weapon != ELECTRIC_SPARK)
                        me->weapon = 0;
                    if (armadillo_guard > (short)1)
                        object_set_frame(me, &stage_frames[wheel_set + 3]);
                    else
                        object_set_frame(me, &stage_frames[wheel_set]);
                    armadillo_guard--;
                } else {
                    object_set_frame(me, &stage_frames[wheel_set]);
                }
            } else {
                object_set_frame(me, &stage_frames[wheel_set + 12]);
            }
            if (armadillo_shot_near(me, 3) != 0) {
                me->weapon = 0;
                me->speed_x = (me->facing.b.left) ? (4) : (-4);
                armadillo_guard = 4;
                if (me->steps < (short)4)
                    me->steps = ((unsigned short)(rand() & 3)) + 4;
            }
            me->steps--;
            if (me->steps <= (short)0) {
                me->state.b.ready = 1;
                me->state.b.guarding = 0;
            }
        }
        if (me->hits <= (short)32)
            meter_draw(0x12C, 56, me->hits, 32, boss_bar_frame);
        object_flash(me);
        object_hurt_player(me);
    } else if (!me->flags.spent) {
        me->wreck_time = 0;
        me->flags.spent = 1;
        object_set_frame(me, (armadillo_armor) ? (&stage_frames[wheel_set + 11])
                         : (&stage_frames[wheel_set + 19]));
        player.type = XT_SCENE;
        player.anim_step = 0;
        x_posed = 0;
        scratch = obj->type;
        palette_set_band(-1, type_bands[scratch].band, 3);
        palette_set_band(-1, type_bands[scratch].band + 1, 3);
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
            *((int *)INTO((stage_scroll + 28))) = room_right;
            camera_free = 1;
            camera_free_y = 1;
            gate->flags.spent = 1;
            sprites_loaded = GAME(stage_load_boss[stage]);
            player.type = XT_PLAY;
            player.anim_step = 0;
            music_play(0, 0);
        } else {
            stages_done |= DONE(STAGE_ARMORED_ARMADILLO);
            player.type = XT_WIN;
            player.anim_step = 0;
        }
    }
}
