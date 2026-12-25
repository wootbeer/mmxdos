/* Made by tools/port_enemies.py from match/enemies/vile.c: not to be edited. */
/* Vile: the fight with him, in Sigma's first stage. In his armor he can't be beaten (his hits and X's are
 * kept up): the shot that holds X ends that. Zero, in a capsule meanwhile, breaks out, leaps on the armor and
 * blows himself up with it; X's energy comes back, and Vile fights on foot. */
#include "enemy.h"

extern struct { unsigned short set, band; } type_bands[]; /* per type: its palette set and its band */
extern int stage_part;                  /* the part of a fortress stage being loaded */
extern int stage_load_boss[];           /* 13 routines */
extern int block_set;                   /* these: where a kind's frames start in stage_frames */
extern unsigned short anim_cmd;         /* the command of the script's step anim_run has come to */
extern unsigned short camera_free;      /* (word) 0 while a fight holds the camera */
extern unsigned short camera_sliding;   /* (word) set while it slides there */
extern int camera_target_x;             /* where the camera slides to, 4 pixels a frame */
extern int stage_scroll;                /* -> the stage's scroll: +0x18 its left, +0x1C its right */
extern short anim_args;                 /* anim_run's command's arguments (words) */
extern unsigned short x_posed;          /* X has his talking pose, set once a scene */
extern int type_slots[];                /* objects in a group, by type */
extern int probe_w;                     /* layer_render's probe: w, then dx at 29F230, h 29F25C, dy 29F234 */
extern int stages_done;                 /* a bit per stage beaten (0: the intro) */
extern int vile_sample, net_set, scratch, rider_set, zero_set, sprites_loaded, vile_punch_body[],
        vile_punch_arm[], vile_rise[], vile_walk[], vile_punch[], camera_x, player_distance,
        vile_hold[], vile_hold_body[], vile_hold_arm[], light_next, player_energy_max,
        vile_fire[], vile_land[], vile_crouch[], vile_bob_up[], room_right, probe_dy,
        probe_h, probe_dx;
extern unsigned short vile_charging, land_hit, anim_arg_2, camera_free_y;
extern char vile_script[], x_frame_80[], vile_script2[], boss_bar_frame[];
extern void palette_set_band(int set, int band, int unused);
extern void object_reset(struct object *obj, struct object *spot, int type, struct frame *frame, int hits);
extern void object_save_box(struct object *obj);
extern short object_hurt_player(struct object *obj);
extern unsigned short layer_render(struct object *obj, int layer, short flags);
extern void anim_run(struct anim_step *script, struct object *obj);
extern void music_play(int song, int loops), music_stop(void), music_set_volume(int volume, int ms);
extern void music_set_volume(int volume, int ms);
extern void anim_goto(struct anim_step *script, struct object *obj, unsigned short label);
extern void object_spawn_at(struct object *obj, struct object *from, int dx, int dy, struct frame *frame);
extern void object_flash(struct object *obj);
extern void anim_call(struct anim_step *script, struct object *obj, unsigned short label);
extern void meter_draw(int x, int y, int units, int max, struct frame *icon);
extern int dialog_run(int speaker, unsigned short page);
extern int vile_seat2(struct object *p0);
extern void vile_piece(int dx, int dy, struct frame *frame);
extern void object_place(struct object *obj, struct object *spot, struct frame *frame);
extern void vile_field_bursts(int dx, int dy);
extern short vile_catch_shot(struct object *p0);
extern int object_face_player();
extern void vile_sound_next(int sample);
#include "vile.h"

/* the state of Vile in his ride armor (vile_intro.c's, but for the first) */
#define holding_x      s0               /* X is where the armor's hand is */
#define takes_off      s1               /* a jump's first frame */
#define in_air         s2               /* till he lands */
#define landing        s3               /* his legs bend */
#define walking        s4               /* for his timer's frames */
#define active         s5               /* cleared as the armor is gone: Vile is on foot */
#define leaping        s6               /* a jump at X, the jet on for five frames */
#define punching       s7
#define turning        s8               /* to the other side, in a frame */
#define dash_starts    s9               /* his legs bend */
#define dashing        s10              /* for his timer's frames, or to a wall */
#define dash_ends      s11              /* his legs straighten */
#define DASH_BITS      (BIT(dash_starts) | BIT(dashing) | BIT(dash_ends))
#define firing         s12              /* the shot that holds X */
#define shot_out       s13              /* waits till that is gone */
#define caught_x       s15              /* it holds X: the fight is over */
/* the shot's */
#define flying         s0
/* and in his status */
#define V_FIGHTS       0x20             /* he fights, his moves picked at random, till his shot holds X */
#define V_PUNCHES      0x40             /* he punches as he dashes (in the intro only) */
#define bobbing        sliding          /* his legs bend and straighten, 48 frames */
/* the state of Vile on foot */
#define on_foot        s0               /* he is here */
#define filling        s1               /* his energy fills */
#define jumping        s2               /* past X */
#define rushing        s3               /* past X, along the ground */
#define stunning       s4               /* fires the shot that stuns X */
#define bombing        s5               /* jumps, and drops bombs at the top */
#define watching       s6               /* stands turned to X, 8 frames */
#define stun_used      s14              /* fired that shot not 64 frames ago */
#define ready          s15              /* this step is over, the script may go on */

/* the charging sound, on and on */
void vile_sound_next(int sample)
{
    if (sound_effects_on && vile_sample < 8)
        sound_replay(sample, SND_CHARGE_HUM, ROUTINE(vile_sound_next));
    else
        vile_sample = 8;
}

/* throws a piece of Zero's capsule: speed x, y, frame */
void vile_piece(int dx, int dy, struct frame *frame)
{
    KEEP(spawner.frame, frame);
    spawner.aim_x = dx;
    spawner.aim_y = dy;
    object_spawn(&spawner, OBJ_DEBRIS_FALLING);
}

