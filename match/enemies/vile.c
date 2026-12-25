/* Vile: the fight with Vile: first in his ride armor, then on foot. */
#include "enemy.h"

extern struct { unsigned short first, count; } type_bands[]; /* per type: palette_set_band's arguments */
extern int stage_part;                  /* the part of a fortress stage being loaded */
extern int stage_load_boss[];           /* 13 routines */
extern int block_set;                   /* these: where a kind's frames start in stage_frames */
extern unsigned short anim_cmd;         /* anim_run's command: 0x8000 more; then part, frame, dx */
extern unsigned short camera_free;      /* (word) 0 while a fight holds the camera */
extern unsigned short camera_sliding;   /* (word) set while it slides there */
extern int camera_target_x;             /* where the camera slides to, 4 pixels a frame */
extern int stage_scroll;                /* -> the stage's scroll: +0x18 its left, +0x1C its right */
extern short anim_args;                 /* anim_run's command's arguments (words) */
extern unsigned short x_posed;          /* X has his talking pose, set once a scene */
extern int type_slots[];                /* objects in a group, by type */
extern int probe_w;                     /* layer_render's probe: w, then dx at 29F230, h 29F25C, dy 29F234 */
extern int stages_done;                 /* a bit per stage beaten (0: the intro) */
extern int vile_sample, net_set, scratch, rider_set, zero_set, sprites_loaded, dword_141F24[],
        dword_141F28[], dword_142010[], dword_141F70[], dword_141F20[], camera_x, player_distance,
        dword_1420B0[], dword_1420B4[], dword_1420B8[], light_next, player_energy_max,
        dword_142060[], dword_141ED0[], dword_141FC0[], dword_142004[], room_right, probe_dy,
        probe_h, probe_dx;
extern unsigned short vile_charging, land_hit, anim_arg_2, camera_free_y;
extern char vile_script[], x_frame_80[], vile_script2[], boss_bar_frame[];
extern void palette_set_band(int band, int count, int set);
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
extern int vile_seat2();
extern void vile_piece(int dx, int dy, struct frame *frame);
extern void object_place(struct object *obj, struct object *spot, struct frame *frame);
extern void vile_net(int dx, int dy);
extern short vile_catch_shot();
extern int object_face_player();
extern void vile_sound_next(int sample);

/* the charging sound, on and on */
void vile_sound_next(int sample)
{
    if (sound_effects_on && vile_sample < 8)
        sound_replay(sample, SND_CHARGE_HUM, vile_sound_next);
    else
        vile_sample = 8;
}

/* throws a piece: speed x, y, frame */
void vile_piece(int dx, int dy, struct frame *frame)
{
    spawner.frame = frame;
    spawner.aim_x = dx;
    spawner.aim_y = dy;
    object_spawn(&spawner, OBJ_DEBRIS_FALLING);
}

/* what holds X, from where he is */
void vile_net(int dx, int dy)
{
    spawner.frame = &stage_frames[net_set + 12];
    spawner.x = player.x;
    spawner.y = player.y;
    spawner.aim_x = dx;
    spawner.aim_y = dy;
    object_spawn(&spawner, OBJ_VILE_NET);
}

/* the fight with Vile: first in his ride armor, then on foot. NOT YET MATCHING: 89 of 2303
 * instructions differ. */
