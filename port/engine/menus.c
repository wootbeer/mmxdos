/* Made by tools/port_c.py from match/menus.c, which has the comments: not to be edited. */
#include "engine.h"

uint32_t e_options_check(void)
{
    int32_t i = 0;
    int32_t j = 0;
    int32_t wrong = 0;
    wrong = 0;
    if ((int32_t)(U32(0x2B2096) & 0x3) == 3) {
        BITS32(0x2B2096, 0, 0x3, 0);
        wrong = 1;
    }
    if (U8(0x2B209A) >= (uint8_t)(6)) {
        U8(0x2B209A) = 2;
        wrong = 1;
    }
    U8(0x2B209B) = U8((0x9146C + (uint32_t)(U8(0x2B209A)) * 0x1E) + 0x1);
    U8(0x2B209C) = U8((0x9146C + (uint32_t)(U8(0x2B209A)) * 0x1E) + 0x2);
    E_strcpy(0x2B209D, (0x9146C + (uint32_t)(U8(0x2B209A)) * 0x1E) + 0x3);
    for (i = 0; i < 5; i++) {
        if (U8(0x2B20B8 + (uint32_t)(i) * 0x9) >= (uint8_t)(67)) {
            U8(0x2B20B8 + (uint32_t)(i) * 0x9) = 0;
            wrong = 1;
        }
        ;
        for (j = (i + 1); j < 5; j++) {
            if (U8(0x2B20B8 + (uint32_t)(i) * 0x9) == U8(0x2B20B8 + (uint32_t)(j) * 0x9)) {
                U8(0x2B20B8 + (uint32_t)(j) * 0x9) = 0;
                wrong = 1;
            }
        }
        U8((0x2B20B8 + (uint32_t)(i) * 0x9) + 0x1) = U8(0x91214 + (uint32_t)(U8(0x2B20B8 + (uint32_t)(i) * 0x9)) * 0x8);
        E_strcpy((0x2B20B8 + (uint32_t)(i) * 0x9) + 0x2, (0x91214 + (uint32_t)(U8(0x2B20B8 + (uint32_t)(i) * 0x9)) * 0x8) + 0x1);
        if (U8(0x2B20E5 + (uint32_t)(i) * 0x9) >= (uint8_t)(3)) {
            U8(0x2B20E5 + (uint32_t)(i) * 0x9) = 0;
            wrong = 1;
        }
        ;
        for (j = (i + 1); j < 2; j++) {
            if (U8(0x2B20E5 + (uint32_t)(i) * 0x9) == U8(0x2B20E5 + (uint32_t)(j) * 0x9)) {
                U8(0x2B20E5 + (uint32_t)(j) * 0x9) = 0;
                wrong = 1;
            }
        }
        U8((0x2B20E5 + (uint32_t)(i) * 0x9) + 0x1) = U8(0x9142C + (uint32_t)(U8(0x2B20E5 + (uint32_t)(i) * 0x9)) * 0x8);
        E_strcpy((0x2B20E5 + (uint32_t)(i) * 0x9) + 0x2, (0x9142C + (uint32_t)(U8(0x2B20E5 + (uint32_t)(i) * 0x9)) * 0x8) + 0x1);
        if (U8(0x2B2112 + (uint32_t)(i) * 0x9) >= (uint8_t)(5)) {
            U8(0x2B2112 + (uint32_t)(i) * 0x9) = 0;
            wrong = 1;
        }
        ;
        for (j = (i + 1); j < 5; j++) {
            if (U8(0x2B2112 + (uint32_t)(i) * 0x9) == U8(0x2B2112 + (uint32_t)(j) * 0x9)) {
                U8(0x2B2112 + (uint32_t)(j) * 0x9) = 0;
                wrong = 1;
            }
        }
        U8((0x2B2112 + (uint32_t)(i) * 0x9) + 0x1) = U8(0x91444 + (uint32_t)(U8(0x2B2112 + (uint32_t)(i) * 0x9)) * 0x8);
        E_strcpy((0x2B2112 + (uint32_t)(i) * 0x9) + 0x2, (0x91444 + (uint32_t)(U8(0x2B2112 + (uint32_t)(i) * 0x9)) * 0x8) + 0x1);
    }
    return (uint32_t)((int16_t)(wrong));
    return 0;
}

