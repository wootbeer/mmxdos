/* Made by tools/port_c.py from match/update.c, which has the comments: not to be edited. */
#include "engine.h"

uint32_t e_player_update(void)
{
    uint32_t at = LOCALS(0x14);
    uint32_t frame = 0;
    frame = U32(0x2AFE84);
    U8(at) = U8(0x9291C);
    U8(at + 0x4) = U8(0x2AFFE6);
    if (I16(0x2AFE7C) <= (int16_t)(0)) {
        I32(0x2AFE67) = 8;
    }
    if (I32(0x2AFE67) == 0x12) {
        U8(at) = 0;
        U8(at + 0x4) = 0;
    } else {
        if (((I32(0x2AFE67) == 0xA) || (I32(0x2AFE67) == 0xF)) || (I32(0x2AFE67) == 0x14)) {
            U8(at) = U8(0x2AFFE7);
            U8(at + 0x4) = U8(0x2AFFE5);
        }
    }
    if ((int32_t)((CALL(0x3622E /* map_attr_at */, I32(0x2AFE8C), I32(0x2AFE98), 1) >> 12) & 0x1)) {
        I32(0x29F258) = 4;
    } else {
        I32(0x29F258) = 6;
    }
    I32(0x29F230) = (-16);
    if (I32(0x2AFE80) & 0x40) {
        I32(0x82ADC) = (-3);
        I32(0x82AE0) = 3;
        I32(0x29F25C) = 2;
        I32(0x29F234) = (-2);
    } else {
        I32(0x29F25C) = I32(0x82AE0);
        I32(0x29F234) = I32(0x82ADC);
    }
    I32(0x29F240) = 0;
    I32(0x29F244) = 0;
    U16(at + 0x8) = U16(0x2AFEE7);
    I32(0x29F010) = 1;
    if (I32(0x29F1A0)) {
        I32(0x29F1A0)--;
    }
    if (I32(at + 0x8) & 0xC0) {
        e_buster_charge(U8(at), U8(at + 0x4));
    }
    if (I32(0x2AFE80) & 0x10) {
        e_player_grabbed((uint32_t)(U8(at)), (uint32_t)(U8(at + 0x4)));
    } else {
        if (I16(0x2AFEE0) >= (int16_t)(0x30)) {
            CALL0(0x192D1 /* player_hurt */);
        } else {
            if (I32(at + 0x8) & 0x200) {
                e_player_climb(U8(at), U8(at + 0x4));
            } else {
                if (I32(at + 0x8) & 0x1F) {
                    e_player_air((uint32_t)(U8(at)), (uint32_t)(U8(at + 0x4)));
                } else {
                    if (I32(0x29F1A0) > 9) {
                        e_player_shot_pose();
                    } else {
                        e_player_ground((uint32_t)(U8(at)), (uint32_t)(U8(at + 0x4)));
                    }
                }
            }
        }
    }
    if ((I16(0x2AFEE0) > (int16_t)(0)) && (I16(0x2AFEE0) < (int16_t)(0x30))) {
        CALL0(0x192D1 /* player_hurt */);
    }
    if (I16(0x2AFEE0) != (int16_t)(0)) {
        I16(0x2AFEE0)--;
    }
    if (I32(0x2AFE67) == 0x15) {
        I32(0x29F240) = 0;
        if (I32(0x29F244) < 0) {
            I32(0x29F244) = 0;
        }
    }
    if (I32(0x2AFE80) & 8) {
        I32(0x29F240) = 0;
        I32(0x29F244) = 0;
        U16(at + 0xC) = 0;
    } else {
        if ((I32(0x2AFEE7) & 0xE00) || (I32(0x2AFE80) & 0x10)) {
            ({ uint16_t t1 = (uint16_t)CALL(0x35F87 /* layer_render */, 0x2AFE67, 1, 0); U16(at + 0xC) = t1; });
        } else {
            if (I32(0x2AFE80) & 0x60) {
                ({ uint16_t t2 = (uint16_t)CALL(0x35F87 /* layer_render */, 0x2AFE67, 1, 1); U16(at + 0xC) = t2; });
                U16(0x2AFE80) &= (~0x60);
            } else {
                ({ uint16_t t3 = (uint16_t)CALL(0x35F87 /* layer_render */, 0x2AFE67, 1, 3); U16(at + 0xC) = t3; });
            }
        }
    }
    if ((I32(at + 0x8) & 0x1F) && (I32(at + 0xC) & 4)) {
        U16(0x2AFEE7) |= 0x2000;
        I16(0x2AFEE4) = 0;
        (int32_t)e_sound_play(0x17);
    }
    if (((!(I32(0x2AFE82) & 0x120)) && (I32(at + 0xC) & 0x402)) && ((!(I32(0x29F1C8) & 4)) || (I32(0x29F1F4) != 4))) {
        BITS16(0x2AFE82, 5, 0x1, 1);
        if (I32(at + 0xC) & 0x400) {
            I16(0x2AFE7C) = 0;
        } else {
            if ((int32_t)(U16(0x2AF790) >> 2 & 0x1)) {
                I16(0x2AFE7C) -= 4;
            } else {
                I16(0x2AFE7C) -= 8;
            }
        }
    }
    I32(0x2AFE8C) += I32(0x29F240);
    I32(0x2AFE98) += I32(0x29F244);
    CALL(0x121E9 /* object_set_frame */, 0x2AFE67, U32(0x2AFE84));
    if (I32(at + 0xC) & 1) {
        if (!(I32(0x82AEA))) {
            I32(0x82AEA) = 15;
        }
        (int32_t)e_sound_play(0x28);
        if ((int32_t)((CALL(0x3622E /* map_attr_at */, I32(0x2AFE88), I32(0x2AFE94), 1) >> 9) & 0x1)) {
            ({ uint32_t t4 = (uint32_t)((uint16_t)(((uint16_t)CALL(0x3636E /* map_get_block */, I32(0x2AFE88), I32(0x2AFE94), 1) + 1))); uint32_t t5 = 1; uint32_t t6 = I32(0x2AFE94); uint32_t t7 = I32(0x2AFE88); CALL(0x36312 /* map_set_block */, t7, t6, t5, t4); });
            e_rubble_throw(I32(0x2AFE88), I32(0x2AFE94));
        }
        if ((int32_t)((CALL(0x3622E /* map_attr_at */, I32(0x2AFE8C), I32(0x2AFE94), 1) >> 9) & 0x1)) {
            ({ uint32_t t8 = (uint32_t)((uint16_t)(((uint16_t)CALL(0x3636E /* map_get_block */, I32(0x2AFE8C), I32(0x2AFE94), 1) + 1))); uint32_t t9 = 1; uint32_t t10 = I32(0x2AFE94); uint32_t t11 = I32(0x2AFE8C); CALL(0x36312 /* map_set_block */, t11, t10, t9, t8); });
            e_rubble_throw(I32(0x2AFE8C), I32(0x2AFE94));
        }
        if ((int32_t)((CALL(0x3622E /* map_attr_at */, I32(0x2AFE90), I32(0x2AFE94), 1) >> 9) & 0x1)) {
            ({ uint32_t t12 = (uint32_t)((uint16_t)(((uint16_t)CALL(0x3636E /* map_get_block */, I32(0x2AFE90), I32(0x2AFE94), 1) + 1))); uint32_t t13 = 1; uint32_t t14 = I32(0x2AFE94); uint32_t t15 = I32(0x2AFE90); CALL(0x36312 /* map_set_block */, t15, t14, t13, t12); });
            e_rubble_throw(I32(0x2AFE90), I32(0x2AFE94));
        }
    }
    e_camera_update(I32(0x29F244));
    if (((int32_t)(U8(at) >> 5 & 0x1) || (I32(0x2AFE67) == 0x12)) && ((uint16_t)(U16(at + 0x8) & 0xC0) == (uint16_t)(0x40))) {
        e_buster_sparkles();
    }
    if (((((I32(0x2AFE67) != 0x12) && (!(I32(at + 0xC) & 4))) && (!(I32(0x2AFE82) & 0x400))) && (!(I32(0x2AFEE7) & 0xE1F))) && (!(I32(0x2AFE80) & 8))) {
        ({ uint32_t t16 = CALL(0x3622E /* map_attr_at */, I32(0x2AFE88), (I32(0x2AFE9C) + 8), 1); U32(at + 0x10) = t16; });
        if (!(({ uint32_t t17 = (uint32_t)CALL(0x3622E /* map_attr_at */, I32(0x2AFE90), (I32(0x2AFE9C) + 8), 1); (t17 | U32(at + 0x10)); }) & 0x20F1)) {
            U16(0x2AFEE7) &= 0xC0;
            U16(0x2AFEE7) |= 0x10;
            U8(0x2AFFE6) &= 0xC0;
        }
    }
    if ((I16(0x2AFEE0) == (int16_t)(0)) && (int32_t)(U16(0x2AFE82) >> 5 & 0x1)) {
        U16(0x2AFE80) &= 0x80;
        U8(0x2AFEE6) ^= U16(0x2AFE80);
        CALL0(0x192D1 /* player_hurt */);
    }
    if (I32(0x29F1A0) == 28) {
        I32(0x29F1AC) = 4;
        I32(0x29F1BC) = 0;
    } else {
        if (I32(0x29F1A0) == 9) {
            I32(0x29F1AC) = I32(0x29F1BC);
            I32(0x29F1BC) = 0;
        } else {
            if (((I32(0x29F19C) == 4) && (int32_t)(U8(at) >> 5 & 0x1)) && (I32(0x29F1BC) < 3)) {
                I32(0x29F1AC) = I32(0x29F1BC);
                I32(0x29F1A0) = 9;
            }
        }
    }
    if ((I32(0x2AFE67) == 0x12) && I16(0x82AEE)) {
        CALL(0x121E9 /* object_set_frame */, 0x2AFE67, frame);
    }
    if (I32(0x29F010)) {
        (int32_t)CALL(0x1BB10 /* sprite_single */, I32(0x29F214), I32(0x29F204), 0x2AFE67, U32(0x2AFE84));
    }
    if ((((I32(0x2AFEE7) & 0x1F) && (I32(0x29F244) > 0)) && (!((int32_t)((CALL(0x3622E /* map_attr_at */, I32(0x29F1F8), (I32(0x29F224) - 1), 1) >> 12) & 0x1)))) && (int32_t)((CALL(0x3622E /* map_attr_at */, I32(0x2AFE8C), (I32(0x2AFE9C) - 1), 1) >> 12) & 0x1)) {
        I32(0x2AF953) = ((I32(0x2AFE8C) + I32(0x29F1F8)) >> 1);
        I32(0x2AF95F) = ((I32(0x2AFE9C) - 1) & (~0xF));
        U8(0x2AF9AD) = 0;
        CALL(0x230B0 /* object_spawn */, 0x2AF92E, 0x4C);
    } else {
        if ((((I32(0x2AFEE7) & 0x1F) && (I32(0x29F244) < 0)) && (int32_t)((CALL(0x3622E /* map_attr_at */, I32(0x29F1F8), I32(0x29F1FC), 1) >> 12) & 0x1)) && (!((int32_t)((CALL(0x3622E /* map_attr_at */, I32(0x2AFE8C), I32(0x2AFE98), 1) >> 12) & 0x1)))) {
            I32(0x2AF953) = ((I32(0x2AFE8C) + I32(0x29F1F8)) >> 1);
            I32(0x2AF95F) = (I32(0x29F1FC) & (~0xF));
            U8(0x2AF9AD) = 0;
            CALL(0x230B0 /* object_spawn */, 0x2AF92E, 0x4C);
        }
    }
    if (((int32_t)((CALL(0x3622E /* map_attr_at */, I32(0x2AFE8C), (I32(0x2AFE98) - 16), 1) >> 12) & 0x1) && (!(I32(0x29F248) & 0x3F))) && (!(I32(0x29F1B8) & 0x20))) {
        I32(0x2AF953) = (((int32_t)(U8(0x2AFEE6) >> 7 & 0x1) ? (-6) : 6) + I32(0x2AFE8C));
        I32(0x2AF95F) = (I32(0x2AFE98) - 8);
        U8(0x2AF9AD) = 0;
        CALL(0x230B0 /* object_spawn */, 0x2AF92E, 0x4D);
    }
    FREE(0x14);
    return 0;
}

