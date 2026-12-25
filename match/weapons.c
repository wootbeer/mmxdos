/* The special weapons' shots, by shot_types (082DEE): each weapon's plain shot (charges 0-2) and
 * its full charge (3). Matching the original byte for byte, but for torpedo_charged_update,
 * sting_update, fire_charged_update, spark_charged_update, cutter_charged_update and
 * ice_charged_update: the same instructions with a register or two, or their order, changed. */
#define ATTR_INT                        /* map attributes as update.c has them */
#include "mmx.h"

extern struct object player_shots[5];
extern short object_take_shots(struct object *shot, int weapon);
extern short object_aim_dir(struct object *obj, int x, int y);
extern short sprite_list_2(int camera_x, int camera_y, struct object *obj, struct frame *frame);
extern short sprite_list_3(int camera_x, int camera_y, struct object *obj, struct frame *frame);
extern int nearest_enemy;               /* the one nearest a shot that missed it, or -1 */
extern int weapon_energy[];
extern int frame_count, game_flags;

/* a flags word written whole */
#define FLAGS(o) (*(unsigned short *)&(o)->flags)

/* the 16 directions: a step each way, and the frame (0x80: facing left) */
extern struct direction { int dx, dy, frame; } directions[16];
extern signed char torpedo_half;        /* two torpedoes to a unit of energy */

/* Homing Torpedo: it turns towards the nearest enemy, 2 or 5 sixteenths at a time, leaving a
 * trail. count is its direction, timer the frames till it turns again. */
void torpedo_update(struct object *shot)
{
    long turn, to;
    short hit;

    if (!shot->flags.on_screen && shot <= &player_shots[1] && weapon_energy[HOMING_TORPEDO] > 0) {
        FLAGS(shot) |= F_DRAWN | F_IN_USE | F_ON_SCREEN;
        shot->timer = 4;
        shot->y = player.points[5];
        shot->speed_y = 0;
        shot->facing = player.facing;
        if (shot->facing.b.left) {
            shot->x = player.points[4] - 4;
            shot->speed_x = -2;
            shot->count = 8;
        } else {
            shot->x = player.points[4] + 4;
            shot->speed_x = 2;
            shot->count = 0;
        }
        shot->damage = 2;
        object_set_frame(shot, &fx_frames[(directions[shot->count].frame & 0xF) + FX_TORPEDO]);
        torpedo_half++;
        if (torpedo_half > (signed char)1) {
            torpedo_half = 0;
            weapon_energy[HOMING_TORPEDO]--;
        }
        sound_play(SND_TORPEDO);
    }
    if (shot->flags.on_screen && !shot->flags.spent) {
        hit = object_take_shots(shot, 7);
        if (hit) {
            shot->flags.spent = 1;
            shot->steps = 0;
            nearest_enemy = -1;
        }
        if (!(frame_count & 1)) {
            spawner.x = shot->x;
            spawner.y = shot->y;
            spawner.facing = shot->facing;
            spawner.aim_x = 0;
            spawner.aim_y = 0;
            object_spawn(&spawner, OBJ_TORPEDO_TRAIL);
        }
        if (shot->timer == (short)0) {
            if (nearest_enemy >= 0) {
                to = object_aim_dir(shot, enemies[nearest_enemy].x, enemies[nearest_enemy].y);
                turn = (to + 7 - shot->count) & 0xF;
            } else
                turn = 8;
            if (turn < 6) {
                shot->speed_x += directions[(shot->count - 5) & 0xF].dx;
                shot->speed_y += directions[(shot->count - 5) & 0xF].dy;
            } else if (turn < 8) {
                shot->speed_x += directions[(shot->count - 2) & 0xF].dx;
                shot->speed_y += directions[(shot->count - 2) & 0xF].dy;
            } else if (turn > 10) {
                shot->speed_x += directions[(shot->count + 5) & 0xF].dx;
                shot->speed_y += directions[(shot->count + 5) & 0xF].dy;
            } else if (turn > 8) {
                shot->speed_x += directions[(shot->count + 2) & 0xF].dx;
                shot->speed_y += directions[(shot->count + 2) & 0xF].dy;
            } else {
                shot->speed_x += directions[shot->count].dx;
                shot->speed_y += directions[shot->count].dy;
            }
            if (shot->speed_x < -8)
                shot->speed_x = -8;
            else if (shot->speed_x > 8)
                shot->speed_x = 8;
            if (shot->speed_y < -8)
                shot->speed_y = -8;
            else if (shot->speed_y > 8)
                shot->speed_y = 8;
            to = object_aim_dir(shot, shot->x + shot->speed_x, shot->y + shot->speed_y);
            shot->count = to - 1;
            shot->timer = 1;
        } else
            shot->timer--;
        shot->facing.all = directions[shot->count].frame & 0x80;
        shot->x += shot->speed_x;
        shot->y += shot->speed_y;
        object_set_frame(shot, &fx_frames[(directions[shot->count].frame & 0xF) + FX_TORPEDO]);
        if (!sprite_list_2(camera_x, camera_y, shot, shot->frame))
            FLAGS(shot) = 0;
    } else if (shot->flags.on_screen && shot->flags.spent) {
        if (shot->steps < (short)6) {
            shot->frame = &fx_frames[(shot->steps >> 1) + FX_SHOT_HITS];
            shot->steps++;
            object_set_frame(shot, shot->frame);
            sprite_list_3(camera_x, camera_y, shot, shot->frame);
        } else
            FLAGS(shot) = 0;
    }
}

/* one of the charged torpedoes, starting: n the shot, its speed and direction facing left, then
 * facing right */
#define TORPEDO(n, bits, vy, vxl, dirl, vxr, dirr) \
    FLAGS(&player_shots[n]) |= bits; \
    player_shots[n].timer = 6; \
    player_shots[n].y = player.points[5]; \
    player_shots[n].speed_y = vy; \
    player_shots[n].facing = player.facing; \
    if (player_shots[n].facing.b.left) { \
        player_shots[n].x = player.points[4] - 10; \
        player_shots[n].speed_x = vxl; \
        player_shots[n].count = dirl; \
    } else { \
        player_shots[n].x = player.points[4] + 10; \
        player_shots[n].speed_x = vxr; \
        player_shots[n].count = dirr; \
    } \
    player_shots[n].damage = 2; \
    object_set_frame(&player_shots[n], \
                     &fx_frames[(directions[player_shots[n].count].frame & 0xF) + FX_TORPEDO_CHARGED])

