/* Made by tools/port_c.py from match/sound.c, which has the comments: not to be edited. */
#include "engine.h"

uint32_t e_sound_tables_clear(void)
{
    int32_t i = 0;
    I16(0x2B0370) = 0;
    I32(0x29EFE4) = 0;
    I32(0x29EFD8) = 0;
    I16(0x82ABC) = 0;
    for (i = 0; i < 0x90; i++) {
        U32(0x283EB0 + (uint32_t)(i) * 0x8) = 0;
        I32((0x283EB0 + (uint32_t)(i) * 0x8) + 0x4) = 0;
    }
    for (i = 0; i < 8; i++) {
        U32(0x288330 + (uint32_t)(i) * 0x8) = 0;
        I32((0x288330 + (uint32_t)(i) * 0x8) + 0x4) = 0;
    }
    return 0;
}

uint32_t e_sound_shutdown(void)
{
    if (I16(0x2B0370)) {
        I16(0x82ABC) = 0;
        if ((int32_t)CALL(0x3A5C4 /* AIL_sequence_status */, I32(0x2B0364)) != 2) {
            CALL(0x3A3DD /* AIL_end_sequence */, I32(0x2B0364));
        }
        CALL0(0x37280 /* AIL_shutdown */);
    }
    return 0;
}

uint32_t e_sound_play(uint32_t p0)
{
    sound_asked((int)p0);       /* for the sound extras */
    int32_t id = (int32_t)p0;
    int32_t i = 0;
    if (I32(0x92918) & 0x10) {
        return (uint32_t)8;
    }
    for (i = 0; i < I32(0x2B036C); i++) {
        if ((int32_t)CALL(0x38ECC /* AIL_sample_status */, I32(0x2B0340 + (uint32_t)(i) * 0x4)) == 2) {
            break;
        }
    }
    if (((i < I32(0x2B036C)) && (id < 0x90)) && U32(0x283EB0 + (uint32_t)(id) * 0x8)) {
        CALL(0x388C9 /* AIL_init_sample */, I32(0x2B0340 + (uint32_t)(i) * 0x4));
        CALL(0x38ABE /* AIL_set_sample_type */, I32(0x2B0340 + (uint32_t)(i) * 0x4), 0, 0);
        CALL(0x38A3C /* AIL_set_sample_address */, I32(0x2B0340 + (uint32_t)(i) * 0x4), U32(0x283EB0 + (uint32_t)(id) * 0x8), I32((0x283EB0 + (uint32_t)(id) * 0x8) + 0x4));
        CALL(0x38CF4 /* AIL_set_sample_playback_rate */, I32(0x2B0340 + (uint32_t)(i) * 0x4), 11025);
        CALL(0x38D6A /* AIL_set_sample_volume */, I32(0x2B0340 + (uint32_t)(i) * 0x4), 100);
        CALL(0x38B40 /* AIL_start_sample */, I32(0x2B0340 + (uint32_t)(i) * 0x4));
    }
    return (uint32_t)i;
    return 0;
}

uint32_t e_sound_play_then(uint32_t p0, uint32_t fn)
{
    int32_t id = (int32_t)p0;
    int32_t sample = (int32_t)e_sound_play(id);
    if (sample < I32(0x2B036C)) {
        (int32_t)CALL(0x399EC /* AIL_register_EOS_callback */, I32(0x2B0340 + (uint32_t)(sample) * 0x4), fn);
    }
    return (uint32_t)sample;
    return 0;
}

uint32_t e_sound_replay(uint32_t p0, uint32_t p1, uint32_t fn)
{
    int32_t sample = (int32_t)p0;
    int32_t id = (int32_t)p1;
    if ((!(I32(0x92918) & 0x10)) && U32(0x283EB0 + (uint32_t)(id) * 0x8)) {
        CALL(0x388C9 /* AIL_init_sample */, sample);
        CALL(0x38ABE /* AIL_set_sample_type */, sample, 0, 0);
        CALL(0x38A3C /* AIL_set_sample_address */, sample, U32(0x283EB0 + (uint32_t)(id) * 0x8), I32((0x283EB0 + (uint32_t)(id) * 0x8) + 0x4));
        CALL(0x38CF4 /* AIL_set_sample_playback_rate */, sample, 11025);
        CALL(0x38D6A /* AIL_set_sample_volume */, sample, 100);
        CALL(0x38B40 /* AIL_start_sample */, sample);
        (int32_t)CALL(0x399EC /* AIL_register_EOS_callback */, sample, fn);
    }
    return 0;
}

uint32_t e_sound_stop(uint32_t p0)
{
    int32_t sample = (int32_t)p0;
    if ((MENDS || I32(0x92918) & 8) && (sample < I32(0x2B036C))) {
        CALL(0x38C87 /* AIL_end_sample */, I32(0x2B0340 + (uint32_t)(sample) * 0x4));
    }
    return 0;
}

uint32_t e_sound_effects_toggle(void)
{
    int32_t i = 0;
    if (MENDS || I32(0x92918) & 8) {
        if (!(I32(0x92918) & 0x10)) {
            I32(0x92918) |= 0x10;
            I16(0x82ABC) = 0;
            for (i = 0; i < I32(0x2B036C); i++) {
                if ((int32_t)CALL(0x38ECC /* AIL_sample_status */, I32(0x2B0340 + (uint32_t)(i) * 0x4)) != 2) {
                    CALL(0x38C87 /* AIL_end_sample */, I32(0x2B0340 + (uint32_t)(i) * 0x4));
                }
            }
        } else {
            if ((MENDS || I32(0x92918) & 8) && I32(0x29EFE4)) {
                I32(0x92918) &= (~0x10);
                I16(0x82ABC) = 1;
            }
        }
    }
    return 0;
}

