/* Made by tools/port_c.py from match/sprite.c, which has the comments: not to be edited. */
#include "engine.h"

uint32_t e_sprite_list_extra(uint32_t p0, uint32_t p1, uint32_t obj, uint32_t frame)
{
    int32_t camera_x = (int32_t)p0;
    int32_t camera_y = (int32_t)p1;
    int32_t added = 0;
    added = 0;
    if ((I32(0x29EFF4) < 15) && (int16_t)CALL(0x34C48 /* sprite_setup */, camera_x, camera_y, obj, frame, (0x248490 + (uint32_t)((I32(0x29EFF4) + 1)) * 0x22))) {
        I32(0x29EFF4)++;
        if (I32(0x82AAC) < I32(0x29EFF4)) {
            I32(0x82AAC) = I32(0x29EFF4);
        }
        added = 1;
    }
    return (uint32_t)added;
    return 0;
}

uint32_t e_meter_draw_later(void)
{
    uint32_t at = LOCALS(0xC0);
    int32_t i = 0;
    if (I32(0x2B0390)) {
        I32(0x2B0390) = 0;
        I32(at + 0x25) = (I32(0x29F214) + I32(0x2B0388));
        I32(at + 0x31) = ((I32(0x29F204) + I32(0x2B038C)) - 32);
        U8(at + 0x7F) = 0;
        CALL(0x121E9 /* object_set_frame */, at, 0x288478);
        (int32_t)CALL(0x1BC6D /* sprite_list_4 */, I32(0x29F214), I32(0x29F204), at, U32(at + 0x1D));
        I32(at + 0x31) = (I32(0x29F204) + I32(0x2B038C));
        CALL(0x121E9 /* object_set_frame */, at, 0x288420);
        (int32_t)CALL(0x1BC6D /* sprite_list_4 */, I32(0x29F214), I32(0x29F204), at, U32(at + 0x1D));
        CALL(0x121E9 /* object_set_frame */, at, 0x2884D0);
        for (i = 0; i < I32(0x2B0384); i++) {
            (int32_t)CALL(0x1BC6D /* sprite_list_4 */, I32(0x29F214), I32(0x29F204), at, U32(at + 0x1D));
            I32(at + 0x31) -= 2;
        }
    }
    FREE(0xC0);
    return 0;
}
