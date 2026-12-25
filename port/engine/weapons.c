/* Made by tools/port_c.py from match/weapons.c, which has the comments: not to be edited. */
#include "engine.h"

uint32_t e_torpedo_update(uint32_t shot)
{
    int32_t turn = 0;
    int32_t to = 0;
    int16_t hit = 0;
    if (((!((int32_t)(U16(shot + 0x1B) >> 7 & 0x1))) && (shot <= 0x2AFB6B)) && (I32(0x29EBFC) > 0)) {
        U16(shot + 0x1B) |= 0xC8;
        I16(shot + 0x7B) = 4;
        I32(shot + 0x31) = I32(0x2AFEB4);
        I32(shot + 0x86) = 0;
        COPY(shot + 0x7F, 0x2AFEE6, 0x1);
        if ((int32_t)(U8(shot + 0x7F) >> 7 & 0x1)) {
            I32(shot + 0x25) = (I32(0x2AFEB0) - 4);
            I32(shot + 0x82) = (-2);
            I16(shot + 0x79) = 8;
        } else {
            I32(shot + 0x25) = (I32(0x2AFEB0) + 4);
            I32(shot + 0x82) = 2;
            I16(shot + 0x79) = 0;
        }
        I16(shot + 0x17) = 2;
        CALL(0x121E9 /* object_set_frame */, shot, (0x288370 + (uint32_t)(((I32((0x90BDA + (uint32_t)(I16(shot + 0x79)) * 0xC) + 0x8) & 0xF) + 61)) * 0x58));
        I8(0x90C9A)++;
        if (I8(0x90C9A) > (int8_t)(1)) {
            I8(0x90C9A) = 0;
            I32(0x29EBFC)--;
        }
        (int32_t)e_sound_play(5);
    }
    if ((int32_t)(U16(shot + 0x1B) >> 7 & 0x1) && (!((int32_t)(U16(shot + 0x1B) >> 4 & 0x1)))) {
        hit = (int16_t)e_object_take_shots(shot, 7);
        if (hit) {
            BITS16(shot + 0x1B, 4, 0x1, 1);
            I16(shot + 0x7D) = 0;
            I32(0x2B1F38) = (-1);
        }
        if (!(I32(0x29F248) & 1)) {
            I32(0x2AF953) = I32(shot + 0x25);
            I32(0x2AF95F) = I32(shot + 0x31);
            COPY(0x2AF9AD, shot + 0x7F, 0x1);
            I32(0x2AF9D0) = 0;
            I32(0x2AF9D4) = 0;
            CALL(0x230B0 /* object_spawn */, 0x2AF92E, 0x2E);
        }
        if (I16(shot + 0x7B) == (int16_t)(0)) {
            if (I32(0x2B1F38) >= 0) {
                to = (int16_t)CALL(0x22ADF /* object_aim_dir */, shot, I32((0x29F266 + (uint32_t)(I32(0x2B1F38)) * 0xBF) + 0x25), I32((0x29F266 + (uint32_t)(I32(0x2B1F38)) * 0xBF) + 0x31));
                turn = (((to + 7) - I16(shot + 0x79)) & 0xF);
            } else {
                turn = 8;
            }
            if (turn < 6) {
                I32(shot + 0x82) += I32(0x90BDA + (uint32_t)(((I16(shot + 0x79) - 5) & 0xF)) * 0xC);
                I32(shot + 0x86) += I32((0x90BDA + (uint32_t)(((I16(shot + 0x79) - 5) & 0xF)) * 0xC) + 0x4);
            } else {
                if (turn < 8) {
                    I32(shot + 0x82) += I32(0x90BDA + (uint32_t)(((I16(shot + 0x79) - 2) & 0xF)) * 0xC);
                    I32(shot + 0x86) += I32((0x90BDA + (uint32_t)(((I16(shot + 0x79) - 2) & 0xF)) * 0xC) + 0x4);
                } else {
                    if (turn > 10) {
                        I32(shot + 0x82) += I32(0x90BDA + (uint32_t)(((I16(shot + 0x79) + 5) & 0xF)) * 0xC);
                        I32(shot + 0x86) += I32((0x90BDA + (uint32_t)(((I16(shot + 0x79) + 5) & 0xF)) * 0xC) + 0x4);
                    } else {
                        if (turn > 8) {
                            I32(shot + 0x82) += I32(0x90BDA + (uint32_t)(((I16(shot + 0x79) + 2) & 0xF)) * 0xC);
                            I32(shot + 0x86) += I32((0x90BDA + (uint32_t)(((I16(shot + 0x79) + 2) & 0xF)) * 0xC) + 0x4);
                        } else {
                            I32(shot + 0x82) += I32(0x90BDA + (uint32_t)(I16(shot + 0x79)) * 0xC);
                            I32(shot + 0x86) += I32((0x90BDA + (uint32_t)(I16(shot + 0x79)) * 0xC) + 0x4);
                        }
                    }
                }
            }
            if (I32(shot + 0x82) < (-8)) {
                I32(shot + 0x82) = (-8);
            } else {
                if (I32(shot + 0x82) > 8) {
                    I32(shot + 0x82) = 8;
                }
            }
            if (I32(shot + 0x86) < (-8)) {
                I32(shot + 0x86) = (-8);
            } else {
                if (I32(shot + 0x86) > 8) {
                    I32(shot + 0x86) = 8;
                }
            }
            to = (int16_t)CALL(0x22ADF /* object_aim_dir */, shot, (I32(shot + 0x25) + I32(shot + 0x82)), (I32(shot + 0x31) + I32(shot + 0x86)));
            I16(shot + 0x79) = (to - 1);
            I16(shot + 0x7B) = 1;
        } else {
            I16(shot + 0x7B)--;
        }
        U8(shot + 0x7F) = (I32((0x90BDA + (uint32_t)(I16(shot + 0x79)) * 0xC) + 0x8) & 0x80);
        I32(shot + 0x25) += I32(shot + 0x82);
        I32(shot + 0x31) += I32(shot + 0x86);
        CALL(0x121E9 /* object_set_frame */, shot, (0x288370 + (uint32_t)(((I32((0x90BDA + (uint32_t)(I16(shot + 0x79)) * 0xC) + 0x8) & 0xF) + 61)) * 0x58));
        if (!((int16_t)CALL(0x1BBB5 /* sprite_list_2 */, I32(0x29F214), I32(0x29F204), shot, U32(shot + 0x1D)))) {
            U16(shot + 0x1B) = 0;
        }
    } else {
        if ((int32_t)(U16(shot + 0x1B) >> 7 & 0x1) && (int32_t)(U16(shot + 0x1B) >> 4 & 0x1)) {
            if (I16(shot + 0x7D) < (int16_t)(6)) {
                U32(shot + 0x1D) = (0x288370 + (uint32_t)(((I16(shot + 0x7D) >> 1) + 6)) * 0x58);
                I16(shot + 0x7D)++;
                CALL(0x121E9 /* object_set_frame */, shot, U32(shot + 0x1D));
                (int16_t)CALL(0x1BC11 /* sprite_list_3 */, I32(0x29F214), I32(0x29F204), shot, U32(shot + 0x1D));
            } else {
                U16(shot + 0x1B) = 0;
            }
        }
    }
    return 0;
}