uint32_t e_options_defaults(void)
{
    E_memcpy(0x2B2096, 0x91520, (uint32_t)(169u));
    (int16_t)e_options_check();
    return 0;
}

uint32_t e_options_apply(void)
{
    U8(0x9292B) = U8(0x2B20B9);
    U8(0x9292C) = U8(0x2B20C2);
    U8(0x9292D) = U8(0x2B20CB);
    U8(0x9292E) = U8(0x2B20D4);
    U8(0x9292F) = U8(0x2B20DD);
    U8(0x92930) = 0x48;
    U8(0x92931) = 0x50;
    U8(0x92932) = 0x4B;
    U8(0x92933) = 0x4D;
    if ((int32_t)(U32(0x2B2096) & 0x3)) {
        I32(0x92918) |= 1;
        if ((int32_t)(U32(0x2B2096) & 0x3) == 1) {
            U8(0x92926) = U8(0x2B20E6);
            U8(0x92927) = U8(0x2B20EF);
            U8(0x92928) = U8(0x2B20F8);
            U8(0x92929) = U8(0x2B2101);
            U8(0x9292A) = U8(0x2B210A);
        } else {
            U8(0x92926) = U8(0x2B2113);
            U8(0x92927) = U8(0x2B211C);
            U8(0x92928) = U8(0x2B2125);
            U8(0x92929) = U8(0x2B212E);
            U8(0x9292A) = U8(0x2B2137);
        }
    } else {
        I32(0x92918) &= (~1);
    }
    return 0;
}

uint32_t e_options_save(void)
{
    int32_t i = 0;
    ({ uint32_t t1 = CALL(0x72CEA /* fopen */, 0x804FB, 0x804F8); U32(0x2B1F5C) = t1; });
    if (U32(0x2B1F5C)) {
        CALL(0x737C8 /* fwrite */, 0x2B2096, (uint32_t)(4), (uint32_t)(1), U32(0x2B1F5C));
        CALL(0x737C8 /* fwrite */, 0x2B209A, (uint32_t)(1), (uint32_t)(1), U32(0x2B1F5C));
        for (i = 0; i < 5; i++) {
            CALL(0x737C8 /* fwrite */, (0x2B20B8 + (uint32_t)(i) * 0x9), (uint32_t)(1), (uint32_t)(1), U32(0x2B1F5C));
            CALL(0x737C8 /* fwrite */, (0x2B20E5 + (uint32_t)(i) * 0x9), (uint32_t)(1), (uint32_t)(1), U32(0x2B1F5C));
            CALL(0x737C8 /* fwrite */, (0x2B2112 + (uint32_t)(i) * 0x9), (uint32_t)(1), (uint32_t)(1), U32(0x2B1F5C));
        }
        (int32_t)CALL(0x72F4A /* fclose */, U32(0x2B1F5C));
    }
    return 0;
}

uint32_t e_text_draw(uint32_t s, uint32_t p1, uint32_t p2, uint32_t p3)
{
    int32_t x = (int32_t)p1;
    int32_t y = (int32_t)p2;
    int16_t lit = (int16_t)p3;
    I32(0x2AFA12) = x;
    I32(0x2AFA1E) = y;
    U8(0x2AFA6C) = 0;
    while (U8(s)) {
        if ((U8(s) >= (uint8_t)(0x21)) && (U8(s) <= (uint8_t)(0x7A))) {
            if (lit) {
                CALL(0x121E9 /* object_set_frame */, 0x2AF9ED, (0x29B318 + (uint32_t)((U8(s) - 0x20)) * 0x58));
            } else {
                CALL(0x121E9 /* object_set_frame */, 0x2AF9ED, (0x293E18 + (uint32_t)((U8(s) - 0x20)) * 0x58));
            }
            (int16_t)CALL(0x34C48 /* sprite_setup */, 0, 0, 0x2AF9ED, U32(0x2AFA0A), 0x247D20);
            CALL(0x34D1A /* sprite_draw */, 0, 0x247D20);
        }
        I32(0x2AFA12) += 8;
        (s += 0x1) - 0x1;
    }
    return 0;
}