uint32_t e_solid_at(uint32_t p0, uint32_t p1)
{
    int32_t x = (int32_t)p0;
    int32_t y = (int32_t)p1;
    int32_t i = 0;
    int32_t solid = 0;
    solid = 0;
    for (i = 0; i < I32(0x29F00C); i++) {
        solid = ((((((int32_t)(U16((0x29F266 + (uint32_t)(i) * 0xBF) + 0x1B) & 0x1) && (x >= I32((0x29F266 + (uint32_t)(i) * 0xBF) + 0x21))) && (x <= I32((0x29F266 + (uint32_t)(i) * 0xBF) + 0x29))) && (y >= I32((0x29F266 + (uint32_t)(i) * 0xBF) + 0x2D))) && (y <= I32((0x29F266 + (uint32_t)(i) * 0xBF) + 0x35))) ? 0x80 : solid);
    }
    return (uint32_t)solid;
    return 0;
}

uint32_t e_player_shoot(void)
{
    U8(0x9291C) &= (~0x80);
    U8(0x9291F) &= (~0x80);
    U8(0x92920) &= (~0x80);
    I32(0x29F1BC) = 0;
    I32(0x29F1A0) = 9;
    return 0;
}

uint32_t e_shooting_frame(uint32_t frame)
{
    if (I32(0x29F1A0) > 6) {
        return 0x290928;
    }
    if (I32(0x29F1A0) > 3) {
        return 0x290980;
    }
    if (I32(0x29F1A0)) {
        return 0x290928;
    }
    return frame;
    return 0;
}

