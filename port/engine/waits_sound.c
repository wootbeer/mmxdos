/* Made by tools/port_c.py from match/sound.c, which has the comments: not to be edited. */
#include "waits.h"

struct sound_init {
    int32_t i;
};
const uint32_t z_sound_init = FRAME(sound_init, 0x0);
void w_sound_init(uint32_t base)
{
    struct sound_init *v = (struct sound_init *)(M + base);

    switch (PLACE(sound_init)) {
    case 1: goto s1;
    case 2: goto s2;
    case 3: goto s3;
    case 4: goto s4;
    case 5: goto s5;
    case 6: goto s6;
    case 7: goto s7;
    case 8: goto s8;
    case 9: goto s9;
    case 10: goto s10;
    case 11: goto s11;
    case 12: goto s12;
    case 13: goto s13;
    case 14: goto s14;
    case 15: goto s15;
    case 16: goto s16;
    case 17: goto s17;
    case 18: goto s18;
    }
    if (!(I16(0x2B0370))) {
        STEP0(1, 0x370E6 /* AIL_startup */);
        STEP(2, 0x37318 /* AIL_set_preference */, 1, 11025);
        STEP(3, 0x37318 /* AIL_set_preference */, 2, 0);
        STEP(4, 0x37318 /* AIL_set_preference */, 4, 8);
        STEP(5, 0x37318 /* AIL_set_preference */, 7, 0);
        STEP(6, 0x37318 /* AIL_set_preference */, 8, 0);
        STEP(7, 0x37318 /* AIL_set_preference */, 9, 0);
        STEP(8, 0x37318 /* AIL_set_preference */, 11, 1);
        STEP(9, 0x37318 /* AIL_set_preference */, 10, 120);
        STEP(10, 0x37318 /* AIL_set_preference */, 12, 127);
        STEP(11, 0x37318 /* AIL_set_preference */, 16, 1);
        STEP0(12, 0x11EE0 /* timer_start */);
        I16(0x2B0370) = 1;
    } else {
        if (I32(0x29EFD8)) {
            STEP(13, 0x39FDE /* AIL_uninstall_MDI_driver */, I32(0x29EFD8));
        }
        if (I32(0x29EFE4)) {
            STEP(14, 0x3860B /* AIL_uninstall_DIG_driver */, I32(0x29EFE4));
        }
        I32(0x29EFD8) = 0;
        I32(0x29EFE4) = 0;
    }
    STEP0(15, 0x38433 /* AIL_install_DIG_INI */);
    I32(0x29EFE4) = (int32_t)RESULT;
    if (I32(0x29EFE4)) {
        for (v->i = 0; v->i < (32u / 4u); v->i++) {
            STEP(16, 0x38678 /* AIL_allocate_sample_handle */, I32(0x29EFE4));
            I32(0x2B0340 + (uint32_t)(v->i) * 0x4) = (int32_t)RESULT;
            if (!(I32(0x2B0340 + (uint32_t)(v->i) * 0x4))) {
                break;
            }
        }
        I32(0x2B036C) = v->i;
    } else {
        I32(0x92918) &= (~0x18);
        I32(0x92918) |= 0x10;
        I32(0x2B036C) = 0;
    }
    STEP0(17, 0x39E1A /* AIL_install_MDI_INI */);
    I32(0x29EFD8) = (int32_t)RESULT;
    if (I32(0x29EFD8)) {
        STEP(18, 0x3A04B /* AIL_allocate_sequence_handle */, I32(0x29EFD8));
        I32(0x2B0364) = (int32_t)RESULT;
    } else {
        I32(0x92918) &= (~6);
        I32(0x92918) |= 4;
    }
    GIVE(0);
}