uint32_t e_torpedo_charged_update(uint32_t shot)
{
    int32_t i = 0;
    int32_t n = 0;
    int32_t turn = 0;
    int32_t to = 0;
    if (((!((int32_t)(U16(shot + 0x1B) >> 7 & 0x1))) && (shot == 0x2AFAAC)) && (I32(0x29EBFC) > 0)) {
        U16(0x2AFAC7) |= 0xC8;
        I16(0x2AFB27) = 6;
        I32(0x2AFADD) = I32(0x2AFEB4);
        I32(0x2AFB32) = (-4);
        COPY(0x2AFB2B, 0x2AFEE6, 0x1);
        if ((int32_t)(U8(0x2AFB2B) >> 7 & 0x1)) {
            I32(0x2AFAD1) = (I32(0x2AFEB0) - 10);
            I32(0x2AFB2E) = (-2);
            I16(0x2AFB25) = 5;
        } else {
            I32(0x2AFAD1) = (I32(0x2AFEB0) + 10);
            I32(0x2AFB2E) = 2;
            I16(0x2AFB25) = 3;
        }
        I16(0x2AFAC3) = 2;
        CALL(0x121E9 /* object_set_frame */, 0x2AFAAC, (0x288370 + (uint32_t)(((I32((0x90BDA + (uint32_t)(I16(0x2AFB25)) * 0xC) + 0x8) & 0xF) + 70)) * 0x58));
        U16(0x2AFB86) |= 0x88;
        I16(0x2AFBE6) = 6;
        I32(0x2AFB9C) = I32(0x2AFEB4);
        I32(0x2AFBF1) = (-2);
        COPY(0x2AFBEA, 0x2AFEE6, 0x1);
        if ((int32_t)(U8(0x2AFBEA) >> 7 & 0x1)) {
            I32(0x2AFB90) = (I32(0x2AFEB0) - 10);
            I32(0x2AFBED) = (-4);
            I16(0x2AFBE4) = 7;
        } else {
            I32(0x2AFB90) = (I32(0x2AFEB0) + 10);
            I32(0x2AFBED) = 4;
            I16(0x2AFBE4) = 1;
        }
        I16(0x2AFB82) = 2;
        CALL(0x121E9 /* object_set_frame */, 0x2AFB6B, (0x288370 + (uint32_t)(((I32((0x90BDA + (uint32_t)(I16(0x2AFBE4)) * 0xC) + 0x8) & 0xF) + 70)) * 0x58));
        U16(0x2AFC45) |= 0x88;
        I16(0x2AFCA5) = 6;
        I32(0x2AFC5B) = I32(0x2AFEB4);
        I32(0x2AFCB0) = 0;
        COPY(0x2AFCA9, 0x2AFEE6, 0x1);
        if ((int32_t)(U8(0x2AFCA9) >> 7 & 0x1)) {
            I32(0x2AFC4F) = (I32(0x2AFEB0) - 10);
            I32(0x2AFCAC) = (-5);
            I16(0x2AFCA3) = 8;
        } else {
            I32(0x2AFC4F) = (I32(0x2AFEB0) + 10);
            I32(0x2AFCAC) = 5;
            I16(0x2AFCA3) = 0;
        }
        I16(0x2AFC41) = 2;
        CALL(0x121E9 /* object_set_frame */, 0x2AFC2A, (0x288370 + (uint32_t)(((I32((0x90BDA + (uint32_t)(I16(0x2AFCA3)) * 0xC) + 0x8) & 0xF) + 70)) * 0x58));
        U16(0x2AFD04) |= 0x88;
        I16(0x2AFD64) = 6;
        I32(0x2AFD1A) = I32(0x2AFEB4);
        I32(0x2AFD6F) = 2;
        COPY(0x2AFD68, 0x2AFEE6, 0x1);
        if ((int32_t)(U8(0x2AFD68) >> 7 & 0x1)) {
            I32(0x2AFD0E) = (I32(0x2AFEB0) - 10);
            I32(0x2AFD6B) = (-4);
            I16(0x2AFD62) = 9;
        } else {
            I32(0x2AFD0E) = (I32(0x2AFEB0) + 10);
            I32(0x2AFD6B) = 4;
            I16(0x2AFD62) = 15;
        }
        I16(0x2AFD00) = 2;
        CALL(0x121E9 /* object_set_frame */, 0x2AFCE9, (0x288370 + (uint32_t)(((I32((0x90BDA + (uint32_t)(I16(0x2AFD62)) * 0xC) + 0x8) & 0xF) + 70)) * 0x58));
        U16(0x2AFDC3) |= 0x88;
        I16(0x2AFE23) = 6;
        I32(0x2AFDD9) = I32(0x2AFEB4);
        I32(0x2AFE2E) = 4;
        COPY(0x2AFE27, 0x2AFEE6, 0x1);
        if ((int32_t)(U8(0x2AFE27) >> 7 & 0x1)) {
            I32(0x2AFDCD) = (I32(0x2AFEB0) - 10);
            I32(0x2AFE2A) = (-2);
            I16(0x2AFE21) = 11;
        } else {
            I32(0x2AFDCD) = (I32(0x2AFEB0) + 10);
            I32(0x2AFE2A) = 2;
            I16(0x2AFE21) = 13;
        }
        I16(0x2AFDBF) = 2;
        CALL(0x121E9 /* object_set_frame */, 0x2AFDA8, (0x288370 + (uint32_t)(((I32((0x90BDA + (uint32_t)(I16(0x2AFE21)) * 0xC) + 0x8) & 0xF) + 70)) * 0x58));
        I32(0x29EBFC) -= 3;
        if (I32(0x29EBFC) < 0) {
            I32(0x29EBFC) = 0;
        }
        (int32_t)e_sound_play(2);
    }
    if ((int32_t)(U16(shot + 0x1B) >> 7 & 0x1)) {
        for (i = 0; i < 5; i++) {
            if ((int32_t)(U16((0x2AFAAC + (uint32_t)(i) * 0xBF) + 0x1B) >> 3 & 0x1)) {
                if ((int16_t)e_object_take_shots((0x2AFAAC + (uint32_t)(i) * 0xBF), 16)) {
                    BITS16((0x2AFAAC + (uint32_t)(i) * 0xBF) + 0x1B, 3, 0x1, 0);
                    CALL(0x230B0 /* object_spawn */, (0x2AFAAC + (uint32_t)(i) * 0xBF), 8);
                    I32(0x2B1F38) = (-1);
                }
                if (!(I32(0x29F248) & 1)) {
                    I32(0x2AF953) = I32((0x2AFAAC + (uint32_t)(i) * 0xBF) + 0x25);
                    I32(0x2AF95F) = I32((0x2AFAAC + (uint32_t)(i) * 0xBF) + 0x31);
                    COPY(0x2AF9AD, (0x2AFAAC + (uint32_t)(i) * 0xBF) + 0x7F, 0x1);
                    I32(0x2AF9D0) = 0;
                    I32(0x2AF9D4) = 0;
                    CALL(0x230B0 /* object_spawn */, 0x2AF92E, 0x2E);
                }
                if (I16((0x2AFAAC + (uint32_t)(i) * 0xBF) + 0x7B) == (int16_t)(0)) {
                    if (I32(0x2B1F38) >= 0) {
                        to = (int16_t)CALL(0x22ADF /* object_aim_dir */, (0x2AFAAC + (uint32_t)(i) * 0xBF), I32((0x29F266 + (uint32_t)(I32(0x2B1F38)) * 0xBF) + 0x25), I32((0x29F266 + (uint32_t)(I32(0x2B1F38)) * 0xBF) + 0x31));
                        turn = (((to + 7) - I16((0x2AFAAC + (uint32_t)(i) * 0xBF) + 0x79)) & 0xF);
                    } else {
                        turn = 8;
                    }
                    if (turn < 6) {
                        I32((0x2AFAAC + (uint32_t)(i) * 0xBF) + 0x82) += I32(0x90BDA + (uint32_t)(((I16((0x2AFAAC + (uint32_t)(i) * 0xBF) + 0x79) - 5) & 0xF)) * 0xC);
                        I32((0x2AFAAC + (uint32_t)(i) * 0xBF) + 0x86) += I32((0x90BDA + (uint32_t)(((I16((0x2AFAAC + (uint32_t)(i) * 0xBF) + 0x79) - 5) & 0xF)) * 0xC) + 0x4);
                    } else {
                        if (turn < 8) {
                            I32((0x2AFAAC + (uint32_t)(i) * 0xBF) + 0x82) += I32(0x90BDA + (uint32_t)(((I16((0x2AFAAC + (uint32_t)(i) * 0xBF) + 0x79) - 2) & 0xF)) * 0xC);
                            I32((0x2AFAAC + (uint32_t)(i) * 0xBF) + 0x86) += I32((0x90BDA + (uint32_t)(((I16((0x2AFAAC + (uint32_t)(i) * 0xBF) + 0x79) - 2) & 0xF)) * 0xC) + 0x4);
                        } else {
                            if (turn > 10) {
                                I32((0x2AFAAC + (uint32_t)(i) * 0xBF) + 0x82) += I32(0x90BDA + (uint32_t)(((I16((0x2AFAAC + (uint32_t)(i) * 0xBF) + 0x79) + 5) & 0xF)) * 0xC);
                                I32((0x2AFAAC + (uint32_t)(i) * 0xBF) + 0x86) += I32((0x90BDA + (uint32_t)(((I16((0x2AFAAC + (uint32_t)(i) * 0xBF) + 0x79) + 5) & 0xF)) * 0xC) + 0x4);
                            } else {
                                if (turn > 8) {
                                    I32((0x2AFAAC + (uint32_t)(i) * 0xBF) + 0x82) += I32(0x90BDA + (uint32_t)(((I16((0x2AFAAC + (uint32_t)(i) * 0xBF) + 0x79) + 2) & 0xF)) * 0xC);
                                    I32((0x2AFAAC + (uint32_t)(i) * 0xBF) + 0x86) += I32((0x90BDA + (uint32_t)(((I16((0x2AFAAC + (uint32_t)(i) * 0xBF) + 0x79) + 2) & 0xF)) * 0xC) + 0x4);
                                } else {
                                    I32((0x2AFAAC + (uint32_t)(i) * 0xBF) + 0x82) += I32(0x90BDA + (uint32_t)(I16((0x2AFAAC + (uint32_t)(i) * 0xBF) + 0x79)) * 0xC);
                                    I32((0x2AFAAC + (uint32_t)(i) * 0xBF) + 0x86) += I32((0x90BDA + (uint32_t)(I16((0x2AFAAC + (uint32_t)(i) * 0xBF) + 0x79)) * 0xC) + 0x4);
                                }
                            }
                        }
                    }
                    if (I32((0x2AFAAC + (uint32_t)(i) * 0xBF) + 0x82) < (-8)) {
                        I32((0x2AFAAC + (uint32_t)(i) * 0xBF) + 0x82) = (-8);
                    } else {
                        if (I32((0x2AFAAC + (uint32_t)(i) * 0xBF) + 0x82) > 8) {
                            I32((0x2AFAAC + (uint32_t)(i) * 0xBF) + 0x82) = 8;
                        }
                    }
                    if (I32((0x2AFAAC + (uint32_t)(i) * 0xBF) + 0x86) < (-8)) {
                        I32((0x2AFAAC + (uint32_t)(i) * 0xBF) + 0x86) = (-8);
                    } else {
                        if (I32((0x2AFAAC + (uint32_t)(i) * 0xBF) + 0x86) > 8) {
                            I32((0x2AFAAC + (uint32_t)(i) * 0xBF) + 0x86) = 8;
                        }
                    }
                    to = (int16_t)CALL(0x22ADF /* object_aim_dir */, (0x2AFAAC + (uint32_t)(i) * 0xBF), (I32((0x2AFAAC + (uint32_t)(i) * 0xBF) + 0x25) + I32((0x2AFAAC + (uint32_t)(i) * 0xBF) + 0x82)), (I32((0x2AFAAC + (uint32_t)(i) * 0xBF) + 0x31) + I32((0x2AFAAC + (uint32_t)(i) * 0xBF) + 0x86)));
                    I16((0x2AFAAC + (uint32_t)(i) * 0xBF) + 0x79) = (to - 1);
                    I16((0x2AFAAC + (uint32_t)(i) * 0xBF) + 0x7B) = 3;
                } else {
                    I16((0x2AFAAC + (uint32_t)(i) * 0xBF) + 0x7B)--;
                }
                U8((0x2AFAAC + (uint32_t)(i) * 0xBF) + 0x7F) = (I32((0x90BDA + (uint32_t)(I16((0x2AFAAC + (uint32_t)(i) * 0xBF) + 0x79)) * 0xC) + 0x8) & 0x80);
                I32((0x2AFAAC + (uint32_t)(i) * 0xBF) + 0x25) += I32((0x2AFAAC + (uint32_t)(i) * 0xBF) + 0x82);
                I32((0x2AFAAC + (uint32_t)(i) * 0xBF) + 0x31) += I32((0x2AFAAC + (uint32_t)(i) * 0xBF) + 0x86);
                CALL(0x121E9 /* object_set_frame */, (0x2AFAAC + (uint32_t)(i) * 0xBF), (0x288370 + (uint32_t)(((I32((0x90BDA + (uint32_t)(I16((0x2AFAAC + (uint32_t)(i) * 0xBF) + 0x79)) * 0xC) + 0x8) & 0xF) + 70)) * 0x58));
            }
        }
        n = 0;
        for (i = 0; i < 5; i++) {
            if ((int32_t)(U16((0x2AFAAC + (uint32_t)(i) * 0xBF) + 0x1B) >> 3 & 0x1) && (int16_t)CALL(0x1BBB5 /* sprite_list_2 */, I32(0x29F214), I32(0x29F204), (0x2AFAAC + (uint32_t)(i) * 0xBF), U32((0x2AFAAC + (uint32_t)(i) * 0xBF) + 0x1D))) {
                n++;
            }
        }
        if (!n) {
            U16(0x2AFAC7) = 0;
            U16(0x2AFAC5) = 0;
            U16(0x2AFB86) = 0;
            U16(0x2AFB84) = 0;
            U16(0x2AFC45) = 0;
            U16(0x2AFC43) = 0;
            U16(0x2AFD04) = 0;
            U16(0x2AFD02) = 0;
            U16(0x2AFDC3) = 0;
            U16(0x2AFDC1) = 0;
        }
    }
    return 0;
}