uint32_t e_text_run(uint32_t p0, uint32_t p1, uint32_t s, uint32_t p3)
{
    int32_t x = (int32_t)p0;
    int32_t y = (int32_t)p1;
    int32_t mode = (int32_t)p3;
    uint32_t p = 0;
    int32_t voice = 0;
    int32_t px = 0;
    int32_t i = 0;
    int32_t py = 0;
    int32_t k = 0;
    int8_t end = 0;
    uint32_t c = 0;
    int32_t j = 0;
    end = 0;
    voice = 0;
    if ((mode & 0xFFF) == 1) {
        I32(0x2B2181) = x;
        I32(0x2B217D) = y;
        I32(0x2B2179) = 0;
        I32(0x2B2175) = 0;
        U32(0x2B213F) = s;
        for (i = 0; i < (40u / 4u); i++) {
            I32(0x2B2149 + (uint32_t)(i) * 0x4) = 0;
        }
        I32(0x2B2145) = 0;
        I16(0x2B2143) = 0;
    } else {
        px = I32(0x2B2181);
        py = I32(0x2B217D);
        for (i = I32(0x2B2179); i < I32(0x2B2175); ) {
            if ((I8(U32(0x2B213F) + (uint32_t)(i)) == (int8_t)(92)) && (I8(U32(0x2B213F) + (uint32_t)((i + 1))) == (int8_t)(117))) {
                k = (i + 2);
                while (I8(U32(0x2B213F) + (uint32_t)((i++))) != (int8_t)(10)) {
                    ;
                }
                if (i > I32(0x2B2175)) {
                    do {
                        if ((I8(U32(0x2B213F) + (uint32_t)(k)) == (int8_t)(92)) && (I8(U32(0x2B213F) + (uint32_t)((k + 1))) == (int8_t)(112))) {
                            k += 2;
                        } else {
                            if (((I8(U32(0x2B213F) + (uint32_t)(k)) == (int8_t)(92)) && (I8(U32(0x2B213F) + (uint32_t)((k + 1))) >= (int8_t)(48))) && (I8(U32(0x2B213F) + (uint32_t)((k + 1))) <= (int8_t)(57))) {
                                k += 2;
                            } else {
                                c = (U32(0x2B213F) + (uint32_t)(k));
                                j = (++k);
                                if (I8(c)) {
                                    e_glyph_draw(px, py, (uint32_t)(int32_t)(I8(c)));
                                    px += 8;
                                }
                                k = j;
                            }
                        }
                    } while (I8(U32(0x2B213F) + (uint32_t)(k)) != (int8_t)(10));
                }
            } else {
                if ((I8(U32(0x2B213F) + (uint32_t)(i)) == (int8_t)(92)) && (I8(U32(0x2B213F) + (uint32_t)((i + 1))) == (int8_t)(112))) {
                    i += 2;
                } else {
                    if (((I8(U32(0x2B213F) + (uint32_t)(i)) == (int8_t)(92)) && (I8(U32(0x2B213F) + (uint32_t)((i + 1))) >= (int8_t)(48))) && (I8(U32(0x2B213F) + (uint32_t)((i + 1))) <= (int8_t)(57))) {
                        i += 2;
                    } else {
                        c = (U32(0x2B213F) + (uint32_t)(i));
                        i++;
                        if (I8(c) == (int8_t)(10)) {
                            px = I32(0x2B2181);
                            py += 8;
                        } else {
                            if (I8(c)) {
                                e_glyph_draw(px, py, (uint32_t)(int32_t)(I8(c)));
                                px += 8;
                            }
                        }
                    }
                }
            }
        }
        if ((mode & 0xFFF) == 2) {
            return (uint32_t)((int16_t)(0));
        }
        do {
            c = (U32(0x2B213F) + (uint32_t)(I32(0x2B2175)));
            if (I8(c) == (int8_t)(9)) {
                end = 2;
                break;
            } else {
                if (I8(c) == (int8_t)(10)) {
                    end = 1;
                    py += 8;
                    if (py >= 200) {
                        if (I32(0x2B217D) >= 8) {
                            I32(0x2B217D) -= 8;
                        } else {
                            I32(0x2B2171) = I32(0x2B2179);
                            while (I8(U32(0x2B213F) + (uint32_t)(I32(0x2B2171))) != (int8_t)(10)) {
                                I32(0x2B2171)++;
                            }
                            do {
                                I32(0x2B2171)++;
                            } while (!(I8(U32(0x2B213F) + (uint32_t)(I32(0x2B2171)))));
                            I32(0x2B2179) = I32(0x2B2171);
                        }
                    }
                    if ((mode & 0xFFF) == 4) {
                        if (I16(0x2B2143)) {
                            I32(0x2B2149 + (uint32_t)(I32(0x2B2145)) * 0x4)++;
                        }
                        I16(0x2B2143) = 1;
                    } else {
                        if (I16(0x2B2143)) {
                            I16(0x2B2143) = 0;
                            I32(0x2B2145)++;
                        }
                    }
                    I32(0x2B2175)++;
                    break;
                } else {
                    if ((I8(c) == (int8_t)(92)) && (I8(c + 0x1) == (int8_t)(112))) {
                        end = 3;
                        I32(0x2B2175) += 2;
                        break;
                    } else {
                        if ((I8(U32(0x2B213F) + (uint32_t)(I32(0x2B2175))) == (int8_t)(92)) && (I8(U32(0x2B213F) + (uint32_t)((I32(0x2B2175) + 1))) == (int8_t)(117))) {
                            mode = ((mode & 0xF000) | 4);
                            I32(0x2B2175) += 2;
                        } else {
                            p = (U32(0x2B213F) + (uint32_t)(I32(0x2B2175)));
                            if (((I8(p) == (int8_t)(92)) && (I8(p + 0x1) >= (int8_t)(48))) && (I8(p + 0x1) <= (int8_t)(57))) {
                                voice = (I8(p + 0x1) - 48);
                                I32(0x2B2175) += 2;
                            } else {
                                p = (U32(0x2B213F) + (uint32_t)(I32(0x2B2175)));
                                if (I8(p)) {
                                    if (((!voice) && (mode & 0x1000)) && (I8(p) != (int8_t)(32))) {
                                        voice = (((int32_t)CALL0(0x72981 /* rand */) & 3) + 11);
                                    }
                                    e_glyph_draw(px, py, (uint32_t)(int32_t)(I8(U32(0x2B213F) + (uint32_t)(I32(0x2B2175)))));
                                    px += 8;
                                }
                                I32(0x2B2175)++;
                            }
                        }
                    }
                }
            }
        } while (((mode & 0xFFF) == 3) || ((mode & 0xFFF) == 4));
        switch (voice) {
        case 1:
            (int32_t)e_sound_play(0x10);
            break;
        case 2:
            (int32_t)e_sound_play(0x38);
            break;
        case 11:
            (int32_t)e_sound_play(0x31);
            break;
        case 12:
            (int32_t)e_sound_play(0x32);
            break;
        case 13:
            (int32_t)e_sound_play(0x33);
            break;
        case 14:
            (int32_t)e_sound_play(0x34);
            break;
        }
    }
    return (uint32_t)((int16_t)(end));
    return 0;
}

