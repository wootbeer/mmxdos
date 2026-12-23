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
    case 3:
        palette_set_band(0x16, 0xF, 3);
        break;
    case 5:
        palette_set_band(0x15, 0xF, 3);
        break;
    case 8:
        palette_set_band(0x13, 0xF, 3);
        break;
    case 4:
    default:
        palette_set_band(0x14, 0xF, 3);
        break;
    }
    spawner.x = (x & ~0xF) + 8;
    spawner.y = (y & ~0xF) + 8;
    spawner.facing.all = 0;
    spawner.aim_x = (rand() & 0xF) - 8;
    spawner.aim_y = (rand() & 7) - 8;
    spawner.frame = &stage_frames[rubble_set];
    object_spawn(&spawner, 0x28);
    spawner.aim_x = (rand() & 0xF) - 8;
    spawner.aim_y = (rand() & 7) - 8;
    spawner.frame = &stage_frames[rubble_set + 1];
    object_spawn(&spawner, 0x28);
    spawner.aim_x = (rand() & 0xF) - 8;
    spawner.aim_y = (rand() & 7) - 8;
    spawner.frame = &stage_frames[rubble_set + 2];
    object_spawn(&spawner, 0x28);
    spawner.aim_x = (rand() & 0xF) - 8;
    spawner.aim_y = (rand() & 7) - 8;
    spawner.frame = &stage_frames[rubble_set + 3];
    object_spawn(&spawner, 0x28);
}

/* The charging sound (0x15) again each time it ends, while X charges; else the sample is let
 * go. */
void charge_sound(int sample)
{
    if (sound_effects_on && charge_sample < 8 && CHARGE(0x40)
        && (player.type == 3 || player.type == 0x10 || player.type == 0x11
            || player.type == 0x14)) {
        sound_replay(sample, 0x15, charge_sound);
        return;
    }
    charge_sample = 8;
}

/* The buster's charge, from the keys held: charging starts while fire is held, and letting go
 * fires; the charging sound on while it charges. */