void enemy_76_vile(struct object *obj)
{
    long random;
    struct object *legs;
    long i;
    long said;
    struct object *zero;
    struct object *zero2;
    struct object *spark;
    struct object *ride;
    struct object *rider;
    struct object *rarm;
    struct object *shot;
    struct object *flame;
    struct object *me;

    zero = obj;
    zero2 = &obj[1];
    spark = &obj[2];
    ride = &obj[3];
    legs = &obj[4];
    rider = &obj[5];
    rarm = &obj[6];
    shot = &obj[7];
    flame = obj;
    me = zero2;
    push_x = 0;
    push_y = 0;
    if ((!ride->flags.on_screen) && (!me->flags.on_screen)) {
        if ((!(stages_done & DONE_ZERO_DIES)) && obj->range_left + 24 <= player.x && player.x <= obj->range_right
                && player.y >= obj->check_top && player.y <= obj->check_bottom) {
            scratch = obj->type;
            palette_set_band(type_bands[scratch].first, type_bands[scratch].count, 3);
            palette_set_band(type_bands[scratch].first + 1, type_bands[scratch].count - 1, 3);
            palette_set_band(type_bands[scratch].first - 1, type_bands[scratch].count + 2, 3);
            if (!(stages_done & DONE_VILE_RUNS)) {
                FLAGS(ride) = 0;
                FLAGS_LOW(ride) |= F_DRAWN | F_ON_SCREEN;
                ride->state.all = 0;
                ride->state.b.s5 = 1;
                ride->aim_x = 0;
                object_reset(ride, obj, obj->type, &stage_frames[rider_set + 3], 0);
                FLAGS_LOW(rider) |= F_SHOOTABLE | F_DRAWN | F_ON_SCREEN;
                rider->weapon = 3;
                rider->damage = 6;
                object_reset(rider, obj, obj->type, &stage_frames[rider_set], 0x40);
                legs->type = obj->type;
                FLAGS_LOW(legs) |= F_SHOOTABLE | F_DRAWN | F_ON_SCREEN;
                legs->weapon = 3;
                object_reset(legs, obj, obj->type, &stage_frames[rider_set + 10], 0x40);
                FLAGS(rarm) |= F_DRAWN | F_ON_SCREEN | F_LIST_2;
                rarm->damage = 6;
                object_reset(rarm, obj, obj->type, &stage_frames[rider_set + 15], 0);
                vile_seat2(ride);
                zero2->flags.drawn = 1;
                zero2->frame = &stage_frames[zero_set + 37];
                zero2->x = obj->spawn_x + 0x40;
                zero2->y = obj->spawn_y - zero2->frame->bottom;
                zero2->facing.all = 0x80;
                object_set_frame(zero2, zero2->frame);
                spark->flags.drawn = 1;
                spark->x = zero2->boxes[1];
                spark->y = zero2->y;
                spark->facing.all = 0;
                object_set_frame(spark, &stage_frames[zero_set + 38]);
                spark->steps = 0;
                zero->flags.drawn = 1;
                zero->frame = &stage_frames[zero_set + 7];
                zero->x = zero2->x;
                zero->y = zero2->top - zero->frame->bottom;
                zero->facing.all = 0x80;
                object_set_frame(zero, zero->frame);
            } else {
                ride->flags.on_screen = 0;
                ride->state.b.s5 = 0;
                object_reset(me, obj, 0x76, &stage_frames[net_set], 33);
                FLAGS_LOW(me) |= F_SHOOTABLE | F_DRAWN | F_ON_SCREEN;
                me->state.all = 0;
                me->state.all |= 0x8001;
                me->weapon = 3;
                me->damage = 8;
                me->facing.all = 0x80;
            }
        } else if (stages_done & DONE_ZERO_DIES && stage_part <= 1 && obj->range_left + 24 <= player.x
                && player.x <= obj->range_right && player.y >= obj->check_top
                && player.y <= obj->check_bottom) {
            stage_part = 1;
            sprites_loaded = ((int (*)()) stage_load_boss[stage])();
        }
        vile_charging = 0;
    } else if (ride->state.b.s5) {
        object_save_box(ride);
        object_save_box(legs);
        object_save_box(rider);
        object_save_box(rarm);
        if (ride->state.b.s6) {
            if (!((unsigned char)(ride->state.all & 6))) {
                ride->state.b.s1 = 1;
                ride->aim_y = -8;
                ride->timer = 5;
            }
            if (!(ride->timer--)) {
                ride->state.b.s6 = 0;
                shot->flags.drawn = 0;
            }
        }
        if ((unsigned char)(ride->status.all & 0x40)) {
            scratch = (ride->steps++) * 3;
            if (dword_141F20[scratch] >= 0) {
                object_set_frame(ride, &stage_frames[rider_set + dword_141F20[scratch]]);
                object_set_frame(rider, &stage_frames[rider_set + dword_141F24[scratch]]);
                object_set_frame(rarm, &stage_frames[rider_set + dword_141F28[scratch]]);
            } else {
                *((unsigned char *)(&ride->status.all)) &= ~0x40;
                ride->steps = 0;
            }
            object_hurt_player(rarm);
        }
        if (ride->status.b.sliding) {
            scratch = (legs->steps >> 1) % 6;
            if (scratch < 3)
                object_set_frame(legs, &stage_frames[rider_set + dword_141FC0[scratch]]);
            else
                object_set_frame(legs, &stage_frames[rider_set + dword_142004[scratch]]);
            vile_seat2(ride);
            legs->steps++;
            if (legs->steps > (short)47) {
                ride->status.b.sliding = 0;
                legs->steps = 0;
            }
        } else if (ride->state.b.s9) {
            scratch = legs->steps++;
            if (dword_141FC0[scratch] >= 0) {
                object_set_frame(legs, &stage_frames[rider_set + dword_141FC0[scratch]]);
                vile_seat2(ride);
            } else {
                *((unsigned char *)(((char *)(&ride->state)) + 1)) &= ~0x6;
                ride->state.b.s10 = 1;
                legs->steps = 0;
                sound_play(SND_ARMOR_DASH);
            }
        } else if (ride->state.b.s10) {
            push_x = (ride->facing.b.left) ? (-8) : (8);
            push_y = 0;
            land_hit = layer_render(legs, 1, 0);
            legs->x += push_x;
            object_set_frame(legs, legs->frame);
            vile_seat2(ride);
            if (!((unsigned char)(ride->timer & 3))) {
                spawner.x = (rider->facing.b.left) ? (rider->right) : (rider->left);
                spawner.y = rider->bottom;
                spawner.facing.all = rider->facing.all;
                spawner.aim_x = 0;
                spawner.aim_y = 0;
                object_spawn(&spawner, OBJ_SMOKE);
            }
            if ((!(ride->timer--)) || ((unsigned short)(land_hit & MET_SIDE))) {
                *((unsigned char *)(((char *)(&ride->state)) + 1)) &= ~0xC;
                ride->state.b.s11 = 1;
                ride->timer = 0;
            }
        } else if (ride->state.b.s11) {
            scratch = legs->steps++;
            if (dword_142010[scratch] >= 0) {
                object_set_frame(legs, &stage_frames[rider_set + dword_142010[scratch]]);
                vile_seat2(ride);
            } else {
                ride->state.b.s11 = 0;
                legs->steps = 0;
            }
        } else if (ride->state.b.s1) {
            push_x = (ride->facing.b.left) ? (-ride->aim_x) : (ride->aim_x);
            push_y = ride->aim_y;
            layer_render(legs, 1, 3);
            legs->x += push_x;
            legs->y += push_y;
            object_set_frame(legs, &stage_frames[rider_set + 9]);
            vile_seat2(ride);
            ride->flags.landed = 0;
            *((unsigned char *)(&ride->state.all)) &= ~0x6;
            ride->state.b.s2 = 1;
            sound_play(SND_ARMOR_JUMP);
        } else if (ride->state.b.s2) {
            push_x = (ride->facing.b.left) ? (-ride->aim_x) : (ride->aim_x);
            land_hit = layer_render(legs, 1, 3);
            legs->x += push_x;
            legs->y += push_y;
            object_set_frame(legs, &stage_frames[rider_set + 9]);
            vile_seat2(ride);
            if (((unsigned short)(land_hit & MET_FLOOR)) || ride->flags.landed) {
                shot->x = rider->boxes[4];
                shot->y = rider->boxes[5];
                shot->facing.all = rider->facing.all;
                object_spawn(shot, OBJ_RIDE_ARMOR_DUST);
                shot->x = rider->boxes[6];
                shot->y = rider->boxes[7];
                shot->facing.all = rider->facing.all;
                object_spawn(shot, OBJ_RIDE_ARMOR_DUST);
                *((unsigned char *)(&ride->state.all)) &= ~0xC;
                ride->state.b.s3 = 1;
                legs->steps = 0;
                sound_play(SND_ARMOR_STEP_2);
            }
        } else if (ride->state.b.s3) {
            scratch = legs->steps++;
            if (dword_141ED0[scratch] >= 0) {
                object_set_frame(legs, &stage_frames[rider_set + dword_141ED0[scratch]]);
                vile_seat2(ride);
            } else {
                ride->state.b.s3 = 0;
                legs->steps = 0;
            }
        } else if (ride->state.b.s4) {
            scratch = legs->steps >> 1;
            if (legs->steps > (short)13)
                legs->steps = 0;
            legs->x += (ride->facing.b.left) ? (-2) : (2);
            object_set_frame(legs, &stage_frames[block_set + dword_141F70[scratch]]);
            vile_seat2(ride);
            if (legs->steps == (short)0)
                sound_play(SND_ARMOR_STEP_1);
            else if (legs->steps == (short)6)
                sound_play(SND_ARMOR_STEP_2);
            legs->steps++;
            if (!(ride->timer--)) {
                object_set_frame(legs, &stage_frames[rider_set + 10]);
                vile_seat2(ride);
                ride->state.b.s4 = 0;
                legs->steps = 0;
            }
        } else if (ride->state.b.s7) {
            scratch = ((ride->steps++) >> 2) * 3;
            if (dword_141F20[scratch] >= 0) {
                object_set_frame(ride, &stage_frames[rider_set + dword_141F20[scratch]]);
                object_set_frame(rider, &stage_frames[rider_set + dword_141F24[scratch]]);
                object_set_frame(rarm, &stage_frames[rider_set + dword_141F28[scratch]]);
            } else {
                ride->state.b.s7 = 0;
                ride->steps = 0;
            }
            if (object_hurt_player(rarm))
                sound_play(SND_ARMOR_PUNCH);
        } else if (ride->state.b.s8) {
            legs->facing.all ^= 0x80;
            object_set_frame(legs, &stage_frames[rider_set + 10]);
            vile_seat2(ride);
            ride->state.b.s8 = 0;
        } else if (ride->state.b.s12) {
            if (!shot->state.b.s0) {
                object_spawn_at(shot, rider, 0, 0, &stage_frames[rider_set + 19]);
                FLAGS(shot) |= F_DRAWN | F_ONCE_SEEN;
                shot->state.b.s0 = 1;
                shot->steps = 0;
                ride->steps = 0;
            }
            scratch = ride->steps++;
            if (dword_142060[scratch] >= 0) {
                object_set_frame(ride, &stage_frames[rider_set + dword_142060[scratch]]);
            } else {
                *((unsigned char *)(((char *)(&ride->state)) + 1)) &= ~0x30;
                ride->state.b.s13 = 1;
                ride->steps = 0;
            }
        } else if (ride->state.b.s13) {
            if (!shot->state.b.s0)
                ride->state.b.s13 = 0;
        } else if ((unsigned short)(ride->status.all & 0x20)) {
            player_distance = (player.x - rider->x < 0) ? (-(player.x - rider->x)) : (player.x - rider->x);
            if (player.x < ride->x && (!ride->facing.b.left))
                ride->state.b.s8 = 1;
            else if (player.x > ride->x && ride->facing.b.left)
                ride->state.b.s8 = 1;
            else if (ride->state.b.s15)
                *((unsigned char *)(&ride->status.all)) &= ~0x20;
            else if (!((unsigned short)(ride->state.all & 0xE00))) {
                switch (rand() % 6) {
                case 0:
                    ride->state.b.s4 = 1;
                    ride->timer = 7;
                    break;
                case 1:
                    ride->state.b.s9 = 1;
                    ride->timer = player_distance / 8;
                    break;
                case 2:
                    ride->state.b.s6 = 1;
                    ride->aim_x = player_distance / 9;
                    break;
                default:
                    if (player_distance <= 32 && player.hits > (short)4)
                        ride->state.b.s7 = 1;
                    if (player.hits <= (short)4 && (!(rand() % 2)) && (!shot->state.b.s0)
                            && (!ride->state.b.s15))
                        ride->state.b.s12 = 1;
                    break;
                }
            }
        } else {
            anim_run(vile_script, obj);
            switch (anim_cmd) {
            case 1:
                camera_free = 0;
                camera_sliding = 1;
                camera_target_x = obj->range_left;
                player.type = XT_SCENE;
                break;
            case 2:
                if (!camera_sliding) {
                    *((int *)(stage_scroll + 24)) = camera_x;
                    *((int *)(stage_scroll + 28)) = camera_x + 0x140;
                    obj->anim_step++;
                }
                break;
            case 3:
                said = dialog_run(anim_args, anim_arg_2);
                if (said & 0x8000)
                    obj->anim_step++;
                break;
            case 4:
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
            case 5:
                ride->timer = 20;
                ride->state.b.s10 = 1;
                *((unsigned char *)(&ride->status.all)) |= 0x20;
                music_play(2, 0);
                sound_play(SND_ARMOR_DASH);
                player.type = XT_PLAY;
                break;
            case 6:
                if (!((unsigned short)(ride->state.all & 0xE00))) {
                    player_distance = player.x + 0x40 - rider->x;
                    if (player_distance >= 0 && ride->facing.b.left)
                        ride->state.b.s8 = 1;
                    else if (player_distance < 0 && (!ride->facing.b.left)) {
                        ride->state.b.s8 = 1;
                    } else {
                        ride->state.b.s4 = 1;
                        ride->timer = ((player_distance < 0) ? (-player_distance) : (player_distance)) / 2;
                        obj->anim_step++;
                        music_set_volume(0, 500);
                    }
                }
                break;
            case 7:
                if (player.x < ride->x && (!ride->facing.b.left))
                    ride->state.b.s8 = 1;
                else if (player.x > ride->x && ride->facing.b.left)
                    ride->state.b.s8 = 1;
                else
                    obj->anim_step++;
                break;
            case 8:
                object_set_frame(ride, &stage_frames[rider_set + dword_1420B0[anim_args]]);
                object_set_frame(rider, &stage_frames[rider_set + dword_1420B4[anim_args]]);
                object_set_frame(rarm, &stage_frames[rider_set + dword_1420B8[anim_args]]);
                break;
            case 9:
                ride->state.b.s0 = 1;
                object_set_frame(ride, &stage_frames[rider_set + dword_1420B0[anim_args]]);
                object_set_frame(rider, &stage_frames[rider_set + dword_1420B4[anim_args]]);
                object_set_frame(rarm, &stage_frames[rider_set + dword_1420B8[anim_args]]);
                player.type = XT_POSE;
                break;
            case 10:
                player_distance = camera_x + 0x58 - rider->x;
                if (player_distance >= 0 && ride->facing.b.left)
                    ride->state.b.s8 = 1;
                else if (player_distance < 0 && (!ride->facing.b.left)) {
                    ride->state.b.s8 = 1;
                } else {
                    ride->state.b.s4 = 1;
                    ride->timer = ((player_distance < 0) ? (-player_distance) : (player_distance)) / 2;
                    obj->anim_step++;
                }
                break;
            case 11:
                ride->state.b.s0 = 0;
                player.type = XT_TALK;
                player.facing.all = 0;
                player.anim_step = 0;
                break;
            case 12:
                player_distance = obj->spawn_x - rider->x;
                if (player_distance >= 0 && ride->facing.b.left)
                    ride->state.b.s8 = 1;
                else if (player_distance < 0 && (!ride->facing.b.left)) {
                    ride->state.b.s8 = 1;
                } else {
                    ride->state.b.s4 = 1;
                    ride->timer = ((player_distance < 0) ? (-player_distance) : (player_distance)) / 2;
                    obj->anim_step++;
                }
                break;
            case 13:
                ride->status.b.sliding = 1;
                ride->steps = 0;
                break;
            case 14:
                object_set_frame(zero, &stage_frames[zero_set + 14]);
                zero->steps = 0;
                music_play(5, 0);
                break;
            case 15:
                if (!zero->steps) {
                    zero2->flags.drawn = 0;
                    spark->flags.drawn = 0;
                    spawner.facing.all = 0x80;
                    spawner.y = zero2->y - 24;
                    spawner.x = zero2->x - 28;
                    vile_piece(-3, -4, &stage_frames[zero_set + 42]);
                    spawner.x = zero2->x - 20;
                    vile_piece(-4, -2, &stage_frames[zero_set + 45]);
                    spawner.x = zero2->x - 8;
                    vile_piece(-2, -3, &stage_frames[zero_set + 44]);
                    spawner.y = zero2->y - 18;
                    spawner.x = zero2->x - 16;
                    vile_piece(-2, -1, &stage_frames[zero_set + 45]);
                    spawner.x = zero2->x + 20;
                    vile_piece(2, -2, &stage_frames[zero_set + 43]);
                    spawner.y = zero2->y + 32;
                    spawner.x = zero2->x - 28;
                    vile_piece(-4, -2, &stage_frames[zero_set + 41]);
                    spawner.x = zero2->x + 8;
                    vile_piece(2, -3, &stage_frames[zero_set + 43]);
                    spawner.x = zero2->x + 12;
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
                    zero->x = rarm->boxes[4];
                    zero->y = rarm->boxes[5];
                    object_set_frame(zero, &stage_frames[zero_set + 17]);
                    obj->anim_step++;
                }
                break;
            case 16:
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
                    zero2->flags.drawn = 1;
                    zero2->x = zero->x;
                    zero2->y = zero->y;
                    zero2->facing.all = zero->facing.all;
                    object_set_frame(zero2, &stage_frames[zero_set + 30]);
                    music_set_volume(0, 0x3E8);
                    vile_charging = 1;
                    obj->anim_step++;
                }
                break;
            case 17:
                zero->steps++;
                if (zero->steps < (short)160) {
                    object_set_frame(zero2, &stage_frames[zero_set + 30 + zero->steps % 3]);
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
                    zero2->flags.drawn = 0;
                    ride->flags.drawn = 0;
                    ride->state.all = 0;
                    ride->state.b.s5 = 1;
                    FLAGS_LOW(legs) &= ~(F_SHOOTABLE | F_DRAWN);
                    legs->state.all = 0;
                    FLAGS_LOW(rider) &= ~(F_SHOOTABLE | F_DRAWN);
                    rider->state.all = 0;
                    rarm->flags.drawn = 0;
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
            case 18:
                if (player.type != XT_SCENE) {
                    player.type = XT_SCENE;
                    player.anim_step = 0;
                    player.flags.hurt = 0;
                    player.count = 0;
                    x_posed = 1;
                    object_set_frame(&player, x_frame_80);
                    player.state.x.let_go = 1;
                    vile_net(0, -10);
                    vile_net(-7, -7);
                    vile_net(7, -7);
                    vile_net(-10, 0);
                    vile_net(10, 0);
                    vile_net(-7, 7);
                    vile_net(7, 7);
                    vile_net(0, 10);
                } else if (player.hits < player_energy_max) {
                    player.hits++;
                    sound_play(SND_ENERGY);
                } else {
                    x_posed = 0;
                    obj->anim_step++;
                }
                break;
            case 19:
                ride->flags.on_screen = 0;
                ride->state.b.s5 = 0;
                object_reset(me, obj, 0x76, &stage_frames[net_set], 33);
                FLAGS_LOW(me) |= F_SHOOTABLE | F_DRAWN | F_ON_SCREEN;
                me->state.all = 0;
                me->state.all |= 0x8001;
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
                spark->x = zero2->boxes[4];
                break;
            case 2:
                spark->x = zero2->boxes[6];
                break;
            case 3:
                spark->x = zero2->boxes[8];
                break;
            case 4:
                spark->x = zero2->boxes[10];
                break;
            case 5:
                spark->x = zero2->boxes[1];
                spark->steps = 0;
                break;
            }
            object_set_frame(spark, &stage_frames[zero_set + 38 + rand() % 3]);
        }
        if (ride->state.b.s6) {
            shot->x = rider->boxes[8];
            shot->y = rider->boxes[9];
            shot->facing.all = rider->facing.all;
            object_set_frame(shot, &stage_frames[block_set + 15]);
            shot->flags.drawn = 1;
        }
        if (ride->state.b.s0) {
            player.x = rarm->boxes[4];
            player.y = rarm->boxes[5];
            player.facing.all = rarm->facing.all;
        }
        rider->hits = 0x40;
        legs->hits = 0x40;
        object_hurt_player(rider);
        if (player.hits <= (short)0)
            player.hits = 1;
        if (shot->state.b.s0 && vile_catch_shot(shot))
            ride->state.b.s15 = 1;
        if (rider->flags.hurt)
            object_flash(rider);
        else if (legs->flags.hurt)
            object_flash(legs);
    } else if (me->state.b.s0 && me->hits > (short)0) {
        if (me->state.b.s15) {
            anim_run(vile_script2, obj);
            switch (anim_cmd) {
            case 1:
                camera_free = 0;
                camera_sliding = 1;
                camera_target_x = obj->range_left;
                player.type = XT_SCENE;
                music_play(1, 0);
                break;
            case 2:
                if (!camera_sliding) {
                    *((int *)(stage_scroll + 24)) = camera_x;
                    *((int *)(stage_scroll + 28)) = camera_x + 0x140;
                    obj->anim_step++;
                }
                break;
            case 3:
                me->state.all &= ~0x8002;
                me->state.b.s1 = 1;
                me->steps = 0;
                break;
            case 4:
                player.type = XT_PLAY;
                music_play(2, 0);
                break;
            case 5:
                object_face_player(me);
                random = rand() & 0xFF;
                if (player.type == XT_STUNNED && me->state.b.s14)
                    anim_call(vile_script2, obj, 0x8005);
                else if (random < 0x70)
                    anim_call(vile_script2, obj, 0x8002);
                else if (random < 0xC0)
                    anim_call(vile_script2, obj, 0x8003);
                else if (random < 0xE0 && player.type != XT_STUNNED && (!me->state.b.s14))
                    anim_call(vile_script2, obj, 0x8004);
                else
                    anim_call(vile_script2, obj, 0x8005);
                break;
            case 6:
                me->state.all &= ~0x8004;
                me->state.b.s2 = 1;
                me->speed_x = (((me->facing.b.left) ? (player.x - 64) : (player.x + 64)) - me->x) / 27;
                me->speed_y = -14;
                me->steps = 0;
                break;
            case 7:
                me->state.all &= ~0x8008;
                me->state.b.s3 = 1;
                if (me->facing.b.left)
                    me->timer = ((player.x - 64 - me->x) / 10 < 0) ? (-((player.x - 64 - me->x) / 10)) : ((player.x - 64 - me->x) / 10);
                else
                    me->timer = ((player.x + 64 - me->x) / 10 < 0) ? (-((player.x + 64 - me->x) / 10)) : ((player.x + 64 - me->x) / 10);
                if (me->timer < (short)6)
                    me->timer = 6;
                me->steps = 0;
                break;
            case 9:
                me->state.all &= ~0x8020;
                me->state.b.s5 = 1;
                me->speed_x = (((me->facing.b.left) ? (player.x - 64) : (player.x + 64)) - me->x) / 27;
                me->speed_y = -14;
                me->steps = 0;
                me->timer = 0;
                break;
            case 8:
                me->state.all &= ~0xC010;
                me->state.all |= 0x4010;
                me->steps = 0;
                flame->timer = 0;
                break;
            case 10:
                me->state.all &= ~0x8040;
                me->state.b.s6 = 1;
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
        if (me->state.b.s1) {
            me->steps++;
            if (me->steps > (short)47) {
                me->state.b.s1 = 0;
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
                    me->state.b.s15 = 1;
                    me->state.b.s2 = 0;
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
        } else if (me->state.b.s3) {
            me->x += (me->facing.b.left) ? (-8) : (8);
            me->timer--;
            if (me->timer <= (short)0) {
                me->state.b.s15 = 1;
                me->state.b.s3 = 0;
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
        } else if (me->state.b.s5) {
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
                    spawner.x = me->boxes[4];
                    spawner.y = me->boxes[5];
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
                        me->state.b.s15 = 1;
                        me->state.b.s5 = 0;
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
        } else if (me->state.b.s4) {
            me->steps++;
            if (me->steps < (short)3)
                object_set_frame(me, &stage_frames[net_set + 1]);
            else if (me->steps == (short)4) {
                me->x += (me->facing.b.left) ? (1) : (-1);
                object_set_frame(me, &stage_frames[net_set + 1]);
            } else if (me->steps == (short)5) {
                spawner.aim_x = (me->facing.b.left) ? (-10) : (10);
                spawner.x = me->boxes[4];
                spawner.y = me->boxes[5];
                spawner.facing.all = me->facing.all;
                object_spawn(&spawner, OBJ_VILE_STUN_SHOT);
            } else if (me->steps == (short)6) {
                me->x += (me->facing.b.left) ? (-1) : (1);
                object_set_frame(me, &stage_frames[net_set + 1]);
            } else if (me->steps > (short)7) {
                me->state.b.s15 = 1;
                me->state.b.s4 = 0;
                object_set_frame(me, &stage_frames[net_set]);
            }
        } else if (me->state.b.s6) {
            object_face_player(me);
            object_set_frame(me, &stage_frames[net_set]);
            me->steps++;
            if (me->steps > (short)8) {
                me->state.b.s15 = 1;
                me->state.b.s6 = 0;
            }
        }
        if (me->state.b.s14) {
            flame->timer++;
            if (flame->timer > (short)63) {
                me->state.b.s14 = 0;
                flame->timer = 0;
            }
        }
        if (me->hits <= (short)32)
            meter_draw(0x12C, 56, me->hits, 32, boss_bar_frame);
        object_flash(me);
        object_hurt_player(me);
    } else if (me->state.b.s0 && (!me->flags.spent)) {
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
    } else if (me->state.b.s0 && me->wreck_time < 128) {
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
    } else if (me->state.b.s0 && me->wreck_time < 160) {
        light_next = (me->wreck_time - 128 >> 1) + 32;
        me->wreck_time++;
    } else if (me->state.b.s0) {
        light_next = 15;
        for (i = 0; i < type_slots[obj->type]; i++) {
            FLAGS(&obj[i]) = 0;
            obj[i].state.all = 0;
        }
        *((int *)(stage_scroll + 28)) = room_right;
        camera_free = 1;
        camera_free_y = 1;
        sprites_loaded = ((int (*)()) stage_load_boss[stage])();
    }
    if (vile_charging && vile_sample >= 8)
        vile_sample = sound_play_then(SND_CHARGE, vile_sound_next);
    else if ((!vile_charging) && vile_sample < 8)
        vile_sample = 8;
}
