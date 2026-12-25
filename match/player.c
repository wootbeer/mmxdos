/* X: routines that match the original byte for byte. */
#include "mmx.h"

extern int rubble_set;                  /* the stage's first rubble frame */
extern int charge_sample;               /* the sample the charging sound is on; 8 or more: none */
extern unsigned charge_time;            /* frames since the charge was full */
extern struct object sparkles[16];       /* the buster's charge sparkles, round X */
extern int weapon_bands[];               /* each weapon's colours (a palette band) */
extern unsigned sparkle_time;            /* counts the sparkles out, 2 a frame on even ones */
extern short charge_flash;               /* X flashes with the charge */
extern int charge_level;                 /* 1-3: the sparkles' colour, the shot's strength */


/* Four pieces of rubble at a block (x, y), the colours the stage's. */
void rubble_throw(int x, int y)
{
    switch (stage) {
    case STAGE_ARMORED_ARMADILLO:
        palette_set_band(0x16, 0xF, 3);
        break;
    case STAGE_STORM_EAGLE:
        palette_set_band(0x15, 0xF, 3);
        break;
    case STAGE_STING_CHAMELEON:
        palette_set_band(0x13, 0xF, 3);
        break;
    case STAGE_FLAME_MAMMOTH:
    default:
        palette_set_band(0x14, 0xF, 3);
        break;
    }
    spawner.x = (x & ~0xF) + 8;
    spawner.y = (y & ~0xF) + 8;
    spawner.facing.all = RIGHT;
    spawner.aim_x = (rand() & 0xF) - 8;
    spawner.aim_y = (rand() & 7) - 8;
    spawner.frame = &stage_frames[rubble_set];
    object_spawn(&spawner, OBJ_DEBRIS_FALLING);
    spawner.aim_x = (rand() & 0xF) - 8;
    spawner.aim_y = (rand() & 7) - 8;
    spawner.frame = &stage_frames[rubble_set + 1];
    object_spawn(&spawner, OBJ_DEBRIS_FALLING);
    spawner.aim_x = (rand() & 0xF) - 8;
    spawner.aim_y = (rand() & 7) - 8;
    spawner.frame = &stage_frames[rubble_set + 2];
    object_spawn(&spawner, OBJ_DEBRIS_FALLING);
    spawner.aim_x = (rand() & 0xF) - 8;
    spawner.aim_y = (rand() & 7) - 8;
    spawner.frame = &stage_frames[rubble_set + 3];
    object_spawn(&spawner, OBJ_DEBRIS_FALLING);
}

/* The charging sound (0x15) again each time it ends, while X charges; else the sample is let
 * go. */
void charge_sound(int sample)
{
    if (sound_effects_on && charge_sample < 8 && CHARGE(X_CHARGING)
        && (player.type == XT_PLAY || player.type == XT_FROZEN || player.type == XT_FROZEN_2
            || player.type == XT_SCRIPTED)) {
        sound_replay(sample, SND_CHARGE_HUM, charge_sound);
        return;
    }
    charge_sample = 8;
}

/* The buster's charge, from the keys held: charging starts while fire is held, and letting go
 * fires; the charging sound on while it charges. */
void buster_charge(struct keys keys, struct keys keys2)
{
    long i;

    if (keys.fire_held && CHARGE(X_CHARGED) && (weapon == BUSTER || upgrades.arms)) {
        if (!player.flags.shielded) {
            player.status.all |= X_CHARGING;
            charge_time = 0;
        }
    } else if (keys.fire_held && CHARGE(X_CHARGE)) {
        if (charge_time >= 60) {
            player.status.all &= ~X_CHARGED;
            charge_time = 0;
            for (i = 0; i < 16; i++)
                sparkles[i].flags.on_screen = 0;
            sparkle_time = 0;
        }
    } else if (!keys.fire_held && player.type != XT_SCENE) {
        palette_set_band(weapon_bands[weapon], 8, 3);
        charge_flash = 0;
        if (charge_level) {
            if (keys.right)
                player.facing.all = RIGHT;
            else if (keys.left)
                player.facing.all = LEFT;
            shooting = 9;
        }
        player.status.all &= ~X_CHARGE;
    }
    if (CHARGE(X_CHARGING)) {
        if (charge_sample >= 8)
            charge_sample = sound_play_then(SND_CHARGE, charge_sound);
    } else if (charge_sample < 8) {
        sound_stop(charge_sample);
        charge_sample = 8;
    }
}