uint32_t e_sting_update(uint32_t shot)
{
    int32_t i = 0;
    int32_t n = 0;
    uint32_t first = 0;
    if (((!((int32_t)(U16(shot + 0x1B) >> 7 & 0x1))) && (shot == 0x2AFAAC)) && (I32(0x29EC00) > 0)) {
        U16(0x2AFAC7) = 0;
        U16(0x2AFAC7) |= 0xC8;
        I32(0x2AFADD) = I32(0x2AFEB4);
        I32(0x2AFAD1) = I32(0x2AFEB0);
        COPY(0x2AFB2B, 0x2AFEE6, 0x1);
        I16(0x2AFAC3) = 2;
        I16(0x2AFB27) = 0;
        CALL(0x121E9 /* object_set_frame */, 0x2AFAAC, 0x289A20);
        U16(0x2AFB86) = 0;
        U16(0x2AFB86) |= 0x88;
        I32(0x2AFB90) = I32(0x2AFAF5);
        I32(0x2AFB9C) = I32(0x2AFAF9);
        COPY(0x2AFBEA, 0x2AFB2B, 0x1);
        I16(0x2AFBE6) = 0;
        CALL(0x121E9 /* object_set_frame */, 0x2AFB6B, 0x289868);
        U16(0x2AFC45) = 0;
        I32(0x2AFC4F) = I32(0x2AFAF5);
        I32(0x2AFC5B) = I32(0x2AFAF9);
        COPY(0x2AFCA9, 0x2AFB2B, 0x1);
        if ((int32_t)(U8(0x2AFCA9) >> 7 & 0x1)) {
            I32(0x2AFCAC) = (-10);
        } else {
            I32(0x2AFCAC) = 10;
        }
        I32(0x2AFCB0) = (-5);
        I16(0x2AFC41) = 2;
        CALL(0x121E9 /* object_set_frame */, 0x2AFC2A, 0x289A78);
        U16(0x2AFD04) = 0;
        I32(0x2AFD0E) = I32(0x2AFAF5);
        I32(0x2AFD1A) = I32(0x2AFAF9);
        COPY(0x2AFD68, 0x2AFB2B, 0x1);
        if ((int32_t)(U8(0x2AFD68) >> 7 & 0x1)) {
            I32(0x2AFD6B) = (-12);
        } else {
            I32(0x2AFD6B) = 12;
        }
        I32(0x2AFD6F) = 0;
        I16(0x2AFD00) = 2;
        CALL(0x121E9 /* object_set_frame */, 0x2AFCE9, 0x289A20);
        U16(0x2AFDC3) = 0;
        I32(0x2AFDCD) = I32(0x2AFAF5);
        I32(0x2AFDD9) = I32(0x2AFAF9);
        COPY(0x2AFE27, 0x2AFB2B, 0x1);
        if ((int32_t)(U8(0x2AFE27) >> 7 & 0x1)) {
            I32(0x2AFE2A) = (-10);
        } else {
            I32(0x2AFE2A) = 10;
        }
        I32(0x2AFE2E) = 5;
        I16(0x2AFDBF) = 2;
        CALL(0x121E9 /* object_set_frame */, 0x2AFDA8, 0x289AD0);
        I8(0x90C9B)++;
        if (I8(0x90C9B) > (int8_t)(1)) {
            I8(0x90C9B) = 0;
            I32(0x29EC00)--;
        }
        (int32_t)e_sound_play(0xD);
    }
    if (((int32_t)(U16(0x2AFAC7) >> 7 & 0x1) && (!((int32_t)(U16(0x2AFAC7) >> 4 & 0x1)))) && (I16(0x2AFB27) < (int16_t)(8))) {
        I32(0x2AFAD1) += ((int32_t)(U8(0x2AFB2B) >> 7 & 0x1) ? (-1) : 1);
        CALL(0x121E9 /* object_set_frame */, 0x2AFAAC, 0x289A20);
        I16(0x2AFB27)++;
        if (I16(0x2AFB27) > (int16_t)(7)) {
            BITS16(0x2AFAC7, 3, 0x1, 0);
            U16(0x2AFC45) |= 0x88;
            U16(0x2AFD04) |= 0x88;
            U16(0x2AFDC3) |= 0x88;
        } else {
            if ((int16_t)e_object_take_shots(0x2AFAAC, 8)) {
                U16(0x2AFB86) = 0;
                U16(0x2AFC45) = 0;
                U16(0x2AFD04) = 0;
                U16(0x2AFDC3) = 0;
                BITS16(0x2AFAC7, 4, 0x1, 1);
                I16(0x2AFB29) = 0;
            }
        }
        if ((int32_t)(U16(0x2AFAC7) >> 3 & 0x1)) {
            (int16_t)CALL(0x1BBB5 /* sprite_list_2 */, I32(0x29F214), I32(0x29F204), 0x2AFAAC, U32(0x2AFAC9));
        }
    } else {
        if ((int32_t)(U16(0x2AFAC7) >> 7 & 0x1) && (int32_t)(U16(0x2AFAC7) >> 4 & 0x1)) {
            if (I16(0x2AFB29) < (int16_t)(6)) {
                first = 0x2AFAAC;
                U32(0x2AFAC9) = (0x288370 + (uint32_t)(((I16(0x2AFB29) >> 1) + 6)) * 0x58);
                I16(0x2AFB29)++;
                CALL(0x121E9 /* object_set_frame */, first, U32(0x2AFAC9));
                (int16_t)CALL(0x1BC11 /* sprite_list_3 */, I32(0x29F214), I32(0x29F204), 0x2AFAAC, U32(0x2AFAC9));
            } else {
                U16(0x2AFAC7) = 0;
            }
        }
    }
    if ((int32_t)(U16(0x2AFB86) >> 7 & 0x1)) {
        CALL(0x121E9 /* object_set_frame */, 0x2AFB6B, (0x288370 + (uint32_t)(((((I16(0x2AFBE6) < (int16_t)(10)) ? I16(0x2AFBE6) : (17 - I16(0x2AFBE6))) >> 1) + 61)) * 0x58));
        I16(0x2AFBE6)++;
        if (I16(0x2AFBE6) > (int16_t)(17)) {
            U16(0x2AFB86) = 0;
        }
        if ((int32_t)(U16(0x2AFB86) >> 3 & 0x1)) {
            (int16_t)CALL(0x1BBB5 /* sprite_list_2 */, I32(0x29F214), I32(0x29F204), 0x2AFB6B, U32(0x2AFB88));
        }
    }
    for (i = 2; i < 5; i++) {
        if ((int32_t)(U16((0x2AFAAC + (uint32_t)(i) * 0xBF) + 0x1B) >> 7 & 0x1) && (!((int32_t)(U16((0x2AFAAC + (uint32_t)(i) * 0xBF) + 0x1B) >> 4 & 0x1)))) {
            I32((0x2AFAAC + (uint32_t)(i) * 0xBF) + 0x25) += I32((0x2AFAAC + (uint32_t)(i) * 0xBF) + 0x82);
            I32((0x2AFAAC + (uint32_t)(i) * 0xBF) + 0x31) += I32((0x2AFAAC + (uint32_t)(i) * 0xBF) + 0x86);
            CALL(0x121E9 /* object_set_frame */, (0x2AFAAC + (uint32_t)(i) * 0xBF), U32((0x2AFAAC + (uint32_t)(i) * 0xBF) + 0x1D));
            if ((int16_t)e_object_take_shots((0x2AFAAC + (uint32_t)(i) * 0xBF), 8)) {
                BITS16((0x2AFAAC + (uint32_t)(i) * 0xBF) + 0x1B, 4, 0x1, 1);
                I16((0x2AFAAC + (uint32_t)(i) * 0xBF) + 0x7D) = 0;
            }
            if (!((int16_t)CALL(0x1BBB5 /* sprite_list_2 */, I32(0x29F214), I32(0x29F204), (0x2AFAAC + (uint32_t)(i) * 0xBF), U32((0x2AFAAC + (uint32_t)(i) * 0xBF) + 0x1D)))) {
                U16((0x2AFAAC + (uint32_t)(i) * 0xBF) + 0x1B) = 0;
            }
        } else {
            if ((int32_t)(U16((0x2AFAAC + (uint32_t)(i) * 0xBF) + 0x1B) >> 7 & 0x1) && (int32_t)(U16((0x2AFAAC + (uint32_t)(i) * 0xBF) + 0x1B) >> 4 & 0x1)) {
                if (I16((0x2AFAAC + (uint32_t)(i) * 0xBF) + 0x7D) < (int16_t)(6)) {
                    U32((0x2AFAAC + (uint32_t)(i) * 0xBF) + 0x1D) = (0x288370 + (uint32_t)(((I16((0x2AFAAC + (uint32_t)(i) * 0xBF) + 0x7D) >> 1) + 6)) * 0x58);
                    I16((0x2AFAAC + (uint32_t)(i) * 0xBF) + 0x7D)++;
                    CALL(0x121E9 /* object_set_frame */, (0x2AFAAC + (uint32_t)(i) * 0xBF), U32((0x2AFAAC + (uint32_t)(i) * 0xBF) + 0x1D));
                    (int16_t)CALL(0x1BC11 /* sprite_list_3 */, I32(0x29F214), I32(0x29F204), (0x2AFAAC + (uint32_t)(i) * 0xBF), U32((0x2AFAAC + (uint32_t)(i) * 0xBF) + 0x1D));
                } else {
                    U16((0x2AFAAC + (uint32_t)(i) * 0xBF) + 0x1B) = 0;
                }
            }
        }
    }
    n = 0;
    for (i = 0; i < 5; i++) {
        if ((int32_t)(U16((0x2AFAAC + (uint32_t)(i) * 0xBF) + 0x1B) >> 3 & 0x1)) {
            n++;
        }
    }
    if (!n) {
        U16(0x2AFAC7) = 0;
        U16(0x2AFB86) = 0;
        U16(0x2AFC45) = 0;
        U16(0x2AFD04) = 0;
        U16(0x2AFDC3) = 0;
    }
    return 0;
}

uint32_t e_sting_charged_update(uint32_t shot)
{
    if ((!((int32_t)(U16(0x2AFE82) >> 8 & 0x1))) && (I32(0x29EC00) > 0)) {
        BITS16(0x2AFE82, 8, 0x1, 1);
        U32(0x29F250) = 0;
        I32(0x29EC00) -= 4;
        if (I32(0x29EC00) < 0) {
            I32(0x29EC00) = 0;
        }
        (int32_t)e_sound_play(7);
    }
    return 0;
}

