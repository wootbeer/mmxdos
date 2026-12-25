/* Small effect objects: a routine per type, run each frame for each object of the type. On its
   first frame (not yet on screen) an object sets itself up; then it moves or plays its frames,
   and draws itself while it's on screen. */
#include "mmx.h"

#define COMMON_FRAMES   0x288370
#define ITEM_KINDS      0x090D2C    /* the dropped items' frames, by kind; before each, what it
                                       gives (word) and how many units (word) */
#define ITEM_KIND_SIZE  0xB8
#define ZIGZAG_FRAMES   0x0911C0    /* type 0x3E's frames, by its loop's step (dwords) */
#define MISSILE_FRAMES  0x091180    /* type 0x30's frame by direction (words), facing right */
#define MISSILE_FRAMES_LEFT 0x0911A0
#define GRENADE_FRACTION 0xAA       /* (type 0x14) its fraction of a pixel across a frame */
#define GRENADE_CARRY   0xAC
#define GRENADE_DIR     0xAF        /* -1, 0 or 1 */
#define BELT_LEFT       0x2B2610    /* the belt runs left: what lies on it moves a pixel left, else right */
#define WEAPON_ENERGY   0x29EBF8    /* by weapon, up to 0x1C (dwords) */
#define LIVES           0x29F1F0
#define BLOCK_PATTERNS  0x0910C0    /* type 0xF's: 3 of 4 by 4 frames (dwords) */

static void draw_if_on(uint32_t obj, uint32_t priority)
{
    if (U8(obj + OBJ_FLAGS) & ON_SCREEN)
        object_draw(obj, priority);
}

/* A thrown piece's step: it falls, and its x speed runs down to 0. */
static void drift(uint32_t obj)
{
    I32(obj + OBJ_SPEED_Y)++;
    if (I32(obj + OBJ_SPEED_X) > 0)
        I32(obj + OBJ_SPEED_X)--;
    else if (I32(obj + OBJ_SPEED_X) < 0)
        I32(obj + OBJ_SPEED_X)++;
    I32(obj + OBJ_X) += I32(obj + OBJ_SPEED_X);
    I32(obj + OBJ_Y) += I32(obj + OBJ_SPEED_Y);
}

/* An explosion, with sound 0x26: six of the common frames, two each. Type 0's is only seen;
   type 0x1F's hurts X (its damage given as its aim). Both take type 0. */
static void explosion(uint32_t obj, int hurts)
{
    if (!(U8(obj + OBJ_FLAGS) & ON_SCREEN)) {
        U8(obj + OBJ_FLAGS) |= ON_SCREEN | IN_USE;
        U32(obj + OBJ_TYPE) = 0;
        U16(obj + OBJ_STEPS) = 0;
        U8(obj + OBJ_FACING) = 0;
        if (hurts)
            U16(obj + OBJ_DAMAGE) = U16(obj + OBJ_AIM_X);
        object_set_frame(obj, 0x288D68);
        ASM(SOUND_PLAY, 0x26);
    } else {
        object_set_frame(obj, COMMON_FRAMES + ((I16(obj + OBJ_STEPS) >> 1) + 0x1D) * FRAME_SIZE);
        U16(obj + OBJ_STEPS)++;
        if (I16(obj + OBJ_STEPS) >= 0xC)
            U16(obj + OBJ_FLAGS) = 0;
    }
    if (!hurts)
        draw_if_on(obj, 3);
    else if (U8(obj + OBJ_FLAGS) & ON_SCREEN) {
        object_hurt_player(obj);
        object_draw(obj, 2);
    }
}

void object_00_explosion(uint32_t obj) { explosion(obj, 0); }
void object_1F_grenade_explosion(uint32_t obj) { explosion(obj, 1); }

/* Type 1: thrown, with its aim as its speed; then it falls, and its x speed runs down to 0. */
void object_01_debris(uint32_t obj)
{
    U32(PUSH_X) = 0;
    U32(PUSH_Y) = 0;
    if (!(U8(obj + OBJ_FLAGS) & ON_SCREEN)) {
        U8(obj + OBJ_FLAGS) |= ON_SCREEN | IN_USE;
        U32(obj + OBJ_TYPE) = 1;
        U32(obj + OBJ_SPEED_X) = U32(obj + OBJ_AIM_X);
        U32(obj + OBJ_SPEED_Y) = U32(obj + OBJ_AIM_Y);
    } else
        drift(obj);
    object_set_frame(obj, U32(obj + OBJ_FRAME));
    draw_if_on(obj, 1);
}

/* Types 2 and 3: thrown like type 1, playing the stage's frames from PIECE_SET + first: type 2
   five of them, type 3 two, flipping. */
void object_02_debris_turning(uint32_t obj)
{
    U32(PUSH_X) = 0;
    U32(PUSH_Y) = 0;
    if (!(U8(obj + OBJ_FLAGS) & ON_SCREEN)) {
        U8(obj + OBJ_FLAGS) |= ON_SCREEN | IN_USE;
        U32(obj + OBJ_TYPE) = 2;
        U16(obj + OBJ_STEPS) = 0;
        U32(obj + OBJ_SPEED_X) = U32(obj + OBJ_AIM_X);
        U32(obj + OBJ_SPEED_Y) = U32(obj + OBJ_AIM_Y);
    } else {
        U16(obj + OBJ_STEPS)++;
        if (I16(obj + OBJ_STEPS) > 4)
            U16(obj + OBJ_STEPS) = 0;
        drift(obj);
        U32(obj + OBJ_FRAME) = EFFECT_FRAMES
            + (I16(obj + OBJ_STEPS) + I32(PIECE_SET) + 0x1F) * FRAME_SIZE;
    }
    object_set_frame(obj, U32(obj + OBJ_FRAME));
    draw_if_on(obj, 1);
}

void object_03_debris_flickering(uint32_t obj)
{
    U32(PUSH_X) = 0;
    U32(PUSH_Y) = 0;
    if (!(U8(obj + OBJ_FLAGS) & ON_SCREEN)) {
        U8(obj + OBJ_FLAGS) |= ON_SCREEN | IN_USE;
        U32(obj + OBJ_TYPE) = 3;
        U16(obj + OBJ_STEPS) = 0;
        U32(obj + OBJ_SPEED_X) = U32(obj + OBJ_AIM_X);
        U32(obj + OBJ_SPEED_Y) = U32(obj + OBJ_AIM_Y);
    } else {
        U32(obj + OBJ_FRAME) = EFFECT_FRAMES
            + ((U8(obj + OBJ_STEPS) & 1) + I32(PIECE_SET) + 9) * FRAME_SIZE;
        U8(obj + OBJ_STEPS) ^= 1;
        drift(obj);
    }
    object_set_frame(obj, U32(obj + OBJ_FRAME));
    draw_if_on(obj, 1);
}

/* Type 4: 0x18 frames, four each, moving by its aim every other pair of frames; then gone. */
void object_04_smoke(uint32_t obj)
{
    if (!(U8(obj + OBJ_FLAGS) & ON_SCREEN)) {
        U8(obj + OBJ_FLAGS) |= ON_SCREEN | IN_USE;
        U32(obj + OBJ_TYPE) = 4;
        U16(obj + OBJ_STEPS) = 0;
        object_set_frame(obj, 0x292450);
    } else {
        if (U8(obj + OBJ_STEPS) & 2) {
            I32(obj + OBJ_X) += I32(obj + OBJ_AIM_X);
            I32(obj + OBJ_Y) += I32(obj + OBJ_AIM_Y);
        }
        object_set_frame(obj, 0x290718 + ((I16(obj + OBJ_STEPS) >> 2) + 0x55) * FRAME_SIZE);
        U16(obj + OBJ_STEPS)++;
        if (I16(obj + OBJ_STEPS) >= 0x18)
            U16(obj + OBJ_FLAGS) = 0;
    }
    draw_if_on(obj, 3);
}

/* Type 0x2E: eight frames, two each, moving by its aim every other frame; then gone. */
void object_2E_torpedo_trail(uint32_t obj)
{
    if (!(U8(obj + OBJ_FLAGS) & ON_SCREEN)) {
        U8(obj + OBJ_FLAGS) |= ON_SCREEN | IN_USE;
        U32(obj + OBJ_TYPE) = 0x2E;
        U16(obj + OBJ_STEPS) = 0;
        object_set_frame(obj, 0x292660);
    } else {
        if (U8(obj + OBJ_STEPS) & 1) {
            I32(obj + OBJ_X) += I32(obj + OBJ_AIM_X);
            I32(obj + OBJ_Y) += I32(obj + OBJ_AIM_Y);
        }
        object_set_frame(obj, 0x290718 + ((I16(obj + OBJ_STEPS) >> 1) + 0x5B) * FRAME_SIZE);
        U16(obj + OBJ_STEPS)++;
        if (I16(obj + OBJ_STEPS) >= 8)
            U16(obj + OBJ_FLAGS) = 0;
    }
    draw_if_on(obj, 2);
}

/* Type 0x2F: three frames (4, 2 and 2 frames long) while X has his buster; gone as soon as he
   has another weapon. */
