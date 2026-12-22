/* The enemies and their weapons: a routine per object type, run each frame. */
#include "mmx.h"

#define FRAME_SIZE      0x58
#define EFFECT_FRAMES   0x28A1C8
#define ENEMY_SET       0x29F164    /* the stage's first enemy frame, in FRAME_SIZE units */

/* The probe for the map collision (layer_render, still the original's): its size and
   offsets; and no push yet. */
static void set_probe(int32_t w, int32_t dx, int32_t h, int32_t dy)
{
    U32(PROBE_W) = w;
    U32(PROBE_DX) = dx;
    U32(PROBE_H) = h;
    U32(PROBE_DY) = dy;
    U32(PUSH_X) = 0;
    U32(PUSH_Y) = 0;
}

/* The map collision, and the push out of the walls it gives: the sides touched (4 the floor,
   8 and 0x10 the walls). */
static uint32_t fall(uint32_t obj)
{
    uint32_t hit = ASM(LAYER_RENDER, obj, 1, 3);
    I32(obj + OBJ_X) += I32(PUSH_X);
    I32(obj + OBJ_Y) += I32(PUSH_Y);
    return hit;
}

/* A bomb: it falls until it lands (state 2) or meets a wall (state 4, facing away from it),
   flashing, and goes off after 30 frames there (type 0x1F, an explosion, takes over). Gone
   when it falls past the bottom of the screen (state 8). */
void bomb_update(uint32_t obj)
{
    set_probe(6, -0x10, 0x10, -0x10);
    uint8_t state = U8(obj + OBJ_STATE);
    int32_t base = I32(ENEMY_SET) + 6;
    int32_t half = I16(obj + OBJ_STEPS) >> 1;
    if (!(state & 1)) {
        uint8_t hit = (uint8_t)fall(obj);
        if (hit & 0x1C) {
            U8(obj + OBJ_STATE) |= 1;
            if (hit & 4)
                U8(obj + OBJ_STATE) |= 2;
            else {
                U8(obj + OBJ_STATE) |= 4;
                U8(obj + OBJ_FACING) = (hit & 8) ? 0 : 0x80;
            }
        } else if (I32(CAMERA_Y) + 0xC8 < I32(obj + OBJ_Y))
            U8(obj + OBJ_STATE) |= 9;
    } else if (state & 2) {
        fall(obj);
        U32(obj + OBJ_FRAME) = EFFECT_FRAMES + (base + half + 2) * FRAME_SIZE;
        if (U8(obj + OBJ_STEPS) & 1)
            U16(obj + OBJ_TIMER)++;
    } else if (state & 4) {
        U32(obj + OBJ_FRAME) = EFFECT_FRAMES + (base + half + 4) * FRAME_SIZE;
        if (U8(obj + OBJ_STEPS) & 1)
            U16(obj + OBJ_TIMER)++;
    } else if (state & 8) {
        U16(obj + OBJ_STATE) = 0;
        U16(obj + OBJ_FLAGS) = 0;
    } else
        U32(obj + OBJ_FRAME) = EFFECT_FRAMES + (base + half) * FRAME_SIZE;
    if (I16(obj + OBJ_TIMER) >= 0x1E) {
        U16(obj + OBJ_STATE) = 0;
        U16(obj + OBJ_FLAGS) = 0;
        U32(obj + OBJ_AIM_X) = 1;
        object_spawn(obj, 0x1F);
    }
    U16(obj + OBJ_STEPS)++;
    if (I16(obj + OBJ_STEPS) > 3)
        U16(obj + OBJ_STEPS) = 0;
    object_set_frame(obj, U32(obj + OBJ_FRAME));
}

/* A group of parts run by an animation script (types 0x14 on: a script each, ANIM_SCRIPTS).
   It waits until its spot comes into view (and sets the stage's palette band for its type);
   then each frame anim_run (still the original's) steps the script, and the commands it leaves
   (ANIM_CMD, with ANIM_PART, ANIM_FRAME and ANIM_DX) move or change one part, until a command
   without the 0x8000 bit. */
void scripted_group_update(uint32_t obj)
{
    int32_t kind = (int32_t)U32(obj + OBJ_TYPE) - 0x14;
    if (!(U8(obj + OBJ_FLAGS) & ON_SCREEN)) {
        if (!(spawn_in_view(obj) & 0xFFFF))
            return;
        uint32_t type = U32(obj + OBJ_TYPE);
        U32(PALETTE_TYPE) = type;
        palette_set_band(U16(TYPE_BANDS + type * 4), U16(TYPE_BANDS + 2 + type * 4));
        U8(obj + OBJ_FLAGS) |= ON_SCREEN;
        U32(obj + OBJ_ANIM_STEP) = 0;
        return;
    }
    uint32_t script = ANIM_SCRIPTS + kind * ANIM_SCRIPT_SIZE;
    do {
        ASM(ANIM_RUN, script, obj);
        uint32_t part = obj + I16(ANIM_PART) * OBJ_SIZE;
        uint32_t frame = EFFECT_FRAMES + (I16(ANIM_FRAME) + I32(U32(FRAME_SET_PTR))) * FRAME_SIZE;
        switch ((uint16_t)((U16(ANIM_CMD) & 0x7FFF) - 1)) {
        case 0:
            I32(part + OBJ_X) -= I16(ANIM_DX);
            object_set_frame(part, frame);
            break;
        case 1:
            I32(part + OBJ_Y)--;
            object_set_frame(part, frame);
            break;
        case 2:
            I32(part + OBJ_Y)++;
            object_set_frame(part, frame);
            break;
        case 3:
            I32(part + OBJ_X) -= I16(ANIM_DX);
            I32(part + OBJ_Y)--;
            object_set_frame(part, frame);
            if (kind == 2) {
                U32(part + OBJ_AIM_X) = 2;
                U32(part + OBJ_AIM_Y) = (uint32_t)-6;
                object_spawn(part, 4);
            }
            break;
        case 4:
            I32(part + OBJ_X) -= I16(ANIM_DX);
            I32(part + OBJ_Y)++;
            object_set_frame(part, frame);
            break;
        case 5:
            U8(part + OBJ_FLAGS2) |= 0x40;
            break;
        case 6: {
            U8(part + OBJ_FLAGS) |= ON_SCREEN | 8;
            uint32_t step = U32(obj + OBJ_ANIM_STEP);
            object_reset(part, obj, U32(obj + OBJ_TYPE), frame, 0);
            U32(obj + OBJ_ANIM_STEP) = step;
            break;
        }
        case 7:
            object_despawn_off(part, obj);
            break;
        }
    } while (U8(ANIM_CMD + 1) & 0x80);
}