/* Homing Torpedo charged: five at once, fanned out; the first shot runs them all */
void torpedo_charged_update(struct object *shot)
{
    long i;
    long n, turn, to;

    if (!shot->flags.on_screen && shot == &player_shots[0] && weapon_energy[HOMING_TORPEDO] > 0) {
        TORPEDO(0, 0xC8, -4, -2, 5, 2, 3);
        TORPEDO(1, 0x88, -2, -4, 7, 4, 1);
        TORPEDO(2, 0x88, 0, -5, 8, 5, 0);
        TORPEDO(3, 0x88, 2, -4, 9, 4, 15);
        TORPEDO(4, 0x88, 4, -2, 11, 2, 13);
        weapon_energy[HOMING_TORPEDO] -= 3;
        if (weapon_energy[HOMING_TORPEDO] < 0)
            weapon_energy[HOMING_TORPEDO] = 0;
        sound_play(SND_X_SHOT_1);
    }
    if (shot->flags.on_screen) {
        for (i = 0; i < 5; i++) {
            if (player_shots[i].flags.drawn) {
                if (object_take_shots(&player_shots[i], 16)) {
                    player_shots[i].flags.drawn = 0;
                    object_spawn(&player_shots[i], OBJ_SHOT_STOPPED);
                    nearest_enemy = -1;
                }
                if (!(frame_count & 1)) {
                    spawner.x = player_shots[i].x;
                    spawner.y = player_shots[i].y;
                    spawner.facing = player_shots[i].facing;
                    spawner.aim_x = 0;
                    spawner.aim_y = 0;
                    object_spawn(&spawner, OBJ_TORPEDO_TRAIL);
                }
                if (player_shots[i].timer == (short)0) {
                    if (nearest_enemy >= 0) {
                        to = object_aim_dir(&player_shots[i], enemies[nearest_enemy].x,
                                            enemies[nearest_enemy].y);
                        turn = (to + 7 - player_shots[i].count) & 0xF;
                    } else
                        turn = 8;
                    if (turn < 6) {
                        player_shots[i].speed_x += directions[(player_shots[i].count - 5) & 0xF].dx;
                        player_shots[i].speed_y += directions[(player_shots[i].count - 5) & 0xF].dy;
                    } else if (turn < 8) {
                        player_shots[i].speed_x += directions[(player_shots[i].count - 2) & 0xF].dx;
                        player_shots[i].speed_y += directions[(player_shots[i].count - 2) & 0xF].dy;
                    } else if (turn > 10) {
                        player_shots[i].speed_x += directions[(player_shots[i].count + 5) & 0xF].dx;
                        player_shots[i].speed_y += directions[(player_shots[i].count + 5) & 0xF].dy;
                    } else if (turn > 8) {
                        player_shots[i].speed_x += directions[(player_shots[i].count + 2) & 0xF].dx;
                        player_shots[i].speed_y += directions[(player_shots[i].count + 2) & 0xF].dy;
                    } else {
                        player_shots[i].speed_x += directions[player_shots[i].count].dx;
                        player_shots[i].speed_y += directions[player_shots[i].count].dy;
                    }
                    if (player_shots[i].speed_x < -8)
                        player_shots[i].speed_x = -8;
                    else if (player_shots[i].speed_x > 8)
                        player_shots[i].speed_x = 8;
                    if (player_shots[i].speed_y < -8)
                        player_shots[i].speed_y = -8;
                    else if (player_shots[i].speed_y > 8)
                        player_shots[i].speed_y = 8;
                    to = object_aim_dir(&player_shots[i],
                                        player_shots[i].x + player_shots[i].speed_x,
                                        player_shots[i].y + player_shots[i].speed_y);
                    player_shots[i].count = to - 1;
                    player_shots[i].timer = 3;
                } else
                    player_shots[i].timer--;
                player_shots[i].facing.all = directions[player_shots[i].count].frame & 0x80;
                player_shots[i].x += player_shots[i].speed_x;
                player_shots[i].y += player_shots[i].speed_y;
                object_set_frame(&player_shots[i],
                                 &fx_frames[(directions[player_shots[i].count].frame & 0xF)
                                            + FX_TORPEDO_CHARGED]);
            }
        }
        n = 0;
        for (i = 0; i < 5; i++)
            if (player_shots[i].flags.drawn
                && sprite_list_2(camera_x, camera_y, &player_shots[i], player_shots[i].frame))
                n++;
        if (!n) {
            FLAGS(&player_shots[0]) = 0;
            player_shots[0].state = 0;
            FLAGS(&player_shots[1]) = 0;
            player_shots[1].state = 0;
            FLAGS(&player_shots[2]) = 0;
            player_shots[2].state = 0;
            FLAGS(&player_shots[3]) = 0;
            player_shots[3].state = 0;
            FLAGS(&player_shots[4]) = 0;
            player_shots[4].state = 0;
        }
    }
}

extern signed char sting_half;          /* two stings to a unit of energy */

/* Chameleon Sting: the first shot holds 8 frames in front of the buster (shot 1 is its flash),
 * then splits in three, shots 2-4 */