uint32_t e_shield_update(uint32_t shot)
{
    int16_t touch = 0;
    int16_t hit = 0;
    if (((!((int32_t)(U16(shot + 0x1B) >> 7 & 0x1))) && (shot == 0x2AFAAC)) && (I32(0x29EC04) > 0)) {
        U16(shot + 0x1B) |= 0xC8;
        I32(shot + 0x31) = I32(0x2AFEB4);
        I32(shot + 0x25) = I32(0x2AFEB0);
        COPY(shot + 0x7F, 0x2AFEE6, 0x1);
        I32(shot + 0x86) = 0;
        I32(shot + 0x82) = 0;
        I16(shot + 0x7D) = 2;
        I16(shot + 0x7B) = 0;
        I16(shot + 0x17) = 2;
        I32(shot + 0xA2) = 0;
        CALL(0x121E9 /* object_set_frame */, shot, 0x289868);
        I32(0x29EC04)--;
        (int32_t)e_sound_play(6);
    }
    I32(0x29F234) = (-10);
    I32(0x29F25C) = 10;
    if ((int32_t)(U16(shot + 0x1B) >> 7 & 0x1) && (I16(shot + 0x7D) > (int16_t)(0))) {
        if ((--I16(shot + 0x7D)) == (int16_t)(0)) {
            CALL(0x121E9 /* object_set_frame */, shot, 0x2898C0);
            if (!(I32(0x29F1B8) & 0x20)) {
                I32(0x29F244) = 0;
                I32(0x29F240) = ((int32_t)(U8(shot + 0x7F) >> 7 & 0x1) ? (-1) : 1);
                (int16_t)CALL(0x35F87 /* layer_render */, shot, 1, 1);
                I32(shot + 0x25) += I32(0x29F240);
                I32(shot + 0x31) += I32(0x29F244);
                CALL(0x121E9 /* object_set_frame */, shot, 0x2898C0);
            }
        }
        if (!((int16_t)CALL(0x1BBB5 /* sprite_list_2 */, I32(0x29F214), I32(0x29F204), shot, U32(shot + 0x1D)))) {
            U16(shot + 0x1B) = 0;
        }
    } else {
        if ((int32_t)(U16(shot + 0x1B) >> 7 & 0x1)) {
            I32(0x29F244) = 0;
            I32(0x29F240) = ((int32_t)(U8(shot + 0x7F) >> 7 & 0x1) ? (-4) : 4);
            if (!(I32(0x29F1B8) & 0x20)) {
                touch = (int16_t)CALL(0x35F87 /* layer_render */, shot, 1, 1);
            } else {
                touch = 0;
            }
            I32(shot + 0x25) += I32(0x29F240);
            I32(shot + 0x31) += I32(0x29F244);
            if ((int32_t)(U8(shot + 0x7F) >> 7 & 0x1)) {
                if ((int16_t)(touch & 8)) {
                    U8(shot + 0x7F) = 0;
                    I32(shot + 0xA2)++;
                }
            } else {
                if ((int16_t)(touch & 0x10)) {
                    U8(shot + 0x7F) = 0x80;
                    I32(shot + 0xA2)++;
                }
            }
            CALL(0x121E9 /* object_set_frame */, shot, (0x288370 + (uint32_t)(((I16(shot + 0x7B) >> 1) + 62)) * 0x58));
            I16(shot + 0x7B)++;
            if (I16(shot + 0x7B) > (int16_t)(7)) {
                I16(shot + 0x7B) = 0;
            }
            hit = (int16_t)e_object_take_shots(shot, 9);
            if ((hit < 0) || (hit == (int16_t)(1))) {
                U16(shot + 0x1B) = 0;
                CALL(0x230B0 /* object_spawn */, shot, 8);
            }
            if (!((int16_t)CALL(0x1BBB5 /* sprite_list_2 */, I32(0x29F214), I32(0x29F204), shot, U32(shot + 0x1D)))) {
                U16(shot + 0x1B) = 0;
            }
            if ((int32_t)(U16(shot + 0x1B) >> 7 & 0x1) && (I32(shot + 0xA2) > 1)) {
                U16(shot + 0x1B) = 0;
                CALL(0x230B0 /* object_spawn */, shot, 0);
            }
        }
    }
    return 0;
}

uint32_t e_shield_sound_end(uint32_t p0)
{
    int32_t sample = (int32_t)p0;
    if ((((I16(0x82ABC) && (I32(0x90BD6) < 8)) && (I32(0x29F19C) == 3)) && (int32_t)(U16(0x2AFAC7) >> 7 & 0x1)) && (I32(0x2AFAAC) == 15)) {
        e_sound_replay(sample, 8, 0x1F679);
    } else {
        I32(0x90BD6) = 8;
    }
    return 0;
}

uint32_t e_shield_charged_update(uint32_t shot)
{
    int16_t hit = 0;
    if (((!((int32_t)(U16(shot + 0x1B) >> 7 & 0x1))) && (shot == 0x2AFAAC)) && (I32(0x29EC04) > 0)) {
        U16(shot + 0x1B) |= 0xC8;
        I32(shot + 0x25) = I32(0x2AFE8C);
        I32(shot + 0x31) = I32(0x2AFE98);
        U8(shot + 0x7F) = 0;
        I16(shot + 0x7D) = 0;
        I16(shot + 0x7B) = 0;
        I16(shot + 0x17) = 12;
        CALL(0x121E9 /* object_set_frame */, shot, 0x289A20);
        I32(0x29EC04) -= 2;
        if (I32(0x29EC04) < 0) {
            I32(0x29EC04) = 0;
        }
        I16(0x90BD4) = 1;
    }
    if ((int32_t)(U16(shot + 0x1B) >> 7 & 0x1) && (I16(shot + 0x7D) < (int16_t)(30))) {
        I32(shot + 0x25) = I32(0x2AFE8C);
        I32(shot + 0x31) = I32(0x2AFE98);
        ({ uint32_t t1 = (0x288370 + (uint32_t)((I32(0x90C9C + (uint32_t)(((I16(shot + 0x7D)++) >> 1)) * 0x4) + 66)) * 0x58); uint32_t t2 = shot; CALL(0x121E9 /* object_set_frame */, t2, t1); });
        if (!((int16_t)CALL(0x1BBB5 /* sprite_list_2 */, I32(0x29F214), I32(0x29F204), shot, U32(shot + 0x1D)))) {
            U16(shot + 0x1B) = 0;
        }
    } else {
        if ((int32_t)(U16(shot + 0x1B) >> 7 & 0x1) && (!((int32_t)(U16(shot + 0x1B) >> 4 & 0x1)))) {
            I32(shot + 0x25) = I32(0x2AFE8C);
            I32(shot + 0x31) = I32(0x2AFE98);
            CALL(0x121E9 /* object_set_frame */, shot, (0x288370 + (uint32_t)(((I16(shot + 0x7B) >> 1) + 76)) * 0x58));
            I16(shot + 0x7B)++;
            if (I16(shot + 0x7B) > (int16_t)(9)) {
                I16(shot + 0x7B) = 0;
            }
            hit = (int16_t)e_object_take_shots(shot, 18);
            if ((hit < 0) || (hit == (int16_t)(1))) {
                BITS16(shot + 0x1B, 4, 0x1, 1);
                I16(shot + 0x7B) = 5;
            }
            if (!(I32(0x82ACB) & 1)) {
                if (!((int16_t)CALL(0x1BBB5 /* sprite_list_2 */, I32(0x29F214), I32(0x29F204), shot, U32(shot + 0x1D)))) {
                    U16(shot + 0x1B) = 0;
                }
            }
            if (I16(0x90BD4) && (I32(0x90BD6) >= 8)) {
                ({ int32_t t3 = (int32_t)e_sound_play_then(7, 0x1F679); I32(0x90BD6) = t3; });
            } else {
                if ((!(I16(0x90BD4))) && (I32(0x90BD6) < 8)) {
                    e_sound_stop(I32(0x90BD6));
                    I32(0x90BD6) = 8;
                }
            }
        } else {
            if ((int32_t)(U16(shot + 0x1B) >> 7 & 0x1) && (int32_t)(U16(shot + 0x1B) >> 4 & 0x1)) {
                I16(0x90BD4) = 0;
                CALL(0x121E9 /* object_set_frame */, shot, (0x288370 + (uint32_t)((I32(0x90C9C + (uint32_t)((I16(shot + 0x7B) >> 1)) * 0x4) + 66)) * 0x58));
                if (I16(shot + 0x7B) > (int16_t)(0)) {
                    I16(shot + 0x7B)--;
                } else {
                    U16(shot + 0x1B) = 0;
                }
                if (!((int16_t)CALL(0x1BBB5 /* sprite_list_2 */, I32(0x29F214), I32(0x29F204), shot, U32(shot + 0x1D)))) {
                    U16(shot + 0x1B) = 0;
                }
            }
        }
    }
    return 0;
}

uint32_t e_fire_update(uint32_t shot)
{
    if ((!((int32_t)(U16(shot + 0x1B) >> 7 & 0x1))) && (I32(0x29EC08) > 0)) {
        U16(shot + 0x1B) |= 0xC8;
        I32(shot + 0x31) = I32(0x2AFEB4);
        I32(shot + 0x25) = I32(0x2AFEB0);
        COPY(shot + 0x7F, 0x2AFEE6, 0x1);
        I16(shot + 0x7B) = 0;
        I16(shot + 0x17) = 2;
        CALL(0x121E9 /* object_set_frame */, shot, 0x289868);
        I8(0x90CD8)++;
        if (I8(0x90CD8) > (int8_t)(11)) {
            I8(0x90CD8) = 0;
            I32(0x29EC08)--;
            (int32_t)e_sound_play(9);
        }
        if ((int32_t)((CALL(0x3622E /* map_attr_at */, I32(shot + 0x25), I32(shot + 0x35), 1) >> 12) & 0x1)) {
            U16(shot + 0x1B) = 0;
            CALL(0x230B0 /* object_spawn */, shot, 0x45);
        }
    }
    if ((int32_t)(U16(shot + 0x1B) >> 7 & 0x1)) {
        if ((int16_t)e_object_take_shots(shot, 10)) {
            U16(shot + 0x1B) = 0;
            CALL(0x230B0 /* object_spawn */, shot, 0x45);
        }
        if (I16(shot + 0x7B) < (int16_t)(4)) {
            CALL(0x121E9 /* object_set_frame */, shot, (0x288370 + (uint32_t)(((I16(shot + 0x7B) & 1) + 61)) * 0x58));
        } else {
            CALL(0x121E9 /* object_set_frame */, shot, 0x289918);
        }
        (int16_t)CALL(0x1BBB5 /* sprite_list_2 */, I32(0x29F214), I32(0x29F204), shot, U32(shot + 0x1D));
        I32(shot + 0x25) += ((int32_t)(U8(shot + 0x7F) >> 7 & 0x1) ? (-10) : 10);
        I16(shot + 0x7B)++;
        if ((I16(shot + 0x7B) > (int16_t)(4)) || (int32_t)((CALL(0x3622E /* map_attr_at */, I32(shot + 0x25), I32(shot + 0x35), 1) >> 12) & 0x1)) {
            U16(shot + 0x1B) = 0;
            CALL(0x230B0 /* object_spawn */, shot, 0x45);
        }
    }
    return 0;
}