void object_2F_buster_mark(uint32_t obj)
{
    if (U32(WEAPON) != 0) {
        U16(obj + OBJ_FLAGS) = 0;
        return;
    }
    if (!(U8(obj + OBJ_FLAGS) & ON_SCREEN)) {
        U8(obj + OBJ_FLAGS) |= ON_SCREEN | IN_USE;
        U32(obj + OBJ_TYPE) = 0x2F;
        U16(obj + OBJ_STEPS) = 0;
        object_set_frame(obj, 0x289FA0);
    } else {
        U16(obj + OBJ_STEPS)++;
        int16_t t = I16(obj + OBJ_STEPS);
        if (t < 4)
            object_set_frame(obj, 0x289FA0);
        else if (t < 6)
            object_set_frame(obj, 0x289FF8);
        else if (t < 8)
            object_set_frame(obj, 0x28A050);
        else
            U16(obj + OBJ_FLAGS) = 0;
    }
    draw_if_on(obj, 2);
}

/* A run of frames from `base` (an address), each shown for (shift + 1) frames, `count` frames
   in all; then gone. The count is kept in `counter` (the steps or the timer); a type < 0 is
   left as it is. Some types show their first frame on the frame they start (`at_once`). */
static void effect_run(uint32_t obj, int32_t type, uint32_t counter, uint32_t base, int shift,
                       int16_t count, uint32_t priority, int at_once)
{
    if (!(U8(obj + OBJ_FLAGS) & ON_SCREEN)) {
        U8(obj + OBJ_FLAGS) |= ON_SCREEN | IN_USE;
        if (type >= 0)
            U32(obj + OBJ_TYPE) = type;
        U16(obj + counter) = 0;
        if (!at_once) {
            object_set_frame(obj, base);
            draw_if_on(obj, priority);
            return;
        }
    }
    object_set_frame(obj, base + (I16(obj + counter) >> shift) * FRAME_SIZE);
    U16(obj + counter)++;
    if (I16(obj + counter) >= count)
        U16(obj + OBJ_FLAGS) = 0;
    draw_if_on(obj, priority);
}

static void effect_at(uint32_t obj, uint32_t type, uint32_t base, int shift, int16_t count,
                      uint32_t priority, int at_once)
{
    effect_run(obj, type, OBJ_STEPS, base, shift, count, priority, at_once);
}


void object_05_crusher_dust(uint32_t obj) { effect_at(obj, 5, stage_frames(0x29F134, 0x0E), 1, 8, 1, 0); }
void object_06_missile_trail(uint32_t obj) { effect_at(obj, 6, stage_frames(EFFECT_SET, 0x0A), 1, 8, 1, 0); }
void object_07_piece_landing(uint32_t obj) { effect_at(obj, 7, stage_frames(EFFECT_SET, 0x0F), 0, 4, 1, 0); }
void object_08_shot_stopped(uint32_t obj) { effect_at(obj, 8, COMMON_FRAMES + 9 * FRAME_SIZE, 0, 3, 2, 0); }
void object_0E_ride_armor_dust(uint32_t obj) { effect_at(obj, 0xE, stage_frames(0x29F160, 0x10), 1, 0xA, 1, 1); }

#define SHOT_SET2   0x29F090
#define SHOT_SET3   0x29F088
#define LAST_MAP_HIT 0x2AF794    /* (word) type 0x11's last layer_render answer */

void object_1D_gun_volt_flash(uint32_t obj) { effect_run(obj, -1, OBJ_TIMER, stage_frames(SHOT_SET, 0x0D), 1, 8, 1, 0); }
void object_1E_gun_volt_trail(uint32_t obj) { effect_run(obj, -1, OBJ_TIMER, stage_frames(SHOT_SET, 0x12), 1, 8, 1, 0); }

/* Type 0x10: an enemy shot flying left, 6 pixels a frame, with sound 0x30, leaving a trail
   (type 0x1E) every other frame. It hurts X (2 units). */
void object_10_gun_volt_shell(uint32_t obj)
{
    if (!(U8(obj + OBJ_FLAGS) & ON_SCREEN)) {
        U8(obj + OBJ_FLAGS) |= ON_SCREEN | IN_USE | 2;
        U16(obj + 0x15) = 1;
        U16(obj + OBJ_WEAPON) = 0;
        U16(obj + OBJ_DAMAGE) = 2;
        U16(obj + OBJ_TIMER) = 0;
        object_set_frame(obj, stage_frames(SHOT_SET, 0x11));
        ASM(SOUND_PLAY, 0x30);
    } else {
        if (U16(obj + OBJ_TIMER)++ & 1)
            object_spawn(obj, 0x1E);
        I32(obj + OBJ_X) -= 6;
        object_set_frame(obj, stage_frames(SHOT_SET, 0x11));
    }
    if (U8(obj + OBJ_FLAGS) & ON_SCREEN) {
        object_hurt_player(obj);
        object_draw(obj, 1);
    }
}

static void hurt_and_draw(uint32_t obj, uint32_t priority)
{
    if (U8(obj + OBJ_FLAGS) & ON_SCREEN) {
        object_hurt_player(obj);
        object_draw(obj, priority);
    }
}

/* Type 0x11: an enemy shot that rolls down and left until it lands, then slides left 6 pixels
   a frame; three frames in turn, sound 0x31. It hurts X (2 units). */
void object_11_gun_volt_floor_shot(uint32_t obj)
{
    if (!(U8(obj + OBJ_FLAGS) & ON_SCREEN)) {
        U8(obj + OBJ_FLAGS) |= ON_SCREEN | IN_USE;
        U16(obj + OBJ_STATE) = 0;
        U16(obj + OBJ_DAMAGE) = 2;
        U16(obj + OBJ_STEPS) = 0;
        object_set_frame(obj, stage_frames(SHOT_SET, 0x16));
        ASM(SOUND_PLAY, 0x31);
    } else {
        I32(PROBE_H) = 6;
        I32(PROBE_DY) = -6;
        if (U8(obj + OBJ_STATE) & 1) {
            I32(PUSH_X) = -6;
            I32(PUSH_Y) = 0;
        } else {
            I32(PUSH_X) = -4;
            I32(PUSH_Y) = 4;
            uint32_t hit = ASM(LAYER_RENDER, obj, 1, 3);
            U16(LAST_MAP_HIT) = (uint16_t)hit;
            if (hit & 4)
                U8(obj + OBJ_STATE) |= 1;
        }
        I32(obj + OBJ_X) += I32(PUSH_X);
        I32(obj + OBJ_Y) += I32(PUSH_Y);
        int16_t step = I16(obj + OBJ_STEPS);
        U16(obj + OBJ_STEPS)++;
        object_set_frame(obj, stage_frames(SHOT_SET, 0x16 + step));
        if (I16(obj + OBJ_STEPS) > 2)
            U16(obj + OBJ_STEPS) = 0;
    }
    hurt_and_draw(obj, 1);
}

/* Type 0x12: an enemy shot flying left 8 pixels a frame, its frames from SHOT_SET2 (0, 0, 1,
   1, 2, 2, 1, 1). It hurts X (1 unit). */
void object_12_ground_spark_shot(uint32_t obj)
{
    uint32_t base = EFFECT_FRAMES + I32(SHOT_SET2) * FRAME_SIZE;
    if (!(U8(obj + OBJ_FLAGS) & ON_SCREEN)) {
        U8(obj + OBJ_FLAGS) |= ON_SCREEN | IN_USE;
        object_set_frame(obj, base);
        U16(obj + OBJ_DAMAGE) = 1;
        U16(obj + OBJ_STEPS) = 0;
    } else {
        I32(obj + OBJ_X) -= 8;
        int16_t t = I16(obj + OBJ_STEPS);
        uint32_t f = t < 2 ? base : (t >= 4 && t <= 5) ? base + 2 * FRAME_SIZE : base + FRAME_SIZE;
        object_set_frame(obj, f);
        U16(obj + OBJ_STEPS)++;
        if (I16(obj + OBJ_STEPS) > 7)
            U16(obj + OBJ_STEPS) = 0;
    }
    hurt_and_draw(obj, 0);
}

/* Type 0x13: an enemy shot moving by its aim until it hits X (1 unit); then a burst of two
   frames, two each. */
void object_13_turn_cannon_shot(uint32_t obj)
{
    int32_t first = I32(SHOT_SET3) + 8;
    if (!(U8(obj + OBJ_FLAGS) & ON_SCREEN)) {
        U8(obj + OBJ_FLAGS) |= ON_SCREEN | IN_USE;
        U16(obj + OBJ_DAMAGE) = 1;
        U16(obj + OBJ_STATE) = 0;
        object_set_frame(obj, EFFECT_FRAMES + first * FRAME_SIZE);
    } else if (!(U8(obj + OBJ_STATE) & 1)) {
        I32(obj + OBJ_X) += I32(obj + OBJ_AIM_X);
        I32(obj + OBJ_Y) += I32(obj + OBJ_AIM_Y);
        object_set_frame(obj, EFFECT_FRAMES + first * FRAME_SIZE);
        if (object_hurt_player(obj) & 0xFFFF) {
            U8(obj + OBJ_STATE) |= 1;
            U16(obj + OBJ_STEPS) = 0;
        }
    } else {
        int32_t c = I16(obj + OBJ_STEPS) >> 1;
        U16(obj + OBJ_STEPS)++;
        object_set_frame(obj, EFFECT_FRAMES + (first + c + 1) * FRAME_SIZE);
        if (I16(obj + OBJ_STEPS) > 3)
            U16(obj + OBJ_FLAGS) = 0;
    }
    draw_if_on(obj, 1);
}

/* Type 0xF: a 4 by 4 block of sprites around X (three patterns of it in turn, from
   BLOCK_PATTERNS: a frame each, 0 none; the right half flipped), until X is hit. Drawn through
   an object on the stack, as in the original. */