void sting_update(struct object *shot)
{
    long i, n;
    struct object *first;

    if (!shot->flags.on_screen && shot == &player_shots[0] && weapon_energy[CHAMELEON_STING] > 0) {
        FLAGS(&player_shots[0]) = 0;
        FLAGS(&player_shots[0]) |= F_DRAWN | F_IN_USE | F_ON_SCREEN;
        player_shots[0].y = player.points[5];
        player_shots[0].x = player.points[4];
        player_shots[0].facing = player.facing;
        player_shots[0].damage = 2;
        player_shots[0].timer = 0;
        object_set_frame(&player_shots[0], &fx_frames[FX_STING_FLASH]);
        FLAGS(&player_shots[1]) = 0;
        FLAGS(&player_shots[1]) |= F_DRAWN | F_ON_SCREEN;
        player_shots[1].x = player_shots[0].points[4];
        player_shots[1].y = player_shots[0].points[5];
        player_shots[1].facing = player_shots[0].facing;
        player_shots[1].timer = 0;
        object_set_frame(&player_shots[1], &fx_frames[FX_STING]);
        FLAGS(&player_shots[2]) = 0;
        player_shots[2].x = player_shots[0].points[4];
        player_shots[2].y = player_shots[0].points[5];
        player_shots[2].facing = player_shots[0].facing;
        if (player_shots[2].facing.b.left)
            player_shots[2].speed_x = -10;
        else
            player_shots[2].speed_x = 10;
        player_shots[2].speed_y = -5;
        player_shots[2].damage = 2;
        object_set_frame(&player_shots[2], &fx_frames[FX_STING_UP]);
        FLAGS(&player_shots[3]) = 0;
        player_shots[3].x = player_shots[0].points[4];
        player_shots[3].y = player_shots[0].points[5];
        player_shots[3].facing = player_shots[0].facing;
        if (player_shots[3].facing.b.left)
            player_shots[3].speed_x = -12;
        else
            player_shots[3].speed_x = 12;
        player_shots[3].speed_y = 0;
        player_shots[3].damage = 2;
        object_set_frame(&player_shots[3], &fx_frames[FX_STING_FLASH]);
        FLAGS(&player_shots[4]) = 0;
        player_shots[4].x = player_shots[0].points[4];
        player_shots[4].y = player_shots[0].points[5];
        player_shots[4].facing = player_shots[0].facing;
        if (player_shots[4].facing.b.left)
            player_shots[4].speed_x = -10;
        else
            player_shots[4].speed_x = 10;
        player_shots[4].speed_y = 5;
        player_shots[4].damage = 2;
        object_set_frame(&player_shots[4], &fx_frames[FX_STING_DOWN]);
        sting_half++;
        if (sting_half > (signed char)1) {
            sting_half = 0;
            weapon_energy[CHAMELEON_STING]--;
        }
        sound_play(SND_STING);
    }
    if (player_shots[0].flags.on_screen && !player_shots[0].flags.spent
        && player_shots[0].timer < (short)8) {
        player_shots[0].x += player_shots[0].facing.b.left ? -1 : 1;
        object_set_frame(&player_shots[0], &fx_frames[FX_STING_FLASH]);
        player_shots[0].timer++;
        if (player_shots[0].timer > (short)7) {
            player_shots[0].flags.drawn = 0;
            FLAGS(&player_shots[2]) |= F_DRAWN | F_ON_SCREEN;
            FLAGS(&player_shots[3]) |= F_DRAWN | F_ON_SCREEN;
            FLAGS(&player_shots[4]) |= F_DRAWN | F_ON_SCREEN;
        } else if (object_take_shots(&player_shots[0], 8)) {
            FLAGS(&player_shots[1]) = 0;
            FLAGS(&player_shots[2]) = 0;
            FLAGS(&player_shots[3]) = 0;
            FLAGS(&player_shots[4]) = 0;
            player_shots[0].flags.spent = 1;
            player_shots[0].steps = 0;
        }
        if (player_shots[0].flags.drawn)
            sprite_list_2(camera_x, camera_y, &player_shots[0], player_shots[0].frame);
    } else if (player_shots[0].flags.on_screen && player_shots[0].flags.spent) {
        if (player_shots[0].steps < (short)6) {
            first = &player_shots[0];   /* so that the count goes up between the arguments and the call */
            player_shots[0].frame = &fx_frames[(player_shots[0].steps >> 1) + FX_SHOT_HITS];
            player_shots[0].steps++;
            object_set_frame(first, player_shots[0].frame);
            sprite_list_3(camera_x, camera_y, &player_shots[0], player_shots[0].frame);
        } else
            FLAGS(&player_shots[0]) = 0;
    }
    if (player_shots[1].flags.on_screen) {
        object_set_frame(&player_shots[1],
                         &fx_frames[((player_shots[1].timer < (short)10 ? player_shots[1].timer
                                      : 17 - player_shots[1].timer) >> 1) + FX_STING]);
        player_shots[1].timer++;
        if (player_shots[1].timer > (short)17)
            FLAGS(&player_shots[1]) = 0;
        if (player_shots[1].flags.drawn)
            sprite_list_2(camera_x, camera_y, &player_shots[1], player_shots[1].frame);
    }
    for (i = 2; i < 5; i++) {
        if (player_shots[i].flags.on_screen && !player_shots[i].flags.spent) {
            player_shots[i].x += player_shots[i].speed_x;
            player_shots[i].y += player_shots[i].speed_y;
            object_set_frame(&player_shots[i], player_shots[i].frame);
            if (object_take_shots(&player_shots[i], 8)) {
                player_shots[i].flags.spent = 1;
                player_shots[i].steps = 0;
            }
            if (!sprite_list_2(camera_x, camera_y, &player_shots[i], player_shots[i].frame))
                FLAGS(&player_shots[i]) = 0;
        } else if (player_shots[i].flags.on_screen && player_shots[i].flags.spent) {
            if (player_shots[i].steps < (short)6) {
                player_shots[i].frame = &fx_frames[(player_shots[i].steps >> 1) + FX_SHOT_HITS];
                player_shots[i].steps++;
                object_set_frame(&player_shots[i], player_shots[i].frame);
                sprite_list_3(camera_x, camera_y, &player_shots[i], player_shots[i].frame);
            } else
                FLAGS(&player_shots[i]) = 0;
        }
    }
    n = 0;
    for (i = 0; i < 5; i++)
        if (player_shots[i].flags.drawn)
            n++;
    if (!n) {
        FLAGS(&player_shots[0]) = 0;
        FLAGS(&player_shots[1]) = 0;
        FLAGS(&player_shots[2]) = 0;
        FLAGS(&player_shots[3]) = 0;
        FLAGS(&player_shots[4]) = 0;
    }
}

extern unsigned charge_time;

/* Chameleon Sting charged: X can't be hurt for a while, flickering (shots_update) */
void sting_charged_update(struct object *shot)
{
    if (!player.flags.shielded && weapon_energy[CHAMELEON_STING] > 0) {
        player.flags.shielded = 1;
        charge_time = 0;
        weapon_energy[CHAMELEON_STING] -= 4;
        if (weapon_energy[CHAMELEON_STING] < 0)
            weapon_energy[CHAMELEON_STING] = 0;
        sound_play(SND_SHIELD_ON);
    }
}

extern int probe_w, probe_dx, probe_h, probe_dy;
extern short layer_render(struct object *obj, int layer, int flags);

/* Rolling Shield: it rolls along the floor, 4 pixels a frame, and turns back at a wall; at the
 * second it bursts */
void shield_update(struct object *shot)
{
    short touch;
    short hit;

    if (!shot->flags.on_screen && shot == &player_shots[0] && weapon_energy[ROLLING_SHIELD] > 0) {
        FLAGS(shot) |= F_DRAWN | F_IN_USE | F_ON_SCREEN;
        shot->y = player.points[5];
        shot->x = player.points[4];
        shot->facing = player.facing;
        shot->speed_y = 0;
        shot->speed_x = 0;
        shot->steps = 2;
        shot->timer = 0;
        shot->damage = 2;
        shot->aim_x = 0;
        object_set_frame(shot, &fx_frames[FX_SHIELD_STARTS]);
        weapon_energy[ROLLING_SHIELD]--;
        sound_play(SND_SHIELD);
    }
    probe_dy = -10;
    probe_h = 10;
    if (shot->flags.on_screen && shot->steps > (short)0) {
        if (--shot->steps == (short)0) {
            object_set_frame(shot, &fx_frames[FX_SHIELD]);
            if (!(game_flags & G_WON)) {
                push_y = 0;
                push_x = shot->facing.b.left ? -1 : 1;
                layer_render(shot, 1, 1);
                shot->x += push_x;
                shot->y += push_y;
                object_set_frame(shot, &fx_frames[FX_SHIELD]);
            }
        }
        if (!sprite_list_2(camera_x, camera_y, shot, shot->frame))
            FLAGS(shot) = 0;
    } else if (shot->flags.on_screen) {
        push_y = 0;
        push_x = shot->facing.b.left ? -4 : 4;
        if (!(game_flags & G_WON))
            touch = layer_render(shot, 1, 1);
        else
            touch = 0;
        shot->x += push_x;
        shot->y += push_y;
        if (shot->facing.b.left) {
            if ((short)(touch & MET_LEFT)) {
                shot->facing.all = RIGHT;
                shot->aim_x++;
            }
        } else if ((short)(touch & MET_RIGHT)) {
            shot->facing.all = LEFT;
            shot->aim_x++;
        }
        object_set_frame(shot, &fx_frames[(shot->timer >> 1) + FX_SHIELD]);
        shot->timer++;
        if (shot->timer > (short)7)
            shot->timer = 0;
        hit = object_take_shots(shot, 9);
        if (hit < 0 || hit == (short)1) {
            FLAGS(shot) = 0;
            object_spawn(shot, OBJ_SHOT_STOPPED);
        }
        if (!sprite_list_2(camera_x, camera_y, shot, shot->frame))
            FLAGS(shot) = 0;
        if (shot->flags.on_screen && shot->aim_x > 1) {
            FLAGS(shot) = 0;
            object_spawn(shot, OBJ_EXPLOSION);
        }
    }
}