uint32_t e_fire_charged_update(uint32_t shot)
{
    uint32_t at = LOCALS(0x4);
    int32_t i = 0;
    int32_t n = 0;
    uint32_t next = 0;
    if (((!((int32_t)(U16(shot + 0x1B) >> 7 & 0x1))) && (shot == 0x2AFAAC)) && (I32(0x29EC08) > 0)) {
        U16(shot + 0x1B) |= 0xC8;
        U16(shot + 0x19) = 0;
        I32(shot + 0x31) = I32(0x2AFEB4);
        I32(shot + 0x25) = I32(0x2AFEB0);
        COPY(shot + 0x7F, 0x2AFEE6, 0x1);
        I32(shot + 0x86) = 0;
        I32(shot + 0x82) = 0;
        I32(shot + 0xA2) = ((int32_t)(U8(shot + 0x7F) >> 7 & 0x1) ? (-2) : 2);
        I16(shot + 0x7B) = 0;
        I16(shot + 0x17) = 8;
        CALL(0x121E9 /* object_set_frame */, shot, 0x289B28);
        U16(0x2AFB86) = 0x80;
        U16(0x2AFC45) = 0x80;
        U16(0x2AFD04) = 0x80;
        U16(0x2AFDC3) = 0x80;
        I32(0x29EC08) -= 3;
        if (I32(0x29EC08) < 0) {
            I32(0x29EC08) = 0;
        }
    } else {
        if ((int32_t)(U16(shot + 0x1B) >> 7 & 0x1)) {
            for (i = 0; i < 5; i++) {
                if ((int32_t)(U16((0x2AFAAC + (uint32_t)(i) * 0xBF) + 0x1B) >> 3 & 0x1)) {
                    if (I16((0x2AFAAC + (uint32_t)(i) * 0xBF) + 0x7B) < (int16_t)(4)) {
                        I32(0x29F234) = (-15);
                        I32(0x29F25C) = 15;
                        I32(0x29F258) = 15;
                        I32(0x29F244) = 0;
                        I32(0x29F240) = I32((0x2AFAAC + (uint32_t)(i) * 0xBF) + 0xA2);
                        I32((0x2AFAAC + (uint32_t)(i) * 0xBF) + 0x82) = 0;
                        ({ int16_t t1 = (int16_t)CALL(0x35F87 /* layer_render */, (0x2AFAAC + (uint32_t)(i) * 0xBF), 1, 1); I16(at) = t1; });
                        I32((0x2AFAAC + (uint32_t)(i) * 0xBF) + 0x25) += I32(0x29F240);
                        I32((0x2AFAAC + (uint32_t)(i) * 0xBF) + 0x31) += I32(0x29F244);
                        if ((I32((0x2AFAAC + (uint32_t)(i) * 0xBF) + 0xA2) < (-2)) || (I32((0x2AFAAC + (uint32_t)(i) * 0xBF) + 0xA2) > 2)) {
                            I32((0x2AFAAC + (uint32_t)(i) * 0xBF) + 0xA2) = 0;
                        }
                        if (I16((0x2AFAAC + (uint32_t)(i) * 0xBF) + 0x7B) < (int16_t)(2)) {
                            CALL(0x121E9 /* object_set_frame */, (0x2AFAAC + (uint32_t)(i) * 0xBF), 0x289B28);
                            I16((0x2AFAAC + (uint32_t)(i) * 0xBF) + 0x7B)++;
                        } else {
                            CALL(0x121E9 /* object_set_frame */, (0x2AFAAC + (uint32_t)(i) * 0xBF), 0x289B80);
                        }
                        if ((int32_t)((CALL(0x3622E /* map_attr_at */, I32((0x2AFAAC + (uint32_t)(i) * 0xBF) + 0x25), I32((0x2AFAAC + (uint32_t)(i) * 0xBF) + 0x31), 1) >> 12) & 0x1)) {
                            BITS16((0x2AFAAC + (uint32_t)(i) * 0xBF) + 0x1B, 3, 0x1, 0);
                            I32((0x2AFAAC + (uint32_t)(i) * 0xBF) + 0xA2) = 0;
                            I32((0x2AFAAC + (uint32_t)(i) * 0xBF) + 0xA6) = (-2);
                            CALL(0x230B0 /* object_spawn */, (0x2AFAAC + (uint32_t)(i) * 0xBF), 4);
                            (int32_t)e_sound_play(9);
                        } else {
                            if (I32(at) & 0x18) {
                                BITS16((0x2AFAAC + (uint32_t)(i) * 0xBF) + 0x1B, 3, 0x1, 0);
                                (int32_t)e_sound_play(9);
                            } else {
                                if ((uint32_t)CALL(0x3622E /* map_attr_at */, I32((0x2AFAAC + (uint32_t)(i) * 0xBF) + 0x25), I32((0x2AFAAC + (uint32_t)(i) * 0xBF) + 0x35), 1) & 0x20F1) {
                                    CALL(0x121E9 /* object_set_frame */, (0x2AFAAC + (uint32_t)(i) * 0xBF), 0x289AD0);
                                    I16((0x2AFAAC + (uint32_t)(i) * 0xBF) + 0x7B) = 4;
                                    (int32_t)e_sound_play(9);
                                } else {
                                    if (I16((0x2AFAAC + (uint32_t)(i) * 0xBF) + 0x7B) == (int16_t)(3)) {
                                        BITS16((0x2AFAAC + (uint32_t)(i) * 0xBF) + 0x1B, 3, 0x1, 0);
                                    }
                                }
                            }
                        }
                    } else {
                        if (I16((0x2AFAAC + (uint32_t)(i) * 0xBF) + 0x7B) < (int16_t)(6)) {
                            I16((0x2AFAAC + (uint32_t)(i) * 0xBF) + 0x7B)++;
                            I16((0x2AFAAC + (uint32_t)(i) * 0xBF) + 0x7D) = 0;
                        } else {
                            if (I16((0x2AFAAC + (uint32_t)(i) * 0xBF) + 0x7D) < (int16_t)(18)) {
                                CALL(0x121E9 /* object_set_frame */, (0x2AFAAC + (uint32_t)(i) * 0xBF), (0x288370 + (uint32_t)((I16((0x2AFAAC + (uint32_t)(i) * 0xBF) + 0x7D) + (68 + 1))) * 0x58));
                                (int16_t)e_object_take_shots((0x2AFAAC + (uint32_t)(i) * 0xBF), 19);
                                if ((I16((0x2AFAAC + (uint32_t)(i) * 0xBF) + 0x7D)++) == (int16_t)(4)) {
                                    if (i < 4) {
                                        next = (0x2AFAAC + (uint32_t)((i + 1)) * 0xBF);
                                    } else {
                                        next = 0x2AFAAC;
                                    }
                                    BITS16(next + 0x1B, 3, 0x1, 1);
                                    U16(next + 0x19) = 0;
                                    I32(next + 0x31) = I32((0x2AFAAC + (uint32_t)(i) * 0xBF) + 0x31);
                                    I32(next + 0x25) = I32((0x2AFAAC + (uint32_t)(i) * 0xBF) + 0x25);
                                    COPY(next + 0x7F, (0x2AFAAC + (uint32_t)(i) * 0xBF) + 0x7F, 0x1);
                                    I32(next + 0x86) = 15;
                                    I32(next + 0x82) = 0;
                                    I32(next + 0xA2) = ((int32_t)(U8(next + 0x7F) >> 7 & 0x1) ? (-15) : 15);
                                    I16(next + 0x7B) = 3;
                                    I16(next + 0x17) = 8;
                                    CALL(0x121E9 /* object_set_frame */, next, 0x289B28);
                                }
                            } else {
                                BITS16((0x2AFAAC + (uint32_t)(i) * 0xBF) + 0x1B, 3, 0x1, 0);
                            }
                        }
                    }
                }
            }
            n = 0;
            for (i = 0; i < 5; i++) {
                if ((int32_t)(U16((0x2AFAAC + (uint32_t)(i) * 0xBF) + 0x1B) >> 3 & 0x1)) {
                    if ((int16_t)CALL(0x1BBB5 /* sprite_list_2 */, I32(0x29F214), I32(0x29F204), (0x2AFAAC + (uint32_t)(i) * 0xBF), U32((0x2AFAAC + (uint32_t)(i) * 0xBF) + 0x1D))) {
                        n++;
                    } else {
                        BITS16((0x2AFAAC + (uint32_t)(i) * 0xBF) + 0x1B, 3, 0x1, 0);
                    }
                }
            }
            if (!n) {
                U16(0x2AFAC7) = 0;
                U16(0x2AFAC5) = 0;
                U16(0x2AFB86) = 0;
                U16(0x2AFB84) = 0;
                U16(0x2AFC45) = 0;
                U16(0x2AFC43) = 0;
                U16(0x2AFD04) = 0;
                U16(0x2AFD02) = 0;
                U16(0x2AFDC3) = 0;
                U16(0x2AFDC1) = 0;
            }
        }
    }
    FREE(0x4);
    return 0;
}

uint32_t e_tornado_charged_update(uint32_t shot)
{
    int32_t i = 0;
    int32_t n = 0;
    if (((!((int32_t)(U16(shot + 0x1B) >> 7 & 0x1))) && (shot == 0x2AFAAC)) && (I32(0x29EC0C) > 0)) {
        U16(shot + 0x1B) |= 0xC8;
        I32(shot + 0x31) = I32(0x2AFEB4);
        I32(shot + 0x25) = I32(0x2AFEB0);
        COPY(shot + 0x7F, 0x2AFEE6, 0x1);
        I16(shot + 0x7B) = 0;
        I16(shot + 0x7D) = 0;
        I16(shot + 0x17) = 4;
        I32(0x29EC0C) -= 2;
        if (I32(0x29EC0C) < 0) {
            I32(0x29EC0C) = 0;
        }
        (int32_t)e_sound_play(2);
    }
    if ((int32_t)(U16(shot + 0x1B) >> 7 & 0x1)) {
        I32(shot + 0x31) = I32(0x2AFEB4);
        I32(0x2AF953) = I32(shot + 0x25);
        I32(0x2AF95F) = (I32(shot + 0x31) - (I16(shot + 0x7D) * 32));
        COPY(0x2AF9AD, shot + 0x7F, 0x1);
        n = (I16(shot + 0x7D) * 2);
        for (i = 0; i <= n; i++) {
            CALL(0x121E9 /* object_set_frame */, 0x2AF92E, (0x288370 + (uint32_t)((((I16(shot + 0x7B) & 7) >> 1) + 73)) * 0x58));
            if ((!(I32(0x82ACB) & 1)) && (int16_t)CALL(0x1BBB5 /* sprite_list_2 */, I32(0x29F214), I32(0x29F204), 0x2AF92E, U32(0x2AF94B))) {
                (int16_t)e_object_take_shots(0x2AF92E, 20);
            }
            I32(0x2AF95F) += 32;
        }
        I16(shot + 0x7B)++;
        if (!(I32(shot + 0x7B) & 7)) {
            if (I16(shot + 0x7D) < (int16_t)(1)) {
                I16(shot + 0x7D) = 1;
            } else {
                if (I16(shot + 0x7D) < (int16_t)(7)) {
                    I16(shot + 0x7D) = 7;
                }
            }
        }
        if (I16(shot + 0x7B) > (int16_t)(63)) {
            U16(shot + 0x1B) = 0;
        }
    }
    return 0;
}

