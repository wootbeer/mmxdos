/* Zero intro: Zero saves X, at the end of the intro.
 * Not here yet, as they don't match: enemy_18_zero_intro. */
#include "enemy.h"

extern int zero_sample;

/* Zero's charging sound, on and on */
void zero_sound_next(int sample)
{
    if (sound_effects_on && zero_sample < 8)
        sound_replay(sample, 21, zero_sound_next);
    else
        zero_sample = 8;
}