void buster_charge(struct keys keys, struct keys keys2)
{
    long i;

    if (keys.fire && CHARGE(0x80) && (weapon == 0 || upgrades.arms)) {
        if (!player.flags.f8) {
            player.status.all |= 0x40;
            charge_time = 0;
        }
    } else if (keys.fire && CHARGE(0xC0)) {
        if (charge_time >= 60) {
            player.status.all &= ~0x80;
            charge_time = 0;
            for (i = 0; i < 16; i++)
                sparkles[i].flags.on_screen = 0;
            sparkle_time = 0;
        }
    } else if (!keys.fire && player.type != 0x12) {
        palette_set_band(weapon_bands[weapon], 8, 3);
        charge_flash = 0;
        if (charge_level) {
            if (keys.right)
                player.facing.all = 0;
            else if (keys.left)
                player.facing.all = 0x80;
            shooting = 9;
        }
        player.status.all &= ~0xC0;
    }
    if (CHARGE(0x40)) {
        if (charge_sample >= 8)
            charge_sample = sound_play_then(0x14, charge_sound);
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
        player.status.all &= 0xC0;
        shooting = 0;
        word_2B037C = 0;
        player.count = 0x40;
        object_set_frame(&player, upgrades.body ? &x_frames[69 + 0] : &x_frames[69 + 3]);
        sound_play(0x19);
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
        object_set_frame(&player, upgrades.body ? &x_frames[69 + 0] : &x_frames[69 + 3]);
    else if (player.count >= (short)0x30)
        object_set_frame(&player, upgrades.body ? (frame_parity & 1 ? &x_frames[69 + 1] : &x_frames[69 + 2])
                                                : (frame_parity & 1 ? &x_frames[69 + 4] : &x_frames[69 + 5]));
    else if (frame_parity & 1)
        sprite_single_set = 0;
}

struct frame *shooting_frame(struct frame *frame);
void player_shoot(void);

/* X on a ladder: getting on at the top or the bottom, climbing with up and down, shooting
 * from it, getting off at either end or by jumping.
 * NOT YET MATCHING, though the size is right. What differs: the attributes above and at X are
 * stored after the call's `add esp` (the original stores them before, which a union-valued
 * assignment does, but then the two-bit test 0x82 is no longer one byte test), their two stack
 * slots are swapped, the attribute below is copied to ebx, and the climbing-down branch's frame
 * lookup is merged with the others here (the original's stands alone, as sar/shl/[ebx+table]). */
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
                frame = &x_frames[58];
            } else if (player.steps < (short)8) {
                frame = &x_frames[57];
            } else {
                player.status.all &= ~0xC00;
                player.steps = 0;
                push_y = player.bottom - player.y;
                frame = shooting ? &x_frames[59] : climb_frames[0];
            }
        } else if (word_2B0380) {
            player.steps++;
            if (player.steps < (short)4) {
                frame = &x_frames[57];
            } else if (player.steps < (short)8) {
                frame = &x_frames[58];
            } else {
                word_2B0380 = 0;
                player.status.all &= ~0x600;
                player.steps = 0;
                frame = &x_frames[0];
                frame = shooting_frame(frame);
            }
        } else {
            player.steps++;
            if (player.steps < (short)4) {
                frame = &x_frames[52];
            } else {
                player.status.all &= ~0x400;
                player.steps = 0;
                frame = shooting ? &x_frames[59] : climb_frames[0];
            }
        }
    } else if (AS_INT(at) & 0x100) {
        if (keys.k7) {
            if (keys.right)
                player.facing.all = 0;
            else if (keys.left)
                player.facing.all = 0x80;
            player.status.all |= 0x80;
            player_shoot();
            frame = &x_frames[59];
        } else if (shooting) {
            frame = &x_frames[59];
        } else if (keys.up) {
            if (!(AS_INT(above) & 0x82) || (AS_INT(above) & 0x100)) {
                push_y = -2;
                player.steps++;
            }
            if (player.steps > (short)0x17)
                player.steps = 0;
            if (player.steps < (short)0)
                player.steps = 0;
            frame = climb_frames[player.steps >> 2];
        } else if (keys.down) {
            if (((int)below.all & 0x81) && !below.b.ladder) {
                player.status.all &= ~0xA00;
                player.steps = 0;
                player.timer = 0;
                frame = &x_frames[52];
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
            player.status.all &= 0xC0;
            player.status.all |= 0x10;
            frame = shooting ? &x_frames[38] : &x_frames[31];
        }
    } else if (below.b.ladder) {
        word_2B0380 = 1;
        player.status.all |= 0x400;
        player.steps = 0;
        push_y = ((player.y + 0x10) & ~0xF) - player.bottom;
        frame = &x_frames[57];
    } else if (AS_INT(above) & 0x100) {
        player.status.all &= 0xC0;
        player.status.all |= 0x10;
        frame = shooting ? &x_frames[38] : &x_frames[31];
    }
    object_set_frame(&player, frame);
}

extern volatile unsigned char last_key, byte_09291F, byte_092920;
extern unsigned char byte_2AFFE6;
extern int dword_2B0374, dword_2B0378;
extern short word_2B037C;

#define BREAK_BLOCK(x, y) \
    (map_set_block(x, y, 1, map_get_block(x, y, 1) + 1), rubble_throw(x, y), sound_play(0x28))

/* X in the air: the frames by his speed, sliding down a wall and the dust it raises, grabbing
 * a ladder, the jump held, and kicking off a wall (breaking blocks with the helmet).
 * NOT YET MATCHING by four instructions: in the second and third block tests the original
 * keeps right + 3 in edx, this in edi (the register allocator's choice; the order the locals are
 * declared in moves it, and this order is the closest found). */