uint32_t e_spark_update(uint32_t shot)
{
    if (((!((int32_t)(U16(shot + 0x1B) >> 7 & 0x1))) && (shot <= 0x2AFC2A)) && (I32(0x29EC10) > 0)) {
        U16(shot + 0x1B) |= 0xC8;
        I32(shot + 0x25) = I32(0x2AFEB0);
        I32(shot + 0x31) = I32(0x2AFEB4);
        COPY(shot + 0x7F, 0x2AFEE6, 0x1);
        I16(shot + 0x7B) = 0;
        I16(shot + 0x17) = 2;
        CALL(0x121E9 /* object_set_frame */, shot, 0x289868);
        I32(0x29EC10)--;
        (int32_t)e_sound_play(0xC);
    }
    if ((int32_t)(U16(shot + 0x1B) >> 7 & 0x1) && (!((int32_t)(U16(shot + 0x1B) >> 4 & 0x1)))) {
        if ((int16_t)e_object_take_shots(shot, 12)) {
            BITS16(shot + 0x1B, 4, 0x1, 1);
            I16(shot + 0x7D) = 0;
        }
        I32(shot + 0x25) += ((int32_t)(U8(shot + 0x7F) >> 7 & 0x1) ? (-6) : 6);
        CALL(0x121E9 /* object_set_frame */, shot, (0x288370 + (uint32_t)(((I16(shot + 0x7B) >> 1) + 61)) * 0x58));
        I16(shot + 0x7B)++;
        if (I16(shot + 0x7B) > (int16_t)(7)) {
            I16(shot + 0x7B) = 0;
        }
        if (!((int16_t)CALL(0x1BBB5 /* sprite_list_2 */, I32(0x29F214), I32(0x29F204), shot, U32(shot + 0x1D)))) {
            U16(shot + 0x1B) = 0;
        }
    } else {
        if ((int32_t)(U16(shot + 0x1B) >> 7 & 0x1)) {
            if (I16(shot + 0x7D) > (int16_t)(9)) {
                U16(shot + 0x1B) = 0;
            } else {
                if ((I16(shot + 0x7D) < (int16_t)(2)) || (I16(shot + 0x7D) > (int16_t)(7))) {
                    CALL(0x121E9 /* object_set_frame */, shot, 0x289970);
                } else {
                    if ((I16(shot + 0x7D) < (int16_t)(4)) || (I16(shot + 0x7D) > (int16_t)(5))) {
                        CALL(0x121E9 /* object_set_frame */, shot, 0x2899C8);
                    } else {
                        CALL(0x121E9 /* object_set_frame */, shot, 0x289A20);
                    }
                }
            }
            I16(shot + 0x7D)++;
            (int16_t)CALL(0x1BC11 /* sprite_list_3 */, I32(0x29F214), I32(0x29F204), shot, U32(shot + 0x1D));
        }
    }
    return 0;
}

uint32_t e_spark_charged_update(uint32_t shot)
{
    if (((!((int32_t)(U16(shot + 0x1B) >> 7 & 0x1))) && (shot == 0x2AFAAC)) && (I32(0x29EC10) > 0)) {
        U16(0x2AFAC7) = 0;
        U16(0x2AFAC7) |= 0xC8;
        I32(0x2AFADD) = I32(0x2AFEB4);
        I32(0x2AFAD1) = I32(0x2AFEB0);
        COPY(0x2AFB2B, 0x2AFEE6, 0x1);
        I16(0x2AFB27) = 0;
        I16(0x2AFB29) = 0;
        I16(0x2AFAC3) = 16;
        CALL(0x121E9 /* object_set_frame */, 0x2AFAAC, 0x289A20);
        U16(0x2AFD04) = 0;
        U16(0x2AFD04) |= 0x80;
        I32(0x29EC10) -= 2;
        if (I32(0x29EC10) < 0) {
            I32(0x29EC10) = 0;
        }
        (int32_t)e_sound_play(0xC);
    }
    if ((int32_t)(U16(0x2AFAC7) >> 7 & 0x1)) {
        if (I16(0x2AFB27) < (int16_t)(6)) {
            CALL(0x121E9 /* object_set_frame */, 0x2AFAAC, (0x288370 + (uint32_t)(((2 - (I16(0x2AFB27) >> 1)) + 64)) * 0x58));
            ({ uint32_t t1 = U32(0x2AFAC9); uint32_t t2 = 0x2AFAAC; uint32_t t3 = I32(0x29F204); uint32_t t4 = ((I16(0x2AFB27)++), I32(0x29F214)); (int16_t)CALL(0x1BBB5 /* sprite_list_2 */, t4, t3, t2, t1); });
        } else {
            if (I16(0x2AFB27) < (int16_t)(10)) {
                I32(0x2AF953) = I32(0x2AFAD1);
                I32(0x2AF95F) = (I32(0x2AFADD) - ((I16(0x2AFB27) - 6) * 8));
                COPY(0x2AF9AD, 0x2AFB2B, 0x1);
                CALL(0x121E9 /* object_set_frame */, 0x2AF92E, 0x289970);
                (int16_t)CALL(0x1BBB5 /* sprite_list_2 */, I32(0x29F214), I32(0x29F204), 0x2AF92E, U32(0x2AF94B));
                I32(0x2AF95F) = (I32(0x2AFADD) + ((I16(0x2AFB27) - 6) * 8));
                CALL(0x121E9 /* object_set_frame */, 0x2AF92E, 0x289970);
                (int16_t)CALL(0x1BBB5 /* sprite_list_2 */, I32(0x29F214), I32(0x29F204), 0x2AF92E, U32(0x2AF94B));
                I16(0x2AFB27)++;
            } else {
                if ((int32_t)(U16(0x2AFAC7) >> 3 & 0x1)) {
                    if (I16(0x2AFB27) == (int16_t)(10)) {
                        U16(0x2AFD04) |= 0x88;
                        I32(0x2AFD0E) = I32(0x2AFAD1);
                        I32(0x2AFD1A) = I32(0x2AFADD);
                        COPY(0x2AFD68, 0x2AFB2B, 0x1);
                        I16(0x2AFD66) = 0;
                        I16(0x2AFD00) = 16;
                        CALL(0x121E9 /* object_set_frame */, 0x2AFCE9, 0x289A78);
                        I16(0x2AFB27)++;
                    }
                    CALL(0x121E9 /* object_set_frame */, 0x2AFAAC, (0x288370 + (uint32_t)(((I16(0x2AFB29) >> 1) + 67)) * 0x58));
                    I16(0x2AFB29)++;
                    if (I16(0x2AFB29) > (int16_t)(7)) {
                        I16(0x2AFB29) = 0;
                    }
                    (int16_t)e_object_take_shots(0x2AFAAC, 21);
                    if (!((int16_t)CALL(0x1BBB5 /* sprite_list_2 */, I32(0x29F214), I32(0x29F204), 0x2AFAAC, U32(0x2AFAC9)))) {
                        BITS16(0x2AFAC7, 3, 0x1, 0);
                    }
                    I32(0x2AFAD1) += ((int32_t)(U8(0x2AFB2B) >> 7 & 0x1) ? (-14) : 14);
                }
            }
        }
    }
    if ((int32_t)(U16(0x2AFD04) >> 3 & 0x1)) {
        CALL(0x121E9 /* object_set_frame */, 0x2AFCE9, (0x288370 + (uint32_t)(((I16(0x2AFD66) >> 1) + 67)) * 0x58));
        I16(0x2AFD66)++;
        if (I16(0x2AFD66) > (int16_t)(7)) {
            I16(0x2AFD66) = 0;
        }
        (int16_t)e_object_take_shots(0x2AFCE9, 21);
        if (!((int16_t)CALL(0x1BBB5 /* sprite_list_2 */, I32(0x29F214), I32(0x29F204), 0x2AFCE9, U32(0x2AFD06)))) {
            BITS16(0x2AFD04, 3, 0x1, 0);
        }
        I32(0x2AFD0E) += ((int32_t)(U8(0x2AFD68) >> 7 & 0x1) ? 14 : (-14));
    }
    if ((!((int32_t)(U16(0x2AFAC7) >> 3 & 0x1))) && (!((int32_t)(U16(0x2AFD04) >> 3 & 0x1)))) {
        U16(0x2AFAC7) = 0;
        U16(0x2AFD04) = 0;
    }
    return 0;
}

uint32_t e_cutter_update(uint32_t shot)
{
    int32_t turn = 0;
    int16_t hit = 0;
    if (((!((int32_t)(U16(shot + 0x1B) >> 7 & 0x1))) && (shot <= 0x2AFC2A)) && (I32(0x29EC14) > 0)) {
        U16(shot + 0x1B) |= 0xC8;
        I32(shot + 0x25) = I32(0x2AFEB0);
        I32(shot + 0x31) = I32(0x2AFEB4);
        COPY(shot + 0x7F, 0x2AFEE6, 0x1);
        if ((int32_t)(U8(shot + 0x7F) >> 7 & 0x1)) {
            I16(shot + 0x79) = 8;
        } else {
            I16(shot + 0x79) = 0;
        }
        I32(shot + 0xF) = 8;
        U16(shot + 0x80) = 1;
        I16(shot + 0x7B) = 0;
        I16(shot + 0x17) = 2;
        CALL(0x121E9 /* object_set_frame */, shot, 0x289868);
        I32(0x29EC14)--;
        (int32_t)e_sound_play(0xB);
    }
    if ((int32_t)(U16(shot + 0x1B) >> 7 & 0x1)) {
        CALL(0x121E9 /* object_set_frame */, shot, (0x288370 + (uint32_t)(((I16(shot + 0x7B) >> 1) + 61)) * 0x58));
        I16(shot + 0x7B)++;
        if (I16(shot + 0x7B) > (int16_t)(15)) {
            I16(shot + 0x7B) = 0;
        }
        (int16_t)CALL(0x1BBB5 /* sprite_list_2 */, I32(0x29F214), I32(0x29F204), shot, U32(shot + 0x1D));
        hit = (int16_t)e_object_take_shots(shot, 13);
        if ((hit < 0) || (hit == (int16_t)(1))) {
            U16(shot + 0x1B) = 0;
            CALL(0x230B0 /* object_spawn */, shot, 8);
        }
        if (I32(shot + 0xF) == 0) {
            if (I32(shot + 0x80) & 1) {
                if (I32(0x2AFE94) < I32(shot + 0x31)) {
                    U16(shot + 0x80) = ((int32_t)(U8(shot + 0x7F) >> 7 & 0x1) ? 0 : 2);
                } else {
                    U16(shot + 0x80) = ((int32_t)(U8(shot + 0x7F) >> 7 & 0x1) ? 2 : 0);
                }
            }
            turn = (int16_t)CALL(0x22ADF /* object_aim_dir */, shot, I32(0x2AFE8C), I32(0x2AFE98));
            turn = (((turn + 7) - I16(shot + 0x79)) & 0xF);
            if ((turn >= 7) && (turn <= 9)) {
                U16(shot + 0x80) = 4;
            }
            if ((turn != 8) && (I32(shot + 0x80) & 4)) {
                if (turn > 8) {
                    I16(shot + 0x79) = ((I16(shot + 0x79) + 1) & 0xF);
                } else {
                    I16(shot + 0x79) = ((I16(shot + 0x79) - 1) & 0xF);
                }
            } else {
                if ((turn != 8) && (I32(shot + 0x80) & 2)) {
                    I16(shot + 0x79) = ((I16(shot + 0x79) + 1) & 0xF);
                } else {
                    if (turn != 8) {
                        I16(shot + 0x79) = ((I16(shot + 0x79) - 1) & 0xF);
                    }
                }
            }
            I32(shot + 0xF) = 1;
        } else {
            if (I32(shot + 0xF) != 0) {
                I32(shot + 0xF)--;
            }
        }
        I32(shot + 0x25) += (I32(0x90BDA + (uint32_t)(I16(shot + 0x79)) * 0xC) * 4);
        I32(shot + 0x31) += (I32((0x90BDA + (uint32_t)(I16(shot + 0x79)) * 0xC) + 0x4) * 4);
        if ((((I32(shot + 0x25) >= I32(0x2AFE88)) && (I32(shot + 0x25) <= I32(0x2AFE90))) && (I32(shot + 0x31) >= I32(0x2AFE94))) && (I32(shot + 0x31) <= I32(0x2AFE9C))) {
            U16(shot + 0x1B) = 0;
            if (I32(0x29EC14) < 28) {
                I32(0x29EC14)++;
            }
        }
    }
    return 0;
}

