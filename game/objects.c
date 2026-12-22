/* Objects: frames, hitboxes, movement. */
#include "mmx.h"

/* A frame record holds the hitbox (left, right, top, bottom) and six more boxes, as offsets
 * from the hot spot; this puts them at the object's position, mirrored when it faces left. */
void object_set_frame(uint32_t obj, uint32_t frame)
{
    int32_t x = I32(obj + OBJ_X), y = I32(obj + OBJ_Y);
    U32(obj + OBJ_FRAME) = frame;
    /* tops and bottoms */
    I32(obj + OBJ_TOP)    = y + I32(frame + 0x08);
    I32(obj + OBJ_BOTTOM) = y + I32(frame + 0x0C);
    I32(obj + 0x41) = y + I32(frame + 0x18);
    I32(obj + 0x45) = y + I32(frame + 0x1C);
    I32(obj + 0x4D) = y + I32(frame + 0x24);
    I32(obj + 0x55) = y + I32(frame + 0x2C);
    I32(obj + 0x5D) = y + I32(frame + 0x34);
    I32(obj + 0x65) = y + I32(frame + 0x3C);
    /* lefts and rights: facing left, right becomes left and the offsets change sign */
    if (U8(obj + OBJ_FACING) & FACING_LEFT) {
        I32(obj + OBJ_LEFT)  = x - I32(frame + 0x04);
        I32(obj + OBJ_RIGHT) = x - I32(frame + 0x00);
        I32(obj + 0x39) = x - I32(frame + 0x14);
        I32(obj + 0x3D) = x - I32(frame + 0x10);
        I32(obj + 0x49) = x - I32(frame + 0x20);
        I32(obj + 0x51) = x - I32(frame + 0x28);
        I32(obj + 0x59) = x - I32(frame + 0x30);
        I32(obj + 0x61) = x - I32(frame + 0x38);
    } else {
        I32(obj + OBJ_LEFT)  = x + I32(frame + 0x00);
        I32(obj + OBJ_RIGHT) = x + I32(frame + 0x04);
        I32(obj + 0x39) = x + I32(frame + 0x10);
        I32(obj + 0x3D) = x + I32(frame + 0x14);
        I32(obj + 0x49) = x + I32(frame + 0x20);
        I32(obj + 0x51) = x + I32(frame + 0x28);
        I32(obj + 0x59) = x + I32(frame + 0x30);
        I32(obj + 0x61) = x + I32(frame + 0x38);
    }
}

void object_save_box(uint32_t obj)
{
    U32(obj + OBJ_LAST_TOP)     = U32(obj + OBJ_TOP);
    U32(obj + OBJ_LAST_BOTTOM)  = U32(obj + OBJ_BOTTOM);
    U32(obj + OBJ_LAST_LEFT)    = U32(obj + OBJ_LEFT);
    U32(obj + OBJ_LAST_RIGHT)   = U32(obj + OBJ_RIGHT);
    U32(obj + OBJ_LAST_SPEED_X) = U32(obj + OBJ_SPEED_X);
    U32(obj + OBJ_LAST_SPEED_Y) = U32(obj + OBJ_SPEED_Y);
}

/* Sub-pixel movement: the step is added to a fraction, and the object moves a pixel in its
 * direction each time that carries. */
void object_step(uint32_t obj)
{
    unsigned sum = U8(obj + OBJ_FRAC_X) + U8(obj + OBJ_STEP_X);
    U8(obj + OBJ_FRAC_X) = (uint8_t)sum;
    if (sum > 0xFF)
        I32(obj + OBJ_X) += I8(obj + OBJ_DIR_X);
    sum = U8(obj + OBJ_FRAC_Y) + U8(obj + OBJ_STEP_Y);
    U8(obj + OBJ_FRAC_Y) = (uint8_t)sum;
    if (sum > 0xFF)
        I32(obj + OBJ_Y) += I8(obj + OBJ_DIR_Y);
}

void object_face_player(uint32_t obj)
{
    if (I32(obj + OBJ_X) > I32(PLAYER_X))
        U8(obj + OBJ_FACING) |= FACING_LEFT;
    else
        U8(obj + OBJ_FACING) &= ~FACING_LEFT;
}

/* Whether two hitboxes touch: 2 if they do, with 0x80 when a hits b from behind (b is on the
 * side a isn't facing); how far each would have to move to stop touching goes in
 * HIT_OVERLAP_X/Y. */
uint32_t hitbox_collide(uint32_t a, uint32_t b)
{
    uint8_t flags = 0;
    U8(HIT_FLAGS) = 0;
    if (I32(a + OBJ_LEFT) > I32(b + OBJ_RIGHT) || I32(a + OBJ_RIGHT) < I32(b + OBJ_LEFT) ||
        I32(a + OBJ_TOP) > I32(b + OBJ_BOTTOM) || I32(a + OBJ_BOTTOM) < I32(b + OBJ_TOP))
        return 0;
    if (I32(a + OBJ_X) < I32(b + OBJ_X)) {
        if (U8(a + OBJ_FACING) & FACING_LEFT)
            flags |= 0x80;
        I32(HIT_OVERLAP_X) = I32(b + OBJ_LEFT) - I32(a + OBJ_RIGHT) - 1;
    } else {
        if (!(U8(a + OBJ_FACING) & FACING_LEFT))
            flags |= 0x80;
        I32(HIT_OVERLAP_X) = I32(b + OBJ_RIGHT) - I32(a + OBJ_LEFT) + 1;
    }
    if (I32(a + OBJ_Y) < I32(b + OBJ_Y))
        I32(HIT_OVERLAP_Y) = I32(b + OBJ_TOP) - I32(a + OBJ_BOTTOM);
    else
        I32(HIT_OVERLAP_Y) = I32(b + OBJ_BOTTOM) - I32(a + OBJ_TOP) + 1;
    flags |= 2;
    U8(HIT_FLAGS) = flags;
    return flags;
}

/* Sprite-frame slots are handed out in order while a stage loads; the most ever used is kept. */
void slot_alloc(int32_t count, uint32_t first)
{
    U32(first) = U32(SLOTS_NEXT);
    U32(SLOTS_NEXT) += count;
    if (I32(SLOTS_MOST) < I32(SLOTS_NEXT))
        U32(SLOTS_MOST) = U32(SLOTS_NEXT);
}
