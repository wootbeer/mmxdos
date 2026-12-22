/* Small effect objects: a routine per type, run each frame for each object of the type. On its
   first frame (not yet on screen) an object sets itself up; then it moves or plays its frames,
   and draws itself while it's on screen. */
#include "mmx.h"

#define FRAME_SIZE      0x58
#define EFFECT_SET      0x29F168    /* the stage's first effect frame, in FRAME_SIZE units */
#define EFFECT_FRAMES   0x28A1C8

static void draw_if_on(uint32_t obj, uint32_t priority)
{
    if (U8(obj + OBJ_FLAGS) & ON_SCREEN)
        object_draw(obj, priority);
}

/* Type 1: thrown, with its aim as its speed; then it falls, and its x speed runs down to 0. */
void type_01_update(uint32_t obj)
{
    U32(PUSH_X) = 0;
    U32(PUSH_Y) = 0;
    if (!(U8(obj + OBJ_FLAGS) & ON_SCREEN)) {
        U8(obj + OBJ_FLAGS) |= ON_SCREEN | IN_USE;
        U32(obj + OBJ_TYPE) = 1;
        U32(obj + OBJ_SPEED_X) = U32(obj + OBJ_AIM_X);
        U32(obj + OBJ_SPEED_Y) = U32(obj + OBJ_AIM_Y);
    } else {
        I32(obj + OBJ_SPEED_Y)++;
        if (I32(obj + OBJ_SPEED_X) > 0)
            I32(obj + OBJ_SPEED_X)--;
        else if (I32(obj + OBJ_SPEED_X) < 0)
            I32(obj + OBJ_SPEED_X)++;
        I32(obj + OBJ_X) += I32(obj + OBJ_SPEED_X);
        I32(obj + OBJ_Y) += I32(obj + OBJ_SPEED_Y);
    }
    object_set_frame(obj, U32(obj + OBJ_FRAME));
    draw_if_on(obj, 1);
}

/* Type 4: 0x18 frames, four each, moving by its aim every other pair of frames; then gone. */
void type_04_update(uint32_t obj)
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

/* Types 6 and 7: the stage's effect frames from EFFECT_SET + first, each shown for (shift + 1)
   frames, `count` frames in all; then gone. */
static void effect(uint32_t obj, uint32_t type, int32_t first, int shift, int16_t count)
{
    int32_t base = I32(EFFECT_SET) + first;
    if (!(U8(obj + OBJ_FLAGS) & ON_SCREEN)) {
        U8(obj + OBJ_FLAGS) |= ON_SCREEN | IN_USE;
        U32(obj + OBJ_TYPE) = type;
        U16(obj + OBJ_STEPS) = 0;
        object_set_frame(obj, EFFECT_FRAMES + base * FRAME_SIZE);
    } else {
        object_set_frame(obj, EFFECT_FRAMES + (base + (I16(obj + OBJ_STEPS) >> shift)) * FRAME_SIZE);
        U16(obj + OBJ_STEPS)++;
        if (I16(obj + OBJ_STEPS) >= count)
            U16(obj + OBJ_FLAGS) = 0;
    }
    draw_if_on(obj, 1);
}

void type_06_update(uint32_t obj) { effect(obj, 6, 0x0A, 1, 8); }
void type_07_update(uint32_t obj) { effect(obj, 7, 0x0F, 0, 4); }

/* A piece that rides on the object after it (or, flagged 0x19 bit 1, drifts up and left until
   it's above the screen), flipping between two of the stage's effect frames, with sound 0x32
   every fourth frame. Off unless flags bit 8. */
void effect_rider_update(uint32_t obj)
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
    U16(obj + OBJ_GIVE)--;
}