void object_0F_stun_field(uint32_t obj)
{
    if (!(U8(obj + OBJ_FLAGS) & ON_SCREEN)) {
        U8(obj + OBJ_FLAGS) |= ON_SCREEN | IN_USE;
        U16(obj + OBJ_STEPS) = 0;
        return;
    }
    if (U8(PLAYER_HIT_SIDE) & 1) {
        U16(obj + OBJ_FLAGS) = 0;
        U8(PLAYER_HIT_SIDE) &= ~1;
        return;
    }
    uint32_t tmp = LOCALS(0xD8);             /* where the original's is */
    I32(tmp + OBJ_Y) = I32(PLAYER + OBJ_Y) - 8;
    U8(tmp + OBJ_FACING) = 0;
    for (int row = 0; row < 0x40; row += 0x10) {
        I32(tmp + OBJ_X) = I32(PLAYER + OBJ_X) - 0xC;
        for (int col = 0; col < 4; col++) {
            uint32_t f = U32(BLOCK_PATTERNS + I16(obj + OBJ_STEPS) * 0x40 + row + col * 4);
            U8(tmp + OBJ_FACING) = col < 2 ? 0 : 0x80;
            if (f) {
                object_set_frame(tmp, stage_frames(0x29F160, 9 + f - 1));
                sprite_list_2(U32(CAMERA_X), U32(CAMERA_Y), tmp, U32(tmp + OBJ_FRAME));
            }
            I32(tmp + OBJ_X) += 8;
        }
        I32(tmp + OBJ_Y) += 6;
    }
    FREE(0xD8);
    U16(obj + OBJ_STEPS)++;
    if (I16(obj + OBJ_STEPS) > 2)
        U16(obj + OBJ_STEPS) = 0;
}

#ifndef PORT                            /* the port has it from match/enemies/, as those in enemies.c */
/* A piece that rides on the object after it (or, flagged 0x19 bit 1, drifts up and left until
   it's above the screen), flipping between two of the stage's effect frames, with sound 0x32
   every fourth frame. Off unless flags bit 8. */
void enemy_0C_rotor(uint32_t obj)
{
    uint32_t next = obj + OBJ_SIZE;
    if (!(U8(obj + OBJ_FLAGS) & 8))
        return;
    if (U8(obj + 0x19) & 1) {
        I32(obj + OBJ_X)--;
        I32(obj + OBJ_Y)--;
        if (I32(obj + OBJ_Y) < I32(CAMERA_Y))
            U8(obj + OBJ_FLAGS) &= ~8;
    } else {
        U32(obj + OBJ_X) = U32(next + OBJ_X);
        U32(obj + OBJ_Y) = U32(next + OBJ_Y);
    }
    U16(obj + OBJ_STEPS)++;
    if (I16(obj + OBJ_STEPS) > 3) {
        U16(obj + OBJ_STEPS) = 0;
        U8(obj + OBJ_FACING) ^= 0x80;
    }
    uint32_t a = EFFECT_FRAMES + (I32(EFFECT_SET) + 3) * FRAME_SIZE;
    uint32_t b = EFFECT_FRAMES + (I32(EFFECT_SET) + 4) * FRAME_SIZE;
    switch (I16(obj + OBJ_STEPS)) {
    case 0: object_set_frame(obj, a); break;
    case 1: object_set_frame(obj, b); break;
    case 2: U8(obj + OBJ_FACING) ^= 0x80; object_set_frame(obj, b); break;
    case 3: object_set_frame(obj, a); break;
    }
    U16(obj + OBJ_TIMER)++;
    if (!(U8(obj + OBJ_TIMER) & 3))
        ASM(SOUND_PLAY, 0x32);
}
#endif

/* A unit of energy from a pickup: to X until he's full (the pickup ends then), with a sound;
   then to the first store below 0xE (the pickup ends when one fills, or with less than 6 units
   left to give). */
static void give_energy(uint32_t obj)
{
    if (I16(PLAYER_ENERGY) < I32(PLAYER_ENERGY_MAX)) {
        U16(PLAYER_ENERGY)++;
        if (I16(PLAYER_ENERGY) == I32(PLAYER_ENERGY_MAX))
            U16(obj + OBJ_FLAGS) = 0;
        ASM(SOUND_PLAY, 0x1E);
    } else {
        int32_t n = I32(STORES_COUNT) * 4;
        for (int32_t i = 0; i < n; i += 4) {
            if (I32(STORES + i) >= 0xE)
                continue;
            I32(STORES + i)++;
            if (I32(STORES + i) == 0xE) {
                ASM(SOUND_PLAY, 0x20);
                U16(obj + OBJ_FLAGS) = 0;
            } else
                ASM(SOUND_PLAY, 0x1F);
            break;
        }
        if (I16(obj + OBJ_GIVE) < 6)
            U16(obj + OBJ_FLAGS) = 0;
    }
}

/* An energy pickup. It blinks until X touches it (or, with weapon 7, one of X's three shots
   carries it); then it gives a unit a frame, six in all, with a sound each: to X's energy
   until it's full, then to the first of the stores at 0x29EC20 below 0xE. */
void energy_pickup_update(uint32_t obj)
{
    if (!(U8(obj + OBJ_FLAGS) & ON_SCREEN)) {
        U8(obj + OBJ_FLAGS) |= ON_SCREEN | 8;
        U8(obj + 0x19) &= ~0x20;
        object_reset(obj, obj, U32(obj + OBJ_TYPE), 0x289448, 0);
        U16(obj + OBJ_TIMER) = 0;
        U16(obj + OBJ_STEPS) = 0;
        U16(obj + OBJ_GIVE) = 6;
        return;
    }
    if (U16(obj + OBJ_STEPS) == 0) {                /* waiting: blink */
        int32_t t = I16(obj + OBJ_TIMER);
        int32_t f = t < 8 ? t : 0xE - t;
        object_set_frame(obj, 0x288370 + ((f >> 1) + 0x31) * FRAME_SIZE);
        U16(obj + OBJ_TIMER)++;
        if (I16(obj + OBJ_TIMER) > 0xB)
            U16(obj + OBJ_TIMER) = 2;
        if (hitbox_collide(PLAYER, obj) & 0xFFFF) {
            U16(obj + OBJ_STEPS) = 1;
            ASM(SOUND_PLAY, 0x1E);
            return;
        }
        if (U32(WEAPON) != 7)
            return;
        for (uint32_t shot = PLAYER_SHOTS; shot < PLAYER_SHOTS + 3 * OBJ_SIZE; shot += OBJ_SIZE)
            if ((U8(shot + OBJ_FLAGS) & ON_SCREEN) && (hitbox_collide(shot, obj) & 0xFFFF)) {
                U32(obj + OBJ_X) = U32(shot + OBJ_X);
                U32(obj + OBJ_Y) = U32(shot + OBJ_Y);
                object_set_frame(obj, U32(obj + OBJ_FRAME));
                return;
            }
        return;
    }
    if (I16(obj + OBJ_GIVE) <= 0) {
        U16(obj + OBJ_FLAGS) = 0;
        return;
    }
    give_energy(obj);
    U16(obj + OBJ_GIVE)--;
}

/* Types 9 to 0xD: the items enemies drop (ITEM_KINDS, by type - 9: what it gives, how many
   units, and its frames, each with flags: 0x20/0x10 run forward/back, 5 step). It falls; X (or
   with weapon 7 one of his shots) takes it; it blinks from 0x28 frames before it's gone, after
   0xC8. Taken, it gives a unit a frame: 2 energy (as the energy pickup), 4 weapon energy (the
   weapon's, else the first below 0x1C), 8 a life (up to 10). */
/* The item's frame from its kind's table, and that frame's flags: which way its steps run. */
static void item_frame(uint32_t obj, uint32_t *frame, uint16_t *flags)
{
    uint32_t e = ITEM_KINDS + I16(obj + OBJ_TIMER) * ITEM_KIND_SIZE + I16(obj + OBJ_STEPS) * 0x12;
    *frame = U32(e);
    *flags = U16(e + 4);
    object_set_frame(obj, *frame);
}

static void item_step(uint32_t obj, uint16_t flags)
{
    if (flags & 0x20)
        U32(obj + OBJ_AIM_X) = 1;
    if (flags & 0x10)
        U32(obj + OBJ_AIM_X) = (uint32_t)-1;
    if (flags & 5)
        U16(obj + OBJ_STEPS) += U16(obj + OBJ_AIM_X);
}

static void item_give(uint32_t obj)
{
    uint8_t state = U8(obj + OBJ_STATE);
    if (state & 2)
        give_energy(obj);
    else if (state & 4) {
        uint32_t w = WEAPON_ENERGY + U32(WEAPON) * 4;
        if (I32(w) < 0x1C) {
            I32(w)++;
            ASM(SOUND_PLAY, 0x1E);
        } else
            for (w = WEAPON_ENERGY + 4; w < WEAPON_ENERGY + 0x24; w += 4)
                if (I32(w) < 0x1C) {
                    I32(w)++;
                    ASM(SOUND_PLAY, 0x1E);
                    break;
                }
    } else if (state & 8) {
        if (I32(LIVES) < 0xA)
            I32(LIVES)++;
        ASM(SOUND_PLAY, 0x21);
    }
    U16(obj + OBJ_GIVE)--;
}

