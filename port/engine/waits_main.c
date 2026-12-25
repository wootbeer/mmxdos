/* Made by tools/port_c.py from match/main.c, which has the comments: not to be edited. */
#include "waits.h"

struct main {
    int32_t argc;
    uint32_t argv;
    int16_t choice;
    uint32_t rate;
};
const uint32_t z_main = FRAME(main, 0x0);
void w_main(uint32_t base)
{
    struct main *v = (struct main *)(M + base);

    switch (PLACE(main)) {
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
    }
    v->argc = (int32_t)ARG(main, 0);
    v->argv = ARG(main, 1);
    U32(0x1376AF) = 0x1D98A0;
    U32(0x1376B3) = 0x1D98C8;
    U32(0x1376B7) = 0x1D98F0;
    U32(0x28A1B0) = 0x291950;
    U32(0x28A1B4) = 0x2919A8;
    U32(0x28A1B8) = 0x291A00;
    U32(0x28A1BC) = 0x291A58;
    U32(0x28A1C0) = 0x291A00;
    U32(0x28A1C4) = 0x2919A8;
    U32(0x29F18C) = 0x290CF0;
    U32(0x29F190) = 0x290D48;
    U32(0x29F194) = 0x290DA0;
    STEP0(1, 0x3365C /* set_mode_13h */);
    I32(0x29F1C4) = 0;
    STEP0(2, 0x33C55 /* palette_fade_out */);
    STEP0(3, 0x186B7 /* sound_tables_clear */);
    STEP0(4, 0x29080 /* options_load */);
    STEP0(5, 0x12181 /* keyboard_install */);
    STEP0(6, 0x32EFC /* load_common_assets */);
    I32(0x29F200) = 0;
    I16(0x2AF7AA) = 2;
    STEP(7, 0x29215 /* picture_show */, 0x80233, 200, (-1), 0);
    if (!(I32(0x29F200))) {
        STEP(8, 0x29215 /* picture_show */, 0x8023D, 200, (-1), 0);
    }
    if (!(I32(0x29F200))) {
        STEP(9, 0x29215 /* picture_show */, 0x8024A, 300, (-1), 0);
    }
    while (I32(0x29F200) != (-1)) {
        STEP(10, 0x33230 /* x_frames_load */, 0);
        STEP(11, 0x33276 /* weapon_load */, 0);
        STEP0(12, 0x18EAA /* music_stop */);
        STEP(13, 0x18C14 /* music_load */, 0x80255, 0, 0x295F18, 0x5400);
        U32(0x29EFF0) = RESULT;
        STEP(14, 0x18C14 /* music_load */, 0x8025F, 1, U32(0x29EFF0), ((int32_t)(0x29B318 - U32(0x29EFF0))));
        U32(0x29EFF0) = RESULT;
        STEP(15, 0x18C14 /* music_load */, 0x8026A, 2, U32(0x29EFF0), ((int32_t)(0x29B318 - U32(0x29EFF0))));
        U32(0x29EFF0) = RESULT;
        STEP(16, 0x188BD /* sound_load */, 0x80273, 48, U32(0x29EFD0), ((int32_t)(0x283EB0 - U32(0x29EFD0))));
        U32(0x29EFF0) = RESULT;
        STEP(17, 0x188BD /* sound_load */, 0x8027D, 49, U32(0x29EFF0), ((int32_t)(0x283EB0 - U32(0x29EFF0))));
        U32(0x29EFF0) = RESULT;
        STEP(18, 0x188BD /* sound_load */, 0x80287, 50, U32(0x29EFF0), ((int32_t)(0x283EB0 - U32(0x29EFF0))));
        U32(0x29EFF0) = RESULT;
        STEP(19, 0x188BD /* sound_load */, 0x80291, 51, U32(0x29EFF0), ((int32_t)(0x283EB0 - U32(0x29EFF0))));
        U32(0x29EFF0) = RESULT;
        STEP(20, 0x188BD /* sound_load */, 0x8029B, 52, U32(0x29EFF0), ((int32_t)(0x283EB0 - U32(0x29EFF0))));
        U32(0x29EFF0) = RESULT;
        STEP(21, 0x188BD /* sound_load */, 0x802A5, 53, U32(0x29EFF0), ((int32_t)(0x283EB0 - U32(0x29EFF0))));
        U32(0x29EFF0) = RESULT;
        STEP(22, 0x188BD /* sound_load */, 0x802AF, 54, U32(0x29EFF0), ((int32_t)(0x283EB0 - U32(0x29EFF0))));
        U32(0x29EFF0) = RESULT;
        STEP(23, 0x188BD /* sound_load */, 0x802B9, 55, U32(0x29EFF0), ((int32_t)(0x283EB0 - U32(0x29EFF0))));
        U32(0x29EFF0) = RESULT;
        STEP(24, 0x188BD /* sound_load */, 0x802C3, 56, U32(0x29EFF0), ((int32_t)(0x283EB0 - U32(0x29EFF0))));
        U32(0x29EFF0) = RESULT;
        STEP(25, 0x188BD /* sound_load */, 0x802CD, 57, U32(0x29EFF0), ((int32_t)(0x283EB0 - U32(0x29EFF0))));
        U32(0x29EFF0) = RESULT;
        STEP(26, 0x188BD /* sound_load */, 0x802D7, 15, U32(0x29EFF0), ((int32_t)(0x283EB0 - U32(0x29EFF0))));
        U32(0x29EFF0) = RESULT;
        STEP(27, 0x188BD /* sound_load */, 0x802E1, 17, U32(0x29EFF0), ((int32_t)(0x283EB0 - U32(0x29EFF0))));
        U32(0x29EFF0) = RESULT;
        STEP(28, 0x188BD /* sound_load */, 0x802EB, 18, U32(0x29EFF0), ((int32_t)(0x283EB0 - U32(0x29EFF0))));
        U32(0x29EFF0) = RESULT;
        STEP(29, 0x188BD /* sound_load */, 0x802F5, 16, U32(0x29EFF0), ((int32_t)(0x283EB0 - U32(0x29EFF0))));
        U32(0x29EFF0) = RESULT;
        STEP(30, 0x188BD /* sound_load */, 0x802FF, 19, U32(0x29EFF0), ((int32_t)(0x283EB0 - U32(0x29EFF0))));
        U32(0x29EFF0) = RESULT;
        if (((int32_t)(U32(0x29EFF0) - 0x2486B0)) > I32(0x82A6C)) {
            I32(0x82A6C) = ((int32_t)(U32(0x29EFF0) - 0x2486B0));
        }
        while (I32(0x29F200) != (-1)) {
            if (!(I32(0x29F200))) {
                STEP0(31, 0x29DBB /* opening */);
            }
            if (I32(0x29F200) == (-1)) {
                continue;
            }
            STEP0(32, 0x292DB /* title_menu */);
            v->choice = (int16_t)RESULT;
            if (I32(0x29F200) != (-1)) {
                I32(0x29F200) = 0;
            }
            if (v->choice == (int16_t)(4)) {
                I32(0x29F200) = (-1);
            } else {
                if (v->choice == (int16_t)(3)) {
                    STEP0(33, 0x2A88D /* options_menu */);
                    I32(0x29F200) = 0;
                } else {
                    if (v->choice == (int16_t)(2)) {
                        STEP0(34, 0x2C6BC /* load_screen */);
                        if ((int16_t)RESULT) {
                            break;
                        }
                        I32(0x29F200) = 0;
                    } else {
                        if (v->choice == (int16_t)(1)) {
                            I32(0x29F1F0) = (-3);
                            U16(0x2AF790) = 0;
                            I32(0x29F1C8) = 0;
                            I32(0x29F1D4) = 0;
                            I32(0x29F1D0) = 0;
                            break;
                        }
                    }
                }
            }
        }
        STEP(35, 0x72944 /* _bios_timeofday */, (uint32_t)(0), 0x29EF9C);
        STEP(36, 0x729A3 /* srand */, (uint32_t)(I32(0x29EF9C)));
        if (I32(0x29F200) != (-1)) {
            STEP0(37, 0x104BD /* game_loop */);
            if (I32(0x29F200) == (-1)) {
                I32(0x29F200) = (-2);
            } else {
                I32(0x29F200) = 0;
            }
        }
    }
    v->rate = ((I32(0x29F248) * 10000) / U32(0x29F23C));
    STEP0(38, 0x33772 /* set_text_mode */);
    STEP(39, 0x11B65 /* game_exit */, 0);
    GIVE(0);
}