uint32_t e_music_play(uint32_t p0, uint32_t p1)
{
    /* the music is off: the new song waits, for when it's on again */
    if (MENDS && U8(0x92918) & 4 && I32(0x29EFD8) && I32(0x2B0364)) {
        U8(0x92918) &= (uint8_t)~4;
        e_music_play(p0, p1);
        e_music_toggle();
        return 0;
    }
    int32_t song = (int32_t)p0;
    int32_t loops = (int32_t)p1;
    if ((!(I32(0x92918) & 4)) && I32(0x2B0364)) {
        if ((int32_t)CALL(0x3A5C4 /* AIL_sequence_status */, I32(0x2B0364)) != 2) {
            CALL(0x3A3DD /* AIL_end_sequence */, I32(0x2B0364));
        }
        if (((song < 8) && U32(0x288330 + (uint32_t)(song) * 0x8)) && ((int32_t)CALL(0x3A19D /* AIL_init_sequence */, I32(0x2B0364), U32(0x288330 + (uint32_t)(song) * 0x8), 0) > 0)) {
            CALL(0x3A296 /* AIL_start_sequence */, I32(0x2B0364));
            CALL(0x3A54E /* AIL_set_sequence_loop_count */, I32(0x2B0364), loops);
            CALL(0x3A4CC /* AIL_set_sequence_volume */, I32(0x2B0364), 127, 0);
        }
    }
    return 0;
}

uint32_t e_music_set_volume(uint32_t p0, uint32_t p1)
{
    int32_t volume = (int32_t)p0;
    int32_t ms = (int32_t)p1;
    if (((!(I32(0x92918) & 4)) && I32(0x2B0364)) && ((int32_t)CALL(0x3A5C4 /* AIL_sequence_status */, I32(0x2B0364)) != 2)) {
        CALL(0x3A4CC /* AIL_set_sequence_volume */, I32(0x2B0364), volume, ms);
    }
    return 0;
}

uint32_t e_music_fade(uint32_t p0, uint32_t p1)
{
    int32_t volume = (int32_t)p0;
    int32_t ms = (int32_t)p1;
    if (((!(I32(0x92918) & 4)) && I32(0x2B0364)) && ((int32_t)CALL(0x3A5C4 /* AIL_sequence_status */, I32(0x2B0364)) != 2)) {
        ({ int32_t t1 = (int32_t)CALL(0x3A78E /* AIL_sequence_volume */, I32(0x2B0364)); I32(0x2B0368) = t1; });
        CALL(0x3A4CC /* AIL_set_sequence_volume */, I32(0x2B0364), volume, ms);
    }
    return 0;
}

uint32_t e_music_unfade(uint32_t p0)
{
    int32_t ms = (int32_t)p0;
    if (((!(I32(0x92918) & 4)) && I32(0x2B0364)) && ((int32_t)CALL(0x3A5C4 /* AIL_sequence_status */, I32(0x2B0364)) != 2)) {
        CALL(0x3A4CC /* AIL_set_sequence_volume */, I32(0x2B0364), I32(0x2B0368), ms);
    }
    return 0;
}

uint32_t e_music_stop(void)
{
    /* the music is off: what's paused ends all the same */
    if (MENDS && U8(0x92918) & 4 && I32(0x29EFD8) && I32(0x2B0364)) {
        U8(0x92918) &= (uint8_t)~4;
        e_music_stop();
        U8(0x92918) |= 4;
        return 0;
    }
    if (((!(I32(0x92918) & 4)) && I32(0x2B0364)) && ((int32_t)CALL(0x3A5C4 /* AIL_sequence_status */, I32(0x2B0364)) != 2)) {
        CALL(0x3A3DD /* AIL_end_sequence */, I32(0x2B0364));
    }
    return 0;
}

uint32_t e_music_ended(void)
{
    if ((I32(0x92918) & 4) || (!(I32(0x2B0364)))) {
        return (uint32_t)1;
    }
    if ((int32_t)CALL(0x3A5C4 /* AIL_sequence_status */, I32(0x2B0364)) != 4) {
        return (uint32_t)1;
    }
    return (uint32_t)0;
    return 0;
}

uint32_t e_music_toggle(void)
{
    if (I32(0x2B0364)) {
        if (!(I32(0x92918) & 4)) {
            I32(0x92918) |= 4;
            if ((int32_t)CALL(0x3A5C4 /* AIL_sequence_status */, I32(0x2B0364)) != 2) {
                CALL(0x3A303 /* AIL_stop_sequence */, I32(0x2B0364));
            }
        } else {
            if ((MENDS || I32(0x92918) & 2) && I32(0x29EFD8)) {
                I32(0x92918) &= (~4);
                if ((int32_t)CALL(0x3A5C4 /* AIL_sequence_status */, I32(0x2B0364)) == 8) {
                    CALL(0x3A370 /* AIL_resume_sequence */, I32(0x2B0364));
                }
            }
        }
    }
    return 0;
}