void item_update(uint32_t obj)
{
    uint32_t frame;
    uint16_t flags;
    U32(PROBE_W) = 3;
    U32(PUSH_X) = 0;
    U32(PUSH_Y) = 0;
    if (!(U8(obj + OBJ_FLAGS) & ON_SCREEN)) {
        U8(obj + OBJ_FLAGS) |= ON_SCREEN | IN_USE;
        U16(obj + OBJ_STATE) = 0;
        U16(obj + OBJ_GIVE) = 0xC8;
        U16(obj + OBJ_TIMER) = (uint16_t)(U32(obj + OBJ_TYPE) - 9);
        U16(obj + OBJ_STEPS) = 0;
        I32(obj + OBJ_SPEED_Y) = -5;
        U32(obj + OBJ_AIM_X) = 1;
        U32(obj + OBJ_ANIM_STEP) = 0;
        item_frame(obj, &frame, &flags);
        item_step(obj, flags);
        sprite_list_2(U32(CAMERA_X), U32(CAMERA_Y), obj, U32(obj + OBJ_FRAME));
        return;
    }
    if (U8(obj + OBJ_STATE) & 1) {                  /* taken: giving */
        if (I16(obj + OBJ_GIVE) <= 0 || I16(PLAYER_ENERGY) <= 0)
            U16(obj + OBJ_FLAGS) = 0;
        else
            item_give(obj);
        return;
    }
    ASM(LAYER_RENDER, obj, 1, 3);
    I32(obj + OBJ_X) += I32(PUSH_X);
    I32(obj + OBJ_Y) += I32(PUSH_Y);
    item_frame(obj, &frame, &flags);
    int taken = 0;
    if (hitbox_collide(PLAYER, obj) & 0xFFFF)
        taken = 1;
    else if (U32(WEAPON) == 7)
        for (uint32_t shot = PLAYER_SHOTS; shot < PLAYER_SHOTS + 3 * OBJ_SIZE; shot += OBJ_SIZE)
            if ((U8(shot + OBJ_FLAGS) & ON_SCREEN) && (hitbox_collide(shot, obj) & 0xFFFF)) {
                U32(obj + OBJ_X) = U32(shot + OBJ_X);
                U32(obj + OBJ_Y) = U32(shot + OBJ_Y);
                object_set_frame(obj, frame);
                break;
            }
    if (I16(obj + OBJ_GIVE) >= 0x28 || (U8(obj + OBJ_GIVE) & 2))
        sprite_list_2(U32(CAMERA_X), U32(CAMERA_Y), obj, U32(obj + OBJ_FRAME));
    item_step(obj, flags);
    if (taken) {
        uint32_t kind = ITEM_KINDS + I16(obj + OBJ_TIMER) * ITEM_KIND_SIZE;
        U8(obj + OBJ_STATE) |= 1;
        U16(obj + OBJ_STATE) |= U16(kind - 4);
        U16(obj + OBJ_GIVE) = U16(kind - 2);
        ASM(SOUND_PLAY, 0x1E);
        return;
    }
    if (I16(obj + OBJ_GIVE) <= 0)
        U16(obj + OBJ_FLAGS) = 0;
    U16(obj + OBJ_GIVE)--;
}

void object_15_tortoise_smoke(uint32_t obj) { effect_run(obj, -1, OBJ_STEPS, stage_frames(0x29F034, 0x0B), 2, 0x10, 1, 0); }
void object_16_hotarion_trail(uint32_t obj) { effect_run(obj, -1, OBJ_STEPS, stage_frames(0x29F01C, 0x01), 2, 0x10, 1, 0); }
void object_18_batton_ring(uint32_t obj) { effect_run(obj, -1, OBJ_TIMER, stage_frames(0x29F110, 0x09), 3, 0x18, 1, 0); }

/* Type 0x17: an enemy shot flying the way it faces, 8 pixels a frame, with sound 0x4C; its
   frames run 0 to 3, then 2 and 3 over. It hurts X (1 unit). */
void object_17_ray_bit_bolt(uint32_t obj)
{
    if (!(U8(obj + OBJ_FLAGS) & ON_SCREEN)) {
        U8(obj + OBJ_FLAGS) |= ON_SCREEN | IN_USE;
        U16(obj + OBJ_DAMAGE) = 1;
        U16(obj + OBJ_TIMER) = 0;
        object_set_frame(obj, stage_frames(0x29F114, 5));
        ASM(SOUND_PLAY, 0x4C);
    } else {
        I32(obj + OBJ_X) += (U8(obj + OBJ_FACING) & 0x80) ? -8 : 8;
        object_set_frame(obj, stage_frames(0x29F114, 5 + (I16(obj + OBJ_TIMER) >> 2)));
        U16(obj + OBJ_TIMER)++;
        if (I16(obj + OBJ_TIMER) > 0xF)
            U16(obj + OBJ_TIMER) = 8;
    }
    hurt_and_draw(obj, 1);
}

/* Type 0x19: still, for 0x10 frames. */
void object_19_snowball_mark(uint32_t obj)
{
    if (!(U8(obj + OBJ_FLAGS) & ON_SCREEN)) {
        U8(obj + OBJ_FLAGS) |= ON_SCREEN | IN_USE;
        U16(obj + OBJ_TIMER) = 0;
        object_set_frame(obj, stage_frames(0x29F0EC, 0xC));
    } else {
        U16(obj + OBJ_TIMER)++;
        if (I16(obj + OBJ_TIMER) > 0xF)
            U16(obj + OBJ_FLAGS) = 0;
    }
    draw_if_on(obj, 1);
}

/* Type 0x1A: thrown by its aim, falling up to 8 pixels a frame. */
void object_1A_snowball_piece(uint32_t obj)
{
    if (!(U8(obj + OBJ_FLAGS) & ON_SCREEN)) {
        U16(obj + OBJ_FLAGS) |= 0x20C0;
        U16(obj + OBJ_TIMER) = 0;
        U32(obj + OBJ_SPEED_Y) = U32(obj + OBJ_AIM_Y);
    } else {
        I32(obj + OBJ_X) += I32(obj + OBJ_AIM_X);
        I32(obj + OBJ_SPEED_Y)++;
        if (I32(obj + OBJ_SPEED_Y) > 8)
            I32(obj + OBJ_SPEED_Y) = 8;
        I32(obj + OBJ_Y) += I32(obj + OBJ_SPEED_Y);
        object_set_frame(obj, U32(obj + OBJ_FRAME));
    }
    draw_if_on(obj, 1);
}

/* Type 0x1B: an enemy shot aimed at X, 8 pixels a move (sound 0x4C): straight at him, or
   when he's further away up or down than across, at a point 8 pixels from itself towards him
   both ways. It hurts X (2 units). */
void object_1B_snow_shooter_shot(uint32_t obj)
{
    if (!(U8(obj + OBJ_FLAGS) & ON_SCREEN)) {
        U8(obj + OBJ_FLAGS) |= ON_SCREEN | IN_USE;
        U16(obj + OBJ_DAMAGE) = 2;
        U16(obj + OBJ_TIMER) = 0;
        int32_t px = I32(PLAYER + OBJ_X), py = I32(PLAYER + OBJ_Y);
        int32_t ox = I32(obj + OBJ_X), oy = I32(obj + OBJ_Y);
        int32_t dx = px - ox, dy = py - oy;
        if ((dx < 0 ? -dx : dx) < (dy < 0 ? -dy : dy))
            object_aim_at(obj, ox + (px >= ox ? 8 : -8), oy + (py >= oy ? 8 : -8), 8);
        else
            object_aim_at(obj, px, py, 8);
        ASM(SOUND_PLAY, 0x4C);
    } else {
        I32(obj + OBJ_X) += I32(obj + OBJ_AIM_X);
        I32(obj + OBJ_Y) += I32(obj + OBJ_AIM_Y);
        object_step(obj);
    }
    object_set_frame(obj, stage_frames(0x29F0E8, 0xC));
    hurt_and_draw(obj, 1);
}

void object_1C_snow_shooter_puff(uint32_t obj) { effect_run(obj, -1, OBJ_TIMER, stage_frames(0x29F0E8, 0x0D), 1, 6, 1, 0); }

/* Type 0x20: an enemy shot homing on X, 4 pixels a move, while it has hits left (+0x15). Aimed
   from its start: across at X's x when he's not above it; when he's above and nearer across
   than twice up, 4 across and 2 up towards him; else straight at him. It hurts X (1 unit). */
void object_20_metall_shot(uint32_t obj)
{
    if (!(U8(obj + OBJ_FLAGS) & ON_SCREEN)) {
        U8(obj + OBJ_FLAGS) |= ON_SCREEN | IN_USE | 2;
        U16(obj + OBJ_WEAPON) = 0x13;
        U16(obj + 0x15) = 1;
        U16(obj + OBJ_DAMAGE) = 1;
        int32_t px = I32(PLAYER + OBJ_X), py = I32(PLAYER + OBJ_Y);
        int32_t ox = I32(obj + OBJ_X), oy = I32(obj + OBJ_Y);
        int32_t dx = px - ox, dy = py - oy;
        if (py >= oy)
            object_aim_at(obj, px, oy, 4);
        else if ((dx < 0 ? -dx : dx) < 2 * (dy < 0 ? -dy : dy))
            object_aim_at(obj, ox + (px >= ox ? 4 : -4), oy - 2, 4);
        else
            object_aim_at(obj, px, py, 4);
    } else if (I16(obj + 0x15) > 0) {
        I32(obj + OBJ_X) += I32(obj + OBJ_AIM_X);
        I32(obj + OBJ_Y) += I32(obj + OBJ_AIM_Y);
        object_step(obj);
    } else
        U16(obj + OBJ_FLAGS) = 0;
    object_set_frame(obj, stage_frames(0x29F080, 7));
    hurt_and_draw(obj, 1);
}

void object_21_gulpfer_burst_1(uint32_t obj) { effect_run(obj, -1, OBJ_STEPS, stage_frames(0x29F17C, 0x0F), 1, 4, 1, 0); }