/* X hurt: knocked back for 16 frames, then flashing; hurt_time counts down elsewhere. */
void player_hurt(void)
{
    if (player.count == (short)0) {
        player_speed_limit[0] = -3;
        player_speed_limit[1] = 3;
        player.status.all &= X_CHARGE;
        shooting = 0;
        wall_kick = 0;
        player.count = 0x40;
        object_set_frame(&player, upgrades.body ? &x_frames[XF_HURT_ARMOR] : &x_frames[XF_HURT]);
        sound_play(SND_X_HURT);
        return;
    }
    if (player.count <= (short)1) {
        player.flags.hurt = 0;
        return;
    }
    if (player.count >= (short)0x30) {
        player.speed_x = 0;
        push_x = player.facing.b.left ? 1 : -1;
    }
    if (player.count >= (short)0x3E)
        object_set_frame(&player, upgrades.body ? &x_frames[XF_HURT_ARMOR] : &x_frames[XF_HURT]);
    else if (player.count >= (short)0x30)
        object_set_frame(&player, upgrades.body
                         ? (frame_parity & 1 ? &x_frames[XF_HURT_ARMOR + 1] : &x_frames[XF_HURT_ARMOR + 2])
                         : (frame_parity & 1 ? &x_frames[XF_HURT + 1] : &x_frames[XF_HURT + 2]));
    else if (frame_parity & 1)
        sprite_single_set = 0;
}

struct frame *shooting_frame(struct frame *frame);
void player_shoot(void);

/* X on a ladder: getting on at the top or the bottom, climbing with up and down, shooting
 * from it, getting off at either end or by jumping. */
void player_climb(struct keys keys, struct keys keys2)
{
    union attr above, at;
    union attr below;
    struct frame *frame;

    above = map_attr_at(player.x, player.top - 2, 1);
    at = map_attr_at(player.x, player.y, 1);
    below = map_attr_at(player.x, player.bottom, 1);
    player_speed_limit[0] = -3;
    player_speed_limit[1] = 3;
    player.speed_y = 0;
    if (player.status.b.getting_on) {
        if (player.status.b.getting_off) {
            player.steps++;
            if (player.steps < (short)4) {
                frame = &x_frames[XF_LADDER_TOP + 1];
            } else if (player.steps < (short)8) {
                frame = &x_frames[XF_LADDER_TOP];
            } else {
                player.status.all &= ~(X_GETTING_ON | X_GETTING_OFF);
                player.steps = 0;
                push_y = player.bottom - player.y;
                frame = shooting ? &x_frames[XF_LADDER_SHOOT] : climb_frames[0];
            }
        } else if (ladder_from_above) {
            player.steps++;
            if (player.steps < (short)4) {
                frame = &x_frames[XF_LADDER_TOP];
            } else if (player.steps < (short)8) {
                frame = &x_frames[XF_LADDER_TOP + 1];
            } else {
                ladder_from_above = 0;
                player.status.all &= ~(X_LADDER | X_GETTING_ON);
                player.steps = 0;
                frame = &x_frames[XF_STAND];
                frame = shooting_frame(frame);
            }
        } else {
            player.steps++;
            if (player.steps < (short)4) {
                frame = &x_frames[XF_LADDER_ON];
            } else {
                player.status.all &= ~X_GETTING_ON;
                player.steps = 0;
                frame = shooting ? &x_frames[XF_LADDER_SHOOT] : climb_frames[0];
            }
        }
    } else if (at.b.ladder) {
        if (keys.fire) {
            if (keys.right)
                player.facing.all = RIGHT;
            else if (keys.left)
                player.facing.all = LEFT;
            player.status.all |= X_CHARGED;
            player_shoot();
            frame = &x_frames[XF_LADDER_SHOOT];
        } else if (shooting) {
            frame = &x_frames[XF_LADDER_SHOOT];
        } else if (keys.up) {
            if (!(unsigned short)((int)above.all & (A_WALL | A_CEILING)) || above.b.ladder) {
                push_y = -2;
                player.steps++;
            }
            if (player.steps > (short)0x17)
                player.steps = 0;
            if (player.steps < (short)0)
                player.steps = 0;
            frame = climb_frames[player.steps >> 2];
        } else if (keys.down) {
            if ((unsigned short)(below.b.solid & (A_WALL | A_FLOOR)) && !below.b.ladder) {
                player.status.all &= ~(X_LADDER | X_GETTING_OFF);
                player.steps = 0;
                player.timer = 0;
                frame = &x_frames[XF_LADDER_ON];
            } else {
                player.steps--;
                if (player.steps < (short)0)
                    player.steps = 0x17;
                if (player.steps > (short)0x17)
                    player.steps = 0x17;
                push_y = 2;
                frame = climb_frames[player.steps >> 2];
            }
        } else {
            if (player.steps > (short)0x17)
                player.steps = 0x17;
            if (player.steps < (short)0)
                player.steps = 0;
            frame = climb_frames[player.steps >> 2];
        }
        if (keys.jump) {
            player.status.all &= X_CHARGE;
            player.status.all |= X_AIR;
            frame = shooting ? &x_frames[XF_TOP_SHOOT] : &x_frames[XF_TOP];
        }
    } else if (below.b.ladder) {
        ladder_from_above = 1;
        player.status.all |= X_GETTING_ON;
        player.steps = 0;
        push_y = ((player.y + 0x10) & ~0xF) - player.bottom;
        frame = &x_frames[XF_LADDER_TOP];
    } else if (above.b.ladder) {
        player.status.all &= X_CHARGE;
        player.status.all |= X_AIR;
        frame = shooting ? &x_frames[XF_TOP_SHOOT] : &x_frames[XF_TOP];
    }
    object_set_frame(&player, frame);
}