struct game_loop {
    int32_t n;
    uint8_t unbeatable;
    int32_t i;
    int32_t k;
    uint8_t key;
    int32_t j;
    int32_t tank;
    uint32_t level;
};
const uint32_t z_game_loop = FRAME(game_loop, 0xC);
void w_game_loop(uint32_t base)
{
    struct game_loop *v = (struct game_loop *)(M + base);
    uint32_t at = base + ROUND(sizeof *v);

    switch (PLACE(game_loop)) {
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
    case 98: goto s98;
    }
    v->unbeatable = 0;
    I16(0x2AF78A) = 0;
    I32(0x29EC20) = 0;
    I32(0x29EC24) = 0;
    I32(0x29EC28) = 0;
    I32(0x29EC2C) = 0;
    I16(0x2AF7A8) = 1;
    I32(0x29F1F4) = 0;
    I32(0x29F1C8) &= 0x1FF;
    STEP(1, 0x33230 /* x_frames_load */, (U16(0x2AF790) & 0xF));
    STEP(2, 0x33276 /* weapon_load */, 0);
    while (I16(0x2AF7A8) && (I32(0x29F200) != (-1))) {
        if (I32(0x29F1F0) <= 0) {
            I32(0x29F1B8) = 0;
            I32(0x29F1C8) &= (~0x10000);
            I32(0x29F1F0) = (-(I32(0x29F1F0)));
            v->i = 0;
            do {
                I32(0x29EBF8 + (uint32_t)(v->i) * 0x4) = 28;
                v->i++;
            } while (v->i < 10);
            for (; ; ) {
                STEP0(3, 0x134F0 /* stage_select */);
                I32(0x29F1F4) = (int32_t)RESULT;
                if (I32(0x29F200) != (-1)) {
                    break;
                }
                STEP(4, 0x2BEAC /* save_screen */, (uint32_t)(int32_t)((int16_t)(1)));
                if (I32(0x29F200) == (-1)) {
                    GIVE(0);
                }
            }
            STEP0(5, 0x165EE /* maverick_intro */);
            STEP(6, 0x33230 /* x_frames_load */, (U16(0x2AF790) & 0xF));
            I32(0x29EFE8) = 0;
            STEP0(7, U32(0x83B86 + (uint32_t)(I32(0x29F1F4)) * 0x4));
            I32(0x29F1B4) = (int32_t)RESULT;
        }
        I16(0x2AF7A2) = 0;
        I32(0x29F1C0) = 15;
        for (v->i = 0; v->i < 350; v->i++) {
            STEP(8, 0x11B92 /* object_clear */, (0x29F266 + (uint32_t)(v->i) * 0xBF));
        }
        for (v->j = 0; v->j < 5; v->j++) {
            STEP(9, 0x11B92 /* object_clear */, (0x2AFAAC + (uint32_t)(v->j) * 0xBF));
        }
        STEP0(10, U32(0x83B52 + (uint32_t)(I32(0x29F1F4)) * 0x4));
        I32(0x29F1E0) = I32((U32(0x1D98D4)) + 0x18);
        I32(0x29F1DC) = I32((U32(0x1D98D4)) + 0x1C);
        I32(0x29F1B8) &= 6;
        I32(0x29F1B8) |= 0x8000;
        if ((I32(0x29F1F4) > 8) && (I32(0x29F1F4) < 13)) {
            STEP0(11, U32(0x83B86 + (uint32_t)(I32(0x29F1F4)) * 0x4));
        }
        if (I32(0x29F1B8) & 6) {
            I32(0x137702) = I32(0x29F1E8);
            I32(0x137706) = I32(0x29F1EC);
            if (I32(0x29F1B8) & 4) {
                switch (I32(0x29F1F4)) {
                case 5:
                    STEP(12, 0x22A56 /* map_copy_area */, 0x1A00, 0, 48, 20, 0x1600, 0, 1);
                    I32((U32(0x1D98D4)) + 0x18) = 0x1600;
                    I32((U32(0x1D98D4)) + 0xC) = 56;
                    break;
                case 6:
                    I32((U32(0x1D98D4)) + 0x18) = (I32(0x137702) - 160);
                    I32((U32(0x1D98D4)) + 0x1C) = (I32(0x137702) + 160);
                    I32((U32(0x1D98D4)) + 0xC) = 16;
                    STEP(13, 0x12BB4 /* palette_set_band */, 40, 0, 3);
                    STEP(14, 0x12BB4 /* palette_set_band */, 41, 1, 3);
                    STEP(15, 0x12BB4 /* palette_set_band */, 42, 2, 3);
                    STEP(16, 0x12BB4 /* palette_set_band */, 43, 3, 3);
                    STEP(17, 0x12BB4 /* palette_set_band */, 44, 4, 3);
                    STEP(18, 0x12BB4 /* palette_set_band */, 45, 5, 3);
                    STEP(19, 0x12BB4 /* palette_set_band */, 46, 6, 3);
                    STEP(20, 0x12BB4 /* palette_set_band */, 47, 7, 3);
                    break;
                default:
                    I32((U32(0x1D98D4)) + 0x18) = (I32(0x137702) - 160);
                    I32((U32(0x1D98D4)) + 0x1C) = (I32(0x137702) + 160);
                    break;
                }
            } else {
                switch (I32(0x29F1F4)) {
                case 0:
                    ;
                case 1:
                    ;
                case 7:
                    ;
                case 10:
                    I32((U32(0x1D98D4)) + 0x18) = (I32(0x137702) - 160);
                    break;
                case 6:
                    I32((U32(0x1D98D4)) + 0x18) = 0x5F0;
                    I32((U32(0x1D98D4)) + 0x1C) = 0x730;
                    break;
                }
            }
        }
        ({ int32_t t1 = (I32(0x29F20C) = (I32(0x137702) - 160)); I32(0x29F214) = t1; });
        ({ int32_t t2 = (I32(0x29F208) = (I32(0x137706) - 136)); I32(0x29F204) = t2; });
        STEP(21, 0x11B92 /* object_clear */, 0x2AFE67);
        I32(0x2AFE67) = 0;
        I16(0x2AFE82) = 0;
        U16(0x2AFE80) = 0;
        I16(0x2AFE82) = 4;
        U16(0x2AFEE7) = 0;
        I32(0x82AD8) = 16;
        for (v->i = 0; v->i < 13; v->i++) {
            if (I32(0x29F1D4) & I32(0x83AD6 + (uint32_t)(v->i) * 0x4)) {
                I32(0x82AD8) += 2;
            }
        }
        I32(0x29F1CC) = 0;
        v->n = 0;
        for (v->tank = 0; v->tank < 13; v->tank++) {
            if (I32(0x29F1D0) & I32(0x83AD6 + (uint32_t)(v->tank) * 0x4)) {
                if (I32(0x29EC20 + (uint32_t)(v->n) * 0x4) > 14) {
                    I32(0x29EC20 + (uint32_t)(v->n) * 0x4) = 0;
                }
                v->n++;
                I32(0x29F1CC)++;
            }
        }
        for (v->i = 0; v->i < 4; v->i++) {
            if (v->i >= I32(0x29F1CC)) {
                I32(0x29EC20 + (uint32_t)(v->i) * 0x4) = 0;
            }
        }
        I16(0x2AFE7C) = I32(0x82AD8);
        I32(0x2AFEE9) = 0;
        I32(0x2AFEED) = 0;
        I16(0x2AFEE2) = 0;
        I16(0x2AFEE4) = 0;
        I16(0x2AFEE0) = 0;
        I32(0x2AFE8C) = I32(0x137702);
        I32(0x2AFE98) = (I32(0x137706) - 136);
        if (I32(0x2AFE98) < 0) {
            I32(0x2AFE98) = 0;
        }
        U8(0x2AFEE6) = 0;
        STEP(22, 0x121E9 /* object_set_frame */, 0x2AFE67, 0x290718);
        U16(0x2AF7A6) = U16(0x2AFE82);
        I32(0x29F1F8) = I32(0x2AFE8C);
        I32(0x29F1FC) = I32(0x2AFE98);
        I32(0x29F218) = I32(0x2AFE88);
        I32(0x29F220) = I32(0x2AFE94);
        I32(0x29F21C) = I32(0x2AFE90);
        I32(0x29F224) = I32(0x2AFE9C);
        I32(0x82ADC) = (-3);
        I32(0x82AE0) = 3;
        I16(0x2AF7AC) = 0;
        I32(0x29F210) = 120;
        I32(0x29F19C) = 0;
        STEP(23, 0x33276 /* weapon_load */, 0);
        I16(0x2AF78A) = 1;
        U32(0x29F250) = 0;
        I16(0x2AF78C) = 0;
        STEP(24, 0x12BB4 /* palette_set_band */, 0, 8, 3);
        STEP(25, 0x12BB4 /* palette_set_band */, 1, 9, 3);
        STEP(26, 0x12BB4 /* palette_set_band */, 2, 10, 3);
        I32(0x29F1F8) = 0;
        do {
            STEP0(27, 0x123B1 /* palette_zones */);
            I32(0x29F1F8) = (int32_t)RESULT;
        } while (I32(0x29F1F8) != I32(0x2AFE8C));
        I32(0x82AEA) = 0;
        I32(0x29EF80) = 0;
        I32(0x82AE6) = 0;
        I32(0x29EF84) = 0;
        I16(0x82AD4) = 0;
        I16(0x82AD6) = 0;
        I16(0x82AD0) = 0;
        I16(0x82AD2) = 0;
        STEP(28, 0x13152 /* camera_update */, 0);
        I16(0x82AD0) = 1;
        I16(0x82AD2) = 1;
        U32(0x29F23C) = 0;
        I32(0x29F248) = 0;
        I32(0x29EF8C) = 0;
        I32(0x29EFB0) = 0;
        U32(0x29EFB4) = 0;
        U8(0x82ACF) = 0;
        U8(0x82ACD) = 0;
        U8(0x82ACE) = 0;
        U8(0x82ACA) = 0;
        U8(0x82ACB) = 0;
        v->n = 0;
        U8(at) = 0;
        I16(0x2AF7A0) = 0;
        STEP0(29, 0x18EAA /* music_stop */);
        STEP(30, 0x18D32 /* music_play */, 0, 0);
        I16(0x82ABC) = 1;
        I32(0x29F200) = 0;
        U8(0x9291B) = 0;
        U8(0x9291C) &= 0x30;
        U8(0x9291D) = 0;
        U8(0x9291F) &= 0x30;
        U8(0x92920) &= 0x30;
        U8(0x92921) = 0;
        U8(0x92922) = 0;
        while ((I32(0x29F210) > 0) && (!(I16(0x2AF7A0)))) {
            U32(0x29F22C) = 0;
            U32(0x29F24C) = 0;
            I32(0x2B0390) = 0;
            I32(0x29F004) = 0;
            I32(0x29F000) = 0;
            I32(0x29F010) = 0;
            I32(0x29EFF4) = 0;
            I32(0x29EFF8) = 0;
            I32(0x29EFFC) = 0;
            I32(0x29F008) = 0;
            I32(0x29F1F8) = I32(0x2AFE8C);
            I32(0x29F218) = I32(0x2AFE88);
            I32(0x29F21C) = I32(0x2AFE90);
            I32(0x29F1FC) = I32(0x2AFE98);
            I32(0x29F220) = I32(0x2AFE94);
            I32(0x29F224) = I32(0x2AFE9C);
            U16(0x2AF7A6) = U16(0x2AFE82);
            STEP0(31, 0x2154F /* enemies_update */);
            I32(0x29F20C) = I32(0x29F214);
            I32(0x29F208) = I32(0x29F204);
            if ((v->unbeatable && (I16(0x2AFE7C) <= 0)) && (I32(0x2AFE67) != 11)) {
                I16(0x2AFE7C) = I32(0x82AD8);
            }
            I32(0x29F1AC) = (-1);
            if (U32(0x82D92 + (uint32_t)(I32(0x2AFE67)) * 0x4) != 0x1AE0F) {
                if (I16(0x2B037E) & I16(0x2AF7A4)) {
                    STEP(32, 0x12BB4 /* palette_set_band */, I32(0x82AF2 + (uint32_t)(I32(0x29F19C)) * 0x4), 8, 3);
                }
                I16(0x2B037E) = 0;
                if (!(I32(0x29F1B8) & 8)) {
                    U16(0x2AFEE7) &= 0xFF3F;
                    U32(0x29F250) = 0;
                    I32(0x29F1BC) = 0;
                }
                if ((I32(0x2AFE67) != 17) && (I32(0x2AFE67) != 21)) {
                    U16(0x2AFE82) &= 0xFFDF;
                    I16(0x2AFEE0) = 0;
                }
            }
            STEP0(33, U32(0x82D92 + (uint32_t)(I32(0x2AFE67)) * 0x4));
            STEP0(34, 0x2164D /* enemies_touch */);
            I32(0x2AFEF1) = I32(0x2AFE8C);
            if (((I32(0x29F204) + 200) < I32(0x2AFE94)) && (I32(0x2AFE67) != 11)) {
                I32(0x2AFE67) = 11;
                I16(0x2AFE7C) = 0;
                I32(0x29F210) = 60;
                STEP(35, 0x189C6 /* sound_play */, 0x1B);
            }
            if (I32(0x29F1AC) >= 0) {
                STEP(36, 0x1D581 /* shot_fire */, I32(0x29F19C), I32(0x29F1AC));
            }
            STEP0(37, 0x1D5EF /* shots_update */);
            STEP0(38, 0x15F04 /* stage_colours */);
            if (I16(0x82AD4)) {
                STEP0(39, 0x12D4C /* camera_slide_x */);
            }
            if (I16(0x82AD6)) {
                STEP0(40, 0x12DBA /* camera_slide_y */);
            }
            STEP0(41, 0x216B3 /* enemies_draw */);
            STEP0(42, 0x23026 /* objects_restart */);
            STEP(43, 0x1BCC9 /* meter_draw */, 4, 56, (int32_t)(I16(0x2AFE7C)), I32(0x82AD8), 0x288370);
            STEP0(44, 0x1D760 /* weapon_meter */);
            STEP0(45, 0x1BDD2 /* meter_draw_later */);
            if (v->unbeatable) {
                I32(0x2AF953) = (I32(0x29F214) + 288);
                I32(0x2AF95F) = (I32(0x29F204) + 32);
                U8(0x2AF9AD) = 0;
                STEP(46, 0x1BC11 /* sprite_list_3 */, I32(0x29F214), I32(0x29F204), 0x2AF92E, 0x2897B8);
            }
            I32(0x29F248)++;
            I32(0x29EF8C)++;
            if (I32(0x82AEA)) {
                I32(0x29EF80) = (U8(0x82ACB) & 2);
                I32(0x82AEA)--;
            } else {
                I32(0x29EF80) = 0;
            }
            if (I32(0x82AE6)) {
                I32(0x29EF84) = (U8(0x82ACB) & 2);
                I32(0x82AE6)--;
            } else {
                I32(0x29EF84) = 0;
            }
            if (U8(0x82ACA) > (uint8_t)(0)) {
                U32(0x29EFB4) += U32(0x29F22C);
                I32(0x29EFB0)++;
                U8(0x82ACA)--;
            } else {
                if ((((I32(0x29F204) & 15) + I32(0x29EF84)) > 15) || (((I32(0x29F204) & 15) + I32(0x29EF84)) < 0)) {
                    I32(0x29EF84) = (-(I32(0x29EF84)));
                }
                I32(0x1376E6) = ((I32(0x29F204) + I32(0x29EF84)) & 15);
                switch (I32(0x29F1F4)) {
                case 1:
                    ;
                case 8:
                    STEP(47, 0x340C8 /* back_draw */, ((I32(0x29F214) + I32(0x29EF80)) / 2), (I32(0x29F204) + I32(0x29EF84)), 0);
                    break;
                case 5:
                    if (I32(0x2AFE98) < 0x500) {
                        I32(0x29EFBC) += 2;
                        if (I32(0x2AFE8C) > 0x1600) {
                            I32(0x29EFB8) += 12;
                        } else {
                            if (I32(0x2AFE8C) > 0x15F0) {
                                I32(0x29EFB8) += 8;
                            } else {
                                if (I32(0x2AFE8C) > 0x15E0) {
                                    I32(0x29EFB8) += 4;
                                } else {
                                    I32(0x29EFB8) += 2;
                                }
                            }
                        }
                        STEP(48, 0x340C8 /* back_draw */, (((I32(0x29F214) + I32(0x29EFBC)) & 255) + 768), (((I32(0x29F204) - I32(0x29EFB8)) & 255) + 768), 0);
                    } else {
                        STEP(49, 0x340C8 /* back_draw */, ((I32(0x29F214) + I32(0x29EF80)) / 2), ((I32(0x29F204) + I32(0x29EF84)) / 2), 0);
                    }
                    break;
                case 6:
                    ;
                case 11:
                    STEP(50, 0x340C8 /* back_draw */, (I32(0x29F214) + I32(0x29EF80)), (I32(0x29F204) + I32(0x29EF84)), 0);
                    break;
                default:
                    STEP(51, 0x340C8 /* back_draw */, ((I32(0x29F214) + I32(0x29EF80)) / 2), ((I32(0x29F204) + I32(0x29EF84)) / 2), 0);
                    break;
                }
                for (v->k = 0; v->k < I32(0x29F004); v->k++) {
                    STEP(52, 0x34D1A /* sprite_draw */, (I32(0x29F214) + I32(0x29EF80)), (0x247390 + (uint32_t)(v->k) * 0x22));
                }
                if ((I32(0x29F010) > 0) && (int32_t)(U16(0x2AFE82) >> 15 & 0x1)) {
                    STEP(53, 0x34D1A /* sprite_draw */, (I32(0x29F214) + I32(0x29EF80)), 0x248490);
                }
                I32(0x1376E6) = ((I32(0x29F204) + I32(0x29EF84)) & 15);
                STEP(54, 0x343D2 /* layer_draw */, (I32(0x29F214) + I32(0x29EF80)), (I32(0x29F204) + I32(0x29EF84)), 1, 0);
                for (v->i = 0; v->i < I32(0x29F000); v->i++) {
                    STEP(55, 0x34D1A /* sprite_draw */, (I32(0x29F214) + I32(0x29EF80)), (0x2475B0 + (uint32_t)(v->i) * 0x22));
                }
                if ((I32(0x29F010) > 0) && (!((int32_t)(U16(0x2AFE82) >> 15 & 0x1)))) {
                    STEP(56, 0x34D1A /* sprite_draw */, (I32(0x29F214) + I32(0x29EF80)), 0x248490);
                }
                if (I32(0x29F010) > 1) {
                    for (v->i = 1; v->i < I32(0x29F010); v->i++) {
                        STEP(57, 0x34D1A /* sprite_draw */, (I32(0x29F214) + I32(0x29EF80)), (0x248490 + (uint32_t)(v->i) * 0x22));
                    }
                }
                for (v->i = 0; v->i < I32(0x29EFF4); v->i++) {
                    STEP(58, 0x34D1A /* sprite_draw */, (I32(0x29F214) + I32(0x29EF80)), (0x248490 + (uint32_t)((v->i + 1)) * 0x22));
                }
                for (v->i = 0; v->i < I32(0x29EFF8); v->i++) {
                    STEP(59, 0x34D1A /* sprite_draw */, (I32(0x29F214) + I32(0x29EF80)), (0x247D20 + (uint32_t)(v->i) * 0x22));
                }
                if (I16(0x82AE4)) {
                    I32(0x1376E6) = ((I32(0x29F204) + I32(0x29EF84)) & 15);
                    if (!(I32(0x29F1B8) & 1)) {
                        I32(0x29F1A8) = I32(0x29F214);
                        I32(0x29F1A4) = I32(0x29F204);
                    }
                    if ((((I32(0x29F1A4) & 15) + I32(0x29EF84)) > 15) || (((I32(0x29F1A4) & 15) + I32(0x29EF84)) < 0)) {
                        I32(0x29EF84) = (-(I32(0x29EF84)));
                    }
                    I32(0x29F1A8) += I32(0x29EF80);
                    I32(0x29F1A4) += I32(0x29EF84);
                    switch (I32(0x29F1F4)) {
                    case 1:
                        if (!(I32(0x29F1B8) & 4)) {
                            STEP(60, 0x343D2 /* layer_draw */, ((I32(0x29F214) + I32(0x29F248)) % 640), I32(0x29F1A4), 2, 1);
                        }
                        break;
                    case 11:
                        if ((I32(0x2AFE8C) >= 0x770) && (I32(0x2AFE8C) < 0xC70)) {
                            STEP(61, 0x343D2 /* layer_draw */, ((I32(0x29F214) + I32(0x29F248)) % 640), I32(0x29F1A4), 2, 1);
                        }
                        break;
                    default:
                        STEP(62, 0x343D2 /* layer_draw */, I32(0x29F1A8), I32(0x29F1A4), 2, 1);
                        break;
                    }
                }
                for (v->i = 0; v->i < I32(0x29EFFC); v->i++) {
                    STEP(63, 0x34D1A /* sprite_draw */, (I32(0x29F214) + I32(0x29EF80)), (0x1D83E8 + (uint32_t)(v->i) * 0x22));
                }
                for (v->i = 0; v->i < I32(0x29F008); v->i++) {
                    STEP(64, 0x34D1A /* sprite_draw */, I32(0x29F214), (0x2466D0 + (uint32_t)(v->i) * 0x22));
                }
                STEP0(65, 0x3377B /* screen_present */);
                if ((I16(0x2AF7A2) && I16(0x2AF7A4)) && (I32(0x29F210) < 16)) {
                    STEP(66, 0x33D55 /* palette_glow */, I32(0x29F210), I32(0x29F210));
                } else {
                    if (((!(I16(0x2AF7A4))) || I16(0x2AF78C)) || ((I32(0x29F1C0) & 15) != I32(0x29F1C4))) {
                        v->level = (I32(0x29F1C0) & 15);
                        if (!(I16(0x2AF7A4))) {
                            if (v->level > I32(0x29F1C4)) {
                                v->level = (I32(0x29F1C4) + 1);
                                if (I32(0x29F1C0) < 16) {
                                    STEP(67, 0x33CDA /* palette_dim */, (int32_t)(v->level), (int32_t)(v->level));
                                } else {
                                    if (I32(0x29F1C0) < 32) {
                                        STEP(68, 0x33D55 /* palette_glow */, (int32_t)(v->level), (int32_t)(v->level));
                                    } else {
                                        STEP(69, 0x33D55 /* palette_glow */, (int32_t)(v->level), (int32_t)(v->level));
                                    }
                                }
                            } else {
                                if (I32(0x29F1C0) < 16) {
                                    STEP(70, 0x33CDA /* palette_dim */, (int32_t)(v->level), 15);
                                } else {
                                    if (I32(0x29F1C0) < 32) {
                                        STEP(71, 0x33D55 /* palette_glow */, (int32_t)(v->level), 15);
                                    } else {
                                        STEP(72, 0x33D55 /* palette_glow */, (int32_t)(v->level), (int32_t)(v->level));
                                    }
                                }
                                I16(0x2AF7A4) = 1;
                            }
                        } else {
                            if (I32(0x29F1C0) < 16) {
                                STEP(73, 0x33CDA /* palette_dim */, (int32_t)(v->level), 15);
                            } else {
                                if (I32(0x29F1C0) < 32) {
                                    STEP(74, 0x33D55 /* palette_glow */, (int32_t)(v->level), 15);
                                } else {
                                    STEP(75, 0x33D55 /* palette_glow */, (int32_t)(v->level), (int32_t)(v->level));
                                }
                            }
                        }
                        I16(0x2AF78C) = 0;
                    }
                }
                while (U32(0x29F22C) < U32(0x82AC2)) {
                    WAIT(76);
                }
                U32(0x29EFB4) += U32(0x29F22C);
                I32(0x29EFB0)++;
                U32(0x29EFAC) = (U32(0x29EFB4) / I32(0x29EFB0));
                if (U32(0x29EFAC) > U32(0x82AC6)) {
                    if (U8(0x82ACD) != U8(0x82ACE)) {
                        U8(0x82ACD)++;
                    } else {
                        if (U8(0x82ACD) < (uint8_t)(2)) {
                            U8(0x82ACE)++;
                        }
                    }
                } else {
                    if (U32(0x29EFAC) < U32(0x82AC2)) {
                        if (U8(0x82ACD) != U8(0x82ACE)) {
                            U8(0x82ACE)--;
                        } else {
                            if (U8(0x82ACD) > (uint8_t)(0)) {
                                U8(0x82ACD)--;
                            }
                        }
                    }
                }
                I32(0x29EFB0) = 0;
                U32(0x29EFB4) = 0;
                U8(0x82ACB)++;
                if (!(I32(0x82ACB) & 1)) {
                    U8(0x82ACA) = U8(0x82ACD);
                } else {
                    U8(0x82ACA) = U8(0x82ACE);
                }
            }
            v->key = U8(0x9291B);
            switch (v->key) {
            case 0x0C:
                STEP0(77, 0x18F11 /* music_toggle */);
                U8(0x9291B) = 0;
                break;
            case 0x0D:
                STEP0(78, 0x18B90 /* sound_effects_toggle */);
                U8(0x9291B) = 0;
                break;
            case 0x44:
                I32(0x29F200) = (-1);
                U8(0x9291B) = 0;
                break;
            case 0x0E:
                v->n = 0;
                U8(at) = 0;
                U8(0x9291B) = 0;
                break;
            case 0x37:
                U8(0x9291B) = 0;
                break;
            default:
                if (I32(0x2AFE67) != 3) {
                    break;
                }
                if ((v->key && (!((uint8_t)(v->key & 0x80)))) && (v->n < 11)) {
                    U8(at + (uint32_t)(v->n)) = v->key;
                    v->n++;
                    U8(at + (uint32_t)(v->n)) = 0;
                }
                if (v->n == 5) {
                    for (v->n = 0, v->i = 0; v->n < 12; v->i++, v->n++) {
                        if (!((int32_t)E_strcmp(0x83B0A + (uint32_t)(v->i) * 0x6, at))) {
                            switch (v->n) {
                            case 0:
                                U16(0x2AF790) ^= 1;
                                STEP(79, 0x33230 /* x_frames_load */, (U16(0x2AF790) & 0xF));
                                break;
                            case 1:
                                U16(0x2AF790) ^= 2;
                                STEP(80, 0x33230 /* x_frames_load */, (U16(0x2AF790) & 0xF));
                                break;
                            case 2:
                                U16(0x2AF790) ^= 4;
                                STEP(81, 0x33230 /* x_frames_load */, (U16(0x2AF790) & 0xF));
                                break;
                            case 3:
                                U16(0x2AF790) ^= 8;
                                STEP(82, 0x33230 /* x_frames_load */, (U16(0x2AF790) & 0xF));
                                break;
                            case 4:
                                if (I32(0x29F1F4) == 0) {
                                    I32(0x29F1C8) |= 1;
                                } else {
                                    if (I32(0x29F1F4) == 1) {
                                        I32(0x29F1C8) |= 2;
                                    } else {
                                        if (I32(0x29F1F4) == 2) {
                                            I32(0x29F1C8) |= 4;
                                        } else {
                                            if (I32(0x29F1F4) == 3) {
                                                I32(0x29F1C8) |= 8;
                                            } else {
                                                if (I32(0x29F1F4) == 4) {
                                                    I32(0x29F1C8) |= 0x10;
                                                } else {
                                                    if (I32(0x29F1F4) == 5) {
                                                        I32(0x29F1C8) |= 0x20;
                                                    } else {
                                                        if (I32(0x29F1F4) == 6) {
                                                            I32(0x29F1C8) |= 0x40;
                                                        } else {
                                                            if (I32(0x29F1F4) == 7) {
                                                                I32(0x29F1C8) |= 0x80;
                                                            } else {
                                                                if (I32(0x29F1F4) == 8) {
                                                                    I32(0x29F1C8) |= 0x100;
                                                                } else {
                                                                    if (I32(0x29F1F4) == 9) {
                                                                        I32(0x29F1C8) |= 0x200;
                                                                    } else {
                                                                        if (I32(0x29F1F4) == 10) {
                                                                            I32(0x29F1C8) |= 0x400;
                                                                        } else {
                                                                            if (I32(0x29F1F4) == 11) {
                                                                                I32(0x29F1C8) |= 0x800;
                                                                            } else {
                                                                                if (I32(0x29F1F4) == 12) {
                                                                                    I32(0x29F1C8) |= 0x1000;
                                                                                }
                                                                            }
                                                                        }
                                                                    }
                                                                }
                                                            }
                                                        }
                                                    }
                                                }
                                            }
                                        }
                                    }
                                }
                                if ((I32(0x29F1F4) > 0) && (I32(0x29F1F4) < 9)) {
                                    I32(0x29F1B8) |= 0x20;
                                }
                            case 5:
                                I16(0x2AF7A0) = 1;
                                break;
                            case 6:
                                I16(0x2AFE7C) = I32(0x82AD8);
                                for (v->j = 1; v->j < 9; v->j++) {
                                    I32(0x29EBF8 + (uint32_t)(v->j) * 0x4) = 28;
                                }
                                for (v->n = 0; v->n < I32(0x29F1CC); v->n++) {
                                    I32(0x29EC20 + (uint32_t)(v->n) * 0x4) = 14;
                                }
                                v->n = 6;
                                break;
                            case 7:
                                if (I32(0x29F1F4) > 9) {
                                    break;
                                }
                                for (v->n = 0; v->n < I32(0x29F00C); v->n++) {
                                    if (I32(0x29F266 + (uint32_t)(v->n) * 0xBF) == 0x5D) {
                                        I32(0x29F1B8) |= 2;
                                        if (((I32(0x29F1F4) > 0) && (I32(0x29F1F4) < 10)) && (I32(0x29F1B8) & 4)) {
                                            I32(0x29F1B8) &= 0xFFFB;
                                            STEP0(83, U32(0x83B86 + (uint32_t)(I32(0x29F1F4)) * 0x4));
                                            I32(0x29F1B4) = (int32_t)RESULT;
                                        }
                                        if (I32(0x29F1F4) == 9) {
                                            I32(0x29F1C8) |= 0x6000;
                                        }
                                        I32(0x29F1E8) = (I32((0x29F266 + (uint32_t)(v->n) * 0xBF) + 0x4) - 8);
                                        I32(0x29F1EC) = I32((0x29F266 + (uint32_t)(v->n) * 0xBF) + 0x8);
                                        break;
                                    }
                                }
                                I16(0x2AFE7C) = 0;
                                I32(0x29F210) = 0;
                                v->n = 7;
                                I32(0x29F1F0)++;
                                break;
                            case 8:
                                for (v->n = (I32(0x29F00C) - 1); v->n >= 0; v->n--) {
                                    if (I32(0x29F266 + (uint32_t)(v->n) * 0xBF) == 0x5D) {
                                        I32(0x29F1B8) |= 2;
                                        if ((I32(0x29F1F4) > 0) && (I32(0x29F1F4) < 9)) {
                                            I32(0x29F1B8) |= 4;
                                            STEP0(84, U32(0x83BBA + (uint32_t)(I32(0x29F1F4)) * 0x4));
                                            I32(0x29F1B4) = (int32_t)RESULT;
                                        } else {
                                            if ((I32(0x29F1F4) > 8) && (I32(0x29F1F4) < 12)) {
                                                I32(0x29F1B8) |= 4;
                                                STEP0(85, U32(0x83B86 + (uint32_t)(I32(0x29F1F4)) * 0x4));
                                                I32(0x29F1B4) = (int32_t)RESULT;
                                            }
                                        }
                                        I32(0x29F1E8) = (I32((0x29F266 + (uint32_t)(v->n) * 0xBF) + 0x4) - 8);
                                        I32(0x29F1EC) = I32((0x29F266 + (uint32_t)(v->n) * 0xBF) + 0x8);
                                        break;
                                    } else {
                                        if (I32(0x29F266 + (uint32_t)(v->n) * 0xBF) == 0x6E) {
                                            I32(0x29F1B8) |= 6;
                                            STEP0(86, U32(0x83BBA + (uint32_t)(I32(0x29F1F4)) * 0x4));
                                            I32(0x29F1B4) = (int32_t)RESULT;
                                            I32(0x29F1E8) = 0x1688;
                                            I32(0x29F1EC) = 0;
                                            break;
                                        }
                                    }
                                }
                                I16(0x2AFE7C) = 0;
                                I32(0x29F210) = 0;
                                v->n = 8;
                                I32(0x29F1F0)++;
                                break;
                            case 9:
                                v->unbeatable ^= 1;
                                break;
                            case 10:
                                I32(0x29F1F0) = 10;
                                for (v->n = 1; v->n < 9; v->n++) {
                                    I32(0x29F1D4) |= I32(0x83AD6 + (uint32_t)(v->n) * 0x4);
                                }
                                I32(0x82AD8) = 32;
                                I16(0x2AFE7C) = 32;
                                for (v->n = 1; v->n < 9; v->n++) {
                                    I32(0x29F1C8) |= I32(0x83AD6 + (uint32_t)(v->n) * 0x4);
                                }
                                for (v->j = 1; v->j < 9; v->j++) {
                                    I32(0x29EBF8 + (uint32_t)(v->j) * 0x4) = 28;
                                }
                                I32(0x29F1D0) |= 0xB8;
                                I32(0x29F1CC) = 4;
                                I32(0x29EC20) = 14;
                                I32(0x29EC24) = 14;
                                I32(0x29EC28) = 14;
                                I32(0x29EC2C) = 14;
                                U16(0x2AF790) |= 0x1F;
                                STEP(87, 0x33230 /* x_frames_load */, (U16(0x2AF790) & 0xF));
                                v->n = 10;
                                break;
                            case 11:
                                U16(0x2AF790) ^= 0x10;
                                if (I32(0x2AF790) & 0x10) {
                                    U16(0x2AF790) |= 8;
                                }
                                STEP(88, 0x33230 /* x_frames_load */, (U16(0x2AF790) & 0xF));
                                break;
                            }
                            break;
                        }
                    }
                    if (v->n < 12) {
                        STEP(89, 0x189C6 /* sound_play */, 0x21);
                    }
                    v->n = 0;
                    U8(at) = 0;
                }
                U8(0x9291B) = 0;
                break;
            }
            if (I32(0x2AFE67) == 3) {
                if ((uint8_t)(U8(0x9291D) & 0x40)) {
                    U8(0x9291D) &= (~0x40);
                    U8(0x92921) &= (~0x40);
                    U8(0x92922) &= (~0x40);
                    STEP0(90, 0x145D1 /* weapon_next */);
                } else {
                    if ((uint8_t)(U8(0x9291D) & 0x80)) {
                        U8(0x9291D) &= (~0x80);
                        U8(0x92921) &= (~0x80);
                        U8(0x92922) &= (~0x80);
                        I16(0x2AF78A) = 0;
                        STEP0(91, 0x1466B /* status_screen */);
                        I16(0x2AF78A) = 1;
                        I32(0x29F248) = 0;
                        I32(0x29F200) = 0;
                    }
                }
            }
            if (I32(0x29F200) == (-1)) {
                U32(0x29EFA0) = ((I32(0x29EFB0) * 14400) / U32(0x29F23C));
                U32(0x29EFA4) = ((I32(0x29EF8C) * 14400) / U32(0x29F23C));
                I16(0x2AF78A) = 0;
                STEP(92, 0x2BEAC /* save_screen */, (uint32_t)(int32_t)((int16_t)(1)));
                I16(0x2AF78A) = 1;
                I32(0x29F248) = 0;
                if (I32(0x29F200) == (-1)) {
                    break;
                }
            }
            if (I32(0x29F1B8) & 0x8000) {
                I32(0x29F1B8) ^= 0x8000;
            }
        }
        I16(0x2AF78A) = 0;
        I16(0x82ABC) = 0;
        STEP(93, 0x18DD4 /* music_set_volume */, 0, 500);
        STEP0(94, 0x33C55 /* palette_fade_out */);
        I16(0x2AF7A2) = 0;
        I32(0x29F1C0) = 0;
        if (I32(0x29F1B8) & 0x20) {
            STEP0(95, 0x17AAC /* weapon_get */);
        }
        if (I16(0x2AF7A0)) {
            if (!(I32(0x29F1C8) & 0x1000)) {
                STEP(96, 0x2BEAC /* save_screen */, (uint32_t)(int32_t)((int16_t)(0)));
            }
            I32(0x29F1F0) = (-(I32(0x29F1F0)));
        } else {
            I32(0x29F1F0)--;
            if (I32(0x29F1F0) <= 0) {
                I32(0x29F1F0) = (-3);
            }
        }
        if (I32(0x29F1C8) & 0x1000) {
            STEP0(97, 0x2B126 /* ending */);
            if (I32(0x29F200) != (-1)) {
                STEP0(98, 0x2B838 /* credits */);
            }
            GIVE(0);
        }
    }
    GIVE(0);
}