uint32_t e_opening_x_draw(uint32_t p0, uint32_t p1, uint32_t p2)
{
    uint32_t at = LOCALS(0xC0);
    int32_t x = (int32_t)p0;
    int32_t y = (int32_t)p1;
    int32_t n = (int32_t)p2;
    I32(at + 0x25) = (I32(0x29F214) + x);
    I32(at + 0x31) = (I32(0x29F204) + y);
    U8(at + 0x7F) = 0;
    CALL(0x121E9 /* object_set_frame */, at, (0x28A1C8 + (uint32_t)(((n < 5) ? (n + 6) : ((n < 10) ? (n + 1) : ((n < 14) ? (15 - n) : ((n < 18) ? (n & 1) : (n - 16)))))) * 0x58));
    if ((int16_t)CALL(0x34C48 /* sprite_setup */, I32(0x29F214), I32(0x29F204), at, U32(at + 0x1D), 0x248490)) {
        CALL(0x34D1A /* sprite_draw */, I32(0x29F214), 0x248490);
    }
    if (n == 0) {
        (int32_t)e_sound_play(0x37);
    } else {
        if (n == 13) {
            (int32_t)e_sound_play(0x39);
        } else {
            if (n == 15) {
                (int32_t)e_sound_play(0x36);
            }
        }
    }
    FREE(0xC0);
    return 0;
}

