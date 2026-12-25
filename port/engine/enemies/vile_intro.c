/* Made by tools/port_enemies.py from match/enemies/vile_intro.c: not to be edited. */
/* Vile intro: Vile in his ride armor, at the end of the intro. The battleship's lift brings him; he fights X
 * till a shot of his holds X, then takes X in the armor's hand and talks. Zero's shot breaks that arm off;
 * when the ship is back he jumps up to it. The first object is Vile himself and has the state of it all. */
#include "enemy.h"

extern unsigned short anim_cmd;         /* the command of the script's step anim_run has come to */
extern short anim_args;                 /* anim_run's command's arguments (words) */
extern unsigned short camera_sliding;   /* (word) set while it slides there */
extern int camera_target_x;             /* where the camera slides to, 4 pixels a frame */
extern int block_set;                   /* these: where a kind's frames start in stage_frames */
extern struct { unsigned short set, band; } type_bands[]; /* per type: its palette set and its band */
extern int scratch, rider_set, vile_intro_punch_body[], vile_intro_punch_arm[], vile_intro_land[],
        vile_intro_punch[],
        player_distance, vile_intro_hold[], vile_intro_hold_body[], vile_intro_hold_arm[], vile_intro_walk[];
extern char vile_intro_crouch[], vile_intro_rise[], vile_intro_script[], vile_intro_fire[];
extern unsigned short anim_arg_2, vile_scene;
extern void object_save_box(struct object *obj);
extern short object_hurt_player(struct object *obj);
extern unsigned short layer_render(struct object *obj, int layer, int flags);
extern void anim_run(struct anim_step *script, struct object *obj);
extern void music_set_volume(int volume, int ms);
extern int dialog_run(int speaker, unsigned short page);
extern void music_play(int song, int loops), music_stop(void), music_set_volume(int volume, int ms);
extern void object_spawn_at(struct object *obj, struct object *from, int dx, int dy, struct frame *frame);
extern void palette_set_band(int set, int band, int unused);
extern void object_reset(struct object *obj, struct object *spot, int type, struct frame *frame, int hits);
extern void object_flash(struct object *obj);
extern void vile_seat(struct object *obj);
extern short vile_catch_shot(struct object *obj);
extern void object_aim_at(struct object *obj, int x, int y, int speed);
extern void object_step(struct object *obj);
extern short hitbox_collide(struct object *a, struct object *b);
#include "vile_intro.h"

/* Vile's state */
#define aboard         s0               /* on the battleship's lift; the ship clears it */
#define takes_off      s1               /* a jump's first frame */
#define in_air         s2               /* till he lands */
#define landing        s3               /* his legs bend */
#define walking        s4               /* for his timer's frames */
#define active         s5               /* cleared, all of him is removed */
#define leaping        s6               /* a jump at X, the jet on for five frames */
#define punching       s7
#define turning        s8               /* to the other side, in a frame */
#define dash_starts    s9               /* his legs bend */
#define dashing        s10              /* for his timer's frames */
#define dash_ends      s11              /* his legs straighten */
#define DASH_BITS      (BIT(dash_starts) | BIT(dashing) | BIT(dash_ends))
#define firing         s12              /* the shot that holds X */
#define shot_out       s13              /* waits till that is gone */
#define caught_x       s15              /* it holds X: the fight is over */
/* the shot's */
#define flying         s0
/* Vile's status (his rider's): what he and the battleship tell each other */
#define V_HOLDS_X      0x1              /* he has X: the ship sends Zero in */
#define V_PUSHED       0x2              /* Zero's shot slides him back */
#define V_ZERO_GOES    0x4              /* Zero's shot has pushed him back: Zero may dash to X */
#define V_BOBS         0x8              /* the ship is gone: his armor bobs, five times */
#define V_BOBBED       0x10             /* it has */
#define V_FIGHTS       0x20             /* he fights, his moves picked at random, till his shot holds X */
#define V_PUNCHES      0x40             /* he punches as he dashes */
#define V_LEAVES       0x80             /* the ship is back: he jumps up to it */

