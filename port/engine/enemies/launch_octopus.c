/* Made by tools/port_enemies.py from match/enemies/launch_octopus.c: not to be edited. */
/* Launch Octopus: boss of stage 1. His legs, body, face and four arms are objects of their own, and so
 * are the two missile ports and the column of water he spins in. He fires from the ports or from his
 * arms, leaps at X, or swims up over him and spins, sucking him in: caught, X loses energy till he
 * shakes himself free or the octopus is hit. */
#include "enemy.h"

extern int type_slots[];                /* objects in a group, by type */
extern int stage_scroll;                /* -> the stage's scroll: +0x18 its left, +0x1C its right */
extern unsigned short camera_free;      /* (word) 0 while a fight holds the camera */
extern int stage_load_boss[];           /* 13 routines */
extern unsigned short x_posed;          /* X has his talking pose, set once a scene */
extern struct { unsigned short set, band; } type_bands[]; /* per type: its palette set and its band */
extern unsigned short anim_cmd;         /* the command of the script's step anim_run has come to */
extern int probe_w;                     /* layer_render's probe: w, then dx at 29F230, h 29F25C, dy 29F234 */
extern unsigned char keys_held;          /* the keys held now: K_ in names.h */
extern unsigned short camera_sliding;   /* (word) set while it slides there */
extern int stages_done;                 /* a bit per stage beaten (0: the intro) */
extern int light_next, room_right, sprites_loaded, scratch, missile_set, octopus_hold_frames[];
extern unsigned short camera_free_y, octopus_steps_kept, land_hit, octopus_settle_bob[], octopus_launch_bob[],
        octopus_port_bob[];
extern char launch_octopus_script[], x_frame_73[], x_frame_72[], boss_bar_frame[];
extern void music_play(int song, int loops), music_stop(void), music_set_volume(int volume, int ms);
extern void palette_set_band(int set, int band, int unused);
extern void music_set_volume(int volume, int ms);
extern void anim_run(struct anim_step *script, struct object *obj);
extern void anim_call(struct anim_step *script, struct object *obj, unsigned short label);
extern void object_aim_at(struct object *obj, int x, int y, int speed);
extern unsigned short layer_render(struct object *obj, int layer, short flags);
extern void anim_goto(struct anim_step *script, struct object *obj, unsigned short label);
extern void meter_draw(int x, int y, int units, int max, struct frame *icon);
extern void object_flash(struct object *obj);
extern short object_hurt_player(struct object *obj);
extern void object_reset(struct object *obj, struct object *spot, int type, struct frame *frame, int hits);
extern int octopus_turn(struct object *p0);
extern int octopus_missiles(int p0, int p1, int p2);
extern void object_spawn_at(struct object *obj, struct object *from, int dx, int dy, struct frame *frame);
extern void object_attach(struct object *part, struct object *to, struct frame *frame, short place);
extern PTR_TO(struct frame) octopus_back_arm_kept, octopus_back_low_kept, octopus_front_arm_kept,
        octopus_front_low_kept, octopus_body_kept,
        octopus_legs_kept;
extern unsigned short octopus_pose_frames[][6], octopus_spin_frames[][5];

/* his body's state */
#define sinking      s0                 /* to the floor, waving his arms */
#define spinning     s1                 /* and sucking X in */
#define leaping      s2                 /* the first frame of a leap */
#define rising       s3
#define falling      s4
#define water_starts s6                 /* the column of water */
#define water_on     s7
#define water_ends   s8
#define launching    s9                 /* a homing missile from each arm */
#define front_open   s10                /* the ports, 30 frames */
#define back_open    s11
#define posing       s12                /* as his energy fills */
#define swimming_up  s13
#define settling     s14                /* on the floor after a leap */
#define ready        s15                /* this step is over, the script may go on */
/* his legs' */
#define firing_back  s0                 /* standing, from a port */
#define firing_front s1
#define flinching    s2                 /* hit: 12 frames */

struct hold { unsigned short x:1; };    /* in the body's _0d: whether he holds X */
#include "launch_octopus.h"
#define HOLDS_X ((struct hold *) body->_0d)->x