uint32_t e_opening_sound_1(uint32_t p0)
{
    int32_t sample = (int32_t)p0;
    if (I16(0x82ABC) && (I32(0x923B7) < 8)) {
        e_sound_replay(sample, 0x35, 0x29D4F);
    } else {
        I32(0x923B7) = 8;
    }
    return 0;
}

uint32_t e_opening_sound_2(uint32_t p0)
{
    int32_t sample = (int32_t)p0;
    if (I16(0x82ABC) && (I32(0x923BB) < 8)) {
        e_sound_replay(sample, 0x13, 0x29D85);
    } else {
        I32(0x923BB) = 8;
    }
    return 0;
}

uint32_t e_options_buttons_draw(uint32_t p0)
{
    uint32_t at = LOCALS(0x20);
    int32_t line = (int32_t)p0;
    int32_t i = 0;
    e_text_draw(0x923BF + (uint32_t)((int32_t)(U32(0x2B2096) & 0x3)) * 0x1F, 0x28, 0x38, (uint32_t)(int32_t)((int16_t)((line == 0))));
    for (i = 0; i < 5; i++) {
        switch ((int32_t)(U32(0x2B2096) & 0x3)) {
        case 1:
            (int32_t)CALL(0x739CE /* sprintf */, at, 0x80561, 0x9241C + (uint32_t)(i) * 0x7, (0x2B20E5 + (uint32_t)(i) * 0x9) + 0x2, (0x2B20B8 + (uint32_t)(i) * 0x9) + 0x2);
            break;
        case 2:
            (int32_t)CALL(0x739CE /* sprintf */, at, 0x80561, 0x9241C + (uint32_t)(i) * 0x7, (0x2B2112 + (uint32_t)(i) * 0x9) + 0x2, (0x2B20B8 + (uint32_t)(i) * 0x9) + 0x2);
            break;
        default:
            (int32_t)CALL(0x739CE /* sprintf */, at, 0x80561, 0x9241C + (uint32_t)(i) * 0x7, 0x8022C, (0x2B20B8 + (uint32_t)(i) * 0x9) + 0x2);
            break;
        }
        e_text_draw(at, 0x30, ((i * 8) + 0x50), (uint32_t)(int32_t)((int16_t)((line == (i + 1)))));
    }
    e_text_draw(0x80579, 0x30, 0x88, (uint32_t)(int32_t)((int16_t)((line == 6))));
    FREE(0x20);
    return 0;
}

uint32_t e_options_other_draw(uint32_t p0)
{
    uint32_t at = LOCALS(0x2C);
    int32_t line = (int32_t)p0;
    (int32_t)CALL(0x739CE /* sprintf */, at, 0x8058A, 0x2B209D);
    e_text_draw(at, 0x68, 0xA0, (uint32_t)(int32_t)((int16_t)((line == 7))));
    e_text_draw(0x80595, 0x50, 0xB0, (uint32_t)(int32_t)((int16_t)((line == 8))));
    FREE(0x2C);
    return 0;
}

uint32_t e_ending_x(void)
{
    int32_t stands = 0;
    stands = 0;
    if (I16(0x2AFEE4) == (int16_t)(0)) {
        I32(0x29F244) = 16;
        if ((I32(0x2AFE9C) + 16) >= I32(0x137706)) {
            (int32_t)e_sound_play(0x17);
            I16(0x2AFEE4)++;
            I32(0x2AFE98) += I32(0x29F244);
        } else {
            I32(0x2AFE98) += 16;
        }
        CALL(0x121E9 /* object_set_frame */, 0x2AFE67, 0x293688);
    } else {
        if (I16(0x2AFEE4) < (int16_t)(2)) {
            ({ uint32_t t1 = (0x290718 + (uint32_t)(((I16(0x2AFEE4)++) + 138)) * 0x58); uint32_t t2 = 0x2AFE67; CALL(0x121E9 /* object_set_frame */, t2, t1); });
        } else {
            if (I16(0x2AFEE4) <= (int16_t)(4)) {
                ({ uint32_t t3 = (0x290718 + (uint32_t)(((I16(0x2AFEE4)++) + (82 - 2))) * 0x58); uint32_t t4 = 0x2AFE67; CALL(0x121E9 /* object_set_frame */, t4, t3); });
            } else {
                CALL(0x121E9 /* object_set_frame */, 0x2AFE67, 0x290718);
                stands = 1;
            }
        }
    }
    if ((int16_t)CALL(0x34C48 /* sprite_setup */, I32(0x29F214), I32(0x29F204), 0x2AFE67, U32(0x2AFE84), 0x248490)) {
        CALL(0x34D1A /* sprite_draw */, I32(0x29F214), 0x248490);
    }
    return (uint32_t)stands;
    return 0;
}

