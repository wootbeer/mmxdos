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
extern int dword_29F1A0;

struct keys {                           /* the keys held, as the player code has them */
    unsigned char left:1, right:1, k2:1, k3:1, k4:1, fire:1, k6:1, k7:1;
};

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
    spawner.facing = 0;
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
            player.status |= 0x40;
            charge_time = 0;
        }
    } else if (keys.fire && CHARGE(0xC0)) {
        if (charge_time >= 60) {
            player.status &= ~0x80;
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
                player.facing = 0;
            else if (keys.right)
                player.facing = 0x80;
            dword_29F1A0 = 9;
        }
        player.status &= ~0xC0;
    }
    if (CHARGE(0x40)) {
        if (charge_sample >= 8)
            charge_sample = sound_play_then(0x14, charge_sound);
    } else if (charge_sample < 8) {
        sound_stop(charge_sample);
        charge_sample = 8;
    }
}
