/* The palette. */
#include "mmx.h"

/* Puts one of the 16-colour sets into a 16-colour band of the palette; a negative set makes
 * the band black. */
void palette_set_band(int32_t set, int32_t band)
{
    uint32_t to = PALETTE + band * 48;
    if (set < 0) {
        for (int i = 0; i < 48; i++)
            U8(to + i) = 0;
    } else {
        uint32_t from = PALETTE_SETS + set * 48;
        for (int i = 0; i < 48; i++)
            U8(to + i) = U8(from + i);
    }
    U16(PALETTE_DIRTY) = 1;
}

void palette_set_color(int32_t colour, uint32_t r, uint32_t g, uint32_t b)
{
    U8(PALETTE + colour * 3)     = (uint8_t)r;
    U8(PALETTE + colour * 3 + 1) = (uint8_t)g;
    U8(PALETTE + colour * 3 + 2) = (uint8_t)b;
    U16(PALETTE_DIRTY) = 1;
}
