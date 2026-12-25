/* Made by tools/port_c.py from match/main.c, which has the comments: not to be edited. */
#include "engine.h"

uint32_t e_object_clear(uint32_t obj)
{
    E_memset(obj, 0, (uint32_t)(191u));
    return 0;
}

uint32_t e_load_stage_map(uint32_t name, uint32_t p1, uint32_t p2)
{
    uint32_t at = LOCALS(0x18);
    int32_t n = (int32_t)p1;
    U32(at + 0x0) = p2;
    E_strcpy(at + 0x4, 0x8031A);
    E_strcat(at + 0x4, name);
    CALL(0x11C3B /* open_game_file */, at + 0x4);
    if (I32(at) & 0x80) {
        U32(0x29EFC8) = 0x93261;
    }
    U32((0x1D98A0 + (uint32_t)(n) * 0x28) + 0x8) = U32(0x29EFC8);
    U32((0x1D98A0 + (uint32_t)(n) * 0x28) + 0xC) = (0x151B88 + (uint32_t)(n) * 0x20);
    U32((0x1D98A0 + (uint32_t)(n) * 0x28) + 0x10) = 0x1D9918 + (uint32_t)(n) * 0x600;
    CALL(0x3491F /* scs_unpack */, n);
    if (((int32_t)(U32(0x29EFC8) - 0x93261) / 2) > I32(0x82A88)) {
        I32(0x82A88) = ((int32_t)(U32(0x29EFC8) - 0x93261) / 2);
    }
    FREE(0x18);
    return 0;
}

uint32_t e_load_sprite_file(uint32_t name, uint32_t frames, uint32_t buf, uint32_t p3, uint32_t colours)
{
    uint32_t at = LOCALS(0x14);
    int32_t max = (int32_t)p3;
    E_strcpy(at, 0x8031F);
    E_strcat(at, name);
    CALL(0x11C3B /* open_game_file */, at);
    { uint32_t r = CALL(0x34AD3 /* frs_unpack */, frames, buf, max, colours); FREE(0x14); return r; }
    FREE(0x14);
    return 0;
}

uint32_t e_load_stage_blocks(uint32_t name, uint32_t p1, uint32_t p2, uint32_t colours)
{
    uint32_t at = LOCALS(0x14);
    int32_t n = (int32_t)p1;
    int32_t flags = (int32_t)p2;
    int32_t count = 0;
    E_strcpy(at, 0x8031A);
    E_strcat(at, name);
    CALL(0x11C3B /* open_game_file */, at);
    if (flags & 0x80) {
        U32(0x29EFC4) = 0x1DAE18;
        U32(0x29EF98) = 0x1D90A8;
        U32(0x29EF94) = 0x244918;
    }
    if (n == 2) {
        U32(0x29EFC4) = U32(0x82B9A);
    }
    U32(0x1D98A0 + (uint32_t)(n) * 0x28) = U32(0x29EFC4);
    U32((0x1D98A0 + (uint32_t)(n) * 0x28) + 0x14) = 0x1D90A8 + (uint32_t)(n) * 0x2A8;
    U32((0x1D98A0 + (uint32_t)(n) * 0x28) + 0x1C) = 0x244918 + (uint32_t)(n) * 0x2A8;
    U32((0x1D98A0 + (uint32_t)(n) * 0x28) + 0x20) = 0x244918 + (uint32_t)(n) * 0x2A8;
    count = (int32_t)CALL(0x33FA0 /* bls_unpack */, n, (int32_t)((uint8_t)(flags & 0x7F)), colours);
    I32((0x1D98A0 + (uint32_t)(n) * 0x28) + 0x4) = count;
    U32((0x1D98A0 + (uint32_t)(n) * 0x28) + 0x20) += (uint32_t)(count) * 0x1;
    I32((0x1D98A0 + (uint32_t)(n) * 0x28) + 0x18) = I32(0x29EF90);
    if (((int32_t)(U32(0x29EFC4) - 0x1DAE18)) > I32(0x82A78)) {
        I32(0x82A78) = ((int32_t)(U32(0x29EFC4) - 0x1DAE18));
    }
    if (((int32_t)(U32(0x29EF98) - 0x1D90A8)) > I32(0x82A7C)) {
        I32(0x82A7C) = ((int32_t)(U32(0x29EF98) - 0x1D90A8));
    }
    if (((int32_t)(U32(0x29EF94) - 0x244918)) > I32(0x82A80)) {
        I32(0x82A80) = ((int32_t)(U32(0x29EF94) - 0x244918));
    }
    FREE(0x14);
    return 0;
}

uint32_t e_timer_tick(void)
{
    U32(0x29F22C)++;
    U8(0x83BEE) ^= 1;
    if (U8(0x83BEE)) {
        U32(0x29F23C)++;
        U32(0x29F24C)++;
        U32(0x29F254)++;
        if (U32(0x29F254) > 32) {
            U8(0x2AFFE6) &= (~0xF);
        }
        if ((I16(0x2AF78A) && I16(0x2AF7A4)) && (!(I32(0x29F1B8) & 8))) {
            U32(0x29F250)++;
            if (U32(0x29F250) > 967) {
                U32(0x29F250) = 960;
            }
        }
        if (!(U32(0x29F23C) & 3)) {
            CALL0(0x35469 /* read_controls */);
            if (U8(0x9291B) == (uint8_t)(0x44)) {
                I32(0x29F200) = (-1);
            } else {
                if (((uint8_t)(U8(0x9291F) & 0x80) || (uint8_t)(U8(0x92920) & 0x80)) && (I32(0x29F200) != (-1))) {
                    I32(0x29F200) = (-2);
                } else {
                    if (((uint8_t)(U8(0x9291F) & 0x40) || (uint8_t)(U8(0x92920) & 0x40)) && (I32(0x29F200) != (-1))) {
                        I32(0x29F200) = (-3);
                    }
                }
            }
            if (U32(0x29F238) <= 0) {
                if ((uint8_t)(U8(0x9291C) & 0xF) == (uint8_t)(4)) {
                    U32(0x29F238) = 1;
                }
            } else {
                if ((!(I32(0x2AF790) & 0x10)) || (I16(0x2AFE7C) < I32(0x82AD8))) {
                    U32(0x29F238) = 0;
                } else {
                    if (U32(0x29F238) < 16) {
                        if ((uint8_t)(U8(0x9291C) & 0x20)) {
                            U32(0x29F238) = 0;
                        } else {
                            if (I32(0x2AFEE6) & 0x80) {
                                if ((uint8_t)(U8(0x9291C) & 0xF) == (uint8_t)(2)) {
                                    U32(0x29F238) = 32;
                                } else {
                                    if ((uint8_t)(U8(0x9291C) & 2) && (!((uint8_t)(U8(0x9291C) & 8)))) {
                                        U32(0x29F238) = 16;
                                    } else {
                                        if (((uint8_t)(U8(0x9291C) & 0xF) == (uint8_t)(4)) && (U32(0x29F238) < 15)) {
                                            U32(0x29F238)++;
                                        } else {
                                            U32(0x29F238) = 0;
                                        }
                                    }
                                }
                            } else {
                                if ((uint8_t)(U8(0x9291C) & 0xF) == (uint8_t)(1)) {
                                    U32(0x29F238) = 32;
                                } else {
                                    if ((uint8_t)(U8(0x9291C) & 1) && (!((uint8_t)(U8(0x9291C) & 8)))) {
                                        U32(0x29F238) = 16;
                                    } else {
                                        if (((uint8_t)(U8(0x9291C) & 0xF) == (uint8_t)(4)) && (U32(0x29F238) < 15)) {
                                            U32(0x29F238)++;
                                        } else {
                                            U32(0x29F238) = 0;
                                        }
                                    }
                                }
                            }
                        }
                    } else {
                        if (U32(0x29F238) < 32) {
                            if ((uint8_t)(U8(0x9291C) & 0x20)) {
                                U32(0x29F238) = 0;
                            } else {
                                if (I32(0x2AFEE6) & 0x80) {
                                    if ((uint8_t)(U8(0x9291C) & 0xF) == (uint8_t)(2)) {
                                        U32(0x29F238) = 32;
                                    } else {
                                        if (((uint8_t)(U8(0x9291C) & 2) && (!((uint8_t)(U8(0x9291C) & 8)))) && (U32(0x29F238) < 31)) {
                                            U32(0x29F238)++;
                                        } else {
                                            U32(0x29F238) = 0;
                                        }
                                    }
                                } else {
                                    if ((uint8_t)(U8(0x9291C) & 0xF) == (uint8_t)(1)) {
                                        U32(0x29F238) = 32;
                                    } else {
                                        if (((uint8_t)(U8(0x9291C) & 1) && (!((uint8_t)(U8(0x9291C) & 8)))) && (U32(0x29F238) < 31)) {
                                            U32(0x29F238)++;
                                        } else {
                                            U32(0x29F238) = 0;
                                        }
                                    }
                                }
                            }
                        } else {
                            if (I32(0x2AFEE6) & 0x80) {
                                if (((uint8_t)(U8(0x9291C) & 0xF) == (uint8_t)(2)) && (U32(0x29F238) < 47)) {
                                    U32(0x29F238)++;
                                } else {
                                    U32(0x29F238) = 0;
                                }
                            } else {
                                if (((uint8_t)(U8(0x9291C) & 0xF) == (uint8_t)(1)) && (U32(0x29F238) < 47)) {
                                    U32(0x29F238)++;
                                } else {
                                    U32(0x29F238) = 0;
                                }
                            }
                        }
                    }
                }
            }
        }
    }
    return 0;
}

