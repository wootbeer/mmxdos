/* X's shots: player_shots[5], one routine a kind through shot_types (082DEE), by weapon * 4 +
 * charge. Matching the original byte for byte.
 *
 * A second variable set where a loop starts (hit = 0, i = 0) is only a guess at what the source
 * had there: without one, Watcom leaves out the test before the first turn. */
#define ATTR_INT                        /* map attributes as update.c has them */
#include "mmx.h"

extern struct object player_shots[5];
extern void (*shot_types[])(struct object *shot);
extern struct object objects[32];
extern short weapon_damage[][30];       /* by enemy, by weapon; -1: it bounces off */
extern short hitbox_collide(struct object *a, struct object *b);
extern short object_near_view(struct object *obj);
extern int map_block_flags(int x, int y, int layer);
extern void rubble_throw(int x, int y);
extern short sprite_list_2(int camera_x, int camera_y, struct object *obj, struct frame *frame);
extern short sprite_list_3(int camera_x, int camera_y, struct object *obj, struct frame *frame);
extern int nearest_enemy, nearest_distance;     /* the enemy nearest a shot that missed it */
extern short hit_sound, hit_big_sound, bounce_sound;    /* played already this frame */

/* a flags word written whole */
#define FLAGS(o) (*(unsigned short *)&(o)->flags)

/* X's shot (of a weapon) against the enemies, the objects that can be hit, and the blocks that
 * a shot breaks: 0 nothing, 1 it hit, 2 it destroyed what it hit (and can go on), -1 it bounced.
 * NOT YET MATCHING: every instruction is the original's, but some locals are in other places on
 * the stack. */
short object_take_shots(struct object *shot, int weapon)
{
    long x, i;
    short touch, damage;
    long y;
    union attr a;
    long n;
    short hit;

    nearest_enemy = -1;
    nearest_distance = 0x7FFFFFFF;
    hit = 0;
    for (i = 0; i < enemy_count; i++) {
        if (enemies[i].flags.shootable && enemies[i].hits > (short)0) {
            if ((hit == 0 || hit == (short)2) && (touch = hitbox_collide(shot, &enemies[i]))) {
                damage = weapon_damage[enemies[i].weapon][weapon];
                if (damage >= 0) {
                    if (enemies[i].flags.hurt || (enemies[i].hits -= damage) > (short)0) {
                        if (enemies[i].weapon > (short)5) {
                            if (!hit_big_sound) {
                                sound_play(SND_HIT_BOSS);
                                hit_big_sound = 1;
                            }
                        } else if (!hit_sound) {
                            sound_play(SND_HIT);
                            hit_sound = 1;
                        }
                        hit = 1;
                    } else
                        hit = 2;
                    if (!enemies[i].flags.hurt && damage > 0)
                        enemies[i].flags.hurt = 1;
                } else {
                    if (!bounce_sound) {
                        sound_play(SND_CHANGED);
                        bounce_sound = 1;
                    }
                    hit = -1;
                }
            } else
                touch = 0;
            if (!touch && object_near_view(&enemies[i])) {
                n = abs(enemies[i].x - shot->x) + abs(enemies[i].y - shot->y);
                if (n < nearest_distance) {
                    nearest_distance = n;
                    nearest_enemy = i;
                }
            }
        }
    }
    if (hit == 0 || hit == (short)2) {
        for (damage = 0, i = 0; i < 32; i++) {
            if (objects[i].flags.on_screen && weapon == 18 && objects[i].damage > (short)0) {
                if (hitbox_collide(shot, &objects[i])) {
                    hit = 2;
                    if (!hit_sound) {
                        sound_play(SND_HIT);
                        hit_sound = 1;
                    }
                    FLAGS(&objects[i]) = 0;
                }
            } else if (objects[i].flags.on_screen && objects[i].flags.shootable
                       && objects[i].hits > (short)0) {
                if (hitbox_collide(shot, &objects[i])) {
                    damage = weapon_damage[objects[i].weapon][weapon];
                    if (damage >= 0) {
                        if (objects[i].flags.hurt || (objects[i].hits -= damage) > (short)0) {
                            if (objects[i].weapon > (short)5) {
                                if (!hit_big_sound) {
                                    sound_play(SND_HIT_BOSS);
                                    hit_big_sound = 1;
                                }
                            } else if (!hit_sound) {
                                sound_play(SND_HIT);
                                hit_sound = 1;
                            }
                            hit = 1;
                            break;
                        }
                        hit = 2;
                        if (!objects[i].flags.hurt && damage > 0)
                            objects[i].flags.hurt = 1;
                    } else {
                        if (!bounce_sound) {
                            sound_play(SND_CHANGED);
                            bounce_sound = 1;
                        }
                        hit = -1;
                        break;
                    }
                }
            }
        }
    }
    for (y = shot->top & ~0xF; y < shot->bottom; y += 16)
        for (x = shot->left & ~0xF; x <= shot->right; x += 16)
            if (hit == 0 || hit == (short)2) {
                a = map_attr_at(x, y, 1);
                if ((a.all & 0x80) && !a.b.breakable && (map_block_flags(x, y, 1) & 0x10)) {
                    rubble_throw(x + 8, y + 8);
                    n = map_get_block(x, y, 1);
                    map_set_block(x, y, 1, n + 1);
                    hit = 2;
                }
            }
    return hit;
}