extern volatile unsigned char keys_held, keys_held_kbd, keys_held_joy;
extern volatile unsigned char dash_taps;
extern int wall_kick_dy, wall_kick_dx;
extern short wall_kick;

#define BREAK_BLOCK(x, y) \
    (map_set_block(x, y, 1, map_get_block(x, y, 1) + 1), rubble_throw(x, y), sound_play(SND_THUD))

/* X in the air: the frames by his speed, sliding down a wall and the dust it raises, grabbing
 * a ladder, the jump held, and kicking off a wall (breaking blocks with the helmet). */
void player_air(unsigned keys, unsigned keys2)
{
    struct object dust;
    struct frame *frame;
    unsigned short wall_r, wall_l;
    union { short all; struct { unsigned short b0:1, b1:1, b2:14; } b; } t;

    if (keys & K_FIRE) {
        player.status.all |= X_CHARGED;
        player_shoot();
    }
    if (wall_kick) {
        if (wall_kick < (short)5)
            frame = shooting ? &x_frames[XF_KICK_SHOOT] : &x_frames[XF_KICK];
        else
            frame = shooting ? &x_frames[XF_KICK_SHOOT + 1] : &x_frames[XF_KICK + 1];
    } else if (!player.status.b.sliding) {
        if (player.speed_y < -12)
            frame = shooting ? &x_frames[XF_JUMP_SHOOT] : &x_frames[XF_JUMP];
        else if (player.speed_y < -8)
            frame = shooting ? &x_frames[XF_JUMP_SHOOT + 1] : &x_frames[XF_JUMP + 1];
        else if (player.speed_y <= 0)
            frame = shooting ? &x_frames[XF_JUMP_SHOOT + 2] : &x_frames[XF_JUMP + 2];
        else if (player.speed_y <= 2)
            frame = shooting ? &x_frames[XF_JUMP_SHOOT + 2] : &x_frames[XF_TOP];
        else
            frame = shooting ? &x_frames[XF_FALL_SHOOT] : &x_frames[XF_FALL];
    }
    if (keys & (K_RIGHT | K_LEFT)) {
        if (keys & K_RIGHT) {
            wall_r = map_attr_at(player.right + 1, player.y, 1).all;
            wall_r |= solid_at(player.right + 1, player.y);
            wall_r |= map_attr_at(player.right + 1, player.bottom - 1, 1).all;
            wall_r |= solid_at(player.right + 1, player.bottom - 1);
            wall_r &= A_WALL;
            push_x = 1;
        } else {
            wall_r = map_attr_at(player.left - 1, player.y, 1).all;
            wall_r |= solid_at(player.left - 1, player.y);
            wall_r |= map_attr_at(player.left - 1, player.bottom - 1, 1).all;
            wall_r |= solid_at(player.left - 1, player.bottom - 1);
            wall_r &= A_WALL;
            push_x = -1;
        }
        if (wall_r && player.status.b.air && !wall_kick) {
            if (!player.status.b.sliding) {
                player_speed_limit[0] = -3;
                player_speed_limit[1] = 3;
                player.status.all |= X_SLIDING;
                player.timer = 0;
                player.steps = 0;
                player.speed_y = 0;
                frame = shooting ? &x_frames[XF_SLIDE_SHOOT] : &x_frames[XF_SLIDE];
                sound_play(SND_LAND);
            } else if (player.timer < (short)4) {
                player.speed_y = 0;
                player.timer++;
                if (keys & K_RIGHT)
                    player.facing.all = LEFT;
                else
                    player.facing.all = RIGHT;
                frame = shooting ? &x_frames[XF_SLIDE_SHOOT + 1] : &x_frames[XF_SLIDE + 1];
            } else {
                if (player.speed_y > 2)
                    player.speed_y = 2;
                if (keys & K_RIGHT)
                    player.facing.all = LEFT;
                else
                    player.facing.all = RIGHT;
                frame = shooting ? &x_frames[XF_SLIDE_SHOOT + 2] : &x_frames[XF_SLIDE + 2];
                t.all = player.steps; player.steps = t.all + 1; if (t.b.b1) {
                    dust.x = (keys & K_RIGHT) ? player.right + 8 : player.left - 8;
                    dust.y = player.bottom - 8;
                    dust.aim_x = 0;
                    dust.aim_y = 0;
                    object_spawn(&dust, OBJ_SMOKE);
                }
            }
        } else {
            if (player.status.b.sliding) {
                player.status.all &= ~X_SLIDING;
                player.timer = 0;
                player.steps = 0;
                frame = shooting ? &x_frames[XF_FALL_SHOOT] : &x_frames[XF_FALL];
            }
            if (keys & K_RIGHT)
                player.facing.all = RIGHT;
            else
                player.facing.all = LEFT;
        }
    } else if (player.status.b.sliding) {
        player.status.all &= ~X_SLIDING;
        player.timer = 0;
        player.steps = 0;
        frame = shooting ? &x_frames[XF_FALL_SHOOT] : &x_frames[XF_FALL];
    }
    if ((keys & K_UP) && map_attr_at(player.x, player.y, 1).b.ladder) {
        player.status.all &= X_CHARGE;
        player.status.all |= X_LADDER | X_GETTING_ON;
        player.steps = 0;
        player.speed_x = 0;
        player.speed_y = 0;
        push_x = 0;
        push_y = 0;
        player.x = (player.x & ~0xF) + 8;
        frame = &x_frames[XF_LADDER_ON];
    }
    if (keys & K_JUMP_HELD) {
        if (!player.status.b.air) {
            player.status.all++;
        } else if (wall_kick) {
            wall_kick++;
            if (wall_kick == (short)2) {
                push_x = wall_kick_dx;
                push_y = wall_kick_dy;
            } else if (wall_kick > (short)6) {
                wall_kick = 0;
            }
        }
    } else if (wall_kick || !(AS_INT(player.status.all) & (X_AIR | X_LADDER))) {
        player.status.all &= X_CHARGE;
        player.status.all |= X_AIR;
        player.speed_y = 0;
        if (wall_kick) {
            if (wall_kick == (short)1) {
                push_x = wall_kick_dx;
                push_y = wall_kick_dy;
            }
            wall_kick = 0;
        }
    }
    if (keys & K_JUMP) {
        keys_held &= ~K_JUMP;
        keys_held_kbd &= ~K_JUMP;
        keys_held_joy &= ~K_JUMP;
        dash_taps &= DASH_KEY;
        wall_r = map_attr_at(player.right + 3, player.top, 1).all;
        wall_r |= map_attr_at(player.right + 3, player.y, 1).all;
        wall_r |= map_attr_at(player.right + 3, player.y + 8, 1).all;
        wall_r |= map_attr_at(player.right + 3, player.bottom - 1, 1).all;
        wall_r |= solid_at(player.right + 3, player.top);
        wall_r |= solid_at(player.right + 3, player.y - 6);
        wall_r |= solid_at(player.right + 3, player.y);
        wall_r |= solid_at(player.right + 3, player.y + 6);
        wall_r |= solid_at(player.right + 3, player.y + 12);
        wall_r |= solid_at(player.right + 3, player.bottom - 1);
        wall_r &= A_WALL;
        wall_l = map_attr_at(player.left - 3, player.top, 1).all;
        wall_l |= map_attr_at(player.left - 3, player.y, 1).all;
        wall_l |= map_attr_at(player.left - 3, player.y + 8, 1).all;
        wall_l |= map_attr_at(player.left - 3, player.bottom - 1, 1).all;
        wall_l |= solid_at(player.left - 3, player.top);
        wall_l |= solid_at(player.left - 3, player.y - 6);
        wall_l |= solid_at(player.left - 3, player.y);
        wall_l |= solid_at(player.left - 3, player.y + 6);
        wall_l |= solid_at(player.left - 3, player.y + 12);
        wall_l |= solid_at(player.left - 3, player.bottom - 1);
        wall_l &= 0x80;
        if (wall_r || wall_l) {
            if ((wall_r && (keys & K_LEFT) || wall_l && (keys & K_RIGHT)) && upgrades.legs) {
                player_speed_limit[0] = -7;
                player_speed_limit[1] = 7;
            } else {
                player_speed_limit[0] = -3;
                player_speed_limit[1] = 3;
            }
            player.status.all &= ~X_SLIDING;
            wall_kick = 1;
            wall_kick_dy = -13;
            if (wall_r) {
                if ((keys & K_LEFT) && upgrades.legs)
                    wall_kick_dx = -6;
                else
                    wall_kick_dx = -3;
                player.facing.all = RIGHT;
                if (upgrades.helmet) {
                    if (map_attr_at(player.right + 3, player.y, 1).b.breakable)
                        BREAK_BLOCK(player.right + 3, player.y);
                    else if (map_attr_at(player.right + 3, player.bottom - 9, 1).b.breakable)
                        BREAK_BLOCK(player.right + 3, player.bottom - 9);
                    else if (map_attr_at(player.right + 3, player.top + 8, 1).b.breakable)
                        BREAK_BLOCK(player.right + 3, player.top + 8);
                }
            } else {
                if ((keys & K_RIGHT) && upgrades.legs)
                    wall_kick_dx = 6;
                else
                    wall_kick_dx = 3;
                player.facing.all = LEFT;
                if (upgrades.helmet) {
                    if (map_attr_at(player.left - 3, player.y, 1).b.breakable)
                        BREAK_BLOCK(player.left - 3, player.y);
                    else if (map_attr_at(player.left - 3, player.bottom - 9, 1).b.breakable)
                        BREAK_BLOCK(player.left - 3, player.bottom - 9);
                    else if (map_attr_at(player.left - 3, player.top + 8, 1).b.breakable)
                        BREAK_BLOCK(player.left - 3, player.top + 8);
                }
            }
            player.steps = 0;
            player.speed_y = 0;
            object_set_frame(&player, frame = shooting ? &x_frames[XF_KICK_SHOOT] : &x_frames[XF_KICK]);
            if (wall_r)
                dust.x = player.right;
            else
                dust.x = player.left;
            dust.y = player.bottom;
            dust.facing.all = RIGHT;
            object_set_frame(&dust, &fx_frames[FX_SHOT_HITS + 1]);
            sprite_list_1(camera_x, camera_y, &dust, dust.frame);
            sound_play(SND_JUMP);
        } else if (AS_INT(player.state) & X_LIFTED) {
            dash_taps &= DASH_KEY;
            push_y = -11;
            player.speed_y = 0;
            player.steps = 0;
            player.status.all &= X_CHARGE;
            player.status.all |= 1;
            frame = shooting ? &x_frames[XF_JUMP_SHOOT] : &x_frames[XF_JUMP];
            sound_play(SND_JUMP);
        }
    }
    object_set_frame(&player, frame);
}