uint32_t e_cutter_charged_update(uint32_t shot)
{
    int32_t i = 0;
    int32_t n = 0;
    if (((!((int32_t)(U16(shot + 0x1B) >> 7 & 0x1))) && (shot == 0x2AFAAC)) && (I32(0x29EC14) > 0)) {
        U16(0x2AFAC7) |= 0xC8;
        I32(0x2AFAD1) = I32(0x2AFE8C);
        I32(0x2AFADD) = I32(0x2AFE98);
        I32(0x2AFB36) = I32(0x2AFE8C);
        I32(0x2AFB3A) = I32(0x2AFE98);
        COPY(0x2AFB2B, 0x2AFEE6, 0x1);
        I16(0x2AFB25) = 0;
        I16(0x2AFB27) = 4;
        I16(0x2AFB29) = 14;
        I32(0x2AFABB) = 0;
        I16(0x2AFAC3) = 8;
        U16(0x2AFB86) |= 0x88;
        I32(0x2AFB90) = I32(0x2AFE8C);
        I32(0x2AFB9C) = I32(0x2AFE98);
        I32(0x2AFBF5) = I32(0x2AFE8C);
        I32(0x2AFBF9) = I32(0x2AFE98);
        COPY(0x2AFBEA, 0x2AFEE6, 0x1);
        I16(0x2AFBE4) = 4;
        I16(0x2AFB82) = 8;
        U16(0x2AFC45) |= 0x88;
        I32(0x2AFC4F) = I32(0x2AFE8C);
        I32(0x2AFC5B) = I32(0x2AFE98);
        I32(0x2AFCB4) = I32(0x2AFE8C);
        I32(0x2AFCB8) = I32(0x2AFE98);
        COPY(0x2AFCA9, 0x2AFEE6, 0x1);
        I16(0x2AFCA3) = 8;
        I16(0x2AFC41) = 8;
        U16(0x2AFD04) |= 0x88;
        I32(0x2AFD0E) = I32(0x2AFE8C);
        I32(0x2AFD1A) = I32(0x2AFE98);
        I32(0x2AFD73) = I32(0x2AFE8C);
        I32(0x2AFD77) = I32(0x2AFE98);
        COPY(0x2AFD68, 0x2AFEE6, 0x1);
        I16(0x2AFD62) = 12;
        I16(0x2AFD00) = 8;
        I32(0x29EC14) -= 2;
        if (I32(0x29EC14) < 0) {
            I32(0x29EC14) = 0;
        }
        (int32_t)e_sound_play(2);
    }
    if ((int32_t)(U16(shot + 0x1B) >> 7 & 0x1)) {
        for (i = 0; i < 4; i++) {
            if ((int32_t)(U16((0x2AFAAC + (uint32_t)(i) * 0xBF) + 0x1B) >> 3 & 0x1)) {
                I32(0x2AF953) = I32((0x2AFAAC + (uint32_t)(i) * 0xBF) + 0x8A);
                I32(0x2AF95F) = I32((0x2AFAAC + (uint32_t)(i) * 0xBF) + 0x8E);
                COPY(0x2AF9AD, (0x2AFAAC + (uint32_t)(i) * 0xBF) + 0x7F, 0x1);
                CALL(0x121E9 /* object_set_frame */, 0x2AF92E, (0x288370 + (uint32_t)(((I32(0x2AFABB) >> 1) + 77)) * 0x58));
                (int16_t)CALL(0x1BBB5 /* sprite_list_2 */, I32(0x29F214), I32(0x29F204), 0x2AF92E, U32(0x2AF94B));
                CALL(0x121E9 /* object_set_frame */, (0x2AFAAC + (uint32_t)(i) * 0xBF), (0x288370 + (uint32_t)(((I32(0x2AFABB) >> 1) + 69)) * 0x58));
                if ((!((int16_t)CALL(0x1BBB5 /* sprite_list_2 */, I32(0x29F214), I32(0x29F204), (0x2AFAAC + (uint32_t)(i) * 0xBF), U32((0x2AFAAC + (uint32_t)(i) * 0xBF) + 0x1D)))) && (I16(0x2AFB29) == (int16_t)(0))) {
                    BITS16((0x2AFAAC + (uint32_t)(i) * 0xBF) + 0x1B, 3, 0x1, 0);
                }
                (int16_t)e_object_take_shots((0x2AFAAC + (uint32_t)(i) * 0xBF), 22);
                if ((I16(0x2AFB27) == (int16_t)(0)) && (I16(0x2AFB29) != (int16_t)(0))) {
                    if ((int32_t)(U8((0x2AFAAC + (uint32_t)(i) * 0xBF) + 0x7F) >> 7 & 0x1)) {
                        I16((0x2AFAAC + (uint32_t)(i) * 0xBF) + 0x79) = ((I16((0x2AFAAC + (uint32_t)(i) * 0xBF) + 0x79) + 1) & 0xF);
                    } else {
                        I16((0x2AFAAC + (uint32_t)(i) * 0xBF) + 0x79) = ((I16((0x2AFAAC + (uint32_t)(i) * 0xBF) + 0x79) - 1) & 0xF);
                    }
                }
                I32((0x2AFAAC + (uint32_t)(i) * 0xBF) + 0x8A) = I32((0x2AFAAC + (uint32_t)(i) * 0xBF) + 0x25);
                I32((0x2AFAAC + (uint32_t)(i) * 0xBF) + 0x8E) = I32((0x2AFAAC + (uint32_t)(i) * 0xBF) + 0x31);
                I32((0x2AFAAC + (uint32_t)(i) * 0xBF) + 0x25) += (I32(0x90BDA + (uint32_t)(I16((0x2AFAAC + (uint32_t)(i) * 0xBF) + 0x79)) * 0xC) * 6);
                I32((0x2AFAAC + (uint32_t)(i) * 0xBF) + 0x31) += (I32((0x90BDA + (uint32_t)(I16((0x2AFAAC + (uint32_t)(i) * 0xBF) + 0x79)) * 0xC) + 0x4) * 6);
            }
        }
        I32(0x2AFABB)++;
        if (I32(0x2AFABB) > 15) {
            I32(0x2AFABB) = 0;
        }
        if (I16(0x2AFB27) == (int16_t)(0)) {
            if (I16(0x2AFB29) != (int16_t)(0)) {
                I16(0x2AFB29)--;
            }
            I16(0x2AFB27) = 0;
        } else {
            I16(0x2AFB27)--;
        }
        n = 0;
        for (i = 0; i < 5; i++) {
            if ((int32_t)(U16((0x2AFAAC + (uint32_t)(i) * 0xBF) + 0x1B) >> 3 & 0x1)) {
                n++;
            }
        }
        if (!n) {
            U16(0x2AFAC7) = 0;
            U16(0x2AFAC5) = 0;
            U16(0x2AFB86) = 0;
            U16(0x2AFB84) = 0;
            U16(0x2AFC45) = 0;
            U16(0x2AFC43) = 0;
            U16(0x2AFD04) = 0;
            U16(0x2AFD02) = 0;
        }
    }
    return 0;
}