/* X fires: a weapon at a charge (0-3; more: weapon 9), if one of its shots is free (3 on the
 * screen at most, 5 of weapon 4's) */
void shot_fire(int weapon, int charge)
{
    long i, n, type;

    if (charge > 3) {
        weapon = 9;
        charge = 0;
    }
    type = weapon * 4 + charge;
    if (weapon == FIRE_WAVE && charge < 3)
        n = 5;
    else
        n = 3;
    for (i = 0; i < n; i++)
        if (!player_shots[i].flags.on_screen) {
            player_shots[i].type = type;
            shot_types[type](&player_shots[i]);
            return;
        }
}

extern unsigned charge_time;
extern int frame_count, game_flags;
extern int weapon_bands[];
extern short shield_playing;             /* weapon 3's sound is on */
extern int shield_sample;                /* and its sample; 8 none */
extern void sound_stop(int sample);

/* the shots' frame; and X's flicker with weapon 2 charged, which stops at 960 frames */
void shots_update(void)
{
    long i;

    hit_big_sound = 0;
    hit_sound = 0;
    bounce_sound = 0;
    if (weapon == CHAMELEON_STING && player.flags.shielded && charge_time < 960) {
        if (charge_time < 720) {
            palette_set_band(((frame_count >> 1) & 7) + 67, 8, 3);
            if (frame_parity & 1)
                sprite_single_set = 0;
        } else {
            palette_set_band(((frame_count >> 3) & 7) + 67, 8, 3);
            if ((unsigned char)(frame_parity & 3) == (unsigned char)3)
                sprite_single_set = 0;
        }
    } else if (player.flags.shielded) {
        palette_set_band(weapon_bands[weapon], 8, 3);
        player.flags.shielded = 0;
    }
    if (weapon != ROLLING_SHIELD && (shield_playing || shield_sample > 8)) {
        sound_stop(shield_sample);
        shield_sample = 8;
        shield_playing = 0;
    }
    for (i = 0; i < 5; i++)
        if (game_flags & G_CAMERA_JUMPS)
            FLAGS(&player_shots[i]) = 0;
        else if (player_shots[i].flags.in_use)
            shot_types[player_shots[i].type](&player_shots[i]);
}

extern int weapon_energy[];
extern void meter_draw(int x, int y, int units, int max, struct frame *icon);

/* the weapon's energy bar, by X's */
void weapon_meter(void)
{
    struct frame *icon;

    icon = 0;
    switch (weapon) {
    case CHAMELEON_STING:
        icon = &fx_frames[FX_STING_ICON];
        break;
    case ROLLING_SHIELD:
        icon = &fx_frames[FX_SHIELD_ICON];
        break;
    case FIRE_WAVE:
        icon = &fx_frames[FX_FIRE_ICON];
        break;
    case STORM_TORNADO:
        icon = &fx_frames[FX_TORNADO_ICON];
        break;
    case ELECTRIC_SPARK:
        icon = &fx_frames[FX_SPARK_ICON];
        break;
    case BOOMERANG_CUTTER:
        icon = &fx_frames[FX_CUTTER_ICON];
        break;
    case HOMING_TORPEDO:
    case SHOTGUN_ICE:
        icon = &fx_frames[FX_ICE_ICON];
        break;
    }
    if (icon)
        meter_draw(20, 56, weapon_energy[weapon], 28, icon);
}

/* the plain shot: 20 pixels a frame by 2s. Its flags: f4 it hit (a flash), hurt it bounced
 * (back and up). */
