/* Sound: routines that match the original byte for byte (tools/wmatch.py). */
#include "mmx.h"

/* Plays a sound and has fn called when it ends; returns the sample it plays on. */
int GAME sound_play_then(int id, void (GAME *fn)(int))
{
    int sample = sound_play(id);
    if (sample < sample_count)
        AIL_register_EOS_callback(sample_handles[sample], fn);
    return sample;
}

/* Plays a sound on the sample given (one that has just ended, say) and has fn called when it
 * ends. Not while sound effects are off. */
void GAME sound_replay(int sample, int id, void (GAME *fn)(int))
{
    if (!(sound_flags & 0x10) && sound_table[id].start) {
        AIL_init_sample(sample);
        AIL_set_sample_type(sample, 0, 0);
        AIL_set_sample_address(sample, sound_table[id].start, sound_table[id].len);
        AIL_set_sample_playback_rate(sample, 11025);
        AIL_set_sample_volume(sample, 100);
        AIL_start_sample(sample);
        AIL_register_EOS_callback(sample, fn);
    }
}
