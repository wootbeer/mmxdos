/* Made by tools/port_enemies.py from match/enemies/sting_chameleon.c: not to be edited. */
/* Sting Chameleon: boss of stage 8.
 *
 * He comes in at the top of the room, unseen but for a flicker, and drops to the floor. Then, by chance, he
 * drops, lashes X with his tongue if he is near, leaps to the wall and swings from the ceiling by his tongue,
 * so that spikes fall; or fades out, comes up close to X and lashes at him; or fades out, goes up into the
 * corner on X's side and throws darts from his tail. A hit while he is open to it, or
 * the Boomerang Cutter, drops him. */
#include "enemy.h"

extern unsigned short anim_cmd;         /* the command of the script's step anim_run has come to */
extern unsigned short x_posed;          /* X has his talking pose, set once a scene */
extern int shake_time;                  /* set to 15 when X hits his head */
extern struct { unsigned short set, band; } type_bands[]; /* per type: its palette set and its band */
extern int type_slots[];                /* objects in a group, by type */
extern int stage_scroll;                /* -> the stage's scroll: +0x18 its left, +0x1C its right */
extern unsigned short camera_free;      /* (word) 0 while a fight holds the camera */
extern int stage_load_boss[];           /* 13 routines */
extern unsigned short camera_sliding;   /* (word) set while it slides there */
extern int stages_done;                 /* a bit per stage beaten (0: the intro) */
extern int drop_set, probe_dy, probe_h, scratch, light_next, room_right, sprites_loaded;
extern char sting_chameleon_script[], boss_bar_frame[];
extern unsigned short land_hit, camera_free_y;
extern void anim_run(struct anim_step *script, struct object *obj);
extern void anim_call(struct anim_step *script, struct object *obj, unsigned short label);
extern void anim_goto(struct anim_step *script, struct object *obj, unsigned short label);
extern void object_aim_at(struct object *obj, int x, int y, int speed);
extern void music_play(int song, int loops), music_stop(void), music_set_volume(int volume, int ms);
extern unsigned short layer_render(struct object *obj, int layer, short flags);
extern void object_step(struct object *obj);
extern short object_hurt_player(struct object *obj);
extern void meter_draw(int x, int y, int units, int max, struct frame *icon);
extern void object_flash(struct object *obj);
extern void palette_set_band(int set, int band, int unused);
extern void music_set_volume(int volume, int ms);
extern void object_reset(struct object *obj, struct object *spot, int type, struct frame *frame, int hits);
extern void chameleon_tongue(struct object *obj, struct object *tongue, long swing);
extern int object_face_player();
extern void chameleon_dart(long angle, struct object *tail);
extern void chameleon_tongue_frame(long body, struct object *tongue, long out);
extern short object_hurt_player_box(struct object *obj);
#include "sting_chameleon.h"

/* his state */
#define arriving     s0                 /* in at the top, then down to the floor */
#define taunting     s1                 /* shows his tongue twice as his energy fills */
#define dropping     s2                 /* to the floor */
#define leaping      s3                 /* to a side, till he is as high as he goes */
#define swinging     s4                 /* from the ceiling, by his tongue */
#define fading       s5                 /* fades out, moves unseen, fades in; nothing hits him */
#define darting      s6                 /* throws darts from his tail */
#define wall_lash    s7                 /* his tongue at X, hanging on the back wall */
#define floor_lash   s8                 /* the same, from the floor */
#define chasing      s13                /* with fading: moves on till he is near X */
#define exposed      s14                /* any weapon's hit drops him */
#define ready        s15                /* this step is over, the script may go on */