void buster_shot_update(struct object *shot)
{
    long i;
    short hit;

    if (!shot->flags.on_screen) {
        FLAGS(shot) |= F_IN_USE | F_ON_SCREEN;
        shot->x = player.points[4];
        shot->y = player.points[5];
        shot->facing = player.facing;
        object_set_frame(shot, &fx_frames[FX_SHOT]);
        sprite_list_2(camera_x, camera_y, shot, shot->frame);
        sound_play(SND_X_SHOT);
    } else if (!(AS_INT(shot->flags) & (F_SPENT | F_HURT))) {
        for (hit = 0, i = 0; i < 10; i++) {
            shot->x += shot->facing.b.left ? -2 : 2;
            object_set_frame(shot, shot->frame);
            hit = object_take_shots(shot, 0);
            if (hit < 0) {
                shot->flags.hurt = 1;
                shot->facing.all ^= LEFT;
                break;
            } else if (hit > 0) {
                shot->flags.spent = 1;
                shot->steps = 0;
                if (hit > (short)1)
                    object_spawn(shot, OBJ_SHOT_STOPPED);
                break;
            }
        }
        if (!sprite_list_2(camera_x, camera_y, shot, shot->frame))
            FLAGS(shot) = 0;
    } else if (shot->flags.spent) {
        if (shot->steps < (short)6) {
            object_set_frame(shot, &fx_frames[(shot->steps >> 1) + FX_SHOT_HITS]);
            shot->steps++;
            sprite_list_3(camera_x, camera_y, shot, shot->frame);
        } else
            FLAGS(shot) = 0;
    } else {
        shot->x += shot->facing.b.left ? -20 : 20;
        shot->y -= 10;
        object_set_frame(shot, shot->frame);
        if (!sprite_list_2(camera_x, camera_y, shot, shot->frame))
            FLAGS(shot) = 0;
    }
}

extern int shooting;

/* the first charge: 8 frames at the buster, then off, going through what it destroys. */
void charge_1_update(struct object *shot)
{
    long i;
    short hit;

    if (!shot->flags.on_screen) {
        FLAGS(shot) |= F_IN_USE | F_ON_SCREEN;
        shot->timer = 0;
        shot->steps = 0;
        shot->x = player.points[4];
        shot->y = player.points[5];
        shot->facing = player.facing;
        shot->damage = 2;
        object_set_frame(shot, &fx_frames[FX_CHARGE_1]);
        sprite_list_2(camera_x, camera_y, shot, shot->frame);
        sound_play(SND_X_SHOT_1);
    } else if (!shot->flags.spent) {
        push_x = 0;
        if (shot->steps >= (short)0 && shot->steps <= (short)7) {
            if (shot->facing.all == player.facing.all && shot->y == player.points[5])
                shot->x = player.points[4];
            shot->frame = &fx_frames[(shot->steps >> 1) + FX_CHARGE_1];
            shot->steps++;
            if (shooting < 2)
                shooting = 2;
        } else {
            push_x = shot->facing.b.left ? -2 : 2;
            shot->frame = &fx_frames[(shot->timer >> 1) + FX_CHARGE_1_FLIES];
            shot->timer++;
            if (shot->timer > (short)5)
                shot->timer = 0;
        }
        for (hit = 0, i = 0; i < 10; i++) {
            shot->x += push_x;
            object_set_frame(shot, shot->frame);
            hit = object_take_shots(shot, 1);
            if (hit == (short)1) {
                shot->flags.spent = 1;
                shot->x = shot->points[4];
                shot->y = shot->points[5];
                shot->steps = 0;
                break;
            } else if (hit < 0) {
                object_spawn(shot, OBJ_CHARGED_SHOT_STOPPED);
                FLAGS(shot) = 0;
                break;
            }
        }
        if (!sprite_list_2(camera_x, camera_y, shot, shot->frame))
            FLAGS(shot) = 0;
    } else if (shot->steps < (short)6) {
        if (shot->steps < (short)2 || shot->steps >= (short)4)
            shot->frame = &fx_frames[FX_CHARGE_1];
        else
            shot->frame = &fx_frames[FX_CHARGE_1 + 1];
        shot->steps++;
        object_set_frame(shot, shot->frame);
        sprite_list_3(camera_x, camera_y, shot, shot->frame);
    } else
        FLAGS(shot) = 0;
}

/* the second charge: the same, but 6 frames at the buster (and a register off
 * the same way) */