extern short shield_playing;            /* the charged shield's sound is on */
extern int shield_sample;               /* and its sample; 8 none */
extern void sound_stop(int sample);

/* the charged shield's sound at its end: again, while the shield is up */
void shield_sound_end(int sample)
{
    if (sound_effects_on && shield_sample < 8 && weapon == ROLLING_SHIELD && player_shots[0].flags.on_screen
        && player_shots[0].type == 15)
        sound_replay(sample, SND_SHIELD_HUM, shield_sound_end);
    else
        shield_sample = 8;
}

extern int shield_frames[];             /* how the charged shield grows, two frames each */

/* Rolling Shield charged: a shield round X till it hits something */
void shield_charged_update(struct object *shot)
{
    short hit;

    if (!shot->flags.on_screen && shot == &player_shots[0] && weapon_energy[ROLLING_SHIELD] > 0) {
        FLAGS(shot) |= F_DRAWN | F_IN_USE | F_ON_SCREEN;
        shot->x = player.x;
        shot->y = player.y;
        shot->facing.all = RIGHT;
        shot->steps = 0;
        shot->timer = 0;
        shot->damage = 12;
        object_set_frame(shot, &fx_frames[FX_SHIELD_CHARGED]);
        weapon_energy[ROLLING_SHIELD] -= 2;
        if (weapon_energy[ROLLING_SHIELD] < 0)
            weapon_energy[ROLLING_SHIELD] = 0;
        shield_playing = 1;
    }
    if (shot->flags.on_screen && shot->steps < (short)30) {
        shot->x = player.x;
        shot->y = player.y;
        object_set_frame(shot, &fx_frames[shield_frames[shot->steps++ >> 1] + FX_SHIELD_CHARGED]);
        if (!sprite_list_2(camera_x, camera_y, shot, shot->frame))
            FLAGS(shot) = 0;
    } else if (shot->flags.on_screen && !shot->flags.spent) {
        shot->x = player.x;
        shot->y = player.y;
        object_set_frame(shot, &fx_frames[(shot->timer >> 1) + FX_SHIELD_ENDS]);
        shot->timer++;
        if (shot->timer > (short)9)
            shot->timer = 0;
        hit = object_take_shots(shot, 18);
        if (hit < 0 || hit == (short)1) {
            shot->flags.spent = 1;
            shot->timer = 5;
        }
        if (!(frame_parity & 1)) {
            if (!sprite_list_2(camera_x, camera_y, shot, shot->frame))
                FLAGS(shot) = 0;
        }
        if (shield_playing && shield_sample >= 8)
            shield_sample = sound_play_then(SND_SHIELD_ON, shield_sound_end);
        else if (!shield_playing && shield_sample < 8) {
            sound_stop(shield_sample);
            shield_sample = 8;
        }
    } else if (shot->flags.on_screen && shot->flags.spent) {
        shield_playing = 0;
        object_set_frame(shot, &fx_frames[shield_frames[shot->timer >> 1] + FX_SHIELD_CHARGED]);
        if (shot->timer > (short)0)
            shot->timer--;
        else
            FLAGS(shot) = 0;
        if (!sprite_list_2(camera_x, camera_y, shot, shot->frame))
            FLAGS(shot) = 0;
    }
}

extern signed char fire_count;          /* twelve flames to a unit of energy */

/* Fire Wave: a flame a few frames long, out in water */
void fire_update(struct object *shot)
{
    if (!shot->flags.on_screen && weapon_energy[FIRE_WAVE] > 0) {
        FLAGS(shot) |= F_DRAWN | F_IN_USE | F_ON_SCREEN;
        shot->y = player.points[5];
        shot->x = player.points[4];
        shot->facing = player.facing;
        shot->timer = 0;
        shot->damage = 2;
        object_set_frame(shot, &fx_frames[FX_FIRE]);
        fire_count++;
        if (fire_count > (signed char)11) {
            fire_count = 0;
            weapon_energy[FIRE_WAVE]--;
            sound_play(SND_FIRE_WAVE);
        }
        if (map_attr_at(shot->x, shot->bottom, 1).b.water) {
            FLAGS(shot) = 0;
            object_spawn(shot, OBJ_FIRE_WAVE_END);
        }
    }
    if (shot->flags.on_screen) {
        if (object_take_shots(shot, 10)) {
            FLAGS(shot) = 0;
            object_spawn(shot, OBJ_FIRE_WAVE_END);
        }
        if (shot->timer < (short)4)
            object_set_frame(shot, &fx_frames[(shot->timer & 1) + FX_FIRE]);
        else
            object_set_frame(shot, &fx_frames[FX_FIRE_ENDS]);
        sprite_list_2(camera_x, camera_y, shot, shot->frame);
        shot->x += shot->facing.b.left ? -10 : 10;
        shot->timer++;
        if (shot->timer > (short)4 || map_attr_at(shot->x, shot->bottom, 1).b.water) {
            FLAGS(shot) = 0;
            object_spawn(shot, OBJ_FIRE_WAVE_END);
        }
    }
}

/* Fire Wave charged: a fireball that falls to the floor and stands up as a pillar, each pillar
 * starting the next 15 pixels on. timer 0-3 falling, 4-5 landing, 6 the pillar (steps). */