struct sound_load {
    uint32_t name;
    int32_t id;
    uint32_t buf;
    int32_t max;
    int32_t size;
};
const uint32_t z_sound_load = FRAME(sound_load, 0x14);
void w_sound_load(uint32_t base)
{
    struct sound_load *v = (struct sound_load *)(M + base);
    uint32_t at = base + ROUND(sizeof *v);

    switch (PLACE(sound_load)) {
    case 1: goto s1;
    case 2: goto s2;
    case 3: goto s3;
    case 4: goto s4;
    case 5: goto s5;
    case 6: goto s6;
    case 7: goto s7;
    case 8: goto s8;
    case 9: goto s9;
    case 10: goto s10;
    case 11: goto s11;
    case 12: goto s12;
    case 13: goto s13;
    case 14: goto s14;
    case 15: goto s15;
    }
    v->name = ARG(sound_load, 0);
    v->id = (int32_t)ARG(sound_load, 1);
    v->buf = ARG(sound_load, 2);
    v->max = (int32_t)ARG(sound_load, 3);
    E_strcpy(at, 0x804B4);
    E_strcat(at, v->name);
    STEP(1, 0x72CEA /* fopen */, at, 0x80309);
    U32(0x2B0360) = RESULT;
    if (!(U32(0x2B0360))) {
        STEP0(2, 0x33772 /* set_text_mode */);
        STEP(3, 0x731C7 /* puts */, at);
        STEP0(4, 0x121C4 /* wait_key_or_time */);
        STEP(5, 0x11B65 /* game_exit */, (-1));
    }
    STEP(6, 0x735C5 /* fseek */, U32(0x2B0360), 0, 2);
    STEP(7, 0x73718 /* ftell */, U32(0x2B0360));
    v->size = (int32_t)RESULT;
    STEP(8, 0x735C5 /* fseek */, U32(0x2B0360), 0, 0);
    if (v->size > v->max) {
        STEP(9, 0x72F4A /* fclose */, U32(0x2B0360));
        STEP0(10, 0x33772 /* set_text_mode */);
        STEP(11, 0x7374C /* printf */, 0x804BC, v->name);
        STEP0(12, 0x121C4 /* wait_key_or_time */);
        STEP(13, 0x11B65 /* game_exit */, (-1));
    } else {
        STEP(14, 0x72D99 /* fread */, v->buf, (uint32_t)(1), (uint32_t)(v->size), U32(0x2B0360));
        STEP(15, 0x72F4A /* fclose */, U32(0x2B0360));
        U32(0x283EB0 + (uint32_t)(v->id) * 0x8) = v->buf;
        I32((0x283EB0 + (uint32_t)(v->id) * 0x8) + 0x4) = v->size;
    }
    GIVE(v->buf + (uint32_t)(v->size));
    GIVE(0);
}

struct music_load {
    uint32_t name;
    int32_t id;
    uint32_t buf;
    int32_t max;
    int32_t size;
};
const uint32_t z_music_load = FRAME(music_load, 0x14);
void w_music_load(uint32_t base)
{
    struct music_load *v = (struct music_load *)(M + base);
    uint32_t at = base + ROUND(sizeof *v);

    switch (PLACE(music_load)) {
    case 1: goto s1;
    case 2: goto s2;
    case 3: goto s3;
    case 4: goto s4;
    case 5: goto s5;
    case 6: goto s6;
    case 7: goto s7;
    case 8: goto s8;
    case 9: goto s9;
    case 10: goto s10;
    case 11: goto s11;
    case 12: goto s12;
    case 13: goto s13;
    case 14: goto s14;
    case 15: goto s15;
    }
    v->name = ARG(music_load, 0);
    v->id = (int32_t)ARG(music_load, 1);
    v->buf = ARG(music_load, 2);
    v->max = (int32_t)ARG(music_load, 3);
    E_strcpy(at, 0x804D8);
    E_strcat(at, v->name);
    STEP(1, 0x72CEA /* fopen */, at, 0x80309);
    U32(0x2B0360) = RESULT;
    if (!(U32(0x2B0360))) {
        STEP0(2, 0x33772 /* set_text_mode */);
        STEP(3, 0x731C7 /* puts */, v->name);
        STEP0(4, 0x121C4 /* wait_key_or_time */);
        STEP(5, 0x11B65 /* game_exit */, (-1));
    }
    STEP(6, 0x735C5 /* fseek */, U32(0x2B0360), 0, 2);
    STEP(7, 0x73718 /* ftell */, U32(0x2B0360));
    v->size = (int32_t)RESULT;
    STEP(8, 0x735C5 /* fseek */, U32(0x2B0360), 0, 0);
    if (v->size > v->max) {
        STEP(9, 0x72F4A /* fclose */, U32(0x2B0360));
        STEP0(10, 0x33772 /* set_text_mode */);
        STEP(11, 0x7374C /* printf */, 0x804DD, v->name);
        STEP0(12, 0x121C4 /* wait_key_or_time */);
        STEP(13, 0x11B65 /* game_exit */, (-1));
    } else {
        STEP(14, 0x72D99 /* fread */, v->buf, (uint32_t)(1), (uint32_t)(v->size), U32(0x2B0360));
        STEP(15, 0x72F4A /* fclose */, U32(0x2B0360));
        U32(0x288330 + (uint32_t)(v->id) * 0x8) = v->buf;
        I32((0x288330 + (uint32_t)(v->id) * 0x8) + 0x4) = v->size;
    }
    if (((int32_t)((v->buf + (uint32_t)(v->size)) - 0x295F18)) > I32(0x82A74)) {
        I32(0x82A74) = ((int32_t)((v->buf + (uint32_t)(v->size)) - 0x295F18));
    }
    GIVE(v->buf + (uint32_t)(v->size));
    GIVE(0);
}