uint32_t e_palette_zones(void)
{
    int16_t set = 0;
    int32_t at_ = 0;
    int32_t n = 0;
    int32_t count = 0;
    int32_t count2 = 0;
    int16_t down = 0;
    int32_t i = 0;
    int16_t one = 0;
    int16_t up = 0;
    int16_t other = 0;
    int32_t to = 0;
    int32_t from = 0;
    int32_t crossed = 0;
    set = 0;
    crossed = I32(0x2AFE8C);
    count = I32(0x83F63 + (uint32_t)(I32(0x29F1F4)) * 0x44);
    for (i = 0; i < count; i++) {
        at_ = I32((0x83F63 + (uint32_t)(I32(0x29F1F4)) * 0x44) + 0x4 + (uint32_t)(i) * 0x8);
        one = (I16(((0x83F63 + (uint32_t)(I32(0x29F1F4)) * 0x44) + 0x4 + (uint32_t)(i) * 0x8) + 0x4) & 0xFFFF);
        other = (I16(((0x83F63 + (uint32_t)(I32(0x29F1F4)) * 0x44) + 0x4 + (uint32_t)(i) * 0x8) + 0x6) & 0xFFFF);
        if ((at_ > I32(0x29F1F8)) && (at_ <= I32(0x2AFE8C))) {
            set = one;
            crossed = at_;
            break;
        }
        if ((at_ <= I32(0x29F1F8)) && (at_ > I32(0x2AFE8C))) {
            set = other;
            break;
        }
    }
    if (!set) {
        count2 = I32(0x83BEF + (uint32_t)(I32(0x29F1F4)) * 0x44);
        for (i = 0; i < count2; i++) {
            at_ = I32((0x83BEF + (uint32_t)(I32(0x29F1F4)) * 0x44) + 0x4 + (uint32_t)(i) * 0x10);
            from = I32(((0x83BEF + (uint32_t)(I32(0x29F1F4)) * 0x44) + 0x4 + (uint32_t)(i) * 0x10) + 0x4);
            to = I32(((0x83BEF + (uint32_t)(I32(0x29F1F4)) * 0x44) + 0x4 + (uint32_t)(i) * 0x10) + 0x8);
            down = I16(((0x83BEF + (uint32_t)(I32(0x29F1F4)) * 0x44) + 0x4 + (uint32_t)(i) * 0x10) + 0xC);
            up = (I16(((0x83BEF + (uint32_t)(I32(0x29F1F4)) * 0x44) + 0x4 + (uint32_t)(i) * 0x10) + 0xE) & 0xFFFF);
            if ((I32(0x2AFE8C) >= from) && (I32(0x2AFE8C) <= to)) {
                if ((at_ > I32(0x29F1FC)) && (at_ <= I32(0x2AFE98))) {
                    set = down;
                    crossed = at_;
                    break;
                }
                if ((at_ <= I32(0x29F1FC)) && (at_ > I32(0x2AFE98))) {
                    set = up;
                    break;
                }
            }
        }
    }
    switch (set) {
    case 3:
        ;
    case 6:
        CALL(0x12BB4 /* palette_set_band */, 0x2A, 5, (((uint32_t)(I32(0x29F1F4)) >= 0) ? 3 : 0));
        CALL(0x12BB4 /* palette_set_band */, 0x2B, 6, (((uint32_t)(I32(0x29F1F4)) >= 0) ? 3 : 0));
        CALL(0x12BB4 /* palette_set_band */, 0x2C, 7, (((uint32_t)(I32(0x29F1F4)) >= 0) ? 3 : 0));
        break;
    case 1:
        CALL(0x12BB4 /* palette_set_band */, 0x2C, 7, (((uint32_t)(I32(0x29F1F4)) >= 0) ? 3 : 0));
        break;
    case 4:
        CALL(0x12BB4 /* palette_set_band */, 0x25, 5, (((uint32_t)(I32(0x29F1F4)) >= 0) ? 3 : 0));
        CALL(0x12BB4 /* palette_set_band */, 0x26, 6, (((uint32_t)(I32(0x29F1F4)) >= 0) ? 3 : 0));
        CALL(0x12BB4 /* palette_set_band */, 0x2C, 7, (((uint32_t)(I32(0x29F1F4)) >= 0) ? 3 : 0));
        break;
    case 5:
        CALL(0x12BB4 /* palette_set_band */, 0x25, 5, (((uint32_t)(I32(0x29F1F4)) >= 0) ? 3 : 0));
        CALL(0x12BB4 /* palette_set_band */, 0x28, 6, (((uint32_t)(I32(0x29F1F4)) >= 0) ? 3 : 0));
        CALL(0x12BB4 /* palette_set_band */, 0x29, 7, (((uint32_t)(I32(0x29F1F4)) >= 0) ? 3 : 0));
        break;
    case 7:
        CALL(0x12BB4 /* palette_set_band */, 0x2B, 1, (((uint32_t)(I32(0x29F1F4)) >= 0) ? 3 : 0));
        CALL(0x12BB4 /* palette_set_band */, 0x29, 5, (((uint32_t)(I32(0x29F1F4)) >= 0) ? 3 : 0));
        CALL(0x12BB4 /* palette_set_band */, 0x27, 7, (((uint32_t)(I32(0x29F1F4)) >= 0) ? 3 : 0));
        break;
    case 10:
        CALL(0x12BB4 /* palette_set_band */, 0x29, 5, (((uint32_t)(I32(0x29F1F4)) >= 0) ? 3 : 0));
        CALL(0x12BB4 /* palette_set_band */, 0x27, 7, (((uint32_t)(I32(0x29F1F4)) >= 0) ? 3 : 0));
        break;
    case 2:
        CALL(0x12BB4 /* palette_set_band */, 0x27, 7, (((uint32_t)(I32(0x29F1F4)) >= 0) ? 3 : 0));
        break;
    case 8:
        CALL(0x12BB4 /* palette_set_band */, 0x21, 1, (((uint32_t)(I32(0x29F1F4)) >= 0) ? 3 : 0));
        CALL(0x12BB4 /* palette_set_band */, 0x25, 5, (((uint32_t)(I32(0x29F1F4)) >= 0) ? 3 : 0));
        CALL(0x12BB4 /* palette_set_band */, 0x27, 7, (((uint32_t)(I32(0x29F1F4)) >= 0) ? 3 : 0));
        break;
    case 9:
        CALL(0x12BB4 /* palette_set_band */, 0x2C, 5, (((uint32_t)(I32(0x29F1F4)) >= 0) ? 3 : 0));
        CALL(0x12BB4 /* palette_set_band */, 0x2D, 7, (((uint32_t)(I32(0x29F1F4)) >= 0) ? 3 : 0));
        break;
    case 11:
        CALL(0x12BB4 /* palette_set_band */, 0x28, 2, (((uint32_t)(I32(0x29F1F4)) >= 0) ? 3 : 0));
        CALL(0x12BB4 /* palette_set_band */, 0x29, 4, (((uint32_t)(I32(0x29F1F4)) >= 0) ? 3 : 0));
        CALL(0x12BB4 /* palette_set_band */, 0x2A, 6, (((uint32_t)(I32(0x29F1F4)) >= 0) ? 3 : 0));
        CALL(0x12BB4 /* palette_set_band */, 0x2B, 7, (((uint32_t)(I32(0x29F1F4)) >= 0) ? 3 : 0));
        break;
    case 12:
        CALL(0x12BB4 /* palette_set_band */, 0x28, 2, (((uint32_t)(I32(0x29F1F4)) >= 0) ? 3 : 0));
        CALL(0x12BB4 /* palette_set_band */, 0x2C, 4, (((uint32_t)(I32(0x29F1F4)) >= 0) ? 3 : 0));
        CALL(0x12BB4 /* palette_set_band */, 0x2E, 6, (((uint32_t)(I32(0x29F1F4)) >= 0) ? 3 : 0));
        CALL(0x12BB4 /* palette_set_band */, 0x2F, 7, (((uint32_t)(I32(0x29F1F4)) >= 0) ? 3 : 0));
        break;
    case 64:
        CALL(0x12BB4 /* palette_set_band */, 0x22, 2, 3);
        CALL(0x12BB4 /* palette_set_band */, 0x24, 4, 3);
        CALL(0x12BB4 /* palette_set_band */, 0x26, 6, 3);
        CALL(0x12BB4 /* palette_set_band */, 0x27, 7, 3);
        break;
    case 13:
        CALL(0x12BB4 /* palette_set_band */, 0x38, 2, (((uint32_t)(I32(0x29F1F4)) >= 0) ? 3 : 0));
        CALL(0x12BB4 /* palette_set_band */, 0x29, 5, (((uint32_t)(I32(0x29F1F4)) >= 0) ? 3 : 0));
        CALL(0x12BB4 /* palette_set_band */, 0x3C, 6, (((uint32_t)(I32(0x29F1F4)) >= 0) ? 3 : 0));
        break;
    case 14:
        CALL(0x12BB4 /* palette_set_band */, 0x22, 2, (((uint32_t)(I32(0x29F1F4)) >= 0) ? 3 : 0));
        CALL(0x12BB4 /* palette_set_band */, 0x25, 5, (((uint32_t)(I32(0x29F1F4)) >= 0) ? 3 : 0));
        CALL(0x12BB4 /* palette_set_band */, 0x26, 6, (((uint32_t)(I32(0x29F1F4)) >= 0) ? 3 : 0));
        break;
    case 15:
        if (I32(0x29F1C8) & 4) {
            CALL(0x12BB4 /* palette_set_band */, 0x30, 1, (((uint32_t)(I32(0x29F1F4)) >= 0) ? 3 : 0));
            CALL(0x12BB4 /* palette_set_band */, 0x32, 2, (((uint32_t)(I32(0x29F1F4)) >= 0) ? 3 : 0));
            ({ uint32_t t1 = (n = (((uint32_t)(I32(0x29F1F4)) >= 0) ? 3 : 0)); uint32_t t2 = n; uint32_t t3 = 0x34; CALL(0x12BB4 /* palette_set_band */, t3, t2, t1); });
            CALL(0x12BB4 /* palette_set_band */, 0x31, 5, (((uint32_t)(I32(0x29F1F4)) >= 0) ? 3 : 0));
            CALL(0x12BB4 /* palette_set_band */, 0x33, 6, (((uint32_t)(I32(0x29F1F4)) >= 0) ? 3 : 0));
            break;
        }
dark:
        CALL(0x12BB4 /* palette_set_band */, 0x28, 5, (((uint32_t)(I32(0x29F1F4)) >= 0) ? 3 : 0));
        CALL(0x12BB4 /* palette_set_band */, 0x26, 6, (((uint32_t)(I32(0x29F1F4)) >= 0) ? 3 : 0));
        break;
    case 16:
        if (I32(0x29F1C8) & 4) {
            CALL(0x12BB4 /* palette_set_band */, 0x30, 1, (((uint32_t)(I32(0x29F1F4)) >= 0) ? 3 : 0));
            CALL(0x12BB4 /* palette_set_band */, 0x32, 2, (((uint32_t)(I32(0x29F1F4)) >= 0) ? 3 : 0));
            ({ uint32_t t4 = (n = (((uint32_t)(I32(0x29F1F4)) >= 0) ? 3 : 0)); uint32_t t5 = n; uint32_t t6 = 0x34; CALL(0x12BB4 /* palette_set_band */, t6, t5, t4); });
            CALL(0x12BB4 /* palette_set_band */, 0x35, 5, (((uint32_t)(I32(0x29F1F4)) >= 0) ? 3 : 0));
            CALL(0x12BB4 /* palette_set_band */, 0x36, 6, (((uint32_t)(I32(0x29F1F4)) >= 0) ? 3 : 0));
        } else {
            CALL(0x12BB4 /* palette_set_band */, 0x2C, 5, (((uint32_t)(I32(0x29F1F4)) >= 0) ? 3 : 0));
            CALL(0x12BB4 /* palette_set_band */, 0x2B, 6, (((uint32_t)(I32(0x29F1F4)) >= 0) ? 3 : 0));
        }
        break;
    case 17:
        if (I32(0x29F1C8) & 4) {
            CALL(0x12BB4 /* palette_set_band */, 0x32, 2, (((uint32_t)(I32(0x29F1F4)) >= 0) ? 3 : 0));
            CALL(0x12BB4 /* palette_set_band */, 0x28, 5, (((uint32_t)(I32(0x29F1F4)) >= 0) ? 3 : 0));
            CALL(0x12BB4 /* palette_set_band */, 0x33, 6, (((uint32_t)(I32(0x29F1F4)) >= 0) ? 3 : 0));
        } else {
            goto dark;
        }
        break;
    case 18:
        CALL(0x12BB4 /* palette_set_band */, 0x2F, 2, (((uint32_t)(I32(0x29F1F4)) >= 0) ? 3 : 0));
        CALL(0x12BB4 /* palette_set_band */, 0x3B, 6, (((uint32_t)(I32(0x29F1F4)) >= 0) ? 3 : 0));
        CALL(0x12BB4 /* palette_set_band */, 0x2E, 7, (((uint32_t)(I32(0x29F1F4)) >= 0) ? 3 : 0));
        break;
    case 19:
        CALL(0x12BB4 /* palette_set_band */, 0x22, 2, (((uint32_t)(I32(0x29F1F4)) >= 0) ? 3 : 0));
        CALL(0x12BB4 /* palette_set_band */, 0x26, 6, (((uint32_t)(I32(0x29F1F4)) >= 0) ? 3 : 0));
        CALL(0x12BB4 /* palette_set_band */, 0x27, 7, (((uint32_t)(I32(0x29F1F4)) >= 0) ? 3 : 0));
        break;
    case 65:
        CALL(0x12BB4 /* palette_set_band */, 0x20, 0, 3);
        CALL(0x12BB4 /* palette_set_band */, 0x21, 1, 3);
        CALL(0x12BB4 /* palette_set_band */, 0x22, 2, 3);
        CALL(0x12BB4 /* palette_set_band */, 0x23, 3, 3);
        CALL(0x12BB4 /* palette_set_band */, 0x24, 4, 3);
        CALL(0x12BB4 /* palette_set_band */, 0x25, 5, 3);
        CALL(0x12BB4 /* palette_set_band */, 0x26, 6, 3);
        CALL(0x12BB4 /* palette_set_band */, 0x27, 7, 3);
        break;
    case 66:
        CALL(0x12BB4 /* palette_set_band */, 0x28, 0, 3);
        CALL(0x12BB4 /* palette_set_band */, 0x29, 1, 3);
        CALL(0x12BB4 /* palette_set_band */, 0x2A, 2, 3);
        CALL(0x12BB4 /* palette_set_band */, 0x2B, 3, 3);
        CALL(0x12BB4 /* palette_set_band */, 0x2C, 4, 3);
        CALL(0x12BB4 /* palette_set_band */, 0x2D, 5, 3);
        CALL(0x12BB4 /* palette_set_band */, 0x2E, 6, 3);
        CALL(0x12BB4 /* palette_set_band */, 0x2F, 7, 3);
        break;
    case 20:
        if (I32(0x29F1C8) & 0x20) {
            CALL(0x12BB4 /* palette_set_band */, 0x38, 2, (((uint32_t)(I32(0x29F1F4)) >= 0) ? 3 : 0));
            ({ uint32_t t7 = (n = (((uint32_t)(I32(0x29F1F4)) >= 0) ? 3 : 0)); uint32_t t8 = n; uint32_t t9 = 0x3A; CALL(0x12BB4 /* palette_set_band */, t9, t8, t7); });
            CALL(0x12BB4 /* palette_set_band */, 0x27, 7, (((uint32_t)(I32(0x29F1F4)) >= 0) ? 3 : 0));
        } else {
            CALL(0x12BB4 /* palette_set_band */, 0x27, 7, (((uint32_t)(I32(0x29F1F4)) >= 0) ? 3 : 0));
        }
        break;
    case 21:
        if (I32(0x29F1C8) & 0x20) {
            CALL(0x12BB4 /* palette_set_band */, 0x38, 2, 3);
            CALL(0x12BB4 /* palette_set_band */, 0x23, 3, 3);
            CALL(0x12BB4 /* palette_set_band */, 0x27, 7, 3);
        } else {
            CALL(0x12BB4 /* palette_set_band */, 0x27, 7, 3);
        }
        break;
    case 22:
        if (!(I32(0x29F1C8) & 0x20)) {
            CALL(0x12BB4 /* palette_set_band */, 0x22, 2, 3);
            CALL(0x12BB4 /* palette_set_band */, 0x2D, 7, 3);
        } else {
            CALL(0x12BB4 /* palette_set_band */, 0x38, 2, 3);
            CALL(0x12BB4 /* palette_set_band */, 0x23, 3, 3);
            CALL(0x12BB4 /* palette_set_band */, 0x2D, 7, 3);
        }
        break;
    case 23:
        if (!(I32(0x29F1C8) & 0x20)) {
            CALL(0x12BB4 /* palette_set_band */, 0x2A, 2, 3);
            CALL(0x12BB4 /* palette_set_band */, 0x26, 6, 3);
            CALL(0x12BB4 /* palette_set_band */, 0x2D, 7, 3);
        } else {
            CALL(0x12BB4 /* palette_set_band */, 0x39, 2, 3);
            CALL(0x12BB4 /* palette_set_band */, 0x23, 3, 3);
            CALL(0x12BB4 /* palette_set_band */, 0x26, 6, 3);
            CALL(0x12BB4 /* palette_set_band */, 0x2D, 7, 3);
        }
        break;
    case 24:
        if (!(I32(0x29F1C8) & 0x20)) {
            CALL(0x12BB4 /* palette_set_band */, 0x2A, 2, 3);
            CALL(0x12BB4 /* palette_set_band */, 0x2E, 6, 3);
            CALL(0x12BB4 /* palette_set_band */, 0x2F, 7, 3);
        } else {
            CALL(0x12BB4 /* palette_set_band */, 0x39, 2, 3);
            CALL(0x12BB4 /* palette_set_band */, 0x23, 3, 3);
            CALL(0x12BB4 /* palette_set_band */, 0x2E, 6, 3);
            CALL(0x12BB4 /* palette_set_band */, 0x2F, 7, 3);
        }
        break;
    case 25:
        CALL(0x12BB4 /* palette_set_band */, 0x22, 2, 3);
        CALL(0x12BB4 /* palette_set_band */, 0x24, 4, 3);
        CALL(0x12BB4 /* palette_set_band */, 0x25, 5, 3);
        CALL(0x12BB4 /* palette_set_band */, 0x26, 6, 3);
        CALL(0x12BB4 /* palette_set_band */, 0x27, 7, 3);
        break;
    case 26:
        CALL(0x12BB4 /* palette_set_band */, 0x28, 2, 3);
        CALL(0x12BB4 /* palette_set_band */, 0x23, 3, 3);
        CALL(0x12BB4 /* palette_set_band */, 0x29, 4, 3);
        CALL(0x12BB4 /* palette_set_band */, 0x2A, 5, 3);
        CALL(0x12BB4 /* palette_set_band */, 0x2B, 6, 3);
        CALL(0x12BB4 /* palette_set_band */, 0x2C, 7, 3);
        break;
    case 27:
        CALL(0x12BB4 /* palette_set_band */, 0x2D, 2, 3);
        CALL(0x12BB4 /* palette_set_band */, 0x2E, 3, 3);
        CALL(0x12BB4 /* palette_set_band */, 0x2F, 5, 3);
        break;
    case 28:
        CALL(0x12BB4 /* palette_set_band */, 0x20, 5, 3);
        break;
    case 32:
        CALL(0x12BB4 /* palette_set_band */, 0x23, 3, 3);
        CALL(0x12BB4 /* palette_set_band */, 0x25, 5, 3);
        CALL(0x12BB4 /* palette_set_band */, 0x26, 6, 3);
        CALL(0x12BB4 /* palette_set_band */, 0x27, 7, 3);
        break;
    case 33:
        CALL(0x12BB4 /* palette_set_band */, 0x2D, 3, 3);
        CALL(0x12BB4 /* palette_set_band */, 0x2E, 5, 3);
        CALL(0x12BB4 /* palette_set_band */, 0x2F, 6, 3);
        CALL(0x12BB4 /* palette_set_band */, 0x2A, 7, 3);
        break;
    case 34:
        CALL(0x12BB4 /* palette_set_band */, 0x2D, 3, 3);
        CALL(0x12BB4 /* palette_set_band */, 0x24, 4, 3);
        CALL(0x12BB4 /* palette_set_band */, 0x2E, 5, 3);
        CALL(0x12BB4 /* palette_set_band */, 0x2F, 6, 3);
        CALL(0x12BB4 /* palette_set_band */, 0x2A, 7, 3);
        break;
    case 35:
        CALL(0x12BB4 /* palette_set_band */, 0x25, 5, 3);
        CALL(0x12BB4 /* palette_set_band */, 0x27, 7, 3);
        break;
    case 36:
        CALL(0x12BB4 /* palette_set_band */, 0x2E, 5, 3);
        CALL(0x12BB4 /* palette_set_band */, 0x2A, 7, 3);
        break;
    case 37:
        CALL(0x12BB4 /* palette_set_band */, 0x23, 3, 3);
        CALL(0x12BB4 /* palette_set_band */, 0x2F, 5, 3);
        CALL(0x12BB4 /* palette_set_band */, 0x26, 6, 3);
        CALL(0x12BB4 /* palette_set_band */, 0x2A, 7, 3);
        break;
    case 38:
        CALL(0x12BB4 /* palette_set_band */, 0x2C, 3, 3);
        CALL(0x12BB4 /* palette_set_band */, 0x24, 4, 3);
        CALL(0x12BB4 /* palette_set_band */, 0x2B, 6, 3);
        break;
    case 39:
        CALL(0x12BB4 /* palette_set_band */, 0x2D, 4, 3);
        break;
    case 40:
        CALL(0x12BB4 /* palette_set_band */, 0x25, 5, 3);
        break;
    case 41:
        CALL(0x12BB4 /* palette_set_band */, 0x2D, 5, 3);
        break;
    }
    return (uint32_t)crossed;
    return 0;
}

