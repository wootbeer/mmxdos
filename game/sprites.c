/* The sprite lists: each frame, the objects to draw, by priority. */
#include "mmx.h"

#define SPRITE_SETUP    0x034C48    /* still the original's: (x, y, obj, frame, entry) */
#define SPRITE_ENTRY    0x22

/* Adds an object's frame to a list, if there's room and sprite_setup takes it: 1 if added.
   The list keeps its count and the most it has held. */
static uint32_t sprite_list(uint32_t count, int32_t room, uint32_t table, uint32_t most,
                            uint32_t x, uint32_t y, uint32_t obj, uint32_t frame)
{
    if (I32(count) >= room)
        return 0;
    if (!(ASM(SPRITE_SETUP, x, y, obj, frame, table + I32(count) * SPRITE_ENTRY) & 0xFFFF))
        return 0;
    I32(count)++;
    if (I32(most) < I32(count))
        I32(most) = I32(count);
    return 1;
}

uint32_t sprite_list_0(uint32_t x, uint32_t y, uint32_t obj, uint32_t frame)
{
    return sprite_list(0x29F004, 0x10, 0x247390, 0x082AA4, x, y, obj, frame);
}

uint32_t sprite_list_1(uint32_t x, uint32_t y, uint32_t obj, uint32_t frame)
{
    return sprite_list(0x29F000, 0x38, 0x2475B0, 0x082AA8, x, y, obj, frame);
}

uint32_t sprite_list_2(uint32_t x, uint32_t y, uint32_t obj, uint32_t frame)
{
    return sprite_list(0x29EFF8, 0x38, 0x247D20, 0x082AB0, x, y, obj, frame);
}

uint32_t sprite_list_3(uint32_t x, uint32_t y, uint32_t obj, uint32_t frame)
{
    return sprite_list(0x29EFFC, 0x60, 0x1D83E8, 0x082AB4, x, y, obj, frame);
}

/* Draws an object this frame: its frame into the sprite list of this priority (0 to 3).
   When the list is full the object is dropped (its flags cleared). */
void object_draw(uint32_t obj, uint32_t priority)
{
    static uint32_t (*const list[4])(uint32_t, uint32_t, uint32_t, uint32_t) = {
        sprite_list_0, sprite_list_1, sprite_list_2, sprite_list_3 };
    uint16_t p = (uint16_t)priority;
    if (p > 3)
        return;
    if (!(list[p](U32(CAMERA_X), U32(CAMERA_Y), obj, U32(obj + OBJ_FRAME)) & 0xFFFF))
        U16(obj + OBJ_FLAGS) = 0;
}

/* One sprite of its own, outside the lists (at 0x248490): 1 if sprite_setup took the frame.
   SPRITE_SINGLE_SET says whether it's to be drawn. */
uint32_t sprite_single(uint32_t x, uint32_t y, uint32_t obj, uint32_t frame)
{
    uint32_t taken = (ASM(SPRITE_SETUP, x, y, obj, frame, SPRITE_SINGLE) & 0xFFFF) != 0;
    U32(SPRITE_SINGLE_SET) = taken;
    return taken;
}