/* he hangs by his tongue, from the tongue's own place: which way it swings, 0-4 (2: straight down) */
void chameleon_tongue(struct object *obj, struct object *tongue, long swing)
{
    switch (swing) {
    case 0:
        KEEP(obj->frame, &stage_frames[drop_set + 34]);
        KEEP(tongue->frame, &stage_frames[drop_set + 35]);
        break;
    case 1:
        KEEP(obj->frame, &stage_frames[drop_set + 33]);
        KEEP(tongue->frame, &stage_frames[drop_set + 36]);
        break;
    case 2:
        KEEP(obj->frame, &stage_frames[drop_set + 32]);
        KEEP(tongue->frame, &stage_frames[drop_set + 37]);
        break;
    case 3:
        KEEP(obj->frame, &stage_frames[drop_set + 33]);
        KEEP(tongue->frame, &stage_frames[drop_set + 38]);
        break;
    case 4:
        KEEP(obj->frame, &stage_frames[drop_set + 34]);
        KEEP(tongue->frame, &stage_frames[drop_set + 39]);
        break;
    }
    object_set_frame(tongue, HOST(tongue->frame));
    if (obj->facing.b.left)
        obj->x = tongue->points[4] + HOST(obj->frame)->points[4];
    else
        obj->x = tongue->points[4] - HOST(obj->frame)->points[4];
    obj->y = tongue->points[5] - HOST(obj->frame)->points[5];
    object_set_frame(obj, HOST(obj->frame));
}

/* the tongue's frame: how far out it is, 0-2, by its slope (steps): level, down, steeply down */
void chameleon_tongue_frame(long body, struct object *tongue, long out)
{
    switch ((unsigned short)tongue->steps) {
    case 0:
        object_set_frame(tongue, &stage_frames[drop_set + 23 + out]);
        break;
    case 1:
        object_set_frame(tongue, &stage_frames[drop_set + 9 + out]);
        break;
    case 2:
        object_set_frame(tongue, &stage_frames[drop_set + 12 + out]);
        break;
    default:
        return;
    }
}

/* a dart from his tail, at an angle from straight down: 0, 30, 45, 60, 90; below 0: to his back */
void chameleon_dart(long angle, struct object *tail)
{
    long unused;
    long size;

    unused = 0;
    spawner.x = tail->points[4];
    spawner.y = tail->points[5];
    spawner.facing.all = tail->facing.all;
    if (((long)angle) < 0)
        size = -angle;
    else
        size = angle;
    switch (size) {
    case 0:
        spawner.aim_x = 0;
        spawner.aim_y = 8;
        KEEP(spawner.frame, &stage_frames[drop_set + 44]);
        break;
    case 30:
        spawner.aim_x = 3;
        spawner.aim_y = 7;
        KEEP(spawner.frame, &stage_frames[drop_set + 43]);
        break;
    case 45:
        spawner.aim_x = 5;
        spawner.aim_y = 5;
        KEEP(spawner.frame, &stage_frames[drop_set + 42]);
        break;
    case 60:
        spawner.aim_x = 7;
        spawner.aim_y = 3;
        KEEP(spawner.frame, &stage_frames[drop_set + 41]);
        break;
    case 90:
        spawner.aim_x = 8;
        spawner.aim_y = 0;
        KEEP(spawner.frame, &stage_frames[drop_set + 40]);
        break;
    }
    if (((long)angle) < 0) {
        spawner.facing.all ^= 0x80;
        spawner.aim_x = -spawner.aim_x;
    }
    if (tail->facing.b.left)
        spawner.aim_x = -spawner.aim_x;
    object_spawn(&spawner, OBJ_CHAMELEON_DART);
}