/* Type 0x22: a burst, with sound 0x26: three frames, two each. */
void object_22_gulpfer_burst_2(uint32_t obj)
{
    int starting = !(U8(obj + OBJ_FLAGS) & ON_SCREEN);
    if (starting) {
        U8(obj + OBJ_FLAGS) |= ON_SCREEN | IN_USE;
        U16(obj + OBJ_STEPS) = 0;
        object_set_frame(obj, stage_frames(0x29F17C, 0xC));
        ASM(SOUND_PLAY, 0x26);
    } else {
        object_set_frame(obj, stage_frames(0x29F17C, 0xC + (I16(obj + OBJ_STEPS) >> 1)));
        U16(obj + OBJ_STEPS)++;
        if (I16(obj + OBJ_STEPS) > 5)
            U16(obj + OBJ_FLAGS) = 0;
    }
    draw_if_on(obj, 1);
}

/* Type 0x23: falls 8 pixels a frame for 6 frames. */
void object_23_capsule_drop(uint32_t obj)
{
    if (!(U8(obj + OBJ_FLAGS) & ON_SCREEN)) {
        U8(obj + OBJ_FLAGS) |= ON_SCREEN | IN_USE;
        U16(obj + OBJ_STEPS) = 0;
        object_set_frame(obj, stage_frames(0x29F10C, 0x1E));
    } else {
        I32(obj + OBJ_Y) += 8;
        object_set_frame(obj, U32(obj + OBJ_FRAME));
        U16(obj + OBJ_STEPS)++;
        if (I16(obj + OBJ_STEPS) > 5)
            U16(obj + OBJ_FLAGS) = 0;
    }
    draw_if_on(obj, 2);
}

/* Type 0x25: hops along the ground in a loop (left down, left up, right down, right up, 4
   and 2 pixels, a hop each 3 frames while it isn't pushed up), until the map's floor takes it. */
void object_25_planty_seedling(uint32_t obj)
{
    if (!(U8(obj + OBJ_FLAGS) & ON_SCREEN)) {
        U8(obj + OBJ_FLAGS) |= ON_SCREEN | IN_USE;
        U32(obj + OBJ_SPEED_X) = 0;
        U32(obj + OBJ_SPEED_Y) = U32(obj + OBJ_AIM_Y);
        U16(obj + OBJ_STEPS) = 0;
        U16(obj + OBJ_TIMER) = 0;
        object_set_frame(obj, stage_frames(0x29F02C, 0xB));
    } else {
        U32(PROBE_W) = 1;
        U16(LAST_MAP_HIT) = (uint16_t)ASM(LAYER_RENDER, obj, 1, 3);
        I32(obj + OBJ_X) += I32(PUSH_X);
        I32(obj + OBJ_Y) += I32(PUSH_Y);
        if (I32(PUSH_Y) >= 0) {
            U16(obj + OBJ_STEPS)++;
            if (I16(obj + OBJ_STEPS) > 2) {
                static const int8_t dx[4] = {-4, -4, 4, 4}, dy[4] = {2, -2, 2, -2}, f[4] = {0, 1, 0, 2};
                U16(obj + OBJ_STEPS) = 0;
                U16(obj + OBJ_TIMER)++;
                if (I16(obj + OBJ_TIMER) > 3)
                    U16(obj + OBJ_TIMER) = 0;
                int t = I16(obj + OBJ_TIMER);
                if (t < 0 || t > 3)
                    t = 3;
                I32(obj + OBJ_X) += dx[t];
                I32(obj + OBJ_Y) += dy[t];
                U32(obj + OBJ_FRAME) = stage_frames(0x29F02C, 0xB + f[t]);
            }
        }
        object_set_frame(obj, U32(obj + OBJ_FRAME));
        if (U8(LAST_MAP_HIT) & 4)
            U16(obj + OBJ_FLAGS) = 0;
    }
    draw_if_on(obj, 1);
}

/* Type 0x26: placed at its aim (a place, here), it falls up to 12 pixels a frame for 0x12
   frames. */
void object_26_crag_man_rock(uint32_t obj)
{
    if (!(U8(obj + OBJ_FLAGS) & ON_SCREEN)) {
        U8(obj + OBJ_FLAGS) |= ON_SCREEN | IN_USE;
        U32(obj + OBJ_X) = U32(obj + OBJ_AIM_X);
        U32(obj + OBJ_Y) = U32(obj + OBJ_AIM_Y);
        U32(obj + OBJ_SPEED_Y) = 0;
        U16(obj + OBJ_STEPS) = 0x12;
        object_set_frame(obj, stage_frames(0x29F014, 0x12));
    } else {
        I32(obj + OBJ_SPEED_Y)++;
        if (I32(obj + OBJ_SPEED_Y) > 0xC)
            I32(obj + OBJ_SPEED_Y) = 0xC;
        I32(obj + OBJ_Y) += I32(obj + OBJ_SPEED_Y);
        object_set_frame(obj, U32(obj + OBJ_FRAME));
        U16(obj + OBJ_STEPS)--;
        if (I16(obj + OBJ_STEPS) <= 0)
            U16(obj + OBJ_FLAGS) = 0;
    }
    if (U8(obj + OBJ_FLAGS) & ON_SCREEN)
        sprite_list_2(U32(CAMERA_X), U32(CAMERA_Y), obj, U32(obj + OBJ_FRAME));
}

/* Type 0x27: an enemy shot aimed at X from its start, 9 pixels a move. It hurts X (1 unit). */
void object_27_crag_man_rock_thrown(uint32_t obj)
{
    if (!(U8(obj + OBJ_FLAGS) & ON_SCREEN)) {
        U8(obj + OBJ_FLAGS) |= ON_SCREEN | IN_USE;
        U16(obj + OBJ_DAMAGE) = 1;
        object_aim_at(obj, I32(PLAYER + OBJ_X), I32(PLAYER + OBJ_Y), 9);
        object_set_frame(obj, stage_frames(0x29F014, 0x12));
    } else {
        I32(obj + OBJ_X) += I32(obj + OBJ_AIM_X);
        I32(obj + OBJ_Y) += I32(obj + OBJ_AIM_Y);
        object_step(obj);
        object_set_frame(obj, stage_frames(0x29F014, 0x12));
        object_hurt_player(obj);
    }
    draw_if_on(obj, 2);
}

/* Type 0x28: thrown by its aim, falling (its aim's y grows). */
void object_28_debris_falling(uint32_t obj)
{
    if (!(U8(obj + OBJ_FLAGS) & ON_SCREEN))
        U8(obj + OBJ_FLAGS) |= ON_SCREEN | IN_USE;
    else {
        I32(obj + OBJ_X) += I32(obj + OBJ_AIM_X);
        I32(obj + OBJ_Y) += I32(obj + OBJ_AIM_Y);
        I32(obj + OBJ_AIM_Y)++;
    }
    object_set_frame(obj, U32(obj + OBJ_FRAME));
    draw_if_on(obj, 3);
}

/* Type 0x29: an enemy shot along the ground by its aim, starting 6 moves out, for 0x2A
   frames; three frames, three each. It hurts X (1 unit). */
void object_29_wall_cannon_wave(uint32_t obj)
{
    if (!(U8(obj + OBJ_FLAGS) & ON_SCREEN)) {
        U8(obj + OBJ_FLAGS) |= ON_SCREEN | IN_USE;
        U16(obj + OBJ_DAMAGE) = 1;
        U16(obj + OBJ_STEPS) = 0x2A;
        U16(obj + OBJ_TIMER) = 0;
        I32(obj + OBJ_X) += I32(obj + OBJ_AIM_X) * 6;
    } else {
        U16(obj + OBJ_STEPS)--;
        if (I16(obj + OBJ_STEPS) <= 0) {
            U16(obj + OBJ_FLAGS) = 0;
            return;
        }
        I32(obj + OBJ_X) += I32(obj + OBJ_AIM_X);
        U16(obj + OBJ_TIMER)++;
        if (I16(obj + OBJ_TIMER) > 8)
            U16(obj + OBJ_TIMER) = 0;
    }
    object_set_frame(obj, stage_frames(0x29F06C, 0xC + I16(obj + OBJ_TIMER) / 3));
    hurt_and_draw(obj, 1);
}

/* Type 0x2A: an enemy shot that starts 0x19 pixels to the right (sound 0x4C), waits two
   frames, then flies right 4 pixels a frame. It hurts X (1 unit). */
void object_2A_slide_cannon_shot(uint32_t obj)
{
    if (!(U8(obj + OBJ_FLAGS) & ON_SCREEN)) {
        U8(obj + OBJ_FLAGS) |= ON_SCREEN | IN_USE;
        U16(obj + OBJ_DAMAGE) = 1;
        I32(obj + OBJ_X) += 0x19;
        U16(obj + OBJ_STEPS) = 2;
        object_set_frame(obj, stage_frames(0x29F0A8, 5));
        ASM(SOUND_PLAY, 0x4C);
    } else if (U16(obj + OBJ_STEPS) == 0) {
        I32(obj + OBJ_X) += 4;
        object_set_frame(obj, stage_frames(0x29F0A8, 6));
    } else
        U16(obj + OBJ_STEPS)--;
    hurt_and_draw(obj, 1);
}

/* Type 0x2B: an enemy shot by its aim (times 7) until it meets the map; then type 0x2C takes
   its place. It hurts X (1 unit). */