uint32_t e_ending_boom(uint32_t p0, uint32_t p1, uint32_t boom, uint32_t p3)
{
    int32_t x = (int32_t)p0;
    int32_t y = (int32_t)p1;
    int32_t going = (int32_t)p3;
    int32_t n = 0;
    uint32_t frame = 0;
    if (!going) {
        U16(boom + 0x1B) |= 0x80;
        ({ int32_t t1 = (((int32_t)CALL0(0x72981 /* rand */) & 0x7F) - 64); I32(boom + 0xA2) = t1; });
        n = (-((int32_t)CALL0(0x72981 /* rand */) & 0x1F));
        I32(boom + 0xA6) = n;
        ({ int32_t t2 = ((int32_t)CALL0(0x72981 /* rand */) & 1); I16(boom + 0x7D) = t2; });
        I16(boom + 0x7B) = 0;
        (int32_t)e_sound_play(0x26);
    }
    I32(boom + 0x25) = (x + I32(boom + 0xA2));
    I32(boom + 0x31) = (y + I32(boom + 0xA6));
    U8(boom + 0x7F) = 0;
    n = ((I16(boom + 0x7B)++) >> 1);
    switch (n) {
    case 0:
        frame = 0x28A220;
set:
        CALL(0x121E9 /* object_set_frame */, boom, frame);
        break;
    case 1:
        if (I32(boom + 0x7D) & 1) {
            frame = 0x28A278;
            goto set;
        } else {
            CALL(0x121E9 /* object_set_frame */, boom, 0x28A2D0);
        }
        break;
    case 2:
        ;
    case 4:
        ;
    case 6:
        if (I32(boom + 0x7D) & 1) {
            CALL(0x121E9 /* object_set_frame */, boom, 0x28A2D0);
        } else {
            CALL(0x121E9 /* object_set_frame */, boom, 0x28A328);
        }
        break;
    case 3:
        if (I32(boom + 0x7D) & 1) {
            CALL(0x121E9 /* object_set_frame */, boom, 0x28A278);
        } else {
            CALL(0x121E9 /* object_set_frame */, boom, 0x28A2D0);
        }
        break;
    case 5:
        ;
    case 7:
        if (I32(boom + 0x7D) & 1) {
            CALL(0x121E9 /* object_set_frame */, boom, 0x28A278);
        } else {
            CALL(0x121E9 /* object_set_frame */, boom, 0x28A2D0);
        }
        break;
    case 8:
        if (I32(boom + 0x7D) & 1) {
            CALL(0x121E9 /* object_set_frame */, boom, 0x28A380);
        } else {
            CALL(0x121E9 /* object_set_frame */, boom, 0x28A488);
        }
        break;
    case 9:
        if (I32(boom + 0x7D) & 1) {
            CALL(0x121E9 /* object_set_frame */, boom, 0x28A3D8);
        } else {
            CALL(0x121E9 /* object_set_frame */, boom, 0x28A4E0);
        }
        break;
    case 10:
        if (I32(boom + 0x7D) & 1) {
            CALL(0x121E9 /* object_set_frame */, boom, 0x28A430);
        } else {
            CALL(0x121E9 /* object_set_frame */, boom, 0x28A538);
        }
        break;
    case 11:
        U16(boom + 0x1B) &= (~0x80);
        return 0;
    }
    (int16_t)CALL(0x34C48 /* sprite_setup */, 0, 0, boom, U32(boom + 0x1D), 0x248490);
    CALL(0x34D1A /* sprite_draw */, 0, 0x248490);
    return 0;
}