uint32_t e_palette_get_color(uint32_t p0, uint32_t r, uint32_t g, uint32_t b)
{
    int32_t i = (int32_t)p0;
    U8(r) = U8(0x1DAB18 + (uint32_t)(i) * 0x3);
    U8(g) = U8((0x1DAB18 + (uint32_t)(i) * 0x3) + 0x1);
    U8(b) = U8((0x1DAB18 + (uint32_t)(i) * 0x3) + 0x2);
    return 0;
}

uint32_t e_camera_follow_x(void)
{
    int32_t x = 0;
    int32_t away = 0;
    x = (I32(0x2AFE8C) - 160);
    away = (x - I32(0x29F214));
    if (away > 10) {
        I32(0x29F214) += 10;
    } else {
        if (away < (-10)) {
            I32(0x29F214) -= 10;
        } else {
            I32(0x29F214) = x;
        }
    }
    return 0;
}

uint32_t e_camera_follow_y(uint32_t p0)
{
    int32_t push_y = (int32_t)p0;
    int32_t to = 0;
    int32_t d = 0;
    int32_t away = 0;
    if ((I32(0x2AFE9C) < (I32(0x29F204) + 96)) && (!(I32(0x29F1B8) & 0x8000))) {
        away = ((I32(0x2AFE9C) - 96) - I32(0x29F204));
        if (away > ((push_y < 0) ? (-push_y) : push_y)) {
            I32(0x29F204) += 4;
        } else {
            if (away < (-((push_y < 0) ? (-push_y) : push_y))) {
                I32(0x29F204) -= 4;
            } else {
                I32(0x29F204) = (I32(0x2AFE9C) - 96);
            }
        }
    } else {
        if ((I32(0x2AFE9C) > (I32(0x29F204) + 160)) && (!(I32(0x29F1B8) & 0x8000))) {
            away = ((I32(0x2AFE9C) - 160) - I32(0x29F204));
            if (away > ((push_y < 0) ? (-push_y) : push_y)) {
                I32(0x29F204) += 4;
            } else {
                if (away < (-((push_y < 0) ? (-push_y) : push_y))) {
                    I32(0x29F204) -= 4;
                } else {
                    I32(0x29F204) = (I32(0x2AFE9C) - 160);
                }
            }
        } else {
            if (!(I32(0x2AFEE7) & 0x1F)) {
                to = (I32(0x2AFE9C) - 136);
                d = (to - I32(0x29F204));
                if (d > 4) {
                    I32(0x29F204) += 4;
                } else {
                    if (d < (-4)) {
                        I32(0x29F204) -= 4;
                    } else {
                        I32(0x29F204) = to;
                    }
                }
            }
        }
    }
    return 0;
}

uint32_t e_camera_slide_x(void)
{
    if (I32(0x29F214) > I32(0x29F1D8)) {
        I32(0x29F214) -= 4;
        if (I32(0x29F214) <= I32(0x29F1D8)) {
            I32(0x29F214) = I32(0x29F1D8);
            I16(0x82AD4) = 0;
        }
    } else {
        if (I32(0x29F214) < I32(0x29F1D8)) {
            I32(0x29F214) += 4;
            if (I32(0x29F214) >= I32(0x29F1D8)) {
                I32(0x29F214) = I32(0x29F1D8);
                I16(0x82AD4) = 0;
            }
        } else {
            I16(0x82AD4) = 0;
        }
    }
    (int32_t)CALL(0x1BB10 /* sprite_single */, I32(0x29F214), I32(0x29F204), 0x2AFE67, U32(0x2AFE84));
    return 0;
}

uint32_t e_camera_slide_y(void)
{
    if (I32(0x29F204) > I32(0x29F1E4)) {
        I32(0x29F204) -= 4;
        if (I32(0x29F204) <= I32(0x29F1E4)) {
            I32(0x29F204) = I32(0x29F1E4);
            I16(0x82AD6) = 0;
        }
    } else {
        if (I32(0x29F204) < I32(0x29F1E4)) {
            I32(0x29F204) += 4;
            if (I32(0x29F204) >= I32(0x29F1E4)) {
                I32(0x29F204) = I32(0x29F1E4);
                I16(0x82AD6) = 0;
            }
        } else {
            I16(0x82AD6) = 0;
        }
    }
    (int32_t)CALL(0x1BB10 /* sprite_single */, I32(0x29F214), I32(0x29F204), 0x2AFE67, U32(0x2AFE84));
    return 0;
}