struct open_game_file {
    uint32_t name;
};
const uint32_t z_open_game_file = FRAME(open_game_file, 0x0);
void w_open_game_file(uint32_t base)
{
    struct open_game_file *v = (struct open_game_file *)(M + base);

    switch (PLACE(open_game_file)) {
    case 1: goto s1;
    case 2: goto s2;
    case 3: goto s3;
    case 4: goto s4;
    case 5: goto s5;
    case 6: goto s6;
    case 7: goto s7;
    }
    v->name = ARG(open_game_file, 0);
    STEP(1, 0x72CEA /* fopen */, v->name, 0x80309);
    U32(0x29EFEC) = RESULT;
    if (!(U32(0x29EFEC))) {
        STEP0(2, 0x33772 /* set_text_mode */);
        STEP(3, 0x731C7 /* puts */, v->name);
        STEP0(4, 0x121C4 /* wait_key_or_time */);
        STEP(5, 0x11B65 /* game_exit */, (-1));
    } else {
        STEP(6, 0x72D99 /* fread */, 0x143988, (uint32_t)(1), (uint32_t)(53248u), U32(0x29EFEC));
        I32(0x29EFC0) = RESULT;
        STEP(7, 0x72F4A /* fclose */, U32(0x29EFEC));
    }
    GIVE(0);
}

struct timer_start {
    int32_t none;
};
const uint32_t z_timer_start = FRAME(timer_start, 0x0);
void w_timer_start(uint32_t base)
{
    struct timer_start *v = (struct timer_start *)(M + base);

    switch (PLACE(timer_start)) {
    case 1: goto s1;
    case 2: goto s2;
    case 3: goto s3;
    }
    STEP(1, 0x37B64 /* AIL_register_timer */, 0x11F11);
    I32(0x29EFE0) = (int32_t)RESULT;
    STEP(2, 0x37DB8 /* AIL_set_timer_frequency */, I32(0x29EFE0), (uint32_t)(240));
    STEP(3, 0x37F81 /* AIL_start_timer */, I32(0x29EFE0));
    GIVE(0);
}

struct keyboard_install {
    int32_t none;
};
const uint32_t z_keyboard_install = FRAME(keyboard_install, 0x0);
void w_keyboard_install(uint32_t base)
{
    struct keyboard_install *v = (struct keyboard_install *)(M + base);

    switch (PLACE(keyboard_install)) {
    case 1: goto s1;
    case 2: goto s2;
    }
    STEP(1, 0x7325B /* _dos_getvect */, 9);
    U32(0x29F260) = RESULT;
    STEP(2, 0x72A6C /* _dos_setvect */, 9, 0x121A8);
    GIVE(0);
}

struct wait_key_or_time {
    uint8_t key;
    uint32_t start;
    int32_t nothing;
};
const uint32_t z_wait_key_or_time = FRAME(wait_key_or_time, 0x0);
void w_wait_key_or_time(uint32_t base)
{
    struct wait_key_or_time *v = (struct wait_key_or_time *)(M + base);

    switch (PLACE(wait_key_or_time)) {
    case 1: goto s1;
    }
    v->start = U32(0x29F23C);
    v->key = U8(0x9291C);
    while ((v->key == U8(0x9291C)) && ((U32(0x29F23C) - v->start) < 200)) {
        WAIT(1);
    }
    GIVE(v->nothing);
    GIVE(0);
}