void charge_2_update(struct object *shot)
{
    long i;
    short hit;

    if (!shot->flags.on_screen) {
        FLAGS(shot) |= F_IN_USE | F_ON_SCREEN;
        shot->timer = 0;
        shot->steps = 0;
        shot->x = player.points[4];
        shot->y = player.points[5];
        shot->facing = player.facing;
        shot->damage = 3;
        object_set_frame(shot, &fx_frames[FX_CHARGE_2_FLIES]);
        sprite_list_2(camera_x, camera_y, shot, shot->frame);
        sound_play(SND_X_SHOT_2);
    } else if (!shot->flags.spent) {
        push_x = 0;
        if (shot->steps >= (short)0 && shot->steps <= (short)5) {
            if (shot->facing.all == player.facing.all && shot->y == player.points[5])
                shot->x = player.points[4];
            shot->frame = &fx_frames[(shot->steps >> 1) + FX_CHARGE_2];
            shot->steps++;
            if (shooting < 2)
                shooting = 2;
        } else {
            push_x = shot->facing.b.left ? -2 : 2;
            shot->frame = &fx_frames[(shot->timer >> 1) + FX_CHARGE_2_FLIES];
            shot->timer++;
            if (shot->timer > (short)5)
                shot->timer = 0;
        }
        for (hit = 0, i = 0; i < 10; i++) {
            shot->x += push_x;
            object_set_frame(shot, shot->frame);
            hit = object_take_shots(shot, 3);
            if (hit == (short)1) {
                shot->flags.spent = 1;
                shot->x = shot->points[4];
                shot->y = shot->points[5];
                shot->steps = 0;
                break;
            } else if (hit < 0) {
                object_spawn(shot, OBJ_CHARGE_2_MARK);
                FLAGS(shot) = 0;
                break;
            }
        }
        if (!sprite_list_2(camera_x, camera_y, shot, shot->frame))
            FLAGS(shot) = 0;
    } else if (shot->steps < (short)6) {
        if (shot->steps < (short)2 || shot->steps >= (short)4)
            shot->frame = &fx_frames[FX_CHARGE_2_HITS];
        else
            shot->frame = &fx_frames[FX_CHARGE_2_HITS + 1];
        shot->steps++;
        object_set_frame(shot, shot->frame);
        sprite_list_3(camera_x, camera_y, shot, shot->frame);
    } else
        FLAGS(shot) = 0;
}

extern int sin_deg(int a);

/* the third charge (the arms' part): all five shots. Shot 3 is the burst at the buster, 4 its
 * ring, and 0-2 the balls, which leave after 6, 8 and 12 frames and go on in a wave. */
