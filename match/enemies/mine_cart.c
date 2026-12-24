/* Mine cart: a cart X rides; it runs enemies over.
 * Not here yet, as they don't match: enemy_40_mine_cart. */
#include "enemy.h"

extern int cart_sample;                 /* the sample its sound is on, 8 for none */

/* the mine cart's sound, on and on while it rolls */
void cart_sound_next(int sample)
{
    if (sound_effects_on && cart_sample < 8 && (player.type == 3 || player.type == 20))
        sound_replay(sample, 82, cart_sound_next);
    else
        cart_sample = 8;
}