struct stage_select {
    int32_t page;
    int16_t done;
    int32_t last_column;
    int32_t last_row;
    int32_t boss;
    uint16_t k;
    int32_t colour;
    int32_t typed;
    int32_t band;
    int32_t row;
    int32_t set;
    int32_t n;
    int32_t y;
    int32_t dot;
    uint8_t all;
    int32_t line;
    uint8_t beaten;
    int32_t j;
};
const uint32_t z_stage_select = FRAME(stage_select, 0x4);
void w_stage_select(uint32_t base)
{
    struct stage_select *v = (struct stage_select *)(M + base);
    uint32_t at = base + ROUND(sizeof *v);

    switch (PLACE(stage_select)) {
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
    }
    v->page = 0;
    v->last_row = 1;
    v->last_column = 1;
    I32(at) = 0;
    I32(0x29F214) = 0;
    I32(0x29F204) = 0;
    I32(0x2B0302) = 1;
    I32(0x2B02FE) = 0;
    I16(0x2B02EC) = 0;
    STEP0(1, 0x33C55 /* palette_fade_out */);
    v->done = 0;
    I32(0x2B02F6) = 0;
    if (!(I32(0x29F1C8) & 1)) {
        GIVE(0);
    }
    STEP0(2, 0x11BA9 /* install_check */);
    STEP(3, 0x11C3B /* open_game_file */, 0x80324);
    STEP(4, 0x33948 /* picture_read */, 0x1DAE18, 0);
    STEP(5, 0x11C3B /* open_game_file */, 0x80336);
    STEP(6, 0x33948 /* picture_read */, 0x1EAE18, 1);
    STEP(7, 0x11D3A /* load_sprite_file */, 0x80348, 0x28A1C8, 0x15DBE8, 0x3DF00, 0x245710);
    U32(0x29EFF0) = RESULT;
    STEP(8, 0x11D3A /* load_sprite_file */, 0x80353, 0x28A278, U32(0x29EFF0), ((int32_t)(0x19BAE8 - U32(0x29EFF0))), 0x245890);
    U32(0x29EFF0) = RESULT;
    STEP(9, 0x11D3A /* load_sprite_file */, 0x8035E, 0x28A538, U32(0x29EFF0), ((int32_t)(0x19BAE8 - U32(0x29EFF0))), 0x2451A0);
    U32(0x29EFF0) = RESULT;
    STEP(10, 0x11D3A /* load_sprite_file */, 0x80369, 0x28A8A8, U32(0x29EFF0), ((int32_t)(0x19BAE8 - U32(0x29EFF0))), 0x245380);
    U32(0x29EFF0) = RESULT;
    STEP(11, 0x11D3A /* load_sprite_file */, 0x80371, 0x28AA08, U32(0x29EFF0), ((int32_t)(0x19BAE8 - U32(0x29EFF0))), 0x245380);
    U32(0x29EFF0) = RESULT;
    STEP(12, 0x188BD /* sound_load */, 0x8037B, 0x30, U32(0x29EFD0), ((int32_t)(0x283EB0 - U32(0x29EFD0))));
    U32(0x29EFF0) = RESULT;
    STEP(13, 0x188BD /* sound_load */, 0x80385, 0x31, U32(0x29EFF0), ((int32_t)(0x283EB0 - U32(0x29EFF0))));
    U32(0x29EFF0) = RESULT;
    STEP(14, 0x188BD /* sound_load */, 0x8038F, 0x32, U32(0x29EFF0), ((int32_t)(0x283EB0 - U32(0x29EFF0))));
    U32(0x29EFF0) = RESULT;
    STEP(15, 0x188BD /* sound_load */, 0x802D7, 0x0F, U32(0x29EFF0), ((int32_t)(0x283EB0 - U32(0x29EFF0))));
    U32(0x29EFF0) = RESULT;
    STEP(16, 0x188BD /* sound_load */, 0x802E1, 0x11, U32(0x29EFF0), ((int32_t)(0x283EB0 - U32(0x29EFF0))));
    U32(0x29EFF0) = RESULT;
    v->set = 2;
    v->all = 1;
    for (v->boss = 0; v->boss < 8; v->boss++) {
        if (I32(0x29F1C8) & v->set) {
            for (v->colour = 0; v->colour < 48; v->colour++) {
                U8(0x1D80E8 + (uint32_t)(((v->boss * 48) + v->colour))) = ((U8(0x245110 + (uint32_t)((v->boss + 32)) * 0x30 + (uint32_t)((v->colour / 3)) * 0x3 + (uint32_t)((v->colour % 3))) * 2) / 3);
            }
        } else {
            v->all = 0;
        }
        v->set <<= 1;
    }
    STEP0(17, 0x18EAA /* music_stop */);
    if (v->all) {
        STEP(18, 0x18C14 /* music_load */, 0x80399, 0, 0x295F18, 0x5400);
        U32(0x29EFF0) = RESULT;
    } else {
        STEP(19, 0x18C14 /* music_load */, 0x803A4, 0, 0x295F18, 0x5400);
        U32(0x29EFF0) = RESULT;
    }
    STEP(20, 0x18C14 /* music_load */, 0x8025F, 1, U32(0x29EFF0), ((int32_t)(0x29B318 - U32(0x29EFF0))));
    U32(0x29EFF0) = RESULT;
    STEP(21, 0x18D32 /* music_play */, 0, 0);
    I32(0x29F200) = 0;
    U8(0x9291B) = 0;
    U8(0x9291C) &= 0x30;
    U8(0x9291D) = 0;
    U8(0x9291F) &= 0x30;
    U8(0x92920) &= 0x30;
    U8(0x92921) = 0;
    U8(0x92922) = 0;
    for (v->band = 8; v->band < 16; v->band++) {
        STEP(22, 0x12BB4 /* palette_set_band */, (v->band + 32), v->band, 3);
    }
    if (v->all) {
        I32(0x2B0302) = 3;
        I32(0x2B02FE) = 3;
    } else {
        for (v->colour = 0; v->colour < 16; v->colour++) {
            if (I32((0x8585F + (uint32_t)((v->colour >> 2)) * 0x30 + (uint32_t)((v->colour & 3)) * 0xC) + 0x8) == I32(0x29F1F4)) {
                break;
            }
        }
        if (((I32(0x29F1F4) < 1) || (I32(0x29F1F4) > 8)) || (v->colour > 15)) {
            I32(0x2B0302) = 1;
            I32(0x2B02FE) = 0;
        } else {
            I32(0x2B0302) = (v->colour & 3);
            I32(0x2B02FE) = (v->colour >> 2);
        }
    }
    do {
        v->beaten = 0;
        if ((uint8_t)(U8(0x9291C) & 3) && (!(v->done))) {
            if ((uint8_t)(U8(0x9291C) & 1) && (!(I32(at) & 1))) {
                STEP(23, 0x189C6 /* sound_play */, 0x11);
                v->typed = 0;
                v->line = 0;
                I32(at) = 1;
                if ((I32(0x2B02FE) == 0) || (I32(0x2B02FE) == 3)) {
                    if (I32(0x2B0302) < 3) {
                        I32(0x2B0302)++;
                    } else {
                        I32(0x2B0302) = 0;
                    }
                } else {
                    if ((I32(0x2B02FE) == 1) && (I32(0x2B0302) == 1)) {
                        I32(0x2B0302) = 3;
                        I32(0x2B02FE) = v->last_row;
                    } else {
                        if (I32(0x2B0302) == 0) {
                            v->last_row = I32(0x2B02FE);
                            I32(0x2B0302) = 1;
                            I32(0x2B02FE) = 1;
                        } else {
                            I32(0x2B0302) = 0;
                        }
                    }
                }
            } else {
                if ((uint8_t)(U8(0x9291C) & 2) && (!(I32(at) & 2))) {
                    STEP(24, 0x189C6 /* sound_play */, 0x11);
                    v->typed = 0;
                    v->line = 0;
                    I32(at) = 2;
                    if ((I32(0x2B02FE) == 0) || (I32(0x2B02FE) == 3)) {
                        if (I32(0x2B0302) > 0) {
                            I32(0x2B0302)--;
                        } else {
                            I32(0x2B0302) = 3;
                        }
                    } else {
                        if ((I32(0x2B02FE) == 1) && (I32(0x2B0302) == 1)) {
                            I32(0x2B0302) = 0;
                            I32(0x2B02FE) = v->last_row;
                        } else {
                            if (I32(0x2B0302) == 3) {
                                v->last_row = I32(0x2B02FE);
                                I32(0x2B0302) = 1;
                                I32(0x2B02FE) = 1;
                            } else {
                                I32(0x2B0302) = 3;
                            }
                        }
                    }
                }
            }
        } else {
            if ((uint8_t)(U8(0x9291C) & 0xC) && (!(v->done))) {
                if ((uint8_t)(U8(0x9291C) & 4) && (!(I32(at) & 4))) {
                    STEP(25, 0x189C6 /* sound_play */, 0x11);
                    v->typed = 0;
                    v->line = 0;
                    I32(at) = 4;
                    if ((I32(0x2B0302) == 0) || (I32(0x2B0302) == 3)) {
                        if (I32(0x2B02FE) < 3) {
                            I32(0x2B02FE)++;
                        } else {
                            I32(0x2B02FE) = 0;
                        }
                    } else {
                        if ((I32(0x2B02FE) == 1) && (I32(0x2B0302) == 1)) {
                            I32(0x2B02FE) = 3;
                            I32(0x2B0302) = v->last_column;
                        } else {
                            if (I32(0x2B02FE) == 0) {
                                v->last_column = I32(0x2B0302);
                                I32(0x2B0302) = 1;
                                I32(0x2B02FE) = 1;
                            } else {
                                I32(0x2B02FE) = 0;
                            }
                        }
                    }
                } else {
                    if ((uint8_t)(U8(0x9291C) & 8) && (!(I32(at) & 8))) {
                        STEP(26, 0x189C6 /* sound_play */, 0x11);
                        v->typed = 0;
                        v->line = 0;
                        I32(at) = 8;
                        if ((I32(0x2B0302) == 0) || (I32(0x2B0302) == 3)) {
                            if (I32(0x2B02FE) > 0) {
                                I32(0x2B02FE)--;
                            } else {
                                I32(0x2B02FE) = 3;
                            }
                        } else {
                            if ((I32(0x2B02FE) == 1) && (I32(0x2B0302) == 1)) {
                                I32(0x2B02FE) = 0;
                                I32(0x2B0302) = v->last_column;
                            } else {
                                if (I32(0x2B02FE) == 3) {
                                    v->last_column = I32(0x2B0302);
                                    I32(0x2B0302) = 1;
                                    I32(0x2B02FE) = 1;
                                } else {
                                    I32(0x2B02FE) = 3;
                                }
                            }
                        }
                    }
                }
            } else {
                I32(at) = 0;
            }
        }
        if (!(v->done)) {
            I32(0x2B02E8) = I32(0x8585F + (uint32_t)(I32(0x2B02FE)) * 0x30 + (uint32_t)(I32(0x2B0302)) * 0xC);
            I32(0x2B02E4) = I32((0x8585F + (uint32_t)(I32(0x2B02FE)) * 0x30 + (uint32_t)(I32(0x2B0302)) * 0xC) + 0x4);
            I32(0x2B02F2) = I32((0x8585F + (uint32_t)(I32(0x2B02FE)) * 0x30 + (uint32_t)(I32(0x2B0302)) * 0xC) + 0x8);
            if (I32(0x2B02F2) > 0) {
                I32(0x2B02EE) = I32(0x2B02F2);
            } else {
                if (v->all && (I32(0x2B02F2) == (-4))) {
                    I32(0x2B02EE) = 9;
                }
            }
        }
        I32(0x1376E6) = 0;
        STEP(27, 0x33986 /* picture_draw */, 0x1DAE18, 0);
        I32(0x2B018B) = 104;
        I32(0x2B0197) = 59;
        U8(0x2B01E5) = 0;
        for (v->band = 0; v->band < 4; v->band++) {
            switch (v->band) {
            case 0:
                v->j = I32(0x8585F);
                v->y = I32(0x85863);
                break;
            case 1:
                v->j = I32(0x85883);
                v->y = I32(0x85887);
                break;
            case 2:
                v->j = I32(0x858EF);
                v->y = I32(0x858F3);
                break;
            case 3:
                v->j = I32(0x85913);
                v->y = I32(0x85917);
                break;
            }
            I32(0x2B00CC) = v->j;
            I32(0x2B00D8) = v->y;
            BITS8(0x2B0126, 7, 0x1, 0);
            if (v->band < 3) {
                STEP(28, 0x121E9 /* object_set_frame */, 0x2B00A7, (0x28A1C8 + (uint32_t)(((v->page == v->band) ? ((v->band * 2) + 3) : ((v->band * 2) + 2))) * 0x58));
            } else {
                if (v->all) {
                    STEP(29, 0x121E9 /* object_set_frame */, 0x2B00A7, 0x28A4E0);
                } else {
                    STEP(30, 0x121E9 /* object_set_frame */, 0x2B00A7, 0x28A488);
                }
            }
            STEP(31, 0x34C48 /* sprite_setup */, I32(0x29F214), I32(0x29F204), 0x2B00A7, U32(0x2B00C4), 0x248490);
            STEP(32, 0x34D1A /* sprite_draw */, I32(0x29F214), 0x248490);
        }
        switch (v->page) {
        case 0:
            if ((I32(0x2B02F2) > 0) && (I32(0x2B02F2) < 9)) {
                STEP(33, 0x121E9 /* object_set_frame */, 0x2B0166, (0x28A1C8 + (uint32_t)((I32(0x2B02F2) + 9)) * 0x58));
                I16(0x2B02EC) = 1;
                if (I32(0x29F1C8) & (2 << (I32(0x2B02F2) - 1))) {
                    v->beaten = 1;
                }
                v->set = (I32(0x2B02F2) - 1);
            } else {
                if ((I32(0x2B02F2) > 8) || ((I32(0x2B02F2) == (-4)) && v->all)) {
                    STEP(34, 0x121E9 /* object_set_frame */, 0x2B0166, 0x28A850);
                    I16(0x2B02EC) = 1;
                    v->set = 9;
                }
            }
            STEP(35, 0x34C48 /* sprite_setup */, I32(0x29F214), I32(0x29F204), 0x2B0166, U32(0x2B0183), 0x248490);
            STEP(36, 0x34D1A /* sprite_draw */, I32(0x29F214), 0x248490);
            break;
        case 1:
            STEP(37, 0x121E9 /* object_set_frame */, 0x2B0166, 0x28A7F8);
            I16(0x2B02EC) = 1;
            v->set = 8;
            STEP(38, 0x34C48 /* sprite_setup */, I32(0x29F214), I32(0x29F204), 0x2B0166, U32(0x2B0183), 0x248490);
            STEP(39, 0x34D1A /* sprite_draw */, I32(0x29F214), 0x248490);
            if ((I32(0x2B02F2) > 0) && (I32(0x2B02F2) < 9)) {
                I32(0x2B000D) = (I32(0x2B018B) + I32(0x8591F + (uint32_t)((I32(0x2B02F2) - 1)) * 0x8));
                I32(0x2B0019) = I32(0x2B0197);
                I32(0x2B0019) += I32((0x8591F + (uint32_t)((I32(0x2B02F2) - 1)) * 0x8) + 0x4);
                BITS8(0x2B0067, 7, 0x1, 0);
                v->dot++;
                v->dot %= 3;
                STEP(40, 0x121E9 /* object_set_frame */, 0x2AFFE8, (0x28A1C8 + (uint32_t)((v->dot + 20)) * 0x58));
                STEP(41, 0x34C48 /* sprite_setup */, I32(0x29F214), I32(0x29F204), 0x2AFFE8, U32(0x2B0005), 0x248490);
                STEP(42, 0x34D1A /* sprite_draw */, I32(0x29F214), 0x248490);
            }
            break;
        case 2:
            if ((I32(0x2B02F2) > 0) && (I32(0x2B02F2) < 9)) {
                for (v->row = 0; v->row <= v->line; v->row++) {
                    for (v->j = 0; v->j < 10; v->j++) {
                        if ((v->row != v->line) || (v->j <= v->typed)) {
                            STEP(43, 0x1341F /* boss_text_draw */, (I32(0x2B02F2) - 1), (uint32_t)(v->j), v->row);
                        }
                    }
                }
                v->n = (((I32(0x2B02F2) - 1) * 10) + v->line);
                if (({ int32_t t1 = (++v->typed); (t1 >= E_strlen(U32(0x8595F + (uint32_t)(v->n) * 0x4))); })) {
                    if (v->line < 9) {
                        v->typed = 0;
                        v->line++;
                    } else {
                        v->typed--;
                    }
                }
            }
            break;
        }
        if (((((!(v->done)) && (uint8_t)(U8(0x9291C) & 0x80)) && (I32(0x2B02F2) < 0)) && (I32(0x2B02F2) >= (-3))) && (((-(I32(0x2B02F2))) - 1) != v->page)) {
            U8(0x9291C) &= (~0x80);
            U8(0x9291F) &= (~0x80);
            U8(0x92920) &= (~0x80);
            STEP(44, 0x189C6 /* sound_play */, 0x30);
            v->page = ((-(I32(0x2B02F2))) - 1);
            if (I32(0x2B02F2) == (-1)) {
                STEP(45, 0x121E9 /* object_set_frame */, 0x2B0166, 0x28A538);
                I16(0x2B02EC) = 1;
                v->set = 0;
            } else {
                if (I32(0x2B02F2) == (-2)) {
                    STEP(46, 0x121E9 /* object_set_frame */, 0x2B0166, 0x28A7F8);
                    I16(0x2B02EC) = 1;
                    v->set = 8;
                }
            }
            STEP(47, 0x34C48 /* sprite_setup */, I32(0x29F214), I32(0x29F204), 0x2B0166, U32(0x2B0183), 0x248490);
            STEP(48, 0x34D1A /* sprite_draw */, I32(0x29F214), 0x248490);
        }
        if ((I32(0x2B02FE) == 1) && (I32(0x2B0302) == 1)) {
            I32(0x2B024A) = (I32(0x2B02E8) + 1);
            I32(0x2B0256) = (I32(0x2B02E4) + 2);
        } else {
            I32(0x2B024A) = (I32(0x2B02E8) + 0);
            I32(0x2B0256) = (I32(0x2B02E4) + 0);
        }
        U8(0x2B02A4) = 0;
        STEP(49, 0x121E9 /* object_set_frame */, 0x2B0225, 0x28A1C8);
        STEP(50, 0x34C48 /* sprite_setup */, I32(0x29F214), I32(0x29F204), 0x2B0225, U32(0x2B0242), 0x248490);
        STEP(51, 0x34D1A /* sprite_draw */, I32(0x29F214), 0x248490);
        if ((I32(0x2B02FE) == 1) && (I32(0x2B0302) == 1)) {
            I32(0x2B024A) = (I32(0x2B02E8) + 111);
            I32(0x2B0256) = (I32(0x2B02E4) + 2);
        } else {
            I32(0x2B024A) = (I32(0x2B02E8) + 53);
            I32(0x2B0256) = (I32(0x2B02E4) + 0);
        }
        U8(0x2B02A4) = 0x80;
        STEP(52, 0x121E9 /* object_set_frame */, 0x2B0225, 0x28A1C8);
        STEP(53, 0x34C48 /* sprite_setup */, I32(0x29F214), I32(0x29F204), 0x2B0225, U32(0x2B0242), 0x248490);
        STEP(54, 0x34D1A /* sprite_draw */, I32(0x29F214), 0x248490);
        if ((I32(0x2B02FE) == 1) && (I32(0x2B0302) == 1)) {
            I32(0x2B024A) = (I32(0x2B02E8) + 1);
            I32(0x2B0256) = (I32(0x2B02E4) + 80);
        } else {
            I32(0x2B024A) = (I32(0x2B02E8) + 0);
            I32(0x2B0256) = (I32(0x2B02E4) + 37);
        }
        U8(0x2B02A4) = 0;
        STEP(55, 0x121E9 /* object_set_frame */, 0x2B0225, 0x28A220);
        STEP(56, 0x34C48 /* sprite_setup */, I32(0x29F214), I32(0x29F204), 0x2B0225, U32(0x2B0242), 0x248490);
        STEP(57, 0x34D1A /* sprite_draw */, I32(0x29F214), 0x248490);
        if ((I32(0x2B02FE) == 1) && (I32(0x2B0302) == 1)) {
            I32(0x2B024A) = (I32(0x2B02E8) + 111);
            I32(0x2B0256) = (I32(0x2B02E4) + 80);
        } else {
            I32(0x2B024A) = (I32(0x2B02E8) + 53);
            I32(0x2B0256) = (I32(0x2B02E4) + 37);
        }
        U8(0x2B02A4) = 0x80;
        STEP(58, 0x121E9 /* object_set_frame */, 0x2B0225, 0x28A220);
        STEP(59, 0x34C48 /* sprite_setup */, I32(0x29F214), I32(0x29F204), 0x2B0225, U32(0x2B0242), 0x248490);
        STEP(60, 0x34D1A /* sprite_draw */, I32(0x29F214), 0x248490);
        STEP(61, 0x12B87 /* palette_set_color */, 0xD1, (uint32_t)(U8(0x245983)), (uint32_t)(U8(0x245984)), (uint32_t)(U8(0x245985)));
        STEP(62, 0x12B87 /* palette_set_color */, 0xD2, (uint32_t)(U8(0x245980 + (uint32_t)((((I32(0x2B02FA) & 3) * 2) + 2)) * 0x3)), (uint32_t)(U8((0x245980 + (uint32_t)((((I32(0x2B02FA) & 3) * 2) + 2)) * 0x3) + 0x1)), (uint32_t)(U8((0x245980 + (uint32_t)((((I32(0x2B02FA) & 3) * 2) + 2)) * 0x3) + 0x2)));
        STEP(63, 0x12B87 /* palette_set_color */, 0xD3, (uint32_t)(U8(0x245980 + (uint32_t)((((I32(0x2B02FA) & 3) * 2) + 3)) * 0x3)), (uint32_t)(U8((0x245980 + (uint32_t)((((I32(0x2B02FA) & 3) * 2) + 3)) * 0x3) + 0x1)), (uint32_t)(U8((0x245980 + (uint32_t)((((I32(0x2B02FA) & 3) * 2) + 3)) * 0x3) + 0x2)));
        if (I16(0x2B02EC)) {
            v->n = (v->set + 3);
            if (v->beaten) {
                for (v->k = 0; v->k < 48; v->k++) {
                    U8(0x1D80E8 + (uint32_t)(((14 * 48) + v->k))) = ((U8(0x245110 + (uint32_t)(v->n) * 0x30 + (uint32_t)((v->k / 3)) * 0x3 + (uint32_t)((v->k % 3))) * 3) / 4);
                }
            } else {
                STEP(64, 0x12BB4 /* palette_set_band */, v->n, 14, 3);
            }
            I16(0x2B02EC) = 0;
        }
        STEP(65, 0x33986 /* picture_draw */, 0x1EAE18, 1);
        STEP0(66, 0x33BD3 /* wait_vretrace */);
        STEP0(67, 0x3377B /* screen_present */);
        if (!(I16(0x2AF7A4))) {
            STEP0(68, 0x33BE2 /* palette_fade_in */);
        } else {
            if (v->done) {
                if ((I32(0x2B02F6) == 0) || (I32(0x2B02F6) == 5)) {
                    STEP(69, 0x33D55 /* palette_glow */, 8, 8);
                } else {
                    if ((I32(0x2B02F6) == 1) || (I32(0x2B02F6) == 6)) {
                        STEP(70, 0x33D55 /* palette_glow */, 0, 0);
                    } else {
                        if ((I32(0x2B02F6) == 2) || (I32(0x2B02F6) == 7)) {
                            STEP(71, 0x33D55 /* palette_glow */, 15, 15);
                        } else {
                            STEP(72, 0x33CDA /* palette_dim */, 15, 15);
                        }
                    }
                }
                I32(0x2B02F6)++;
            } else {
                STEP(73, 0x33CDA /* palette_dim */, 15, 15);
            }
        }
        if (((!(v->done)) && (uint8_t)(U8(0x9291C) & 0x80)) && ((I32(0x2B02F2) < (-3)) || (I32(0x2B02F2) >= 0))) {
            U8(0x9291C) &= (~0x80);
            U8(0x9291F) &= (~0x80);
            U8(0x92920) &= (~0x80);
            if ((v->all && (I32(0x2B02F2) == (-4))) || (((I32(0x2B02F2) == 0) && (v->page == 0)) && (I32(0x2B02EE) > 8))) {
                if (I32(0x29F1C8) & 0x800) {
                    I32(0x2B02F2) = 12;
                } else {
                    if (I32(0x29F1C8) & 0x400) {
                        I32(0x2B02F2) = 11;
                    } else {
                        if (I32(0x29F1C8) & 0x200) {
                            I32(0x2B02F2) = 10;
                        } else {
                            I32(0x2B02F2) = 9;
                        }
                    }
                }
            } else {
                if (((I32(0x2B02F2) == 0) && (v->page == 0)) && (I32(0x2B02EE) > 0)) {
                    I32(0x2B02F2) = I32(0x2B02EE);
                }
            }
            if (I32(0x2B02F2) > 0) {
                STEP(74, 0x189C6 /* sound_play */, 0xF);
                v->done = 1;
            }
        }
        if ((!(v->done)) && (I32(0x29F200) == (-1))) {
            I32(0x2B02F6) = 8;
            v->done = 1;
        }
        I32(0x2B02FA)++;
    } while ((!(v->done)) || (I32(0x2B02F6) < 8));
    STEP(75, 0x18DD4 /* music_set_volume */, 0, 500);
    STEP(76, 0x16E56 /* wait_ticks */, 100, (uint32_t)(int32_t)((int16_t)(0)));
    STEP0(77, 0x33C55 /* palette_fade_out */);
    GIVE(I32(0x2B02F2));
    GIVE(0);
}