void fire_charged_update(struct object *shot)
{
    long i, n;
    short touch;
    struct object *next;

    if (!shot->flags.on_screen && shot == &player_shots[0] && weapon_energy[FIRE_WAVE] > 0) {
        FLAGS(shot) |= F_DRAWN | F_IN_USE | F_ON_SCREEN;
        shot->state = 0;
        shot->y = player.points[5];
        shot->x = player.points[4];
        shot->facing = player.facing;
        shot->speed_y = 0;
        shot->speed_x = 0;
        shot->aim_x = shot->facing.b.left ? -2 : 2;
        shot->timer = 0;
        shot->damage = 8;
        object_set_frame(shot, &fx_frames[FX_FIRE_PILLAR + 1]);
        FLAGS(&player_shots[1]) = F_ON_SCREEN;
        FLAGS(&player_shots[2]) = F_ON_SCREEN;
        FLAGS(&player_shots[3]) = F_ON_SCREEN;
        FLAGS(&player_shots[4]) = F_ON_SCREEN;
        weapon_energy[FIRE_WAVE] -= 3;
        if (weapon_energy[FIRE_WAVE] < 0)
            weapon_energy[FIRE_WAVE] = 0;
    } else if (shot->flags.on_screen) {
        for (i = 0; i < 5; i++) {
            if (player_shots[i].flags.drawn) {
                if (player_shots[i].timer < (short)4) {
                    probe_dy = -15;
                    probe_h = 15;
                    probe_w = 15;
                    push_y = 0;
                    push_x = player_shots[i].aim_x;
                    player_shots[i].speed_x = 0;
                    touch = layer_render(&player_shots[i], 1, 1);
                    player_shots[i].x += push_x;
                    player_shots[i].y += push_y;
                    if (player_shots[i].aim_x < -2 || player_shots[i].aim_x > 2)
                        player_shots[i].aim_x = 0;
                    if (player_shots[i].timer < (short)2) {
                        object_set_frame(&player_shots[i], &fx_frames[FX_FIRE_PILLAR + 1]);
                        player_shots[i].timer++;
                    } else
                        object_set_frame(&player_shots[i], &fx_frames[FX_FIRE_PILLAR + 2]);
                    if (map_attr_at(player_shots[i].x, player_shots[i].y, 1).b.water) {
                        player_shots[i].flags.drawn = 0;
                        player_shots[i].aim_x = 0;
                        player_shots[i].aim_y = -2;
                        object_spawn(&player_shots[i], OBJ_SMOKE);
                        sound_play(SND_FIRE_WAVE);
                    } else if (AS_INT(touch) & MET_SIDE) {
                        player_shots[i].flags.drawn = 0;
                        sound_play(SND_FIRE_WAVE);
                    } else if (map_attr_at(player_shots[i].x, player_shots[i].bottom, 1).all
                               & (A_SLOPE | A_SLOPE_KIND | A_WALL | A_FLOOR)) {
                        object_set_frame(&player_shots[i], &fx_frames[FX_FIRE_PILLAR]);
                        player_shots[i].timer = 4;
                        sound_play(SND_FIRE_WAVE);
                    } else if (player_shots[i].timer == (short)3)
                        player_shots[i].flags.drawn = 0;
                } else if (player_shots[i].timer < (short)6) {
                    player_shots[i].timer++;
                    player_shots[i].steps = 0;
                } else if (player_shots[i].steps < (short)18) {
                    object_set_frame(&player_shots[i],
                                     &fx_frames[player_shots[i].steps + (FX_FIRE_PILLAR + 1)]);
                    object_take_shots(&player_shots[i], 19);
                    if (player_shots[i].steps++ == (short)4) {
                        if (i < 4)
                            next = &player_shots[i + 1];
                        else
                            next = &player_shots[0];
                        next->flags.drawn = 1;
                        next->state = 0;
                        next->y = player_shots[i].y;
                        next->x = player_shots[i].x;
                        next->facing = player_shots[i].facing;
                        next->speed_y = 15;
                        next->speed_x = 0;
                        next->aim_x = next->facing.b.left ? -15 : 15;
                        next->timer = 3;
                        next->damage = 8;
                        object_set_frame(next, &fx_frames[FX_FIRE_PILLAR + 1]);
                    }
                } else
                    player_shots[i].flags.drawn = 0;
            }
        }
        n = 0;
        for (i = 0; i < 5; i++)
            if (player_shots[i].flags.drawn) {
                if (sprite_list_2(camera_x, camera_y, &player_shots[i], player_shots[i].frame))
                    n++;
                else
                    player_shots[i].flags.drawn = 0;
            }
        if (!n) {
            FLAGS(&player_shots[0]) = 0;
            player_shots[0].state = 0;
            FLAGS(&player_shots[1]) = 0;
            player_shots[1].state = 0;
            FLAGS(&player_shots[2]) = 0;
            player_shots[2].state = 0;
            FLAGS(&player_shots[3]) = 0;
            player_shots[3].state = 0;
            FLAGS(&player_shots[4]) = 0;
            player_shots[4].state = 0;
        }
    }
}

/* Storm Tornado: a row of up to ten pieces of wind, 16 pixels apart, that grows and then blows
 * away; drawn every other frame. steps is its length so far. */
void tornado_update(struct object *shot)
{
    long i, n;

    if (!shot->flags.on_screen && shot == &player_shots[0] && weapon_energy[STORM_TORNADO] > 0) {
        FLAGS(shot) |= F_DRAWN | F_IN_USE | F_ON_SCREEN;
        shot->y = player.points[5];
        shot->x = player.points[4];
        shot->facing = player.facing;
        shot->timer = 0;
        shot->steps = 0;
        shot->damage = 2;
        weapon_energy[STORM_TORNADO]--;
        sound_play(SND_TORNADO);
    }
    if (shot->flags.on_screen && shot->x >= camera_x && camera_x + 319 >= shot->x) {
        n = (shot->timer >> 1) * 3;
        shot->timer++;
        if (shot->timer > (short)7)
            shot->timer = 0;
        spawner.x = shot->x;
        spawner.y = shot->y;
        spawner.facing = shot->facing;
        object_set_frame(&spawner, &fx_frames[n + FX_TORNADO]);
        if (!(frame_parity & 1))
            sprite_list_2(camera_x, camera_y, &spawner, spawner.frame);
        for (i = 0; i < 10 && i < shot->steps; i++) {
            object_set_frame(&spawner, &fx_frames[n + (FX_TORNADO + 1)]);
            if (!(frame_parity & 1)
                && sprite_list_2(camera_x, camera_y, &spawner, spawner.frame))
                object_take_shots(&spawner, 11);
            spawner.x += shot->facing.b.left ? -16 : 16;
        }
        spawner.x -= shot->facing.b.left ? -16 : 16;
        object_set_frame(&spawner, &fx_frames[n + (FX_TORNADO + 2)]);
        if (!(frame_parity & 1))
            sprite_list_2(camera_x, camera_y, &spawner, spawner.frame);
        if (shot->steps > (short)14)
            shot->x += shot->facing.b.left ? -10 : 10;
        else if (shot->steps > (short)10 || !(AS_INT(shot->timer) & 3))
            shot->steps++;
    } else if (shot->flags.on_screen)
        FLAGS(shot) = 0;
}

/* Storm Tornado charged: a column of wind over and under the buster, 1, then 3, then 15 pieces
 * high */
void tornado_charged_update(struct object *shot)
{
    long i, n;

    if (!shot->flags.on_screen && shot == &player_shots[0] && weapon_energy[STORM_TORNADO] > 0) {
        FLAGS(shot) |= F_DRAWN | F_IN_USE | F_ON_SCREEN;
        shot->y = player.points[5];
        shot->x = player.points[4];
        shot->facing = player.facing;
        shot->timer = 0;
        shot->steps = 0;
        shot->damage = 4;
        weapon_energy[STORM_TORNADO] -= 2;
        if (weapon_energy[STORM_TORNADO] < 0)
            weapon_energy[STORM_TORNADO] = 0;
        sound_play(SND_X_SHOT_1);
    }
    if (shot->flags.on_screen) {
        shot->y = player.points[5];
        spawner.x = shot->x;
        spawner.y = shot->y - shot->steps * 32;
        spawner.facing = shot->facing;
        n = shot->steps * 2;
        for (i = 0; i <= n; i++) {
            object_set_frame(&spawner, &fx_frames[((shot->timer & 7) >> 1) + FX_TORNADO_CHARGED]);
            if (!(frame_parity & 1)
                && sprite_list_2(camera_x, camera_y, &spawner, spawner.frame))
                object_take_shots(&spawner, 20);
            spawner.y += 32;
        }
        shot->timer++;
        if (!(AS_INT(shot->timer) & 7)) {
            if (shot->steps < (short)1)
                shot->steps = 1;
            else if (shot->steps < (short)7)
                shot->steps = 7;
        }
        if (shot->timer > (short)63)
            FLAGS(shot) = 0;
    }
}