/* X's frame while a big shot's pose lasts */
void player_shot_pose(void)
{
    struct frame *frame;

    if (shooting > 30)
        frame = &x_frames[XF_POSE];
    else if (shooting > 27)
        frame = &x_frames[XF_POSE + 1];
    else
        frame = &x_frames[XF_POSE + 2];
    if (shooting <= 10)
        shooting = 0;
    object_set_frame(&player, frame);
}

extern volatile unsigned special_count;          /* counts towards the special shot's pose */
extern unsigned keys2_held;
extern struct object dash_fx;           /* the dash's burst behind X */
extern int stage;

/* the low byte of a key parameter cleared */
#define KEYS_CLEAR(k) (*(unsigned char *)&(k) = 0)
#define FRAME2(s, n) (shooting ? &x_frames[s] : &x_frames[n])

/* X on the ground: the special shot, jumping, walking (against a wall he stands), dashing with
 * its burst and dust, skidding to a stop, landing, standing (blinking; panting when his energy
 * is low, his breath showing in stage 2), and getting on a ladder at the top or the bottom. */
void player_ground(unsigned keys, unsigned keys2)
{
    struct object dust;
    struct frame *frame;
    unsigned short wall;
    short n;

    if (((keys & K_FIRE) && special_count >= 24 || (keys2_held & K2_HADOUKEN))
        && !(AS_INT(player.status.all) & (X_LANDING | X_DASH_ENDS))) {
        keys2_held &= ~K2_HADOUKEN;
        keys_held &= ~K_FIRE;
        keys_held_kbd &= ~K_FIRE;
        keys_held_joy &= ~K_FIRE;
        keys_held &= ~K_JUMP;
        keys_held_kbd &= ~K_JUMP;
        keys_held_joy &= ~K_JUMP;
        KEYS_CLEAR(keys);
        KEYS_CLEAR(keys2);
        special_count = 0;
        shooting = 33;
        frame = &x_frames[XF_POSE];
    } else if (keys & K_FIRE) {
        player.status.all |= X_CHARGED;
        player_shoot();
    }
    if (keys & K_JUMP) {
        keys_held &= ~K_JUMP;
        keys_held_kbd &= ~K_JUMP;
        keys_held_joy &= ~K_JUMP;
        dash_taps &= DASH_KEY;
        if (player.facing.b.left && player_speed_limit[0] < -7)
            push_x = player_speed_limit[0];
        else if (!player.facing.b.left && player_speed_limit[1] > 7)
            push_x = player_speed_limit[1];
        push_y = -11;
        player.speed_y = 0;
        player.steps = 0;
        player.status.all &= X_CHARGE;
        player.status.all |= 1;
        frame = FRAME2(XF_RUN_SHOOT, XF_RUN);
        sound_play(SND_JUMP);
    } else if ((keys & (K_RIGHT | K_LEFT)) && !(AS_INT(player.status.all) & X_DASHING)
               && !(upgrades.legs && (keys2 & (DASH_RIGHT | DASH_LEFT)))) {
        player_speed_limit[0] = -3;
        player_speed_limit[1] = 3;
        player.status.all &= X_CHARGE;
        if (keys & K_RIGHT) {
            push_x = 1;
            player.facing.all = RIGHT;
            wall = map_attr_at(player.right + 1, player.y, 1).all & A_WALL;
        } else {
            push_x = -1;
            player.facing.all = LEFT;
            wall = map_attr_at(player.left - 1, player.y, 1).all & A_WALL;
        }
        if (wall) {
            player.steps = 0;
            player.status.all |= X_STANDING;
            frame = shooting_frame(&x_frames[XF_STAND]);
        } else if (player.steps++ < (short)4)
            frame = shooting_frame(&x_frames[XF_STEP]);
        else {
            if (++player.timer > (short)19)
                player.timer = 0;
            if (player.timer < (short)0)
                player.timer = 0;
            n = player.timer >> 1;
            if (map_attr_at(player.x, player.bottom - 4, 1).b.slope)
                n >>= 1;
            frame = shooting ? &x_frames[n + XF_RUN_SHOOT] : &x_frames[n + XF_RUN];
            player.steps = 4;
        }
    } else if ((keys2 & (DASH_RIGHT | DASH_LEFT)) && upgrades.legs
               || (AS_INT(player.status.all) & X_DASHING)) {
        player.status.all &= X_CHARGE | X_DASHING;
        if (!(AS_INT(player.status.all) & X_DASHING)) {
            player_speed_limit[0] = -7;
            player_speed_limit[1] = 7;
            player.status.all |= X_DASHING;
            player.steps = 0;
            player.timer = 0;
            frame = FRAME2(XF_DASH_SHOOT, XF_DASH);
            dash_fx.y = player.y;
            dash_fx.x = player.x;
            dash_fx.facing.all = player.facing.all;
            object_set_frame(&dash_fx, &x_frames[XF_DASH_BURST]);
            sprite_list_1(camera_x, camera_y, &dash_fx, dash_fx.frame);
            sound_play(SND_DASH);
        } else if ((keys2 & (DASH_RIGHT | DASH_LEFT)) && player.steps < (short)20) {
            if (!player.facing.b.left && (keys2 & DASH_RIGHT) || player.facing.b.left
                && (keys2 & DASH_LEFT)) {
                if (player.steps < (short)4)
                    frame = FRAME2(XF_DASH_SHOOT, XF_DASH);
                else
                    frame = FRAME2(XF_DASH_SHOOT + 1, XF_DASH + 1);
                if (player.facing.b.left)
                    push_x = -10;
                else
                    push_x = 10;
                if (player.steps < (short)15) {
                    object_set_frame(&dash_fx, &x_frames[(player.steps >> 2) + XF_DASH_BURST]);
                    sprite_list_1(camera_x, camera_y, &dash_fx, dash_fx.frame);
                }
                if (AS_INT(player.steps) & 1) {
                    dust.x = player.left;
                    dust.y = player.bottom;
                    dust.aim_x = 0;
                    dust.aim_y = -1;
                    object_spawn(&dust, OBJ_SMOKE);
                }
                player.steps++;
            } else {
                dash_taps &= DASH_KEY;
                player.status.all &= ~(X_DASHING | X_DASH_ENDS);
                player.status.all |= X_DASH_ENDS;
                player.steps = 0;
                frame = FRAME2(XF_DASH_SHOOT + 1, XF_DASH + 1);
            }
        } else {
            dash_taps &= DASH_KEY;
            player.status.all &= ~(X_DASHING | X_DASH_ENDS);
            player.status.all |= X_DASH_ENDS;
            player.steps = 0;
            frame = FRAME2(XF_DASH_SHOOT + 1, XF_DASH + 1);
        }
    } else if (AS_INT(player.status.all) & X_DASH_ENDS) {
        frame = FRAME2(XF_DASH_SHOOT, XF_DASH);
        if (player.steps++ < (short)4) {
            player_speed_limit[0] = -3;
            player_speed_limit[1] = 3;
            player.status.all &= ~X_DASH_ENDS;
            player.steps = 0;
        }
    } else if (AS_INT(player.status.all) & X_LANDING) {
        player_speed_limit[0] = -3;
        player_speed_limit[1] = 3;
        player.speed_x = 0;
        if (++player.steps <= (short)3)
            frame = FRAME2(XF_LAND_SHOOT, XF_LAND);
        else if (player.steps <= (short)6)
            frame = FRAME2(XF_LAND_SHOOT + 1, XF_LAND + 1);
        else {
            player.status.all &= ~X_LANDING;
            frame = FRAME2(XF_STAND_SHOOT, XF_STAND);
            player.steps = 0;
        }
    } else if (!(AS_INT(player.status.all) & X_STANDING)) {
        player_speed_limit[0] = -3;
        player_speed_limit[1] = 3;
        player.status.all |= X_STANDING;
        player.timer = 0;
        player.steps = 0;
        frame = shooting_frame(&x_frames[XF_STAND]);
    }
    if (AS_INT(player.status.all) & X_STANDING) {
        if (shooting)
            frame = shooting_frame(&x_frames[XF_STAND]);
        else if (player.hits > (short)4) {
            if (++player.timer > (short)103)
                player.timer = 0;
            if (player.timer >= (short)60 && player.timer <= (short)63)
                frame = &x_frames[XF_EYES_HALF];
            else if (player.timer >= (short)64 && player.timer <= (short)67)
                frame = &x_frames[XF_EYES_SHUT];
            else if (player.timer >= (short)68 && player.timer <= (short)71)
                frame = &x_frames[XF_EYES_HALF];
            else if (player.timer >= (short)90 && player.timer <= (short)91)
                frame = &x_frames[XF_EYES_HALF];
            else if (player.timer >= (short)92 && player.timer <= (short)93)
                frame = &x_frames[XF_EYES_SHUT];
            else if (player.timer >= (short)94 && player.timer <= (short)95)
                frame = &x_frames[XF_EYES_HALF];
            else if (player.timer >= (short)98 && player.timer <= (short)99)
                frame = &x_frames[XF_EYES_HALF];
            else if (player.timer >= (short)100 && player.timer <= (short)101)
                frame = &x_frames[XF_EYES_SHUT];
            else if (player.timer >= (short)102 && player.timer <= (short)103)
                frame = &x_frames[XF_EYES_HALF];
            else
                frame = &x_frames[XF_STAND];
        } else {
            if (++player.timer > (short)95)
                player.timer = 0;
            if (player.timer >= (short)8 && player.timer <= (short)15)
                frame = &x_frames[XF_PANT_2];
            else if (player.timer >= (short)24 && player.timer <= (short)31)
                frame = &x_frames[XF_PANT_1];
            else if (player.timer >= (short)40 && player.timer <= (short)47)
                frame = &x_frames[XF_PANT_2];
            else if (player.timer >= (short)56 && player.timer <= (short)63)
                frame = &x_frames[XF_PANT_1];
            else if (player.timer >= (short)72 && player.timer <= (short)79)
                frame = &x_frames[XF_PANT_2];
            else if (player.timer >= (short)81 && player.timer <= (short)82)
                frame = &x_frames[XF_EYES_HALF];
            else if (player.timer >= (short)83 && player.timer <= (short)84)
                frame = &x_frames[XF_EYES_SHUT];
            else if (player.timer >= (short)85 && player.timer <= (short)86)
                frame = &x_frames[XF_EYES_HALF];
            else if (player.timer >= (short)88 && player.timer <= (short)95)
                frame = &x_frames[XF_PANT_1];
            else
                frame = &x_frames[XF_STAND];
            if (stage == STAGE_CHILL_PENGUIN
                && (player.timer == (short)25 || player.timer == (short)57 || player.timer == (short)89)) {
                dust.x = player.points[4];
                dust.y = player.points[5];
                dust.aim_x = 0;
                dust.aim_y = -1;
                object_spawn(&dust, OBJ_TORPEDO_TRAIL);
            }
        }
        player.status.all &= X_CHARGE | X_STANDING;
        player.steps = 0;
    }
    if (keys & K_UP) {
        if (map_attr_at(player.x, player.y, 1).b.ladder) {
            player.status.all &= X_CHARGE;
            player.status.all |= X_LADDER | X_GETTING_ON;
            player.speed_y = 0;
            player.speed_x = 0;
            player.steps = 0;
            player.x = (player.x & ~0xF) + 8;
            push_x = 0;
            push_y = 0;
            frame = &x_frames[XF_LADDER_ON];
        }
    } else if (keys & K_DOWN) {
        if (map_attr_at(player.x, player.bottom, 1).b.ladder) {
            player.status.all &= X_CHARGE;
            player.status.all |= X_CLIMBING;
            player.speed_y = 0;
            player.speed_x = 0;
            player.steps = 0;
            player.x = (player.x & ~0xF) + 8;
            push_x = 0;
            push_y = 0;
            frame = &x_frames[XF_LADDER_TOP + 1];
        }
    }
    object_set_frame(&player, frame);
}
