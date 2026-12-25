/* Made by tools/port_c.py from match/menus.c, which has the comments: not to be edited. */
#include "waits.h"

struct options_load {
    int32_t i;
};
const uint32_t z_options_load = FRAME(options_load, 0x0);
void w_options_load(uint32_t base)
{
    struct options_load *v = (struct options_load *)(M + base);

    switch (PLACE(options_load)) {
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
    STEP(1, 0x72CEA /* fopen */, 0x804FB, 0x80309);
    U32(0x2B1F5C) = RESULT;
    if (U32(0x2B1F5C)) {
        STEP(2, 0x72D99 /* fread */, 0x2B2096, (uint32_t)(4), (uint32_t)(1), U32(0x2B1F5C));
        STEP(3, 0x72D99 /* fread */, 0x2B209A, (uint32_t)(1), (uint32_t)(1), U32(0x2B1F5C));
        for (v->i = 0; v->i < 5; v->i++) {
            STEP(4, 0x72D99 /* fread */, (0x2B20B8 + (uint32_t)(v->i) * 0x9), (uint32_t)(1), (uint32_t)(1), U32(0x2B1F5C));
            STEP(5, 0x72D99 /* fread */, (0x2B20E5 + (uint32_t)(v->i) * 0x9), (uint32_t)(1), (uint32_t)(1), U32(0x2B1F5C));
            STEP(6, 0x72D99 /* fread */, (0x2B2112 + (uint32_t)(v->i) * 0x9), (uint32_t)(1), (uint32_t)(1), U32(0x2B1F5C));
        }
        STEP(7, 0x72F4A /* fclose */, U32(0x2B1F5C));
        STEP0(8, 0x28CD5 /* options_check */);
        if ((int16_t)RESULT) {
            STEP0(9, 0x28ED1 /* options_defaults */);
            STEP0(10, 0x28FC2 /* options_save */);
        }
    } else {
        STEP0(11, 0x28ED1 /* options_defaults */);
        STEP0(12, 0x28FC2 /* options_save */);
    }
    STEP0(13, 0x28EED /* options_apply */);
    I32(0x82AC2) = U8(0x2B209B);
    I32(0x82AC6) = U8(0x2B209C);
    STEP0(14, 0x353FC /* joystick_setup */);
    STEP0(15, 0x1871C /* sound_init */);
    GIVE(0);
}

struct picture_show {
    uint32_t name;
    int32_t time;
    int32_t song;
    int32_t loops;
    uint32_t end;
};
const uint32_t z_picture_show = FRAME(picture_show, 0x14);
void w_picture_show(uint32_t base)
{
    struct picture_show *v = (struct picture_show *)(M + base);
    uint32_t at = base + ROUND(sizeof *v);

    switch (PLACE(picture_show)) {
    case 1: goto s1;
    case 2: goto s2;
    case 3: goto s3;
    case 4: goto s4;
    case 5: goto s5;
    case 6: goto s6;
    case 7: goto s7;
    case 8: goto s8;
    case 9: goto s9;
    }
    v->name = ARG(picture_show, 0);
    v->time = (int32_t)ARG(picture_show, 1);
    v->song = (int32_t)ARG(picture_show, 2);
    v->loops = (int32_t)ARG(picture_show, 3);
    E_strcpy(at, 0x80506);
    E_strcat(at, v->name);
    STEP(1, 0x11C3B /* open_game_file */, at);
    STEP0(2, 0x18EAA /* music_stop */);
    if (v->song >= 0) {
        STEP(3, 0x18D32 /* music_play */, v->song, v->loops);
    }
    STEP0(4, 0x33907 /* picture_unpack */);
    STEP0(5, 0x3377B /* screen_present */);
    STEP0(6, 0x33BE2 /* palette_fade_in */);
    I32(0x29F200) = 0;
    U8(0x9291B) = 0;
    U8(0x9291C) &= 0x30;
    U8(0x9291D) = 0;
    U8(0x9291F) &= 0x30;
    U8(0x92920) &= 0x30;
    U8(0x92921) = 0;
    U8(0x92922) = 0;
    v->end = (U32(0x29F23C) + v->time);
    while ((!((uint8_t)(U8(0x9291C) & 0x80))) && ((v->time <= 0) || (v->end > U32(0x29F23C)))) {
        WAIT(7);
    }
    STEP(8, 0x18DD4 /* music_set_volume */, 0, 500);
    STEP0(9, 0x33C55 /* palette_fade_out */);
    GIVE(0);
}

struct title_menu {
    int32_t choice;
    int32_t x;
    int32_t result;
    int32_t y;
    int16_t chosen;
    int32_t held;
    uint32_t idle;
    int32_t i;
};
const uint32_t z_title_menu = FRAME(title_menu, 0x0);
void w_title_menu(uint32_t base)
{
    struct title_menu *v = (struct title_menu *)(M + base);

    switch (PLACE(title_menu)) {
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
    case 19: goto s19;
    case 20: goto s20;
    case 21: goto s21;
    case 22: goto s22;
    case 23: goto s23;
    case 24: goto s24;
    case 25: goto s25;
    case 26: goto s26;
    }
    STEP(1, 0x11C3B /* open_game_file */, 0x8050C);
    STEP(2, 0x33948 /* picture_read */, 0x15DBE8, 0);
    STEP(3, 0x11D3A /* load_sprite_file */, 0x8051B, 0x29B318, 0x151BE8, 0xC000, 0x246670);
    U32(0x29EFF0) = RESULT;
    STEP(4, 0x12BB4 /* palette_set_band */, 0, 8, 3);
    STEP(5, 0x12BB4 /* palette_set_band */, 1, 9, 3);
    STEP(6, 0x12BB4 /* palette_set_band */, 2, 10, 3);
    STEP(7, 0x12BB4 /* palette_set_band */, 114, 13, 3);
    STEP0(8, 0x18EAA /* music_stop */);
    STEP(9, 0x18D32 /* music_play */, 0, 0);
    v->choice = 0;
    I32(0x29F200) = 0;
    U8(0x9291B) = 0;
    U8(0x9291C) &= 0x30;
    U8(0x9291D) = 0;
    U8(0x9291F) &= 0x30;
    U8(0x92920) &= 0x30;
    U8(0x92921) = 0;
    U8(0x92922) = 0;
    v->held = 0;
    v->chosen = 0;
    v->result = 0;
    v->x = 0;
    v->y = 0;
    v->idle = U32(0x29F23C);
    do {
        if (((!(v->chosen)) && (uint8_t)(U8(0x9291C) & 4)) && (!(v->held & 4))) {
            STEP(10, 0x189C6 /* sound_play */, 0x11);
            v->held = 4;
            v->choice++;
            if (v->choice > 3) {
                v->choice = 0;
            }
            v->idle = U32(0x29F23C);
        } else {
            if (((!(v->chosen)) && (uint8_t)(U8(0x9291C) & 8)) && (!(v->held & 8))) {
                STEP(11, 0x189C6 /* sound_play */, 0x11);
                v->held = 8;
                v->choice--;
                if (v->choice < 0) {
                    v->choice = 3;
                }
                v->idle = U32(0x29F23C);
            } else {
                if (!((uint8_t)(U8(0x9291C) & 0xC))) {
                    v->held = 0;
                }
            }
        }
        I32(0x1376E6) = 0;
        STEP(12, 0x33986 /* picture_draw */, 0x15DBE8, 0);
        if (v->chosen) {
            I32(0x2AFA12) = v->x;
            I32(0x2AFA1E) = v->y;
            U8(0x2AFA6C) = 0;
            STEP(13, 0x121E9 /* object_set_frame */, 0x2AF9ED, (0x288370 + (uint32_t)((((v->x >> 3) % 3) + 16)) * 0x58));
            STEP(14, 0x34C48 /* sprite_setup */, 0, 0, 0x2AF9ED, U32(0x2AFA0A), 0x247D20);
            if ((int16_t)RESULT) {
                STEP(15, 0x34D1A /* sprite_draw */, 0, 0x247D20);
            }
            v->x += 8;
        }
        I32(0x2AFA12) = I32(0x917D1 + (uint32_t)(v->choice) * 0x31);
        I32(0x2AFA1E) = I32((0x917D1 + (uint32_t)(v->choice) * 0x31) + 0x4);
        U8(0x2AFA6C) = 0;
        if (v->chosen) {
            STEP(16, 0x121E9 /* object_set_frame */, 0x2AF9ED, 0x290980);
        } else {
            STEP(17, 0x121E9 /* object_set_frame */, 0x2AF9ED, 0x290718);
        }
        STEP(18, 0x34C48 /* sprite_setup */, 0, 0, 0x2AF9ED, U32(0x2AFA0A), 0x247D20);
        STEP(19, 0x34D1A /* sprite_draw */, 0, 0x247D20);
        if (((!(v->chosen)) && I16(0x2AF7A4)) && (uint8_t)(U8(0x9291C) & 0x80)) {
            U8(0x9291C) &= (~0x80);
            U8(0x9291F) &= (~0x80);
            U8(0x92920) &= (~0x80);
            U8(0x9291B) = 0;
            STEP(20, 0x189C6 /* sound_play */, 2);
            v->chosen = 1;
            v->result = (v->choice + 1);
            v->x = I32(0x2AFA36);
            v->y = I32(0x2AFA3A);
        }
        for (v->i = 0; v->i < 4; v->i++) {
            STEP(21, 0x29179 /* text_draw */, (0x917D1 + (uint32_t)(v->i) * 0x31) + 0x10, I32((0x917D1 + (uint32_t)(v->i) * 0x31) + 0x8), I32((0x917D1 + (uint32_t)(v->i) * 0x31) + 0xC), (uint32_t)(int32_t)((int16_t)((v->choice == v->i))));
        }
        STEP0(22, 0x3377B /* screen_present */);
        if (!(I16(0x2AF7A4))) {
            STEP0(23, 0x33BE2 /* palette_fade_in */);
        }
        if (I32(0x29F200) == (-1)) {
            v->chosen = 1;
            v->x = 336;
        }
        if ((!(v->chosen)) && ((U32(0x29F23C) - v->idle) > 1000)) {
            v->chosen = 1;
            v->x = 336;
        }
    } while ((!(v->chosen)) || (v->x < 336));
    U8(0x9291B) = 0;
    U8(0x9291C) &= 0x30;
    U8(0x9291D) = 0;
    U8(0x9291F) &= 0x30;
    U8(0x92920) &= 0x30;
    U8(0x92921) = 0;
    U8(0x92922) = 0;
    U8(0x9291B) = 0;
    STEP0(24, 0x33C55 /* palette_fade_out */);
    STEP(25, 0x18DD4 /* music_set_volume */, 0, 500);
    STEP0(26, 0x28FC2 /* options_save */);
    GIVE(v->result);
    GIVE(0);
}

struct opening_x {
    int32_t x;
    int32_t y;
    int32_t time;
    int32_t close;
    int32_t i;
    int16_t end;
};
const uint32_t z_opening_x = FRAME(opening_x, 0x0);
void w_opening_x(uint32_t base)
{
    struct opening_x *v = (struct opening_x *)(M + base);

    switch (PLACE(opening_x)) {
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
    case 19: goto s19;
    case 20: goto s20;
    case 21: goto s21;
    }
    v->x = (int32_t)ARG(opening_x, 0);
    v->y = (int32_t)ARG(opening_x, 1);
    v->time = (int32_t)ARG(opening_x, 2);
    v->close = (int32_t)ARG(opening_x, 3);
    for (v->end = 0, v->i = 0; v->i < 16; v->i++) {
        I32(0x1376E6) = (I32(0x2B1F50) & 0xF);
        STEP(1, 0x340C8 /* back_draw */, I32(0x2B1F58), I32(0x2B1F4C), 0);
        STEP(2, 0x29679 /* text_run */, 0, 0, 0x91D5F, 2);
        STEP(3, 0x29A23 /* opening_x_draw */, v->x, v->y, v->i);
        I32(0x1376E6) = (I32(0x2B1F50) & 0xF);
        STEP0(4, 0x3377B /* screen_present */);
        STEP(5, 0x16E56 /* wait_ticks */, 6, 0);
        if (I32(0x29F200)) {
            GIVE(0);
        }
    }
    I32(0x2B1F48) = 0;
    do {
        I32(0x1376E6) = (I32(0x2B1F50) & 0xF);
        STEP(6, 0x340C8 /* back_draw */, I32(0x2B1F58), I32(0x2B1F4C), 0);
        STEP(7, 0x29679 /* text_run */, 0, 0, 0x91D5F, 3);
        v->end = (int16_t)RESULT;
        STEP(8, 0x29A23 /* opening_x_draw */, v->x, v->y, (((I32(0x2B1F48) & 7) >> 2) + 16));
        I32(0x1376E6) = (I32(0x2B1F50) & 0xF);
        I32(0x2B1F48)++;
        STEP0(9, 0x3377B /* screen_present */);
        if (I32(0x29F200)) {
            GIVE(0);
        }
    } while ((v->end != (int16_t)(3)) && (v->end != (int16_t)(2)));
    for (v->i = 0; v->i < v->time; v->i++) {
        I32(0x1376E6) = (I32(0x2B1F50) & 0xF);
        STEP(10, 0x340C8 /* back_draw */, I32(0x2B1F58), I32(0x2B1F4C), 0);
        STEP(11, 0x29679 /* text_run */, 0, 0, 0x91D5F, 2);
        STEP(12, 0x29A23 /* opening_x_draw */, v->x, v->y, (((I32(0x2B1F48) & 7) >> 2) + 16));
        I32(0x1376E6) = (I32(0x2B1F50) & 0xF);
        I32(0x2B1F48)++;
        STEP0(13, 0x3377B /* screen_present */);
        if (I32(0x29F200)) {
            GIVE(0);
        }
    }
    if (v->close == 1) {
        for (v->end = 0, v->i = 18; v->i < 22; v->i++) {
            I32(0x1376E6) = (I32(0x2B1F50) & 0xF);
            STEP(14, 0x340C8 /* back_draw */, I32(0x2B1F58), I32(0x2B1F4C), 0);
            STEP(15, 0x29679 /* text_run */, 0, 0, 0x91D5F, 2);
            STEP(16, 0x29A23 /* opening_x_draw */, v->x, v->y, v->i);
            I32(0x1376E6) = (I32(0x2B1F50) & 0xF);
            STEP0(17, 0x3377B /* screen_present */);
            STEP(18, 0x16E56 /* wait_ticks */, 6, 0);
            if (I32(0x29F200)) {
                GIVE(0);
            }
        }
        I32(0x1376E6) = (I32(0x2B1F50) & 0xF);
        STEP(19, 0x340C8 /* back_draw */, I32(0x2B1F58), I32(0x2B1F4C), 0);
        STEP(20, 0x29679 /* text_run */, 0, 0, 0x91D5F, 2);
        I32(0x1376E6) = (I32(0x2B1F50) & 0xF);
        STEP0(21, 0x3377B /* screen_present */);
    }
    GIVE(0);
}

struct opening {
    int32_t i;
    int32_t step;
    int16_t end;
};
const uint32_t z_opening = FRAME(opening, 0x0);
void w_opening(uint32_t base)
{
    struct opening *v = (struct opening *)(M + base);

    switch (PLACE(opening)) {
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
    case 19: goto s19;
    case 20: goto s20;
    case 21: goto s21;
    case 22: goto s22;
    case 23: goto s23;
    case 24: goto s24;
    case 25: goto s25;
    case 26: goto s26;
    case 27: goto s27;
    case 28: goto s28;
    case 29: goto s29;
    case 30: goto s30;
    case 31: goto s31;
    case 32: goto s32;
    case 33: goto s33;
    case 34: goto s34;
    case 35: goto s35;
    case 36: goto s36;
    case 37: goto s37;
    case 38: goto s38;
    case 39: goto s39;
    case 40: goto s40;
    case 41: goto s41;
    case 42: goto s42;
    case 43: goto s43;
    case 44: goto s44;
    case 45: goto s45;
    case 46: goto s46;
    case 47: goto s47;
    case 48: goto s48;
    case 49: goto s49;
    case 50: goto s50;
    case 51: goto s51;
    case 52: goto s52;
    case 53: goto s53;
    case 54: goto s54;
    case 55: goto s55;
    case 56: goto s56;
    case 57: goto s57;
    case 58: goto s58;
    case 59: goto s59;
    case 60: goto s60;
    case 61: goto s61;
    case 62: goto s62;
    case 63: goto s63;
    case 64: goto s64;
    case 65: goto s65;
    case 66: goto s66;
    case 67: goto s67;
    case 68: goto s68;
    case 69: goto s69;
    case 70: goto s70;
    case 71: goto s71;
    case 72: goto s72;
    case 73: goto s73;
    case 74: goto s74;
    case 75: goto s75;
    case 76: goto s76;
    case 77: goto s77;
    case 78: goto s78;
    case 79: goto s79;
    case 80: goto s80;
    case 81: goto s81;
    case 82: goto s82;
    case 83: goto s83;
    case 84: goto s84;
    case 85: goto s85;
    case 86: goto s86;
    case 87: goto s87;
    case 88: goto s88;
    case 89: goto s89;
    case 90: goto s90;
    case 91: goto s91;
    case 92: goto s92;
    case 93: goto s93;
    case 94: goto s94;
    case 95: goto s95;
    case 96: goto s96;
    case 97: goto s97;
    }
    STEP(1, 0x11D7D /* load_stage_blocks */, 0x80525, 0, 0x80, 0x245710);
    STEP(2, 0x11CA2 /* load_stage_map */, 0x8052D, 0, 0x80);
    STEP(3, 0x11D7D /* load_stage_blocks */, 0x80535, 1, 1, 0x245A10);
    STEP(4, 0x11CA2 /* load_stage_map */, 0x8053F, 1, 0);
    STEP(5, 0x11D3A /* load_sprite_file */, 0x80549, 0x28A1C8, 0x15DBE8, 0x3DF00, 0x245290);
    E_memset(0x1D80E8, 0, (uint32_t)(768));
    STEP(6, 0x12BB4 /* palette_set_band */, 114, 13, 3);
    I32(0x2B1F58) = 320;
    I32(0x2B1F4C) = 0;
    I32(0x2B1F54) = 320;
    I32(0x2B1F50) = 0;
    I32(0x29F214) = 320;
    I32(0x29F204) = 0;
    STEP(7, 0x29679 /* text_run */, 0, 0x10, 0x91895, 1);
    STEP(8, 0x189C6 /* sound_play */, 0x30);
    do {
        I32(0x1376E6) = (I32(0x2B1F50) & 0xF);
        STEP(9, 0x340C8 /* back_draw */, I32(0x2B1F58), I32(0x2B1F4C), 0);
        STEP(10, 0x29679 /* text_run */, 0, 0, 0x91895, 3);
        v->end = (int16_t)RESULT;
        I32(0x1376E6) = (I32(0x2B1F50) & 0xF);
        STEP0(11, 0x3377B /* screen_present */);
        if (!(I16(0x2AF7A4))) {
            STEP0(12, 0x33BE2 /* palette_fade_in */);
        }
        if (v->end == (int16_t)(3)) {
            STEP(13, 0x16E56 /* wait_ticks */, 50, 0);
        } else {
            STEP(14, 0x16E56 /* wait_ticks */, 12, 0);
        }
    } while ((v->end != (int16_t)(2)) && (!(I32(0x29F200))));
    if (I32(0x29F200)) {
        STEP0(15, 0x33C55 /* palette_fade_out */);
        GIVE(0);
    }
    ;
    STEP0(16, 0x33C55 /* palette_fade_out */);
    STEP(17, 0x12BB4 /* palette_set_band */, 8, 15, 3);
    STEP(18, 0x12BB4 /* palette_set_band */, 47, 2, 3);
    I32(0x2B1F58) = 320;
    I32(0x2B1F4C) = 0;
    I32(0x2B1F54) = 320;
    I32(0x2B1F50) = 0;
    I32(0x29F214) = 320;
    I32(0x29F204) = 0;
    STEP(19, 0x29679 /* text_run */, 0xA0, 0x10, 0x91D5F, 1);
    do {
        I32(0x1376E6) = (I32(0x2B1F50) & 0xF);
        STEP(20, 0x340C8 /* back_draw */, I32(0x2B1F58), I32(0x2B1F4C), 0);
        do {
            STEP(21, 0x29679 /* text_run */, 0, 0, 0x91D5F, 0);
            v->end = (int16_t)RESULT;
        } while (!(v->end));
        I32(0x1376E6) = (I32(0x2B1F50) & 0xF);
        STEP0(22, 0x3377B /* screen_present */);
        if (!(I16(0x2AF7A4))) {
            STEP0(23, 0x33BE2 /* palette_fade_in */);
        }
    } while ((v->end != (int16_t)(3)) && (!(I32(0x29F200))));
    if (I32(0x29F200)) {
        STEP0(24, 0x33C55 /* palette_fade_out */);
        GIVE(0);
    }
    ;
    I32(0x1376E6) = (I32(0x2B1F50) & 0xF);
    STEP(25, 0x340C8 /* back_draw */, I32(0x2B1F58), I32(0x2B1F4C), 0);
    STEP(26, 0x29679 /* text_run */, 0, 0, 0x91D5F, 2);
    I32(0x1376E6) = (I32(0x2B1F50) & 0xF);
    STEP0(27, 0x3377B /* screen_present */);
    if (I32(0x29F200)) {
        STEP0(28, 0x33C55 /* palette_fade_out */);
        GIVE(0);
    }
    ;
    for (v->end = 0, v->i = 41; v->i < 47; v->i++) {
        STEP(29, 0x12BB4 /* palette_set_band */, v->i, 2, 3);
        STEP(30, 0x33CDA /* palette_dim */, I32(0x29F1C4), I32(0x29F1C4));
        STEP(31, 0x16E56 /* wait_ticks */, 50, 0);
        if (I32(0x29F200)) {
            break;
        }
    }
    if (I32(0x29F200)) {
        STEP0(32, 0x33C55 /* palette_fade_out */);
        GIVE(0);
    }
    ;
    STEP(33, 0x29AF5 /* opening_x */, 0x60, 0x20, 30, 1);
    STEP(34, 0x16E56 /* wait_ticks */, 100, 0);
    if (I32(0x29F200)) {
        STEP0(35, 0x33C55 /* palette_fade_out */);
        GIVE(0);
    }
    ;
    STEP(36, 0x29AF5 /* opening_x */, 0x60, 0x48, 90, 1);
    if (I32(0x29F200)) {
        STEP0(37, 0x33C55 /* palette_fade_out */);
        GIVE(0);
    }
    ;
    for (v->end = 0, v->i = 0; v->i < 18; v->i++) {
        I32(0x1376E6) = (I32(0x2B1F50) & 0xF);
        I32(0x2B1F58) -= 8;
        I32(0x2B1F54) -= 8;
        STEP(38, 0x340C8 /* back_draw */, I32(0x2B1F58), I32(0x2B1F4C), 0);
        I32(0x1376E6) = (I32(0x2B1F50) & 0xF);
        STEP0(39, 0x3377B /* screen_present */);
        STEP(40, 0x16E56 /* wait_ticks */, 6, 0);
        if (I32(0x29F200)) {
            break;
        }
    }
    if (I32(0x29F200)) {
        STEP0(41, 0x33C55 /* palette_fade_out */);
        GIVE(0);
    }
    ;
    I32(0x1376E6) = (I32(0x2B1F50) & 0xF);
    STEP(42, 0x340C8 /* back_draw */, I32(0x2B1F58), I32(0x2B1F4C), 0);
    I32(0x1376E6) = (I32(0x2B1F50) & 0xF);
    STEP0(43, 0x3377B /* screen_present */);
    if (I32(0x29F200)) {
        STEP0(44, 0x33C55 /* palette_fade_out */);
        GIVE(0);
    }
    ;
    I32(0x29F214) = I32(0x2B1F54);
    I32(0x29F204) = I32(0x2B1F50);
    STEP(45, 0x29679 /* text_run */, 0, 0x10, 0x91E8B, 1);
    STEP(46, 0x29AF5 /* opening_x */, 0xC8, 0x60, 30, 1);
    if (I32(0x29F200)) {
        STEP0(47, 0x33C55 /* palette_fade_out */);
        GIVE(0);
    }
    ;
    STEP(48, 0x29AF5 /* opening_x */, 0x108, 0x98, 90, 2);
    if (I32(0x29F200)) {
        STEP0(49, 0x33C55 /* palette_fade_out */);
        GIVE(0);
    }
    ;
    do {
        I32(0x1376E6) = (I32(0x2B1F50) & 0xF);
        STEP(50, 0x340C8 /* back_draw */, I32(0x2B1F58), I32(0x2B1F4C), 0);
        STEP(51, 0x29679 /* text_run */, 0, 0, 0x91E8B, 3);
        v->end = (int16_t)RESULT;
        STEP(52, 0x29A23 /* opening_x_draw */, 0x108, 0x98, (((I32(0x2B1F48) & 7) >> 2) + 16));
        I32(0x1376E6) = (I32(0x2B1F50) & 0xF);
        I32(0x2B1F48)++;
        STEP0(53, 0x3377B /* screen_present */);
    } while ((v->end != (int16_t)(2)) && (!(I32(0x29F200))));
    if (I32(0x29F200)) {
        STEP0(54, 0x33C55 /* palette_fade_out */);
        GIVE(0);
    }
    ;
    for (v->end = 0, v->i = 18; v->i < 22; v->i++) {
        I32(0x1376E6) = (I32(0x2B1F50) & 0xF);
        STEP(55, 0x340C8 /* back_draw */, I32(0x2B1F58), I32(0x2B1F4C), 0);
        STEP(56, 0x29A23 /* opening_x_draw */, 0x108, 0x98, v->i);
        I32(0x1376E6) = (I32(0x2B1F50) & 0xF);
        STEP0(57, 0x3377B /* screen_present */);
        STEP(58, 0x16E56 /* wait_ticks */, 6, 0);
        if (I32(0x29F200)) {
            break;
        }
    }
    if (I32(0x29F200)) {
        STEP0(59, 0x33C55 /* palette_fade_out */);
        GIVE(0);
    }
    ;
    I32(0x1376E6) = (I32(0x2B1F50) & 0xF);
    STEP(60, 0x340C8 /* back_draw */, I32(0x2B1F58), I32(0x2B1F4C), 0);
    I32(0x1376E6) = (I32(0x2B1F50) & 0xF);
    STEP0(61, 0x3377B /* screen_present */);
    if (I32(0x29F200)) {
        STEP0(62, 0x33C55 /* palette_fade_out */);
        GIVE(0);
    }
    ;
    STEP(63, 0x29679 /* text_run */, 0, 0x10, 0x91F80, 1);
    I32(0x1376E6) = (I32(0x2B1F50) & 0xF);
    STEP(64, 0x340C8 /* back_draw */, I32(0x2B1F58), I32(0x2B1F4C), 0);
    I32(0x1376E6) = (I32(0x2B1F50) & 0xF);
    STEP0(65, 0x3377B /* screen_present */);
    if (I32(0x29F200)) {
        STEP0(66, 0x33C55 /* palette_fade_out */);
        GIVE(0);
    }
    ;
    STEP(67, 0x12BB4 /* palette_set_band */, 53, 5, 2);
    I16(0x82ABC) = 1;
    STEP(68, 0x18AB5 /* sound_play_then */, 0x35, 0x29D4F);
    I32(0x923B7) = (int32_t)RESULT;
    for (v->end = 0, v->i = 0; v->i < 16; v->i++) {
        I32(0x1376E6) = (I32(0x2B1F50) & 0xF);
        STEP(69, 0x340C8 /* back_draw */, I32(0x2B1F58), I32(0x2B1F4C), 0);
        STEP(70, 0x343D2 /* layer_draw */, I32(0x2B1F54), I32(0x2B1F50), 1, 0);
        STEP(71, 0x29679 /* text_run */, 0, 0, 0x91F80, 3);
        I32(0x1376E6) = (I32(0x2B1F50) & 0xF);
        STEP0(72, 0x3377B /* screen_present */);
        STEP(73, 0x33DDC /* palette_set_dim */, 5, v->i);
        if (I32(0x29F200)) {
            break;
        }
    }
    if (I32(0x29F200)) {
        STEP(74, 0x18B66 /* sound_stop */, I32(0x923B7));
        I32(0x923B7) = 8;
        I16(0x82ABC) = 0;
        STEP0(75, 0x33C55 /* palette_fade_out */);
        GIVE(0);
    }
    do {
        I32(0x1376E6) = (I32(0x2B1F50) & 0xF);
        STEP(76, 0x340C8 /* back_draw */, I32(0x2B1F58), I32(0x2B1F4C), 0);
        STEP(77, 0x343D2 /* layer_draw */, I32(0x2B1F54), I32(0x2B1F50), 1, 0);
        STEP(78, 0x29679 /* text_run */, 0, 0, 0x91F80, 3);
        v->end = (int16_t)RESULT;
        I32(0x1376E6) = (I32(0x2B1F50) & 0xF);
        STEP0(79, 0x3377B /* screen_present */);
    } while ((v->end != (int16_t)(2)) && (!(I32(0x29F200))));
    STEP(80, 0x16E56 /* wait_ticks */, 400, 0);
    STEP(81, 0x18B66 /* sound_stop */, I32(0x923B7));
    I32(0x923B7) = 8;
    I16(0x82ABC) = 0;
    STEP0(82, 0x33C55 /* palette_fade_out */);
    if (I32(0x29F200)) {
        GIVE(0);
    }
    STEP(83, 0x11CA2 /* load_stage_map */, 0x80554, 0, 0);
    I32(0x2B1F58) = 0;
    I32(0x2B1F4C) = 0;
    I32(0x29F214) = 0;
    I32(0x29F204) = 0;
    STEP(84, 0x29679 /* text_run */, 0x20, 0x10, 0x92000, 1);
    I32(0x29F1C0) = 15;
    v->step = (-1);
    I16(0x82ABC) = 1;
    STEP(85, 0x18AB5 /* sound_play_then */, 0x13, 0x29D85);
    I32(0x923BB) = (int32_t)RESULT;
    do {
        do {
            I32(0x1376E6) = (I32(0x2B1F4C) & 0xF);
            STEP(86, 0x340C8 /* back_draw */, I32(0x2B1F58), I32(0x2B1F4C), 0);
            STEP(87, 0x29679 /* text_run */, 0, 0, 0x92000, 0x1000);
            v->end = (int16_t)RESULT;
            I32(0x1376E6) = (I32(0x2B1F4C) & 0xF);
            STEP0(88, 0x3377B /* screen_present */);
            if (!(I16(0x2AF7A4))) {
                STEP0(89, 0x33BE2 /* palette_fade_in */);
            }
            STEP(90, 0x33CDA /* palette_dim */, I32(0x29F1C0), 15);
            I32(0x29F1C0) += v->step;
            if (!(I32(0x29F1C0))) {
                v->step = 1;
            } else {
                if (I32(0x29F1C0) == 15) {
                    v->step = (-1);
                }
            }
        } while (((v->end != (int16_t)(3)) && (v->end != (int16_t)(2))) && (!(I32(0x29F200))));
        if (I32(0x29F200)) {
            STEP(91, 0x18B66 /* sound_stop */, I32(0x923BB));
            I32(0x923BB) = 8;
            I16(0x82ABC) = 0;
            STEP0(92, 0x33C55 /* palette_fade_out */);
            GIVE(0);
        }
        for (v->i = 0; v->i < 60; v->i++) {
            I32(0x1376E6) = (I32(0x2B1F4C) & 0xF);
            STEP(93, 0x29679 /* text_run */, 0, 0, 0x92000, 2);
            I32(0x1376E6) = (I32(0x2B1F4C) & 0xF);
            STEP0(94, 0x3377B /* screen_present */);
            STEP(95, 0x33CDA /* palette_dim */, I32(0x29F1C0), 15);
            I32(0x29F1C0) += v->step;
            if (!(I32(0x29F1C0))) {
                v->step = 1;
            } else {
                if (I32(0x29F1C0) == 15) {
                    v->step = (-1);
                }
            }
        }
    } while ((v->end != (int16_t)(2)) && (!(I32(0x29F200))));
    STEP(96, 0x18B66 /* sound_stop */, I32(0x923BB));
    I32(0x923BB) = 8;
    I16(0x82ABC) = 0;
    STEP0(97, 0x33C55 /* palette_fade_out */);
    GIVE(0);
}

struct options_menu {
    int32_t held;
    int32_t line;
    int32_t i;
    int32_t j;
    uint8_t button;
    uint8_t last;
    uint8_t key;
    uint8_t down;
    int16_t done;
};
const uint32_t z_options_menu = FRAME(options_menu, 0x0);
void w_options_menu(uint32_t base)
{
    struct options_menu *v = (struct options_menu *)(M + base);

    switch (PLACE(options_menu)) {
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
    case 19: goto s19;
    case 20: goto s20;
    case 21: goto s21;
    case 22: goto s22;
    case 23: goto s23;
    case 24: goto s24;
    case 25: goto s25;
    case 26: goto s26;
    case 27: goto s27;
    case 28: goto s28;
    case 29: goto s29;
    case 30: goto s30;
    case 31: goto s31;
    case 32: goto s32;
    case 33: goto s33;
    case 34: goto s34;
    case 35: goto s35;
    case 36: goto s36;
    case 37: goto s37;
    case 38: goto s38;
    case 39: goto s39;
    case 40: goto s40;
    case 41: goto s41;
    }
    STEP(1, 0x11C3B /* open_game_file */, 0x805AA);
    STEP(2, 0x33948 /* picture_read */, 0x16DBE8, 0);
    STEP(3, 0x11D3A /* load_sprite_file */, 0x8051B, 0x29B318, 0x151BE8, 0xC000, 0x246670);
    U32(0x29EFF0) = RESULT;
    if (((int32_t)(U32(0x29EFF0) - 0x151BE8)) > I32(0x82AA0)) {
        I32(0x82AA0) = ((int32_t)(U32(0x29EFF0) - 0x151BE8));
    }
    STEP(4, 0x12BB4 /* palette_set_band */, 114, 13, 3);
    STEP0(5, 0x18EAA /* music_stop */);
    v->line = 8;
    I32(0x29F200) = 0;
    U8(0x9291B) = 0;
    U8(0x9291C) &= 0x30;
    U8(0x9291D) = 0;
    U8(0x9291F) &= 0x30;
    U8(0x92920) &= 0x30;
    U8(0x92921) = 0;
    U8(0x92922) = 0;
    v->held = 0;
    v->done = 0;
    v->last = 0;
    do {
        if ((uint8_t)(U8(0x9291C) & 4) && (!((int16_t)(v->held & 4)))) {
            STEP(6, 0x189C6 /* sound_play */, 0x11);
            v->held = 4;
            v->line++;
            if (v->line > 8) {
                v->line = 0;
            }
        } else {
            if ((uint8_t)(U8(0x9291C) & 8) && (!((int16_t)(v->held & 8)))) {
                STEP(7, 0x189C6 /* sound_play */, 0x11);
                v->held = 8;
                v->line--;
                if (v->line < 0) {
                    v->line = 8;
                }
            } else {
                if (!((uint8_t)(U8(0x9291C) & 0xC))) {
                    if ((uint8_t)(U8(0x9291C) & 2) && (!((int16_t)(v->held & 2)))) {
                        v->held = 2;
                        switch (v->line) {
                        case 0:
                            STEP(8, 0x189C6 /* sound_play */, 0x23);
                            if ((int32_t)(U32(0x2B2096) & 0x3) == 1) {
                                BITS32(0x2B2096, 0, 0x3, 0);
                            } else {
                                if ((int32_t)(U32(0x2B2096) & 0x3) == 2) {
                                    BITS32(0x2B2096, 0, 0x3, 1);
                                } else {
                                    BITS32(0x2B2096, 0, 0x3, 2);
                                }
                            }
                            STEP0(9, 0x28CD5 /* options_check */);
                            STEP0(10, 0x28EED /* options_apply */);
                            if ((int32_t)(U32(0x2B2096) & 0x3) == 2) {
                                STEP0(11, 0x353FC /* joystick_setup */);
                            }
                            break;
                        case 7:
                            STEP(12, 0x189C6 /* sound_play */, 0x23);
                            if (U8(0x2B209A) > (uint8_t)(0)) {
                                U8(0x2B209A)--;
                            } else {
                                U8(0x2B209A) = 5;
                            }
                            STEP0(13, 0x28CD5 /* options_check */);
                            break;
                        }
                    } else {
                        if ((uint8_t)(U8(0x9291C) & 1) && (!((int16_t)(v->held & 1)))) {
                            v->held = 1;
                            switch (v->line) {
                            case 0:
                                STEP(14, 0x189C6 /* sound_play */, 0x23);
                                if ((int32_t)(U32(0x2B2096) & 0x3) == 1) {
                                    BITS32(0x2B2096, 0, 0x3, 2);
                                } else {
                                    if ((int32_t)(U32(0x2B2096) & 0x3) == 2) {
                                        BITS32(0x2B2096, 0, 0x3, 0);
                                    } else {
                                        BITS32(0x2B2096, 0, 0x3, 1);
                                    }
                                }
                                STEP0(15, 0x28CD5 /* options_check */);
                                STEP0(16, 0x28EED /* options_apply */);
                                if ((int32_t)(U32(0x2B2096) & 0x3) == 1) {
                                    STEP0(17, 0x353FC /* joystick_setup */);
                                }
                                break;
                            case 7:
                                STEP(18, 0x189C6 /* sound_play */, 0x23);
                                U8(0x2B209A)++;
                                if (U8(0x2B209A) >= (uint8_t)(6)) {
                                    U8(0x2B209A) = 0;
                                }
                                STEP0(19, 0x28CD5 /* options_check */);
                                break;
                            }
                        } else {
                            if (!((uint8_t)(U8(0x9291C) & 0xF))) {
                                v->held = 0;
                            }
                        }
                    }
                }
            }
        }
        if ((v->line >= 1) && (v->line <= 5)) {
            v->key = U8(0x9291B);
            if (v->key) {
                for (v->i = 0; v->i < (536u / 8u); v->i++) {
                    if (v->key == U8(0x91214 + (uint32_t)(v->i) * 0x8)) {
                        break;
                    }
                }
                if ((v->i < 67) && (U8(0x2B20B8 + (uint32_t)((v->line - 1)) * 0x9) != v->i)) {
                    for (v->j = 0; v->j < (45u / 9u); v->j++) {
                        if (U8(0x2B20B8 + (uint32_t)(v->j) * 0x9) == v->i) {
                            U8(0x2B20B8 + (uint32_t)(v->j) * 0x9) = U8(0x2B20B8 + (uint32_t)((v->line - 1)) * 0x9);
                        }
                    }
                    STEP(20, 0x189C6 /* sound_play */, 0x23);
                    U8(0x2B20B8 + (uint32_t)((v->line - 1)) * 0x9) = v->i;
                    STEP0(21, 0x28CD5 /* options_check */);
                    STEP0(22, 0x28EED /* options_apply */);
                }
                ;
                U8(0x9291B) = 0;
            }
            v->down = U8(0x9291E);
            if (!((uint8_t)(v->down & 0x10))) {
                v->button = 0x10;
            } else {
                if (!((uint8_t)(v->down & 0x20))) {
                    v->button = 0x20;
                } else {
                    if ((I32(0x2B2096) & 2) && (!((uint8_t)(v->down & 0x40)))) {
                        v->button = 0x40;
                    } else {
                        if ((I32(0x2B2096) & 2) && (!((uint8_t)(v->down & 0x80)))) {
                            v->button = 0x80;
                        } else {
                            v->button = 0;
                        }
                    }
                }
            }
            if (((v->button != v->last) && v->button) && (I32(0x2B2096) & 1)) {
                for (v->i = 0; v->i < (24u / 8u); v->i++) {
                    if (v->button == U8(0x9142C + (uint32_t)(v->i) * 0x8)) {
                        break;
                    }
                }
                if (v->line > 2) {
                    STEP(23, 0x189C6 /* sound_play */, 0x12);
                    v->i = 3;
                }
                if ((v->i < 3) && (U8(0x2B20E5 + (uint32_t)((v->line - 1)) * 0x9) != v->i)) {
                    for (v->j = 0; v->j < (uint32_t)(2); v->j++) {
                        if (U8(0x2B20E5 + (uint32_t)(v->j) * 0x9) == v->i) {
                            U8(0x2B20E5 + (uint32_t)(v->j) * 0x9) = U8(0x2B20E5 + (uint32_t)((v->line - 1)) * 0x9);
                        }
                    }
                    STEP(24, 0x189C6 /* sound_play */, 0x23);
                    U8(0x2B20E5 + (uint32_t)((v->line - 1)) * 0x9) = v->i;
                    STEP0(25, 0x28CD5 /* options_check */);
                    STEP0(26, 0x28EED /* options_apply */);
                }
            }
            v->last = v->button;
            if (v->button && (I32(0x2B2096) & 2)) {
                for (v->i = 0; v->i < (40u / 8u); v->i++) {
                    if (v->button == U8(0x91444 + (uint32_t)(v->i) * 0x8)) {
                        break;
                    }
                }
                if (v->i < 5) {
                    for (v->key = 0, v->j = 0; v->j < 5; v->j++) {
                        if (U8(0x2B2112 + (uint32_t)(v->j) * 0x9) == v->i) {
                            if ((v->j < 2) && (!(U8(0x2B2112 + (uint32_t)((v->line - 1)) * 0x9)))) {
                                STEP(27, 0x189C6 /* sound_play */, 0x12);
                                v->i = 5;
                                break;
                            }
                            U8(0x2B2112 + (uint32_t)(v->j) * 0x9) = U8(0x2B2112 + (uint32_t)((v->line - 1)) * 0x9);
                        }
                    }
                    if (v->i < 5) {
                        STEP(28, 0x189C6 /* sound_play */, 0x23);
                        U8(0x2B2112 + (uint32_t)((v->line - 1)) * 0x9) = v->i;
                        STEP0(29, 0x28CD5 /* options_check */);
                        STEP0(30, 0x28EED /* options_apply */);
                    }
                }
            }
        }
        if ((uint8_t)(U8(0x9291C) & 0x80) && (v->line == 6)) {
            U8(0x9291C) &= (~0x80);
            U8(0x9291F) &= (~0x80);
            U8(0x92920) &= (~0x80);
            U8(0x9291B) = 0;
            STEP0(31, 0x28ED1 /* options_defaults */);
            STEP0(32, 0x28EED /* options_apply */);
        }
        I32(0x1376E6) = 0;
        STEP(33, 0x33986 /* picture_draw */, 0x16DBE8, 0);
        STEP(34, 0x2A738 /* options_buttons_draw */, v->line);
        STEP(35, 0x2A830 /* options_other_draw */, v->line);
        STEP0(36, 0x3377B /* screen_present */);
        if (!(I16(0x2AF7A4))) {
            STEP0(37, 0x33BE2 /* palette_fade_in */);
        }
        if ((I16(0x2AF7A4) && (uint8_t)(U8(0x9291C) & 0x80)) && (v->line == 8)) {
            U8(0x9291C) &= (~0x80);
            U8(0x9291F) &= (~0x80);
            U8(0x92920) &= (~0x80);
            U8(0x9291B) = 0;
            STEP(38, 0x189C6 /* sound_play */, 0xF);
            v->done = 1;
        }
    } while (!(v->done));
    STEP0(39, 0x33C55 /* palette_fade_out */);
    STEP0(40, 0x28EED /* options_apply */);
    I32(0x82AC2) = U8(0x2B209B);
    I32(0x82AC6) = U8(0x2B209C);
    STEP0(41, 0x353FC /* joystick_setup */);
    U8(0x9291B) = 0;
    U8(0x9291C) &= 0x30;
    U8(0x9291D) = 0;
    U8(0x9291F) &= 0x30;
    U8(0x92920) &= 0x30;
    U8(0x92921) = 0;
    U8(0x92922) = 0;
    I32(0x29F200) = 0;
    GIVE(0);
}

struct ending {
    int32_t count;
    int32_t y;
    int32_t flash;
    int32_t dark;
    int32_t step;
    int32_t wait;
    int32_t x;
    int32_t n;
    int32_t part;
    int32_t i;
    int32_t set;
};
const uint32_t z_ending = FRAME(ending, 0x8F8);
void w_ending(uint32_t base)
{
    struct ending *v = (struct ending *)(M + base);
    uint32_t at = base + ROUND(sizeof *v);

    switch (PLACE(ending)) {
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
    case 19: goto s19;
    case 20: goto s20;
    case 21: goto s21;
    case 22: goto s22;
    case 23: goto s23;
    case 24: goto s24;
    case 25: goto s25;
    case 26: goto s26;
    case 27: goto s27;
    case 28: goto s28;
    case 29: goto s29;
    case 30: goto s30;
    case 31: goto s31;
    case 32: goto s32;
    case 33: goto s33;
    case 34: goto s34;
    case 35: goto s35;
    case 36: goto s36;
    case 37: goto s37;
    case 38: goto s38;
    case 39: goto s39;
    case 40: goto s40;
    case 41: goto s41;
    case 42: goto s42;
    case 43: goto s43;
    case 44: goto s44;
    case 45: goto s45;
    case 46: goto s46;
    case 47: goto s47;
    case 48: goto s48;
    case 49: goto s49;
    case 50: goto s50;
    case 51: goto s51;
    case 52: goto s52;
    case 53: goto s53;
    case 54: goto s54;
    case 55: goto s55;
    }
    v->part = 0;
    v->count = 0;
    v->wait = 0;
    v->flash = 0;
    v->dark = 15;
    v->x = 0;
    v->y = 0;
    STEP(1, 0x11D7D /* load_stage_blocks */, 0x805BA, 0, 0x80, 0x245710);
    STEP(2, 0x11CA2 /* load_stage_map */, 0x805C4, 0, 0x80);
    STEP(3, 0x11D7D /* load_stage_blocks */, 0x805CE, 1, 1, 0x245710);
    STEP(4, 0x11CA2 /* load_stage_map */, 0x805D8, 1, 0);
    STEP(5, 0x11E89 /* copy_layer */, 2, 1);
    STEP(6, 0x11CA2 /* load_stage_map */, 0x805E2, 2, 0);
    STEP0(7, 0x18EAA /* music_stop */);
    STEP(8, 0x18C14 /* music_load */, 0x805EC, 0, 0x295F18, 0x5400);
    U32(0x29EFF0) = RESULT;
    for (v->i = 0x30; v->i < 0x90; v->i++) {
        U32(0x283EB0 + (uint32_t)(v->i) * 0x8) = 0;
        I32((0x283EB0 + (uint32_t)(v->i) * 0x8) + 0x4) = 0;
    }
    STEP(9, 0x188BD /* sound_load */, 0x805F7, 0x73, U32(0x29EFD0), ((int32_t)(0x283EB0 - U32(0x29EFD0))));
    U32(0x29EFF0) = RESULT;
    STEP(10, 0x11D3A /* load_sprite_file */, 0x80601, 0x28A1C8, 0x15DBE8, 0x3DF00, 0x245290);
    for (v->i = 0, v->set = 32; v->i < 6; v->set++, v->i++) {
        STEP(11, 0x12BB4 /* palette_set_band */, v->set, v->i, 3);
    }
    STEP(12, 0x12BB4 /* palette_set_band */, 8, 6, 3);
    STEP(13, 0x12BB4 /* palette_set_band */, 9, 7, 3);
    STEP(14, 0x12BB4 /* palette_set_band */, 43, 11, 3);
    STEP(15, 0x12BB4 /* palette_set_band */, 0, 8, 3);
    I32(0x29F200) = 0;
    U8(0x9291B) = 0;
    U8(0x9291C) &= 0x30;
    U8(0x9291D) = 0;
    U8(0x9291F) &= 0x30;
    U8(0x92920) &= 0x30;
    U8(0x92921) = 0;
    U8(0x92922) = 0;
    I32(0x29F214) = 0x40;
    I32(0x29F204) = 0;
    v->step = 0;
    I32(at + 0x25) = 0x60;
    I32(at + 0x31) = 0x40;
    U8(at + 0x7F) = 0;
    I16(at + 0x7D) = 0;
    STEP(16, 0x121E9 /* object_set_frame */, at, 0x28A1C8);
    for (v->i = 0; v->i < 10; v->i++) {
        U16((at + 0xC0 + (uint32_t)(v->i) * 0xBF) + 0x19) = 0;
        U16((at + 0xC0 + (uint32_t)(v->i) * 0xBF) + 0x1B) = 0;
    }
    I32(0x137702) = 0xB8;
    I32(0x137706) = 0x60;
    I32(0x2AFE8C) = 0xF8;
    I32(0x2AFE98) = (-16);
    U8(0x2AFEE6) = 0x80;
    STEP(17, 0x121E9 /* object_set_frame */, 0x2AFE67, 0x293688);
    I16(0x2AFEE4) = 0;
    I32(0x29F1C0) = 15;
    while ((v->part < 5) || (v->dark >= 0)) {
        I32(0x1376E6) = (I32(0x29F204) & 0xF);
        STEP(18, 0x340C8 /* back_draw */, 0, 0, 0);
        if ((I16(at + 0x7D)++) > (int16_t)(8)) {
            I16(at + 0x7D) = 0;
            I32(at + 0x31)++;
        }
        STEP(19, 0x121E9 /* object_set_frame */, at, 0x28A1C8);
        STEP(20, 0x34C48 /* sprite_setup */, 0, 0, at, U32(at + 0x1D), 0x248490);
        STEP(21, 0x34D1A /* sprite_draw */, 0, 0x248490);
        for (v->i = 0; v->i < v->count; v->i++) {
            if (I32((at + 0xC0 + (uint32_t)(v->i) * 0xBF) + 0x1B) & 0x80) {
                STEP(22, 0x2AFCF /* ending_boom */, I32(at + 0x25), I32(at + 0x31), (at + 0xC0 + (uint32_t)(v->i) * 0xBF), 1);
            }
        }
        if (v->wait > 3) {
            v->wait = 0;
            if (v->count < 10) {
                { uint32_t t1 = 0; uint32_t t2 = (at + 0xC0 + (uint32_t)(((++v->count) - 1)) * 0xBF); uint32_t t3 = I32(at + 0x31); uint32_t t4 = I32(at + 0x25); STEP(23, 0x2AFCF /* ending_boom */, t4, t3, t2, t1); }
                v->flash = 1;
            } else {
                for (v->i = 0; v->i < v->count; v->i++) {
                    if (!(I32((at + 0xC0 + (uint32_t)(v->i) * 0xBF) + 0x1B) & 0x80)) {
                        STEP(24, 0x2AFCF /* ending_boom */, I32(at + 0x25), I32(at + 0x31), (at + 0xC0 + (uint32_t)(v->i) * 0xBF), 0);
                        v->flash = 1;
                        break;
                    }
                }
            }
        } else {
            v->wait++;
        }
        STEP0(25, 0x2AE94 /* ending_x */);
        STEP(26, 0x343D2 /* layer_draw */, I32(0x29F214), I32(0x29F204), 1, 0);
        if ((I32(at + 0x39 + 0x14) == 0xB0) && (v->part < 1)) {
            v->part = 1;
            v->n = 0;
        } else {
            if ((I32(at + 0x39 + 0x1C) == 0xB0) && (v->part < 2)) {
                v->part = 2;
                v->n = 0;
            } else {
                if ((I32(at + 0x39 + 0x24) == 0xB0) && (v->part < 3)) {
                    v->part = 3;
                    v->n = 0;
                } else {
                    if ((I32(at + 0x39 + 0x2C) == 0xB0) && (v->part < 4)) {
                        v->part = 4;
                        v->n = 0;
                    }
                }
            }
        }
        if (v->part > 0) {
            I32((at + 0x838) + 0x25) = I32(at + 0x39 + 0x10);
            I32((at + 0x838) + 0x31) = 0xB0;
            U8((at + 0x838) + 0x7F) = 0;
            switch (v->part) {
            case 1:
                STEP(27, 0x121E9 /* object_set_frame */, (at + 0x838), (0x28A1C8 + (uint32_t)(((v->n >> 2) + 11)) * 0x58));
                if (v->n < 11) {
                    v->n++;
                } else {
                    v->n = 0;
                }
                break;
            case 2:
                STEP(28, 0x121E9 /* object_set_frame */, (at + 0x838), (0x28A1C8 + (uint32_t)(((v->n >> 2) + 14)) * 0x58));
                if (v->n < 11) {
                    v->n++;
                } else {
                    v->n = 0;
                }
                break;
            case 3:
                STEP(29, 0x121E9 /* object_set_frame */, (at + 0x838), (0x28A1C8 + (uint32_t)(((v->n >> 2) + 17)) * 0x58));
                if (v->n < 11) {
                    v->n++;
                } else {
                    v->n = 0;
                }
                break;
            case 4:
                STEP(30, 0x121E9 /* object_set_frame */, (at + 0x838), (0x28A1C8 + (uint32_t)(((v->n >> 2) + 20)) * 0x58));
                if (v->n < 23) {
                    v->n++;
                } else {
                    v->part++;
                    STEP(31, 0x189C6 /* sound_play */, 0x73);
                }
                break;
            case 5:
                I32(0x29F1C0) = (v->dark + 16);
                v->flash = 1;
                v->dark--;
                break;
            }
            STEP(32, 0x34C48 /* sprite_setup */, 0, 0, (at + 0x838), U32((at + 0x838) + 0x1D), 0x248490);
            STEP(33, 0x34D1A /* sprite_draw */, 0, 0x248490);
        }
        I32(0x1376E6) = (I32(0x29F204) & 0xF);
        STEP0(34, 0x3377B /* screen_present */);
        if (!(I16(0x2AF7A4))) {
            STEP0(35, 0x33BE2 /* palette_fade_in */);
        } else {
            STEP(36, 0x12BB4 /* palette_set_band */, (v->flash + 43), 11, 3);
            STEP(37, 0x12BB4 /* palette_set_band */, (v->flash + 45), 8, 3);
            if (I32(0x29F1C0) < 16) {
                STEP(38, 0x33CDA /* palette_dim */, (I32(0x29F1C0) & 0xF), (I32(0x29F1C0) & 0xF));
            } else {
                STEP(39, 0x33D55 /* palette_glow */, (I32(0x29F1C0) & 0xF), (I32(0x29F1C0) & 0xF));
            }
            v->flash = 0;
        }
        if ((v->step > 3) && (I32(0x29F214) > 0)) {
            I32(0x29F214)--;
        }
        if (v->step > 3) {
            v->step = 0;
        } else {
            v->step++;
        }
        if ((I32(0x29F200) && I16(0x2AF7A4)) && (v->part < 5)) {
            break;
        }
    }
    STEP(40, 0x16E56 /* wait_ticks */, 100, 1);
    if (!(I32(0x29F200))) {
        STEP(41, 0x12BB4 /* palette_set_band */, 44, 11, 1);
        STEP(42, 0x12BB4 /* palette_set_band */, 46, 8, 1);
        for (v->n = 0; v->n < 16; v->n++) {
            I32(0x1376E6) = (I32(0x29F204) & 0xF);
            STEP(43, 0x340C8 /* back_draw */, 0, 0, 0);
            STEP0(44, 0x2AE94 /* ending_x */);
            STEP(45, 0x343D2 /* layer_draw */, I32(0x29F214), I32(0x29F204), 1, 0);
            I32(0x1376E6) = (I32(0x29F204) & 0xF);
            STEP0(46, 0x3377B /* screen_present */);
            STEP(47, 0x33D55 /* palette_glow */, v->n, 15);
        }
        STEP(48, 0x18D32 /* music_play */, 0, 0);
        v->n = 0;
        while (v->y < 0x2E0) {
            I32(0x1376E6) = (I32(0x29F204) & 0xF);
            STEP(49, 0x340C8 /* back_draw */, 0, 0, 0);
            STEP0(50, 0x2AE94 /* ending_x */);
            STEP(51, 0x343D2 /* layer_draw */, I32(0x29F214), I32(0x29F204), 1, 0);
            STEP(52, 0x343D2 /* layer_draw */, v->x, v->y, 2, 1);
            I32(0x1376E6) = (I32(0x29F204) & 0xF);
            STEP0(53, 0x3377B /* screen_present */);
            if (v->n > 3) {
                v->n = 0;
                v->y++;
            } else {
                v->n++;
            }
            if (I32(0x29F200)) {
                break;
            }
        }
        STEP(54, 0x18DD4 /* music_set_volume */, 0, 500);
    }
    STEP0(55, 0x33C55 /* palette_fade_out */);
    GIVE(0);
}

struct credits {
    int32_t y;
    int32_t i;
    int16_t end;
};
const uint32_t z_credits = FRAME(credits, 0x0);
void w_credits(uint32_t base)
{
    struct credits *v = (struct credits *)(M + base);

    switch (PLACE(credits)) {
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
    case 19: goto s19;
    case 20: goto s20;
    case 21: goto s21;
    case 22: goto s22;
    case 23: goto s23;
    case 24: goto s24;
    case 25: goto s25;
    case 26: goto s26;
    case 27: goto s27;
    case 28: goto s28;
    case 29: goto s29;
    case 30: goto s30;
    case 31: goto s31;
    case 32: goto s32;
    case 33: goto s33;
    case 34: goto s34;
    case 35: goto s35;
    case 36: goto s36;
    case 37: goto s37;
    case 38: goto s38;
    case 39: goto s39;
    case 40: goto s40;
    case 41: goto s41;
    case 42: goto s42;
    case 43: goto s43;
    case 44: goto s44;
    case 45: goto s45;
    case 46: goto s46;
    case 47: goto s47;
    case 48: goto s48;
    case 49: goto s49;
    case 50: goto s50;
    case 51: goto s51;
    }
    v->y = 0;
    STEP(1, 0x11D7D /* load_stage_blocks */, 0x8060D, 0, 0x80, 0x245710);
    STEP(2, 0x11CA2 /* load_stage_map */, 0x80619, 0, 0x80);
    STEP(3, 0x11D7D /* load_stage_blocks */, 0x80625, 1, 1, 0x245A10);
    STEP(4, 0x11CA2 /* load_stage_map */, 0x80631, 1, 0);
    STEP0(5, 0x18EAA /* music_stop */);
    STEP(6, 0x18C14 /* music_load */, 0x8063D, 0, 0x295F18, 0x5400);
    U32(0x29EFF0) = RESULT;
    STEP(7, 0x18C14 /* music_load */, 0x80647, 1, U32(0x29EFF0), ((int32_t)(0x29B318 - U32(0x29EFF0))));
    U32(0x29EFF0) = RESULT;
    for (v->i = 0x30; v->i < 0x90; v->i++) {
        U32(0x283EB0 + (uint32_t)(v->i) * 0x8) = 0;
        I32((0x283EB0 + (uint32_t)(v->i) * 0x8) + 0x4) = 0;
    }
    STEP(8, 0x12BB4 /* palette_set_band */, 48, 0, 3);
    STEP(9, 0x12BB4 /* palette_set_band */, 33, 1, 3);
    STEP(10, 0x12BB4 /* palette_set_band */, 34, 2, 3);
    STEP(11, 0x12BB4 /* palette_set_band */, 35, 3, 3);
    I32(0x29F200) = 0;
    U8(0x9291B) = 0;
    U8(0x9291C) &= 0x30;
    U8(0x9291D) = 0;
    U8(0x9291F) &= 0x30;
    U8(0x92920) &= 0x30;
    U8(0x92921) = 0;
    U8(0x92922) = 0;
    I32(0x29F214) = 0;
    I32(0x29F204) = 0;
    STEP(12, 0x18D32 /* music_play */, 0, 0);
    while (v->y < 0x620) {
        I32(0x1376E6) = (I32(0x29F204) & 0xF);
        STEP(13, 0x340C8 /* back_draw */, 0, 0, 0);
        STEP(14, 0x343D2 /* layer_draw */, 0, v->y, 1, 1);
        I32(0x1376E6) = (I32(0x29F204) & 0xF);
        STEP0(15, 0x3377B /* screen_present */);
        if (!(I16(0x2AF7A4))) {
            STEP0(16, 0x33BE2 /* palette_fade_in */);
        }
        v->y++;
        if (I32(0x29F200)) {
            break;
        }
    }
    STEP(17, 0x16E56 /* wait_ticks */, 400, 0);
    if (!(I32(0x29F200))) {
        STEP(18, 0x18DD4 /* music_set_volume */, 0, 500);
        STEP(19, 0x16E56 /* wait_ticks */, 50, 1);
        STEP(20, 0x18D32 /* music_play */, 1, 0);
        for (v->i = 0; v->i < 128; v->i++) {
            I32(0x1376E6) = (I32(0x29F204) & 0xF);
            STEP(21, 0x340C8 /* back_draw */, 0, 0, 0);
            I32(0x1376E6) = (I32(0x29F204) & 0xF);
            STEP0(22, 0x3377B /* screen_present */);
            switch (v->i) {
            case 0:
                STEP(23, 0x12BB4 /* palette_set_band */, 36, 2, 3);
                break;
            case 0x10:
                STEP(24, 0x12BB4 /* palette_set_band */, 37, 2, 3);
                break;
            case 0x20:
                STEP(25, 0x12BB4 /* palette_set_band */, 38, 2, 3);
                break;
            case 0x30:
                STEP(26, 0x12BB4 /* palette_set_band */, 39, 2, 3);
                break;
            case 0x40:
                STEP(27, 0x12BB4 /* palette_set_band */, 40, 3, 3);
                break;
            case 0x48:
                STEP(28, 0x12BB4 /* palette_set_band */, 41, 3, 3);
                break;
            case 0x50:
                STEP(29, 0x12BB4 /* palette_set_band */, 42, 3, 3);
                break;
            case 0x58:
                STEP(30, 0x12BB4 /* palette_set_band */, 43, 3, 3);
                break;
            case 0x60:
                STEP(31, 0x12BB4 /* palette_set_band */, 44, 3, 3);
                break;
            case 0x68:
                STEP(32, 0x12BB4 /* palette_set_band */, 45, 3, 3);
                break;
            case 0x70:
                STEP(33, 0x12BB4 /* palette_set_band */, 46, 3, 3);
                break;
            case 0x78:
                STEP(34, 0x12BB4 /* palette_set_band */, 47, 3, 3);
                break;
            }
            if (I16(0x2AF78C)) {
                STEP(35, 0x33CDA /* palette_dim */, I32(0x29F1C4), I32(0x29F1C4));
            }
        }
        if (!(I32(0x29F200))) {
            STEP(36, 0x12BB4 /* palette_set_band */, 114, 13, 3);
            STEP(37, 0x33CDA /* palette_dim */, I32(0x29F1C4), I32(0x29F1C4));
            STEP(38, 0x29679 /* text_run */, 0x40, 0x98, 0x9243F, 1);
            do {
                I32(0x1376E6) = (I32(0x29F204) & 0xF);
                STEP(39, 0x340C8 /* back_draw */, 0, 0, 0);
                STEP(40, 0x29679 /* text_run */, 0, 0, 0x9243F, 0);
                v->end = (int16_t)RESULT;
                I32(0x1376E6) = (I32(0x29F204) & 0xF);
                STEP0(41, 0x3377B /* screen_present */);
                STEP(42, 0x16E56 /* wait_ticks */, 12, 0);
            } while ((v->end != (int16_t)(2)) && (!(I32(0x29F200))));
            STEP(43, 0x16E56 /* wait_ticks */, 300, 0);
            if (!(I32(0x29F200))) {
                STEP(44, 0x29679 /* text_run */, 0x40, 0x98, 0x924AF, 1);
                do {
                    I32(0x1376E6) = (I32(0x29F204) & 0xF);
                    STEP(45, 0x340C8 /* back_draw */, 0, 0, 0);
                    STEP(46, 0x29679 /* text_run */, 0, 0, 0x924AF, 0);
                    v->end = (int16_t)RESULT;
                    I32(0x1376E6) = (I32(0x29F204) & 0xF);
                    STEP0(47, 0x3377B /* screen_present */);
                    STEP(48, 0x16E56 /* wait_ticks */, 12, 0);
                } while ((v->end != (int16_t)(2)) && (!(I32(0x29F200))));
                STEP(49, 0x16E56 /* wait_ticks */, 800, 0);
                STEP(50, 0x18DD4 /* music_set_volume */, 0, 500);
            }
        }
    }
    STEP0(51, 0x33C55 /* palette_fade_out */);
    GIVE(0);
}

struct save_screen {
    int16_t paused;
    int32_t i;
    int32_t line;
    int32_t held;
    int32_t cursor;
    uint8_t last;
    int32_t level;
    int32_t n;
    uint32_t step;
    int16_t done;
};
const uint32_t z_save_screen = FRAME(save_screen, 0x20);
void w_save_screen(uint32_t base)
{
    struct save_screen *v = (struct save_screen *)(M + base);
    uint32_t at = base + ROUND(sizeof *v);

    switch (PLACE(save_screen)) {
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
    case 19: goto s19;
    case 20: goto s20;
    case 21: goto s21;
    case 22: goto s22;
    case 23: goto s23;
    case 24: goto s24;
    case 25: goto s25;
    case 26: goto s26;
    case 27: goto s27;
    case 28: goto s28;
    case 29: goto s29;
    case 30: goto s30;
    case 31: goto s31;
    case 32: goto s32;
    case 33: goto s33;
    case 34: goto s34;
    case 35: goto s35;
    case 36: goto s36;
    case 37: goto s37;
    case 38: goto s38;
    case 39: goto s39;
    case 40: goto s40;
    case 41: goto s41;
    case 42: goto s42;
    }
    v->paused = (int16_t)ARG(save_screen, 0);
    v->done = 0;
    I16(0x82ABC) = 0;
    if (!(v->paused)) {
        STEP0(1, 0x18EAA /* music_stop */);
        STEP(2, 0x18C14 /* music_load */, 0x8026A, 1, 0x295F18, 0x5400);
        U32(0x29EFF0) = RESULT;
    } else {
        STEP(3, 0x18E14 /* music_fade */, 0, 500);
    }
    for (v->i = 0; v->i < 256; v->i++) {
        U8(0x29EC30 + (uint32_t)(v->i) * 0x3) = U8(0x1D80E8 + (uint32_t)(v->i) * 0x3);
        U8((0x29EC30 + (uint32_t)(v->i) * 0x3) + 0x1) = U8((0x1D80E8 + (uint32_t)(v->i) * 0x3) + 0x1);
        U8((0x29EC30 + (uint32_t)(v->i) * 0x3) + 0x2) = U8((0x1D80E8 + (uint32_t)(v->i) * 0x3) + 0x2);
    }
    STEP0(4, 0x33C55 /* palette_fade_out */);
    v->level = 31;
    v->step = (-1);
    STEP0(5, 0x2BCBE /* saves_read */);
    if (!(v->paused)) {
        STEP(6, 0x11C3B /* open_game_file */, 0x80681);
        STEP(7, 0x33948 /* picture_read */, 0x16DBE8, 0);
    } else {
        E_memset(0x1D80E8, 0, (uint32_t)(768));
    }
    STEP(8, 0x11D3A /* load_sprite_file */, 0x8051B, 0x29B318, 0x151BE8, 0xC000, 0x246670);
    U32(0x29EFF0) = RESULT;
    if (((int32_t)(U32(0x29EFF0) - 0x151BE8)) > I32(0x82AA0)) {
        I32(0x82AA0) = ((int32_t)(U32(0x29EFF0) - 0x151BE8));
    }
    STEP(9, 0x12BB4 /* palette_set_band */, 114, 13, 3);
    STEP0(10, 0x3353E /* save_sounds_load */);
    if (v->paused) {
        U8(0x1D80E8) = 0x3F;
        U8(0x1D80E9) = 0;
        U8(0x1D80EA) = 0;
    }
    v->cursor = (-1);
    v->line = 0;
    I32(0x29F200) = 0;
    U8(0x9291B) = 0;
    U8(0x9291C) &= 0x30;
    U8(0x9291D) = 0;
    U8(0x9291F) &= 0x30;
    U8(0x92920) &= 0x30;
    U8(0x92921) = 0;
    U8(0x92922) = 0;
    v->last = 0;
    v->held = 0;
    v->n = 0;
    if (!(v->paused)) {
        STEP(11, 0x18D32 /* music_play */, 1, 0);
    } else {
        I16(0x82ABC) = 1;
        STEP(12, 0x18AB5 /* sound_play_then */, 0x13, 0x29D85);
        I32(0x923BB) = (int32_t)RESULT;
    }
    do {
        if (U8(0x9291B) != v->last) {
            v->last = U8(0x9291B);
            v->held = MENDS ? 0 : 2;
            if ((v->last == (uint8_t)(14)) && (v->cursor >= 0)) {
                STEP(13, 0x189C6 /* sound_play */, 0x11);
                if (v->cursor > 0) {
                    U8(0x2B1F60 + (uint32_t)((v->line - 2)) * 0x1F + (uint32_t)((v->cursor--))) = 0;
                } else {
                    U8(0x2B1F60 + (uint32_t)((v->line - 2)) * 0x1F + (uint32_t)(v->cursor)) = 32;
                }
            } else {
                if ((v->cursor >= 0) && (v->cursor < 11)) {
                    for (v->i = 0; v->i < (96u / 2u); v->i++) {
                        if (U8(0x92529 + (uint32_t)(v->i) * 0x2) == v->last) {
                            break;
                        }
                    }
                    if (v->i < 48) {
                        STEP(14, 0x189C6 /* sound_play */, 0x11);
                        U8(0x2B1F60 + (uint32_t)((v->line - 2)) * 0x1F + (uint32_t)(v->cursor)) = U8((0x92529 + (uint32_t)(v->i) * 0x2) + 0x1);
                        if (v->cursor < 11) {
                            v->cursor++;
                            U8(0x2B1F60 + (uint32_t)((v->line - 2)) * 0x1F + (uint32_t)(v->cursor)) = 32;
                            U8(0x2B1F60 + (uint32_t)((v->line - 2)) * 0x1F + (uint32_t)((v->cursor + 1))) = 0;
                        }
                    } else {
                        STEP(15, 0x189C6 /* sound_play */, 0x23);
                    }
                }
            }
        } else {
            if ((uint8_t)(U8(0x9291C) & 4) && (!(v->held & 4))) {
                v->held = 4;
                if (v->cursor < 0) {
                    STEP(16, 0x189C6 /* sound_play */, 0x11);
                    v->line++;
                    if ((!(v->paused)) && (v->line == 1)) {
                        v->line = 2;
                    } else {
                        if (v->line > 11) {
                            v->line = 0;
                        }
                    }
                } else {
                    STEP(17, 0x189C6 /* sound_play */, 0x23);
                    if (U8(0x2B1F60 + (uint32_t)((v->line - 2)) * 0x1F + (uint32_t)(v->cursor)) == (uint8_t)(32)) {
                        U8(0x2B1F60 + (uint32_t)((v->line - 2)) * 0x1F + (uint32_t)(v->cursor)) = 90;
                    } else {
                        if (U8(0x2B1F60 + (uint32_t)((v->line - 2)) * 0x1F + (uint32_t)(v->cursor)) == (uint8_t)(48)) {
                            U8(0x2B1F60 + (uint32_t)((v->line - 2)) * 0x1F + (uint32_t)(v->cursor)) = 32;
                        } else {
                            if (U8(0x2B1F60 + (uint32_t)((v->line - 2)) * 0x1F + (uint32_t)(v->cursor)) == (uint8_t)(65)) {
                                U8(0x2B1F60 + (uint32_t)((v->line - 2)) * 0x1F + (uint32_t)(v->cursor)) = 57;
                            } else {
                                U8(0x2B1F60 + (uint32_t)((v->line - 2)) * 0x1F + (uint32_t)(v->cursor))--;
                            }
                        }
                    }
                }
            } else {
                if ((uint8_t)(U8(0x9291C) & 8) && (!(v->held & 8))) {
                    v->held = 8;
                    if (v->cursor < 0) {
                        STEP(18, 0x189C6 /* sound_play */, 0x11);
                        v->line--;
                        if ((!(v->paused)) && (v->line == 1)) {
                            v->line = 0;
                        } else {
                            if (v->line < 0) {
                                v->line = 11;
                            }
                        }
                    } else {
                        STEP(19, 0x189C6 /* sound_play */, 0x23);
                        if (U8(0x2B1F60 + (uint32_t)((v->line - 2)) * 0x1F + (uint32_t)(v->cursor)) == (uint8_t)(32)) {
                            U8(0x2B1F60 + (uint32_t)((v->line - 2)) * 0x1F + (uint32_t)(v->cursor)) = 48;
                        } else {
                            if (U8(0x2B1F60 + (uint32_t)((v->line - 2)) * 0x1F + (uint32_t)(v->cursor)) == (uint8_t)(57)) {
                                U8(0x2B1F60 + (uint32_t)((v->line - 2)) * 0x1F + (uint32_t)(v->cursor)) = 65;
                            } else {
                                if (U8(0x2B1F60 + (uint32_t)((v->line - 2)) * 0x1F + (uint32_t)(v->cursor)) == (uint8_t)(90)) {
                                    U8(0x2B1F60 + (uint32_t)((v->line - 2)) * 0x1F + (uint32_t)(v->cursor)) = 32;
                                } else {
                                    U8(0x2B1F60 + (uint32_t)((v->line - 2)) * 0x1F + (uint32_t)(v->cursor))++;
                                }
                            }
                        }
                    }
                } else {
                    if ((uint8_t)(U8(0x9291C) & 2) && (!(v->held & 2))) {
                        v->held = 2;
                        if (v->cursor >= 0) {
                            STEP(20, 0x189C6 /* sound_play */, 0x11);
                            if (v->cursor > 0) {
                                U8(0x2B1F60 + (uint32_t)((v->line - 2)) * 0x1F + (uint32_t)((v->cursor--))) = 0;
                            } else {
                                U8(0x2B1F60 + (uint32_t)((v->line - 2)) * 0x1F + (uint32_t)(v->cursor)) = 32;
                            }
                        }
                    } else {
                        if ((uint8_t)(U8(0x9291C) & 1) && (!(v->held & 1))) {
                            v->held = 1;
                            if ((v->cursor >= 0) && (v->cursor < 11)) {
                                STEP(21, 0x189C6 /* sound_play */, 0x11);
                                U8(0x2B1F60 + (uint32_t)((v->line - 2)) * 0x1F + (uint32_t)((++v->cursor))) = 32;
                                U8(0x2B1F60 + (uint32_t)((v->line - 2)) * 0x1F + (uint32_t)((v->cursor + 1))) = 0;
                            }
                        } else {
                            if (!((uint8_t)(U8(0x9291C) & 0xF))) {
                                v->held = 0;
                            }
                        }
                    }
                }
            }
        }
        if ((I16(0x2AF7A4) && (v->line > 1)) && ((!naming(v->cursor) && (uint8_t)(U8(0x9291C) & 0x80)) || (U8(0x9291B) == (uint8_t)(0x1C)))) {
            U8(0x9291C) &= (~0x80);
            U8(0x9291F) &= (~0x80);
            U8(0x92920) &= (~0x80);
            U8(0x9291B) = 0;
            if (v->cursor >= 0) {
                STEP(22, 0x189C6 /* sound_play */, 0xF);
                STEP0(23, 0x2BD3F /* saves_write */);
                v->cursor = (-1);
                v->line = 0;
            } else {
                STEP(24, 0x189C6 /* sound_play */, 0xF);
                E_memcpy(at, (0x2B1F60 + (uint32_t)((v->line - 2)) * 0x1F), (uint32_t)(31u));
                I32((0x2B1F60 + (uint32_t)((v->line - 2)) * 0x1F) + 0xD) = I32(0x29F1F0);
                U16((0x2B1F60 + (uint32_t)((v->line - 2)) * 0x1F) + 0x11) = (U16(0x2AF790) & 0xF);
                I32((0x2B1F60 + (uint32_t)((v->line - 2)) * 0x1F) + 0x13) = (I32(0x29F1C8) & 0x1FF);
                I32((0x2B1F60 + (uint32_t)((v->line - 2)) * 0x1F) + 0x17) = I32(0x29F1D4);
                I32((0x2B1F60 + (uint32_t)((v->line - 2)) * 0x1F) + 0x1B) = I32(0x29F1D0);
                for (v->cursor = 0; v->cursor < 11; v->cursor++) {
                    if (!(U8(0x2B1F60 + (uint32_t)((v->line - 2)) * 0x1F + (uint32_t)(v->cursor)))) {
                        break;
                    }
                }
                if (!(v->cursor)) {
                    U8(0x2B1F60 + (uint32_t)((v->line - 2)) * 0x1F + (uint32_t)(v->cursor)) = 32;
                    U8(0x2B1F60 + (uint32_t)((v->line - 2)) * 0x1F + (uint32_t)((v->cursor + 1))) = 0;
                } else {
                    v->cursor--;
                }
            }
        } else {
            if (((I16(0x2AF7A4) && (v->line > 1)) && (v->cursor >= 0)) && (U8(0x9291B) == (uint8_t)(1))) {
                U8(0x9291B) = 0;
                STEP(25, 0x189C6 /* sound_play */, 0xF);
                E_memcpy((0x2B1F60 + (uint32_t)((v->line - 2)) * 0x1F), at, (uint32_t)(31u));
                v->cursor = (-1);
                v->line = 0;
            }
        }
        I32(0x1376E6) = 0;
        if (!(v->paused)) {
            STEP(26, 0x33986 /* picture_draw */, 0x16DBE8, 0);
            STEP(27, 0x29179 /* text_draw */, 0x80693, 0x68, 0x30, (uint32_t)(int32_t)((int16_t)((v->line == 0))));
        } else {
            STEP(28, 0x33A14 /* screen_fill */, 0);
            STEP(29, 0x29179 /* text_draw */, 0x80693, 0x68, 0x10, (uint32_t)(int32_t)((int16_t)((v->line == 0))));
            STEP(30, 0x29179 /* text_draw */, 0x806A1, 0x78, 0x28, (uint32_t)(int32_t)((int16_t)((v->line == 1))));
            STEP(31, 0x29179 /* text_draw */, 0x806AB, 0x50, 0x40, (uint32_t)(int32_t)((int16_t)(0)));
        }
        for (v->i = 0; v->i < 10; v->i++) {
            STEP(32, 0x2BD7E /* save_draw */, v->i, (uint32_t)(int32_t)((int16_t)((v->line == (v->i + 2)))), v->cursor, (uint32_t)(int32_t)((int16_t)((!(v->n & 3)))));
        }
        v->n++;
        STEP0(33, 0x3377B /* screen_present */);
        if (!(I16(0x2AF7A4))) {
            STEP0(34, 0x33BE2 /* palette_fade_in */);
        } else {
            if (v->paused) {
                STEP(35, 0x33CDA /* palette_dim */, (v->level >> 1), 15);
                v->level += v->step;
                if (!(v->level)) {
                    v->step = 1;
                } else {
                    if (v->level == 31) {
                        v->step = (-1);
                    }
                }
            }
        }
        if ((I16(0x2AF7A4) && (v->line < 2)) && ((uint8_t)(U8(0x9291C) & 0x80) || (U8(0x9291B) == (uint8_t)(0x1C)))) {
            U8(0x9291C) &= (~0x80);
            U8(0x9291F) &= (~0x80);
            U8(0x92920) &= (~0x80);
            U8(0x9291B) = 0;
            STEP(36, 0x189C6 /* sound_play */, 0xF);
            v->done = 1;
            if (!(v->line)) {
                I32(0x29F200) = 0;
            } else {
                I32(0x29F200) = (-1);
            }
        }
    } while (!(v->done));
    if (!(v->paused)) {
        STEP(37, 0x18DD4 /* music_set_volume */, 0, 500);
    } else {
        STEP(38, 0x18B66 /* sound_stop */, I32(0x923BB));
        I32(0x923BB) = 8;
        I16(0x82ABC) = 0;
        if (I32(0x29F200) != (-1)) {
            STEP(39, 0x18E67 /* music_unfade */, 500);
        }
    }
    STEP(40, 0x16E56 /* wait_ticks */, 100, 1);
    U8(0x9291B) = 0;
    U8(0x9291C) &= 0x30;
    U8(0x9291D) = 0;
    U8(0x9291F) &= 0x30;
    U8(0x92920) &= 0x30;
    U8(0x92921) = 0;
    U8(0x92922) = 0;
    STEP0(41, 0x33C55 /* palette_fade_out */);
    for (v->i = 0; v->i < 256; v->i++) {
        U8(0x1D80E8 + (uint32_t)(v->i) * 0x3) = U8(0x29EC30 + (uint32_t)(v->i) * 0x3);
        U8((0x1D80E8 + (uint32_t)(v->i) * 0x3) + 0x1) = U8((0x29EC30 + (uint32_t)(v->i) * 0x3) + 0x1);
        U8((0x1D80E8 + (uint32_t)(v->i) * 0x3) + 0x2) = U8((0x29EC30 + (uint32_t)(v->i) * 0x3) + 0x2);
    }
    STEP(42, 0x3330D /* weapon_sounds_load */, I32(0x29F19C));
    I16(0x82ABC) = 1;
    GIVE(0);
}

struct load_screen {
    int16_t done;
    int32_t tanks;
    int32_t beaten;
    int16_t held;
    int32_t hearts;
    int32_t i;
    int32_t stages;
    int32_t u;
    int32_t line;
};
const uint32_t z_load_screen = FRAME(load_screen, 0x0);
void w_load_screen(uint32_t base)
{
    struct load_screen *v = (struct load_screen *)(M + base);

    switch (PLACE(load_screen)) {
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
    }
    v->done = 0;
    STEP0(1, 0x18EAA /* music_stop */);
    STEP0(2, 0x2BCBE /* saves_read */);
    STEP(3, 0x11C3B /* open_game_file */, 0x806BF);
    STEP(4, 0x33948 /* picture_read */, 0x16DBE8, 0);
    STEP(5, 0x11D3A /* load_sprite_file */, 0x8051B, 0x29B318, 0x151BE8, 0xC000, 0x246670);
    U32(0x29EFF0) = RESULT;
    if (((int32_t)(U32(0x29EFF0) - 0x151BE8)) > I32(0x82AA0)) {
        I32(0x82AA0) = ((int32_t)(U32(0x29EFF0) - 0x151BE8));
    }
    STEP(6, 0x12BB4 /* palette_set_band */, 114, 13, 3);
    STEP(7, 0x18D32 /* music_play */, 2, 0);
    v->line = 0;
    I32(0x29F200) = 0;
    U8(0x9291B) = 0;
    U8(0x9291C) &= 0x30;
    U8(0x9291D) = 0;
    U8(0x9291F) &= 0x30;
    U8(0x92920) &= 0x30;
    U8(0x92921) = 0;
    U8(0x92922) = 0;
    v->held = 0;
    do {
        if ((uint8_t)(U8(0x9291C) & 4) && (!((int16_t)(v->held & 4)))) {
            v->held = 4;
            STEP(8, 0x189C6 /* sound_play */, 0x11);
            v->line++;
            if (v->line > 10) {
                v->line = 0;
            }
        } else {
            if ((uint8_t)(U8(0x9291C) & 8) && (!((int16_t)(v->held & 8)))) {
                v->held = 8;
                STEP(9, 0x189C6 /* sound_play */, 0x11);
                v->line--;
                if (v->line < 0) {
                    v->line = 10;
                }
            } else {
                if (!((uint8_t)(U8(0x9291C) & 0xF))) {
                    v->held = 0;
                }
            }
        }
        I32(0x1376E6) = 0;
        STEP(10, 0x33986 /* picture_draw */, 0x16DBE8, 0);
        STEP(11, 0x29179 /* text_draw */, 0x80693, 0x68, 0x30, (uint32_t)(int32_t)((int16_t)((v->line == 0))));
        for (v->i = 0; v->i < 10; v->i++) {
            STEP(12, 0x2BD7E /* save_draw */, v->i, (uint32_t)(int32_t)((int16_t)((v->line == (v->i + 1)))), (-1), (uint32_t)(int32_t)((int16_t)(0)));
        }
        STEP0(13, 0x3377B /* screen_present */);
        if (!(I16(0x2AF7A4))) {
            STEP0(14, 0x33BE2 /* palette_fade_in */);
        }
        if (I16(0x2AF7A4) && (uint8_t)(U8(0x9291C) & 0x80)) {
            U8(0x9291C) &= (~0x80);
            U8(0x9291F) &= (~0x80);
            U8(0x92920) &= (~0x80);
            U8(0x9291B) = 0;
            STEP(15, 0x189C6 /* sound_play */, 0xF);
            if (v->line > 0) {
                v->stages = (-(I32((0x2B1F60 + (uint32_t)((v->line - 1)) * 0x1F) + 0xD)));
                I32(0x29F1F0) = v->stages;
                v->u = U16((0x2B1F60 + (uint32_t)((v->line - 1)) * 0x1F) + 0x11);
                ({ int32_t t1 = (v->i = v->u); U16(0x2AF790) = t1; });
                v->stages = I32((0x2B1F60 + (uint32_t)((v->line - 1)) * 0x1F) + 0x13);
                v->beaten = v->stages;
                I32(0x29F1C8) = v->beaten;
                v->hearts = I32((0x2B1F60 + (uint32_t)((v->line - 1)) * 0x1F) + 0x17);
                I32(0x29F1D4) = v->hearts;
                v->tanks = I32((0x2B1F60 + (uint32_t)((v->line - 1)) * 0x1F) + 0x1B);
                I32(0x29F1D0) = v->tanks;
            }
            v->done = 1;
            I32(0x29F200) = 0;
        }
    } while (!(v->done));
    STEP(16, 0x18DD4 /* music_set_volume */, 0, 500);
    STEP0(17, 0x33C55 /* palette_fade_out */);
    U8(0x9291B) = 0;
    U8(0x9291C) &= 0x30;
    U8(0x9291D) = 0;
    U8(0x9291F) &= 0x30;
    U8(0x92920) &= 0x30;
    U8(0x92921) = 0;
    U8(0x92922) = 0;
    GIVE((int16_t)((v->line > 0)));
    GIVE(0);
}