struct weapon_next {
    int32_t next;
    int32_t i;
    int32_t done;
};
const uint32_t z_weapon_next = FRAME(weapon_next, 0x0);
void w_weapon_next(uint32_t base)
{
    struct weapon_next *v = (struct weapon_next *)(M + base);

    switch (PLACE(weapon_next)) {
    case 1: goto s1;
    case 2: goto s2;
    case 3: goto s3;
    }
    v->next = I32(0x29F19C);
    v->done = I32(0x29F1C8);
    do {
        v->next++;
        if (v->next > 8) {
            v->next = 0;
        }
    } while (I32((0x85ABF + (uint32_t)(v->next) * 0x10) + 0x8) && (!(I32((0x85ABF + (uint32_t)(v->next) * 0x10) + 0x8) & v->done)));
    if (v->next != I32(0x29F19C)) {
        I32(0x29F19C) = v->next;
        for (v->i = 0; v->i < 5; v->i++) {
            I16((0x2AFAAC + (uint32_t)(v->i) * 0xBF) + 0x1B) = 0;
            U16((0x2AFAAC + (uint32_t)(v->i) * 0xBF) + 0x19) = 0;
        }
        STEP(1, 0x33276 /* weapon_load */, I32(0x29F19C));
        STEP(2, 0x12BB4 /* palette_set_band */, I32(0x82AF2 + (uint32_t)(I32(0x29F19C)) * 0x4), 8, 3);
        STEP(3, 0x12BB4 /* palette_set_band */, (I32(0x82AF2 + (uint32_t)(I32(0x29F19C)) * 0x4) + 2), 10, 3);
    }
    GIVE(0);
}

