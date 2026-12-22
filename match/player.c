/* X: routines that match the original byte for byte. */
#include "mmx.h"

extern int rubble_set;                  /* the stage's first rubble frame */
extern int charge_sample;               /* the sample the charging sound is on; 8 or more: none */
extern unsigned charge_time;            /* frames since the charge was full */
extern struct object data_28FB28[16];
extern int data_082AF2[];               /* each weapon's colours (a palette band) */
extern int dword_29F228;
extern short word_2B037E;
extern int dword_29F1BC;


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
void buster_charge(struct keys keys)
{
    int i;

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
                data_28FB28[i].flags.on_screen = 0;
            dword_29F228 = 0;
        }
    } else if (!keys.fire && player.type != 0x12) {
        palette_set_band(data_082AF2[weapon], 8, 3);
        word_2B037E = 0;
        if (dword_29F1BC) {
            if (keys.left)
                player.facing.all = 0;
            else if (keys.right)
                player.facing.all = 0x80;
            dword_29F1A0 = 9;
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
        dword_29F1A0 = 0;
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

extern struct frame *sub_01B5DA(struct frame *frame);
extern void sub_01B5B0(void);

/* X on a ladder: getting on at the top or the bottom, climbing with up and down, shooting
 * from it, getting off at either end or by jumping.
 * NOT YET MATCHING. All but two things match: the first attribute is stored after the call's
 * `add esp` (the original stores it before), and the climbing-down branch's frame lookup is
 * merged with the others here (the original's stands alone, as sar/shl/[ebx+table]). */
void player_climb(struct keys keys)
{
    union attrs above, at, below;
    struct frame *frame;

    above.a = map_attr_at(player.x, player.top - 2, 1);
    at.a = map_attr_at(player.x, player.y, 1);
    below.a = map_attr_at(player.x, player.bottom, 1);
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
                frame = dword_29F1A0 ? &x_frames[59] : climb_frames[0];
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
                frame = sub_01B5DA(frame);
            }
        } else {
            player.steps++;
            if (player.steps < (short)4) {
                frame = &x_frames[52];
            } else {
                player.status.all &= ~0x400;
                player.steps = 0;
                frame = dword_29F1A0 ? &x_frames[59] : climb_frames[0];
            }
        }
    } else if (at.a.b.ladder) {
        if (keys.k7) {
            if (keys.left)
                player.facing.all = 0;
            else if (keys.right)
                player.facing.all = 0x80;
            player.status.all |= 0x80;
            sub_01B5B0();
            frame = &x_frames[59];
        } else if (dword_29F1A0) {
            frame = &x_frames[59];
        } else if (keys.up) {
            if (!(above.i & 0x82) || (above.i & 0x100)) {
                push_y = -2;
                player.steps++;
            }
            if (player.steps > (short)0x17)
                player.steps = 0;
            if (player.steps < (short)0)
                player.steps = 0;
            frame = climb_frames[player.steps >> 2];
        } else if (keys.down) {
            if ((below.i & 0x81) && !(below.i & 0x100)) {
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
            frame = dword_29F1A0 ? &x_frames[38] : &x_frames[31];
        }
    } else if ((below.i & 0x100)) {
        word_2B0380 = 1;
        player.status.all |= 0x400;
        player.steps = 0;
        push_y = ((player.y + 0x10) & ~0xF) - player.bottom;
        frame = &x_frames[57];
    } else if ((above.i & 0x100)) {
        player.status.all &= 0xC0;
        player.status.all |= 0x10;
        frame = dword_29F1A0 ? &x_frames[38] : &x_frames[31];
    }
    object_set_frame(&player, frame);
}