void object_2B_ray_trap_ray(uint32_t obj)
{
    if (!(U8(obj + OBJ_FLAGS) & ON_SCREEN)) {
        U8(obj + OBJ_FLAGS) |= ON_SCREEN | IN_USE;
        I32(obj + OBJ_AIM_X) *= 7;
        I32(obj + OBJ_AIM_Y) *= 7;
        I32(obj + OBJ_X) += I32(obj + OBJ_AIM_X);
        I32(obj + OBJ_Y) += I32(obj + OBJ_AIM_Y);
        U16(obj + OBJ_DAMAGE) = 1;
    } else {
        U32(PUSH_X) = U32(obj + OBJ_AIM_X);
        U32(PUSH_Y) = U32(obj + OBJ_AIM_Y);
        uint32_t hit = ASM(LAYER_RENDER, obj, 1, 0);
        I32(obj + OBJ_X) += I32(PUSH_X);
        I32(obj + OBJ_Y) += I32(PUSH_Y);
        if (hit & 0x1C) {
            object_spawn(obj, 0x2C);
            U16(obj + OBJ_FLAGS) = 0;
        }
    }
    object_set_frame(obj, U32(obj + OBJ_FRAME));
    hurt_and_draw(obj, 1);
}

/* Type 0x2C: where type 0x2B met the map: one more move by its aim (as far as the map lets
   it), then four frames, five each. It hurts X (1 unit, as it was). */
void object_2C_ray_trap_ray_end(uint32_t obj)
{
    if (!(U8(obj + OBJ_FLAGS) & ON_SCREEN)) {
        U8(obj + OBJ_FLAGS) |= ON_SCREEN | IN_USE;
        object_set_frame(obj, stage_frames(0x29F0AC, 7));
        U32(PUSH_X) = U32(obj + OBJ_AIM_X);
        U32(PUSH_Y) = U32(obj + OBJ_AIM_Y);
        ASM(LAYER_RENDER, obj, 1, 0);
        I32(obj + OBJ_X) += I32(PUSH_X);
        I32(obj + OBJ_Y) += I32(PUSH_Y);
        object_set_frame(obj, stage_frames(0x29F0AC, 7));
        U16(obj + OBJ_STEPS) = 0;
    } else {
        U16(obj + OBJ_STEPS)++;
        if (I16(obj + OBJ_STEPS) >= 0x14)
            U16(obj + OBJ_FLAGS) = 0;
        U32(obj + OBJ_FRAME) = stage_frames(0x29F0AC, 7 + I16(obj + OBJ_STEPS) / 5);
        object_set_frame(obj, U32(obj + OBJ_FRAME));
    }
    hurt_and_draw(obj, 1);
}

void object_2D_cart_landing(uint32_t obj) { effect_run(obj, -1, OBJ_STEPS, stage_frames(0x29F0E4, 3), 2, 8, 1, 0); }

/* Type 0x31: three frames, four each (set up the frame it starts, shown from the next). */
void object_31_octopus_missile_puff(uint32_t obj)
{
    if (!(U8(obj + OBJ_FLAGS) & ON_SCREEN)) {
        U8(obj + OBJ_FLAGS) |= ON_SCREEN | IN_USE;
        U16(obj + OBJ_STEPS) = 0;
    } else {
        int32_t f = I16(obj + OBJ_STEPS) >> 2;
        U16(obj + OBJ_STEPS)++;
        object_set_frame(obj, stage_frames(0x29F144, 0x3A + f));
        if (I16(obj + OBJ_STEPS) > 0xB)
            U16(obj + OBJ_FLAGS) = 0;
    }
    draw_if_on(obj, 2);
}

/* Type 0x32: an enemy shot by its aim, mirrored when it faces left, while it has hits left.
   It hurts X (2 units). */
void object_32_sea_attacker_missile(uint32_t obj)
{
    if (!(U8(obj + OBJ_FLAGS) & ON_SCREEN)) {
        U8(obj + OBJ_FLAGS) |= ON_SCREEN | IN_USE | 2;
        U16(obj + OBJ_WEAPON) = 1;
        U16(obj + 0x15) = 1;
        U16(obj + OBJ_DAMAGE) = 2;
        object_set_frame(obj, stage_frames(0x29F144, 0x56));
    } else if (I16(obj + 0x15) > 0) {
        I32(obj + OBJ_X) += (U8(obj + OBJ_FACING) & 0x80) ? -I32(obj + OBJ_AIM_X)
                                                          : I32(obj + OBJ_AIM_X);
        I32(obj + OBJ_Y) += I32(obj + OBJ_AIM_Y);
        object_set_frame(obj, stage_frames(0x29F144, 0x56));
    } else
        U16(obj + OBJ_FLAGS) = 0;
    hurt_and_draw(obj, 2);
}

/* Type 0x36: nothing. */
void object_36_nothing(uint32_t obj) { (void)obj; }

/* Types 0x37 to 0x39: enemy pieces that hurt X (2 units): 0x37 falls 8 pixels a frame (its
   frame the stage's), 0x38 and 0x39 move by their aim. */
static void hurting_piece(uint32_t obj, uint32_t first_frame, int falls)
{
    if (!(U8(obj + OBJ_FLAGS) & ON_SCREEN)) {
        U8(obj + OBJ_FLAGS) |= ON_SCREEN | IN_USE;
        object_set_frame(obj, first_frame);
        U16(obj + OBJ_DAMAGE) = 2;
    } else {
        if (falls)
            I32(obj + OBJ_Y) += 8;
        else {
            I32(obj + OBJ_X) += I32(obj + OBJ_AIM_X);
            I32(obj + OBJ_Y) += I32(obj + OBJ_AIM_Y);
        }
        object_set_frame(obj, U32(obj + OBJ_FRAME));
        object_hurt_player(obj);
    }
    draw_if_on(obj, 1);
}

void object_37_chameleon_ceiling_spike(uint32_t obj) { hurting_piece(obj, stage_frames(0x29F020, 0x2D), 1); }
void object_38_chameleon_dart(uint32_t obj) { hurting_piece(obj, U32(obj + OBJ_FRAME), 0); }
void object_39_scrap_robo_shot(uint32_t obj) { hurting_piece(obj, U32(obj + OBJ_FRAME), 0); }

/* Type 0x3A: moves down by its aim's y for as many frames as its aim's x. */
void object_3A_factory_fire_spark(uint32_t obj)
{
    if (!(U8(obj + OBJ_FLAGS) & ON_SCREEN)) {
        U8(obj + OBJ_FLAGS) |= ON_SCREEN | IN_USE;
        object_set_frame(obj, U32(obj + OBJ_FRAME));
    } else {
        I32(obj + OBJ_Y) += I32(obj + OBJ_AIM_Y);
        object_set_frame(obj, U32(obj + OBJ_FRAME));
        I32(obj + OBJ_AIM_X)--;
        if (I32(obj + OBJ_AIM_X) <= 0)
            U16(obj + OBJ_FLAGS) = 0;
    }
    draw_if_on(obj, 1);
}

/* Type 0x3B: thrown by its aim, moving and falling every other frame, until it's back below
   where it started (kept at +8). */
void object_3B_factory_fire_piece(uint32_t obj)
{
    if (!(U8(obj + OBJ_FLAGS) & ON_SCREEN)) {
        U8(obj + OBJ_FLAGS) |= ON_SCREEN | IN_USE;
        object_set_frame(obj, U32(obj + OBJ_FRAME));
        U32(obj + OBJ_START_Y) = U32(obj + OBJ_Y);
        U16(obj + OBJ_STEPS) = 0;
    } else {
        U16(obj + OBJ_STEPS)++;
        if (I16(obj + OBJ_STEPS) % 2) {
            I32(obj + OBJ_X) += I32(obj + OBJ_AIM_X);
            I32(obj + OBJ_Y) += I32(obj + OBJ_AIM_Y);
            I32(obj + OBJ_AIM_Y)++;
        }
        object_set_frame(obj, U32(obj + OBJ_FRAME));
        if (I32(obj + OBJ_Y) > I32(obj + OBJ_START_Y))
            U16(obj + OBJ_FLAGS) = 0;
    }
    draw_if_on(obj, 1);
}

/* Type 0x3C: rises a pixel a frame, with sound 0x5C: four frames, five each. */
void object_3C_lava_steam(uint32_t obj)
{
    if (!(U8(obj + OBJ_FLAGS) & ON_SCREEN)) {
        U8(obj + OBJ_FLAGS) |= ON_SCREEN | IN_USE;
        object_set_frame(obj, stage_frames(0x29F0F0, 9));
        U16(obj + OBJ_STEPS) = 0;
        ASM(SOUND_PLAY, 0x5C);
    } else {
        I32(obj + OBJ_Y)--;
        object_set_frame(obj, stage_frames(0x29F0F0, 9 + I16(obj + OBJ_STEPS) / 5));
        U16(obj + OBJ_STEPS)++;
        if (I16(obj + OBJ_STEPS) >= 0x14)
            U16(obj + OBJ_FLAGS) = 0;
    }
    draw_if_on(obj, 1);
}

/* Type 0x3D: an enemy shot by its aim's x, mirrored when it faces left; three frames, two
   each. It hurts X (2 units). */