struct status_screen {
    int32_t column;
    uint8_t using;
    int32_t x;
    int32_t any;
    int16_t done;
    int32_t sel;
    int32_t row;
    int32_t two;
    int32_t y;
    int32_t i;
};
const uint32_t z_status_screen = FRAME(status_screen, 0x4);
void w_status_screen(uint32_t base)
{
    struct status_screen *v = (struct status_screen *)(M + base);
    uint32_t at = base + ROUND(sizeof *v);

    switch (PLACE(status_screen)) {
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
    v->done = 0;
    v->using = 0;
    I16(0x82ABC) = 0;
    STEP(1, 0x18E14 /* music_fade */, 90, 500);
    for (v->i = 0; v->i < 256; v->i++) {
        U8(0x29EC30 + (uint32_t)(v->i) * 0x3) = U8(0x1D80E8 + (uint32_t)(v->i) * 0x3);
        U8((0x29EC30 + (uint32_t)(v->i) * 0x3) + 0x1) = U8((0x1D80E8 + (uint32_t)(v->i) * 0x3) + 0x1);
        U8((0x29EC30 + (uint32_t)(v->i) * 0x3) + 0x2) = U8((0x1D80E8 + (uint32_t)(v->i) * 0x3) + 0x2);
    }
    STEP0(2, 0x33C55 /* palette_fade_out */);
    STEP(3, 0x11D3A /* load_sprite_file */, 0x803AE, 0x29B318, 0x151BE8, 0xC000, 0x246310);
    U32(0x29EFF0) = RESULT;
    if (((int32_t)(U32(0x29EFF0) - 0x151BE8)) > I32(0x82AA0)) {
        I32(0x82AA0) = ((int32_t)(U32(0x29EFF0) - 0x151BE8));
    }
    STEP0(4, 0x335CC /* status_sounds_load */);
    STEP(5, 0x11C3B /* open_game_file */, 0x803B9);
    STEP0(6, 0x338C9 /* picture_unpack_fine */);
    v->sel = I32(0x29F19C);
    v->row = (v->sel / 5);
    v->column = (v->sel % 5);
    I32(0x29F200) = 0;
    U8(0x9291B) = 0;
    U8(0x9291C) &= 0x30;
    U8(0x9291D) = 0;
    U8(0x9291F) &= 0x30;
    U8(0x92920) &= 0x30;
    U8(0x92921) = 0;
    U8(0x92922) = 0;
    I32(at) = 0;
    do {
        I32(0x29F004) = 0;
        I32(0x29F000) = 0;
        I32(0x29F010) = 0;
        I32(0x29EFF4) = 0;
        I32(0x29EFF8) = 0;
        I32(0x29EFFC) = 0;
        I32(0x29F008) = 0;
        for (v->i = 0; v->i < 10; v->i++) {
            if ((!(I32((0x85ABF + (uint32_t)(v->i) * 0x10) + 0x8))) || (I32(0x29F1C8) & I32((0x85ABF + (uint32_t)(v->i) * 0x10) + 0x8))) {
                v->x = I32(0x85ABF + (uint32_t)(v->i) * 0x10);
                v->y = I32((0x85ABF + (uint32_t)(v->i) * 0x10) + 0x4);
                I32(0x2AF894) = (I32(0x29F214) + v->x);
                I32(0x2AF8A0) = (I32(0x29F204) + v->y);
                U8(0x2AF8EE) = 0;
                if (v->sel == v->i) {
                    STEP(7, 0x121E9 /* object_set_frame */, 0x2AF86F, (0x29C7B8 + (uint32_t)((v->i * 2)) * 0x58));
                } else {
                    STEP(8, 0x121E9 /* object_set_frame */, 0x2AF86F, ((0x29C7B8 + (uint32_t)((v->i * 2)) * 0x58) + 0x58));
                }
                STEP(9, 0x34C48 /* sprite_setup */, I32(0x29F214), I32(0x29F204), 0x2AF86F, U32(0x2AF88C), 0x2475B0);
                STEP(10, 0x34D1A /* sprite_draw */, I32(0x29F214), 0x2475B0);
                STEP(11, 0x1507F /* status_bar */, (v->x + 24), v->y, I32(0x29EBF8 + (uint32_t)(v->i) * 0x4), 28, (v->sel != v->i));
            }
        }
        for (v->i = 0; v->i < 4; v->i++) {
            if (v->i < I32(0x29F1CC)) {
                v->x = I32(0x85A9F + (uint32_t)(v->i) * 0x8);
                v->y = I32((0x85A9F + (uint32_t)(v->i) * 0x8) + 0x4);
                I32(0x2AF894) = (v->x + I32(0x29F214));
                I32(0x2AF8A0) = (v->y + I32(0x29F204));
                U8(0x2AF8EE) = 0;
                if (v->sel == (v->i + 10)) {
                    STEP(12, 0x121E9 /* object_set_frame */, 0x2AF86F, (0x29BD68 + (uint32_t)(I32(0x29EC20 + (uint32_t)(v->i) * 0x4)) * 0x58));
                } else {
                    STEP(13, 0x121E9 /* object_set_frame */, 0x2AF86F, ((0x29BD68 + (uint32_t)(I32(0x29EC20 + (uint32_t)(v->i) * 0x4)) * 0x58) + 0x528));
                }
                STEP(14, 0x34C48 /* sprite_setup */, I32(0x29F214), I32(0x29F204), 0x2AF86F, U32(0x2AF88C), 0x2475B0);
                STEP(15, 0x34D1A /* sprite_draw */, I32(0x29F214), 0x2475B0);
            }
        }
        if ((!(v->using)) && (uint8_t)(U8(0x9291C) & 3)) {
            if ((uint8_t)(U8(0x9291C) & 1) && (!(I32(at) & 1))) {
                I32(at) = 1;
                v->sel = v->row;
                v->row++;
                if (v->row > 1) {
                    v->row = 0;
                }
                for (; ; ) {
                    if (v->column < 5) {
                        if ((!(I32((0x85ABF + (uint32_t)(((v->row * 5) + v->column)) * 0x10) + 0x8))) || (I32(0x29F1C8) & I32((0x85ABF + (uint32_t)(((v->row * 5) + v->column)) * 0x10) + 0x8))) {
                            goto right_found;
                        }
                    } else {
                        if (v->column == 5) {
                            if ((v->row < I32(0x29F1CC)) && (I32(0x29EC20 + (uint32_t)(v->row) * 0x4) > 0)) {
                                goto right_found;
                            }
                        } else {
                            if (v->column == 6) {
                                if (((v->row + 2) < I32(0x29F1CC)) && (I32(0x29EC20 + (uint32_t)((v->row + 2)) * 0x4) > 0)) {
                                    goto right_found;
                                }
                            }
                        }
                    }
                    if (v->column >= 5) {
                        v->row++;
                        if (v->row > 1) {
                            v->row = 0;
                        }
                    } else {
                        v->column++;
                        if (v->column > 4) {
                            v->column = 0;
                        }
                    }
                }
right_found:
                if (v->row != v->sel) {
                    STEP(16, 0x189C6 /* sound_play */, 0x11);
                }
            } else {
                if ((uint8_t)(U8(0x9291C) & 2) && (!(I32(at) & 2))) {
                    I32(at) = 2;
                    v->sel = v->row;
                    v->row--;
                    if (v->row < 0) {
                        v->row = 1;
                    }
                    for (; ; ) {
                        if (v->column < 5) {
                            if ((!(I32((0x85ABF + (uint32_t)(((v->row * 5) + v->column)) * 0x10) + 0x8))) || (I32(0x29F1C8) & I32((0x85ABF + (uint32_t)(((v->row * 5) + v->column)) * 0x10) + 0x8))) {
                                goto left_found;
                            }
                        } else {
                            if (v->column == 5) {
                                if ((v->row < I32(0x29F1CC)) && (I32(0x29EC20 + (uint32_t)(v->row) * 0x4) > 0)) {
                                    goto left_found;
                                }
                            } else {
                                if (v->column == 6) {
                                    if (((v->row + 2) < I32(0x29F1CC)) && (I32(0x29EC20 + (uint32_t)((v->row + 2)) * 0x4) > 0)) {
                                        goto left_found;
                                    }
                                }
                            }
                        }
                        if (v->column >= 5) {
                            v->row--;
                            if (v->row < 0) {
                                v->row = 1;
                            }
                        } else {
                            v->column++;
                            if (v->column > 4) {
                                v->column = 0;
                            }
                        }
                    }
left_found:
                    if (v->row != v->sel) {
                        STEP(17, 0x189C6 /* sound_play */, 0x11);
                    }
                }
            }
        } else {
            if ((!(v->using)) && (uint8_t)(U8(0x9291C) & 0xC)) {
                if ((uint8_t)(U8(0x9291C) & 4) && (!(I32(at) & 4))) {
                    I32(at) = 4;
                    v->sel = v->column;
                    v->two = (I32(0x29EC28) + I32(0x29EC2C));
                    v->any = (((I32(0x29EC20) + I32(0x29EC24)) + I32(0x29EC28)) + I32(0x29EC2C));
                    for (; ; ) {
                        v->column++;
                        if (v->column > 6) {
                            v->column = 0;
                            if (v->sel > 4) {
                                v->row = 0;
                            }
                        }
                        if (v->column < 5) {
                            if ((!(I32((0x85ABF + (uint32_t)(((v->row * 5) + v->column)) * 0x10) + 0x8))) || (I32(0x29F1C8) & I32((0x85ABF + (uint32_t)(((v->row * 5) + v->column)) * 0x10) + 0x8))) {
                                break;
                            }
                        } else {
                            if ((((v->sel > 4) || (v->row == 0)) && (I32(0x29F1CC) > 0)) && (v->any > 0)) {
                                if (v->column == 5) {
                                    break;
                                }
                                if ((I32(0x29F1CC) > 2) && (v->two > 0)) {
                                    if ((I32(0x29F1CC) < 4) || (I32(0x29EC2C) <= 0)) {
                                        v->row = 0;
                                    }
                                    break;
                                }
                            }
                        }
                    }
                    if (v->column != v->sel) {
                        STEP(18, 0x189C6 /* sound_play */, 0x11);
                    }
                } else {
                    if ((uint8_t)(U8(0x9291C) & 8) && (!(I32(at) & 8))) {
                        I32(at) = 8;
                        v->sel = v->column;
                        v->two = (I32(0x29EC28) + I32(0x29EC2C));
                        v->any = (((I32(0x29EC20) + I32(0x29EC24)) + I32(0x29EC28)) + I32(0x29EC2C));
                        for (; ; ) {
                            v->column--;
                            if (v->column < 0) {
                                v->column = 6;
                            }
                            if (v->column < 5) {
                                if (v->sel > 4) {
                                    v->row = 0;
                                }
                                if ((!(I32((0x85ABF + (uint32_t)(((v->row * 5) + v->column)) * 0x10) + 0x8))) || (I32(0x29F1C8) & I32((0x85ABF + (uint32_t)(((v->row * 5) + v->column)) * 0x10) + 0x8))) {
                                    break;
                                }
                            } else {
                                if ((((v->sel > 4) || (v->row == 0)) && (I32(0x29F1CC) > 0)) && (v->any > 0)) {
                                    if (v->column == 5) {
                                        if ((I32(0x29F1CC) < 2) || (I32(0x29EC24) <= 0)) {
                                            v->row = 0;
                                        }
                                        break;
                                    }
                                    if ((I32(0x29F1CC) > 2) && (v->two > 0)) {
                                        break;
                                    }
                                }
                            }
                        }
                        if (v->column != v->sel) {
                            STEP(19, 0x189C6 /* sound_play */, 0x11);
                        }
                    }
                }
            } else {
                I32(at) = 0;
            }
        }
        if (v->column < 5) {
            v->sel = ((v->row * 5) + v->column);
        } else {
            v->sel = ((v->column * 2) + v->row);
        }
        if (((uint8_t)(U8(0x9291D) & 0x80) || (uint8_t)(U8(0x9291C) & 0x80)) || v->using) {
            U8(0x9291C) &= (~0x80);
            U8(0x9291F) &= (~0x80);
            U8(0x92920) &= (~0x80);
            U8(0x9291D) &= (~0x80);
            U8(0x92921) &= (~0x80);
            U8(0x92922) &= (~0x80);
            U8(0x9291B) = 0;
            if (v->sel < 9) {
                v->done = 1;
            } else {
                if (v->sel == 9) {
                    if (I32(0x29F1C8) & I32(0x83AD6 + (uint32_t)(I32(0x29F1F4)) * 0x4)) {
                        STEP(20, 0x189C6 /* sound_play */, 0xF);
                        v->done = 1;
                    } else {
                        STEP(21, 0x189C6 /* sound_play */, 0x12);
                    }
                } else {
                    if (v->using || (I16(0x2AFE7C) < I32(0x82AD8))) {
                        if (I16(0x2AFE7C) < I32(0x82AD8)) {
                            I16(0x2AFE7C)++;
                        }
                        v->using++;
                        if (v->using > (uint8_t)(2)) {
                            I32(0x29EBF8 + (uint32_t)(v->sel) * 0x4)--;
                            if (I32(0x29EBF8 + (uint32_t)(v->sel) * 0x4) <= 0) {
                                v->sel -= 10;
                                for (; v->sel < 3; v->sel++) {
                                    I32(0x29EC20 + (uint32_t)(v->sel) * 0x4) = I32(0x29EC20 + (uint32_t)((v->sel + 1)) * 0x4);
                                }
                                I32(0x29EC2C) = 0;
                                v->sel = I32(0x29F19C);
                                v->row = (v->sel / 5);
                                v->column = (v->sel % 5);
                                v->using = 0;
                            } else {
                                v->using = 1;
                            }
                        }
                        STEP(22, 0x189C6 /* sound_play */, 0x1E);
                    }
                }
            }
        }
        I32(0x2AF894) = (I32(0x29F214) + 160);
        I32(0x2AF8A0) = (I32(0x29F204) + 150);
        U8(0x2AF8EE) = 0x80;
        STEP(23, 0x121E9 /* object_set_frame */, 0x2AF86F, 0x290718);
        STEP(24, 0x34C48 /* sprite_setup */, I32(0x29F214), I32(0x29F204), 0x2AF86F, U32(0x2AF88C), 0x2475B0);
        STEP(25, 0x34D1A /* sprite_draw */, I32(0x29F214), 0x2475B0);
        STEP(26, 0x1507F /* status_bar */, 120, 184, (int32_t)(I16(0x2AFE7C)), I32(0x82AD8), 0);
        I32(0x2AF894) = (I32(0x29F214) + 256);
        I32(0x2AF8A0) = (I32(0x29F204) + 176);
        U8(0x2AF8EE) = 0;
        STEP(27, 0x121E9 /* object_set_frame */, 0x2AF86F, ((I32(0x29F1F0) > 0) ? (0x29B318 + (uint32_t)((I32(0x29F1F0) - 1)) * 0x58) : 0x29B318));
        STEP(28, 0x34C48 /* sprite_setup */, I32(0x29F214), I32(0x29F204), 0x2AF86F, U32(0x2AF88C), 0x2475B0);
        STEP(29, 0x34D1A /* sprite_draw */, I32(0x29F214), 0x2475B0);
        STEP0(30, 0x3377B /* screen_present */);
        if (!(I16(0x2AF7A4))) {
            STEP0(31, 0x33BE2 /* palette_fade_in */);
        } else {
            if (((v->sel >= 0) && (v->sel < 10)) && (I32((0x85ABF + (uint32_t)(v->sel) * 0x10) + 0xC) >= 0)) {
                STEP(32, 0x12BB4 /* palette_set_band */, I32((0x85ABF + (uint32_t)(v->sel) * 0x10) + 0xC), 8, 3);
                STEP0(33, 0x33BD3 /* wait_vretrace */);
                STEP(34, 0x33CDA /* palette_dim */, 15, 15);
            }
        }
    } while (!(v->done));
    STEP(35, 0x16E56 /* wait_ticks */, 100, (uint32_t)(int32_t)((int16_t)(1)));
    U8(0x9291B) = 0;
    U8(0x9291C) &= 0x30;
    U8(0x9291D) = 0;
    U8(0x9291F) &= 0x30;
    U8(0x92920) &= 0x30;
    U8(0x92921) = 0;
    U8(0x92922) = 0;
    STEP0(36, 0x33C55 /* palette_fade_out */);
    for (v->i = 0; v->i < 256; v->i++) {
        U8(0x1D80E8 + (uint32_t)(v->i) * 0x3) = U8(0x29EC30 + (uint32_t)(v->i) * 0x3);
        U8((0x1D80E8 + (uint32_t)(v->i) * 0x3) + 0x1) = U8((0x29EC30 + (uint32_t)(v->i) * 0x3) + 0x1);
        U8((0x1D80E8 + (uint32_t)(v->i) * 0x3) + 0x2) = U8((0x29EC30 + (uint32_t)(v->i) * 0x3) + 0x2);
    }
    if (v->sel < 9) {
        if (v->sel != I32(0x29F19C)) {
            for (v->i = 0; v->i < 5; v->i++) {
                I16((0x2AFAAC + (uint32_t)(v->i) * 0xBF) + 0x1B) = 0;
                U16((0x2AFAAC + (uint32_t)(v->i) * 0xBF) + 0x19) = 0;
            }
            STEP(37, 0x33276 /* weapon_load */, v->sel);
        }
        I32(0x29F19C) = v->sel;
    } else {
        if (v->sel == 9) {
            I16(0x2AF7A0) = 1;
        }
    }
    STEP(38, 0x12BB4 /* palette_set_band */, I32(0x82AF2 + (uint32_t)(I32(0x29F19C)) * 0x4), 8, 3);
    STEP(39, 0x12BB4 /* palette_set_band */, (I32(0x82AF2 + (uint32_t)(I32(0x29F19C)) * 0x4) + 2), 10, 3);
    STEP(40, 0x3330D /* weapon_sounds_load */, I32(0x29F19C));
    STEP(41, 0x18E67 /* music_unfade */, 500);
    I16(0x82ABC) = 1;
    GIVE(0);
}

struct dialog_run {
    int32_t n;
    int16_t go;
    uint32_t d;
    int32_t i;
};
const uint32_t z_dialog_run = FRAME(dialog_run, 0x0);
void w_dialog_run(uint32_t base)
{
    struct dialog_run *v = (struct dialog_run *)(M + base);

    switch (PLACE(dialog_run)) {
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
    }
    v->n = (int32_t)ARG(dialog_run, 0);
    v->go = (int16_t)ARG(dialog_run, 1);
    I32(0x29EF7C) = 0;
    v->d = (0x86A93 + (uint32_t)(v->n) * 0x763);
    if (!(v->go)) {
        STEP(1, 0x158F4 /* dialog_box_start */, I32((v->d) + 0x2), I32((v->d) + 0x6), I32((v->d) + 0xA), I32((v->d) + 0xE), (uint32_t)(U16(v->d)));
        STEP0(2, 0x33479 /* talk_sounds_load */);
        U16(0x2B033E) = 0;
        I32(0x2B033A) = 0;
        I32(0x2B0336) = 0;
        for (v->i = 208; v->i < 224; v->i++) {
            STEP(3, 0x12B5B /* palette_get_color */, v->i, (0x2B0306 + (uint32_t)(v->i) * 0x3), ((0x2B0306 + (uint32_t)(v->i) * 0x3) + 0x1), ((0x2B0306 + (uint32_t)(v->i) * 0x3) + 0x2));
        }
        STEP(4, 0x12BB4 /* palette_set_band */, 114, 13, 3);
        I32(0x29EF68) = (I32(0x29F214) + ((I32((v->d) + 0x2) + I32((v->d) + 0xA)) >> 1));
        I16(0x2AF7CB) = 0;
        I32(0x29EF74) = I32((v->d) + 0x1A);
        if (I32(0x29EF74) != 0x80) {
            I32(0x2AF861) = 0;
            I32(0x2AF7D5) = (I32(0x29F214) + I32((v->d) + 0x1E));
            I32(0x2AF7E1) = (I32(0x29F204) + I32((v->d) + 0x22));
            U8(0x2AF82F) = U8((v->d) + 0x26);
            STEP(5, 0x15DD1 /* anim_goto */, 0x85B5F + (uint32_t)(I32(0x29EF74)) * 0x288, 0x2AF7B0, (uint32_t)((uint16_t)(0x8000)));
            STEP0(6, 0x157AC /* dialog_speaker_draw */);
        }
        STEP(7, 0x189C6 /* sound_play */, 0xE);
        GIVE(I32(0x29EF7C));
    } else {
        switch (U16(0x2B033E)) {
        case 0:
            STEP0(8, 0x15967 /* dialog_box_open */);
            if ((int16_t)RESULT) {
                I32(0x29F200) = 0;
                U8(0x9291B) = 0;
                U8(0x9291C) &= 0x30;
                U8(0x9291D) = 0;
                U8(0x9291F) &= 0x30;
                U8(0x92920) &= 0x30;
                U8(0x92921) = 0;
                U8(0x92922) = 0;
                U16(0x2B033E)++;
            }
            STEP0(9, 0x157AC /* dialog_speaker_draw */);
            break;
        case 1:
            STEP(10, 0x155D2 /* dialog_text_start */, I32((v->d) + 0x12), I32((v->d) + 0x16), (v->d) + 0x5B + (uint32_t)(I32(0x2B0336)) * 0x96 + (uint32_t)(I32(0x2B033A)) * 0x1E, I32((v->d) + 0x1A));
            BITS16(0x2AF7CB, 14, 0x1, 0);
            U16(0x2B033E)++;
            if (I32(0x29EF74) != 0x80) {
                STEP(11, 0x15DD1 /* anim_goto */, 0x85B5F + (uint32_t)(I32(0x29EF74)) * 0x288, 0x2AF7B0, (uint32_t)((uint16_t)(0x8001)));
                STEP0(12, 0x157AC /* dialog_speaker_draw */);
            }
            break;
        case 2:
            STEP0(13, 0x15631 /* dialog_text */);
            if ((int16_t)RESULT) {
                I32(0x2B033A)++;
                if (I32(0x2B033A) < I32((v->d) + 0x2B + (uint32_t)(I32(0x2B0336)) * 0x4)) {
                    STEP(14, 0x1560D /* dialog_text_line */, (v->d) + 0x5B + (uint32_t)(I32(0x2B0336)) * 0x96 + (uint32_t)(I32(0x2B033A)) * 0x1E);
                } else {
                    if (!((int32_t)(U16(0x2AF7CB) >> 14 & 0x1))) {
                        if (I32(0x29EF74) != 0x80) {
                            STEP(15, 0x15DD1 /* anim_goto */, 0x85B5F + (uint32_t)(I32(0x29EF74)) * 0x288, 0x2AF7B0, (uint32_t)((uint16_t)(0x8002)));
                        }
                        BITS16(0x2AF7CB, 14, 0x1, 1);
                    }
                    STEP0(16, 0x1588D /* dialog_wait */);
                    if ((int16_t)RESULT) {
                        I32(0x2B0336)++;
                        if (I32(0x2B0336) < I32((v->d) + 0x27)) {
                            I32(0x2B033A) = 0;
                            U16(0x2B033E) = 1;
                        } else {
                            BITS16(0x2AF7CB, 15, 0x1, 0);
                            U16(0x2B033E)++;
                            if (I32(0x29EF74) != 0x80) {
                                STEP(17, 0x15DD1 /* anim_goto */, 0x85B5F + (uint32_t)(I32(0x29EF74)) * 0x288, 0x2AF7B0, (uint32_t)((uint16_t)(0x8000)));
                            }
                        }
                    }
                }
            } else {
                STEP(18, 0x189C6 /* sound_play */, 0x10);
            }
            break;
        case 3:
            STEP0(19, 0x15A1A /* dialog_box_close */);
            if ((int16_t)RESULT) {
                U16(0x2B033E)++;
            }
            STEP0(20, 0x157AC /* dialog_speaker_draw */);
            break;
        case 4:
            for (v->i = 208; v->i < 224; v->i++) {
                STEP(21, 0x12B87 /* palette_set_color */, v->i, (uint32_t)(U8(0x2B0306 + (uint32_t)(v->i) * 0x3)), (uint32_t)(U8((0x2B0306 + (uint32_t)(v->i) * 0x3) + 0x1)), (uint32_t)(U8((0x2B0306 + (uint32_t)(v->i) * 0x3) + 0x2)));
            }
            STEP(22, 0x3330D /* weapon_sounds_load */, I32(0x29F19C));
            I32(0x29EF7C) |= 0x8000;
            STEP0(23, 0x157AC /* dialog_speaker_draw */);
            break;
        }
    }
    GIVE(I32(0x29EF7C));
    GIVE(0);
}

struct maverick_intro {
    int16_t more;
    int32_t y;
    int32_t n;
    int32_t sky_y;
    int32_t start;
    int16_t shining;
    int32_t sky_x;
    int32_t j;
    int32_t i;
    int32_t x;
    int32_t k;
};
const uint32_t z_maverick_intro = FRAME(maverick_intro, 0x3C0);
void w_maverick_intro(uint32_t base)
{
    struct maverick_intro *v = (struct maverick_intro *)(M + base);
    uint32_t at = base + ROUND(sizeof *v);

    switch (PLACE(maverick_intro)) {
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
    }
    v->shining = 0;
    STEP0(1, 0x18EAA /* music_stop */);
    switch (I32(0x29F1F4)) {
    case 1:
        if (I32(0x29F1C8) & 2) {
            GIVE(0);
        }
        I32(0x29F144) = 0;
        STEP(2, 0x11D3A /* load_sprite_file */, 0x803C9, 0x28A1C8, 0x15DBE8, 0x3DF00, 0x245290);
        U32(0x29EFF0) = RESULT;
        break;
    case 2:
        if (I32(0x29F1C8) & 4) {
            GIVE(0);
        }
        I32(0x29F0F4) = 0;
        STEP(3, 0x11D3A /* load_sprite_file */, 0x803D6, 0x28A1C8, 0x15DBE8, 0x3DF00, 0x245290);
        U32(0x29EFF0) = RESULT;
        break;
    case 3:
        if (I32(0x29F1C8) & 8) {
            GIVE(0);
        }
        I32(0x29F0F8) = 0;
        STEP(4, 0x11D3A /* load_sprite_file */, 0x803E3, 0x28A1C8, 0x15DBE8, 0x3DF00, 0x245290);
        U32(0x29EFF0) = RESULT;
        break;
    case 4:
        if (I32(0x29F1C8) & 0x10) {
            GIVE(0);
        }
        I32(0x29F0D4) = 0;
        STEP(5, 0x11D3A /* load_sprite_file */, 0x803F0, 0x28A1C8, 0x15DBE8, 0x3DF00, 0x245290);
        U32(0x29EFF0) = RESULT;
        break;
    case 5:
        if (I32(0x29F1C8) & 0x20) {
            GIVE(0);
        }
        I32(0x29F064) = 0;
        STEP(6, 0x11D3A /* load_sprite_file */, 0x803FD, 0x28A1C8, 0x15DBE8, 0x3DF00, 0x245290);
        U32(0x29EFF0) = RESULT;
        break;
    case 6:
        if (I32(0x29F1C8) & 0x40) {
            GIVE(0);
        }
        I32(0x29F070) = 0;
        STEP(7, 0x11D3A /* load_sprite_file */, 0x8040A, 0x28A1C8, 0x15DBE8, 0x3DF00, 0x245290);
        U32(0x29EFF0) = RESULT;
        break;
    case 7:
        if (I32(0x29F1C8) & 0x80) {
            GIVE(0);
        }
        I32(0x29F028) = 0;
        STEP(8, 0x11D3A /* load_sprite_file */, 0x80415, 0x28A1C8, 0x15DBE8, 0x3DF00, 0x245290);
        U32(0x29EFF0) = RESULT;
        break;
    case 8:
        if (I32(0x29F1C8) & 0x100) {
            GIVE(0);
        }
        I32(0x29F020) = 0;
        STEP(9, 0x11D3A /* load_sprite_file */, 0x80422, 0x28A1C8, 0x15DBE8, 0x3DF00, 0x245290);
        U32(0x29EFF0) = RESULT;
        break;
    default:
        GIVE(0);
    }
    STEP(10, 0x11D3A /* load_sprite_file */, 0x8042F, 0x28C428, U32(0x29EFF0), ((int32_t)(0x19BAE8 - U32(0x29EFF0))), 0x245A10);
    STEP(11, 0x11D7D /* load_stage_blocks */, 0x8043C, 0, 0x80, 0x245710);
    STEP(12, 0x11CA2 /* load_stage_map */, 0x80449, 0, 0x80);
    STEP(13, 0x11D7D /* load_stage_blocks */, 0x8043C, 1, 1, 0x245710);
    STEP(14, 0x11CA2 /* load_stage_map */, 0x80455, 1, 0);
    STEP(15, 0x11C3B /* open_game_file */, 0x80461);
    STEP(16, 0x33948 /* picture_read */, 0x1BAEE8, 0);
    STEP(17, 0x18D32 /* music_play */, 1, 1);
    E_memset(0x1D80E8, 0, (uint32_t)(0x300));
    STEP(18, 0x12BB4 /* palette_set_band */, 48, 8, 3);
    I32(0x1376E6) = (v->y & 15);
    STEP(19, 0x33986 /* picture_draw */, 0x1BAEE8, 0);
    I32(0x29F200) = 0;
    U8(0x9291B) = 0;
    U8(0x9291C) &= 0x30;
    U8(0x9291D) = 0;
    U8(0x9291F) &= 0x30;
    U8(0x92920) &= 0x30;
    U8(0x92921) = 0;
    U8(0x92922) = 0;
    STEP0(20, 0x3377B /* screen_present */);
    STEP0(21, 0x33BE2 /* palette_fade_in */);
    v->sky_x = 0;
    v->sky_y = 400;
    v->x = 0;
    v->y = 0;
    for (v->i = 0; v->i < 3; v->i++) {
        v->start = U32(0x29F23C);
        I32((at + 0xC0) + 0x25) = 32;
        I32((at + 0xC0) + 0x31) = 0;
        U8((at + 0xC0) + 0x7F) = 0;
        I32((at + 0x300) + 0x25) = 288;
        I32((at + 0x300) + 0x31) = 0;
        U8((at + 0x300) + 0x7F) = 0;
        I32(at + 0x25) = 32;
        I32(at + 0x31) = 200;
        U8(at + 0x7F) = 0;
        I32((at + 0x240) + 0x25) = 288;
        I32((at + 0x240) + 0x31) = 200;
        U8((at + 0x240) + 0x7F) = 0;
        STEP(22, 0x189C6 /* sound_play */, 0x31);
        for (v->j = 0; v->j < 8; v->j++) {
            I32((at + 0xC0) + 0x25) += 32;
            I32((at + 0xC0) + 0x31) += 24;
            I32((at + 0x300) + 0x25) -= 32;
            I32((at + 0x300) + 0x31) += 24;
            I32(at + 0x25) += 32;
            I32(at + 0x31) -= 24;
            I32((at + 0x240) + 0x25) -= 32;
            I32((at + 0x240) + 0x31) -= 24;
            if (v->j < 14) {
                STEP(23, 0x121E9 /* object_set_frame */, (at + 0xC0), 0x28C428);
                STEP(24, 0x121E9 /* object_set_frame */, (at + 0x300), 0x28C480);
                STEP(25, 0x121E9 /* object_set_frame */, at, 0x28C4D8);
                STEP(26, 0x121E9 /* object_set_frame */, (at + 0x240), 0x28C530);
            } else {
                STEP(27, 0x121E9 /* object_set_frame */, (at + 0xC0), 0x28C588);
                STEP(28, 0x121E9 /* object_set_frame */, (at + 0x300), 0x28C5E0);
                STEP(29, 0x121E9 /* object_set_frame */, at, 0x28C638);
                STEP(30, 0x121E9 /* object_set_frame */, (at + 0x240), 0x28C690);
            }
            I32(0x1376E6) = 0;
            STEP(31, 0x33986 /* picture_draw */, 0x1BAEE8, 0);
            if (v->j < 4) {
                STEP(32, 0x34C48 /* sprite_setup */, 0, 0, (at + 0xC0), U32((at + 0xC0) + 0x1D), 0x2475B0);
                STEP(33, 0x34D1A /* sprite_draw */, 0, 0x2475B0);
                STEP(34, 0x34C48 /* sprite_setup */, 0, 0, (at + 0x300), U32((at + 0x300) + 0x1D), 0x2475B0);
                STEP(35, 0x34D1A /* sprite_draw */, 0, 0x2475B0);
                STEP(36, 0x34C48 /* sprite_setup */, 0, 0, at, U32(at + 0x1D), 0x2475B0);
                STEP(37, 0x34D1A /* sprite_draw */, 0, 0x2475B0);
                STEP(38, 0x34C48 /* sprite_setup */, 0, 0, (at + 0x240), U32((at + 0x240) + 0x1D), 0x2475B0);
                STEP(39, 0x34D1A /* sprite_draw */, 0, 0x2475B0);
            }
            if (v->j >= 4) {
                I32((at + 0x180) + 0x25) = 160;
                I32((at + 0x180) + 0x31) = 100;
                STEP(40, 0x121E9 /* object_set_frame */, (at + 0x180), 0x28C6E8);
                STEP(41, 0x34C48 /* sprite_setup */, 0, 0, (at + 0x180), U32((at + 0x180) + 0x1D), 0x2475B0);
                STEP(42, 0x34D1A /* sprite_draw */, 0, 0x2475B0);
            }
            STEP(43, U32(0x8FE63 + (uint32_t)(I32(0x29F1F4)) * 0x4), 0, 0, 0);
            STEP0(44, 0x3377B /* screen_present */);
            if (v->shining && ((uint32_t)(v->n) <= 15)) {
                STEP(45, 0x33D55 /* palette_glow */, v->n, v->n);
                v->n--;
            }
        }
        I32(0x1376E6) = 0;
        STEP(46, 0x33986 /* picture_draw */, 0x1BAEE8, 0);
        STEP0(47, 0x3377B /* screen_present */);
        while (v->shining && v->n) {
            STEP0(48, 0x33BD3 /* wait_vretrace */);
            STEP(49, 0x33D55 /* palette_glow */, v->n, v->n);
            v->n--;
        }
        if (v->i < 1) {
            while (((U32(0x29F23C) - v->start) < 50) && (U32(0x29F23C) >= v->start)) {
                WAIT(50);
            }
        } else {
            if (v->i < 2) {
                while (((U32(0x29F23C) - v->start) < 75) && (U32(0x29F23C) >= v->start)) {
                    WAIT(51);
                }
            }
        }
        if (v->i == 1) {
            v->n = 15;
            v->shining = 1;
        }
    }
    for (v->k = 0; v->k < 8; v->k++) {
        STEP(52, 0x12BB4 /* palette_set_band */, (v->k + 32), v->k, 2);
    }
    STEP(53, 0x12BB4 /* palette_set_band */, 8, 11, 2);
    STEP(54, 0x12BB4 /* palette_set_band */, 114, 13, 2);
    for (v->i = 0; v->i < 16; v->i++) {
        I32(0x1376E6) = (v->y & 15);
        STEP(55, 0x340C8 /* back_draw */, v->sky_x, v->sky_y, 0);
        STEP(56, 0x343D2 /* layer_draw */, v->x, v->y, 1, 0);
        STEP(57, U32(0x8FE63 + (uint32_t)(I32(0x29F1F4)) * 0x4), v->x, v->y, 0);
        I32(0x1376E6) = (v->y & 15);
        STEP0(58, 0x3377B /* screen_present */);
        STEP(59, 0x33D55 /* palette_glow */, v->i, v->i);
    }
    while (v->y < 232) {
        v->sky_y -= 4;
        v->y += 4;
        I32(0x1376E6) = (v->y & 15);
        STEP(60, 0x340C8 /* back_draw */, v->sky_x, v->sky_y, 0);
        STEP(61, 0x343D2 /* layer_draw */, v->x, v->y, 1, 0);
        STEP(62, U32(0x8FE63 + (uint32_t)(I32(0x29F1F4)) * 0x4), v->x, v->y, 0);
        I32(0x1376E6) = (v->y & 15);
        STEP0(63, 0x3377B /* screen_present */);
    }
    while (v->y != 200) {
        v->sky_y += 4;
        v->y -= 4;
        I32(0x1376E6) = (v->y & 15);
        STEP(64, 0x340C8 /* back_draw */, v->sky_x, v->sky_y, 0);
        STEP(65, 0x343D2 /* layer_draw */, v->x, v->y, 1, 0);
        STEP(66, U32(0x8FE63 + (uint32_t)(I32(0x29F1F4)) * 0x4), v->x, v->y, 0);
        I32(0x1376E6) = (v->y & 15);
        STEP0(67, 0x3377B /* screen_present */);
    }
    STEP(68, 0x189C6 /* sound_play */, 0x32);
    v->i = 0;
    do {
        I32(0x1376E6) = (v->y & 15);
        STEP(69, 0x340C8 /* back_draw */, v->sky_x, v->sky_y, 0);
        STEP(70, 0x343D2 /* layer_draw */, v->x, v->y, 1, 0);
        STEP(71, U32(0x8FE63 + (uint32_t)(I32(0x29F1F4)) * 0x4), v->x, v->y, v->i);
        v->more = (int16_t)RESULT;
        STEP(72, 0x179C6 /* boss_name_draw */, v->x, v->y);
        I32(0x1376E6) = (v->y & 15);
        STEP0(73, 0x3377B /* screen_present */);
        if (v->i < 24) {
            STEP(74, 0x12BB4 /* palette_set_band */, ((v->i >> 2) + 40), 2, 3);
        }
        v->i++;
    } while (v->more);
    STEP(75, 0x16E56 /* wait_ticks */, 400, (uint32_t)(int32_t)((int16_t)(0)));
    STEP(76, 0x18DD4 /* music_set_volume */, 0, 500);
    STEP0(77, 0x33C55 /* palette_fade_out */);
    GIVE(0);
}

struct wait_ticks {
    int32_t n;
    int16_t no_skip;
    uint32_t start;
};
const uint32_t z_wait_ticks = FRAME(wait_ticks, 0x0);
void w_wait_ticks(uint32_t base)
{
    struct wait_ticks *v = (struct wait_ticks *)(M + base);

    switch (PLACE(wait_ticks)) {
    case 1: goto s1;
    }
    v->n = (int32_t)ARG(wait_ticks, 0);
    v->no_skip = (int16_t)ARG(wait_ticks, 1);
    v->start = U32(0x29F23C);
    while ((((U32(0x29F23C) - v->start) < v->n) && (v->start <= U32(0x29F23C))) && ((!(I32(0x29F200))) || v->no_skip)) {
        WAIT(1);
    }
    GIVE(0);
}

struct weapon_get {
    int32_t i;
    int32_t j;
};
const uint32_t z_weapon_get = FRAME(weapon_get, 0x0);
void w_weapon_get(uint32_t base)
{
    struct weapon_get *v = (struct weapon_get *)(M + base);

    switch (PLACE(weapon_get)) {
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
    }
    STEP(1, 0x11D7D /* load_stage_blocks */, 0x80470, 0, 0x80, 0x245710);
    STEP(2, 0x11CA2 /* load_stage_map */, 0x80479, 0, 0x80);
    STEP(3, 0x11D7D /* load_stage_blocks */, 0x80482, 1, 1, 0x245710);
    STEP(4, 0x11CA2 /* load_stage_map */, 0x8048A, 1, 0);
    STEP(5, 0x11E89 /* copy_layer */, 2, 1);
    STEP(6, 0x11CA2 /* load_stage_map */, 0x80492, 2, 0);
    for (v->i = 0; v->i < 8; v->i++) {
        STEP(7, 0x12BB4 /* palette_set_band */, (v->i + 32), v->i, 2);
    }
    STEP0(8, 0x18EAA /* music_stop */);
    STEP(9, 0x18C14 /* music_load */, 0x8049D, 1, 0x295F18, 0x5400);
    U32(0x29EFF0) = RESULT;
    STEP(10, 0x188BD /* sound_load */, 0x802D7, 15, U32(0x29EFD0), ((int32_t)(0x283EB0 - U32(0x29EFD0))));
    U32(0x29EFF0) = RESULT;
    STEP(11, 0x18D32 /* music_play */, 1, 0);
    STEP(12, 0x17A6F /* palette_keep_band */, 8);
    STEP(13, 0x12BB4 /* palette_set_band */, 43, 11, 2);
    STEP(14, 0x15E1E /* palette_set_colors */, 115, (uint32_t)((uint16_t)(5)), (uint32_t)((uint16_t)(37)), (uint32_t)((uint16_t)(5)));
    STEP(15, 0x12BB4 /* palette_set_band */, 114, 13, 2);
    I32(0x29F200) = 0;
    U8(0x9291B) = 0;
    U8(0x9291C) &= 0x30;
    U8(0x9291D) = 0;
    U8(0x9291F) &= 0x30;
    U8(0x92920) &= 0x30;
    U8(0x92921) = 0;
    U8(0x92922) = 0;
    I32(0x29EF40) = 0;
    I32(0x29EF44) = 208;
    I32(0x29EF38) = 0;
    I32(0x29EF3C) = 0;
    for (v->i = 0; v->i < 27; v->i++) {
        I32(0x1376E6) = (I32(0x29EF3C) & 15);
        STEP(16, 0x340C8 /* back_draw */, I32(0x29EF40), I32(0x29EF44), 0);
        STEP(17, 0x343D2 /* layer_draw */, I32(0x29EF38), I32(0x29EF3C), 1, 0);
        I32(0x29F214) = I32(0x29EF38);
        I32(0x29F204) = I32(0x29EF3C);
        I32(0x1376E6) = (I32(0x29EF3C) & 15);
        STEP0(18, 0x3377B /* screen_present */);
        if (!(I16(0x2AF7A4))) {
            STEP0(19, 0x33BE2 /* palette_fade_in */);
        }
        I32(0x29EF44) -= 8;
        I32(0x29EF3C) += 8;
    }
    I32(0x29EF44) += 8;
    I32(0x29EF3C) -= 8;
    STEP(20, 0x16E56 /* wait_ticks */, 100, (uint32_t)(int32_t)((int16_t)(0)));
    if (I32(0x29F200) < (-1)) {
        goto end;
    }
    STEP(21, 0x189C6 /* sound_play */, 0xF);
    for (v->i = 0; v->i < 16; v->i++) {
        STEP0(22, 0x33BD3 /* wait_vretrace */);
        STEP(23, 0x33D55 /* palette_glow */, (v->i ^ 15), 15);
    }
    I32(0x29EF40) += (((U16(0x2AF790) & 15) * 320) + 320);
    if ((int32_t)(U16(0x2AF790) >> 3 & 0x1)) {
        I32(0x29EF38) += 640;
    } else {
        I32(0x29EF38) += 320;
    }
    I32(0x1376E6) = (I32(0x29EF3C) & 15);
    STEP(24, 0x340C8 /* back_draw */, I32(0x29EF40), I32(0x29EF44), 0);
    STEP(25, 0x343D2 /* layer_draw */, I32(0x29EF38), I32(0x29EF3C), 1, 0);
    I32(0x29F214) = I32(0x29EF38);
    I32(0x29F204) = I32(0x29EF3C);
    I32(0x1376E6) = (I32(0x29EF3C) & 15);
    STEP0(26, 0x3377B /* screen_present */);
    for (v->i = 0; v->i < 16; v->i++) {
        STEP0(27, 0x33BD3 /* wait_vretrace */);
        STEP(28, 0x33D55 /* palette_glow */, v->i, 15);
    }
    STEP(29, 0x185F1 /* text_type */, 216, 24, 0x804A9);
    STEP(30, 0x185F1 /* text_type */, 216, 40, U32(0x8FFA1 + (uint32_t)((I32(0x29F1F4) - 1)) * 0x8));
    STEP(31, 0x185F1 /* text_type */, 216, 48, U32(0x8FFA1 + (uint32_t)((I32(0x29F1F4) - 1)) * 0x8 + 0x4));
    STEP(32, 0x16E56 /* wait_ticks */, 100, (uint32_t)(int32_t)((int16_t)(0)));
    if (I32(0x29F200) < (-1)) {
        goto end;
    }
    v->i = I32(0x29F1F4);
    I32(0x29F19C) = I8(0x8FF99 + (uint32_t)((v->i - 1)));
    STEP(33, 0x33276 /* weapon_load */, I32(0x29F19C));
    STEP(34, 0x12BB4 /* palette_set_band */, I32(0x82AF2 + (uint32_t)(I32(0x29F19C)) * 0x4), 8, 3);
    STEP(35, 0x12BB4 /* palette_set_band */, (I32(0x82AF2 + (uint32_t)(I32(0x29F19C)) * 0x4) + 2), 10, 3);
    for (v->i = 0; v->i < 16; v->i++) {
        STEP(36, 0x33D55 /* palette_glow */, (v->i ^ 15), 15);
    }
    STEP(37, 0x15E1E /* palette_set_colors */, I32(0x82AF2 + (uint32_t)(I32(0x29F19C)) * 0x4), (uint32_t)((uint16_t)(5)), (uint32_t)((uint16_t)(37)), (uint32_t)((uint16_t)(5)));
    for (v->i = 0; v->i < 16; v->i++) {
        STEP(38, 0x33D55 /* palette_glow */, v->i, 15);
    }
    STEP(39, 0x16E56 /* wait_ticks */, 400, (uint32_t)(int32_t)((int16_t)(0)));
    if (I32(0x29F200) < (-1)) {
        goto end;
    }
    for (v->i = 0; v->i < 12; v->i++) {
        STEP0(40, 0x33BD3 /* wait_vretrace */);
        STEP(41, 0x33CDA /* palette_dim */, (v->i ^ 15), 15);
    }
    I32(0x29EF30) = 320;
    I32(0x29EF34) = 208;
    for (v->i = 0; v->i < 41; v->i++) {
        I32(0x1376E6) = (I32(0x29EF3C) & 15);
        STEP(42, 0x340C8 /* back_draw */, I32(0x29EF40), I32(0x29EF44), 0);
        STEP(43, 0x343D2 /* layer_draw */, I32(0x29EF38), I32(0x29EF3C), 1, 0);
        STEP(44, 0x343D2 /* layer_draw */, I32(0x29EF30), I32(0x29EF34), 2, 1);
        I32(0x29F214) = I32(0x29EF38);
        I32(0x29F204) = I32(0x29EF3C);
        I32(0x1376E6) = (I32(0x29EF3C) & 15);
        STEP0(45, 0x3377B /* screen_present */);
        I32(0x29EF30) -= 8;
    }
    I32(0x29F214) = I32(0x29EF38);
    I32(0x29F204) = I32(0x29EF3C);
    I32(0x29EF30) += 8;
    I32(0x137706) = (I32(0x29EF3C) + 120);
    I32(0x2AFE8C) = (I32(0x29EF38) + 32);
    I32(0x2AFE98) = (I32(0x29EF3C) - 16);
    I16(0x2AFEE4) = 0;
    U8(0x2AFEE6) = 0;
    STEP(46, 0x121E9 /* object_set_frame */, 0x2AFE67, 0x293688);
    I32(0x29F010) = 0;
    STEP(47, 0x189C6 /* sound_play */, 0x1C);
    for (; ; ) {
        STEP0(48, 0x1822D /* weapon_x_lands */);
        if (!(!((int16_t)RESULT))) {
            break;
        }
        I32(0x1376E6) = (I32(0x29EF3C) & 15);
        STEP(49, 0x340C8 /* back_draw */, I32(0x29EF40), I32(0x29EF44), 0);
        STEP(50, 0x343D2 /* layer_draw */, I32(0x29EF38), I32(0x29EF3C), 1, 0);
        STEP(51, 0x343D2 /* layer_draw */, I32(0x29EF30), I32(0x29EF34), 2, 1);
        if (I32(0x29F010) > 0) {
            for (v->j = 0; v->j < I32(0x29F010); v->j++) {
                STEP(52, 0x34D1A /* sprite_draw */, (I32(0x29F214) + I32(0x29EF80)), (0x248490 + (uint32_t)(v->j) * 0x22));
            }
        }
        I32(0x1376E6) = (I32(0x29EF3C) & 15);
        STEP0(53, 0x3377B /* screen_present */);
        I32(0x29F010) = 0;
    }
    STEP0(54, 0x18388 /* weapon_x_tries */);
    I32(0x29F214) = I32(0x29EF38);
    I32(0x29F204) = I32(0x29EF3C);
    I32(0x29F010) = 0;
    I16(0x2AFEE4) = 4;
    STEP(55, 0x189C6 /* sound_play */, 0x1D);
    for (; ; ) {
        STEP0(56, 0x182FF /* weapon_x_leaves */);
        if (!(!((int16_t)RESULT))) {
            break;
        }
        I32(0x1376E6) = (I32(0x29EF3C) & 15);
        STEP(57, 0x340C8 /* back_draw */, I32(0x29EF40), I32(0x29EF44), 0);
        STEP(58, 0x343D2 /* layer_draw */, I32(0x29EF38), I32(0x29EF3C), 1, 0);
        STEP(59, 0x343D2 /* layer_draw */, I32(0x29EF30), I32(0x29EF34), 2, 1);
        if (I32(0x29F010) > 0) {
            for (v->i = 0; v->i < I32(0x29F010); v->i++) {
                { uint32_t t1 = (0x248490 + (uint32_t)(v->i) * 0x22); uint32_t t2 = (v->j = (I32(0x29F214) + I32(0x29EF80))); STEP(60, 0x34D1A /* sprite_draw */, t2, t1); }
            }
        }
        I32(0x1376E6) = (I32(0x29EF3C) & 15);
        STEP0(61, 0x3377B /* screen_present */);
        I32(0x29F010) = 0;
    }
    STEP(62, 0x18DD4 /* music_set_volume */, 0, 500);
    for (v->i = 0; v->i < 27; v->i++) {
        I32(0x1376E6) = (I32(0x29EF3C) & 15);
        STEP(63, 0x340C8 /* back_draw */, I32(0x29EF40), I32(0x29EF44), 0);
        STEP(64, 0x343D2 /* layer_draw */, I32(0x29EF38), I32(0x29EF3C), 1, 0);
        STEP(65, 0x343D2 /* layer_draw */, I32(0x29EF30), I32(0x29EF34), 2, 1);
        I32(0x1376E6) = (I32(0x29EF3C) & 15);
        STEP0(66, 0x3377B /* screen_present */);
        I32(0x29EF44) += 8;
        I32(0x29EF3C) += 8;
        I32(0x29EF34) -= 8;
    }
end:
    STEP0(67, 0x33C55 /* palette_fade_out */);
    I32(0x29F1B8) &= 0xFFDF;
    GIVE(0);
}

struct weapon_x_tries {
    int32_t k;
    int32_t j;
    int32_t tries;
    int32_t i;
    int32_t times;
};
const uint32_t z_weapon_x_tries = FRAME(weapon_x_tries, 0x0);
void w_weapon_x_tries(uint32_t base)
{
    struct weapon_x_tries *v = (struct weapon_x_tries *)(M + base);

    switch (PLACE(weapon_x_tries)) {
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
    }
    I32(0x2AFE67) = 15;
    I32(0x2AFF18) = 0;
    for (v->i = 0; v->i < 5; v->i++) {
        I16((0x2AFAAC + (uint32_t)(v->i) * 0xBF) + 0x1B) = 0;
        U16((0x2AFAAC + (uint32_t)(v->i) * 0xBF) + 0x19) = 0;
    }
    I32(0x29EBF8 + (uint32_t)(I32(0x29F1F4)) * 0x4) = 28;
    if (I32(0x29F1F4) == 4) {
        v->times = 8;
    } else {
        v->times = 2;
    }
    I32(0x8FF95) = 0;
    for (v->tries = 0; v->tries < v->times; v->tries++) {
        do {
            I32(0x29F010) = 0;
            I32(0x29EFF8) = 0;
            I32(0x29EFFC) = 0;
            I32(0x29F1AC) = (-1);
            I32(0x1376E6) = (I32(0x29EF3C) & 15);
            STEP(1, 0x340C8 /* back_draw */, I32(0x29EF40), I32(0x29EF44), 0);
            STEP(2, 0x343D2 /* layer_draw */, I32(0x29EF38), I32(0x29EF3C), 1, 0);
            STEP(3, 0x343D2 /* layer_draw */, I32(0x29EF30), I32(0x29EF34), 2, 1);
            U16(0x2AFE80) |= 8;
            U8(0x2AFFE5) = 0;
            if (!(I32(0x8FF95))) {
                U8(0x2AFFE7) = 0xA0;
                I32(0x8FF95) = 1;
            } else {
                if (I32(0x29F1F4) == 4) {
                    U8(0x2AFFE7) = 0x20;
                } else {
                    U8(0x2AFFE7) = 0;
                }
            }
            STEP0(4, 0x1AE0F /* player_update */);
            I32(0x29F214) = I32(0x29EF38);
            I32(0x29F204) = I32(0x29EF3C);
            if (I32(0x29F1AC) >= 0) {
                STEP(5, 0x1D581 /* shot_fire */, I32(0x29F19C), I32(0x29F1AC));
            }
            STEP0(6, 0x1D5EF /* shots_update */);
            STEP0(7, 0x23026 /* objects_restart */);
            STEP(8, 0x1BB10 /* sprite_single */, I32(0x29F214), I32(0x29F204), 0x2AFE67, U32(0x2AFE84));
            if (I32(0x29F010) > 0) {
                for (v->i = 0; v->i < I32(0x29F010); v->i++) {
                    STEP(9, 0x34D1A /* sprite_draw */, (I32(0x29F214) + I32(0x29EF80)), (0x248490 + (uint32_t)(v->i) * 0x22));
                }
            }
            for (v->j = 0; v->j < I32(0x29EFF8); v->j++) {
                STEP(10, 0x34D1A /* sprite_draw */, (I32(0x29F214) + I32(0x29EF80)), (0x247D20 + (uint32_t)(v->j) * 0x22));
            }
            for (v->k = 0; v->k < I32(0x29EFFC); v->k++) {
                STEP(11, 0x34D1A /* sprite_draw */, (I32(0x29F214) + I32(0x29EF80)), (0x1D83E8 + (uint32_t)(v->k) * 0x22));
            }
            I32(0x1376E6) = (I32(0x29EF3C) & 15);
            STEP0(12, 0x3377B /* screen_present */);
            I32(0x29F248)++;
            U8(0x82ACB)++;
        } while ((int32_t)(U16(0x2AFAC7) >> 7 & 0x1));
        I32(0x8FF95) = 0;
    }
    I32(0x29EBF8 + (uint32_t)(I32(0x29F1F4)) * 0x4) = 28;
    GIVE(0);
}

struct text_type {
    int32_t x;
    int32_t y;
    uint32_t s;
    uint32_t p;
    int32_t at_;
};
const uint32_t z_text_type = FRAME(text_type, 0x0);
void w_text_type(uint32_t base)
{
    struct text_type *v = (struct text_type *)(M + base);

    switch (PLACE(text_type)) {
    case 1: goto s1;
    case 2: goto s2;
    case 3: goto s3;
    }
    v->x = (int32_t)ARG(text_type, 0);
    v->y = (int32_t)ARG(text_type, 1);
    v->s = ARG(text_type, 2);
    for (v->p = v->s, v->at_ = v->x; I8(v->p); (v->p += 0x1) - 0x1, v->at_ += 8) {
        STEP(1, 0x1862C /* glyph_draw */, v->at_, v->y, (uint32_t)(int32_t)(I8(v->p)));
        STEP0(2, 0x3377B /* screen_present */);
        STEP(3, 0x16E56 /* wait_ticks */, 12, (uint32_t)(int32_t)((int16_t)(0)));
    }
    GIVE(0);
}