/* Electric Spark */
void spark_update(struct object *shot)
{
    if (!shot->flags.on_screen && shot <= &player_shots[2] && weapon_energy[ELECTRIC_SPARK] > 0) {
        FLAGS(shot) |= F_DRAWN | F_IN_USE | F_ON_SCREEN;
        shot->x = player.points[4];
        shot->y = player.points[5];
        shot->facing = player.facing;
        shot->timer = 0;
        shot->damage = 2;
        object_set_frame(shot, &fx_frames[FX_SPARK]);
        weapon_energy[ELECTRIC_SPARK]--;
        sound_play(SND_SPARK);
    }
    if (shot->flags.on_screen && !shot->flags.spent) {
        if (object_take_shots(shot, 12)) {
            shot->flags.spent = 1;
            shot->steps = 0;
        }
        shot->x += shot->facing.b.left ? -6 : 6;
        object_set_frame(shot, &fx_frames[(shot->timer >> 1) + FX_SPARK]);
        shot->timer++;
        if (shot->timer > (short)7)
            shot->timer = 0;
        if (!sprite_list_2(camera_x, camera_y, shot, shot->frame))
            FLAGS(shot) = 0;
    } else if (shot->flags.on_screen) {
        if (shot->steps > (short)9)
            FLAGS(shot) = 0;
        else if (shot->steps < (short)2 || shot->steps > (short)7)
            object_set_frame(shot, &fx_frames[FX_SPARK_SPLITS]);
        else if (shot->steps < (short)4 || shot->steps > (short)5)
            object_set_frame(shot, &fx_frames[FX_SPARK_SPLITS + 1]);
        else
            object_set_frame(shot, &fx_frames[FX_SPARK_SPLITS + 2]);
        shot->steps++;
        sprite_list_3(camera_x, camera_y, shot, shot->frame);
    }
}

/* Electric Spark charged: a spark opens up and down, then a wall of electricity goes off each
 * way (shots 0 and 3) */
void spark_charged_update(struct object *shot)
{
    if (!shot->flags.on_screen && shot == &player_shots[0] && weapon_energy[ELECTRIC_SPARK] > 0) {
        FLAGS(&player_shots[0]) = 0;
        FLAGS(&player_shots[0]) |= F_DRAWN | F_IN_USE | F_ON_SCREEN;
        player_shots[0].y = player.points[5];
        player_shots[0].x = player.points[4];
        player_shots[0].facing = player.facing;
        player_shots[0].timer = 0;
        player_shots[0].steps = 0;
        player_shots[0].damage = 16;
        object_set_frame(&player_shots[0], &fx_frames[FX_SPARK_SPLITS + 2]);
        FLAGS(&player_shots[3]) = 0;
        FLAGS(&player_shots[3]) |= F_ON_SCREEN;
        weapon_energy[ELECTRIC_SPARK] -= 2;
        if (weapon_energy[ELECTRIC_SPARK] < 0)
            weapon_energy[ELECTRIC_SPARK] = 0;
        sound_play(SND_SPARK);
    }
    if (player_shots[0].flags.on_screen) {
        if (player_shots[0].timer < (short)6) {
            object_set_frame(&player_shots[0],
                             &fx_frames[2 - (player_shots[0].timer >> 1) + FX_SPARK_SPLITS]);
            /* the count goes up between the arguments and the call in the original */
            sprite_list_2((player_shots[0].timer++, camera_x), camera_y, &player_shots[0],
                          player_shots[0].frame);
        } else if (player_shots[0].timer < (short)10) {
            spawner.x = player_shots[0].x;
            spawner.y = player_shots[0].y - (player_shots[0].timer - 6) * 8;
            spawner.facing = player_shots[0].facing;
            object_set_frame(&spawner, &fx_frames[FX_SPARK_SPLITS]);
            sprite_list_2(camera_x, camera_y, &spawner, spawner.frame);
            spawner.y = player_shots[0].y + (player_shots[0].timer - 6) * 8;
            object_set_frame(&spawner, &fx_frames[FX_SPARK_SPLITS]);
            sprite_list_2(camera_x, camera_y, &spawner, spawner.frame);
            player_shots[0].timer++;
        } else if (player_shots[0].flags.drawn) {
            if (player_shots[0].timer == (short)10) {
                FLAGS(&player_shots[3]) |= F_DRAWN | F_ON_SCREEN;
                player_shots[3].x = player_shots[0].x;
                player_shots[3].y = player_shots[0].y;
                player_shots[3].facing = player_shots[0].facing;
                player_shots[3].steps = 0;
                player_shots[3].damage = 16;
                object_set_frame(&player_shots[3], &fx_frames[FX_SPARK_WAVE]);
                player_shots[0].timer++;
            }
            object_set_frame(&player_shots[0], &fx_frames[(player_shots[0].steps >> 1) + FX_SPARK_WAVE]);
            player_shots[0].steps++;
            if (player_shots[0].steps > (short)7)
                player_shots[0].steps = 0;
            object_take_shots(&player_shots[0], 21);
            if (!sprite_list_2(camera_x, camera_y, &player_shots[0], player_shots[0].frame))
                player_shots[0].flags.drawn = 0;
            player_shots[0].x += player_shots[0].facing.b.left ? -14 : 14;
        }
    }
    if (player_shots[3].flags.drawn) {
        object_set_frame(&player_shots[3], &fx_frames[(player_shots[3].steps >> 1) + FX_SPARK_WAVE]);
        player_shots[3].steps++;
        if (player_shots[3].steps > (short)7)
            player_shots[3].steps = 0;
        object_take_shots(&player_shots[3], 21);
        if (!sprite_list_2(camera_x, camera_y, &player_shots[3], player_shots[3].frame))
            player_shots[3].flags.drawn = 0;
        player_shots[3].x += player_shots[3].facing.b.left ? 14 : -14;
    }
    if (!player_shots[0].flags.drawn && !player_shots[3].flags.drawn) {
        FLAGS(&player_shots[0]) = 0;
        FLAGS(&player_shots[3]) = 0;
    }
}

/* Boomerang Cutter: straight for 8 frames, then it turns back to X, a sixteenth a frame; caught,
 * it gives its energy back. count is its direction, status which way it turns: 1 not yet said,
 * 2 up, 4 the short way. */
