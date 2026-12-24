/* Rocky: digs its tunnel as it goes, in the map; its spikes kill at once.
 * Not here yet, as they don't match: rocky_dig, enemy_5C_rocky. */
#include "enemy.h"


/* whether the block at x, y is one it digs */
long rocky_can_dig(int x, int y)
{
    long block;

    block = map_get_block(x, y, 1);
    if (block >= 0xC2 && block <= 0xC9 || block >= 0x130 && block <= 0x135 || block == 0x141
            || block == 0x142)
        return 1;
    return 0;
}

/* whether it's dug already */
short rocky_dug(int x, int y)
{
    long block;

    block = (unsigned short)map_get_block(x, y, 1);
    if (block >= 0xC2 && block <= 0xC9 || block >= 0x130 && block <= 0x139 || block == 0x124
            || block == 0x141 || block == 0x142 || block == 0x145)
        return 1;
    return 0;
}