/* a piece of the field that held X, flying off from where he is: speed x, y */
void vile_field_bursts(int dx, int dy)
{
    KEEP(spawner.frame, &stage_frames[net_set + 12]);
    spawner.x = player.x;
    spawner.y = player.y;
    spawner.aim_x = dx;
    spawner.aim_y = dy;
    object_spawn(&spawner, OBJ_VILE_FIELD_PIECE);
}

/* the fight with Vile: first in his ride armor, then on foot. NOT YET MATCHING: 89 of 2303
 * instructions differ. */
void enemy_76_vile(struct object *obj)
{
    long random;
    struct object *legs;                /* the armor's: they are what moves */
    long i;
    long said;
    struct object *zero;
    struct object *capsule;             /* Zero's; then the light round him as he charges */
    struct object *spark;               /* in the capsule */
    struct object *rider;               /* Vile in his armor: he has the state of it all */
    struct object *body;                /* the armor's */
    struct object *arm;
    struct object *shot;                /* also the jet at its back as it jumps, and dust */
    struct object *flame;               /* the jet at Vile's back, on foot */
    struct object *me;                  /* Vile on foot */

    zero = obj;
    capsule = &obj[1];
    spark = &obj[2];
    rider = &obj[3];
    legs = &obj[4];
    body = &obj[5];
    arm = &obj[6];
    shot = &obj[7];
    flame = obj;
    me = capsule;
    push_x = 0;
    push_y = 0;
    if ((!rider->flags.on_screen) && (!me->flags.on_screen)) {
        if ((!(stages_done & DONE_ZERO_DIES)) && obj->range_left + 24 <= player.x
            && player.x <= obj->range_right
                && player.y >= obj->check_top && player.y <= obj->check_bottom) {
            scratch = obj->type;
            palette_set_band(type_bands[scratch].set, type_bands[scratch].band, 3);
            palette_set_band(type_bands[scratch].set + 1, type_bands[scratch].band - 1, 3);
            palette_set_band(type_bands[scratch].set - 1, type_bands[scratch].band + 2, 3);
            if (!(stages_done & DONE_VILE_RUNS)) {
                FLAGS(rider) = 0;
                FLAGS_LOW(rider) |= F_DRAWN | F_ON_SCREEN;
                rider->state.all = 0;
                rider->state.b.active = 1;
                rider->aim_x = 0;
                object_reset(rider, obj, obj->type, &stage_frames[rider_set + 3], 0);
                FLAGS_LOW(body) |= F_SHOOTABLE | F_DRAWN | F_ON_SCREEN;
                body->weapon = 3;
                body->damage = 6;
                object_reset(body, obj, obj->type, &stage_frames[rider_set], 0x40);
                legs->type = obj->type;
                FLAGS_LOW(legs) |= F_SHOOTABLE | F_DRAWN | F_ON_SCREEN;
                legs->weapon = 3;
                object_reset(legs, obj, obj->type, &stage_frames[rider_set + 10], 0x40);
                FLAGS(arm) |= F_DRAWN | F_ON_SCREEN | F_LIST_2;
                arm->damage = 6;
                object_reset(arm, obj, obj->type, &stage_frames[rider_set + 15], 0);
                vile_seat2(rider);
                capsule->flags.drawn = 1;
                KEEP(capsule->frame, &stage_frames[zero_set + 37]);
                capsule->x = obj->spawn_x + 0x40;
                capsule->y = obj->spawn_y - HOST(capsule->frame)->bottom;
                capsule->facing.all = 0x80;
                object_set_frame(capsule, HOST(capsule->frame));
                spark->flags.drawn = 1;
                spark->x = capsule->points[1];
                spark->y = capsule->y;
                spark->facing.all = 0;
                object_set_frame(spark, &stage_frames[zero_set + 38]);
                spark->steps = 0;
                zero->flags.drawn = 1;
                KEEP(zero->frame, &stage_frames[zero_set + 7]);
                zero->x = capsule->x;
                zero->y = capsule->top - HOST(zero->frame)->bottom;
                zero->facing.all = 0x80;
                object_set_frame(zero, HOST(zero->frame));
            } else {
                rider->flags.on_screen = 0;
                rider->state.b.active = 0;
                object_reset(me, obj, 0x76, &stage_frames[net_set], 33);
                FLAGS_LOW(me) |= F_SHOOTABLE | F_DRAWN | F_ON_SCREEN;
                me->state.all = 0;
                me->state.all |= BIT(ready) | BIT(on_foot);
                me->weapon = 3;
                me->damage = 8;
                me->facing.all = 0x80;
            }
        } else if (stages_done & DONE_ZERO_DIES && stage_part <= 1 && obj->range_left + 24 <= player.x
                && player.x <= obj->range_right && player.y >= obj->check_top
                && player.y <= obj->check_bottom) {
            stage_part = 1;
            sprites_loaded = GAME(stage_load_boss[stage]);
        }
        vile_charging = 0;
    } else if (rider->state.b.active) {
        object_save_box(rider);
        object_save_box(legs);
        object_save_box(body);
        object_save_box(arm);
        if (rider->state.b.leaping) {
            if (!((unsigned char)(rider->state.all & (BIT(takes_off) | BIT(in_air))))) {
                rider->state.b.takes_off = 1;
                rider->aim_y = -8;
                rider->timer = 5;
            }
            if (!(rider->timer--)) {
                rider->state.b.leaping = 0;
                shot->flags.drawn = 0;
            }
        }
        if ((unsigned char)(rider->status.all & V_PUNCHES)) {
            scratch = (rider->steps++) * 3;
            if (vile_punch[scratch] >= 0) {
                object_set_frame(rider, &stage_frames[rider_set + vile_punch[scratch]]);
                object_set_frame(body, &stage_frames[rider_set + vile_punch_body[scratch]]);
                object_set_frame(arm, &stage_frames[rider_set + vile_punch_arm[scratch]]);
            } else {
                *((unsigned char *)(&rider->status.all)) &= ~V_PUNCHES;
                rider->steps = 0;
            }
            object_hurt_player(arm);
        }
        if (rider->status.b.bobbing) {
            scratch = (legs->steps >> 1) % 6;
            if (scratch < 3)
                object_set_frame(legs, &stage_frames[rider_set + vile_crouch[scratch]]);
            else
                object_set_frame(legs, &stage_frames[rider_set + vile_bob_up[scratch]]);
            vile_seat2(rider);
            legs->steps++;
            if (legs->steps > (short)47) {
                rider->status.b.bobbing = 0;
                legs->steps = 0;
            }
        } else if (rider->state.b.dash_starts) {
            scratch = legs->steps++;
            if (vile_crouch[scratch] >= 0) {
                object_set_frame(legs, &stage_frames[rider_set + vile_crouch[scratch]]);
                vile_seat2(rider);
            } else {
                *((unsigned char *)(((char *)(&rider->state)) + 1)) &=
                        ~((BIT(dash_starts) | BIT(dashing)) >> 8);
                rider->state.b.dashing = 1;
                legs->steps = 0;
                sound_play(SND_ARMOR_DASH);
            }
        } else if (rider->state.b.dashing) {
            push_x = (rider->facing.b.left) ? (-8) : (8);
            push_y = 0;
            land_hit = layer_render(legs, 1, 0);
            legs->x += push_x;
            object_set_frame(legs, HOST(legs->frame));
            vile_seat2(rider);
            if (!((unsigned char)(rider->timer & 3))) {
                spawner.x = (body->facing.b.left) ? (body->right) : (body->left);
                spawner.y = body->bottom;
                spawner.facing.all = body->facing.all;
                spawner.aim_x = 0;
                spawner.aim_y = 0;
                object_spawn(&spawner, OBJ_SMOKE);
            }
            if ((!(rider->timer--)) || ((unsigned short)(land_hit & MET_SIDE))) {
                *((unsigned char *)(((char *)(&rider->state)) + 1)) &=
                        ~((BIT(dashing) | BIT(dash_ends)) >> 8);
                rider->state.b.dash_ends = 1;
                rider->timer = 0;
            }
        } else if (rider->state.b.dash_ends) {
            scratch = legs->steps++;
            if (vile_rise[scratch] >= 0) {
                object_set_frame(legs, &stage_frames[rider_set + vile_rise[scratch]]);
                vile_seat2(rider);
            } else {
                rider->state.b.dash_ends = 0;
                legs->steps = 0;
            }
        } else if (rider->state.b.takes_off) {
            push_x = (rider->facing.b.left) ? (-rider->aim_x) : (rider->aim_x);
            push_y = rider->aim_y;
            layer_render(legs, 1, 3);
            legs->x += push_x;
            legs->y += push_y;
            object_set_frame(legs, &stage_frames[rider_set + 9]);
            vile_seat2(rider);
            rider->flags.landed = 0;
            *((unsigned char *)(&rider->state.all)) &= ~(BIT(takes_off) | BIT(in_air));
            rider->state.b.in_air = 1;
            sound_play(SND_ARMOR_JUMP);
        } else if (rider->state.b.in_air) {
            push_x = (rider->facing.b.left) ? (-rider->aim_x) : (rider->aim_x);
            land_hit = layer_render(legs, 1, 3);
            legs->x += push_x;
            legs->y += push_y;
            object_set_frame(legs, &stage_frames[rider_set + 9]);
            vile_seat2(rider);
            if (((unsigned short)(land_hit & MET_FLOOR)) || rider->flags.landed) {
                shot->x = body->points[4];
                shot->y = body->points[5];
                shot->facing.all = body->facing.all;
                object_spawn(shot, OBJ_RIDE_ARMOR_DUST);
                shot->x = body->points[6];
                shot->y = body->points[7];
                shot->facing.all = body->facing.all;
                object_spawn(shot, OBJ_RIDE_ARMOR_DUST);
                *((unsigned char *)(&rider->state.all)) &= ~(BIT(in_air) | BIT(landing));
                rider->state.b.landing = 1;
                legs->steps = 0;
                sound_play(SND_ARMOR_STEP_2);
            }
        } else if (rider->state.b.landing) {
            scratch = legs->steps++;
            if (vile_land[scratch] >= 0) {
                object_set_frame(legs, &stage_frames[rider_set + vile_land[scratch]]);
                vile_seat2(rider);
            } else {
                rider->state.b.landing = 0;
                legs->steps = 0;
            }
        } else if (rider->state.b.walking) {
            scratch = legs->steps >> 1;
            if (legs->steps > (short)13)
                legs->steps = 0;
            legs->x += (rider->facing.b.left) ? (-2) : (2);
            object_set_frame(legs, &stage_frames[block_set + vile_walk[scratch]]);
            vile_seat2(rider);
            if (legs->steps == (short)0)
                sound_play(SND_ARMOR_STEP_1);
            else if (legs->steps == (short)6)
                sound_play(SND_ARMOR_STEP_2);
            legs->steps++;
            if (!(rider->timer--)) {
                object_set_frame(legs, &stage_frames[rider_set + 10]);
                vile_seat2(rider);
                rider->state.b.walking = 0;
                legs->steps = 0;
            }
        } else if (rider->state.b.punching) {
            scratch = ((rider->steps++) >> 2) * 3;
            if (vile_punch[scratch] >= 0) {
                object_set_frame(rider, &stage_frames[rider_set + vile_punch[scratch]]);
                object_set_frame(body, &stage_frames[rider_set + vile_punch_body[scratch]]);
                object_set_frame(arm, &stage_frames[rider_set + vile_punch_arm[scratch]]);
            } else {
                rider->state.b.punching = 0;
                rider->steps = 0;
            }
            if (object_hurt_player(arm))
                sound_play(SND_ARMOR_PUNCH);
        } else if (rider->state.b.turning) {
            legs->facing.all ^= 0x80;
            object_set_frame(legs, &stage_frames[rider_set + 10]);
            vile_seat2(rider);
            rider->state.b.turning = 0;
        } else if (rider->state.b.firing) {
            if (!shot->state.b.flying) {
                object_spawn_at(shot, body, 0, 0, &stage_frames[rider_set + 19]);
                FLAGS(shot) |= F_DRAWN | F_ONCE_SEEN;
                shot->state.b.flying = 1;
                shot->steps = 0;
                rider->steps = 0;
            }
            scratch = rider->steps++;
            if (vile_fire[scratch] >= 0) {
                object_set_frame(rider, &stage_frames[rider_set + vile_fire[scratch]]);
            } else {
                *((unsigned char *)(((char *)(&rider->state)) + 1)) &= ~((BIT(firing) | BIT(shot_out)) >> 8);
                rider->state.b.shot_out = 1;
                rider->steps = 0;
            }
        } else if (rider->state.b.shot_out) {
            if (!shot->state.b.flying)
                rider->state.b.shot_out = 0;
        } else if ((unsigned short)(rider->status.all & V_FIGHTS)) {
            player_distance = (player.x - body->x < 0) ? (-(player.x - body->x)) : (player.x - body->x);
            if (player.x < rider->x && (!rider->facing.b.left))
                rider->state.b.turning = 1;
            else if (player.x > rider->x && rider->facing.b.left)
                rider->state.b.turning = 1;
            else if (rider->state.b.caught_x)
                *((unsigned char *)(&rider->status.all)) &= ~V_FIGHTS;
            else if (!((unsigned short)(rider->state.all & DASH_BITS))) {
                switch (rand() % 6) {
                case 0:
                    rider->state.b.walking = 1;
                    rider->timer = 7;
                    break;
                case 1:
                    rider->state.b.dash_starts = 1;
                    rider->timer = player_distance / 8;
                    break;
                case 2:
                    rider->state.b.leaping = 1;
                    rider->aim_x = player_distance / 9;
                    break;
                default:
                    if (player_distance <= 32 && player.hits > (short)4)
                        rider->state.b.punching = 1;
                    if (player.hits <= (short)4 && (!(rand() % 2)) && (!shot->state.b.flying)
                            && (!rider->state.b.caught_x))
                        rider->state.b.firing = 1;
                    break;
                }
            }
        } else {
            anim_run(vile_script, obj);
            switch (anim_cmd) {
            case 1:                     /* the camera slides to where they fight, X stands still */
                camera_free = 0;
                camera_sliding = 1;
                camera_target_x = obj->range_left;
                player.type = XT_SCENE;
                break;
            case 2:                     /* and is held there */
                if (!camera_sliding) {
                    *((int *)INTO((stage_scroll + 24))) = camera_x;
                    *((int *)INTO((stage_scroll + 28))) = camera_x + 0x140;
                    obj->anim_step++;
                }
                break;
            case 3:                     /* a dialog */
                said = dialog_run(anim_args, anim_arg_2);
                if (said & 0x8000)
                    obj->anim_step++;
                break;
            case 4:                     /* Zero talks in his capsule */
                said = dialog_run(anim_args, anim_arg_2);
                if (said & 0x4000) {
                    if ((said & 0x3FFF) == 1)
                        object_set_frame(zero, &stage_frames[zero_set + 8]);
                    else
                        object_set_frame(zero, &stage_frames[zero_set + 7]);
                }
                if (said & 0x8000)
                    obj->anim_step++;
                break;
            case 5:                     /* the fight: Vile dashes in */
                rider->timer = 20;
                rider->state.b.dashing = 1;
                *((unsigned char *)(&rider->status.all)) |= V_FIGHTS;
                music_play(2, 0);
                sound_play(SND_ARMOR_DASH);
                player.type = XT_PLAY;
                break;
            case 6:                     /* X is held: walks to 64 pixels right of him, the music fades */
                if (!((unsigned short)(rider->state.all & DASH_BITS))) {
                    player_distance = player.x + 0x40 - body->x;
                    if (player_distance >= 0 && rider->facing.b.left)
                        rider->state.b.turning = 1;
                    else if (player_distance < 0 && (!rider->facing.b.left)) {
                        rider->state.b.turning = 1;
                    } else {
                        rider->state.b.walking = 1;
                        rider->timer = ((player_distance < 0) ? (-player_distance) : (player_distance)) / 2;
                        obj->anim_step++;
                        music_set_volume(0, 500);
                    }
                }
                break;
            case 7:                     /* turns to him */
                if (player.x < rider->x && (!rider->facing.b.left))
                    rider->state.b.turning = 1;
                else if (player.x > rider->x && rider->facing.b.left)
                    rider->state.b.turning = 1;
                else
                    obj->anim_step++;
                break;
            case 8:                     /* the three parts' frames: his arm reaches for X, or holds him */
                object_set_frame(rider, &stage_frames[rider_set + vile_hold[anim_args]]);
                object_set_frame(body, &stage_frames[rider_set + vile_hold_body[anim_args]]);
                object_set_frame(arm, &stage_frames[rider_set + vile_hold_arm[anim_args]]);
                break;
            case 9:                     /* the same, X in his hand */
                rider->state.b.holding_x = 1;
                object_set_frame(rider, &stage_frames[rider_set + vile_hold[anim_args]]);
                object_set_frame(body, &stage_frames[rider_set + vile_hold_body[anim_args]]);
                object_set_frame(arm, &stage_frames[rider_set + vile_hold_arm[anim_args]]);
                player.type = XT_POSE;
                break;
            case 10:                    /* walks to 88 pixels from the screen's left */
                player_distance = camera_x + 0x58 - body->x;
                if (player_distance >= 0 && rider->facing.b.left)
                    rider->state.b.turning = 1;
                else if (player_distance < 0 && (!rider->facing.b.left)) {
                    rider->state.b.turning = 1;
                } else {
                    rider->state.b.walking = 1;
                    rider->timer = ((player_distance < 0) ? (-player_distance) : (player_distance)) / 2;
                    obj->anim_step++;
                }
                break;
            case 11:                    /* lets X go */
                rider->state.b.holding_x = 0;
                player.type = XT_TALK;
                player.facing.all = 0;
                player.anim_step = 0;
                break;
            case 12:                    /* walks to where he started */
                player_distance = obj->spawn_x - body->x;
                if (player_distance >= 0 && rider->facing.b.left)
                    rider->state.b.turning = 1;
                else if (player_distance < 0 && (!rider->facing.b.left)) {
                    rider->state.b.turning = 1;
                } else {
                    rider->state.b.walking = 1;
                    rider->timer = ((player_distance < 0) ? (-player_distance) : (player_distance)) / 2;
                    obj->anim_step++;
                }
                break;
            case 13:                    /* his legs bend and straighten */
                rider->status.b.bobbing = 1;
                rider->steps = 0;
                break;
            case 14:                    /* Zero stands up */
                object_set_frame(zero, &stage_frames[zero_set + 14]);
                zero->steps = 0;
                music_play(5, 0);
                break;
            case 15:                    /* he breaks out of the capsule and leaps on the armor */
                if (!zero->steps) {
                    capsule->flags.drawn = 0;
                    spark->flags.drawn = 0;
                    spawner.facing.all = 0x80;
                    spawner.y = capsule->y - 24;
                    spawner.x = capsule->x - 28;
                    vile_piece(-3, -4, &stage_frames[zero_set + 42]);
                    spawner.x = capsule->x - 20;
                    vile_piece(-4, -2, &stage_frames[zero_set + 45]);
                    spawner.x = capsule->x - 8;
                    vile_piece(-2, -3, &stage_frames[zero_set + 44]);
                    spawner.y = capsule->y - 18;
                    spawner.x = capsule->x - 16;
                    vile_piece(-2, -1, &stage_frames[zero_set + 45]);
                    spawner.x = capsule->x + 20;
                    vile_piece(2, -2, &stage_frames[zero_set + 43]);
                    spawner.y = capsule->y + 32;
                    spawner.x = capsule->x - 28;
                    vile_piece(-4, -2, &stage_frames[zero_set + 41]);
                    spawner.x = capsule->x + 8;
                    vile_piece(2, -3, &stage_frames[zero_set + 43]);
                    spawner.x = capsule->x + 12;
                    vile_piece(3, -4, &stage_frames[zero_set + 43]);
                    object_set_frame(zero, &stage_frames[zero_set + 14]);
                    zero->speed_y = -8;
                    zero->speed_x = -2;
                    sound_play(SND_BREAK);
                } else {
                    zero->x += zero->speed_x;
                    zero->y += zero->speed_y;
                    zero->speed_y++;
                    object_set_frame(zero,
                            &stage_frames[(zero->speed_y < 0) ? (zero_set + 15) : (zero_set + 16)]);
                }
                zero->steps++;
                if (zero->steps > (short)14) {
                    zero->x = arm->points[4];
                    zero->y = arm->points[5];
                    object_set_frame(zero, &stage_frames[zero_set + 17]);
                    obj->anim_step++;
                }
                break;
            case 16:                    /* he talks, holding on to it, then starts to charge */
                said = dialog_run(anim_args, anim_arg_2);
                if (said & 0x4000) {
                    if ((said & 0x3FFF) == 1)
                        object_set_frame(zero, &stage_frames[zero_set + 18]);
                    else
                        object_set_frame(zero, &stage_frames[zero_set + 17]);
                }
                if (said & 0x8000) {
                    object_set_frame(zero, &stage_frames[zero_set + 17]);
                    zero->speed_x = 8;
                    zero->speed_y = -5;
                    zero->steps = 0;
                    capsule->flags.drawn = 1;
                    capsule->x = zero->x;
                    capsule->y = zero->y;
                    capsule->facing.all = zero->facing.all;
                    object_set_frame(capsule, &stage_frames[zero_set + 30]);
                    music_set_volume(0, 0x3E8);
                    vile_charging = 1;
                    obj->anim_step++;
                }
                break;
            case 17:                    /* he blows up with it; behind the flash Vile stands there on foot */
                zero->steps++;
                if (zero->steps < (short)160) {
                    object_set_frame(capsule, &stage_frames[zero_set + 30 + zero->steps % 3]);
                    if (zero->steps > (short)80) {
                        spawner.x = (rand() & 0x3F) - 32 + zero->x;
                        spawner.y = (rand() & 0x3F) - 32 + zero->y;
                        object_spawn(&spawner, OBJ_EXPLOSION);
                    }
                } else if (zero->steps < (short)192) {
                    if (zero->steps == (short)160)
                        vile_charging = 0;
                    if (zero->steps == (short)168)
                        sound_play(SND_BIG_EXPLOSION);
                    light_next = (191 - zero->steps >> 1) + 32;
                    zero->x += zero->speed_x;
                    zero->y += zero->speed_y++;
                    object_set_frame(zero, &stage_frames[zero_set + 19]);
                } else if (zero->steps < (short)208) {
                    zero->flags.drawn = 0;
                    zero->state.all = 0;
                    capsule->flags.drawn = 0;
                    rider->flags.drawn = 0;
                    rider->state.all = 0;
                    rider->state.b.active = 1;
                    FLAGS_LOW(legs) &= ~(F_SHOOTABLE | F_DRAWN);
                    legs->state.all = 0;
                    FLAGS_LOW(body) &= ~(F_SHOOTABLE | F_DRAWN);
                    body->state.all = 0;
                    arm->flags.drawn = 0;
                    shot->flags.drawn = 0;
                    me->flags.drawn = 1;
                    object_place(me, obj, &stage_frames[net_set]);
                } else if (zero->steps < (short)240) {
                    light_next = (zero->steps - 208 >> 1) + 32;
                    if (zero->steps == (short)224)
                        music_play(1, 0);
                } else {
                    light_next = 15;
                    obj->anim_step++;
                }
                break;
            case 18:                    /* the field round X bursts, his energy fills */
                if (player.type != XT_SCENE) {
                    player.type = XT_SCENE;
                    player.anim_step = 0;
                    player.flags.hurt = 0;
                    player.count = 0;
                    x_posed = 1;
                    object_set_frame(&player, x_frame_80);
                    player.state.x.let_go = 1;
                    vile_field_bursts(0, -10);
                    vile_field_bursts(-7, -7);
                    vile_field_bursts(7, -7);
                    vile_field_bursts(-10, 0);
                    vile_field_bursts(10, 0);
                    vile_field_bursts(-7, 7);
                    vile_field_bursts(7, 7);
                    vile_field_bursts(0, 10);
                } else if (player.hits < player_energy_max) {
                    player.hits++;
                    sound_play(SND_ENERGY);
                } else {
                    x_posed = 0;
                    obj->anim_step++;
                }
                break;
            case 19:                    /* the fight on foot starts, by its own script */
                rider->flags.on_screen = 0;
                rider->state.b.active = 0;
                object_reset(me, obj, 0x76, &stage_frames[net_set], 33);
                FLAGS_LOW(me) |= F_SHOOTABLE | F_DRAWN | F_ON_SCREEN;
                me->state.all = 0;
                me->state.all |= BIT(ready) | BIT(on_foot);
                me->weapon = 3;
                me->damage = 8;
                me->facing.all = 0x80;
                stages_done |= DONE_VILE_RUNS;
                anim_goto(vile_script2, obj, 0x8000);
                break;
            }
        }
        if (spark->flags.drawn) {
            spark->steps++;
            switch (spark->steps) {
            case 1:
                spark->x = capsule->points[4];
                break;
            case 2:
                spark->x = capsule->points[6];
                break;
            case 3:
                spark->x = capsule->points[8];
                break;
            case 4:
                spark->x = capsule->points[10];
                break;
            case 5:
                spark->x = capsule->points[1];
                spark->steps = 0;
                break;
            }
            object_set_frame(spark, &stage_frames[zero_set + 38 + rand() % 3]);
        }
        if (rider->state.b.leaping) {
            shot->x = body->points[8];
            shot->y = body->points[9];
            shot->facing.all = body->facing.all;
            object_set_frame(shot, &stage_frames[block_set + 15]);
            shot->flags.drawn = 1;
        }
        if (rider->state.b.holding_x) {
            player.x = arm->points[4];
            player.y = arm->points[5];
            player.facing.all = arm->facing.all;
        }
        body->hits = 0x40;
        legs->hits = 0x40;
        object_hurt_player(body);
        if (player.hits <= (short)0)
            player.hits = 1;
        if (shot->state.b.flying && vile_catch_shot(shot))
            rider->state.b.caught_x = 1;
        if (body->flags.hurt)
            object_flash(body);
        else if (legs->flags.hurt)
            object_flash(legs);
    } else if (me->state.b.on_foot && me->hits > (short)0) {
        if (me->state.b.ready) {
            anim_run(vile_script2, obj);
            switch (anim_cmd) {
            case 1:                     /* the camera slides there, X stands still (Vile was met before) */
                camera_free = 0;
                camera_sliding = 1;
                camera_target_x = obj->range_left;
                player.type = XT_SCENE;
                music_play(1, 0);
                break;
            case 2:                     /* and is held there */
                if (!camera_sliding) {
                    *((int *)INTO((stage_scroll + 24))) = camera_x;
                    *((int *)INTO((stage_scroll + 28))) = camera_x + 0x140;
                    obj->anim_step++;
                }
                break;
            case 3:                     /* his energy fills */
                me->state.all &= ~(BIT(ready) | BIT(filling));
                me->state.b.filling = 1;
                me->steps = 0;
                break;
            case 4:                     /* the fight */
                player.type = XT_PLAY;
                music_play(2, 0);
                break;
            case 5:                     /* picks his next step at random */
                object_face_player(me);
                random = rand() & 0xFF;
                if (player.type == XT_STUNNED && me->state.b.stun_used)
                    anim_call(vile_script2, obj, 0x8005);
                else if (random < 0x70)
                    anim_call(vile_script2, obj, 0x8002);
                else if (random < 0xC0)
                    anim_call(vile_script2, obj, 0x8003);
                else if (random < 0xE0 && player.type != XT_STUNNED && (!me->state.b.stun_used))
                    anim_call(vile_script2, obj, 0x8004);
                else
                    anim_call(vile_script2, obj, 0x8005);
                break;
            case 6:                     /* jumps, to 64 pixels past X */
                me->state.all &= ~(BIT(ready) | BIT(jumping));
                me->state.b.jumping = 1;
                me->speed_x = (((me->facing.b.left) ? (player.x - 64) : (player.x + 64)) - me->x) / 27;
                me->speed_y = -14;
                me->steps = 0;
                break;
            case 7:                     /* rushes, to 64 pixels past X */
                me->state.all &= ~(BIT(ready) | BIT(rushing));
                me->state.b.rushing = 1;
                if (me->facing.b.left)
                    me->timer = ((player.x - 64 - me->x) / 10 < 0) ? (-((player.x - 64 - me->x) / 10))
                        : ((player.x - 64 - me->x) / 10);
                else
                    me->timer = ((player.x + 64 - me->x) / 10 < 0) ? (-((player.x + 64 - me->x) / 10))
                        : ((player.x + 64 - me->x) / 10);
                if (me->timer < (short)6)
                    me->timer = 6;
                me->steps = 0;
                break;
            case 9:                     /* jumps the same way, with bombs */
                me->state.all &= ~(BIT(ready) | BIT(bombing));
                me->state.b.bombing = 1;
                me->speed_x = (((me->facing.b.left) ? (player.x - 64) : (player.x + 64)) - me->x) / 27;
                me->speed_y = -14;
                me->steps = 0;
                me->timer = 0;
                break;
            case 8:                     /* fires the shot that stuns X */
                me->state.all &= ~(BIT(ready) | BIT(stun_used) | BIT(stunning));
                me->state.all |= BIT(stun_used) | BIT(stunning);
                me->steps = 0;
                flame->timer = 0;
                break;
            case 10:                    /* turns to X */
                me->state.all &= ~(BIT(ready) | BIT(watching));
                me->state.b.watching = 1;
                me->steps = 0;
                break;
            }
        }
        probe_dy = -12;
        probe_h = 12;
        probe_dx = -16;
        probe_w = 16;
        push_x = 0;
        push_y = 0;
        if (me->state.b.filling) {
            me->steps++;
            if (me->steps > (short)47) {
                me->state.b.filling = 0;
                me->state.b.ready = 1;
                player.type = XT_PLAY;
            }
            if (me->hits > (short)32 && me->steps > (short)7) {
                me->hits = 1;
                sound_play(SND_ENERGY);
            } else if (me->hits < (short)32) {
                me->hits++;
                sound_play(SND_ENERGY);
            }
        } else if (me->state.b.jumping) {
            land_hit = layer_render(me, 1, 1);
            me->x += push_x;
            me->y += push_y;
            if ((unsigned short)(land_hit & MET_FLOOR)) {
                flame->flags.drawn = 0;
                me->speed_x = 0;
                me->steps++;
                if (me->steps < (short)3)
                    object_set_frame(me, &stage_frames[net_set + 4]);
                else if (me->steps < (short)5) {
                    object_set_frame(me, &stage_frames[net_set + 1]);
                } else {
                    me->state.b.ready = 1;
                    me->state.b.jumping = 0;
                    object_set_frame(me, &stage_frames[net_set]);
                }
            } else if (me->speed_y > (-7)) {
                object_set_frame(me, &stage_frames[net_set + 3]);
                if ((unsigned char)(frame_parity & 2))
                    flame->flags.drawn = 0;
                else
                    flame->flags.drawn = 1;
                flame->x = me->x;
                flame->y = me->y;
                flame->facing.all = me->facing.all;
                object_set_frame(flame, &stage_frames[net_set + 9]);
            } else {
                object_set_frame(me, &stage_frames[net_set + 4]);
            }
        } else if (me->state.b.rushing) {
            me->x += (me->facing.b.left) ? (-8) : (8);
            me->timer--;
            if (me->timer <= (short)0) {
                me->state.b.ready = 1;
                me->state.b.rushing = 0;
                flame->flags.drawn = 0;
                object_set_frame(me, &stage_frames[net_set]);
            } else {
                me->steps++;
                if (me->steps < (short)3) {
                    object_set_frame(me, &stage_frames[net_set + 1]);
                } else {
                    object_set_frame(me, &stage_frames[net_set + 2]);
                    if ((unsigned char)(me->steps & 1)) {
                        spawner.x = (me->facing.b.left) ? (me->right) : (me->left);
                        spawner.y = me->bottom;
                        spawner.facing.all = me->facing.all;
                        spawner.aim_x = 0;
                        spawner.aim_y = -1;
                        object_spawn(&spawner, OBJ_SMOKE);
                    }
                    if (me->steps > (short)6) {
                        if ((unsigned char)(frame_parity & 2))
                            flame->flags.drawn = 0;
                        else
                            flame->flags.drawn = 1;
                        flame->x = me->x;
                        flame->y = me->y + 10;
                        flame->facing.all = me->facing.all;
                        object_set_frame(flame, &stage_frames[net_set + 9]);
                    }
                }
            }
        } else if (me->state.b.bombing) {
            if ((!me->speed_y) && me->timer < (short)12) {
                if (me->timer < (short)6)
                    object_set_frame(me, &stage_frames[net_set + 7]);
                else if (me->timer < (short)8)
                    object_set_frame(me, &stage_frames[net_set + 6]);
                else if (me->timer < (short)10)
                    object_set_frame(me, &stage_frames[net_set + 5]);
                else
                    object_set_frame(me, &stage_frames[net_set + 8]);
                if (me->timer == (short)0 || me->timer == (short)4) {
                    spawner.x = me->points[4];
                    spawner.y = me->points[5];
                    spawner.facing.all = me->facing.all;
                    spawner.aim_x = 0;
                    spawner.aim_y = 0;
                    object_spawn(&spawner, OBJ_SMOKE);
                    if (me->timer == (short)4)
                        spawner.aim_x = 3;
                    object_spawn(&spawner, OBJ_VILE_BOMB);
                }
                if ((unsigned char)(me->timer & 2))
                    me->x += 2;
                else
                    me->x -= 2;
                if ((unsigned char)(frame_parity & 2))
                    flame->flags.drawn = 0;
                else
                    flame->flags.drawn = 1;
                flame->x = me->x;
                flame->y = me->y;
                flame->facing.all = me->facing.all;
                object_set_frame(flame, &stage_frames[net_set + 9]);
                me->timer++;
            } else {
                land_hit = layer_render(me, 1, 1);
                me->x += push_x;
                me->y += push_y;
                if ((unsigned short)(land_hit & MET_FLOOR)) {
                    flame->flags.drawn = 0;
                    me->speed_x = 0;
                    me->steps++;
                    if (me->steps < (short)3)
                        object_set_frame(me, &stage_frames[net_set + 4]);
                    else if (me->steps < (short)5) {
                        object_set_frame(me, &stage_frames[net_set + 1]);
                    } else {
                        me->state.b.ready = 1;
                        me->state.b.bombing = 0;
                        object_set_frame(me, &stage_frames[net_set]);
                    }
                } else {
                    if (me->speed_y > 0)
                        object_set_frame(me, &stage_frames[net_set + 8]);
                    else if (me->speed_y > (-3))
                        object_set_frame(me, &stage_frames[net_set + 7]);
                    else if (me->speed_y > (-6))
                        object_set_frame(me, &stage_frames[net_set + 6]);
                    else if (me->speed_y > (-9))
                        object_set_frame(me, &stage_frames[net_set + 5]);
                    else
                        object_set_frame(me, &stage_frames[net_set + 4]);
                    if (me->speed_y > (-7)) {
                        if ((unsigned char)(frame_parity & 2))
                            flame->flags.drawn = 0;
                        else
                            flame->flags.drawn = 1;
                        flame->x = me->x;
                        flame->y = me->y;
                        flame->facing.all = me->facing.all;
                        object_set_frame(flame, &stage_frames[net_set + 9]);
                    }
                }
            }
        } else if (me->state.b.stunning) {
            me->steps++;
            if (me->steps < (short)3)
                object_set_frame(me, &stage_frames[net_set + 1]);
            else if (me->steps == (short)4) {
                me->x += (me->facing.b.left) ? (1) : (-1);
                object_set_frame(me, &stage_frames[net_set + 1]);
            } else if (me->steps == (short)5) {
                spawner.aim_x = (me->facing.b.left) ? (-10) : (10);
                spawner.x = me->points[4];
                spawner.y = me->points[5];
                spawner.facing.all = me->facing.all;
                object_spawn(&spawner, OBJ_VILE_STUN_SHOT);
            } else if (me->steps == (short)6) {
                me->x += (me->facing.b.left) ? (-1) : (1);
                object_set_frame(me, &stage_frames[net_set + 1]);
            } else if (me->steps > (short)7) {
                me->state.b.ready = 1;
                me->state.b.stunning = 0;
                object_set_frame(me, &stage_frames[net_set]);
            }
        } else if (me->state.b.watching) {
            object_face_player(me);
            object_set_frame(me, &stage_frames[net_set]);
            me->steps++;
            if (me->steps > (short)8) {
                me->state.b.ready = 1;
                me->state.b.watching = 0;
            }
        }
        if (me->state.b.stun_used) {
            flame->timer++;
            if (flame->timer > (short)63) {
                me->state.b.stun_used = 0;
                flame->timer = 0;
            }
        }
        if (me->hits <= (short)32)
            meter_draw(0x12C, 56, me->hits, 32, boss_bar_frame);
        object_flash(me);
        object_hurt_player(me);
    } else if (me->state.b.on_foot && (!me->flags.spent)) {
        me->wreck_time = 0;
        me->flags.spent = 1;
        object_set_frame(me, &stage_frames[net_set + 15]);
        flame->flags.drawn = 0;
        if (player.type != XT_PLAY) {
            player.state.x.let_go = 1;
            player.type = XT_PLAY;
            player.anim_step = 0;
        }
        music_set_volume(0, 500);
    } else if (me->state.b.on_foot && me->wreck_time < 128) {
        if (!((unsigned char)(me->wreck_time & 3)))
            me->y--;
        else if ((me->wreck_time & 3) == 2)
            me->y++;
        object_set_frame(me, &stage_frames[net_set + 15 + (me->wreck_time >> 1) % 3]);
        if (me->wreck_time > 111)
            me->flags.drawn = 0;
        else if (me->wreck_time > 79) {
            light_next = (111 - me->wreck_time >> 1) + 32;
            if (me->wreck_time == 88)
                sound_play(SND_BIG_EXPLOSION);
        } else if (me->wreck_time > 31) {
            spawner.x = me->x + ((rand() & 0x3F) - 32);
            spawner.y = me->y + ((rand() & 0x3F) - 32);
            object_spawn(&spawner, OBJ_EXPLOSION);
        }
        me->wreck_time++;
    } else if (me->state.b.on_foot && me->wreck_time < 160) {
        light_next = (me->wreck_time - 128 >> 1) + 32;
        me->wreck_time++;
    } else if (me->state.b.on_foot) {
        light_next = 15;
        for (i = 0; i < type_slots[obj->type]; i++) {
            FLAGS(&obj[i]) = 0;
            obj[i].state.all = 0;
        }
        *((int *)INTO((stage_scroll + 28))) = room_right;
        camera_free = 1;
        camera_free_y = 1;
        sprites_loaded = GAME(stage_load_boss[stage]);
    }
    if (vile_charging && vile_sample >= 8)
        vile_sample = sound_play_then(SND_CHARGE, ROUTINE(vile_sound_next));
    else if ((!vile_charging) && vile_sample < 8)
        vile_sample = 8;
}