void player_air(unsigned keys, unsigned keys2)
{
    struct object dust;
    struct frame *frame;
    unsigned short wall_r, wall_l;
    union { short all; struct { unsigned short b0:1, b1:1, b2:14; } b; } t;

    if (keys & 0x80) {
        player.status.all |= 0x80;
        player_shoot();
    }
    if (word_2B037C) {
        if (word_2B037C < (short)5)
            frame = shooting ? &x_frames[50] : &x_frames[48];
        else
            frame = shooting ? &x_frames[51] : &x_frames[49];
    } else if (!player.status.b.sliding) {
        if (player.speed_y < -12)
            frame = shooting ? &x_frames[35] : &x_frames[28];
        else if (player.speed_y < -8)
            frame = shooting ? &x_frames[36] : &x_frames[29];
        else if (player.speed_y <= 0)
            frame = shooting ? &x_frames[37] : &x_frames[30];
        else if (player.speed_y <= 2)
            frame = shooting ? &x_frames[37] : &x_frames[31];
        else
            frame = shooting ? &x_frames[39] : &x_frames[32];
    }
    if (keys & 3) {
        if (keys & 1) {
            wall_r = map_attr_at(player.right + 1, player.y, 1).all;
            wall_r |= solid_at(player.right + 1, player.y);
            wall_r |= map_attr_at(player.right + 1, player.bottom - 1, 1).all;
            wall_r |= solid_at(player.right + 1, player.bottom - 1);
            wall_r &= 0x80;
            push_x = 1;
        } else {
            wall_r = map_attr_at(player.left - 1, player.y, 1).all;
            wall_r |= solid_at(player.left - 1, player.y);
            wall_r |= map_attr_at(player.left - 1, player.bottom - 1, 1).all;
            wall_r |= solid_at(player.left - 1, player.bottom - 1);
            wall_r &= 0x80;
            push_x = -1;
        }
        if (wall_r && player.status.b.air && !word_2B037C) {
            if (!player.status.b.sliding) {
                player_speed_limit[0] = -3;
                player_speed_limit[1] = 3;
                player.status.all |= 0x100;
                player.timer = 0;
                player.steps = 0;
                player.speed_y = 0;
                frame = shooting ? &x_frames[45] : &x_frames[42];
                sound_play(0x17);
            } else if (player.timer < (short)4) {
                player.speed_y = 0;
                player.timer++;
                if (keys & 1)
                    player.facing.all = 0x80;
                else
                    player.facing.all = 0;
                frame = shooting ? &x_frames[46] : &x_frames[43];
            } else {
                if (player.speed_y > 2)
                    player.speed_y = 2;
                if (keys & 1)
                    player.facing.all = 0x80;
                else
                    player.facing.all = 0;
                frame = shooting ? &x_frames[47] : &x_frames[44];
                t.all = player.steps; player.steps = t.all + 1; if (t.b.b1) {
                    dust.x = (keys & 1) ? player.right + 8 : player.left - 8;
                    dust.y = player.bottom - 8;
                    dust.aim_x = 0;
                    dust.aim_y = 0;
                    object_spawn(&dust, 4);
                }
            }
        } else {
            if (player.status.b.sliding) {
                player.status.all &= ~0x100;
                player.timer = 0;
                player.steps = 0;
                frame = shooting ? &x_frames[39] : &x_frames[32];
            }
            if (keys & 1)
                player.facing.all = 0;
            else
                player.facing.all = 0x80;
        }
    } else if (player.status.b.sliding) {
        player.status.all &= ~0x100;
        player.timer = 0;
        player.steps = 0;
        frame = shooting ? &x_frames[39] : &x_frames[32];
    }
    if ((keys & 8) && map_attr_at(player.x, player.y, 1).b.ladder) {
        player.status.all &= 0xC0;
        player.status.all |= 0x600;
        player.steps = 0;
        player.speed_x = 0;
        player.speed_y = 0;
        push_x = 0;
        push_y = 0;
        player.x = (player.x & ~0xF) + 8;
        frame = &x_frames[52];
    }
    if (keys & 0x10) {
        if (!player.status.b.air) {
            player.status.all++;
        } else if (word_2B037C) {
            word_2B037C++;
            if (word_2B037C == (short)2) {
                push_x = dword_2B0378;
                push_y = dword_2B0374;
            } else if (word_2B037C > (short)6) {
                word_2B037C = 0;
            }
        }
    } else if (word_2B037C || !(AS_INT(player.status.all) & 0x210)) {
        player.status.all &= 0xC0;
        player.status.all |= 0x10;
        player.speed_y = 0;
        if (word_2B037C) {
            if (word_2B037C == (short)1) {
                push_x = dword_2B0378;
                push_y = dword_2B0374;
            }
            word_2B037C = 0;
        }
    }
    if (keys & 0x40) {
        last_key &= ~0x40;
        byte_09291F &= ~0x40;
        byte_092920 &= ~0x40;
        byte_2AFFE6 &= 0xC0;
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
        wall_r &= 0x80;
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
            if ((wall_r && (keys & 2) || wall_l && (keys & 1)) && upgrades.legs) {
                player_speed_limit[0] = -7;
                player_speed_limit[1] = 7;
            } else {
                player_speed_limit[0] = -3;
                player_speed_limit[1] = 3;
            }
            player.status.all &= ~0x100;
            word_2B037C = 1;
            dword_2B0374 = -13;
            if (wall_r) {
                if ((keys & 2) && upgrades.legs)
                    dword_2B0378 = -6;
                else
                    dword_2B0378 = -3;
                player.facing.all = 0;
                if (upgrades.helmet) {
                    if (map_attr_at(player.right + 3, player.y, 1).b.breakable)
                        BREAK_BLOCK(player.right + 3, player.y);
                    else if (map_attr_at(player.right + 3, player.bottom - 9, 1).b.breakable)
                        BREAK_BLOCK(player.right + 3, player.bottom - 9);
                    else if (map_attr_at(player.right + 3, player.top + 8, 1).b.breakable)
                        BREAK_BLOCK(player.right + 3, player.top + 8);
                }
            } else {
                if ((keys & 1) && upgrades.legs)
                    dword_2B0378 = 6;
                else
                    dword_2B0378 = 3;
                player.facing.all = 0x80;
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
            object_set_frame(&player, frame = shooting ? &x_frames[50] : &x_frames[48]);
            dust.x = wall_r ? player.right : player.left;
            dust.y = player.bottom;
            dust.facing.all = 0;
            object_set_frame(&dust, &fx_frames[7]);
            sprite_list_1(camera_x, camera_y, &dust, dust.frame);
            sound_play(0x16);
        } else if (AS_INT(player.state) & 0x40) {
            byte_2AFFE6 &= 0xC0;
            push_y = -11;
            player.speed_y = 0;
            player.steps = 0;
            player.status.all &= 0xC0;
            player.status.all |= 1;
            frame = shooting ? &x_frames[35] : &x_frames[28];
            sound_play(0x16);
        }
    }
    object_set_frame(&player, frame);
}

