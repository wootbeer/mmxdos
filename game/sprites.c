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

/* The list for the status display (the meters). */
uint32_t sprite_list_4(uint32_t x, uint32_t y, uint32_t obj, uint32_t frame)
{
    return sprite_list(0x29F008, 0x60, 0x2466D0, 0x082AB8, x, y, obj, frame);
}

/* A meter (an energy bar) at (x, y) on the screen: its cap `max` 2-pixel units up, its icon
   (`frame`) at the bottom, and `units` segments from there up. With x past 0xA0 it's only
   noted (METER_*), to be drawn elsewhere. The original builds an object on its stack to draw
   the pieces with; so does this. */
void meter_draw(int32_t x, int32_t y, int32_t units, int32_t max, uint32_t frame)
{
    if (x > 0xA0) {
        U32(METER_NOTED) = 1;
        U32(METER_X) = x;
        U32(METER_Y) = y;
        U32(METER_UNITS) = units;
        return;
    }
    uint32_t obj = LOCALS(0xC8);            /* where the original's is: 0xC0 below its frame */
    uint32_t cx = U32(CAMERA_X), cy = U32(CAMERA_Y);
    I32(obj + OBJ_X) = (int32_t)cx + x;
    I32(obj + OBJ_Y) = (int32_t)cy + y - (max * 2 - 0x20);
    U8(obj + OBJ_FACING) = 0;
    object_set_frame(obj, METER_CAP);
    sprite_list_4(cx, cy, obj, U32(obj + OBJ_FRAME));
    I32(obj + OBJ_Y) = (int32_t)cy + y;
    object_set_frame(obj, frame);
    sprite_list_4(cx, cy, obj, U32(obj + OBJ_FRAME));
    object_set_frame(obj, METER_UNIT);
    for (int32_t i = 0; i < units; i++) {
        sprite_list_4(cx, cy, obj, U32(obj + OBJ_FRAME));
        I32(obj + OBJ_Y) -= 2;
    }
    FREE(0xC8);
}