void cutter_update(struct object *shot)
{
    long turn;
    short hit;

    if (!shot->flags.on_screen && shot <= &player_shots[2] && weapon_energy[BOOMERANG_CUTTER] > 0) {
        FLAGS(shot) |= F_DRAWN | F_IN_USE | F_ON_SCREEN;
        shot->x = player.points[4];
        shot->y = player.points[5];
        shot->facing = player.facing;
        if (shot->facing.b.left)
            shot->count = 8;
        else
            shot->count = 0;
        shot->wreck_time = 8;
        shot->status.all = 1;
        shot->timer = 0;
        shot->damage = 2;
        object_set_frame(shot, &fx_frames[FX_CUTTER]);
        weapon_energy[BOOMERANG_CUTTER]--;
        sound_play(SND_CUTTER);
    }
    if (shot->flags.on_screen) {
        object_set_frame(shot, &fx_frames[(shot->timer >> 1) + FX_CUTTER]);
        shot->timer++;
        if (shot->timer > (short)15)
            shot->timer = 0;
        sprite_list_2(camera_x, camera_y, shot, shot->frame);
        hit = object_take_shots(shot, 13);
        if (hit < 0 || hit == (short)1) {
            FLAGS(shot) = 0;
            object_spawn(shot, OBJ_SHOT_STOPPED);
        }
        if (shot->wreck_time == 0) {
            if (AS_INT(shot->status) & 1) {
                if (player.top < shot->y)
                    shot->status.all = shot->facing.b.left ? 0 : 2;
                else
                    shot->status.all = shot->facing.b.left ? 2 : 0;
            }
            turn = object_aim_dir(shot, player.x, player.y);
            turn = (turn + 7 - shot->count) & 0xF;
            if (turn >= 7 && turn <= 9)
                shot->status.all = 4;
            if (turn != 8 && AS_INT(shot->status) & 4) {
                if (turn > 8)
                    shot->count = (shot->count + 1) & 0xF;
                else
                    shot->count = (shot->count - 1) & 0xF;
            } else if (turn != 8 && AS_INT(shot->status) & 2)
                shot->count = (shot->count + 1) & 0xF;
            else if (turn != 8)
                shot->count = (shot->count - 1) & 0xF;
            shot->wreck_time = 1;
        } else if (shot->wreck_time != 0)
            shot->wreck_time--;
        shot->x += directions[shot->count].dx * 4;
        shot->y += directions[shot->count].dy * 4;
        if (shot->x >= player.left && shot->x <= player.right && shot->y >= player.top
            && shot->y <= player.bottom) {
            FLAGS(shot) = 0;
            if (weapon_energy[BOOMERANG_CUTTER] < 28)
                weapon_energy[BOOMERANG_CUTTER]++;
        }
    }
}

/* one of the four big cutters, starting at X */
#define CUTTER(n, dir) \
    player_shots[n].x = player.x; \
    player_shots[n].y = player.y; \
    player_shots[n].last_left = player.x; \
    player_shots[n].last_top = player.y; \
    player_shots[n].facing = player.facing; \
    player_shots[n].count = dir

/* Boomerang Cutter charged: four big ones, spinning outwards, each with its trail a frame behind
 * (its last place). Shot 0's timer is the frames till they next turn, its steps the turns left,
 * its wreck_time the picture. */
void cutter_charged_update(struct object *shot)
{
    long i, n;

    if (!shot->flags.on_screen && shot == &player_shots[0] && weapon_energy[BOOMERANG_CUTTER] > 0) {
        FLAGS(&player_shots[0]) |= F_DRAWN | F_IN_USE | F_ON_SCREEN;
        CUTTER(0, 0);
        player_shots[0].timer = 4;
        player_shots[0].steps = 14;
        player_shots[0].wreck_time = 0;
        player_shots[0].damage = 8;
        FLAGS(&player_shots[1]) |= F_DRAWN | F_ON_SCREEN;
        CUTTER(1, 4);
        player_shots[1].damage = 8;
        FLAGS(&player_shots[2]) |= F_DRAWN | F_ON_SCREEN;
        CUTTER(2, 8);
        player_shots[2].damage = 8;
        FLAGS(&player_shots[3]) |= F_DRAWN | F_ON_SCREEN;
        CUTTER(3, 12);
        player_shots[3].damage = 8;
        weapon_energy[BOOMERANG_CUTTER] -= 2;
        if (weapon_energy[BOOMERANG_CUTTER] < 0)
            weapon_energy[BOOMERANG_CUTTER] = 0;
        sound_play(SND_X_SHOT_1);
    }
    if (shot->flags.on_screen) {
        for (i = 0; i < 4; i++) {
            if (player_shots[i].flags.drawn) {
                spawner.x = player_shots[i].last_left;
                spawner.y = player_shots[i].last_top;
                spawner.facing = player_shots[i].facing;
                object_set_frame(&spawner,
                                 &fx_frames[(player_shots[0].wreck_time >> 1) + FX_CUTTER_CHARGED_TRAIL]);
                sprite_list_2(camera_x, camera_y, &spawner, spawner.frame);
                object_set_frame(&player_shots[i],
                                 &fx_frames[(player_shots[0].wreck_time >> 1) + FX_CUTTER_CHARGED]);
                if (!sprite_list_2(camera_x, camera_y, &player_shots[i], player_shots[i].frame)
                    && player_shots[0].steps == (short)0)
                    player_shots[i].flags.drawn = 0;
                object_take_shots(&player_shots[i], 22);
                if (player_shots[0].timer == (short)0 && player_shots[0].steps != (short)0) {
                    if (player_shots[i].facing.b.left)
                        player_shots[i].count = (player_shots[i].count + 1) & 0xF;
                    else
                        player_shots[i].count = (player_shots[i].count - 1) & 0xF;
                }
                player_shots[i].last_left = player_shots[i].x;
                player_shots[i].last_top = player_shots[i].y;
                player_shots[i].x += directions[player_shots[i].count].dx * 6;
                player_shots[i].y += directions[player_shots[i].count].dy * 6;
            }
        }
        player_shots[0].wreck_time++;
        if (player_shots[0].wreck_time > 15)
            player_shots[0].wreck_time = 0;
        if (player_shots[0].timer == (short)0) {
            if (player_shots[0].steps != (short)0)
                player_shots[0].steps--;
            player_shots[0].timer = 0;
        } else
            player_shots[0].timer--;
        n = 0;
        for (i = 0; i < 5; i++)
            if (player_shots[i].flags.drawn)
                n++;
        if (!n) {
            FLAGS(&player_shots[0]) = 0;
            player_shots[0].state = 0;
            FLAGS(&player_shots[1]) = 0;
            player_shots[1].state = 0;
            FLAGS(&player_shots[2]) = 0;
            player_shots[2].state = 0;
            FLAGS(&player_shots[3]) = 0;
            player_shots[3].state = 0;
        }
    }
}

/* one of the splinters the ice breaks into, back the way it came */
#define SPLINTER(n, vx, vy) \
    player_shots[n].type = shot->type; \
    FLAGS(&player_shots[n]) |= F_DRAWN | F_SPENT | F_IN_USE | F_ON_SCREEN; \
    player_shots[n].facing = shot->facing; \
    player_shots[n].speed_x = player_shots[n].facing.b.left ? vx : -vx; \
    player_shots[n].speed_y = vy; \
    player_shots[n].x = shot->x + player_shots[n].speed_x; \
    player_shots[n].y = shot->y; \
    player_shots[n].timer = 0; \
    player_shots[n].damage = 2

/* Shotgun Ice: it breaks into five on what it hits (flags.hurt); f4 marks a splinter, which only
 * hits once */