void object_3D_armadillo_shot(uint32_t obj)
{
    if (!(U8(obj + OBJ_FLAGS) & ON_SCREEN)) {
        U8(obj + OBJ_FLAGS) |= ON_SCREEN | IN_USE;
        U16(obj + OBJ_STEPS) = 0;
        U16(obj + OBJ_DAMAGE) = 2;
        object_set_frame(obj, stage_frames(0x29F0F8, 0x1E));
    } else {
        I32(obj + OBJ_X) += (U8(obj + OBJ_FACING) & 0x80) ? -I32(obj + OBJ_AIM_X)
                                                          : I32(obj + OBJ_AIM_X);
        int32_t f = I16(obj + OBJ_STEPS) >> 1;
        U16(obj + OBJ_STEPS)++;
        object_set_frame(obj, stage_frames(0x29F0F8, 0x1E + f));
        if (I16(obj + OBJ_STEPS) > 5)
            U16(obj + OBJ_STEPS) = 0;
    }
    hurt_and_draw(obj, 2);
}

/* Type 0x3E: drifts in a zigzag for 60 to 109 frames (by rand): every fourth frame it moves
   along an 8-step loop (2 or 5 pixels across, right for the first four steps and left for the
   rest, sinking 0 to 3; facing left on steps 3 to 6), its frame from ZIGZAG_FRAMES. The loop
   always has a step 0-7 here: its count stays above 0. */
void object_3E_leaf(uint32_t obj)
{
    static const int8_t across[4] = {2, 5, 5, 2}, sink[4] = {0, 3, 2, 1};
    if (!(U8(obj + OBJ_FLAGS) & ON_SCREEN)) {
        U8(obj + OBJ_FLAGS) |= ON_SCREEN | IN_USE;
        object_set_frame(obj, stage_frames(0x29F0C8, 0));
        U16(obj + OBJ_STEPS) = (uint16_t)((int32_t)ASM0(RAND) % 0x32 + 0x3C);
        U16(obj + OBJ_TIMER) = 0;
        draw_if_on(obj, 1);
        return;
    }
    int32_t steps = I16(obj + OBJ_STEPS);
    if (steps % 4 == 0) {
        U16(obj + OBJ_TIMER)++;
        int32_t c = steps / 3 % 8;
        int32_t q = c % 4;
        if (q < 0)
            q = 0;                  /* not reached: the original's distance is unset there */
        I32(obj + OBJ_Y) += sink[q];
        I32(obj + OBJ_X) += c >= 4 ? -across[q] : across[q];
        if (c >= 3 && c <= 6)
            U8(obj + OBJ_FACING) |= 0x80;
        else
            U8(obj + OBJ_FACING) &= 0x7F;
        object_set_frame(obj, stage_frames(0x29F0C8, I32(ZIGZAG_FRAMES + c * 4)));
    }
    U16(obj + OBJ_STEPS)--;
    if (I16(obj + OBJ_STEPS) <= 0)
        U16(obj + OBJ_FLAGS) = 0;
    draw_if_on(obj, 1);
}

/* Type 0x3F: an enemy shot that stays put (a pixel aside to start, by BELT_LEFT) for as many
   frames as its aim's x, three frames in turn, two each. It hurts X (2 units). */
void object_3F_oil_flame(uint32_t obj)
{
    if (!(U8(obj + OBJ_FLAGS) & ON_SCREEN)) {
        U8(obj + OBJ_FLAGS) |= ON_SCREEN | IN_USE;
        U16(obj + OBJ_DAMAGE) = 2;
        U16(obj + OBJ_STEPS) = 0;
        I32(obj + OBJ_X) += U32(BELT_LEFT) ? -1 : 1;
        object_set_frame(obj, stage_frames(0x29F0D4, 0x2B));
    } else {
        object_set_frame(obj, stage_frames(0x29F0D4, 0x23 + 8 + (I16(obj + OBJ_STEPS) >> 1) % 3));
        U16(obj + OBJ_STEPS)++;
        if (--I32(obj + OBJ_AIM_X) == 0)
            U16(obj + OBJ_FLAGS) = 0;
    }
    hurt_and_draw(obj, 1);
}

/* Types 0x33 and 0x34: marked to break (flags 0x10) when the map's walls stop them, or they
   meet an enemy of type 0x47. */
static void hit_walls_and_47s(uint32_t obj)
{
    if (U8(LAST_MAP_HIT) & 0x18)
        U8(obj + OBJ_FLAGS) |= 0x10;
    for (int32_t i = 0; i < I32(ENEMY_COUNT); i++) {
        uint32_t e = ENEMIES + i * OBJ_SIZE;
        if (U32(e + OBJ_TYPE) == 0x47 && (U8(e + OBJ_FLAGS) & ON_SCREEN)
            && (hitbox_collide(obj, e) & 0xFFFF))
            U8(obj + OBJ_FLAGS) |= 0x10;
    }
}

/* Breaking: gone, and four pieces (type 1, thrown up and aside), with sound 0x27. The pieces
   are spawned from an object on the stack, as in the original. */
static void break_shot(uint32_t obj)
{
    static const int8_t ax[4] = {-8, 8, -4, 4}, ay[4] = {-4, -4, 0, 0};
    U16(obj + OBJ_FLAGS) = 0;
    U16(obj + OBJ_STATE) = 0;
    uint32_t tmp = LOCALS(0xD0);         /* where the original's is */
    U32(tmp + OBJ_X) = U32(obj + OBJ_X);
    U32(tmp + OBJ_Y) = U32(obj + OBJ_Y);
    U8(tmp + OBJ_FACING) = 0;
    U32(tmp + OBJ_FRAME) = stage_frames(0x29F0F4, 0x1C);
    for (int i = 0; i < 4; i++) {
        I32(tmp + OBJ_AIM_X) = ax[i];
        I32(tmp + OBJ_AIM_Y) = ay[i];
        object_spawn(tmp, 1);
    }
    FREE(0xD0);
    ASM(SOUND_PLAY, 0x27);
}

/* Type 0x34: an enemy shot flying 12 pixels a frame the way it faces, until it meets a wall
   or an enemy of type 0x47; then it breaks. It hurts X (2 units). */
void object_34_penguin_ice_flying(uint32_t obj)
{
    I32(PROBE_DY) = -0x20;
    I32(PROBE_H) = 0x20;
    if (!(U8(obj + OBJ_FLAGS) & ON_SCREEN)) {
        U8(obj + OBJ_FLAGS) |= ON_SCREEN | IN_USE | 2;
        U16(obj + OBJ_WEAPON) = 0;
        U16(obj + 0x15) = 1;
        U16(obj + OBJ_DAMAGE) = 2;
        object_set_frame(obj, stage_frames(0x29F0F4, 0x11));
    } else if (!(U8(obj + OBJ_FLAGS) & 0x10)) {
        I32(PUSH_X) = (U8(obj + OBJ_FACING) & 0x80) ? -0xC : 0xC;
        U16(LAST_MAP_HIT) = (uint16_t)ASM(LAYER_RENDER, obj, 1, 0);
        I32(obj + OBJ_X) += I32(PUSH_X);
        I32(obj + OBJ_Y) += I32(PUSH_Y);
        object_set_frame(obj, stage_frames(0x29F0F4, 0x11));
        hit_walls_and_47s(obj);
    } else
        break_shot(obj);
    hurt_and_draw(obj, 2);
}

/* Type 0x35: an enemy shot by its aim's x, mirrored when it faces left, for 0x1F frames; four
   frames, two each. Touching X, it freezes him (his state 0x10). */
void object_35_penguin_breath(uint32_t obj)
{
    if (!(U8(obj + OBJ_FLAGS) & ON_SCREEN)) {
        U8(obj + OBJ_FLAGS) |= ON_SCREEN | IN_USE;
        U16(obj + OBJ_STEPS) = 0;
        U16(obj + OBJ_TIMER) = 0x1E;
        object_set_frame(obj, stage_frames(0x29F0F4, 0x18));
    } else {
        I32(obj + OBJ_X) += (U8(obj + OBJ_FACING) & 0x80) ? -I32(obj + OBJ_AIM_X)
                                                          : I32(obj + OBJ_AIM_X);
        int32_t f = I16(obj + OBJ_STEPS) >> 1;
        U16(obj + OBJ_STEPS)++;
        object_set_frame(obj, stage_frames(0x29F0F4, 0x18 + f));
        if (I16(obj + OBJ_STEPS) > 7)
            U16(obj + OBJ_STEPS) = 0;
        if (U16(obj + OBJ_TIMER)-- == 0) {
            U16(obj + OBJ_FLAGS) = 0;
            U16(obj + OBJ_STATE) = 0;
        }
        if (hitbox_collide(PLAYER, obj) & 0xFFFF)
            U32(PLAYER + OBJ_TYPE) = 0x10;
    }
    draw_if_on(obj, 1);
}

/* Type 0x33: as type 0x34, but bouncing: a hop up and forward, then it falls (the map's
   collision with gravity) until it lands and hops again, 4 up. It hurts X (2 units). */
void object_33_penguin_ice_bouncing(uint32_t obj)
{
    I32(PROBE_DY) = -0x20;
    I32(PROBE_H) = 0x20;
    if (!(U8(obj + OBJ_FLAGS) & ON_SCREEN)) {
        U8(obj + OBJ_FLAGS) |= ON_SCREEN | IN_USE | 2;
        U16(obj + OBJ_STATE) = 0;
        U8(obj + OBJ_STATE) |= 1;
        U16(obj + OBJ_WEAPON) = 0;
        U16(obj + 0x15) = 1;
        U16(obj + OBJ_DAMAGE) = 2;
        object_set_frame(obj, stage_frames(0x29F0F4, 0x11));
    } else if (U8(obj + OBJ_FLAGS) & 0x10)
        break_shot(obj);
    else {
        uint8_t state = U8(obj + OBJ_STATE);
        if (state & 1) {
            I32(PUSH_X) = (U8(obj + OBJ_FACING) & 0x80) ? -8 : 8;
            I32(PUSH_Y) = -4;
        }
        U16(LAST_MAP_HIT) = (uint16_t)ASM(LAYER_RENDER, obj, 1, 1);
        I32(obj + OBJ_X) += I32(PUSH_X);
        I32(obj + OBJ_Y) += I32(PUSH_Y);
        object_set_frame(obj, stage_frames(0x29F0F4, 0x11));
        if (state & 1)
            U8(obj + OBJ_STATE) = (U8(obj + OBJ_STATE) & ~3) | 2;
        else if ((state & 2) && (U8(LAST_MAP_HIT) & 4)) {
            U8(obj + OBJ_STATE) &= ~2;
            I32(obj + OBJ_SPEED_Y) = -4;
        }
        hit_walls_and_47s(obj);
    }
    hurt_and_draw(obj, 1);
}

