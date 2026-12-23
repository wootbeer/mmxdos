/* Made by tools/port_c.py from match/ship.c, which has the comments: not to be edited. */
#include "engine.h"

uint32_t e_ship_engine(uint32_t p0)
{
    int32_t sample = (int32_t)p0;
    if ((I16(0x82ABC) && (I32(0x13CEA0) < 8)) && ((I32(0x2AFE67) == 3) || (I32(0x2AFE67) == 0x14))) {
        e_sound_replay(sample, 0x37, 0x5268E);
        return 0;
    }
    I32(0x13CEA0) = 8;
    return 0;
}