/* boss of stage 8. NOT YET MATCHING: 69 of 1427 instructions differ. */
void enemy_4B_sting_chameleon(struct object *obj)
{
    long near_x;
    long near_y;
    long corner_x;
    long corner_y;
    long next_x;
    long gap;
    long random;
    long mid;
    long x;
    long choice;
    long away_x;
    long away_y;
    long tongue_dx;
    long tongue_dy;
    long next_y;
    struct object *me;
    struct object *tail;                /* these two are the same object: his tail, while he throws darts */
    struct object *tongue;              /* or his tongue */
    struct object *gate;                /* what comes after him in the Sigma stages: the way out */
    long i;

    me = obj;
    tail = &obj[1];
    tongue = &obj[1];
    gate = &obj[2];
    if (!me->flags.on_screen) {
        if (player.x >= obj->range_left && player.x <= obj->range_right && player.y >= obj->check_top
                && player.y <= obj->check_bottom && (!camera_sliding)) {
            if ((!(stages_done & DONE(STAGE_STING_CHAMELEON))) || stage > STAGE_STING_CHAMELEON) {
                scratch = obj->type;
                palette_set_band(type_bands[scratch].set, type_bands[scratch].band, 3);
                object_reset(me, obj, 75, &stage_frames[drop_set], 33);
                FLAGS_LOW(me) |= F_SHOOTABLE | F_ON_SCREEN;
                me->state.all = 0;
                me->state.b.ready = 1;
                me->weapon = 6;
                me->damage = 4;
                me->speed_x = 0;
                me->speed_y = 0;
                tail->x = me->points[4];
                tail->y = me->points[5];
                tail->facing.all = 0;
                object_set_frame(tail, &stage_frames[drop_set + 27]);
                tongue->facing.all = me->facing.all;
                tongue->steps = 0;
                tongue->damage = 4;
                camera_free = 0;
                camera_free_y = 0;
            } else if (player.type == XT_PLAY) {
                FLAGS(me) = 0;
                player.type = XT_BEAM_OUT;
                player.anim_step = 0;
            }
        }
    } else if (me->hits > (short)0) {
        if (me->state.b.ready) {
            anim_run(sting_chameleon_script, obj);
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
            case 2:                     /* comes in at the top, all but unseen */
                me->flags.drawn = 1;
                me->state.b.ready = 0;
                me->state.b.arriving = 1;
                me->steps = 0;
                me->speed_x = -4;
                me->speed_y = 0;
                break;
            case 3:                     /* taunts X as his energy fills */
                me->state.b.ready = 0;
                me->state.b.taunting = 1;
                me->steps = 0;
                break;
            case 4:                     /* the fight starts */
                player.type = XT_PLAY;
                music_play(2, 0);
                break;
            case 6:                     /* drops to the floor */
                *((unsigned char *)(((char *)(&me->state)) + 1)) &= ~((BIT(ready) | BIT(exposed)) >> 8);
                me->state.b.dropping = 1;
                me->speed_x = 0;
                me->speed_y = 0;
                me->steps = 0;
                object_set_frame(me, &stage_frames[drop_set + 8]);
                break;
            case 14:                    /* if X is near, lashes at him from the floor */
                gap = player.x - me->x;
                if (gap < 0)
                    gap = -gap;
                if (gap < 64) {
                    *((unsigned char *)(((char *)(&me->state)) + 1)) &= ~((BIT(ready) | BIT(exposed)
                            | BIT(floor_lash)) >> 8);
                    me->state.b.floor_lash = 1;
                    object_face_player(me);
                    me->steps = 0;
                    tongue->timer = ((unsigned short)(rand() & 1)) + 1;
                    object_set_frame(me, &stage_frames[drop_set + 15]);
                } else {
                    me->state.b.ready = 1;
                }
                break;
            case 7:                     /* leaps to the left or right, to throw darts (5 in 8) or to swing */
                me->state.all &= ~(BIT(ready) | BIT(exposed) | BIT(leaping));
                me->state.b.leaping = 1;
                random = rand() & 0xFF;
                mid = (obj->range_left + obj->range_right) / 2;
                if (random < 0xA0) {
                    if (mid <= me->x) {
                        x = obj->range_left + 32;
                        me->facing.all = 0x80;
                    } else {
                        x = obj->range_right - 32;
                        me->facing.all = 0;
                    }
                    me->aim_x = (x - me->x) / 15;
                    me->speed_x = 0;
                    me->speed_y = -15;
                    anim_goto(sting_chameleon_script, obj, 0x8004);
                } else {
                    if (mid <= me->x) {
                        x = obj->range_left + 64;
                        me->facing.all = 0x80;
                    } else {
                        x = obj->range_right - 64;
                        me->facing.all = 0;
                    }
                    me->aim_x = (x - me->x) / 13;
                    me->speed_x = 0;
                    me->speed_y = -13;
                }
                object_set_frame(me, &stage_frames[drop_set + 8]);
                break;
            case 8:                     /* turns round and swings from the ceiling by his tongue */
                me->state.all &= ~(BIT(ready) | BIT(exposed) | BIT(swinging));
                me->state.b.swinging = 1;
                if (me->facing.b.left) {
                    me->facing.all = 0;
                    tail->facing.all = 0;
                } else {
                    me->facing.all = 0x80;
                    tail->facing.all = 0x80;
                }
                tongue->flags.drawn = 1;
                tongue->x = me->x;
                tongue->y = obj->check_top;
                tongue->timer = ((unsigned short)(rand() & 3)) + 3;
                tongue->steps = 0;
                chameleon_tongue(me, tongue, 2);
                break;
            case 12:                    /* fades out and comes up close to X */
                me->state.all &= ~(BIT(ready) | BIT(exposed) | BIT(chasing) | BIT(fading));
                me->state.all |= BIT(chasing) | BIT(fading);
                me->timer = 0;
                if (obj->range_left + 0x90 <= player.x)
                    near_x = player.x - 56 - (rand() & 7);
                else
                    near_x = player.x + 56 + (rand() & 7);
                near_y = obj->check_bottom - 56 - (rand() & 0xF);
                object_aim_at(me, near_x, near_y, 4);
                object_set_frame(me, &stage_frames[drop_set + 3]);
                break;
            case 13:                    /* lashes at X from the back wall, 1 to 4 times */
                me->state.all &= ~(BIT(ready) | BIT(exposed) | BIT(wall_lash));
                me->state.b.wall_lash = 1;
                object_face_player(me);
                me->steps = 0;
                tail->timer = ((unsigned short)(rand() & 3)) + 1;
                object_set_frame(me, &stage_frames[drop_set + 4]);
                break;
            case 10:                    /* fades out and goes up into the corner on X's side */
                me->state.all &= ~(BIT(ready) | BIT(exposed) | BIT(fading));
                me->state.b.fading = 1;
                me->timer = 0;
                if (obj->range_left + 0x90 <= player.x)
                    corner_x = obj->range_right - 28 - (rand() & 0x1F);
                else
                    corner_x = obj->range_left + 28 + (rand() & 0x1F);
                corner_y = (rand() & 0xF) + (obj->check_top + 28);
                object_aim_at(me, corner_x, corner_y, 4);
                object_set_frame(me, &stage_frames[drop_set + 3]);
                break;
            case 11:                    /* throws darts from his tail, 1 to 4 times */
                me->state.all &= ~(BIT(ready) | BIT(exposed) | BIT(darting));
                me->state.b.darting = 1;
                object_face_player(me);
                object_set_frame(me, &stage_frames[drop_set + 26]);
                tail->flags.drawn = 1;
                tail->x = me->x;
                tail->y = me->y;
                tail->facing.all = me->facing.all;
                object_set_frame(tail, &stage_frames[drop_set + 29]);
                tail->timer = ((unsigned short)(rand() & 3)) + 1;
                tail->steps = 0;
                break;
            case 5:                     /* picks what is next: 1 in 8 to drop, 3 in 8 to lash, 4 in 8 darts */
                choice = rand() & 0xFF;
                if (choice < 32)
                    anim_call(sting_chameleon_script, obj, 0x8001);
                else if (choice < 0x80)
                    anim_call(sting_chameleon_script, obj, 0x8005);
                else
                    anim_call(sting_chameleon_script, obj, 0x8003);
                break;
            }
        }
        if (me->flags.hurt && me->count == (short)22 && (me->state.b.exposed
                || (!((unsigned char)(me->state.all & (BIT(dropping) | BIT(leaping)))))
                && the_weapon == BOOMERANG_CUTTER)) {
            me->state.b.ready = 0;
            me->state.all = 0;
            me->state.b.dropping = 1;
            tail->flags.drawn = 0;
            me->speed_x = 0;
            me->speed_y = 0;
            me->steps = 0;
            anim_goto(sting_chameleon_script, obj, 0x8002);
            object_set_frame(me, &stage_frames[drop_set + 8]);
        }
        probe_dy = -16;
        probe_h = 16;
        push_x = 0;
        push_y = 0;
        if (me->state.b.arriving) {
            me->steps++;
            if (me->steps < (short)32) {
                if (me->steps > (short)15)
                    me->y += 2;
                object_set_frame(me, &stage_frames[drop_set + (me->steps >> 1 & 1)]);
            } else if (me->steps < (short)36)
                object_set_frame(me, &stage_frames[drop_set + 2]);
            else if (me->steps < (short)40)
                object_set_frame(me, &stage_frames[drop_set + 2]);
            else if (me->steps < (short)44) {
                object_set_frame(me, &stage_frames[drop_set + 4]);
            } else {
                land_hit = layer_render(me, 1, 3);
                me->x += push_x;
                me->y += push_y;
                if (me->steps < (short)46)
                    object_set_frame(me, &stage_frames[drop_set + 5]);
                else if (me->steps < (short)48)
                    object_set_frame(me, &stage_frames[drop_set + 6]);
                else
                    object_set_frame(me, &stage_frames[drop_set + 7]);
                if ((unsigned short)(land_hit & MET_FLOOR)) {
                    me->state.all &= ~(BIT(ready) | BIT(arriving));
                    me->state.b.ready = 1;
                }
            }
        } else if (me->state.b.taunting) {
            if (me->steps < (short)2)
                object_set_frame(me, &stage_frames[drop_set + 15]);
            else if (me->steps < (short)4)
                object_set_frame(me, &stage_frames[drop_set + 16]);
            else if (me->steps < (short)6)
                object_set_frame(me, &stage_frames[drop_set + 17]);
            else if (me->steps < (short)10)
                object_set_frame(me, &stage_frames[drop_set + 18]);
            else if (me->steps < (short)14)
                object_set_frame(me, &stage_frames[drop_set + 19]);
            else if (me->steps < (short)18)
                object_set_frame(me, &stage_frames[drop_set + 18]);
            else if (me->steps < (short)20)
                object_set_frame(me, &stage_frames[drop_set + 16]);
            else if (me->steps < (short)22)
                object_set_frame(me, &stage_frames[drop_set + 17]);
            else if (me->steps < (short)26)
                object_set_frame(me, &stage_frames[drop_set + 20]);
            else if (me->steps < (short)30)
                object_set_frame(me, &stage_frames[drop_set + 17]);
            else if (me->steps < (short)34)
                object_set_frame(me, &stage_frames[drop_set + 21]);
            else if (me->steps < (short)38)
                object_set_frame(me, &stage_frames[drop_set + 16]);
            else if (me->steps < (short)40) {
                object_set_frame(me, &stage_frames[drop_set + 22]);
                tongue->flags.drawn = 1;
                tongue->x = me->points[4];
                tongue->y = me->points[5];
                tongue->facing.all = me->facing.all;
                object_set_frame(tongue, &stage_frames[drop_set + 23]);
            } else if (me->steps < (short)42)
                object_set_frame(tongue, &stage_frames[24 + drop_set]);
            else if (me->steps < (short)44)
                object_set_frame(tongue, &stage_frames[drop_set + 25]);
            else if (me->steps < (short)46)
                object_set_frame(tongue, &stage_frames[drop_set + 24]);
            else if (me->steps < (short)48)
                object_set_frame(tongue, &stage_frames[drop_set + 23]);
            else if (me->steps < (short)52) {
                object_set_frame(tongue, &stage_frames[drop_set + 16]);
                tongue->flags.drawn = 0;
            } else if (me->steps < (short)54) {
                object_set_frame(me, &stage_frames[drop_set + 22]);
                tongue->flags.drawn = 1;
                tongue->x = me->points[4];
                tongue->y = me->points[5];
                tongue->facing.all = me->facing.all;
                object_set_frame(tongue, &stage_frames[drop_set + 23]);
            } else if (me->steps < (short)56)
                object_set_frame(tongue, &stage_frames[drop_set + 24]);
            else if (me->steps < (short)58)
                object_set_frame(tongue, &stage_frames[drop_set + 25]);
            else if (me->steps < (short)60)
                object_set_frame(tongue, &stage_frames[drop_set + 24]);
            else if (me->steps < (short)62)
                object_set_frame(tongue, &stage_frames[drop_set + 23]);
            else if (me->steps < (short)64) {
                object_set_frame(me, &stage_frames[drop_set + 16]);
                tongue->flags.drawn = 0;
            }
            me->steps++;
            if (me->steps > (short)63) {
                me->state.b.ready = 1;
                me->state.b.taunting = 0;
            }
            if (me->hits > (short)32) {
                me->hits = 1;
                sound_play(SND_ENERGY);
            } else if (me->hits < (short)32) {
                me->hits++;
                sound_play(SND_ENERGY);
            }
        } else if (me->state.b.dropping) {
            land_hit = layer_render(me, 1, 1);
            me->x += push_x;
            me->y += push_y;
            if ((unsigned char)(land_hit & MET_FLOOR)) {
                if (me->steps < (short)2)
                    object_set_frame(me, &stage_frames[drop_set + 15]);
                else if (me->steps < (short)4)
                    object_set_frame(me, &stage_frames[drop_set + 16]);
                else if (me->steps < (short)6)
                    object_set_frame(me, &stage_frames[drop_set + 17]);
                else if (me->steps < (short)8)
                    object_set_frame(me, &stage_frames[drop_set + 16]);
                else
                    object_set_frame(me, &stage_frames[drop_set + 15]);
                me->steps++;
                if (me->steps > (short)9) {
                    me->state.b.ready = 1;
                    me->state.b.dropping = 0;
                }
            } else {
                object_set_frame(me, &stage_frames[drop_set + 8]);
            }
        } else if (me->state.b.leaping) {
            push_y = 0;
            push_x = me->aim_x;
            me->speed_x = 0;
            land_hit = layer_render(me, 1, 1);
            me->x += push_x;
            me->y += push_y;
            object_set_frame(me, &stage_frames[drop_set + 8]);
            if (me->speed_y >= 0) {
                me->state.b.ready = 1;
                me->state.b.leaping = 0;
            }
        } else if (me->state.b.swinging) {
            tongue->steps++;
            if (tongue->steps < (short)4)
                chameleon_tongue(me, tongue, 2);
            else if (tongue->steps < (short)8)
                chameleon_tongue(me, tongue, 1);
            else if (tongue->steps < (short)12)
                chameleon_tongue(me, tongue, 0);
            else if (tongue->steps < (short)16)
                chameleon_tongue(me, tongue, 1);
            else if (tongue->steps < (short)20)
                chameleon_tongue(me, tongue, 2);
            else if (tongue->steps < (short)24)
                chameleon_tongue(me, tongue, 3);
            else if (tongue->steps < (short)28)
                chameleon_tongue(me, tongue, 4);
            else if (tongue->steps < (short)32)
                chameleon_tongue(me, tongue, 3);
            else if (tongue->steps < (short)36) {
                chameleon_tongue(me, tongue, 2);
            } else {
                tongue->timer--;
                if (tongue->timer > (short)0) {
                    chameleon_tongue(me, tongue, 1);
                    tongue->steps = 4;
                } else {
                    me->state.b.ready = 1;
                    me->state.b.swinging = 0;
                    tongue->flags.drawn = 0;
                    object_set_frame(me, &stage_frames[drop_set + 4]);
                }
            }
            if (!((unsigned char)(tongue->steps & 3))) {
                x = rand() % 17;
                spawner.x = (x << 4) + obj->range_left + 16;
                spawner.y = obj->check_top - 16;
                spawner.facing.all = 0;
                object_spawn(&spawner, OBJ_CHAMELEON_CEILING_SPIKE);
                shake_time = 4;
            }
        } else if (me->state.b.fading) {
            me->timer++;
            if (me->timer < (short)6)
                object_set_frame(me, &stage_frames[drop_set + 3]);
            else if (me->timer < (short)12)
                object_set_frame(me, &stage_frames[drop_set + 2]);
            else if (me->timer < (short)24)
                object_set_frame(me, &stage_frames[((unsigned char)(me->timer & 2)) ? (drop_set)
                                                   : (drop_set + 1)]);
            else if (me->steps > (short)0) {
                if ((unsigned char)(me->timer & 2))
                    object_set_frame(me, &stage_frames[drop_set]);
                else
                    object_set_frame(me, &stage_frames[drop_set + 1]);
                me->x += me->aim_x;
                me->y += me->aim_y;
                object_step(me);
                me->steps--;
                if (me->steps <= (short)0) {
                    if (me->state.b.chasing
                        && ((player.x - me->x < 0) ? (-(player.x - me->x)) : (player.x - me->x)) > 63) {
                        if (obj->range_left + 0x90 <= player.x)
                            next_x = player.x - 48 - (rand() & 0xF);
                        else
                            next_x = player.x + 48 + (rand() & 0xF);
                        next_y = obj->check_bottom - 48 - (rand() & 0xF);
                        object_aim_at(me, next_x, next_y, 4);
                    } else {
                        me->timer = 23;
                    }
                }
            } else if (me->timer < (short)30)
                object_set_frame(me, &stage_frames[drop_set + 2]);
            else if (me->timer < (short)36) {
                object_set_frame(me, &stage_frames[drop_set + 3]);
            } else {
                me->state.b.ready = 1;
                me->state.all &= ~(BIT(chasing) | BIT(fading));
                object_set_frame(me, &stage_frames[drop_set + 4]);
            }
        } else if (me->state.b.darting) {
            tail->steps++;
            if (tail->steps < (short)4)
                object_set_frame(tail, &stage_frames[drop_set + 29]);
            else if (tail->steps < (short)6)
                object_set_frame(tail, &stage_frames[drop_set + 28]);
            else if (tail->steps < (short)10)
                object_set_frame(tail, &stage_frames[drop_set + 27]);
            else if (tail->steps < (short)12)
                object_set_frame(tail, &stage_frames[drop_set + 28]);
            else if (tail->steps < (short)14) {
                object_set_frame(tail, &stage_frames[drop_set + 29]);
                if (tail->steps == (short)12) {
                    away_x = (player.x - me->x < 0) ? (-(player.x - me->x)) : (player.x - me->x);
                    away_y = player.y - me->y;
                    if (away_y < 0)
                        away_y = -away_y;
                    if (away_x < 32) {
                        chameleon_dart(0, tail);
                        chameleon_dart(-30, tail);
                        chameleon_dart(30, tail);
                    } else if (away_x >= away_y * 2) {
                        chameleon_dart(60, tail);
                        chameleon_dart(45, tail);
                        chameleon_dart(90, tail);
                    } else if (away_x * 2 <= away_y) {
                        chameleon_dart(30, tail);
                        chameleon_dart(0, tail);
                        chameleon_dart(45, tail);
                    } else {
                        chameleon_dart(45, tail);
                        chameleon_dart(30, tail);
                        chameleon_dart(60, tail);
                    }
                }
            } else if (tail->steps < (short)16)
                object_set_frame(tail, &stage_frames[drop_set + 30]);
            else if (tail->steps < (short)28) {
                me->state.b.exposed = 1;
                object_set_frame(tail, &stage_frames[drop_set + 31]);
            } else if (tail->steps < (short)32) {
                object_set_frame(tail, &stage_frames[drop_set + 30]);
            } else {
                tail->timer--;
                if (tail->timer > (short)0) {
                    me->state.b.exposed = 0;
                    object_set_frame(tail, &stage_frames[drop_set + 29]);
                    object_face_player(me);
                    tail->facing.all = me->facing.all;
                    tail->steps = 0;
                } else {
                    me->state.b.ready = 1;
                    me->state.b.exposed = 0;
                    me->state.b.darting = 0;
                    tail->flags.drawn = 0;
                    object_set_frame(me, &stage_frames[drop_set + 4]);
                }
            }
        } else if (me->state.b.wall_lash) {
            me->steps++;
            if (me->steps < (short)4) {
                me->state.b.exposed = 1;
                object_set_frame(me, &stage_frames[drop_set + 4]);
            } else if (me->steps < (short)8)
                object_set_frame(me, &stage_frames[drop_set + 5]);
            else if (me->steps < (short)12) {
                me->state.b.exposed = 0;
                object_set_frame(me, &stage_frames[drop_set + 6]);
                tongue->x = me->points[4];
                tongue->y = me->points[5];
                tongue->facing.all = me->facing.all;
                tongue_dx = (player.x - tongue->x < 0) ? (-(player.x - tongue->x)) : (player.x - tongue->x);
                tongue_dy = player.y - tongue->y;
                if (tongue_dy < 0)
                    tongue_dy = -tongue_dy;
                if (tongue_dx >= tongue_dy * 2)
                    tongue->steps = 0;
                else if (tongue_dx * 2 <= tongue_dy)
                    tongue->steps = 2;
                else
                    tongue->steps = 1;
            } else if (me->steps < (short)14) {
                tongue->flags.drawn = 1;
                chameleon_tongue_frame((long)AT(me), tongue, 0);
            } else if (me->steps < (short)16)
                chameleon_tongue_frame((long)AT(me), tongue, 1);
            else if (me->steps < (short)18)
                chameleon_tongue_frame((long)AT(me), tongue, 2);
            else if (me->steps < (short)20)
                chameleon_tongue_frame((long)AT(me), tongue, 1);
            else if (me->steps < (short)22)
                chameleon_tongue_frame((long)AT(me), tongue, 0);
            else if (me->steps < (short)26) {
                me->state.b.exposed = 1;
                tongue->flags.drawn = 0;
                object_set_frame(me, &stage_frames[drop_set + 6]);
            } else if (me->steps < (short)30) {
                object_set_frame(me, &stage_frames[drop_set + 5]);
            } else {
                tongue->timer--;
                if (tongue->timer > (short)0) {
                    object_face_player(me);
                    object_set_frame(me, &stage_frames[drop_set + 4]);
                    me->steps = 0;
                } else {
                    me->state.b.ready = 1;
                    me->state.b.exposed = 0;
                    me->state.b.wall_lash = 0;
                    object_set_frame(me, &stage_frames[drop_set + 4]);
                }
            }
            if (tongue->flags.drawn) {
                object_hurt_player(tongue);
                object_hurt_player_box(tongue);
            }
        } else if (me->state.b.floor_lash) {
            me->steps++;
            if (me->steps < (short)2)
                object_set_frame(me, &stage_frames[drop_set + 33]);
            else if (me->steps < (short)6)
                object_set_frame(me, &stage_frames[drop_set + 32]);
            else if (me->steps < (short)8) {
                object_set_frame(me, &stage_frames[drop_set + 22]);
                tongue->x = me->points[4];
                tongue->y = me->points[5];
                tongue->facing.all = me->facing.all;
                tongue->steps = 0;
            } else if (me->steps < (short)10) {
                tongue->flags.drawn = 1;
                chameleon_tongue_frame((long)AT(me), tongue, 0);
            } else if (me->steps < (short)12)
                chameleon_tongue_frame((long)AT(me), tongue, 1);
            else if (me->steps < (short)14)
                chameleon_tongue_frame((long)AT(me), tongue, 2);
            else if (me->steps < (short)16)
                chameleon_tongue_frame((long)AT(me), tongue, 1);
            else if (me->steps < (short)18)
                chameleon_tongue_frame((long)AT(me), tongue, 0);
            else if (me->steps < (short)20) {
                tongue->flags.drawn = 0;
                object_set_frame(me, &stage_frames[drop_set + 15]);
            } else {
                tongue->timer--;
                if (tongue->timer > (short)0) {
                    object_face_player(me);
                    object_set_frame(me, &stage_frames[drop_set + 15]);
                    me->steps = 0;
                } else {
                    me->state.b.ready = 1;
                    *((unsigned char *)(((char *)(&me->state)) + 1)) &= ~((BIT(exposed)
                            | BIT(floor_lash)) >> 8);
                    object_set_frame(me, &stage_frames[drop_set + 15]);
                }
            }
            if (tongue->flags.drawn) {
                object_hurt_player(tongue);
                object_hurt_player_box(tongue);
            }
        }
        if (me->hits <= (short)32)
            meter_draw(0x12C, 56, me->hits, 32, boss_bar_frame);
        object_flash(me);
        if (!me->state.b.fading) {
            me->flags.shootable = 1;
            object_hurt_player(me);
        } else {
            me->flags.shootable = 0;
        }
    } else if (!me->flags.spent) {
        me->wreck_time = 0;
        me->flags.spent = 1;
        FLAGS(tail) = 0;
        player.type = XT_SCENE;
        player.anim_step = 0;
        x_posed = 0;
        scratch = obj->type;
        palette_set_band(-1, type_bands[scratch].band, 3);
        palette_set_band(-1, type_bands[scratch].band + 1, 3);
        music_set_volume(0, 0x3E8);
    } else if (me->wreck_time < 96) {
        spawner.x = (rand() & 0x7F) - 64 + me->x;
        spawner.y = (rand() & 0x3F) - 32 + me->y;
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
            stages_done |= DONE(STAGE_STING_CHAMELEON);
            player.type = XT_WIN;
            player.anim_step = 0;
        }
    }
}