uint32_t e_camera_area_x(uint32_t least, uint32_t most, uint32_t p2, uint32_t p3)
{
    int32_t from = (int32_t)p2;
    int32_t to = (int32_t)p3;
    switch (I32(0x29F1F4)) {
    case 6:
        if (((I32(0x2AFE98) >= 0x1160) && (I32(0x2AFE98) <= 0x11FF)) && (I32(0x2AFE8C) <= 0x500)) {
            I32(most) = 0x500;
        } else {
            if (I32(0x29F1B8) & 4) {
                I32(least) = I32((U32(0x1D98D4)) + 0x18);
                I32(most) = I32((U32(0x1D98D4)) + 0x1C);
            } else {
                if ((I32(0x29F1B8) & 2) && (I32(0x2AFE98) >= 0x450)) {
                    I32(least) = 0x5F0;
                }
            }
        }
        break;
    case 9:
        if (from == 0x400) {
            if (I32(0x2AFE8C) < 0x900) {
                I32(most) = 0x900;
            } else {
                if (I32(0x2AFE8C) < 0xEC0) {
                    I32(least) = I32((U32(0x1D98D4)) + 0x18);
                    I32(most) = I32((U32(0x1D98D4)) + 0x1C);
                } else {
                    I32(least) = I32((U32(0x1D98D4)) + 0x18);
                }
            }
        }
        break;
    case 10:
        if (from == 0x500) {
            if (I32(0x2AFE8C) < 0x600) {
                I32(most) = 0x600;
            } else {
                if (I32(0x2AFE8C) < 0xD00) {
                    I32(least) = I32((U32(0x1D98D4)) + 0x18);
                    I32(most) = I32((U32(0x1D98D4)) + 0x1C);
                } else {
                    I32(least) = I32((U32(0x1D98D4)) + 0x18);
                }
            }
        } else {
            if (from == 0x200) {
                if (I32(0x2AFE8C) >= 0xE40) {
                    I32(least) = I32((U32(0x1D98D4)) + 0x18);
                    I32(most) = I32((U32(0x1D98D4)) + 0x1C);
                }
            }
        }
        break;
    case 11:
        if (from == 0x200) {
            if (I32(0x2AFE8C) < 0x140) {
                I32(most) = 0x140;
            } else {
                if (I32(0x2AFE8C) < 0xA00) {
                    I32(least) = 0x750;
                    I32(most) = 0xA00;
                } else {
                    if (I32(0x2AFE8C) < 0xB30) {
                        I32(least) = I32((U32(0x1D98D4)) + 0x18);
                        I32(most) = I32((U32(0x1D98D4)) + 0x1C);
                    } else {
                        if (I32(0x2AFE98) < 0x280) {
                            I32(least) = 0xB30;
                        } else {
                            I32(least) = I32((U32(0x1D98D4)) + 0x18);
                        }
                    }
                }
            }
        } else {
            if (from == 0x100) {
                if (I32(0x2AFE8C) < 0x140) {
                    I32(most) = 0x140;
                } else {
                    if (I32(0x2AFE8C) < 0x270) {
                        I32(least) = I32((U32(0x1D98D4)) + 0x18);
                        I32(most) = I32((U32(0x1D98D4)) + 0x1C);
                    } else {
                        if ((I32(0x2AFE8C) < 0x3B0) && (I32(0x2AFE98) >= 0x170)) {
                            I32(least) = I32((U32(0x1D98D4)) + 0x18);
                            I32(most) = 0x3B0;
                        } else {
                            if (I32(0x2AFE8C) < 0x3B0) {
                                I32(least) = 0x270;
                                I32(most) = 0x3B0;
                            } else {
                                if (I32(0x2AFE8C) < 0x620) {
                                    I32(least) = I32((U32(0x1D98D4)) + 0x18);
                                    I32(most) = 0x620;
                                } else {
                                    if (I32(0x2AFE8C) < 0x750) {
                                        I32(least) = I32((U32(0x1D98D4)) + 0x18);
                                        I32(most) = I32((U32(0x1D98D4)) + 0x1C);
                                    } else {
                                        if ((I32(0x2AFE8C) < 0x890) && (I32(0x2AFE98) >= 0x1C0)) {
                                            I32(least) = 0x750;
                                            I32(most) = 0x890;
                                        } else {
                                            if (I32(0x2AFE8C) < 0x890) {
                                                I32(least) = I32((U32(0x1D98D4)) + 0x18);
                                                I32(most) = 0x890;
                                            } else {
                                                if ((I32(0x2AFE8C) < 0xC70) && (I32(0x2AFE98) >= 0x1C0)) {
                                                    I32(least) = 0xB30;
                                                    I32(most) = 0xC70;
                                                } else {
                                                    if (I32(0x2AFE8C) < 0xF40) {
                                                        I32(least) = 0xB30;
                                                        I32(most) = 0xF40;
                                                    } else {
                                                        I32(least) = I32((U32(0x1D98D4)) + 0x18);
                                                        I32(most) = I32((U32(0x1D98D4)) + 0x1C);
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
            } else {
                if (from == 0xB0) {
                    if (I32(0x2AFE8C) < 0x3B0) {
                        I32(most) = 0x3B0;
                    } else {
                        I32(least) = 0x4E0;
                    }
                } else {
                    if (from == 0) {
                        if (I32(0x2AFE8C) < 0x3B0) {
                            I32(most) = 0x3B0;
                        } else {
                            if (I32(0x2AFE8C) < 0x4E0) {
                                I32(least) = I32((U32(0x1D98D4)) + 0x18);
                                I32(most) = I32((U32(0x1D98D4)) + 0x1C);
                            } else {
                                I32(least) = I32((U32(0x1D98D4)) + 0x18);
                            }
                        }
                    }
                }
            }
        }
        break;
    }
    return 0;
}

uint32_t e_camera_area_y(uint32_t least, uint32_t most, uint32_t p2, uint32_t p3)
{
    int32_t from = (int32_t)p2;
    int32_t to = (int32_t)p3;
    switch (I32(0x29F1F4)) {
    case 6:
        if (I32(0x29F1B8) & 4) {
            I32((U32(0x1D98D4)) + 0xC) = 16;
            I32(least) = 16;
            I32(most) = 216;
        }
        break;
    }
    return 0;
}

uint32_t e_camera_update(uint32_t p0)
{
    uint32_t at = LOCALS(0x10);
    int32_t push_y = (int32_t)p0;
    int32_t i = 0;
    int32_t count = 0;
    if (I16(0x82AD0)) {
        e_camera_follow_x();
    }
    count = I32(0x842D7 + (uint32_t)(I32(0x29F1F4)) * 0xD4);
    for (i = 0; i < count; i++) {
        I32(at) = I32((0x842D7 + (uint32_t)(I32(0x29F1F4)) * 0xD4) + 0x4 + (uint32_t)(i) * 0x10);
        I32(at + 0x4) = I32(((0x842D7 + (uint32_t)(I32(0x29F1F4)) * 0xD4) + 0x4 + (uint32_t)(i) * 0x10) + 0x4);
        if ((I32(0x2AFE98) >= I32(at)) && (I32(0x2AFE98) <= I32(at + 0x4))) {
            I32(at + 0x8) = I32(((0x842D7 + (uint32_t)(I32(0x29F1F4)) * 0xD4) + 0x4 + (uint32_t)(i) * 0x10) + 0x8);
            I32(at + 0xC) = I32(((0x842D7 + (uint32_t)(I32(0x29F1F4)) * 0xD4) + 0x4 + (uint32_t)(i) * 0x10) + 0xC);
            e_camera_area_x((at + 0x8), (at + 0xC), I32(at), I32(at + 0x4));
            if (I32(0x29F214) < I32(at + 0x8)) {
                if ((I32(0x29F20C) < I32(at + 0x8)) && (!(I32(0x29F1B8) & 0x8000))) {
                    I32(0x29F214) = (I32(0x29F20C) + 8);
                    if (I32(0x29F214) >= I32(at + 0x8)) {
                        I32((U32(0x1D98D4)) + 0x18) = I32(at + 0x8);
                        I32(0x29F214) = I32(at + 0x8);
                    }
                } else {
                    I32((U32(0x1D98D4)) + 0x18) = I32(at + 0x8);
                    I32(0x29F214) = I32(at + 0x8);
                }
            } else {
                I32((U32(0x1D98D4)) + 0x18) = I32(at + 0x8);
            }
            if ((I32(0x29F214) + 320) > I32(at + 0xC)) {
                if (((I32(0x29F20C) + 320) > I32(at + 0xC)) && (!(I32(0x29F1B8) & 0x8000))) {
                    I32(0x29F214) = (I32(0x29F20C) - 8);
                    if ((I32(at + 0xC) - 320) >= I32(0x29F214)) {
                        I32((U32(0x1D98D4)) + 0x1C) = I32(at + 0xC);
                        I32(0x29F214) = (I32(at + 0xC) - 320);
                    }
                } else {
                    I32((U32(0x1D98D4)) + 0x1C) = I32(at + 0xC);
                    I32(0x29F214) = (I32(at + 0xC) - 320);
                }
            } else {
                I32((U32(0x1D98D4)) + 0x1C) = I32(at + 0xC);
            }
            break;
        }
    }
    if (!(I16(0x82AD4))) {
        if ((I32(0x151BC4) - 320) < I32(0x29F214)) {
            I32(0x29F214) = (I32(0x151BC4) - 320);
        }
        if (I32(0x29F214) < I32(0x151BC0)) {
            I32(0x29F214) = I32(0x151BC0);
        }
    }
    if (I32(0x29F214) < 0) {
        I32(0x29F214) = 0;
    }
    if (I16(0x82AD2)) {
        e_camera_follow_y(push_y);
    }
    count = I32(0x84D9B + (uint32_t)(I32(0x29F1F4)) * 0xD4);
    for (i = 0; i < count; i++) {
        I32(at + 0x8) = I32((0x84D9B + (uint32_t)(I32(0x29F1F4)) * 0xD4) + 0x4 + (uint32_t)(i) * 0x10);
        I32(at + 0xC) = I32(((0x84D9B + (uint32_t)(I32(0x29F1F4)) * 0xD4) + 0x4 + (uint32_t)(i) * 0x10) + 0x4);
        if ((I32(0x2AFE8C) >= I32(at + 0x8)) && (I32(0x2AFE8C) <= I32(at + 0xC))) {
            I32(at) = I32(((0x84D9B + (uint32_t)(I32(0x29F1F4)) * 0xD4) + 0x4 + (uint32_t)(i) * 0x10) + 0x8);
            I32(at + 0x4) = I32(((0x84D9B + (uint32_t)(I32(0x29F1F4)) * 0xD4) + 0x4 + (uint32_t)(i) * 0x10) + 0xC);
            e_camera_area_y(at, (at + 0x4), I32(at + 0x8), I32(at + 0xC));
            if (I32(0x29F204) < I32(at)) {
                if ((I32(0x29F208) < I32(at)) && (!(I32(0x29F1B8) & 0x8000))) {
                    I32(0x29F204) = (I32(0x29F208) + 6);
                    if (I32(0x29F204) >= I32(at)) {
                        I32(0x29F204) = I32(at);
                    }
                } else {
                    I32(0x29F204) = I32(at);
                }
            }
            if ((I32(0x29F204) + 200) > I32(at + 0x4)) {
                if (((I32(0x29F208) + 200) > I32(at + 0x4)) && (!(I32(0x29F1B8) & 0x8000))) {
                    I32(0x29F204) = (I32(0x29F208) - 6);
                    if ((I32(at + 0x4) - 200) >= I32(0x29F204)) {
                        I32(0x29F204) = (I32(at + 0x4) - 200);
                    }
                } else {
                    I32(0x29F204) = (I32(at + 0x4) - 200);
                }
            }
            break;
        }
    }
    if (!(I16(0x82AD6))) {
        if (I32(0x29F204) > I32(0x151BB4)) {
            I32(0x29F204) = I32(0x151BB4);
        }
    }
    if (I32(0x29F204) < 0) {
        I32(0x29F204) = 0;
    }
    FREE(0x10);
    return 0;
}

uint32_t e_boss_text_draw(uint32_t p0, uint32_t column, uint32_t p2)
{
    uint32_t at = LOCALS(0xC0);
    int32_t boss = (int32_t)p0;
    int32_t line = (int32_t)p2;
    line += (boss * 10);
    if ((U8(U32(0x8595F + (uint32_t)(line) * 0x4) + (uint32_t)(column)) != (uint8_t)(32)) && ({ uint32_t t1 = E_strlen(U32(0x8595F + (uint32_t)(line) * 0x4)); (t1 > column); })) {
        U32(at + 0x1D) = (0x28A1C8 + (uint32_t)(((uint8_t)(U8(U32(0x8595F + (uint32_t)(line) * 0x4) + (uint32_t)(column))) - 8)) * 0x58);
        BITS8(at + 0x7F, 7, 0x1, 0);
        I32(at + 0x25) = ((column * 10) + 112);
        I32(at + 0x31) = (((line % 10) * 7) + 72);
        (int32_t)CALL(0x34C48 /* sprite_setup */, I32(0x29F214), I32(0x29F204), at, U32(at + 0x1D), 0x248490);
        CALL(0x34D1A /* sprite_draw */, I32(0x29F214), 0x248490);
    }
    FREE(0xC0);
    return 0;
}

uint32_t e_status_bar(uint32_t p0, uint32_t p1, uint32_t p2, uint32_t p3, uint32_t p4)
{
    int32_t x = (int32_t)p0;
    int32_t y = (int32_t)p1;
    int32_t have = (int32_t)p2;
    int32_t most = (int32_t)p3;
    int32_t off = (int32_t)p4;
    int32_t drawn = 0;
    int32_t left = 0;
    I32(0x2AF894) = (I32(0x29F214) + x);
    I32(0x2AF8A0) = (I32(0x29F204) + y);
    U8(0x2AF8EE) = 0;
    CALL(0x121E9 /* object_set_frame */, 0x2AF86F, (0x29B688 + (uint32_t)((off * 10)) * 0x58));
    (int32_t)CALL(0x34C48 /* sprite_setup */, I32(0x29F214), I32(0x29F204), 0x2AF86F, U32(0x2AF88C), 0x2475B0);
    CALL(0x34D1A /* sprite_draw */, I32(0x29F214), 0x2475B0);
    I32(0x2AF894) += 8;
    for (drawn = 0; (drawn + 3) < most; drawn += 4) {
        if ((have - drawn) >= 4) {
            CALL(0x121E9 /* object_set_frame */, 0x2AF86F, (0x29B840 + (uint32_t)((off * 10)) * 0x58));
        } else {
            if ((have - drawn) > 0) {
                CALL(0x121E9 /* object_set_frame */, 0x2AF86F, ((0x29B688 + (uint32_t)(((have - drawn) + 1)) * 0x58) + (uint32_t)((off * 10)) * 0x58));
            } else {
                CALL(0x121E9 /* object_set_frame */, 0x2AF86F, (0x29B6E0 + (uint32_t)((off * 10)) * 0x58));
            }
        }
        (int32_t)CALL(0x34C48 /* sprite_setup */, I32(0x29F214), I32(0x29F204), 0x2AF86F, U32(0x2AF88C), 0x2475B0);
        CALL(0x34D1A /* sprite_draw */, I32(0x29F214), 0x2475B0);
        I32(0x2AF894) += 8;
    }
    left = (most - drawn);
    if (left > 0) {
        left = (have - drawn);
        if (left >= 2) {
            CALL(0x121E9 /* object_set_frame */, 0x2AF86F, (0x29B9A0 + (uint32_t)((off * 10)) * 0x58));
        } else {
            if (left > 0) {
                CALL(0x121E9 /* object_set_frame */, 0x2AF86F, ((0x29B688 + (uint32_t)((left + 7)) * 0x58) + (uint32_t)((off * 10)) * 0x58));
            } else {
                CALL(0x121E9 /* object_set_frame */, 0x2AF86F, (0x29B8F0 + (uint32_t)((off * 10)) * 0x58));
            }
        }
    } else {
        CALL(0x121E9 /* object_set_frame */, 0x2AF86F, (0x29B898 + (uint32_t)((off * 10)) * 0x58));
    }
    (int32_t)CALL(0x34C48 /* sprite_setup */, I32(0x29F214), I32(0x29F204), 0x2AF86F, U32(0x2AF88C), 0x2475B0);
    CALL(0x34D1A /* sprite_draw */, I32(0x29F214), 0x2475B0);
    return 0;
}

uint32_t e_dialog_text_start(uint32_t p0, uint32_t p1, uint32_t text, uint32_t p3)
{
    int32_t x = (int32_t)p0;
    int32_t y = (int32_t)p1;
    int32_t speaker = (int32_t)p3;
    I32(0x29EF78) = (I32(0x29F214) + x);
    I32(0x29EF70) = (I32(0x29F204) + y);
    U32(0x143960) = text;
    I32(0x29EF6C) = 0;
    I32(0x29EF60) = 0;
    return 0;
}

uint32_t e_dialog_text_line(uint32_t text)
{
    I32(0x29EF6C) = 0;
    I32(0x29EF60)++;
    U32(0x143960 + (uint32_t)(I32(0x29EF60)) * 0x4) = text;
    return 0;
}

uint32_t e_dialog_text(void)
{
    int32_t i = 0;
    int32_t j = 0;
    uint8_t c = 0;
    I32(0x2AFA12) = I32(0x29EF78);
    I32(0x2AFA1E) = I32(0x29EF70);
    U8(0x2AFA6C) = 0;
    for (i = 0; i < I32(0x29EF60); i++) {
        for (j = 0; ; j++) {
            c = U8(U32(0x143960 + (uint32_t)(i) * 0x4) + (uint32_t)(j));
            if (!c) {
                break;
            }
            if ((c >= (uint8_t)(33)) && (c <= (uint8_t)(122))) {
                CALL(0x121E9 /* object_set_frame */, 0x2AF9ED, (0x293E18 + (uint32_t)((c - 32)) * 0x58));
                (int32_t)CALL(0x1BC11 /* sprite_list_3 */, I32(0x29F214), I32(0x29F204), 0x2AF9ED, U32(0x2AFA0A));
            }
            I32(0x2AFA12) += 8;
        }
        I32(0x2AFA12) = I32(0x29EF78);
        I32(0x2AFA1E) += 16;
    }
    for (j = 0; ; j++) {
        c = U8(U32(0x143960 + (uint32_t)(I32(0x29EF60)) * 0x4) + (uint32_t)(j));
        if ((!c) || (j >= I32(0x29EF6C))) {
            break;
        }
        if ((c >= (uint8_t)(33)) && (c <= (uint8_t)(122))) {
            CALL(0x121E9 /* object_set_frame */, 0x2AF9ED, (0x293E18 + (uint32_t)((c - 32)) * 0x58));
            (int32_t)CALL(0x1BC11 /* sprite_list_3 */, I32(0x29F214), I32(0x29F204), 0x2AF9ED, U32(0x2AFA0A));
        }
        I32(0x2AFA12) += 8;
    }
    I32(0x29EF64) = (I32(0x2AFA1E) + 16);
    e_dialog_speaker_draw();
    if (!c) {
        return (uint32_t)((int16_t)(1));
    }
    if ((uint8_t)(U8(0x9291C) & 0x20)) {
        I32(0x29EF6C) += 4;
    } else {
        if (!(I32(0x29F248) % I32(0x86A8F))) {
            I32(0x29EF6C)++;
        }
    }
    return (uint32_t)((int16_t)(0));
    return 0;
}

uint32_t e_dialog_speaker_draw(void)
{
    if (I32(0x29EF74) == 0x80) {
        return 0;
    }
    e_anim_run(0x85B5F + (uint32_t)(I32(0x29EF74)) * 0x288, 0x2AF7B0);
    switch (U16(0x2AF792)) {
    case 0x7FFF:
        BITS16(0x2AF7CB, 15, 0x1, 1);
        CALL(0x121E9 /* object_set_frame */, 0x2AF7B0, U32(0x29F1B0));
        I32(0x29EF7C) |= (int16_t)((I16(0x2AF798) & 0x3FFF) | 0x4000);
        break;
    case 0x7FFE:
        BITS16(0x2AF7CB, 15, 0x1, 1);
        CALL(0x121E9 /* object_set_frame */, 0x2AF7B0, (0x28A1C8 + (uint32_t)((I32(U32(0x29F1B0)) + I16(0x2AF796))) * 0x58));
        I32(0x29EF7C) |= (int16_t)((I16(0x2AF798) & 0x3FFF) | 0x4000);
        break;
    case 0x7FFD:
        I32(0x29EF7C) |= (int16_t)((I16(0x2AF796) & 0x3FFF) | 0x4000);
        break;
    case 0x7FFC:
        BITS16(0x2AF7CB, 15, 0x1, 0);
        break;
    }
    if ((int32_t)(U16(0x2AF7CB) >> 15 & 0x1)) {
        (int32_t)CALL(0x1BC11 /* sprite_list_3 */, I32(0x29F214), I32(0x29F204), 0x2AF7B0, U32(0x2AF7CD));
    }
    return 0;
}

uint32_t e_dialog_wait(void)
{
    uint32_t at = LOCALS(0xC0);
    I32(at + 0x25) = I32(0x29EF68);
    I32(at + 0x31) = I32(0x29EF64);
    U8(at + 0x7F) = 0;
    CALL(0x121E9 /* object_set_frame */, at, 0x293E18);
    if (!(I32(0x29F248) & 8)) {
        (int32_t)CALL(0x1BC11 /* sprite_list_3 */, I32(0x29F214), I32(0x29F204), at, U32(at + 0x1D));
    }
    { uint32_t r = (uint32_t)((int16_t)(((uint8_t)(U8(0x9291C) & 0x20) != 0))); FREE(0xC0); return r; }
    FREE(0xC0);
    return 0;
}

uint32_t e_dialog_box_start(uint32_t p0, uint32_t p1, uint32_t p2, uint32_t p3, uint32_t p4)
{
    int32_t left = (int32_t)p0;
    int32_t top = (int32_t)p1;
    int32_t right = (int32_t)p2;
    int32_t bottom = (int32_t)p3;
    uint16_t block = (uint16_t)p4;
    U16(0x2AF788) = block;
    I32(0x29EF54) = (I32(0x29F1A8) + left);
    I32(0x29EF50) = (I32(0x29F1A4) + top);
    I32(0x29EF48) = (I32(0x29F1A8) + (((right - left) / 2) + left));
    I32(0x29EF4C) = (I32(0x29F1A4) + (top + ((bottom - top) / 2)));
    I32(0x29EF58) = 0;
    I32(0x29EF5C) = 0;
    return 0;
}

uint32_t e_dialog_box_open(void)
{
    int16_t wide = 0;
    int32_t i = 0;
    int32_t j = 0;
    int16_t high = 0;
    wide = 0;
    high = 0;
    if (I32(0x29EF48) > I32(0x29EF54)) {
        I32(0x29EF48) -= 8;
        I32(0x29EF58) += 2;
    } else {
        wide = 1;
    }
    if (I32(0x29EF4C) > I32(0x29EF50)) {
        I32(0x29EF4C) -= 8;
        I32(0x29EF5C) += 2;
    } else {
        high = 1;
    }
    for (i = 0; i < I32(0x29EF5C); i++) {
        for (j = 0; j < I32(0x29EF58); j++) {
            e_dialog_box_set((I32(0x29EF48) + (j * 8)), (I32(0x29EF4C) + (i * 8)));
        }
    }
    return (uint32_t)((int16_t)((wide & high)));
    return 0;
}

uint32_t e_dialog_box_close(void)
{
    int32_t closed = 0;
    int32_t i = 0;
    int32_t j = 0;
    closed = 0;
    if (I32(0x29EF5C) > 0) {
        for (i = 0; i < I32(0x29EF58); i++) {
            e_dialog_box_clear((I32(0x29EF48) + (i * 8)), I32(0x29EF4C));
            e_dialog_box_clear((I32(0x29EF48) + (i * 8)), (I32(0x29EF4C) + ((I32(0x29EF5C) - 1) * 8)));
        }
        for (j = 0; j < I32(0x29EF5C); j++) {
            e_dialog_box_clear(I32(0x29EF48), (I32(0x29EF4C) + (j * 8)));
            e_dialog_box_clear((I32(0x29EF48) + ((I32(0x29EF58) - 1) * 8)), (I32(0x29EF4C) + (j * 8)));
        }
        I32(0x29EF48) += 8;
        I32(0x29EF58) -= 2;
        if (I32(0x29EF5C) >= I32(0x29EF58)) {
            I32(0x29EF4C) += 8;
            I32(0x29EF5C) -= 2;
        }
    } else {
        closed = 1;
    }
    return (uint32_t)((int16_t)(closed));
    return 0;
}

uint32_t e_dialog_box_set(uint32_t p0, uint32_t p1)
{
    int32_t x = (int32_t)p0;
    int32_t y = (int32_t)p1;
    uint16_t block = 0;
    block = ({ uint16_t t1 = (uint16_t)CALL(0x3636E /* map_get_block */, x, y, 2); (t1 - U16(0x2AF788)); });
    if ((!(x & 8)) && (!(y & 8))) {
        block |= 1;
    } else {
        if ((x & 8) && (!(y & 8))) {
            block |= 2;
        } else {
            if ((!(x & 8)) && (y & 8)) {
                block |= 4;
            } else {
                if ((x & 8) && (y & 8)) {
                    block |= 8;
                }
            }
        }
    }
    CALL(0x36312 /* map_set_block */, x, y, 2, (uint32_t)((uint16_t)((block + U16(0x2AF788)))));
    return 0;
}

uint32_t e_dialog_box_clear(uint32_t p0, uint32_t p1)
{
    int32_t x = (int32_t)p0;
    int32_t y = (int32_t)p1;
    uint16_t block = 0;
    block = ({ uint16_t t1 = (uint16_t)CALL(0x3636E /* map_get_block */, x, y, 2); (t1 - U16(0x2AF788)); });
    if ((!(x & 8)) && (!(y & 8))) {
        block &= 14;
    } else {
        if ((x & 8) && (!(y & 8))) {
            block &= 13;
        } else {
            if ((!(x & 8)) && (y & 8)) {
                block &= 11;
            } else {
                if ((x & 8) && (y & 8)) {
                    block &= 7;
                }
            }
        }
    }
    CALL(0x36312 /* map_set_block */, x, y, 2, (uint32_t)((uint16_t)((block + U16(0x2AF788)))));
    return 0;
}

uint32_t e_anim_run(uint32_t script, uint32_t obj)
{
    uint32_t step = 0;
    int32_t n = 0;
    uint32_t set = 0;
    for (; ; ) {
        n = I32(obj + 0xB1);
        step = (script + (uint32_t)(n) * 0x12);
        if (I32(step + 0x4) & 0x8000) {
            I32(obj + 0xB1) = (n + 1);
        } else {
            U32(0x29F1B0) = U32(step);
            U16(0x2AF78E) = U16(step + 0x4);
            U16(0x2AF792) = U16(step + 0x6);
            I16(0x2AF796) = I16(step + 0x8);
            I16(0x2AF798) = I16(step + 0x8 + 0x2);
            I16(0x2AF79A) = I16(step + 0x8 + 0x4);
            I16(0x2AF79C) = I16(step + 0x8 + 0x6);
            I16(0x2AF79E) = I16(step + 0x8 + 0x8);
            switch (U16(0x2AF78E)) {
            case 1:
                CALL(0x15DD1 /* anim_goto */, script, obj, (uint32_t)((uint16_t)(I16(0x2AF796))));
                break;
            case 0x7FFF:
                CALL(0x121E9 /* object_set_frame */, (obj + (uint32_t)(I16(0x2AF796)) * 0xBF), U32(0x29F1B0));
                I32(obj + 0xB1)++;
                return 0;
            case 0x7FFE:
                set = U32(0x29F1B0);
                CALL(0x121E9 /* object_set_frame */, (obj + (uint32_t)(I16(0x2AF796)) * 0xBF), (0x28A1C8 + (uint32_t)((I32(set) + I16(0x2AF798))) * 0x58));
                I32(obj + 0xB1)++;
                return 0;
            case 8:
                I16((obj + (uint32_t)(I16(0x2AF796)) * 0xBF) + 0x7B) = I16(0x2AF798);
            case 5:
                I32(obj + 0xB1)++;
                return 0;
            case 2:
                CALL(0x15D92 /* anim_call */, script, obj, (uint32_t)((uint16_t)(I16(0x2AF796))));
                break;
            case 6:
                e_anim_return(obj);
                break;
            case 9:
                if (!(U8(obj + 0xB9))) {
                    U8(obj + 0xB9) = 1;
                    U8(obj + 0xBA) = I16(0x2AF796);
                } else {
                    if (U8(obj + 0xBA)--) {
                        return 0;
                    }
                    U8(obj + 0xB9) = 0;
                    I32(obj + 0xB1)++;
                }
                break;
            case 16:
                I32(obj + 0xBB) = I16(0x2AF796);
                I32(obj + 0xB1)++;
                break;
            case 17:
                if (--I32(obj + 0xBB)) {
                    CALL(0x15DD1 /* anim_goto */, script, obj, (uint32_t)((uint16_t)(I16(0x2AF796))));
                } else {
                    I32(obj + 0xB1)++;
                }
                break;
            default:
                return 0;
            }
        }
    }
    return 0;
}

uint32_t e_anim_return(uint32_t obj)
{
    U8(obj + 0xB9) = 0;
    U8(obj + 0xBA) = 0;
    I32(obj + 0xB1) = (I32(obj + 0xB5) + 1);
    return 0;
}

uint32_t e_palette_set_colors(uint32_t p0, uint32_t p1, uint32_t p2, uint32_t p3)
{
    int32_t set = (int32_t)p0;
    uint16_t from = (uint16_t)p1;
    uint16_t to = (uint16_t)p2;
    uint16_t count = (uint16_t)p3;
    uint16_t i = 0;
    uint8_t r_ = 0;
    uint8_t g = 0;
    uint8_t b = 0;
    if (I16(0x2AF7A4) && (!(I16(0x2AF7A2)))) {
        for (i = 0; i < count; i++) {
            r_ = U8(0x245110 + (uint32_t)(set) * 0x30 + (uint32_t)((i + from)) * 0x3);
            g = U8((0x245110 + (uint32_t)(set) * 0x30 + (uint32_t)((i + from)) * 0x3) + 0x1);
            b = U8((0x245110 + (uint32_t)(set) * 0x30 + (uint32_t)((i + from)) * 0x3) + 0x2);
            U8(0x1D80E8 + (uint32_t)((((to * 3) + (i * 3)) + 0))) = r_;
            U8(0x1D80E8 + (uint32_t)((((to * 3) + (i * 3)) + 1))) = g;
            U8(0x1D80E8 + (uint32_t)((((to * 3) + (i * 3)) + 2))) = b;
        }
    }
    return 0;
}

uint32_t e_stage_colours(void)
{
    int32_t n = 0;
    int32_t set3 = 0;
    (int32_t)e_palette_zones();
    switch (I32(0x29F1F4)) {
    case 3:
        I32(0x8FE4F)++;
        if (I32(0x2AFE8C) < 0x1F60) {
            CALL(0x12BB4 /* palette_set_band */, 34, 2, 3);
            ({ uint32_t t1 = (set3 = 3); uint32_t t2 = 6; uint32_t t3 = 38; CALL(0x12BB4 /* palette_set_band */, t3, t2, t1); });
        } else {
            switch ((I32(0x8FE4F) >> 2) & 3) {
            case 0:
                CALL(0x12BB4 /* palette_set_band */, 56, 2, 3);
                ({ uint32_t t4 = (set3 = 3); uint32_t t5 = 6; uint32_t t6 = 60; CALL(0x12BB4 /* palette_set_band */, t6, t5, t4); });
                break;
            case 1:
                CALL(0x12BB4 /* palette_set_band */, 57, 2, 3);
                ({ uint32_t t7 = (set3 = 3); uint32_t t8 = 6; uint32_t t9 = 61; CALL(0x12BB4 /* palette_set_band */, t9, t8, t7); });
                break;
            case 2:
                CALL(0x12BB4 /* palette_set_band */, 58, 2, 3);
                ({ uint32_t t10 = (set3 = 3); uint32_t t11 = 6; uint32_t t12 = 62; CALL(0x12BB4 /* palette_set_band */, t12, t11, t10); });
                break;
            case 3:
                CALL(0x12BB4 /* palette_set_band */, 59, 2, 3);
                ({ uint32_t t13 = (set3 = 3); uint32_t t14 = 6; uint32_t t15 = 63; CALL(0x12BB4 /* palette_set_band */, t15, t14, t13); });
                break;
            }
        }
        break;
    case 4:
        I32(0x8FE53)++;
        if (((I32(0x2AFE8C) < 0x860) || ((I32(0x2AFE8C) >= 0x1080) && (I32(0x2AFE8C) < 0x1590))) || (I32(0x2AFE8C) >= 0x1D70)) {
            if ((I32(0x29F1C8) & 4) && (I32(0x2AFE8C) < 0x1D70)) {
                I32(0x8FE53) %= 24;
                n = (I32(0x8FE53) / 6);
                if (n == 0) {
                    CALL(0x12BB4 /* palette_set_band */, 49, 5, 3);
                } else {
                    if (n == 1) {
                        CALL(0x12BB4 /* palette_set_band */, 55, 5, 3);
                    } else {
                        if (n == 2) {
                            CALL(0x12BB4 /* palette_set_band */, 32, 5, 3);
                        } else {
                            CALL(0x12BB4 /* palette_set_band */, 39, 5, 3);
                        }
                    }
                }
            } else {
                I32(0x8FE53) %= 18;
                n = (I32(0x8FE53) / 6);
                if (n == 0) {
                    CALL(0x12BB4 /* palette_set_band */, 40, 5, 3);
                } else {
                    if (n == 1) {
                        CALL(0x12BB4 /* palette_set_band */, 41, 5, 3);
                    } else {
                        CALL(0x12BB4 /* palette_set_band */, 42, 5, 3);
                    }
                }
            }
        } else {
            if (!(I32(0x29F1C8) & 4)) {
                I32(0x8FE53) %= 72;
                n = (I32(0x8FE53) / 6);
                if (n < 4) {
                    CALL(0x12BB4 /* palette_set_band */, (n + 44), 5, 3);
                } else {
                    CALL(0x12BB4 /* palette_set_band */, (n + 52), 5, 3);
                }
            } else {
                CALL(0x12BB4 /* palette_set_band */, 53, 5, 3);
            }
        }
        break;
    case 5:
        if (((I32(0x2AFE8C) > 0x1600) && (!(I32(0x82AEA)))) && (!((int32_t)CALL0(0x72981 /* rand */) & 31))) {
            I32(0x82AEA) = 32;
        }
        I32(0x8FE57)++;
        I32(0x8FE57) &= 15;
        n = (I32(0x8FE57) >> 1);
        I32(0x8FE5B)++;
        if (n < 2) {
            CALL(0x12BB4 /* palette_set_band */, 33, 1, 3);
        } else {
            if (n < 3) {
                CALL(0x12BB4 /* palette_set_band */, 56, 1, 3);
            } else {
                if (n < 4) {
                    CALL(0x12BB4 /* palette_set_band */, 57, 1, 3);
                } else {
                    if (n < 6) {
                        CALL(0x12BB4 /* palette_set_band */, 58, 1, 3);
                    } else {
                        if (n < 7) {
                            CALL(0x12BB4 /* palette_set_band */, 57, 1, 3);
                        } else {
                            CALL(0x12BB4 /* palette_set_band */, 56, 1, 3);
                        }
                    }
                }
            }
        }
        if (I32(0x2AFE8C) < 0x480) {
            I32(0x8FE5B) &= 3;
            n = I32(0x8FE5B);
            if (n < 1) {
                CALL(0x12BB4 /* palette_set_band */, 37, 5, 3);
                ({ uint32_t t16 = (set3 = 3); uint32_t t17 = 2; uint32_t t18 = 34; CALL(0x12BB4 /* palette_set_band */, t18, t17, t16); });
            } else {
                if (n < 2) {
                    CALL(0x12BB4 /* palette_set_band */, 40, 5, 3);
                    ({ uint32_t t19 = (set3 = 3); uint32_t t20 = 2; uint32_t t21 = 43; CALL(0x12BB4 /* palette_set_band */, t21, t20, t19); });
                } else {
                    if (n < 3) {
                        CALL(0x12BB4 /* palette_set_band */, 41, 5, 3);
                        ({ uint32_t t22 = (set3 = 3); uint32_t t23 = 2; uint32_t t24 = 44; CALL(0x12BB4 /* palette_set_band */, t24, t23, t22); });
                    } else {
                        CALL(0x12BB4 /* palette_set_band */, 42, 5, 3);
                        ({ uint32_t t25 = (set3 = 3); uint32_t t26 = 2; uint32_t t27 = 45; CALL(0x12BB4 /* palette_set_band */, t27, t26, t25); });
                    }
                }
            }
        }
        break;
    case 7:
        I32(0x8FE5F)++;
        if (I32(0x8FE5F) > 5) {
            I32(0x8FE5F) = 0;
        }
        n = (I32(0x8FE5F) >> 1);
        if (I32(0x2AFE8C) < 0x1200) {
            if (!(I32(0x29F1C8) & 0x20)) {
                if (n == 0) {
                    CALL(0x12BB4 /* palette_set_band */, 34, 2, 3);
                } else {
                    if (n == 1) {
                        CALL(0x12BB4 /* palette_set_band */, 40, 2, 3);
                    } else {
                        CALL(0x12BB4 /* palette_set_band */, 41, 2, 3);
                    }
                }
            }
        } else {
            if (I32(0x2AFE8C) < 0x1CC0) {
                if (!(I32(0x29F1C8) & 0x20)) {
                    if (n == 0) {
                        CALL(0x12BB4 /* palette_set_band */, 42, 2, 3);
                    } else {
                        if (n == 1) {
                            CALL(0x12BB4 /* palette_set_band */, 43, 2, 3);
                        } else {
                            CALL(0x12BB4 /* palette_set_band */, 44, 2, 3);
                        }
                    }
                }
            }
        }
        if (!(I32(0x29F1C8) & 0x20)) {
            if (((I32(0x2AFE8C) >= 0x4E0) && (I32(0x2AFE8C) < 0xA00)) || ((I32(0x2AFE8C) >= 0x1880) && (I32(0x2AFE8C) < 0x1B40))) {
                if (I32(0x29F1B8) & 0x10) {
                    if ((I32(0x29F1C0) < 15) & (!(I32(0x29F248) & 1))) {
                        I32(0x29F1C0)++;
                    }
                } else {
                    if ((I32(0x29F1C0) > 6) & (!(I32(0x29F248) & 3))) {
                        I32(0x29F1C0)--;
                    }
                }
            } else {
                if (((I32(0x2AFE8C) < 0x1C40) && (I32(0x29F1C0) < 15)) && (!(I32(0x29F248) & 3))) {
                    I32(0x29F1C0)++;
                }
            }
        } else {
            if (((I32(0x2AFE8C) >= 0x200) && (I32(0x2AFE8C) < 0xA00)) || ((I32(0x2AFE8C) >= 0xEE0) && (I32(0x2AFE8C) < 0x1B40))) {
                if (I32(0x29F1B8) & 0x10) {
                    if ((I32(0x29F1C0) < 15) & (!(I32(0x29F248) & 1))) {
                        I32(0x29F1C0)++;
                    }
                } else {
                    if ((I32(0x29F1C0) > 6) & (!(I32(0x29F248) & 3))) {
                        I32(0x29F1C0)--;
                    } else {
                        if (((I32(0x29F248) & 0x80) && (I32(0x29F1C0) > 0)) && (!(I32(0x29F248) & 3))) {
                            I32(0x29F1C0)--;
                        } else {
                            if (((!(I32(0x29F248) & 0x80)) && (I32(0x29F1C0) < 6)) && (!(I32(0x29F248) & 3))) {
                                I32(0x29F1C0)++;
                            }
                        }
                    }
                }
            } else {
                if (((I32(0x2AFE8C) < 0x1C40) && (I32(0x29F1C0) < 15)) && (!(I32(0x29F248) & 3))) {
                    I32(0x29F1C0)++;
                }
            }
        }
        I32(0x29F1B8) &= 0xFFEF;
        break;
    case 8:
        switch ((I32(0x29F248) >> 2) & 3) {
        case 0:
            CALL(0x12BB4 /* palette_set_band */, 56, 1, 3);
            break;
        case 1:
            CALL(0x12BB4 /* palette_set_band */, 57, 1, 3);
            break;
        case 2:
            CALL(0x12BB4 /* palette_set_band */, 58, 1, 3);
            break;
        case 3:
            CALL(0x12BB4 /* palette_set_band */, 59, 1, 3);
            break;
        }
        break;
    case 9:
        n = ((I32(0x29F248) >> 2) & 3);
        if (I32(0x2AFE8C) < 0x7D0) {
            switch (n) {
            case 0:
                CALL(0x12BB4 /* palette_set_band */, 39, 7, 3);
                break;
            case 1:
                CALL(0x12BB4 /* palette_set_band */, 40, 7, 3);
                break;
            case 2:
                CALL(0x12BB4 /* palette_set_band */, 41, 7, 3);
                break;
            case 3:
                CALL(0x12BB4 /* palette_set_band */, 40, 7, 3);
                break;
            }
        } else {
            switch (n) {
            case 0:
                CALL(0x12BB4 /* palette_set_band */, 42, 7, 3);
                break;
            case 1:
                CALL(0x12BB4 /* palette_set_band */, 43, 7, 3);
                break;
            case 2:
                CALL(0x12BB4 /* palette_set_band */, 44, 7, 3);
                break;
            case 3:
                CALL(0x12BB4 /* palette_set_band */, 43, 7, 3);
                break;
            }
        }
        break;
    case 10:
        switch ((I32(0x29F248) >> 1) % 3) {
        case 0:
            CALL(0x12BB4 /* palette_set_band */, 34, 2, 3);
            break;
        case 1:
            CALL(0x12BB4 /* palette_set_band */, 40, 2, 3);
            break;
        case 2:
            CALL(0x12BB4 /* palette_set_band */, 41, 2, 3);
            break;
        }
        break;
    case 11:
        if (I32(0x2AFE8C) > 0x750) {
            switch ((I32(0x29F248) >> 1) % 3) {
            case 0:
                CALL(0x12BB4 /* palette_set_band */, 37, 5, 3);
                break;
            case 1:
                CALL(0x12BB4 /* palette_set_band */, 40, 5, 3);
                break;
            case 2:
                CALL(0x12BB4 /* palette_set_band */, 41, 5, 3);
                break;
            }
        }
        if (I32(0x2AFE8C) > 0xC80) {
            switch ((I32(0x29F248) >> 1) & 3) {
            case 0:
                CALL(0x12BB4 /* palette_set_band */, 38, 6, 3);
                break;
            case 1:
                CALL(0x12BB4 /* palette_set_band */, 42, 6, 3);
                break;
            case 2:
                CALL(0x12BB4 /* palette_set_band */, 43, 6, 3);
                break;
            case 3:
                CALL(0x12BB4 /* palette_set_band */, 44, 6, 3);
                break;
            }
        }
        break;
    }
    return 0;
}

uint32_t e_octopus_pose(uint32_t p0, uint32_t p1, uint32_t p2)
{
    uint32_t at = LOCALS(0x480);
    int32_t x = (int32_t)p0;
    int32_t y = (int32_t)p1;
    int32_t time = (int32_t)p2;
    int16_t more = 0;
    more = 1;
    I32(at + 0x25) = (x + 160);
    I32(at + 0x31) = (y + 100);
    U8(at + 0x7F) = 0x80;
    CALL(0x121E9 /* object_set_frame */, at, (0x28A1C8 + (uint32_t)((I32(0x29F144) + 1)) * 0x58));
    I32((at + 0x240) + 0x25) = (x + 160);
    I32((at + 0x240) + 0x31) = (y + 100);
    U8((at + 0x240) + 0x7F) = 0x80;
    CALL(0x121E9 /* object_set_frame */, (at + 0x240), (0x28A1C8 + (uint32_t)(I32(0x29F144)) * 0x58));
    switch (time >> 1) {
    case 0:
        CALL(0x5F006 /* object_attach */, (at + 0x300), (at + 0x240), (0x28A1C8 + (uint32_t)((I32(0x29F144) + 19)) * 0x58), (uint32_t)(int32_t)((int16_t)(1)));
        CALL(0x5F006 /* object_attach */, (at + 0xC0), (at + 0x240), (0x28A1C8 + (uint32_t)((I32(0x29F144) + 19)) * 0x58), (uint32_t)(int32_t)((int16_t)(2)));
        CALL(0x5F006 /* object_attach */, (at + 0x3C0), (at + 0x240), (0x28A1C8 + (uint32_t)((I32(0x29F144) + 61)) * 0x58), (uint32_t)(int32_t)((int16_t)(3)));
        CALL(0x5F006 /* object_attach */, (at + 0x180), (at + 0x240), (0x28A1C8 + (uint32_t)((I32(0x29F144) + 61)) * 0x58), (uint32_t)(int32_t)((int16_t)(4)));
        break;
    case 1:
        ;
    case 2:
        ;
    case 3:
        CALL(0x5F006 /* object_attach */, (at + 0x300), (at + 0x240), (0x28A1C8 + (uint32_t)(((I32(0x29F144) + 26) + ((time - 2) >> 1))) * 0x58), (uint32_t)(int32_t)((int16_t)(1)));
        CALL(0x5F006 /* object_attach */, (at + 0xC0), (at + 0x240), (0x28A1C8 + (uint32_t)(((I32(0x29F144) + 26) + ((time - 2) >> 1))) * 0x58), (uint32_t)(int32_t)((int16_t)(2)));
        CALL(0x5F006 /* object_attach */, (at + 0x3C0), (at + 0x240), (0x28A1C8 + (uint32_t)(((I32(0x29F144) + 68) + ((time - 2) >> 1))) * 0x58), (uint32_t)(int32_t)((int16_t)(3)));
        CALL(0x5F006 /* object_attach */, (at + 0x180), (at + 0x240), (0x28A1C8 + (uint32_t)(((I32(0x29F144) + 68) + ((time - 2) >> 1))) * 0x58), (uint32_t)(int32_t)((int16_t)(4)));
    case 4:
        ;
    case 5:
        ;
    case 6:
        ;
    case 7:
        ;
    case 8:
        ;
    case 9:
        ;
    case 10:
        ;
    case 11:
        ;
    case 12:
        ;
    case 13:
        ;
    case 14:
        ;
    case 15:
        CALL(0x5F006 /* object_attach */, (at + 0x300), (at + 0x240), (0x28A1C8 + (uint32_t)(((I32(0x29F144) + 29) + ((time - 8) >> 1))) * 0x58), (uint32_t)(int32_t)((int16_t)(1)));
        CALL(0x5F006 /* object_attach */, (at + 0xC0), (at + 0x240), (0x28A1C8 + (uint32_t)(((I32(0x29F144) + 29) + ((time - 8) >> 1))) * 0x58), (uint32_t)(int32_t)((int16_t)(2)));
        CALL(0x5F006 /* object_attach */, (at + 0x3C0), (at + 0x240), (0x28A1C8 + (uint32_t)(((I32(0x29F144) + 71) + ((time - 8) >> 1))) * 0x58), (uint32_t)(int32_t)((int16_t)(3)));
        CALL(0x5F006 /* object_attach */, (at + 0x180), (at + 0x240), (0x28A1C8 + (uint32_t)(((I32(0x29F144) + 71) + ((time - 8) >> 1))) * 0x58), (uint32_t)(int32_t)((int16_t)(4)));
        break;
    default:
        more = 0;
        CALL(0x5F006 /* object_attach */, (at + 0x300), (at + 0x240), (0x28A1C8 + (uint32_t)((I32(0x29F144) + 19)) * 0x58), (uint32_t)(int32_t)((int16_t)(1)));
        CALL(0x5F006 /* object_attach */, (at + 0xC0), (at + 0x240), (0x28A1C8 + (uint32_t)((I32(0x29F144) + 19)) * 0x58), (uint32_t)(int32_t)((int16_t)(2)));
        CALL(0x5F006 /* object_attach */, (at + 0x3C0), (at + 0x240), (0x28A1C8 + (uint32_t)((I32(0x29F144) + 61)) * 0x58), (uint32_t)(int32_t)((int16_t)(3)));
        CALL(0x5F006 /* object_attach */, (at + 0x180), (at + 0x240), (0x28A1C8 + (uint32_t)((I32(0x29F144) + 61)) * 0x58), (uint32_t)(int32_t)((int16_t)(4)));
        break;
    }
    (int32_t)CALL(0x34C48 /* sprite_setup */, x, y, at, U32(at + 0x1D), 0x2475B0);
    CALL(0x34D1A /* sprite_draw */, x, 0x2475B0);
    (int32_t)CALL(0x34C48 /* sprite_setup */, x, y, (at + 0xC0), U32((at + 0xC0) + 0x1D), 0x2475B0);
    CALL(0x34D1A /* sprite_draw */, x, 0x2475B0);
    (int32_t)CALL(0x34C48 /* sprite_setup */, x, y, (at + 0x180), U32((at + 0x180) + 0x1D), 0x2475B0);
    CALL(0x34D1A /* sprite_draw */, x, 0x2475B0);
    (int32_t)CALL(0x34C48 /* sprite_setup */, x, y, (at + 0x240), U32((at + 0x240) + 0x1D), 0x2475B0);
    CALL(0x34D1A /* sprite_draw */, x, 0x2475B0);
    (int32_t)CALL(0x34C48 /* sprite_setup */, x, y, (at + 0x300), U32((at + 0x300) + 0x1D), 0x2475B0);
    CALL(0x34D1A /* sprite_draw */, x, 0x2475B0);
    (int32_t)CALL(0x34C48 /* sprite_setup */, x, y, (at + 0x3C0), U32((at + 0x3C0) + 0x1D), 0x2475B0);
    CALL(0x34D1A /* sprite_draw */, x, 0x2475B0);
    { uint32_t r = (uint32_t)more; FREE(0x480); return r; }
    FREE(0x480);
    return 0;
}

uint32_t e_penguin_pose(uint32_t p0, uint32_t p1, uint32_t p2)
{
    uint32_t at = LOCALS(0xC0);
    int32_t x = (int32_t)p0;
    int32_t y = (int32_t)p1;
    int32_t time = (int32_t)p2;
    int16_t more = 0;
    more = 1;
    I32(at + 0x25) = (x + 170);
    I32(at + 0x31) = (y + 100);
    U8(at + 0x7F) = 0x80;
    switch (time >> 3) {
    case 0:
        CALL(0x121E9 /* object_set_frame */, at, (0x28A1C8 + (uint32_t)(I32(0x29F0F4)) * 0x58));
        break;
    case 1:
        CALL(0x121E9 /* object_set_frame */, at, (0x28A1C8 + (uint32_t)((I32(0x29F0F4) + 1)) * 0x58));
        break;
    case 2:
        CALL(0x121E9 /* object_set_frame */, at, (0x28A1C8 + (uint32_t)((I32(0x29F0F4) + 2)) * 0x58));
        break;
    case 3:
        CALL(0x121E9 /* object_set_frame */, at, (0x28A1C8 + (uint32_t)((I32(0x29F0F4) + 10)) * 0x58));
        break;
    case 4:
        CALL(0x121E9 /* object_set_frame */, at, (0x28A1C8 + (uint32_t)((I32(0x29F0F4) + 16)) * 0x58));
        more = 0;
        break;
    }
    (int32_t)CALL(0x34C48 /* sprite_setup */, x, y, at, U32(at + 0x1D), 0x2475B0);
    CALL(0x34D1A /* sprite_draw */, x, 0x2475B0);
    { uint32_t r = (uint32_t)more; FREE(0xC0); return r; }
    FREE(0xC0);
    return 0;
}

uint32_t e_armadillo_pose(uint32_t p0, uint32_t p1, uint32_t p2)
{
    uint32_t at = LOCALS(0xC0);
    int32_t x = (int32_t)p0;
    int32_t y = (int32_t)p1;
    int32_t time = (int32_t)p2;
    int16_t more = 0;
    more = 1;
    I32(at + 0x25) = (x + 160);
    I32(at + 0x31) = (y + 100);
    U8(at + 0x7F) = 0x80;
    switch (time >> 3) {
    case 0:
        CALL(0x121E9 /* object_set_frame */, at, (0x28A1C8 + (uint32_t)(I32(0x29F0F8)) * 0x58));
        break;
    case 1:
        CALL(0x121E9 /* object_set_frame */, at, (0x28A1C8 + (uint32_t)((I32(0x29F0F8) + 2)) * 0x58));
        break;
    case 2:
        CALL(0x121E9 /* object_set_frame */, at, (0x28A1C8 + (uint32_t)((I32(0x29F0F8) + 3)) * 0x58));
        break;
    case 3:
        more = 0;
        CALL(0x121E9 /* object_set_frame */, at, (0x28A1C8 + (uint32_t)((I32(0x29F0F8) + 4)) * 0x58));
        break;
    }
    (int32_t)CALL(0x34C48 /* sprite_setup */, x, y, at, U32(at + 0x1D), 0x2475B0);
    CALL(0x34D1A /* sprite_draw */, x, 0x2475B0);
    { uint32_t r = (uint32_t)more; FREE(0xC0); return r; }
    FREE(0xC0);
    return 0;
}

uint32_t e_mammoth_pose(uint32_t p0, uint32_t p1, uint32_t p2)
{
    uint32_t at = LOCALS(0x180);
    int32_t x = (int32_t)p0;
    int32_t y = (int32_t)p1;
    int32_t time = (int32_t)p2;
    int16_t more = 0;
    more = 1;
    I32(at + 0x25) = (x + 160);
    I32(at + 0x31) = (y + 100);
    U8(at + 0x7F) = 0x80;
    switch (time >> 2) {
    case 0:
        ;
    case 1:
        ;
    case 2:
        U32(at + 0x1D) = (0x28A1C8 + (uint32_t)((I32(0x29F0D4) + 6)) * 0x58);
        U32((at + 0xC0) + 0x1D) = (0x28A1C8 + (uint32_t)((I32(0x29F0D4) + 15)) * 0x58);
        break;
    case 3:
        ;
    case 4:
        U32(at + 0x1D) = (0x28A1C8 + (uint32_t)((I32(0x29F0D4) + 6)) * 0x58);
        U32((at + 0xC0) + 0x1D) = (0x28A1C8 + (uint32_t)((I32(0x29F0D4) + 19)) * 0x58);
        break;
    case 5:
        U32(at + 0x1D) = (0x28A1C8 + (uint32_t)((I32(0x29F0D4) + 6)) * 0x58);
        U32((at + 0xC0) + 0x1D) = (0x28A1C8 + (uint32_t)((I32(0x29F0D4) + 21)) * 0x58);
        break;
    case 6:
        U32(at + 0x1D) = (0x28A1C8 + (uint32_t)((I32(0x29F0D4) + 12)) * 0x58);
        U32((at + 0xC0) + 0x1D) = (0x28A1C8 + (uint32_t)((I32(0x29F0D4) + 16)) * 0x58);
        break;
    case 7:
        more = 0;
        U32(at + 0x1D) = (0x28A1C8 + (uint32_t)((I32(0x29F0D4) + 12)) * 0x58);
        U32((at + 0xC0) + 0x1D) = (0x28A1C8 + (uint32_t)((I32(0x29F0D4) + 17)) * 0x58);
        break;
    }
    CALL(0x121E9 /* object_set_frame */, at, U32(at + 0x1D));
    U8((at + 0xC0) + 0x7F) = U8(at + 0x7F);
    I32((at + 0xC0) + 0x25) = I32(at + 0x39 + 0x10);
    I32((at + 0xC0) + 0x31) = I32(at + 0x39 + 0x14);
    (int32_t)CALL(0x34C48 /* sprite_setup */, x, y, at, U32(at + 0x1D), 0x2475B0);
    CALL(0x34D1A /* sprite_draw */, x, 0x2475B0);
    (int32_t)CALL(0x34C48 /* sprite_setup */, x, y, (at + 0xC0), U32((at + 0xC0) + 0x1D), 0x2475B0);
    CALL(0x34D1A /* sprite_draw */, x, 0x2475B0);
    { uint32_t r = (uint32_t)more; FREE(0x180); return r; }
    FREE(0x180);
    return 0;
}

uint32_t e_eagle_pose(uint32_t p0, uint32_t p1, uint32_t p2)
{
    uint32_t at = LOCALS(0xC0);
    int32_t x = (int32_t)p0;
    int32_t y = (int32_t)p1;
    int32_t time = (int32_t)p2;
    int16_t more = 0;
    more = 1;
    I32(at + 0x25) = (x + 156);
    I32(at + 0x31) = (y + 100);
    U8(at + 0x7F) = 0x80;
    switch (time >> 2) {
    case 0:
        ;
    case 1:
        CALL(0x121E9 /* object_set_frame */, at, (0x28A1C8 + (uint32_t)(I32(0x29F064)) * 0x58));
        break;
    case 2:
        ;
    case 3:
        CALL(0x121E9 /* object_set_frame */, at, (0x28A1C8 + (uint32_t)((I32(0x29F064) + 2)) * 0x58));
        break;
    case 4:
        CALL(0x121E9 /* object_set_frame */, at, (0x28A1C8 + (uint32_t)((I32(0x29F064) + 14)) * 0x58));
        break;
    case 5:
        more = 0;
        CALL(0x121E9 /* object_set_frame */, at, (0x28A1C8 + (uint32_t)((I32(0x29F064) + 15)) * 0x58));
        break;
    }
    (int32_t)CALL(0x34C48 /* sprite_setup */, x, y, at, U32(at + 0x1D), 0x2475B0);
    CALL(0x34D1A /* sprite_draw */, x, 0x2475B0);
    { uint32_t r = (uint32_t)more; FREE(0xC0); return r; }
    FREE(0xC0);
    return 0;
}

uint32_t e_kuwanger_pose(uint32_t p0, uint32_t p1, uint32_t p2)
{
    uint32_t at = LOCALS(0xC0);
    int32_t x = (int32_t)p0;
    int32_t y = (int32_t)p1;
    int32_t time = (int32_t)p2;
    int16_t more = 0;
    more = 1;
    I32(at + 0x25) = (x + 164);
    I32(at + 0x31) = (y + 100);
    U8(at + 0x7F) = 0x80;
    switch (time >> 2) {
    case 0:
        ;
    case 1:
        CALL(0x121E9 /* object_set_frame */, at, (0x28A1C8 + (uint32_t)(I32(0x29F070)) * 0x58));
        break;
    case 2:
        CALL(0x121E9 /* object_set_frame */, at, (0x28A1C8 + (uint32_t)((I32(0x29F070) + 1)) * 0x58));
        break;
    case 3:
        CALL(0x121E9 /* object_set_frame */, at, (0x28A1C8 + (uint32_t)((I32(0x29F070) + 2)) * 0x58));
        break;
    case 4:
        CALL(0x121E9 /* object_set_frame */, at, (0x28A1C8 + (uint32_t)((I32(0x29F070) + 3)) * 0x58));
        break;
    case 5:
        CALL(0x121E9 /* object_set_frame */, at, (0x28A1C8 + (uint32_t)((I32(0x29F070) + 4)) * 0x58));
        break;
    case 6:
        more = 0;
        CALL(0x121E9 /* object_set_frame */, at, (0x28A1C8 + (uint32_t)((I32(0x29F070) + 5)) * 0x58));
        break;
    }
    (int32_t)CALL(0x34C48 /* sprite_setup */, x, y, at, U32(at + 0x1D), 0x2475B0);
    CALL(0x34D1A /* sprite_draw */, x, 0x2475B0);
    { uint32_t r = (uint32_t)more; FREE(0xC0); return r; }
    FREE(0xC0);
    return 0;
}

uint32_t e_mandrill_pose(uint32_t p0, uint32_t p1, uint32_t p2)
{
    uint32_t at = LOCALS(0xC0);
    int32_t x = (int32_t)p0;
    int32_t y = (int32_t)p1;
    int32_t time = (int32_t)p2;
    int16_t more = 0;
    more = 1;
    I32(at + 0x25) = (x + 158);
    I32(at + 0x31) = (y + 100);
    U8(at + 0x7F) = 0x80;
    switch (time >> 2) {
    case 0:
        ;
    case 1:
        CALL(0x121E9 /* object_set_frame */, at, (0x28A1C8 + (uint32_t)((I32(0x29F028) + 2)) * 0x58));
        break;
    case 2:
        CALL(0x121E9 /* object_set_frame */, at, (0x28A1C8 + (uint32_t)((I32(0x29F028) + 3)) * 0x58));
        break;
    case 3:
        CALL(0x121E9 /* object_set_frame */, at, (0x28A1C8 + (uint32_t)((I32(0x29F028) + 4)) * 0x58));
        break;
    case 4:
        CALL(0x121E9 /* object_set_frame */, at, (0x28A1C8 + (uint32_t)((I32(0x29F028) + 3)) * 0x58));
        break;
    case 5:
        CALL(0x121E9 /* object_set_frame */, at, (0x28A1C8 + (uint32_t)((I32(0x29F028) + 2)) * 0x58));
        break;
    case 6:
        more = 0;
        CALL(0x121E9 /* object_set_frame */, at, (0x28A1C8 + (uint32_t)((I32(0x29F028) + 5)) * 0x58));
        break;
    }
    (int32_t)CALL(0x34C48 /* sprite_setup */, x, y, at, U32(at + 0x1D), 0x2475B0);
    CALL(0x34D1A /* sprite_draw */, x, 0x2475B0);
    { uint32_t r = (uint32_t)more; FREE(0xC0); return r; }
    FREE(0xC0);
    return 0;
}

uint32_t e_chameleon_pose(uint32_t p0, uint32_t p1, uint32_t p2)
{
    uint32_t at = LOCALS(0x180);
    int32_t x = (int32_t)p0;
    int32_t y = (int32_t)p1;
    int32_t time = (int32_t)p2;
    int16_t more = 0;
    more = 1;
    I32(at + 0x25) = (x + 160);
    I32(at + 0x31) = (y + 100);
    U8(at + 0x7F) = 0x80;
    U32((at + 0xC0) + 0x1D) = 0;
    switch (time >> 2) {
    case 0:
        U32(at + 0x1D) = (0x28A1C8 + (uint32_t)((I32(0x29F020) + 15)) * 0x58);
        break;
    case 1:
        U32(at + 0x1D) = (0x28A1C8 + (uint32_t)((I32(0x29F020) + 16)) * 0x58);
        break;
    case 2:
        U32(at + 0x1D) = (0x28A1C8 + (uint32_t)((I32(0x29F020) + 17)) * 0x58);
        break;
    case 3:
        U32(at + 0x1D) = (0x28A1C8 + (uint32_t)((I32(0x29F020) + 18)) * 0x58);
        break;
    case 4:
        ;
    case 5:
        U32(at + 0x1D) = (0x28A1C8 + (uint32_t)((I32(0x29F020) + 19)) * 0x58);
        break;
    case 6:
        U32(at + 0x1D) = (0x28A1C8 + (uint32_t)((I32(0x29F020) + 18)) * 0x58);
        break;
    case 7:
        ;
    case 8:
        U32(at + 0x1D) = (0x28A1C8 + (uint32_t)((I32(0x29F020) + 16)) * 0x58);
        break;
    case 9:
        U32(at + 0x1D) = (0x28A1C8 + (uint32_t)((I32(0x29F020) + 17)) * 0x58);
        break;
    case 10:
        ;
    case 11:
        U32(at + 0x1D) = (0x28A1C8 + (uint32_t)((I32(0x29F020) + 20)) * 0x58);
        break;
    case 12:
        U32(at + 0x1D) = (0x28A1C8 + (uint32_t)((I32(0x29F020) + 17)) * 0x58);
        break;
    case 13:
        ;
    case 14:
        U32(at + 0x1D) = (0x28A1C8 + (uint32_t)((I32(0x29F020) + 21)) * 0x58);
        break;
    case 15:
        ;
    case 16:
        U32(at + 0x1D) = (0x28A1C8 + (uint32_t)((I32(0x29F020) + 16)) * 0x58);
        break;
    case 17:
        U32(at + 0x1D) = (0x28A1C8 + (uint32_t)((I32(0x29F020) + 22)) * 0x58);
        U32((at + 0xC0) + 0x1D) = (0x28A1C8 + (uint32_t)((I32(0x29F020) + 23)) * 0x58);
        break;
    case 18:
        U32(at + 0x1D) = (0x28A1C8 + (uint32_t)((I32(0x29F020) + 22)) * 0x58);
        U32((at + 0xC0) + 0x1D) = (0x28A1C8 + (uint32_t)((I32(0x29F020) + 24)) * 0x58);
        break;
    case 19:
        U32(at + 0x1D) = (0x28A1C8 + (uint32_t)((I32(0x29F020) + 22)) * 0x58);
        U32((at + 0xC0) + 0x1D) = (0x28A1C8 + (uint32_t)((I32(0x29F020) + 25)) * 0x58);
        break;
    case 20:
        U32(at + 0x1D) = (0x28A1C8 + (uint32_t)((I32(0x29F020) + 22)) * 0x58);
        U32((at + 0xC0) + 0x1D) = (0x28A1C8 + (uint32_t)((I32(0x29F020) + 24)) * 0x58);
        break;
    case 21:
        U32(at + 0x1D) = (0x28A1C8 + (uint32_t)((I32(0x29F020) + 22)) * 0x58);
        U32((at + 0xC0) + 0x1D) = (0x28A1C8 + (uint32_t)((I32(0x29F020) + 23)) * 0x58);
        break;
    case 22:
        U32(at + 0x1D) = (0x28A1C8 + (uint32_t)((I32(0x29F020) + 17)) * 0x58);
        break;
    case 23:
        U32(at + 0x1D) = (0x28A1C8 + (uint32_t)((I32(0x29F020) + 22)) * 0x58);
        U32((at + 0xC0) + 0x1D) = (0x28A1C8 + (uint32_t)((I32(0x29F020) + 23)) * 0x58);
        break;
    case 24:
        U32(at + 0x1D) = (0x28A1C8 + (uint32_t)((I32(0x29F020) + 22)) * 0x58);
        U32((at + 0xC0) + 0x1D) = (0x28A1C8 + (uint32_t)((I32(0x29F020) + 24)) * 0x58);
        break;
    case 25:
        U32(at + 0x1D) = (0x28A1C8 + (uint32_t)((I32(0x29F020) + 22)) * 0x58);
        U32((at + 0xC0) + 0x1D) = (0x28A1C8 + (uint32_t)((I32(0x29F020) + 25)) * 0x58);
        break;
    case 26:
        U32(at + 0x1D) = (0x28A1C8 + (uint32_t)((I32(0x29F020) + 22)) * 0x58);
        U32((at + 0xC0) + 0x1D) = (0x28A1C8 + (uint32_t)((I32(0x29F020) + 24)) * 0x58);
        break;
    case 27:
        U32(at + 0x1D) = (0x28A1C8 + (uint32_t)((I32(0x29F020) + 22)) * 0x58);
        U32((at + 0xC0) + 0x1D) = (0x28A1C8 + (uint32_t)((I32(0x29F020) + 23)) * 0x58);
        break;
    case 28:
        more = 0;
        U32(at + 0x1D) = (0x28A1C8 + (uint32_t)((I32(0x29F020) + 16)) * 0x58);
        break;
    }
    CALL(0x121E9 /* object_set_frame */, at, U32(at + 0x1D));
    (int32_t)CALL(0x34C48 /* sprite_setup */, x, y, at, U32(at + 0x1D), 0x2475B0);
    CALL(0x34D1A /* sprite_draw */, x, 0x2475B0);
    if (U32((at + 0xC0) + 0x1D)) {
        U8((at + 0xC0) + 0x7F) = U8(at + 0x7F);
        I32((at + 0xC0) + 0x25) = I32(at + 0x39 + 0x10);
        I32((at + 0xC0) + 0x31) = I32(at + 0x39 + 0x14);
        (int32_t)CALL(0x34C48 /* sprite_setup */, x, y, (at + 0xC0), U32((at + 0xC0) + 0x1D), 0x2475B0);
        CALL(0x34D1A /* sprite_draw */, x, 0x2475B0);
    }
    { uint32_t r = (uint32_t)more; FREE(0x180); return r; }
    FREE(0x180);
    return 0;
}

uint32_t e_boss_name_draw(uint32_t p0, uint32_t p1)
{
    int32_t x = (int32_t)p0;
    int32_t y = (int32_t)p1;
    uint32_t s = 0;
    uint8_t c = 0;
    s = 0x8FE87 + (uint32_t)(I32(0x29F1F4)) * 0x1E;
    ({ uint32_t t2 = ({ uint32_t t1 = (160 - ((E_strlen(s) * 8) / 2)); (x + t1); }); I32(0x2AFA12) = t2; });
    I32(0x2AFA1E) = (y + 184);
    U8(0x2AFA6C) = 0;
    while ((c = U8((s += 0x1) - 0x1)) != 0) {
        if (c != (uint8_t)(32)) {
            CALL(0x121E9 /* object_set_frame */, 0x2AF9ED, (0x293E18 + (uint32_t)((c - 32)) * 0x58));
            (int32_t)CALL(0x34C48 /* sprite_setup */, x, y, 0x2AF9ED, U32(0x2AFA0A), 0x2475B0);
            CALL(0x34D1A /* sprite_draw */, x, 0x2475B0);
        }
        I32(0x2AFA12) += 8;
    }
    return 0;
}

uint32_t e_palette_keep_band(uint32_t p0)
{
    int32_t band = (int32_t)p0;
    int32_t i = 0;
    for (i = 0; i < 16; i++) {
        U8(0x2466A0 + (uint32_t)(i) * 0x3) = U8(0x1D80E8 + (uint32_t)((((band * 48) + (i * 3)) + 0)));
        U8((0x2466A0 + (uint32_t)(i) * 0x3) + 0x1) = U8(0x1D80E8 + (uint32_t)((((band * 48) + (i * 3)) + 1)));
        U8((0x2466A0 + (uint32_t)(i) * 0x3) + 0x2) = U8(0x1D80E8 + (uint32_t)((((band * 48) + (i * 3)) + 2)));
    }
    return 0;
}

uint32_t e_weapon_x_lands(void)
{
    int16_t done = 0;
    done = 0;
    if (I16(0x2AFEE4) == 0) {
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
                done = 1;
            }
        }
    }
    (int32_t)CALL(0x1BB10 /* sprite_single */, I32(0x29F214), I32(0x29F204), 0x2AFE67, U32(0x2AFE84));
    return (uint32_t)done;
    return 0;
}

uint32_t e_weapon_x_leaves(void)
{
    int16_t done = 0;
    done = 0;
    if (I32(0x2AFE9C) >= I32(0x29F204)) {
        if (I16(0x2AFEE4) == 0) {
            I32(0x2AFE98) -= 16;
            CALL(0x121E9 /* object_set_frame */, 0x2AFE67, 0x293688);
        } else {
            if (I16(0x2AFEE4) < (int16_t)(2)) {
                ({ uint32_t t1 = (0x290718 + (uint32_t)(((I16(0x2AFEE4)--) + 138)) * 0x58); uint32_t t2 = 0x2AFE67; CALL(0x121E9 /* object_set_frame */, t2, t1); });
            } else {
                if (I16(0x2AFEE4) <= (int16_t)(4)) {
                    ({ uint32_t t3 = (0x290718 + (uint32_t)(((I16(0x2AFEE4)--) + (82 - 2))) * 0x58); uint32_t t4 = 0x2AFE67; CALL(0x121E9 /* object_set_frame */, t4, t3); });
                }
            }
        }
    } else {
        done = 1;
    }
    (int32_t)CALL(0x1BB10 /* sprite_single */, I32(0x29F214), I32(0x29F204), 0x2AFE67, U32(0x2AFE84));
    return (uint32_t)done;
    return 0;
}

uint32_t e_glyph_draw(uint32_t p0, uint32_t p1, uint32_t p2)
{
    int32_t x = (int32_t)p0;
    int32_t y = (int32_t)p1;
    int8_t c = (int8_t)p2;
    I32(0x2AFA12) = (I32(0x29F214) + x);
    I32(0x2AFA1E) = (I32(0x29F204) + y);
    U8(0x2AFA6C) = 0;
    if ((c >= (int8_t)(33)) && (c <= (int8_t)(122))) {
        CALL(0x121E9 /* object_set_frame */, 0x2AF9ED, (0x293E18 + (uint32_t)((c - 32)) * 0x58));
        if ((int16_t)((int32_t)CALL(0x34C48 /* sprite_setup */, I32(0x29F214), I32(0x29F204), 0x2AF9ED, U32(0x2AFA0A), 0x248490))) {
            CALL(0x34D1A /* sprite_draw */, I32(0x29F214), 0x248490);
        }
    }
    return 0;
}
