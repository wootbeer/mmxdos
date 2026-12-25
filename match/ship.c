/* The battleship (enemy 0x13): routines that match the original byte for byte. */
#include "mmx.h"

extern int ship_sample;                 /* the sample its engine sound is on; 8 or more: none */

/* The battleship's engine: its sound (0x37) again each time it ends, while X is there (type 3
 * or 0x14); else the sample is let go. */
void ship_engine(int sample)
{
    if (sound_effects_on && ship_sample < 8 && (player.type == XT_PLAY || player.type == XT_SCRIPTED)) {
        sound_replay(sample, 0x37, ship_engine);
        return;
    }
    ship_sample = 8;
}