/* NOT YET MATCHING: 328 of 2219 instructions differ, 195 of them only in a local's stack slot. */
void enemy_45_launch_octopus(struct object *obj)
{
    struct object *body;
    unsigned short i;
    struct object *front_arm;
    struct object *legs;
    struct frame *f;
    struct object *front_low_arm;
    struct object *face;                /* drawn while he flinches */
    struct object *back_arm;
    struct object *back_low_arm;
    struct object *back_port;
    struct object *water[6];
    struct object *front_port;
    short rise;
    struct object *gate;                /* after his own: the one that opens in Sigma's stage */

    legs = obj;
    front_arm = &obj[1];
    front_low_arm = &obj[2];
    body = &obj[3];
    face = &obj[4];
    back_arm = &obj[5];
    back_low_arm = &obj[6];
    back_port = &obj[7];
    front_port = &obj[8];
    gate = &obj[15];
    for (i = 0; i < (unsigned short)6; i++)
        water[i] = &obj[i + 9];
    if (!body->flags.on_screen) {
        if (player.x >= obj->range_left && player.x <= obj->range_right && player.y >= obj->check_top
                && player.y <= obj->check_bottom && (!camera_sliding)) {
            if ((!(stages_done & DONE(STAGE_LAUNCH_OCTOPUS))) || stage > 8) {
                scratch = obj->type;
                palette_set_band(type_bands[scratch].set, type_bands[scratch].band, 3);
                palette_set_band(type_bands[scratch].set + 1, type_bands[scratch].band + 1, 3);
                palette_set_band(type_bands[scratch].set + 2, type_bands[scratch].band + 2, 3);
                object_reset(legs, obj, 0x45, &stage_frames[missile_set + 3], 0);
                object_reset(body, obj, 0x45, &stage_frames[missile_set], 33);
                object_attach(back_arm, body, &stage_frames[missile_set + 19], 1);
                object_attach(front_arm, body, &stage_frames[missile_set + 19], 2);
                object_attach(back_low_arm, body, &stage_frames[missile_set + 61], 3);
                object_attach(front_low_arm, body, &stage_frames[missile_set + 61], 4);
                legs->flags.drawn = 1;
                legs->state.all = 0;
                FLAGS_LOW(body) |= F_SHOOTABLE | F_DRAWN | F_ON_SCREEN;
                body->weapon = 12;
                body->damage = 4;
                body->state.all = 0;
                body->state.b.ready = 1;
                *((unsigned short *)body->_0d) = 0;
                back_arm->flags.drawn = 1;
                front_arm->flags.drawn = 1;
                back_low_arm->flags.drawn = 1;
                front_low_arm->flags.drawn = 1;
                camera_free = 0;
                camera_free_y = 0;
            } else if (player.type == XT_PLAY) {
                FLAGS(obj) = 0;
                player.type = XT_BEAM_OUT;
            }
        }
    } else if (body->hits > (short)0) {
        if (body->state.b.ready) {
            anim_run(launch_octopus_script, obj);
            switch (anim_cmd) {
            case 1:                 /* X stops, once he can; the boss's music */
                if (player.type == XT_PLAY) {
                    player.type = XT_SCENE;
                    player.anim_step = 0;
                    x_posed = 0;
                    obj->anim_step++;
                    music_play(1, 0);
                }
                break;
            case 2:                 /* sinks to the floor */
                body->state.b.ready = 0;
                body->state.b.sinking = 1;
                body->steps = 0;
                break;
            case 12:                /* poses, as his energy fills */
                *((unsigned char *)(((char *)(&body->state)) + 1)) &= ~((BIT(ready) | BIT(posing)) >> 8);
                body->state.b.posing = 1;
                body->steps = 0;
                break;
            case 17:                /* the fight starts */
                player.type = XT_PLAY;
                music_play(2, 0);
                break;
            case 10:                /* the front port opens and fires */
                front_port->flags.drawn = 1;
                front_port->x = body->x;
                front_port->y = body->y;
                front_port->facing.all = body->facing.all;
                object_set_frame(front_port, &stage_frames[missile_set + 85]);
                octopus_missiles(front_port->points[4], front_port->points[5],
                        (signed char) front_port->facing.all);
                body->state.b.front_open = 1;
                front_port->steps = 30;
                break;
            case 11:                /* the back one */
                back_port->flags.drawn = 1;
                back_port->x = body->x;
                back_port->y = body->y;
                back_port->facing.all = body->facing.all;
                object_set_frame(back_port, &stage_frames[missile_set + 84]);
                octopus_missiles(back_port->points[4], back_port->points[5],
                        (signed char) back_port->facing.all);
                body->state.b.back_open = 1;
                back_port->steps = 30;
                break;
            case 15:                /* stands and fires from the front port */
                body->state.b.ready = 0;
                legs->state.b.firing_front = 1;
                legs->steps = 0;
                break;
            case 14:                /* from the back one */
                body->state.b.ready = 0;
                legs->state.b.firing_back = 1;
                legs->steps = 0;
                break;
            case 3:                 /* spins, in a column of water */
                body->state.b.ready = 0;
                body->state.all |= BIT(water_starts) | BIT(spinning);
                HOLDS_X = 0;
                body->steps = 0;
                body->timer = 72;
                body->aim_y = 2;
                body->weapon = 0;
                break;
            case 4:                 /* leaps at X */
                rise = (-20) + ((unsigned short)(rand() & 7));
                body->state.b.ready = 0;
                body->state.b.leaping = 1;
                {
                    long frames;

                    if (rise * 2 < 0)
                        frames = -(rise * 2);
                    else
                        frames = rise * 2;
                    body->aim_x = (player.x - body->x) / 2 / (frames + 1);
                }
                body->aim_y = rise;
                body->steps = 0;
                break;
            case 16:                /* off the floor, for the top of the screen over X */
                body->state.all &= ~(BIT(ready) | BIT(leaping));
                body->state.b.leaping = 1;
                body->steps = 0;
                object_aim_at(body, player.x, camera_y, 2);
                break;
            case 5:                 /* goes up */
                body->state.b.ready = 0;
                body->state.b.rising = 1;
                break;
            case 13:                /* swims the way he is aimed, to the ceiling */
                *((unsigned char *)(((char *)(&body->state)) + 1)) &= ~((BIT(ready) | BIT(swimming_up)) >> 8);
                body->state.b.swimming_up = 1;
                break;
            case 18:                /* has X: holds him */
                body->state.b.ready = 0;
                HOLDS_X = 1;
                player.type = XT_SHOW;
                body->steps = 0;
                body->timer = 0;
                break;
            case 6:                 /* comes down */
                body->state.b.ready = 0;
                body->state.b.falling = 1;
                body->state.b.water_on = 0;
                break;
            case 7:                 /* settles on the floor */
                *((unsigned char *)(((char *)(&body->state)) + 1)) &= ~((BIT(ready) | BIT(settling)) >> 8);
                body->state.b.settling = 1;
                body->steps = 0;
                break;
            case 8:                 /* homing missiles from the four arms */
                *((unsigned char *)(((char *)(&body->state)) + 1)) &= ~((BIT(ready) | BIT(launching)) >> 8);
                body->state.b.launching = 1;
                body->steps = 0;
                break;
            case 9:                 /* turns to X, and chooses what to do */
                octopus_turn(obj);
                scratch = rand() & 0xFF;
                if (scratch < 24)
                    anim_call(launch_octopus_script, obj, 0x8001);  /* homing missiles */
                else if (scratch < 64)
                    anim_call(launch_octopus_script, obj, 0x8002);  /* missiles from the ports */
                else if (scratch < 120)
                    anim_call(launch_octopus_script, obj, 0x8003);  /* over X, and spins */
                else if (scratch < 192)
                    anim_call(launch_octopus_script, obj, 0x8004);  /* a leap, firing */
                break;
            }
        }
        if (body->flags.hurt && (!legs->state.b.flinching) && (!body->state.b.spinning)
                && body->count == (short)23) {
            if (HOLDS_X) {
                HOLDS_X = 0;
                body->state.b.ready = 1;
                body->aim_x = 0;
                body->aim_y = -1;
                body->steps = 0;
                player.type = XT_PLAY;
            }
            octopus_steps_kept = legs->steps;
            legs->state.b.flinching = 1;
            legs->steps = 0;
        }
        if (body->state.b.water_starts) {
            water[0]->x = body->x;
            water[0]->y = camera_y - stage_frames[missile_set + 42].top;
            water[0]->facing.all = 0;
            water[0]->steps = 0;
            water[0]->hits = 1;
            object_set_frame(water[0], &stage_frames[missile_set + 42]);
            FLAGS(water[0]) |= F_DRAWN | F_LIST_2;
            for (i = 1; i < (unsigned short)6; i++) {
                water[i]->x = body->x;
                water[i]->y = water[i - 1]->bottom - stage_frames[missile_set + 42].top;
                water[i]->facing.all = 0;
                water[i]->steps = 0;
                water[i]->hits = 1;
                object_set_frame(water[i], &stage_frames[missile_set + 42]);
                FLAGS(water[i]) |= F_DRAWN | F_LIST_2;
            }
            body->state.b.water_starts = 0;
            body->state.b.water_on = 1;
        } else if (body->state.b.water_on) {
            for (i = 0; i < (unsigned short)6; i++) {
                scratch = water[i]->steps >> 1;
                water[i]->steps++;
                switch (scratch) {
                case 0:
                    f = &stage_frames[missile_set + 42];
                    break;
                case 2:
                    if (water[i]->steps == scratch * 2)
                        water[i]->facing.all ^= 0x80;
                case 1:
                    f = &stage_frames[missile_set + 43];
                    break;
                case 3:
                    f = &stage_frames[missile_set + 42];
                    break;
                default:
                    water[i]->facing.all ^= 0x80;
                    water[i]->steps = 0;
                    f = &stage_frames[missile_set + 42];
                }
                object_set_frame(water[i], f);
            }
            if (!water[0]->steps)
                sound_play(SND_SUCTION);
        } else if (body->state.b.water_ends) {
            for (i = 0; i < (unsigned short)6; i++)
                FLAGS(water[i]) = 0;
            body->state.b.water_ends = 0;
        }
        push_x = 0;
        push_y = 0;
        if (body->state.b.sinking) {
            legs->flags.drawn = 1;
            octopus_turn(obj);
            probe_w = 4;
            legs->speed_x = 0;
            if (legs->y < obj->check_top) {
                legs->speed_y = probe_w;
                push_y = legs->speed_y;
                land_hit = 0;
            } else {
                land_hit = layer_render(legs, 1, 3);
            }
            legs->x += push_x;
            legs->y += push_y;
            if ((unsigned short)(land_hit & MET_FLOOR)) {
                object_set_frame(legs, &stage_frames[missile_set + 1]);
                body->state.all &= ~(BIT(ready) | BIT(sinking));
                body->state.b.ready = 1;
            } else {
                object_set_frame(legs, &stage_frames[missile_set + 3]);
            }
            object_spawn_at(body, legs, 0, 0, &stage_frames[missile_set]);
            object_attach(back_arm, body, &stage_frames[missile_set + 19 + (body->steps >> 2)], 1);
            object_attach(front_arm, body, &stage_frames[(body->steps >> 2) + (missile_set + 19)], 2);
            object_attach(back_low_arm, body, &stage_frames[missile_set + 61 + (body->steps >> 2)], 3);
            object_attach(front_low_arm, body, &stage_frames[(body->steps >> 2) + (missile_set + 61)], 4);
            body->steps++;
            if (body->steps > (short)27)
                body->steps = 0;
        } else if (body->state.b.posing) {
            scratch = body->steps >> 2;
            object_set_frame(body, &stage_frames[octopus_pose_frames[scratch][0] + missile_set]);
            object_set_frame(legs, &stage_frames[octopus_pose_frames[scratch][1] + missile_set]);
            object_attach(back_arm, body, &stage_frames[missile_set + octopus_pose_frames[scratch][2]], 1);
            object_attach(front_arm, body, &stage_frames[missile_set + octopus_pose_frames[scratch][3]], 2);
            object_attach(back_low_arm, body, &stage_frames[octopus_pose_frames[scratch][4] + missile_set],
                    3);
            object_attach(front_low_arm, body, &stage_frames[missile_set + octopus_pose_frames[scratch][5]],
                    4);
            body->steps++;
            if (body->steps > (short)71) {
                body->state.b.ready = 1;
                body->state.b.posing = 0;
            }
            if (body->hits > (short)32) {
                body->hits = 1;
                sound_play(SND_ENERGY);
            } else if (body->hits < (short)32) {
                body->hits++;
                sound_play(SND_ENERGY);
            }
        } else if (legs->state.b.flinching) {
            legs->flags.drawn = 1;
            scratch = legs->steps >> 2;
            switch (scratch) {
            case 0:
                if (legs->steps == (short)0) {
                    KEEP(octopus_back_arm_kept, HOST(back_arm->frame));
                    KEEP(octopus_back_low_kept, HOST(back_low_arm->frame));
                    KEEP(octopus_front_arm_kept, HOST(front_arm->frame));
                    KEEP(octopus_front_low_kept, HOST(front_low_arm->frame));
                    KEEP(octopus_body_kept, HOST(body->frame));
                    KEEP(octopus_legs_kept, HOST(legs->frame));
                    if (!legs->speed_y)
                        legs->y -= 2;
                }
                object_set_frame(legs, &stage_frames[missile_set + 2]);
                object_spawn_at(body, legs, 0, 0, &stage_frames[missile_set]);
                face->flags.drawn = 1;
                object_spawn_at(face, body, 0, 0, &stage_frames[missile_set + 98]);
                object_attach(back_arm, body, &stage_frames[missile_set + 94], 1);
                object_attach(front_arm, body, &stage_frames[missile_set + 94], 2);
                object_attach(back_low_arm, body, &stage_frames[missile_set + 96], 3);
                object_attach(front_low_arm, body, &stage_frames[missile_set + 96], 4);
                legs->steps++;
                break;
            case 1:
                if ((!legs->speed_y) && legs->steps == (short)4)
                    legs->y -= 2;
                object_set_frame(legs, &stage_frames[missile_set + 2]);
                object_spawn_at(body, legs, 0, 0, &stage_frames[missile_set]);
                object_spawn_at(face, body, 0, 0, &stage_frames[missile_set + 98]);
                object_set_frame(legs, &stage_frames[missile_set + 2]);
                object_attach(back_arm, body, &stage_frames[missile_set + 95], 1);
                object_attach(front_arm, body, &stage_frames[missile_set + 95], 2);
                object_attach(back_low_arm, body, &stage_frames[missile_set + 97], 3);
                object_attach(front_low_arm, body, &stage_frames[missile_set + 97], 4);
                legs->steps++;
                break;
            case 2:
                if ((!legs->speed_y) && legs->steps == (short)8)
                    legs->y += 2;
                object_set_frame(legs, &stage_frames[missile_set + 2]);
                object_spawn_at(body, legs, 0, 0, &stage_frames[missile_set]);
                object_spawn_at(face, body, 0, 0, &stage_frames[missile_set + 98]);
                object_set_frame(legs, &stage_frames[missile_set + 2]);
                object_attach(back_arm, body, &stage_frames[missile_set + 94], 1);
                object_attach(front_arm, body, &stage_frames[missile_set + 94], 2);
                object_attach(back_low_arm, body, &stage_frames[missile_set + 96], 3);
                object_attach(front_low_arm, body, &stage_frames[missile_set + 96], 4);
                legs->steps++;
                break;
            default:
                if (!legs->speed_y)
                    legs->y += 2;
                object_set_frame(legs, HOST(octopus_legs_kept));
                object_spawn_at(body, legs, 0, 0, HOST(octopus_body_kept));
                object_attach(back_arm, body, HOST(octopus_back_arm_kept), 1);
                object_attach(front_arm, body, HOST(octopus_front_arm_kept), 2);
                object_attach(back_low_arm, body, HOST(octopus_back_low_kept), 3);
                object_attach(front_low_arm, body, HOST(octopus_front_low_kept), 4);
                face->flags.drawn = 0;
                legs->steps = octopus_steps_kept;
                legs->state.b.flinching = 0;
                break;
            }
        } else if (body->state.b.leaping) {
            octopus_turn(obj);
            push_x = body->aim_x;
            push_y = body->aim_y;
            legs->speed_x = 0;
            legs->speed_y = 0;
            land_hit = layer_render(legs, 1, 1);
            legs->x += push_x;
            legs->y += push_y;
            object_set_frame(legs, &stage_frames[missile_set + 3]);
            object_spawn_at(body, legs, 0, 0, &stage_frames[missile_set]);
            object_attach(back_arm, body, &stage_frames[missile_set + 19], 1);
            object_attach(front_arm, body, &stage_frames[missile_set + 19], 2);
            object_attach(back_low_arm, body, &stage_frames[missile_set + 61], 3);
            object_attach(front_low_arm, body, &stage_frames[missile_set + 61], 4);
            body->state.b.ready = 1;
            body->state.b.leaping = 0;
        } else if (body->state.b.rising) {
            octopus_turn(obj);
            land_hit = layer_render(legs, 1, 1);
            legs->x += push_x;
            legs->y += push_y;
            object_set_frame(legs, &stage_frames[missile_set + 3]);
            object_spawn_at(body, legs, 0, 0, &stage_frames[missile_set]);
            object_attach(back_arm, body, &stage_frames[missile_set + 19], 1);
            object_attach(front_arm, body, &stage_frames[missile_set + 19], 2);
            object_attach(back_low_arm, body, &stage_frames[missile_set + 61], 3);
            object_attach(front_low_arm, body, &stage_frames[missile_set + 61], 4);
            if (legs->speed_y > 0) {
                body->state.b.ready = 1;
                body->state.b.rising = 0;
            }
        } else if (body->state.b.falling) {
            octopus_turn(obj);
            land_hit = layer_render(legs, 1, 1);
            legs->x += push_x;
            legs->y += push_y;
            if ((unsigned short)(land_hit & MET_FLOOR)) {
                object_set_frame(legs, &stage_frames[missile_set + 1]);
                body->state.b.falling = 0;
                body->state.b.ready = 1;
            } else {
                object_set_frame(legs, &stage_frames[missile_set + 3]);
            }
            object_spawn_at(body, legs, 0, 0, &stage_frames[missile_set]);
            object_attach(back_arm, body, &stage_frames[missile_set + 19], 1);
            object_attach(front_arm, body, &stage_frames[missile_set + 19], 2);
            object_attach(back_low_arm, body, &stage_frames[missile_set + 61], 3);
            object_attach(front_low_arm, body, &stage_frames[missile_set + 61], 4);
        } else if (body->state.b.settling) {
            octopus_turn(obj);
            object_spawn_at(body, legs, 0, octopus_settle_bob[body->steps >> 2], &stage_frames[missile_set]);
            object_attach(back_arm, body, &stage_frames[missile_set + 26 + (body->steps >> 2)], 1);
            object_attach(front_arm, body, &stage_frames[missile_set + 26 + (body->steps >> 2)], 2);
            object_attach(back_low_arm, body, &stage_frames[missile_set + 68 + (body->steps >> 2)], 3);
            object_attach(front_low_arm, body, &stage_frames[missile_set + 68 + (body->steps >> 2)], 4);
            body->steps++;
            if (body->steps > (short)11) {
                *((unsigned char *)(((char *)(&body->state)) + 1)) &= ~((BIT(ready) | BIT(settling)) >> 8);
                body->state.b.ready = 1;
            }
        } else if (body->state.b.swimming_up) {
            legs->flags.drawn = 1;
            push_x = body->aim_x << 2;
            push_y = body->aim_y << 2;
            land_hit = layer_render(legs, 1, 0);
            legs->x += push_x;
            legs->y += push_y;
            object_set_frame(legs, &stage_frames[missile_set + 3]);
            object_spawn_at(body, legs, 0, 0, &stage_frames[missile_set]);
            object_attach(back_arm, body, &stage_frames[missile_set + 19 + (body->steps >> 2)], 1);
            object_attach(front_arm, body, &stage_frames[missile_set + 19 + (body->steps >> 2)], 2);
            object_attach(back_low_arm, body, &stage_frames[missile_set + 61 + (body->steps >> 2)], 3);
            object_attach(front_low_arm, body, &stage_frames[missile_set + 61 + (body->steps >> 2)], 4);
            body->steps++;
            if (body->steps > (short)27)
                body->steps = 0;
            if ((unsigned char)(land_hit & MET_CEILING)) {     /* the ceiling */
                body->state.b.ready = 1;
                body->state.b.swimming_up = 0;
            }
        } else if (body->state.b.spinning) {
            legs->flags.drawn = 0;
            player.state.x.pulled = 1;
            if (player.x > body->x) {
                player.speed_x -= 3;
                if (((unsigned char)(keys_held & K_RIGHT)) && player.speed_x < (-1))
                    player.speed_x = -1;
            } else {
                player.speed_x += 3;
                if (((unsigned char)(keys_held & K_LEFT)) && player.speed_x > 1)
                    player.speed_x = 1;
            }
            body->y += body->aim_y;
            scratch = body->steps >> 2;
            object_set_frame(body, &stage_frames[octopus_spin_frames[scratch][0] + missile_set]);
            object_attach(back_arm, body, &stage_frames[octopus_spin_frames[scratch][1] + missile_set], 1);
            object_attach(front_arm, body, &stage_frames[missile_set + octopus_spin_frames[scratch][2]], 2);
            object_attach(back_low_arm, body, &stage_frames[missile_set + octopus_spin_frames[scratch][3]],
                    3);
            object_attach(front_low_arm, body, &stage_frames[octopus_spin_frames[scratch][4] + missile_set],
                    4);
            if (body->steps == (short)8)
                body->facing.all ^= 0x80;
            if (body->steps == (short)20)
                body->facing.all ^= 0x80;
            body->steps++;
            if (body->steps > (short)31)
                body->steps = 0;
            if (body->top <= obj->check_top && body->aim_y < 0) {
                object_set_frame(body, &stage_frames[missile_set]);
                object_spawn_at(legs, body, 0, 0, &stage_frames[missile_set + 3]);
                legs->flags.drawn = 1;
                body->state.all &= ~(BIT(ready) | BIT(water_ends) | BIT(water_on) | BIT(spinning));
                body->state.all |= BIT(ready) | BIT(water_ends);
                body->weapon = 12;
                anim_goto(launch_octopus_script, obj, 0x8005);  /* sinks */
            } else {
                if (body->bottom >= obj->check_bottom && body->aim_y > 0)
                    body->aim_y = -4;
                if (body->x - 16 <= player.x && body->x + 16 >= player.x && body->bottom - 8 <= player.y
                        && body->bottom + 16 >= player.y && player.type == XT_PLAY) {
                    object_set_frame(body, &stage_frames[missile_set]);
                    object_spawn_at(legs, body, 0, 0, &stage_frames[missile_set + 3]);
                    legs->flags.drawn = 1;
                    body->state.all &= ~(BIT(ready) | BIT(water_ends) | BIT(water_on) | BIT(spinning));
                    body->state.all |= BIT(ready) | BIT(water_ends);
                    body->weapon = 12;
                    player.flags.hurt = 1;
                }
            }
        } else if (HOLDS_X) {
            legs->flags.drawn = 0;
            scratch = body->steps >> 2;
            object_set_frame(body, &stage_frames[missile_set + octopus_hold_frames[scratch] + 9]);
            player.x = body->points[4];
            player.y = body->points[5];
            body->steps++;
            if (body->steps <= (short)4) {
                object_set_frame(&player, x_frame_72);
                if (body->steps == (short)1) {
                    player.hits--;
                    if (player.hits <= (short)0) {
                        HOLDS_X = 0;
                        body->state.b.ready = 1;
                        body->aim_x = 0;
                        body->aim_y = -1;
                        body->steps = 0;
                        player.type = XT_PLAY;
                    }
                    sound_play(SND_OCTOPUS_LETS_GO);
                }
            } else {
                object_set_frame(&player, x_frame_73);
            }
            if (body->steps > (short)15)
                body->steps = 0;
            body->timer++;
            if (body->timer > (short)64) {
                if (((unsigned char)(rand() & 1))
                        && ((unsigned char)(keys_held & (K_JUMP_HELD | K_FIRE_HELD)))) {
                    HOLDS_X = 0;
                    body->state.b.ready = 1;
                    body->aim_x = 0;
                    body->aim_y = -1;
                    body->steps = 0;
                    player.type = XT_PLAY;
                }
                body->timer = 64;
            }
        } else if (body->state.b.launching) {
            octopus_turn(obj);
            object_spawn_at(body, legs, 0, octopus_launch_bob[body->steps >> 2], &stage_frames[missile_set]);
            object_attach(back_arm, body, &stage_frames[missile_set + 29 + (body->steps >> 2)], 1);
            object_attach(front_arm, body, &stage_frames[missile_set + 29 + (body->steps >> 2)], 2);
            object_attach(back_low_arm, body, &stage_frames[missile_set + 71 + (body->steps >> 2)], 3);
            object_attach(front_low_arm, body, &stage_frames[missile_set + 71 + (body->steps >> 2)], 4);
            if (body->steps == (short)36) {
                spawner.x = back_arm->points[4];
                spawner.y = back_arm->points[5];
                spawner.facing.all = body->facing.all ^ 0x80;
                spawner.aim_x = (body->facing.b.left) ? (0) : (8);
                object_spawn(&spawner, OBJ_OCTOPUS_MISSILE);
                spawner.x = front_arm->points[4];
                spawner.y = front_arm->points[5];
                spawner.facing.all = body->facing.all ^ 0x80;
                spawner.aim_x = (body->facing.b.left) ? (8) : (0);
                object_spawn(&spawner, OBJ_OCTOPUS_MISSILE);
                spawner.x = back_low_arm->points[4];
                spawner.y = back_low_arm->points[5];
                spawner.facing.all = body->facing.all ^ 0x80;
                spawner.aim_x = (body->facing.b.left) ? (0) : (8);
                object_spawn(&spawner, OBJ_OCTOPUS_MISSILE);
                spawner.x = front_low_arm->points[4];
                spawner.y = front_low_arm->points[5];
                spawner.facing.all = body->facing.all ^ 0x80;
                if (body->facing.b.left)
                    spawner.aim_x = 8;
                else
                    spawner.aim_x = 0;
                object_spawn(&spawner, OBJ_OCTOPUS_MISSILE);
                sound_play(SND_MISSILE);
            }
            body->steps++;
            if (body->steps > (short)51) {
                body->state.b.launching = 0;
                body->state.b.ready = 1;
            }
        } else if (legs->state.b.firing_front) {
            octopus_turn(obj);
            if (legs->steps == (short)0) {
                front_port->flags.drawn = 1;
                object_spawn_at(front_port, body, 0, 0, &stage_frames[missile_set + 85]);
                octopus_missiles(front_port->points[4], front_port->points[5],
                        (signed char) front_port->facing.all);
                body->state.b.front_open = 1;
                front_port->steps = 30;
            }
            object_spawn_at(body, legs, 0, octopus_port_bob[legs->steps >> 2], &stage_frames[missile_set]);
            object_attach(back_arm, body, &stage_frames[missile_set + 19], 1);
            object_attach(front_arm, body, &stage_frames[missile_set + 19], 2);
            object_attach(back_low_arm, body, &stage_frames[missile_set + 61], 3);
            object_attach(front_low_arm, body, &stage_frames[missile_set + 61], 4);
            legs->steps++;
            if (legs->steps > (short)19) {
                legs->state.b.firing_front = 0;
                body->state.b.ready = 1;
            }
        } else if (legs->state.b.firing_back) {
            octopus_turn(obj);
            if (legs->steps == (short)0) {
                back_port->flags.drawn = 1;
                object_spawn_at(back_port, body, 0, 0, &stage_frames[missile_set + 84]);
                octopus_missiles(back_port->points[4], back_port->points[5],
                        (signed char) back_port->facing.all);
                body->state.b.back_open = 1;
                back_port->steps = 30;
            }
            object_spawn_at(body, legs, 0, octopus_port_bob[legs->steps >> 2], &stage_frames[missile_set]);
            object_attach(back_arm, body, &stage_frames[missile_set + 19], 1);
            object_attach(front_arm, body, &stage_frames[missile_set + 19], 2);
            object_attach(back_low_arm, body, &stage_frames[missile_set + 61], 3);
            object_attach(front_low_arm, body, &stage_frames[missile_set + 61], 4);
            legs->steps++;
            if (legs->steps > (short)19) {
                legs->state.b.firing_back = 0;
                body->state.b.ready = 1;
            }
        }
        if (body->state.b.front_open) {
            object_spawn_at(front_port, body, 0, 0, &stage_frames[missile_set + 85]);
            if (!(front_port->steps--)) {
                body->state.b.front_open = 0;
                front_port->flags.drawn = 0;
            }
        }
        if (body->state.b.back_open) {
            object_spawn_at(back_port, body, 0, 0, &stage_frames[missile_set + 84]);
            if (!(back_port->steps--)) {
                body->state.b.back_open = 0;
                back_port->flags.drawn = 0;
            }
        }
        if (HOLDS_X) {
            back_arm->flags.drawn = 0;
            front_arm->flags.drawn = 0;
            back_low_arm->flags.drawn = 0;
            front_low_arm->flags.drawn = 0;
        } else {
            back_arm->flags.drawn = 1;
            front_arm->flags.drawn = 1;
            back_low_arm->flags.drawn = 1;
            front_low_arm->flags.drawn = 1;
        }
        if (body->hits <= (short)32)
            meter_draw(0x12C, 56, body->hits, 32, boss_bar_frame);
        object_flash(body);
        if ((!HOLDS_X) || body->bottom - 8 > player.y)
            object_hurt_player(body);
    } else if (!body->flags.spent) {
        body->wreck_time = 0;
        body->flags.spent = 1;
        player.type = XT_SCENE;
        player.anim_step = 0;
        x_posed = 0;
        scratch = obj->type;
        palette_set_band(-1, type_bands[scratch].band, 3);
        palette_set_band(-1, type_bands[scratch].band + 1, 3);
        music_set_volume(0, 0x3E8);
    } else if (body->wreck_time < 96) {
        spawner.x = (rand() & 0x7F) - 64 + body->x;
        spawner.y = (rand() & 0x3F) - 32 + body->y;
        object_spawn(&spawner, OBJ_EXPLOSION);
        if (body->wreck_time < 32)
            light_next = (31 - body->wreck_time >> 1) + 16;
        else if (body->wreck_time == 48) {
            for (i = 0; i < type_slots[obj->type]; i++)
                obj[i].flags.drawn = 0;
        } else if (body->wreck_time >= 64)
            light_next = (body->wreck_time - 64 >> 1) + 16;
        body->wreck_time++;
    } else {
        light_next = 15;
        for (i = 0; i < type_slots[obj->type]; i++) {
            FLAGS(&obj[i]) = 0;
            obj[i].state.all = 0;
        }
        if (stage > 8) {
            *((int *)INTO((stage_scroll + 28))) = room_right;
            camera_free = 1;
            camera_free_y = 1;
            gate->flags.spent = 1;
            sprites_loaded = GAME(stage_load_boss[stage]);
            player.type = XT_PLAY;
            player.anim_step = 0;
            music_play(0, 0);
        } else {
            stages_done |= DONE(STAGE_LAUNCH_OCTOPUS);
            player.type = XT_WIN;
            player.anim_step = 0;
        }
    }
}