uint32_t e_saves_read(void)
{
    ({ uint32_t t1 = CALL(0x72CEA /* fopen */, 0x80650, 0x80309); U32(0x2B1F5C) = t1; });
    if (!(U32(0x2B1F5C))) {
        E_memset(0x2B1F60, 0, (uint32_t)(310u));
        ({ uint32_t t2 = CALL(0x72CEA /* fopen */, 0x80650, 0x804F8); U32(0x2B1F5C) = t2; });
        if (!(U32(0x2B1F5C))) {
            return 0;
        }
        CALL(0x737C8 /* fwrite */, 0x2B1F60, (uint32_t)(310u), (uint32_t)(1), U32(0x2B1F5C));
    } else {
        CALL(0x72D99 /* fread */, 0x2B1F60, (uint32_t)(310u), (uint32_t)(1), U32(0x2B1F5C));
    }
    (int32_t)CALL(0x72F4A /* fclose */, U32(0x2B1F5C));
    return 0;
}

uint32_t e_saves_write(void)
{
    ({ uint32_t t1 = CALL(0x72CEA /* fopen */, 0x80650, 0x804F8); U32(0x2B1F5C) = t1; });
    if (U32(0x2B1F5C)) {
        CALL(0x737C8 /* fwrite */, 0x2B1F60, (uint32_t)(310u), (uint32_t)(1), U32(0x2B1F5C));
        (int32_t)CALL(0x72F4A /* fclose */, U32(0x2B1F5C));
    }
    return 0;
}

uint32_t e_save_draw(uint32_t p0, uint32_t p1, uint32_t p2, uint32_t p3)
{
    uint32_t at = LOCALS(0x2C);
    int32_t n = (int32_t)p0;
    int16_t lit = (int16_t)p1;
    int32_t cursor = (int32_t)p2;
    int16_t blink = (int16_t)p3;
    int32_t has = 0;
    int32_t i = 0;
    int32_t count = 0;
    (int32_t)CALL(0x739CE /* sprintf */, at, 0x80658, (n + 1), 0x2B1F60 + (uint32_t)(n) * 0x1F);
    if (((cursor >= 0) && lit) && blink) {
        U8(at + (uint32_t)((cursor + 4))) = 95;
    }
    ({ int32_t t1 = (48 + (int32_t)E_abs((I32((0x2B1F60 + (uint32_t)(n) * 0x1F) + 0xD) - 1))); U8(at + 0x12) = t1; });
    has = U16((0x2B1F60 + (uint32_t)(n) * 0x1F) + 0x11);
    if (!(has & 1)) {
        U8(at + 0x13) = 45;
    }
    if (!(has & 2)) {
        U8(at + 0x14) = 45;
    }
    if (!(has & 4)) {
        U8(at + 0x15) = 45;
    }
    if (!(has & 8)) {
        U8(at + 0x16) = 45;
    }
    has = I32((0x2B1F60 + (uint32_t)(n) * 0x1F) + 0x13);
    if (!(has & 2)) {
        U8(at + 0x18) = 45;
    }
    if (!(has & 4)) {
        U8(at + 0x19) = 45;
    }
    if (!(has & 8)) {
        U8(at + 0x1A) = 45;
    }
    if (!(has & 0x10)) {
        U8(at + 0x1B) = 45;
    }
    if (!(has & 0x20)) {
        U8(at + 0x1C) = 45;
    }
    if (!(has & 0x40)) {
        U8(at + 0x1D) = 45;
    }
    if (!(has & 0x80)) {
        U8(at + 0x1E) = 45;
    }
    if (!(has & 0x100)) {
        U8(at + 0x1F) = 45;
    }
    has = I32((0x2B1F60 + (uint32_t)(n) * 0x1F) + 0x17);
    count = 0;
    for (i = 0; i < 13; i++) {
        if (has & I32(0x83AD6 + (uint32_t)(i) * 0x4)) {
            count++;
        }
    }
    U8(at + 0x21) = (48 + count);
    has = I32((0x2B1F60 + (uint32_t)(n) * 0x1F) + 0x1B);
    count = 0;
    for (i = 0; i < 13; i++) {
        if (has & I32(0x83AD6 + (uint32_t)(i) * 0x4)) {
            count++;
        }
    }
    U8(at + 0x23) = (48 + count);
    e_text_draw(at, 0x10, (0x50 + (n * 12)), (uint32_t)(int32_t)lit);
    FREE(0x2C);
    return 0;
}