/* X's frame while a big shot's pose lasts */
void player_shot_pose(void)
{
    struct frame *frame;

    if (shooting > 30)
        frame = &x_frames[140];
    else if (shooting > 27)
        frame = &x_frames[141];
    else
        frame = &x_frames[142];
    if (shooting <= 10)
        shooting = 0;
    object_set_frame(&player, frame);
}

extern unsigned special_count;          /* counts towards the special shot's pose */
extern unsigned byte_09291D;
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

    if (((keys & 0x80) && special_count >= 24 || (byte_09291D & 8))
        && !(AS_INT(player.status.all) & 0x6000)) {
        byte_09291D &= ~8;
        last_key &= ~0x80;
        byte_09291F &= ~0x80;
        byte_092920 &= ~0x80;
        last_key &= ~0x40;
        byte_09291F &= ~0x40;
        byte_092920 &= ~0x40;
        KEYS_CLEAR(keys);
        KEYS_CLEAR(keys2);
        special_count = 0;
        shooting = 33;
        frame = &x_frames[140];
    } else if (keys & 0x80) {
        player.status.all |= 0x80;
        player_shoot();
    }
    if (keys & 0x40) {
        last_key &= ~0x40;
        byte_09291F &= ~0x40;
        byte_092920 &= ~0x40;
        byte_2AFFE6 &= 0xC0;
        if (player.facing.b.left && player_speed_limit[0] < -7)
            push_x = player_speed_limit[0];
        else if (!player.facing.b.left && player_speed_limit[1] > 7)
            push_x = player_speed_limit[1];
        push_y = -11;
        player.speed_y = 0;
        player.steps = 0;
        player.status.all &= 0xC0;
        player.status.all |= 1;
        frame = FRAME2(18, 8);
        sound_play(0x16);
    } else if ((keys & 3) && !(AS_INT(player.status.all) & 0x20) && !(upgrades.legs && (keys2 & 0x30))) {
        player_speed_limit[0] = -3;
        player_speed_limit[1] = 3;
        player.status.all &= 0xC0;
        if (keys & 1) {
            push_x = 1;
            player.facing.all = 0;
            wall = map_attr_at(player.right + 1, player.y, 1).all & 0x80;
        } else {
            push_x = -1;
            player.facing.all = 0x80;
            wall = map_attr_at(player.left - 1, player.y, 1).all & 0x80;
        }
        if (wall) {
            player.steps = 0;
            player.status.all |= 0x1000;
            frame = shooting_frame(&x_frames[0]);
        } else if (player.steps++ < (short)4)
            frame = shooting_frame(&x_frames[3]);
        else {
            if (++player.timer > (short)19)
                player.timer = 0;
            if (player.timer < (short)0)
                player.timer = 0;
            n = player.timer >> 1;
            if (map_attr_at(player.x, player.bottom - 4, 1).b.slope)
                n >>= 1;
            frame = shooting ? &x_frames[n + 18] : &x_frames[n + 8];
            player.steps = 4;
        }
    } else if ((keys2 & 0x30) && upgrades.legs || (AS_INT(player.status.all) & 0x20)) {
        player.status.all &= 0xE0;
        if (!(AS_INT(player.status.all) & 0x20)) {
            player_speed_limit[0] = -7;
            player_speed_limit[1] = 7;
            player.status.all |= 0x20;
            player.steps = 0;
            player.timer = 0;
            frame = FRAME2(62, 60);
            dash_fx.y = player.y;
            dash_fx.x = player.x;
            dash_fx.facing.all = player.facing.all;
            object_set_frame(&dash_fx, &x_frames[104]);
            sprite_list_1(camera_x, camera_y, &dash_fx, dash_fx.frame);
            sound_play(0x18);
        } else if ((keys2 & 0x30) && player.steps < (short)20) {
            if (!player.facing.b.left && (keys2 & 0x10) || player.facing.b.left && (keys2 & 0x20)) {
                if (player.steps < (short)4)
                    frame = FRAME2(62, 60);
                else
                    frame = FRAME2(63, 61);
                if (player.facing.b.left)
                    push_x = -10;
                else
                    push_x = 10;
                if (player.steps < (short)15) {
                    object_set_frame(&dash_fx, &x_frames[(player.steps >> 2) + 104]);
                    sprite_list_1(camera_x, camera_y, &dash_fx, dash_fx.frame);
                }
                if (AS_INT(player.steps) & 1) {
                    dust.x = player.left;
                    dust.y = player.bottom;
                    dust.aim_x = 0;
                    dust.aim_y = -1;
                    object_spawn(&dust, 4);
                }
                player.steps++;
            } else {
                byte_2AFFE6 &= 0xC0;
                player.status.all &= ~0x4020;
                player.status.all |= 0x4000;
                player.steps = 0;
                frame = FRAME2(63, 61);
            }
        } else {
            byte_2AFFE6 &= 0xC0;
            player.status.all &= ~0x4020;
            player.status.all |= 0x4000;
            player.steps = 0;
            frame = FRAME2(63, 61);
        }
    } else if (AS_INT(player.status.all) & 0x4000) {
        frame = FRAME2(62, 60);
        if (player.steps++ < (short)4) {
            player_speed_limit[0] = -3;
            player_speed_limit[1] = 3;
            player.status.all &= ~0x4000;
            player.steps = 0;
        }
    } else if (AS_INT(player.status.all) & 0x2000) {
        player_speed_limit[0] = -3;
        player_speed_limit[1] = 3;
        player.speed_x = 0;
        if (++player.steps <= (short)3)
            frame = FRAME2(40, 33);
        else if (player.steps <= (short)6)
            frame = FRAME2(41, 34);
        else {
            player.status.all &= ~0x2000;
            frame = FRAME2(6, 0);
            player.steps = 0;
        }
    } else if (!(AS_INT(player.status.all) & 0x1000)) {
        player_speed_limit[0] = -3;
        player_speed_limit[1] = 3;
        player.status.all |= 0x1000;
        player.timer = 0;
        player.steps = 0;
        frame = shooting_frame(&x_frames[0]);
    }
    if (AS_INT(player.status.all) & 0x1000) {
        if (shooting)
            frame = shooting_frame(&x_frames[0]);
        else if (player.hits > (short)4) {
            if (++player.timer > (short)103)
                player.timer = 0;
            if (player.timer >= (short)60 && player.timer <= (short)63)
                frame = &x_frames[1];
            else if (player.timer >= (short)64 && player.timer <= (short)67)
                frame = &x_frames[2];
            else if (player.timer >= (short)68 && player.timer <= (short)71)
                frame = &x_frames[1];
            else if (player.timer >= (short)90 && player.timer <= (short)91)
                frame = &x_frames[1];
            else if (player.timer >= (short)92 && player.timer <= (short)93)
                frame = &x_frames[2];
            else if (player.timer >= (short)94 && player.timer <= (short)95)
                frame = &x_frames[1];
            else if (player.timer >= (short)98 && player.timer <= (short)99)
                frame = &x_frames[1];
            else if (player.timer >= (short)100 && player.timer <= (short)101)
                frame = &x_frames[2];
            else if (player.timer >= (short)102 && player.timer <= (short)103)
                frame = &x_frames[1];
            else
                frame = &x_frames[0];
        } else {
            if (++player.timer > (short)95)
                player.timer = 0;
            if (player.timer >= (short)8 && player.timer <= (short)15)
                frame = &x_frames[5];
            else if (player.timer >= (short)24 && player.timer <= (short)31)
                frame = &x_frames[4];
            else if (player.timer >= (short)40 && player.timer <= (short)47)
                frame = &x_frames[5];
            else if (player.timer >= (short)56 && player.timer <= (short)63)
                frame = &x_frames[4];
            else if (player.timer >= (short)72 && player.timer <= (short)79)
                frame = &x_frames[5];
            else if (player.timer >= (short)81 && player.timer <= (short)82)
                frame = &x_frames[1];
            else if (player.timer >= (short)83 && player.timer <= (short)84)
                frame = &x_frames[2];
            else if (player.timer >= (short)85 && player.timer <= (short)86)
                frame = &x_frames[1];
            else if (player.timer >= (short)88 && player.timer <= (short)95)
                frame = &x_frames[4];
            else
                frame = &x_frames[0];
            if (stage == 2 && (player.timer == (short)25 || player.timer == (short)57 || player.timer == (short)89)) {
                dust.x = player.boxes[4];
                dust.y = player.boxes[5];
                dust.aim_x = 0;
                dust.aim_y = -1;
                object_spawn(&dust, 0x2E);
            }
        }
        player.status.all &= 0x10C0;
        player.steps = 0;
    }
    if (keys & 8) {
        if (map_attr_at(player.x, player.y, 1).b.ladder) {
            player.status.all &= 0xC0;
            player.status.all |= 0x600;
            player.speed_y = 0;
            player.speed_x = 0;
            player.steps = 0;
            player.x = (player.x & ~0xF) + 8;
            push_x = 0;
            push_y = 0;
            frame = &x_frames[52];
        }
    } else if (keys & 4) {
        if (map_attr_at(player.x, player.bottom, 1).b.ladder) {
            player.status.all &= 0xC0;
            player.status.all |= 0xE00;
            player.speed_y = 0;
            player.speed_x = 0;
            player.steps = 0;
            player.x = (player.x & ~0xF) + 8;
            push_x = 0;
            push_y = 0;
            frame = &x_frames[58];
        }
    }
    object_set_frame(&player, frame);
}