uint32_t e_ice_update(uint32_t shot)
{
    int32_t i = 0;
    int32_t n = 0;
    if (((!((int32_t)(U16(shot + 0x1B) >> 7 & 0x1))) && (shot == 0x2AFAAC)) && (I32(0x29EC18) > 0)) {
        U16(shot + 0x1B) = 0;
        U16(shot + 0x1B) |= 0xC8;
        I32(shot + 0x25) = I32(0x2AFEB0);
        I32(shot + 0x31) = I32(0x2AFEB4);
        COPY(shot + 0x7F, 0x2AFEE6, 0x1);
        I32(shot + 0x82) = ((int32_t)(U8(shot + 0x7F) >> 7 & 0x1) ? (-14) : 14);
        I32(shot + 0x86) = 0;
        I16(shot + 0x7B) = 0;
        I16(shot + 0x17) = 2;
        U16(0x2AFB86) = 0;
        U16(0x2AFC45) = 0;
        U16(0x2AFD04) = 0;
        U16(0x2AFDC3) = 0;
        I32(0x29EC18)--;
        (int32_t)e_sound_play(1);
    }
    if ((int32_t)(U16(shot + 0x1B) >> 7 & 0x1)) {
        if ((int32_t)(U16(shot + 0x1B) >> 3 & 0x1)) {
            if ((int32_t)(U16(shot + 0x1B) >> 4 & 0x1)) {
                CALL(0x121E9 /* object_set_frame */, shot, 0x289A20);
            } else {
                CALL(0x121E9 /* object_set_frame */, shot, 0x289868);
            }
            if ((int16_t)e_object_take_shots(shot, 14)) {
                if (!((int32_t)(U16(shot + 0x1B) >> 4 & 0x1))) {
                    BITS16(shot + 0x1B, 5, 0x1, 1);
                } else {
                    BITS16(shot + 0x1B, 3, 0x1, 0);
                }
            }
            if (!((int16_t)CALL(0x1BBB5 /* sprite_list_2 */, I32(0x29F214), I32(0x29F204), shot, U32(shot + 0x1D)))) {
                BITS16(shot + 0x1B, 3, 0x1, 0);
            }
            if (!((int32_t)(U16(shot + 0x1B) >> 4 & 0x1))) {
                I16(shot + 0x7B) ^= 1;
                if (I16(shot + 0x7B) != (int16_t)(0)) {
                    CALL(0x230B0 /* object_spawn */, shot, 0x46);
                }
                if ((uint32_t)CALL(0x3622E /* map_attr_at */, I32(shot + 0x25), I32(shot + 0x31), 1) & 0x80) {
                    BITS16(shot + 0x1B, 5, 0x1, 1);
                }
            }
            I32(shot + 0x25) += I32(shot + 0x82);
            I32(shot + 0x31) += I32(shot + 0x86);
        }
        if ((int32_t)(U16(shot + 0x1B) >> 5 & 0x1)) {
            BITS16(shot + 0x1B, 5, 0x1, 0);
            I32(0x2AFAAC) = I32(shot);
            U16(0x2AFAC7) |= 0xD8;
            COPY(0x2AFB2B, shot + 0x7F, 0x1);
            I32(0x2AFB2E) = ((int32_t)(U8(0x2AFB2B) >> 7 & 0x1) ? 14 : (-14));
            I32(0x2AFB32) = 0;
            I32(0x2AFAD1) = (I32(shot + 0x25) + I32(0x2AFB2E));
            I32(0x2AFADD) = I32(shot + 0x31);
            I16(0x2AFB27) = 0;
            I16(0x2AFAC3) = 2;
            I32(0x2AFB6B) = I32(shot);
            U16(0x2AFB86) |= 0xD8;
            COPY(0x2AFBEA, shot + 0x7F, 0x1);
            I32(0x2AFBED) = ((int32_t)(U8(0x2AFBEA) >> 7 & 0x1) ? 10 : (-10));
            I32(0x2AFBF1) = (-8);
            I32(0x2AFB90) = (I32(shot + 0x25) + I32(0x2AFBED));
            I32(0x2AFB9C) = I32(shot + 0x31);
            I16(0x2AFBE6) = 0;
            I16(0x2AFB82) = 2;
            I32(0x2AFC2A) = I32(shot);
            U16(0x2AFC45) |= 0xD8;
            COPY(0x2AFCA9, shot + 0x7F, 0x1);
            I32(0x2AFCAC) = ((int32_t)(U8(0x2AFCA9) >> 7 & 0x1) ? 12 : (-12));
            I32(0x2AFCB0) = (-4);
            I32(0x2AFC4F) = (I32(shot + 0x25) + I32(0x2AFCAC));
            I32(0x2AFC5B) = I32(shot + 0x31);
            I16(0x2AFCA5) = 0;
            I16(0x2AFC41) = 2;
            I32(0x2AFCE9) = I32(shot);
            U16(0x2AFD04) |= 0xD8;
            COPY(0x2AFD68, shot + 0x7F, 0x1);
            I32(0x2AFD6B) = ((int32_t)(U8(0x2AFD68) >> 7 & 0x1) ? 12 : (-12));
            I32(0x2AFD6F) = 4;
            I32(0x2AFD0E) = (I32(shot + 0x25) + I32(0x2AFD6B));
            I32(0x2AFD1A) = I32(shot + 0x31);
            I16(0x2AFD64) = 0;
            I16(0x2AFD00) = 2;
            I32(0x2AFDA8) = I32(shot);
            U16(0x2AFDC3) |= 0xD8;
            COPY(0x2AFE27, shot + 0x7F, 0x1);
            I32(0x2AFE2A) = ((int32_t)(U8(0x2AFE27) >> 7 & 0x1) ? 10 : (-10));
            I32(0x2AFE2E) = 8;
            I32(0x2AFDCD) = (I32(shot + 0x25) + I32(0x2AFE2A));
            I32(0x2AFDD9) = I32(shot + 0x31);
            I16(0x2AFE23) = 0;
            I16(0x2AFDBF) = 2;
        }
        n = 0;
        for (i = 0; i < 5; i++) {
            if ((int32_t)(U16((0x2AFAAC + (uint32_t)(i) * 0xBF) + 0x1B) >> 3 & 0x1)) {
                n++;
            }
        }
        if (!n) {
            U16(0x2AFAC7) = 0;
            U16(0x2AFAC5) = 0;
            U16(0x2AFB86) = 0;
            U16(0x2AFB84) = 0;
            U16(0x2AFC45) = 0;
            U16(0x2AFC43) = 0;
            U16(0x2AFD04) = 0;
            U16(0x2AFD02) = 0;
            U16(0x2AFDC3) = 0;
            U16(0x2AFDC1) = 0;
        }
    }
    return 0;
}

uint32_t e_ice_charged_update(uint32_t shot)
{
    int16_t touch = 0;
    int16_t hit = 0;
    if (((!((int32_t)(U16(shot + 0x1B) >> 7 & 0x1))) && (shot == 0x2AFAAC)) && (I32(0x29EC18) > 0)) {
        U16(shot + 0x1B) |= 0xC8;
        I32(shot + 0x25) = I32(0x2AFEB0);
        I32(shot + 0x31) = I32(0x2AFEB4);
        COPY(shot + 0x7F, 0x2AFEE6, 0x1);
        I32(shot + 0x82) = 0;
        I32(shot + 0x86) = 0;
        I16(shot + 0x7B) = 0;
        I16(shot + 0x17) = 12;
        I32(0x29EC18) -= 2;
        if (I32(0x29EC18) < 0) {
            I32(0x29EC18) = 0;
        }
        (int32_t)e_sound_play(2);
    }
    if ((int32_t)(U16(shot + 0x1B) >> 7 & 0x1)) {
        if (I16(shot + 0x7B) < (int16_t)(12)) {
            CALL(0x121E9 /* object_set_frame */, shot, (0x288370 + (uint32_t)(((I16(shot + 0x7B) >> 1) + 67)) * 0x58));
            I16(shot + 0x7B)++;
        } else {
            CALL(0x121E9 /* object_set_frame */, shot, 0x289C30);
            I32(0x29F234) = (-7);
            I32(0x29F25C) = 7;
            I32(0x29F244) = 0;
            if ((I16(shot + 0x7B) > (int16_t)(27)) && (!(I32(shot + 0x7B) & 7))) {
                I32(0x29F240) = ((int32_t)(U8(shot + 0x7F) >> 7 & 0x1) ? (-1) : 1);
            } else {
                I32(0x29F240) = 0;
            }
            hit = (int16_t)CALL(0x35F87 /* layer_render */, shot, 1, 1);
            touch = hit;
            I32(shot + 0x25) += I32(0x29F240);
            I32(shot + 0x31) += I32(0x29F244);
            CALL(0x121E9 /* object_set_frame */, shot, 0x289C30);
            if ((int16_t)(hit & 4)) {
                I16(shot + 0x7B)++;
            }
            if (((int32_t)(U8(shot + 0x7F) >> 7 & 0x1) && (int16_t)(touch & 8)) || ((!((int32_t)(U8(shot + 0x7F) >> 7 & 0x1))) && (int16_t)(touch & 0x10))) {
                U16(shot + 0x1B) = 0;
                I32(0x2AF953) = I32(shot + 0x25);
                I32(0x2AF95F) = I32(shot + 0x31);
                COPY(0x2AF9AD, shot + 0x7F, 0x1);
                I32(0x2AF9D0) = (-1);
                I32(0x2AF9D4) = (-3);
                CALL(0x230B0 /* object_spawn */, 0x2AF92E, 0x47);
                I32(0x2AF9D0) = (-3);
                I32(0x2AF9D4) = (-7);
                CALL(0x230B0 /* object_spawn */, 0x2AF92E, 0x48);
                I32(0x2AF9D0) = (-2);
                I32(0x2AF9D4) = (-8);
                CALL(0x230B0 /* object_spawn */, 0x2AF92E, 0x47);
                I32(0x2AF9D0) = 1;
                I32(0x2AF9D4) = (-5);
                CALL(0x230B0 /* object_spawn */, 0x2AF92E, 0x47);
                I32(0x2AF9D0) = (-3);
                I32(0x2AF9D4) = (-8);
                CALL(0x230B0 /* object_spawn */, 0x2AF92E, 0x47);
                I32(0x2AF9D0) = (-2);
                I32(0x2AF9D4) = (-8);
                CALL(0x230B0 /* object_spawn */, 0x2AF92E, 0x48);
                (int32_t)e_sound_play(0x27);
            } else {
                CALL(0x227CA /* object_save_box */, shot);
                if (I32(shot + 0x1B) & 0x800) {
                    I32(0x2AFEED) = I32(0x29F244);
                }
                e_sled_carry(shot);
            }
        }
        (int16_t)e_object_take_shots(shot, 23);
        if (!((int16_t)CALL(0x1BBB5 /* sprite_list_2 */, I32(0x29F214), I32(0x29F204), shot, U32(shot + 0x1D)))) {
            U16(shot + 0x1B) = 0;
        }
        if ((I16(shot + 0x7B) > (int16_t)(27)) && (!(I32(shot + 0x7B) & 4))) {
            I32(0x2AF953) = I32(shot + 0x25);
            I32(0x2AF95F) = I32(shot + 0x31);
            COPY(0x2AF9AD, shot + 0x7F, 0x1);
            CALL(0x121E9 /* object_set_frame */, 0x2AF92E, (0x288370 + (uint32_t)(((I16(shot + 0x7B) & 3) + 73)) * 0x58));
            (int16_t)CALL(0x1BBB5 /* sprite_list_2 */, I32(0x29F214), I32(0x29F204), 0x2AF92E, U32(0x2AF94B));
        }
    }
    return 0;
}

uint32_t e_hadouken_update(uint32_t shot)
{
    int32_t i = 0;
    int16_t hit = 0;
    if (!((int32_t)(U16(shot + 0x1B) >> 7 & 0x1))) {
        U16(shot + 0x1B) |= 0xC0;
        I32(shot + 0x25) = I32(0x2AFEB0);
        I32(shot + 0x31) = I32(0x2AFEB4);
        COPY(shot + 0x7F, 0x2AFEE6, 0x1);
        I16(shot + 0x7B) = 0;
        CALL(0x121E9 /* object_set_frame */, shot, 0x288BB0);
        (int16_t)CALL(0x1BBB5 /* sprite_list_2 */, I32(0x29F214), I32(0x29F204), shot, U32(shot + 0x1D));
        (int32_t)e_sound_play(0x29);
    } else {
        if (!((int32_t)(U16(shot + 0x1B) >> 4 & 0x1))) {
            for ((hit = 0), (i = 0); i < 4; i++) {
                I32(shot + 0x25) += ((int32_t)(U8(shot + 0x7F) >> 7 & 0x1) ? (-2) : 2);
                if (I16(shot + 0x7B) < (int16_t)(2)) {
                    CALL(0x121E9 /* object_set_frame */, shot, 0x288BB0);
                } else {
                    CALL(0x121E9 /* object_set_frame */, shot, 0x288C08);
                }
                hit = (int16_t)e_object_take_shots(shot, 4);
                if (hit) {
                    BITS16(shot + 0x1B, 4, 0x1, 1);
                    I16(shot + 0x7D) = 0;
                    break;
                }
            }
            I16(shot + 0x7B)++;
            if (I16(shot + 0x7B) > (int16_t)(6)) {
                I16(shot + 0x7B) = 0;
            } else {
                if ((I16(shot + 0x7B) < (int16_t)(5)) && (!((int16_t)CALL(0x1BBB5 /* sprite_list_2 */, I32(0x29F214), I32(0x29F204), shot, U32(shot + 0x1D))))) {
                    U16(shot + 0x1B) = 0;
                }
            }
        } else {
            if (I16(shot + 0x7D) < (int16_t)(6)) {
                CALL(0x121E9 /* object_set_frame */, shot, (0x288370 + (uint32_t)(((I16(shot + 0x7D) >> 1) + 26)) * 0x58));
                I16(shot + 0x7D)++;
                (int16_t)CALL(0x1BC11 /* sprite_list_3 */, I32(0x29F214), I32(0x29F204), shot, U32(shot + 0x1D));
            } else {
                U16(shot + 0x1B) = 0;
            }
        }
    }
    return 0;
}