/* Vile in his ride armor, at the end of the intro. NOT YET MATCHING: 24 of 973 instructions
 * differ. */
void enemy_17_vile_intro(struct object *obj)
{
    struct object *me;
    struct object *legs;                /* the armor's legs: they are what moves */
    struct object *body;                /* its body, on them */
    struct object *arm;                 /* its arm */
    struct object *shot;                /* the shot; the jet at its back as it jumps; dust */
    unsigned short met;

    me = obj;
    legs = &obj[1];
    body = &obj[2];
    arm = &obj[3];
    shot = &obj[4];
    push_x = 0;
    push_y = 0;
    if (!me->flags.on_screen) {
        scratch = obj->type;
        palette_set_band(type_bands[scratch].set, type_bands[scratch].band, 3);
        *((unsigned char *)(((char *)(&me->flags)) + 1)) = 0;
        FLAGS_LOW(me) &= F_IN_USE;
        FLAGS_LOW(me) |= F_DRAWN | F_ON_SCREEN;
        *((unsigned char *)(((char *)(&me->state)) + 1)) = 0;
        *((unsigned char *)(&me->state)) &= BIT(aboard);
        me->state.b.active = 1;
        me->aim_x = 0;
        object_reset(me, obj, obj->type, &stage_frames[rider_set + 3], 0);
        FLAGS_LOW(body) |= F_SHOOTABLE | F_DRAWN | F_ON_SCREEN;
        body->weapon = 3;
        body->damage = 4;
        object_reset(body, obj, obj->type, &stage_frames[rider_set], 64);
        legs->type = obj->type;
        FLAGS_LOW(legs) |= F_SHOOTABLE | F_DRAWN | F_ON_SCREEN;
        legs->weapon = 3;
        object_reset(legs, obj, obj->type, &stage_frames[rider_set + 10], 64);
        FLAGS(arm) |= F_DRAWN | F_ON_SCREEN | F_LIST_2;
        arm->damage = 4;
        object_reset(arm, obj, obj->type, &stage_frames[rider_set + 15], 0);
        vile_seat(obj);
    } else if (me->state.b.active) {
        object_save_box(me);
        object_save_box(legs);
        object_save_box(body);
        object_save_box(arm);
        if (me->state.b.leaping) {
            if (!((unsigned char)(me->state.all & (BIT(takes_off) | BIT(in_air))))) {
                me->state.b.takes_off = 1;
                me->aim_y = -8;
                me->timer = 5;
            }
            if (!(me->timer--)) {
                me->state.b.leaping = 0;
                shot->flags.drawn = 0;
            }
        }
        if ((unsigned char)(me->status.all & V_PUNCHES)) {
            scratch = (me->steps++) * 3;
            if (vile_intro_punch[scratch] >= 0) {
                object_set_frame(me, &stage_frames[rider_set + vile_intro_punch[scratch]]);
                object_set_frame(body, &stage_frames[rider_set + vile_intro_punch_body[scratch]]);
                object_set_frame(arm, &stage_frames[rider_set + vile_intro_punch_arm[scratch]]);
            } else {
                *((unsigned char *)(&me->status.all)) &= ~V_PUNCHES;
                me->steps = 0;
            }
            object_hurt_player(arm);
        }
        if (me->state.b.dash_starts) {
            scratch = legs->steps++;
            if (((int *)vile_intro_crouch)[scratch] >= 0) {
                object_set_frame(legs, &stage_frames[rider_set + ((int *)vile_intro_crouch)[scratch]]);
                vile_seat(obj);
            } else {
                *((unsigned char *)(((char *)(&me->state)) + 1)) &= ~((BIT(dash_starts) | BIT(dashing)) >> 8);
                me->state.b.dashing = 1;
                legs->steps = 0;
                sound_play(SND_ARMOR_DASH);
            }
        } else if (me->state.b.dashing) {
            legs->x += (me->facing.b.left) ? (-8) : (8);
            object_set_frame(legs, HOST(legs->frame));
            vile_seat(obj);
            if (!((unsigned char)(me->timer & 3))) {
                if (body->facing.b.left)
                    spawner.x = body->right;
                else
                    spawner.x = body->left;
                spawner.y = body->bottom;
                spawner.facing.all = body->facing.all;
                spawner.aim_x = 0;
                spawner.aim_y = 0;
                object_spawn(&spawner, OBJ_SMOKE);
            }
            if (!(me->timer--)) {
                *((unsigned char *)(((char *)(&me->state)) + 1)) &= ~((BIT(dashing) | BIT(dash_ends)) >> 8);
                me->state.b.dash_ends = 1;
                me->timer = 0;
            }
        } else if (me->state.b.dash_ends) {
            scratch = legs->steps++;
            if (((int *)vile_intro_rise)[scratch] >= 0) {
                object_set_frame(legs, &stage_frames[rider_set + ((int *)vile_intro_rise)[scratch]]);
                vile_seat(obj);
            } else {
                me->state.b.dash_ends = 0;
                legs->steps = 0;
            }
        }
        if ((unsigned char)(me->status.all & V_BOBS)) {
            vile_seat(obj);
            body->y += body->steps;
            object_set_frame(body, HOST(body->frame));
            object_spawn_at(me, body, 0, 0, HOST(me->frame));
            object_spawn_at(arm, body, 0, 0, HOST(arm->frame));
            body->steps++;
            if (body->steps > (short)4) {
                if (body->timer > (short)4) {
                    *((unsigned char *)(&me->status.all)) &= ~(V_BOBS | V_BOBBED);
                    *((unsigned char *)(&me->status.all)) |= V_BOBBED;
                    vile_seat(obj);
                } else {
                    body->timer++;
                    body->steps = 0;
                }
            }
        } else if (me->state.b.takes_off) {
            push_x = (me->facing.b.left) ? (-me->aim_x) : (me->aim_x);
            push_y = me->aim_y;
            layer_render(legs, 1, 3);
            legs->x += push_x;
            legs->y += push_y;
            object_set_frame(legs, &stage_frames[rider_set + 9]);
            vile_seat(obj);
            me->flags.landed = 0;
            *((unsigned char *)(&me->state)) &= ~(BIT(takes_off) | BIT(in_air));
            me->state.b.in_air = 1;
            sound_play(SND_ARMOR_JUMP);
        } else if (me->state.b.in_air) {
            push_x = (me->facing.b.left) ? (-me->aim_x) : (me->aim_x);
            met = layer_render(legs, 1, 3);
            legs->x += push_x;
            legs->y += push_y;
            object_set_frame(legs, &stage_frames[rider_set + 9]);
            vile_seat(obj);
            if (((unsigned short)(met & MET_FLOOR)) || me->flags.landed) {
                shot->x = body->points[4];
                shot->y = body->points[5];
                shot->facing.all = body->facing.all;
                object_spawn(shot, OBJ_RIDE_ARMOR_DUST);
                shot->x = body->points[6];
                shot->y = body->points[7];
                shot->facing.all = body->facing.all;
                object_spawn(shot, OBJ_RIDE_ARMOR_DUST);
                *((unsigned char *)(&me->state)) &= ~(BIT(in_air) | BIT(landing));
                me->state.b.landing = 1;
                legs->steps = 0;
                sound_play(SND_ARMOR_STEP_2);
            }
        } else if (me->state.b.landing) {
            scratch = legs->steps++;
            if (vile_intro_land[scratch] >= 0) {
                object_set_frame(legs, &stage_frames[rider_set + vile_intro_land[scratch]]);
                vile_seat(obj);
            } else {
                me->state.b.landing = 0;
                legs->steps = 0;
            }
        } else if (me->state.b.walking) {
            scratch = legs->steps >> 1;
            if (legs->steps > (short)13)
                legs->steps = 0;
            legs->x += (me->facing.b.left) ? (-2) : (2);
            object_set_frame(legs, &stage_frames[block_set + vile_intro_walk[scratch]]);
            vile_seat(obj);
            if (legs->steps == (short)0)
                sound_play(SND_ARMOR_STEP_1);
            else if (legs->steps == (short)6)
                sound_play(SND_ARMOR_STEP_2);
            legs->steps++;
            if (!(me->timer--)) {
                object_set_frame(legs, &stage_frames[rider_set + 10]);
                vile_seat(obj);
                me->state.b.walking = 0;
                legs->steps = 0;
            }
        } else if (me->state.b.punching) {
            scratch = ((me->steps++) >> 2) * 3;
            if (vile_intro_punch[scratch] >= 0) {
                object_set_frame(me, &stage_frames[rider_set + vile_intro_punch[scratch]]);
                object_set_frame(body, &stage_frames[rider_set + vile_intro_punch_body[scratch]]);
                object_set_frame(arm, &stage_frames[rider_set + vile_intro_punch_arm[scratch]]);
            } else {
                me->state.b.punching = 0;
                me->steps = 0;
            }
            if (object_hurt_player(arm))
                sound_play(SND_ARMOR_PUNCH);
        } else if (me->state.b.turning) {
            legs->facing.all ^= 0x80;
            object_set_frame(legs, &stage_frames[rider_set + 10]);
            vile_seat(obj);
            me->state.b.turning = 0;
        } else if (me->state.b.firing) {
            if (!shot->state.b.flying) {
                object_spawn_at(shot, body, 0, 0, &stage_frames[rider_set + 19]);
                FLAGS(shot) |= F_DRAWN | F_ONCE_SEEN;
                shot->state.b.flying = 1;
                shot->steps = 0;
                me->steps = 0;
            }
            scratch = me->steps++;
            if (((int *)vile_intro_fire)[scratch] >= 0) {
                object_set_frame(me, &stage_frames[rider_set + ((int *)vile_intro_fire)[scratch]]);
            } else {
                *((unsigned char *)(((char *)(&me->state)) + 1)) &= ~((BIT(firing) | BIT(shot_out)) >> 8);
                me->state.b.shot_out = 1;
                me->steps = 0;
            }
        } else if (me->state.b.shot_out) {
            if (!shot->state.b.flying)
                me->state.b.shot_out = 0;
        } else if ((unsigned char)(me->status.all & V_PUSHED)) {
            legs->x += 8;
            object_set_frame(legs, &stage_frames[rider_set + 10]);
            vile_seat(obj);
            if ((me->timer--) == (short)0) {
                *((unsigned char *)(&me->status.all)) &= ~(V_PUSHED | V_ZERO_GOES);
                *((unsigned char *)(&me->status.all)) |= V_ZERO_GOES;
            }
        } else if ((unsigned char)(me->status.all & V_FIGHTS)) {
            player_distance = (player.x - body->x < 0) ? (-(player.x - body->x)) : (player.x - body->x);
            if (player.x < me->x && (!me->facing.b.left))
                me->state.b.turning = 1;
            else if (player.x > me->x && me->facing.b.left)
                me->state.b.turning = 1;
            else if (me->state.b.caught_x)
                *((unsigned char *)(&me->status.all)) &= ~V_FIGHTS;
            else if (!((unsigned short)(me->state.all & DASH_BITS))) {
                switch (rand() % 6) {
                case 0:
                    me->state.b.walking = 1;
                    me->timer = 7;
                    break;
                case 1:
                    me->state.b.dash_starts = 1;
                    me->timer = player_distance / 8;
                    break;
                case 2:
                    me->state.b.leaping = 1;
                    me->aim_x = player_distance / 9;
                    break;
                default:
                    if (player_distance <= 32 && player.hits > (short)4)
                        me->state.b.punching = 1;
                    if (player.hits <= (short)4 && (!(rand() % 2)) && (!shot->state.b.flying)
                            && (!me->state.b.caught_x))
                        me->state.b.firing = 1;
                    break;
                }
            }
        } else {
            anim_run(vile_intro_script, me);
            switch (anim_cmd) {
            case 11:                    /* rides the lift down, till the ship lets him off */
                layer_render(legs, 1, 3);
                legs->x += push_x;
                legs->y += push_y;
                object_set_frame(legs, HOST(legs->frame));
                vile_seat(obj);
                if (!obj->state.b.aboard)
                    me->anim_step++;
                break;
            case 9:                     /* jumps off it */
                me->state.b.takes_off = 1;
                me->aim_y = -8;
                legs->speed_y = 0;
                sound_play(SND_ARMOR_JUMP);
                break;
            case 15:                    /* waits till his armor has bobbed; X may move */
                if ((unsigned char)(me->status.all & V_BOBBED)) {
                    *((unsigned char *)(&me->status.all)) &= ~V_BOBBED;
                    player.type = XT_PLAY;
                    me->anim_step++;
                }
                break;
            case 13:                    /* dashes, 40 frames */
                me->timer = 40;
                me->state.b.dashing = 1;
                sound_play(SND_ARMOR_DASH);
                break;
            case 14:                    /* punches as he does, till it ends */
                if (me->state.b.dashing)
                    *((unsigned char *)(&me->status.all)) |= V_PUNCHES;
                else
                    me->anim_step++;
                break;
            case 10:                    /* the fight */
                *((unsigned char *)(&me->status.all)) |= V_FIGHTS;
                break;
            case 1:                     /* walks to 64 pixels right of X */
                if (!((unsigned short)(me->state.all & DASH_BITS))) {
                    player_distance = player.x + 64 - body->x;
                    if (player_distance >= 0 && me->facing.b.left)
                        me->state.b.turning = 1;
                    else if (player_distance < 0 && (!me->facing.b.left)) {
                        me->state.b.turning = 1;
                    } else {
                        me->state.b.walking = 1;
                        me->timer = ((player_distance < 0) ? (-player_distance) : (player_distance)) / 2;
                        me->anim_step++;
                    }
                }
                break;
            case 2:                     /* turns to him */
                if (player.x < me->x && (!me->facing.b.left))
                    me->state.b.turning = 1;
                else if (player.x > me->x && me->facing.b.left)
                    me->state.b.turning = 1;
                else
                    me->anim_step++;
                break;
            case 3:                     /* the three parts' frames: his arm reaches for X */
                object_set_frame(me, &stage_frames[rider_set + vile_intro_hold[anim_args]]);
                object_set_frame(body, &stage_frames[rider_set + vile_intro_hold_body[anim_args]]);
                object_set_frame(arm, &stage_frames[rider_set + vile_intro_hold_arm[anim_args]]);
                break;
            case 4:                     /* takes X in his hand; the camera slides to them, the music fades */
                player.type = XT_POSE;
                player.x = arm->points[4];
                player.y = arm->points[5];
                camera_sliding = 1;
                camera_target_x = player.x - 0xA0;
                music_set_volume(0, 0x7D0);
                break;
            case 5:                     /* waits till it is there */
                if (camera_sliding == (unsigned short)0)
                    me->anim_step++;
                break;
            case 6:                     /* he talks */
                if (dialog_run(anim_args, anim_arg_2) & 0x8000)
                    me->anim_step++;
                break;
            case 7:                     /* the ship may send Zero in */
                *((unsigned char *)(&me->status.all)) |= V_HOLDS_X;
                vile_scene = 1;
                break;
            case 8:                     /* Zero's shot hits him: his arm breaks off and X falls */
                if (legs->flags.pushed) {
                    object_spawn(arm, OBJ_EXPLOSION);
                    arm->aim_x = -16;
                    arm->aim_y = -10;
                    object_spawn(arm, OBJ_DEBRIS);
                    body->flags.pushed = 0;
                    me->anim_step++;
                    *((unsigned char *)(&me->status.all)) |= V_PUSHED;
                    me->timer = 12;
                    object_set_frame(me, &stage_frames[rider_set + 3]);
                    object_set_frame(body, &stage_frames[rider_set]);
                    object_set_frame(arm, &stage_frames[rider_set + 14]);
                    arm->timer = 0;
                    player.type = XT_TALK;
                    player.state.x.let_go = 1;
                    player.anim_step = 0;
                    music_play(5, 0);
                }
                break;
            case 16:                    /* the stump smokes, till the ship is back: he jumps up */
                if ((unsigned short)(me->status.all & V_LEAVES)) {
                    *((unsigned char *)(&me->status.all)) &= ~V_LEAVES;
                    me->state.b.takes_off = 1;
                    me->aim_x = 0;
                    me->aim_y = -32;
                    legs->speed_x = 0;
                    legs->speed_y = 0;
                    me->anim_step++;
                } else {
                    met = arm->timer;
                    arm->timer++;
                    if (!((unsigned char)(met & 7))) {
                        spawner.x = arm->points[4];
                        spawner.y = arm->points[5];
                        spawner.facing.all = arm->facing.all;
                        spawner.aim_y = -4;
                        if ((unsigned char)(rand() & 1)) {
                            spawner.aim_x = -3;
                            spawner.y -= 8;
                        } else {
                            spawner.aim_x = 2;
                        }
                        object_spawn(&spawner, OBJ_SMOKE);
                    }
                }
                break;
            case 12:                    /* nothing (not in the script) */
                break;
            }
        }
        if (me->state.b.leaping) {
            shot->x = body->points[8];
            shot->y = body->points[9];
            shot->facing.all = body->facing.all;
            object_set_frame(shot, &stage_frames[block_set + 15]);
            shot->flags.drawn = 1;
        }
    } else {
        FLAGS(me) = 0;
        FLAGS(body) = 0;
        FLAGS(legs) = 0;
        FLAGS(arm) = 0;
        FLAGS(shot) = 0;
    }
    body->hits = 64;
    legs->hits = 64;
    object_hurt_player(body);
    if (player.hits <= (short)0)
        player.hits = 1;
    if (shot->state.b.flying && vile_catch_shot(shot))
        me->state.b.caught_x = 1;
    if (body->flags.hurt)
        object_flash(body);
    else if (legs->flags.hurt)
        object_flash(legs);
}