uint32_t e_buster_sparkles(void)
{
    uint32_t at = LOCALS(0xC);
    int32_t i = 0;
    int32_t n = 0;
    if (I32(0x29F1BC) < 1) {
        I32(0x29F1BC) = 1;
    }
    if ((U32(0x29F250) >= 120) && (I32(0x29F1BC) < 2)) {
        I32(0x29F1BC) = 2;
    }
    if (((U32(0x29F250) >= 280) && (I32(0x29F1BC) < 3)) && (int32_t)(U16(0x2AF790) >> 3 & 0x1)) {
        I32(0x29F1BC) = 3;
    }
    for (i = 0; i < 16; i++) {
        if ((int32_t)(U16((0x28FB28 + (uint32_t)(i) * 0xBF) + 0x1B) >> 7 & 0x1)) {
            if (!(U32(0x29F228) & 1)) {
                I32((0x28FB28 + (uint32_t)(i) * 0xBF) + 0x82) += I32((0x28FB28 + (uint32_t)(i) * 0xBF) + 0xA2);
                I32((0x28FB28 + (uint32_t)(i) * 0xBF) + 0x86) += I32((0x28FB28 + (uint32_t)(i) * 0xBF) + 0xA6);
                I16((0x28FB28 + (uint32_t)(i) * 0xBF) + 0x7B)++;
            }
            I32((0x28FB28 + (uint32_t)(i) * 0xBF) + 0x25) = (I32(0x2AFE8C) + I32((0x28FB28 + (uint32_t)(i) * 0xBF) + 0x82));
            I32((0x28FB28 + (uint32_t)(i) * 0xBF) + 0x31) = (I32(0x2AFE98) + I32((0x28FB28 + (uint32_t)(i) * 0xBF) + 0x86));
            if (I16((0x28FB28 + (uint32_t)(i) * 0xBF) + 0x7B) < (int16_t)(4)) {
                if (I32(0x29F1BC) > 2) {
                    CALL(0x121E9 /* object_set_frame */, (0x28FB28 + (uint32_t)(i) * 0xBF), (0x288370 + (uint32_t)((I16((0x28FB28 + (uint32_t)(i) * 0xBF) + 0x7B) + 41)) * 0x58));
                } else {
                    if (I32(0x29F1BC) > 1) {
                        CALL(0x121E9 /* object_set_frame */, (0x28FB28 + (uint32_t)(i) * 0xBF), (0x288370 + (uint32_t)((I16((0x28FB28 + (uint32_t)(i) * 0xBF) + 0x7B) + 37)) * 0x58));
                    } else {
                        if (I32(0x29F1BC) > 0) {
                            CALL(0x121E9 /* object_set_frame */, (0x28FB28 + (uint32_t)(i) * 0xBF), (0x288370 + (uint32_t)(((I16((0x28FB28 + (uint32_t)(i) * 0xBF) + 0x7B) >> 1) + 35)) * 0x58));
                        }
                    }
                }
            } else {
                BITS16((0x28FB28 + (uint32_t)(i) * 0xBF) + 0x1B, 7, 0x1, 0);
            }
        }
    }
    if ((U32(0x29F228) < 16) && (!(U32(0x29F228) & 1))) {
        n = (U32(0x29F228) >> 1);
        BITS16((0x28FB28 + (uint32_t)(U32(0x29F228)) * 0xBF) + 0x1B, 7, 0x1, 1);
        I32((0x28FB28 + (uint32_t)(U32(0x29F228)) * 0xBF) + 0x25) = (I32(0x2AFE8C) + I32(0x8FFE8 + (uint32_t)(n) * 0x10));
        I32((0x28FB28 + (uint32_t)(U32(0x29F228)) * 0xBF) + 0x31) = (I32(0x2AFE98) + I32((0x8FFE8 + (uint32_t)(n) * 0x10) + 0x4));
        I32((0x28FB28 + (uint32_t)(U32(0x29F228)) * 0xBF) + 0x82) = I32(0x8FFE8 + (uint32_t)(n) * 0x10);
        I32((0x28FB28 + (uint32_t)(U32(0x29F228)) * 0xBF) + 0x86) = I32((0x8FFE8 + (uint32_t)(n) * 0x10) + 0x4);
        I32((0x28FB28 + (uint32_t)(U32(0x29F228)) * 0xBF) + 0xA2) = I32((0x8FFE8 + (uint32_t)(n) * 0x10) + 0x8);
        I32((0x28FB28 + (uint32_t)(U32(0x29F228)) * 0xBF) + 0xA6) = I32((0x8FFE8 + (uint32_t)(n) * 0x10) + 0xC);
        U8((0x28FB28 + (uint32_t)(U32(0x29F228)) * 0xBF) + 0x7F) = 0;
        I16((0x28FB28 + (uint32_t)(U32(0x29F228)) * 0xBF) + 0x7B) = 0;
        if (I32(0x29F1BC) > 2) {
            CALL(0x121E9 /* object_set_frame */, (0x28FB28 + (uint32_t)(U32(0x29F228)) * 0xBF), 0x289188);
        } else {
            if (I32(0x29F1BC) > 1) {
                CALL(0x121E9 /* object_set_frame */, (0x28FB28 + (uint32_t)(U32(0x29F228)) * 0xBF), 0x289028);
            } else {
                if (I32(0x29F1BC) > 0) {
                    CALL(0x121E9 /* object_set_frame */, (0x28FB28 + (uint32_t)(U32(0x29F228)) * 0xBF), 0x288F78);
                }
            }
        }
        BITS16((0x28FB28 + (uint32_t)((U32(0x29F228) + 1)) * 0xBF) + 0x1B, 7, 0x1, 1);
        I32((0x28FB28 + (uint32_t)((U32(0x29F228) + 1)) * 0xBF) + 0x25) = (I32(0x2AFE8C) - I32(0x8FFE8 + (uint32_t)(n) * 0x10));
        I32((0x28FB28 + (uint32_t)((U32(0x29F228) + 1)) * 0xBF) + 0x31) = (I32(0x2AFE98) - I32((0x8FFE8 + (uint32_t)(n) * 0x10) + 0x4));
        I32((0x28FB28 + (uint32_t)((U32(0x29F228) + 1)) * 0xBF) + 0x82) = (-(I32(0x8FFE8 + (uint32_t)(n) * 0x10)));
        I32((0x28FB28 + (uint32_t)((U32(0x29F228) + 1)) * 0xBF) + 0x86) = (-(I32((0x8FFE8 + (uint32_t)(n) * 0x10) + 0x4)));
        I32((0x28FB28 + (uint32_t)((U32(0x29F228) + 1)) * 0xBF) + 0xA2) = (-(I32((0x8FFE8 + (uint32_t)(n) * 0x10) + 0x8)));
        I32((0x28FB28 + (uint32_t)((U32(0x29F228) + 1)) * 0xBF) + 0xA6) = (-(I32((0x8FFE8 + (uint32_t)(n) * 0x10) + 0xC)));
        U8((0x28FB28 + (uint32_t)((U32(0x29F228) + 1)) * 0xBF) + 0x7F) = 0;
        I16((0x28FB28 + (uint32_t)((U32(0x29F228) + 1)) * 0xBF) + 0x7B) = 0;
        if (I32(0x29F1BC) > 2) {
            CALL(0x121E9 /* object_set_frame */, (0x28FB28 + (uint32_t)((U32(0x29F228) + 1)) * 0xBF), 0x289188);
        } else {
            if (I32(0x29F1BC) > 1) {
                CALL(0x121E9 /* object_set_frame */, (0x28FB28 + (uint32_t)((U32(0x29F228) + 1)) * 0xBF), 0x289028);
            } else {
                if (I32(0x29F1BC) > 0) {
                    CALL(0x121E9 /* object_set_frame */, (0x28FB28 + (uint32_t)((U32(0x29F228) + 1)) * 0xBF), 0x288F78);
                }
            }
        }
    }
    if ((++U32(0x29F228)) > 19) {
        if (!((int32_t)(U16(0x290674) >> 7 & 0x1))) {
            U32(0x29F228) = 0;
        } else {
            U32(0x29F228) = 16;
        }
    }
    for (i = 0; i < 16; i++) {
        if ((int32_t)(U16((0x28FB28 + (uint32_t)(i) * 0xBF) + 0x1B) >> 7 & 0x1)) {
            (int32_t)e_sprite_list_extra(I32(0x29F214), I32(0x29F204), (0x28FB28 + (uint32_t)(i) * 0xBF), U32((0x28FB28 + (uint32_t)(i) * 0xBF) + 0x1D));
        }
    }
    if (!(U32(0x29F228) & 3)) {
        I16(0x2B037E) = 1;
        if (I32(0x29F1BC) < 3) {
            e_palette_get_color(0xAD, at, (at + 0x4), (at + 0x8));
        } else {
            e_palette_get_color(0xAA, at, (at + 0x4), (at + 0x8));
        }
        CALL(0x12B87 /* palette_set_color */, 0x8F, (int32_t)(U8(at)), (int32_t)(U8(at + 0x4)), (int32_t)(U8(at + 0x8)));
    } else {
        CALL(0x12BB4 /* palette_set_band */, I32(0x82AF2 + (uint32_t)(I32(0x29F19C)) * 0x4), 8, 3);
    }
    FREE(0xC);
    return 0;
}

uint32_t e_player_grabbed(uint32_t keys, uint32_t keys2)
{
    I32(0x82ADC) = (-3);
    I32(0x82AE0) = 3;
    if (!(I32(0x29F248) & 0x7F)) {
        if ((int32_t)(U16(0x2AF790) >> 2 & 0x1)) {
            I16(0x2AFE7C) -= 2;
        } else {
            I16(0x2AFE7C) -= 4;
        }
        (int32_t)e_sound_play(0x19);
    }
    if (keys & 0x80) {
        U16(0x2AFEE7) &= (~0x1080);
        U16(0x2AFEE7) |= 0x80;
        U8(0x9291C) &= (~0x80);
        U8(0x9291F) &= (~0x80);
        U8(0x92920) &= (~0x80);
        I32(0x29F1AC) = I32(0x29F1BC);
        I32(0x29F1BC) = 0;
    }
    I32(0x29F010) = 0;
    return 0;
}