void charge_3_update(struct object *shot)
{
    struct object *balls[3];
    struct object *burst, *ring;
    long i;
    short hit;

    push_x = 0;
    push_y = 0;
    for (i = 0; i < 3; i++)
        balls[i] = &player_shots[i];
    burst = &player_shots[3];
    ring = &player_shots[4];
    if (!burst->flags.on_screen) {
        FLAGS(burst) = 0;
        FLAGS(burst) |= F_IN_USE | F_ON_SCREEN;
        burst->type = shot->type;
        burst->timer = 0;
        burst->steps = 0;
        burst->x = player.points[4];
        burst->y = player.points[5];
        burst->facing = player.facing;
        burst->damage = 5;
        object_set_frame(burst, &fx_frames[FX_CHARGE_3_BURST]);
        sprite_list_2(camera_x, camera_y, burst, burst->frame);
        FLAGS(ring) = 0;
        FLAGS(ring) |= F_ON_SCREEN;
        ring->timer = 0;
        ring->steps = 4;
        ring->x = player.points[4];
        ring->y = player.points[5];
        ring->facing = player.facing;
        ring->damage = 5;
        FLAGS(balls[0]) = 0;
        FLAGS(balls[0]) |= F_ON_SCREEN;
        balls[0]->timer = 0;
        balls[0]->steps = 0;
        balls[0]->count = 6;
        balls[0]->x = burst->points[4];
        balls[0]->y = burst->points[5];
        balls[0]->facing = player.facing;
        balls[0]->damage = 8;
        FLAGS(balls[1]) = 0;
        FLAGS(balls[1]) |= F_ON_SCREEN;
        balls[1]->timer = 90;
        balls[1]->steps = 0;
        balls[1]->count = 8;
        balls[1]->x = burst->points[6];
        balls[1]->y = burst->points[7];
        balls[1]->facing = player.facing;
        balls[1]->damage = 8;
        FLAGS(balls[2]) = 0;
        FLAGS(balls[2]) |= F_ON_SCREEN;
        balls[2]->timer = 225;
        balls[2]->steps = 0;
        balls[2]->count = 12;
        balls[2]->x = burst->points[8];
        balls[2]->y = burst->points[9];
        balls[2]->facing = player.facing;
        balls[2]->damage = 8;
        sound_play(SND_X_SHOT_3);
    } else if (!burst->flags.spent) {
        if (burst->steps >= (short)0 && burst->steps <= (short)13) {
            burst->frame = &fx_frames[(burst->steps >> 1) + FX_CHARGE_3_BURST];
            burst->steps++;
            if (burst->facing.all == player.facing.all) {
                burst->x = player.points[4];
                burst->y = player.points[5];
                object_set_frame(burst, burst->frame);
                if (ring->flags.on_screen) {
                    ring->x = player.points[4];
                    ring->y = player.points[5];
                }
                if (balls[0]->y == burst->points[5]) {
                    if (balls[0]->count)
                        balls[0]->x = burst->points[4];
                    if (balls[1]->count)
                        balls[1]->x = burst->points[6];
                    if (balls[2]->count)
                        balls[2]->x = burst->points[8];
                }
            }
            object_take_shots(burst, 2);
            sprite_list_2(camera_x, camera_y, burst, burst->frame);
            if (shooting < 2)
                shooting = 2;
        } else
            burst->flags.spent = 1;
    }
    for (hit = 0, i = 0; i < 3; i++) {
        if (balls[i]->flags.on_screen) {
            if (!balls[i]->flags.spent) {
                if (balls[i]->count == (short)0) {
                    if ((short)(balls[i]->steps++ & 1) == (short)0) {
                        object_spawn(balls[i], OBJ_BUSTER_MARK);
                        balls[i]->x += balls[i]->facing.b.left ? -20 : 20;
                        if ((balls[i]->timer += 45) >= (short)360)
                            balls[i]->timer -= 360;
                        balls[i]->y = balls[i]->spawn_y - sin_deg(balls[i]->timer) / 16;
                    }
                    object_set_frame(balls[i], balls[i]->frame);
                    hit = object_take_shots(balls[i], 2);
                    if (hit == (short)1) {
                        balls[i]->flags.spent = 1;
                        balls[i]->x = balls[i]->points[4];
                        balls[i]->y = balls[i]->points[5];
                        balls[i]->steps = 0;
                        break;
                    } else if (hit < 0) {
                        object_spawn(shot, OBJ_CHARGE_3_MARK);
                        FLAGS(balls[i]) = F_HURT | F_ON_SCREEN;
                        break;
                    }
                    if (!sprite_list_2(camera_x, camera_y, balls[i], balls[i]->frame))
                        FLAGS(balls[i]) = F_HURT | F_ON_SCREEN;
                } else if (--balls[i]->count == (short)0) {
                    balls[i]->spawn_y = balls[i]->y + sin_deg(balls[i]->timer) / 16;
                    object_set_frame(balls[i], &fx_frames[FX_CHARGE_3_BALL]);
                    if (!sprite_list_2(camera_x, camera_y, balls[i], balls[i]->frame))
                        FLAGS(balls[i]) = F_HURT | F_ON_SCREEN;
                }
            } else if (balls[i]->steps < (short)6) {
                balls[i]->frame = &fx_frames[(balls[i]->steps >> 1) + FX_CHARGE_3_BALL_FLIES];
                balls[i]->steps++;
                object_set_frame(balls[i], balls[i]->frame);
                sprite_list_3(camera_x, camera_y, balls[i], balls[i]->frame);
            } else
                FLAGS(balls[i]) = F_HURT | F_ON_SCREEN;
        }
    }
    if (ring->flags.on_screen) {
        if (ring->steps == (short)0) {
            object_set_frame(ring, &fx_frames[FX_CHARGE_3_RING]);
            sprite_list_2(camera_x, camera_y, ring, ring->frame);
            if (ring->timer++ > (short)3)
                ring->flags.on_screen = 0;
        } else
            ring->steps--;
    }
    if (burst->flags.spent && balls[0]->flags.hurt && balls[1]->flags.hurt && balls[2]->flags.hurt) {
        FLAGS(burst) &= ~(F_SPENT | F_IN_USE | F_ON_SCREEN);
        FLAGS(ring) &= ~F_ON_SCREEN;
        FLAGS(balls[0]) &= ~(F_SPENT | F_HURT | F_ON_SCREEN);
        FLAGS(balls[1]) &= ~(F_SPENT | F_HURT | F_ON_SCREEN);
        FLAGS(balls[2]) &= ~(F_SPENT | F_HURT | F_ON_SCREEN);
    }
}