/* the armor's body on its legs, where they are now; Vile and the arm on the body */
void vile_seat(struct object *obj)
{
    struct object *arm;
    struct object *body;
    struct object *legs;

    legs = &obj[1];
    body = &obj[2];
    arm = &obj[3];
    body->x = legs->x;
    body->y = legs->top - HOST(body->frame)->points[3];
    body->facing.all = legs->facing.all;
    object_set_frame(body, HOST(body->frame));
    object_spawn_at(obj, body, 0, 0, HOST(obj->frame));
    object_spawn_at(arm, body, 0, 0, HOST(arm->frame));
}

/* the shot that holds X: aimed at him after two frames; returns 1 when it has him */
short vile_catch_shot(struct object *obj)
{
    long step;

    step = obj->steps >> 1;
    if (!step) {
        obj->steps++;
        return 0;
    }
    if (!obj->flags.drawn)
        obj->state.b.flying = 0;
    if (step == 1) {
        if (obj->steps == (short)2) {
            obj->x = obj->points[0];
            obj->y = obj->points[2];
            object_aim_at(obj, player.x, player.y, 4);
        }
        KEEP(obj->frame, &stage_frames[block_set + 7]);
        obj->steps++;
    } else {
        if (step == 2) {
            KEEP(obj->frame, &stage_frames[block_set + 8]);
            obj->steps++;
            goto L2;
        }
        if (step == 3) {
            KEEP(obj->frame, &stage_frames[block_set + 7]);
            obj->steps++;
        } else {
            obj->steps = 6;
            KEEP(obj->frame, &stage_frames[block_set + 8]);
        }
    }
L2:
    ;
    obj->x += obj->aim_x;
    obj->y += obj->aim_y;
    object_step(obj);
    object_set_frame(obj, HOST(obj->frame));
    if (((unsigned char)(hitbox_collide(&player, obj) & 2)) != 0) {
        obj->flags.drawn = 0;
        obj->state.b.flying = 0;
        player.type = XT_DROP;
        object_spawn(&player, OBJ_STUN_FIELD);
        return 1;
    }
    return 0;
}