void ice_update(struct object *shot)
{
    long i, n;

    if (!shot->flags.on_screen && shot == &player_shots[0] && weapon_energy[SHOTGUN_ICE] > 0) {
        FLAGS(shot) = 0;
        FLAGS(shot) |= F_DRAWN | F_IN_USE | F_ON_SCREEN;
        shot->x = player.points[4];
        shot->y = player.points[5];
        shot->facing = player.facing;
        shot->speed_x = shot->facing.b.left ? -14 : 14;
        shot->speed_y = 0;
        shot->timer = 0;
        shot->damage = 2;
        FLAGS(&player_shots[1]) = 0;
        FLAGS(&player_shots[2]) = 0;
        FLAGS(&player_shots[3]) = 0;
        FLAGS(&player_shots[4]) = 0;
        weapon_energy[SHOTGUN_ICE]--;
        sound_play(SND_X_SHOT);
    }
    if (shot->flags.on_screen) {
        if (shot->flags.drawn) {
            if (shot->flags.spent)
                object_set_frame(shot, &fx_frames[FX_ICE_PIECE]);
            else
                object_set_frame(shot, &fx_frames[FX_ICE]);
            if (object_take_shots(shot, 14)) {
                if (!shot->flags.spent)
                    shot->flags.hurt = 1;
                else
                    shot->flags.drawn = 0;
            }
            if (!sprite_list_2(camera_x, camera_y, shot, shot->frame))
                shot->flags.drawn = 0;
            if (!shot->flags.spent) {
                shot->timer ^= 1;
                if (shot->timer != (short)0)
                    object_spawn(shot, OBJ_SHOTGUN_ICE_MIST);
                if (map_attr_at(shot->x, shot->y, 1).all & A_WALL)
                    shot->flags.hurt = 1;
            }
            shot->x += shot->speed_x;
            shot->y += shot->speed_y;
        }
        if (shot->flags.hurt) {
            shot->flags.hurt = 0;
            SPLINTER(0, 14, 0);
            SPLINTER(1, 10, -8);
            SPLINTER(2, 12, -4);
            SPLINTER(3, 12, 4);
            SPLINTER(4, 10, 8);
        }
        n = 0;
        for (i = 0; i < 5; i++)
            if (player_shots[i].flags.drawn)
                n++;
        if (!n) {
            FLAGS(&player_shots[0]) = 0;
            player_shots[0].state = 0;
            FLAGS(&player_shots[1]) = 0;
            player_shots[1].state = 0;
            FLAGS(&player_shots[2]) = 0;
            player_shots[2].state = 0;
            FLAGS(&player_shots[3]) = 0;
            player_shots[3].state = 0;
            FLAGS(&player_shots[4]) = 0;
            player_shots[4].state = 0;
        }
    }
}

extern void object_save_box(struct object *obj);
extern void sled_carry(struct object *sled);

/* a chip of the sled: spawned from the spawner, thrown at vx, vy */
#define CHIP(vx, vy, kind) \
    spawner.aim_x = vx; \
    spawner.aim_y = vy; \
    object_spawn(&spawner, kind)

/* Shotgun Ice charged: a sled of ice X can ride. It forms for 12 frames, falls, and after 16
 * frames on the floor slides off, faster every eighth; at a wall it shatters. */
void ice_charged_update(struct object *shot)
{
    short touch, hit;

    if (!shot->flags.on_screen && shot == &player_shots[0] && weapon_energy[SHOTGUN_ICE] > 0) {
        FLAGS(shot) |= F_DRAWN | F_IN_USE | F_ON_SCREEN;
        shot->x = player.points[4];
        shot->y = player.points[5];
        shot->facing = player.facing;
        shot->speed_x = 0;
        shot->speed_y = 0;
        shot->timer = 0;
        shot->damage = 12;
        weapon_energy[SHOTGUN_ICE] -= 2;
        if (weapon_energy[SHOTGUN_ICE] < 0)
            weapon_energy[SHOTGUN_ICE] = 0;
        sound_play(SND_X_SHOT_1);
    }
    if (shot->flags.on_screen) {
        if (shot->timer < (short)12) {
            object_set_frame(shot, &fx_frames[(shot->timer >> 1) + FX_ICE_SLED_FORMS]);
            shot->timer++;
        } else {
            object_set_frame(shot, &fx_frames[FX_ICE_SLED]);
            probe_dy = -7;
            probe_h = 7;
            push_y = 0;
            if (shot->timer > (short)27 && !(AS_INT(shot->timer) & 7))
                push_x = shot->facing.b.left ? -1 : 1;
            else
                push_x = 0;
            hit = layer_render(shot, 1, 1);
            touch = hit;
            shot->x += push_x;
            shot->y += push_y;
            object_set_frame(shot, &fx_frames[FX_ICE_SLED]);
            if ((short)(hit & MET_FLOOR))
                shot->timer++;
            if ((shot->facing.b.left && (short)(touch & MET_LEFT))
                || (!shot->facing.b.left && (short)(touch & MET_RIGHT))) {
                FLAGS(shot) = 0;
                spawner.x = shot->x;
                spawner.y = shot->y;
                spawner.facing = shot->facing;
                CHIP(-1, -3, 0x47);
                CHIP(-3, -7, 0x48);
                CHIP(-2, -8, 0x47);
                CHIP(1, -5, 0x47);
                CHIP(-3, -8, 0x47);
                CHIP(-2, -8, 0x48);
                sound_play(SND_BREAK);
            } else {
                object_save_box(shot);
                if (AS_INT(shot->flags) & F_RIDDEN)
                    player.speed_y = push_y;
                sled_carry(shot);
            }
        }
        object_take_shots(shot, 23);
        if (!sprite_list_2(camera_x, camera_y, shot, shot->frame))
            FLAGS(shot) = 0;
        if (shot->timer > (short)27 && !(AS_INT(shot->timer) & 4)) {
            spawner.x = shot->x;
            spawner.y = shot->y;
            spawner.facing = shot->facing;
            object_set_frame(&spawner, &fx_frames[(shot->timer & 3) + FX_ICE_SLED_TRAIL]);
            sprite_list_2(camera_x, camera_y, &spawner, spawner.frame);
        }
    }
}

/* the Hadouken: 8 pixels a frame, trying for a hit every 2; drawn 4 frames in 6 */
void hadouken_update(struct object *shot)
{
    long i;
    short hit;

    if (!shot->flags.on_screen) {
        FLAGS(shot) |= F_IN_USE | F_ON_SCREEN;
        shot->x = player.points[4];
        shot->y = player.points[5];
        shot->facing = player.facing;
        shot->timer = 0;
        object_set_frame(shot, &fx_frames[FX_HADOUKEN]);
        sprite_list_2(camera_x, camera_y, shot, shot->frame);
        sound_play(SND_HADOUKEN);
    } else if (!shot->flags.spent) {
        for (hit = 0, i = 0; i < 4; i++) {
            shot->x += shot->facing.b.left ? -2 : 2;
            if (shot->timer < (short)2)
                object_set_frame(shot, &fx_frames[FX_HADOUKEN]);
            else
                object_set_frame(shot, &fx_frames[FX_HADOUKEN + 1]);
            hit = object_take_shots(shot, 4);
            if (hit) {
                shot->flags.spent = 1;
                shot->steps = 0;
                break;
            }
        }
        shot->timer++;
        if (shot->timer > (short)6)
            shot->timer = 0;
        else if (shot->timer < (short)5
                 && !sprite_list_2(camera_x, camera_y, shot, shot->frame))
            FLAGS(shot) = 0;
    } else if (shot->steps < (short)6) {
        object_set_frame(shot, &fx_frames[(shot->steps >> 1) + FX_HADOUKEN_HITS]);
        shot->steps++;
        sprite_list_3(camera_x, camera_y, shot, shot->frame);
    } else
        FLAGS(shot) = 0;
}