/* Type 0x30: a homing missile. Of 16 directions (AIM_DIRECTIONS), it turns one at a time
   towards X every 5 frames, the shorter way round, and speeds up a pixel each time it holds
   its heading, up to 0x20; its frame by its direction and facing (MISSILE_FRAMES). It spawns
   type 0x31 at its start. It hurts X (2 units). Its aim's x is its direction, its aim's y its
   speed, its steps its last direction. */
void object_30_octopus_missile(uint32_t obj)
{
    int starting = !(U8(obj + OBJ_FLAGS) & ON_SCREEN);
    if (starting) {
        U8(obj + OBJ_FLAGS) |= ON_SCREEN | IN_USE | 2;
        U16(obj + OBJ_TIMER) = 4;
        U16(obj + OBJ_STEPS) = 0;
        U32(obj + OBJ_AIM_Y) = 1;
        U16(obj + OBJ_WEAPON) = 1;
        U16(obj + 0x15) = 1;
        U16(obj + OBJ_DAMAGE) = 2;
    } else if (I16(obj + 0x15) <= 0) {
        U16(obj + OBJ_FLAGS) = 0;
        return;
    } else {
        if (I32(obj + OBJ_AIM_Y) < 0x20 && U16(obj + OBJ_TIMER)-- == 0) {
            int16_t dir = I16(obj + OBJ_AIM_X), speed = I16(obj + OBJ_AIM_Y);
            uint16_t last = U16(obj + OBJ_STEPS);
            uint32_t want = object_aim_dir(obj, I32(PLAYER + OBJ_X), I32(PLAYER + OBJ_Y));
            I32(obj + OBJ_AIM_X) = dir;
            I32(obj + OBJ_AIM_Y) = speed;
            U16(obj + OBJ_STEPS) = last;
            U16(obj + OBJ_TIMER) = 4;
            int16_t to = (int16_t)(want - 1);
            if (dir != to) {
                if (to > dir)
                    to = (int16_t)(to - 0x10);
                if ((int32_t)dir - to >= 8)
                    I32(obj + OBJ_AIM_X)++;
                else
                    I32(obj + OBJ_AIM_X)--;
            }
            if (I32(obj + OBJ_AIM_X) > 0xF)
                I32(obj + OBJ_AIM_X) -= 0x10;
            if (I32(obj + OBJ_AIM_X) < 0)
                I32(obj + OBJ_AIM_X) += 0x10;
            if (I16(obj + OBJ_STEPS) == I32(obj + OBJ_AIM_X))
                I32(obj + OBJ_AIM_Y)++;
        }
        U16(obj + OBJ_STEPS) = U16(obj + OBJ_AIM_X);
        int32_t d = I16(obj + OBJ_AIM_X);
        I32(obj + OBJ_X) += I32(AIM_DIRECTIONS + d * 8) * I32(obj + OBJ_AIM_Y);
        I32(obj + OBJ_Y) += I32(AIM_DIRECTIONS + 4 + d * 8) * I32(obj + OBJ_AIM_Y);
    }
    uint32_t table = (U8(obj + OBJ_FACING) & 0x80) ? MISSILE_FRAMES_LEFT : MISSILE_FRAMES;
    object_set_frame(obj, stage_frames(0x29F144, 0x2C + U16(table + I32(obj + OBJ_AIM_X) * 2)));
    if (starting)
        object_spawn(obj, 0x31);
    hurt_and_draw(obj, 2);
}

/* Type 0x14: a grenade lobbed at X: 11 up, and across an eleventh of the way to him, plus
   the rest as a fraction (1/256ths, carried in GRENADE_CARRY: a pixel more each time it
   overflows); then it falls (the map's collision with gravity), its x speed running down by
   0x10 a frame. Landing or hitting X it explodes (type 0x1F, its damage 4). Sound 0x41. */
void object_14_tortoise_grenade(uint32_t obj)
{
    I32(PROBE_H) = 0x20;
    I32(PROBE_DY) = -0x20;
    I32(PROBE_W) = 0x20;
    I32(PROBE_DX) = -0x20;
    if (!(U8(obj + OBJ_FLAGS) & ON_SCREEN)) {
        U8(obj + OBJ_FLAGS) |= ON_SCREEN | IN_USE | 2;
        U16(obj + OBJ_STEPS) = 0;
        U16(obj + OBJ_WEAPON) = 3;
        U16(obj + 0x15) = 2;
        U16(obj + OBJ_DAMAGE) = 4;
        object_set_frame(obj, stage_frames(0x29F034, 8));
        int32_t px = I32(PLAYER + OBJ_X), ox = I32(obj + OBJ_X);
        int8_t dir = px < ox ? -1 : px > ox ? 1 : 0;
        I8(obj + GRENADE_DIR) = dir;
        if (dir) {
            int32_t d = px - ox < 0 ? ox - px : px - ox;
            U8(obj + GRENADE_FRACTION) = (uint8_t)((uint16_t)((d % 0xB) << 8) / d);
        } else
            U8(obj + GRENADE_FRACTION) = 0;
        U8(obj + GRENADE_CARRY) = 0;
        I32(PUSH_X) = (px - ox) / 0xB;
        I32(PUSH_Y) = -0xB;
        ASM(LAYER_RENDER, obj, 1, 1);
        I32(obj + OBJ_X) += I32(PUSH_X);
        I32(obj + OBJ_Y) += I32(PUSH_Y);
        object_set_frame(obj, stage_frames(0x29F034, 8));
        ASM(SOUND_PLAY, 0x41);
    } else if (MENDS && I16(obj + 0x15) <= 0) {     /* shot down, as type 0x62 can be */
        U16(obj + OBJ_FLAGS) = 0;
        return;
    } else {
        int falling = I32(obj + OBJ_SPEED_Y) >= 0;
        if (falling) {
            int32_t sx = I32(obj + OBJ_SPEED_X);
            if (sx < 0) {
                sx += 0x10;
                if (sx > 0)
                    sx = 0;
            } else if (sx > 0) {
                sx -= 0x10;
                if (sx < 0)
                    sx = 0;
            }
            I32(obj + OBJ_SPEED_X) = sx;
            I32(PROBE_W) = 2;
        }
        U16(LAST_MAP_HIT) = (uint16_t)ASM(LAYER_RENDER, obj, 1, 1);
        I32(obj + OBJ_X) += I32(PUSH_X);
        I32(obj + OBJ_Y) += I32(PUSH_Y);
        if (I32(obj + OBJ_SPEED_X) != 0) {
            uint32_t sum = U8(obj + GRENADE_CARRY) + U8(obj + GRENADE_FRACTION);
            U8(obj + GRENADE_CARRY) = (uint8_t)sum;
            if (sum >> 8)
                I32(obj + OBJ_X) += I8(obj + GRENADE_DIR);
        }
        int32_t f = 8;
        if (I32(obj + OBJ_SPEED_Y) >= 0) {
            if (I16(obj + OBJ_STEPS) < 7)
                f += I16(obj + OBJ_STEPS)++ >> 2;
            else
                f = 0xA;
        }
        object_set_frame(obj, stage_frames(0x29F034, f));
        if ((U8(LAST_MAP_HIT) & 4) || (object_hurt_player(obj) & 0xFFFF)) {
            U16(obj + OBJ_FLAGS) = 0;
            I32(obj + OBJ_AIM_X) = I16(obj + OBJ_DAMAGE);
            object_spawn(obj, 0x1F);
        }
    }
    if (object_despawn_off(obj, 0) & 0xFFFF)
        U16(obj + OBJ_FLAGS) = 0;
    if (U8(obj + OBJ_FLAGS) & ON_SCREEN)
        sprite_list_1(U32(CAMERA_X), U32(CAMERA_Y), obj, U32(obj + OBJ_FRAME));
}

/* Type 0x24: falls 6 pixels a frame for 10 frames, flipping between two frames every two. */
void object_24_capsule_drop_2(uint32_t obj)
{
    if (!(U8(obj + OBJ_FLAGS) & ON_SCREEN)) {
        U8(obj + OBJ_FLAGS) |= ON_SCREEN | IN_USE;
        U16(obj + OBJ_STEPS) = 0;
        object_set_frame(obj, stage_frames(0x29F10C, 0x1A));
    } else {
        object_set_frame(obj, stage_frames(0x29F10C, 0x1A + ((I16(obj + OBJ_STEPS) >> 1) & 1)));
        I32(obj + OBJ_Y) += 6;
        object_set_frame(obj, U32(obj + OBJ_FRAME));
        U16(obj + OBJ_STEPS)++;
        if (I16(obj + OBJ_STEPS) > 9)
            U16(obj + OBJ_FLAGS) = 0;
    }
    draw_if_on(obj, 2);
}
