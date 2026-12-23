/* Made by tools/port_c.py from match/shots.c, which has the comments: not to be edited. */
#include "engine.h"

uint32_t e_object_take_shots(uint32_t shot, uint32_t p1)
{
    uint32_t at = LOCALS(0x4);
    int32_t weapon = (int32_t)p1;
    int32_t x = 0;
    int32_t i = 0;
    int16_t touch = 0;
    int16_t damage = 0;
    int32_t y = 0;
    int32_t n = 0;
    int16_t hit = 0;
    I32(0x2B1F38) = (-1);
    I32(0x2B1F3C) = 0x7FFFFFFF;
    hit = 0;
    for (i = 0; i < I32(0x29F00C); i++) {
        if ((int32_t)(U16((0x29F266 + (uint32_t)(i) * 0xBF) + 0x1B) >> 1 & 0x1) && (I16((0x29F266 + (uint32_t)(i) * 0xBF) + 0x15) > (int16_t)(0))) {
            if (((hit == 0) || (hit == (int16_t)(2))) && (touch = (int16_t)CALL(0x3617B /* hitbox_collide */, shot, (0x29F266 + (uint32_t)(i) * 0xBF)))) {
                damage = I16(0x83626 + (uint32_t)(I16((0x29F266 + (uint32_t)(i) * 0xBF) + 0x13)) * 0x3C + (uint32_t)(weapon) * 0x2);
                if (damage >= 0) {
                    if ((int32_t)(U16((0x29F266 + (uint32_t)(i) * 0xBF) + 0x1B) >> 5 & 0x1) || ((I16((0x29F266 + (uint32_t)(i) * 0xBF) + 0x15) -= damage) > (int16_t)(0))) {
                        if (I16((0x29F266 + (uint32_t)(i) * 0xBF) + 0x13) > (int16_t)(5)) {
                            if (!(I16(0x2B1F44))) {
                                (int32_t)e_sound_play(0x25);
                                I16(0x2B1F44) = 1;
                            }
                        } else {
                            if (!(I16(0x2B1F42))) {
                                (int32_t)e_sound_play(0x24);
                                I16(0x2B1F42) = 1;
                            }
                        }
                        hit = 1;
                    } else {
                        hit = 2;
                    }
                    if ((!((int32_t)(U16((0x29F266 + (uint32_t)(i) * 0xBF) + 0x1B) >> 5 & 0x1))) && (damage > 0)) {
                        BITS16((0x29F266 + (uint32_t)(i) * 0xBF) + 0x1B, 5, 0x1, 1);
                    }
                } else {
                    if (!(I16(0x2B1F40))) {
                        (int32_t)e_sound_play(0x23);
                        I16(0x2B1F40) = 1;
                    }
                    hit = (-1);
                }
            } else {
                touch = 0;
            }
            if ((!touch) && (int16_t)CALL(0x229FE /* object_near_view */, (0x29F266 + (uint32_t)(i) * 0xBF))) {
                n = ({ int32_t t1 = (int32_t)E_abs((I32((0x29F266 + (uint32_t)(i) * 0xBF) + 0x25) - I32(shot + 0x25))); (t1 + (int32_t)E_abs((I32((0x29F266 + (uint32_t)(i) * 0xBF) + 0x31) - I32(shot + 0x31)))); });
                if (n < I32(0x2B1F3C)) {
                    I32(0x2B1F3C) = n;
                    I32(0x2B1F38) = i;
                }
            }
        }
    }
    if ((hit == 0) || (hit == (int16_t)(2))) {
        for ((damage = 0), (i = 0); i < 32; i++) {
            if (((int32_t)(U16((0x29D418 + (uint32_t)(i) * 0xBF) + 0x1B) >> 7 & 0x1) && (weapon == 18)) && (I16((0x29D418 + (uint32_t)(i) * 0xBF) + 0x17) > (int16_t)(0))) {
                if ((int16_t)CALL(0x3617B /* hitbox_collide */, shot, (0x29D418 + (uint32_t)(i) * 0xBF))) {
                    hit = 2;
                    if (!(I16(0x2B1F42))) {
                        (int32_t)e_sound_play(0x24);
                        I16(0x2B1F42) = 1;
                    }
                    U16((0x29D418 + (uint32_t)(i) * 0xBF) + 0x1B) = 0;
                }
            } else {
                if (((int32_t)(U16((0x29D418 + (uint32_t)(i) * 0xBF) + 0x1B) >> 7 & 0x1) && (int32_t)(U16((0x29D418 + (uint32_t)(i) * 0xBF) + 0x1B) >> 1 & 0x1)) && (I16((0x29D418 + (uint32_t)(i) * 0xBF) + 0x15) > (int16_t)(0))) {
                    if ((int16_t)CALL(0x3617B /* hitbox_collide */, shot, (0x29D418 + (uint32_t)(i) * 0xBF))) {
                        damage = I16(0x83626 + (uint32_t)(I16((0x29D418 + (uint32_t)(i) * 0xBF) + 0x13)) * 0x3C + (uint32_t)(weapon) * 0x2);
                        if (damage >= 0) {
                            if ((int32_t)(U16((0x29D418 + (uint32_t)(i) * 0xBF) + 0x1B) >> 5 & 0x1) || ((I16((0x29D418 + (uint32_t)(i) * 0xBF) + 0x15) -= damage) > (int16_t)(0))) {
                                if (I16((0x29D418 + (uint32_t)(i) * 0xBF) + 0x13) > (int16_t)(5)) {
                                    if (!(I16(0x2B1F44))) {
                                        (int32_t)e_sound_play(0x25);
                                        I16(0x2B1F44) = 1;
                                    }
                                } else {
                                    if (!(I16(0x2B1F42))) {
                                        (int32_t)e_sound_play(0x24);
                                        I16(0x2B1F42) = 1;
                                    }
                                }
                                hit = 1;
                                break;
                            }
                            hit = 2;
                            if ((!((int32_t)(U16((0x29D418 + (uint32_t)(i) * 0xBF) + 0x1B) >> 5 & 0x1))) && (damage > 0)) {
                                BITS16((0x29D418 + (uint32_t)(i) * 0xBF) + 0x1B, 5, 0x1, 1);
                            }
                        } else {
                            if (!(I16(0x2B1F40))) {
                                (int32_t)e_sound_play(0x23);
                                I16(0x2B1F40) = 1;
                            }
                            hit = (-1);
                            break;
                        }
                    }
                }
            }
        }
    }
    for (y = (I32(shot + 0x2D) & (~0xF)); y < I32(shot + 0x35); y += 16) {
        for (x = (I32(shot + 0x21) & (~0xF)); x <= I32(shot + 0x29); x += 16) {
            if ((hit == 0) || (hit == (int16_t)(2))) {
                ({ uint32_t t2 = CALL(0x3622E /* map_attr_at */, x, y, 1); U32(at) = t2; });
                if (((U32(at) & 0x80) && (!((int32_t)(U32(at) >> 9 & 0x1)))) && ((int32_t)CALL(0x362A4 /* map_block_flags */, x, y, 1) & 0x10)) {
                    e_rubble_throw((x + 8), (y + 8));
                    n = (uint16_t)CALL(0x3636E /* map_get_block */, x, y, 1);
                    CALL(0x36312 /* map_set_block */, x, y, 1, (uint32_t)((uint16_t)((n + 1))));
                    hit = 2;
                }
            }
        }
    }
    { uint32_t r = (uint32_t)hit; FREE(0x4); return r; }
    FREE(0x4);
    return 0;
}

uint32_t e_shot_fire(uint32_t p0, uint32_t p1)
{
    int32_t weapon = (int32_t)p0;
    int32_t charge = (int32_t)p1;
    int32_t i = 0;
    int32_t n = 0;
    int32_t type = 0;
    if (charge > 3) {
        weapon = 9;
        charge = 0;
    }
    type = ((weapon * 4) + charge);
    if ((weapon == 4) && (charge < 3)) {
        n = 5;
    } else {
        n = 3;
    }
    for (i = 0; i < n; i++) {
        if (!((int32_t)(U16((0x2AFAAC + (uint32_t)(i) * 0xBF) + 0x1B) >> 7 & 0x1))) {
            I32(0x2AFAAC + (uint32_t)(i) * 0xBF) = type;
            CALL(U32(0x82DEE + (uint32_t)(type) * 0x4), (0x2AFAAC + (uint32_t)(i) * 0xBF));
            return 0;
        }
    }
    return 0;
}

uint32_t e_shots_update(void)
{
    int32_t i = 0;
    I16(0x2B1F44) = 0;
    I16(0x2B1F42) = 0;
    I16(0x2B1F40) = 0;
    if (((I32(0x29F19C) == 2) && (int32_t)(U16(0x2AFE82) >> 8 & 0x1)) && (U32(0x29F250) < 960)) {
        if (U32(0x29F250) < 720) {
            CALL(0x12BB4 /* palette_set_band */, (((I32(0x29F248) >> 1) & 7) + 67), 8, 3);
            if (I32(0x82ACB) & 1) {
                I32(0x29F010) = 0;
            }
        } else {
            CALL(0x12BB4 /* palette_set_band */, (((I32(0x29F248) >> 3) & 7) + 67), 8, 3);
            if ((uint8_t)(I32(0x82ACB) & 3) == (uint8_t)(3)) {
                I32(0x29F010) = 0;
            }
        }
    } else {
        if ((int32_t)(U16(0x2AFE82) >> 8 & 0x1)) {
            CALL(0x12BB4 /* palette_set_band */, I32(0x82AF2 + (uint32_t)(I32(0x29F19C)) * 0x4), 8, 3);
            BITS16(0x2AFE82, 8, 0x1, 0);
        }
    }
    if ((I32(0x29F19C) != 3) && (I16(0x90BD4) || (I32(0x90BD6) > 8))) {
        e_sound_stop(I32(0x90BD6));
        I32(0x90BD6) = 8;
        I16(0x90BD4) = 0;
    }
    for (i = 0; i < 5; i++) {
        if (I32(0x29F1B8) & 0x8000) {
            U16((0x2AFAAC + (uint32_t)(i) * 0xBF) + 0x1B) = 0;
        } else {
            if ((int32_t)(U16((0x2AFAAC + (uint32_t)(i) * 0xBF) + 0x1B) >> 6 & 0x1)) {
                CALL(U32(0x82DEE + (uint32_t)(I32(0x2AFAAC + (uint32_t)(i) * 0xBF)) * 0x4), (0x2AFAAC + (uint32_t)(i) * 0xBF));
            }
        }
    }
    return 0;
}

uint32_t e_weapon_meter(void)
{
    uint32_t icon = 0;
    icon = 0;
    switch (I32(0x29F19C)) {
    case 2:
        icon = 0x289B28;
        break;
    case 3:
        icon = 0x289F48;
        break;
    case 4:
        icon = 0x28A158;
        break;
    case 5:
        icon = 0x289DE8;
        break;
    case 6:
        icon = 0x289BD8;
        break;
    case 7:
        icon = 0x28A0A8;
        break;
    case 1:
        ;
    case 8:
        icon = 0x289E98;
        break;
    }
    if (icon) {
        CALL(0x1BCC9 /* meter_draw */, 20, 56, I32(0x29EBF8 + (uint32_t)(I32(0x29F19C)) * 0x4), 28, icon);
    }
    return 0;
}

uint32_t e_charge_1_update(uint32_t shot)
{
    int32_t i = 0;
    int16_t hit = 0;
    if (!((int32_t)(U16(shot + 0x1B) >> 7 & 0x1))) {
        U16(shot + 0x1B) |= 0xC0;
        I16(shot + 0x7B) = 0;
        I16(shot + 0x7D) = 0;
        I32(shot + 0x25) = I32(0x2AFEB0);
        I32(shot + 0x31) = I32(0x2AFEB4);
        COPY(shot + 0x7F, 0x2AFEE6, 0x1);
        I16(shot + 0x17) = 2;
        CALL(0x121E9 /* object_set_frame */, shot, 0x288790);
        (int16_t)CALL(0x1BBB5 /* sprite_list_2 */, I32(0x29F214), I32(0x29F204), shot, U32(shot + 0x1D));
        (int32_t)e_sound_play(2);
    } else {
        if (!((int32_t)(U16(shot + 0x1B) >> 4 & 0x1))) {
            I32(0x29F240) = 0;
            if ((I16(shot + 0x7D) >= (int16_t)(0)) && (I16(shot + 0x7D) <= (int16_t)(7))) {
                if ((U8(shot + 0x7F) == U8(0x2AFEE6)) && (I32(shot + 0x31) == I32(0x2AFEB4))) {
                    I32(shot + 0x25) = I32(0x2AFEB0);
                }
                U32(shot + 0x1D) = (0x288370 + (uint32_t)(((I16(shot + 0x7D) >> 1) + 12)) * 0x58);
                I16(shot + 0x7D)++;
                if (I32(0x29F1A0) < 2) {
                    I32(0x29F1A0) = 2;
                }
            } else {
                I32(0x29F240) = ((int32_t)(U8(shot + 0x7F) >> 7 & 0x1) ? (-2) : 2);
                U32(shot + 0x1D) = (0x288370 + (uint32_t)(((I16(shot + 0x7B) >> 1) + 16)) * 0x58);
                I16(shot + 0x7B)++;
                if (I16(shot + 0x7B) > (int16_t)(5)) {
                    I16(shot + 0x7B) = 0;
                }
            }
            for ((hit = 0), (i = 0); i < 10; i++) {
                I32(shot + 0x25) += I32(0x29F240);
                CALL(0x121E9 /* object_set_frame */, shot, U32(shot + 0x1D));
                hit = (int16_t)e_object_take_shots(shot, 1);
                if (hit == (int16_t)(1)) {
                    BITS16(shot + 0x1B, 4, 0x1, 1);
                    I32(shot + 0x25) = I32(shot + 0x39 + 0x10);
                    I32(shot + 0x31) = I32(shot + 0x39 + 0x14);
                    I16(shot + 0x7D) = 0;
                    break;
                } else {
                    if (hit < 0) {
                        CALL(0x230B0 /* object_spawn */, shot, 0x49);
                        U16(shot + 0x1B) = 0;
                        break;
                    }
                }
            }
            if (!((int16_t)CALL(0x1BBB5 /* sprite_list_2 */, I32(0x29F214), I32(0x29F204), shot, U32(shot + 0x1D)))) {
                U16(shot + 0x1B) = 0;
            }
        } else {
            if (I16(shot + 0x7D) < (int16_t)(6)) {
                if ((I16(shot + 0x7D) < (int16_t)(2)) || (I16(shot + 0x7D) >= (int16_t)(4))) {
                    U32(shot + 0x1D) = 0x288790;
                } else {
                    U32(shot + 0x1D) = 0x2887E8;
                }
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

uint32_t e_charge_2_update(uint32_t shot)
{
    int32_t i = 0;
    int16_t hit = 0;
    if (!((int32_t)(U16(shot + 0x1B) >> 7 & 0x1))) {
        U16(shot + 0x1B) |= 0xC0;
        I16(shot + 0x7B) = 0;
        I16(shot + 0x7D) = 0;
        I32(shot + 0x25) = I32(0x2AFEB0);
        I32(shot + 0x31) = I32(0x2AFEB4);
        COPY(shot + 0x7F, 0x2AFEE6, 0x1);
        I16(shot + 0x17) = 3;
        CALL(0x121E9 /* object_set_frame */, shot, 0x289918);
        (int16_t)CALL(0x1BBB5 /* sprite_list_2 */, I32(0x29F214), I32(0x29F204), shot, U32(shot + 0x1D));
        (int32_t)e_sound_play(3);
    } else {
        if (!((int32_t)(U16(shot + 0x1B) >> 4 & 0x1))) {
            I32(0x29F240) = 0;
            if ((I16(shot + 0x7D) >= (int16_t)(0)) && (I16(shot + 0x7D) <= (int16_t)(5))) {
                if ((U8(shot + 0x7F) == U8(0x2AFEE6)) && (I32(shot + 0x31) == I32(0x2AFEB4))) {
                    I32(shot + 0x25) = I32(0x2AFEB0);
                }
                U32(shot + 0x1D) = (0x288370 + (uint32_t)(((I16(shot + 0x7D) >> 1) + 61)) * 0x58);
                I16(shot + 0x7D)++;
                if (I32(0x29F1A0) < 2) {
                    I32(0x29F1A0) = 2;
                }
            } else {
                I32(0x29F240) = ((int32_t)(U8(shot + 0x7F) >> 7 & 0x1) ? (-2) : 2);
                U32(shot + 0x1D) = (0x288370 + (uint32_t)(((I16(shot + 0x7B) >> 1) + 63)) * 0x58);
                I16(shot + 0x7B)++;
                if (I16(shot + 0x7B) > (int16_t)(5)) {
                    I16(shot + 0x7B) = 0;
                }
            }
            for ((hit = 0), (i = 0); i < 10; i++) {
                I32(shot + 0x25) += I32(0x29F240);
                CALL(0x121E9 /* object_set_frame */, shot, U32(shot + 0x1D));
                hit = (int16_t)e_object_take_shots(shot, 3);
                if (hit == (int16_t)(1)) {
                    BITS16(shot + 0x1B, 4, 0x1, 1);
                    I32(shot + 0x25) = I32(shot + 0x39 + 0x10);
                    I32(shot + 0x31) = I32(shot + 0x39 + 0x14);
                    I16(shot + 0x7D) = 0;
                    break;
                } else {
                    if (hit < 0) {
                        CALL(0x230B0 /* object_spawn */, shot, 0x4A);
                        U16(shot + 0x1B) = 0;
                        break;
                    }
                }
            }
            if (!((int16_t)CALL(0x1BBB5 /* sprite_list_2 */, I32(0x29F214), I32(0x29F204), shot, U32(shot + 0x1D)))) {
                U16(shot + 0x1B) = 0;
            }
        } else {
            if (I16(shot + 0x7D) < (int16_t)(6)) {
                if ((I16(shot + 0x7D) < (int16_t)(2)) || (I16(shot + 0x7D) >= (int16_t)(4))) {
                    U32(shot + 0x1D) = 0x289A20;
                } else {
                    U32(shot + 0x1D) = 0x289A78;
                }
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

uint32_t e_charge_3_update(uint32_t shot)
{
    uint32_t at = LOCALS(0xC);
    uint32_t burst = 0;
    uint32_t ring = 0;
    int32_t i = 0;
    int16_t hit = 0;
    I32(0x29F240) = 0;
    I32(0x29F244) = 0;
    for (i = 0; i < 3; i++) {
        U32(at + (uint32_t)(i) * 0x4) = (0x2AFAAC + (uint32_t)(i) * 0xBF);
    }
    burst = 0x2AFCE9;
    ring = 0x2AFDA8;
    if (!((int32_t)(U16(burst + 0x1B) >> 7 & 0x1))) {
        U16(burst + 0x1B) = 0;
        U16(burst + 0x1B) |= 0xC0;
        I32(burst) = I32(shot);
        I16(burst + 0x7B) = 0;
        I16(burst + 0x7D) = 0;
        I32(burst + 0x25) = I32(0x2AFEB0);
        I32(burst + 0x31) = I32(0x2AFEB4);
        COPY(burst + 0x7F, 0x2AFEE6, 0x1);
        I16(burst + 0x17) = 5;
        CALL(0x121E9 /* object_set_frame */, burst, 0x289C88);
        (int16_t)CALL(0x1BBB5 /* sprite_list_2 */, I32(0x29F214), I32(0x29F204), burst, U32(burst + 0x1D));
        U16(ring + 0x1B) = 0;
        U16(ring + 0x1B) |= 0x80;
        I16(ring + 0x7B) = 0;
        I16(ring + 0x7D) = 4;
        I32(ring + 0x25) = I32(0x2AFEB0);
        I32(ring + 0x31) = I32(0x2AFEB4);
        COPY(ring + 0x7F, 0x2AFEE6, 0x1);
        I16(ring + 0x17) = 5;
        U16((U32(at)) + 0x1B) = 0;
        U16((U32(at)) + 0x1B) |= 0x80;
        I16((U32(at)) + 0x7B) = 0;
        I16((U32(at)) + 0x7D) = 0;
        I16((U32(at)) + 0x79) = 6;
        I32((U32(at)) + 0x25) = I32(burst + 0x39 + 0x10);
        I32((U32(at)) + 0x31) = I32(burst + 0x39 + 0x14);
        COPY((U32(at)) + 0x7F, 0x2AFEE6, 0x1);
        I16((U32(at)) + 0x17) = 8;
        U16((U32(at + 0x4)) + 0x1B) = 0;
        U16((U32(at + 0x4)) + 0x1B) |= 0x80;
        I16((U32(at + 0x4)) + 0x7B) = 90;
        I16((U32(at + 0x4)) + 0x7D) = 0;
        I16((U32(at + 0x4)) + 0x79) = 8;
        I32((U32(at + 0x4)) + 0x25) = I32(burst + 0x39 + 0x18);
        I32((U32(at + 0x4)) + 0x31) = I32(burst + 0x39 + 0x1C);
        COPY((U32(at + 0x4)) + 0x7F, 0x2AFEE6, 0x1);
        I16((U32(at + 0x4)) + 0x17) = 8;
        U16((U32(at + 0x8)) + 0x1B) = 0;
        U16((U32(at + 0x8)) + 0x1B) |= 0x80;
        I16((U32(at + 0x8)) + 0x7B) = 225;
        I16((U32(at + 0x8)) + 0x7D) = 0;
        I16((U32(at + 0x8)) + 0x79) = 12;
        I32((U32(at + 0x8)) + 0x25) = I32(burst + 0x39 + 0x20);
        I32((U32(at + 0x8)) + 0x31) = I32(burst + 0x39 + 0x24);
        COPY((U32(at + 0x8)) + 0x7F, 0x2AFEE6, 0x1);
        I16((U32(at + 0x8)) + 0x17) = 8;
        (int32_t)e_sound_play(4);
    } else {
        if (!((int32_t)(U16(burst + 0x1B) >> 4 & 0x1))) {
            if ((I16(burst + 0x7D) >= (int16_t)(0)) && (I16(burst + 0x7D) <= (int16_t)(13))) {
                U32(burst + 0x1D) = (0x288370 + (uint32_t)(((I16(burst + 0x7D) >> 1) + 73)) * 0x58);
                I16(burst + 0x7D)++;
                if (U8(burst + 0x7F) == U8(0x2AFEE6)) {
                    I32(burst + 0x25) = I32(0x2AFEB0);
                    I32(burst + 0x31) = I32(0x2AFEB4);
                    CALL(0x121E9 /* object_set_frame */, burst, U32(burst + 0x1D));
                    if ((int32_t)(U16(ring + 0x1B) >> 7 & 0x1)) {
                        I32(ring + 0x25) = I32(0x2AFEB0);
                        I32(ring + 0x31) = I32(0x2AFEB4);
                    }
                    if (I32((U32(at)) + 0x31) == I32(burst + 0x39 + 0x14)) {
                        if (I16((U32(at)) + 0x79)) {
                            I32((U32(at)) + 0x25) = I32(burst + 0x39 + 0x10);
                        }
                        if (I16((U32(at + 0x4)) + 0x79)) {
                            I32((U32(at + 0x4)) + 0x25) = I32(burst + 0x39 + 0x18);
                        }
                        if (I16((U32(at + 0x8)) + 0x79)) {
                            I32((U32(at + 0x8)) + 0x25) = I32(burst + 0x39 + 0x20);
                        }
                    }
                }
                (int16_t)e_object_take_shots(burst, 2);
                (int16_t)CALL(0x1BBB5 /* sprite_list_2 */, I32(0x29F214), I32(0x29F204), burst, U32(burst + 0x1D));
                if (I32(0x29F1A0) < 2) {
                    I32(0x29F1A0) = 2;
                }
            } else {
                BITS16(burst + 0x1B, 4, 0x1, 1);
            }
        }
    }
    for ((hit = 0), (i = 0); i < 3; i++) {
        if ((int32_t)(U16((U32(at + (uint32_t)(i) * 0x4)) + 0x1B) >> 7 & 0x1)) {
            if (!((int32_t)(U16((U32(at + (uint32_t)(i) * 0x4)) + 0x1B) >> 4 & 0x1))) {
                if (I16((U32(at + (uint32_t)(i) * 0x4)) + 0x79) == (int16_t)(0)) {
                    if ((int16_t)((I16((U32(at + (uint32_t)(i) * 0x4)) + 0x7D)++) & 1) == (int16_t)(0)) {
                        CALL(0x230B0 /* object_spawn */, U32(at + (uint32_t)(i) * 0x4), 0x2F);
                        I32((U32(at + (uint32_t)(i) * 0x4)) + 0x25) += ((int32_t)(U8((U32(at + (uint32_t)(i) * 0x4)) + 0x7F) >> 7 & 0x1) ? (-20) : 20);
                        if ((I16((U32(at + (uint32_t)(i) * 0x4)) + 0x7B) += 45) >= (int16_t)(360)) {
                            I16((U32(at + (uint32_t)(i) * 0x4)) + 0x7B) -= 360;
                        }
                        ({ int32_t t2 = ({ int32_t t1 = ((int32_t)e_sin_deg((int32_t)(I16((U32(at + (uint32_t)(i) * 0x4)) + 0x7B))) / 16); (I32((U32(at + (uint32_t)(i) * 0x4)) + 0x8) - t1); }); I32((U32(at + (uint32_t)(i) * 0x4)) + 0x31) = t2; });
                    }
                    CALL(0x121E9 /* object_set_frame */, U32(at + (uint32_t)(i) * 0x4), U32((U32(at + (uint32_t)(i) * 0x4)) + 0x1D));
                    hit = (int16_t)e_object_take_shots(U32(at + (uint32_t)(i) * 0x4), 2);
                    if (hit == (int16_t)(1)) {
                        BITS16((U32(at + (uint32_t)(i) * 0x4)) + 0x1B, 4, 0x1, 1);
                        I32((U32(at + (uint32_t)(i) * 0x4)) + 0x25) = I32((U32(at + (uint32_t)(i) * 0x4)) + 0x39 + 0x10);
                        I32((U32(at + (uint32_t)(i) * 0x4)) + 0x31) = I32((U32(at + (uint32_t)(i) * 0x4)) + 0x39 + 0x14);
                        I16((U32(at + (uint32_t)(i) * 0x4)) + 0x7D) = 0;
                        break;
                    } else {
                        if (hit < 0) {
                            CALL(0x230B0 /* object_spawn */, shot, 0x4B);
                            U16((U32(at + (uint32_t)(i) * 0x4)) + 0x1B) = 0xA0;
                            break;
                        }
                    }
                    if (!((int16_t)CALL(0x1BBB5 /* sprite_list_2 */, I32(0x29F214), I32(0x29F204), U32(at + (uint32_t)(i) * 0x4), U32((U32(at + (uint32_t)(i) * 0x4)) + 0x1D)))) {
                        U16((U32(at + (uint32_t)(i) * 0x4)) + 0x1B) = 0xA0;
                    }
                } else {
                    if ((--I16((U32(at + (uint32_t)(i) * 0x4)) + 0x79)) == (int16_t)(0)) {
                        ({ int32_t t4 = ({ int32_t t3 = ((int32_t)e_sin_deg((int32_t)(I16((U32(at + (uint32_t)(i) * 0x4)) + 0x7B))) / 16); (I32((U32(at + (uint32_t)(i) * 0x4)) + 0x31) + t3); }); I32((U32(at + (uint32_t)(i) * 0x4)) + 0x8) = t4; });
                        CALL(0x121E9 /* object_set_frame */, U32(at + (uint32_t)(i) * 0x4), 0x289F48);
                        if (!((int16_t)CALL(0x1BBB5 /* sprite_list_2 */, I32(0x29F214), I32(0x29F204), U32(at + (uint32_t)(i) * 0x4), U32((U32(at + (uint32_t)(i) * 0x4)) + 0x1D)))) {
                            U16((U32(at + (uint32_t)(i) * 0x4)) + 0x1B) = 0xA0;
                        }
                    }
                }
            } else {
                if (I16((U32(at + (uint32_t)(i) * 0x4)) + 0x7D) < (int16_t)(6)) {
                    U32((U32(at + (uint32_t)(i) * 0x4)) + 0x1D) = (0x288370 + (uint32_t)(((I16((U32(at + (uint32_t)(i) * 0x4)) + 0x7D) >> 1) + 83)) * 0x58);
                    I16((U32(at + (uint32_t)(i) * 0x4)) + 0x7D)++;
                    CALL(0x121E9 /* object_set_frame */, U32(at + (uint32_t)(i) * 0x4), U32((U32(at + (uint32_t)(i) * 0x4)) + 0x1D));
                    (int16_t)CALL(0x1BC11 /* sprite_list_3 */, I32(0x29F214), I32(0x29F204), U32(at + (uint32_t)(i) * 0x4), U32((U32(at + (uint32_t)(i) * 0x4)) + 0x1D));
                } else {
                    U16((U32(at + (uint32_t)(i) * 0x4)) + 0x1B) = 0xA0;
                }
            }
        }
    }
    if ((int32_t)(U16(ring + 0x1B) >> 7 & 0x1)) {
        if (I16(ring + 0x7D) == (int16_t)(0)) {
            CALL(0x121E9 /* object_set_frame */, ring, 0x289EF0);
            (int16_t)CALL(0x1BBB5 /* sprite_list_2 */, I32(0x29F214), I32(0x29F204), ring, U32(ring + 0x1D));
            if ((I16(ring + 0x7B)++) > (int16_t)(3)) {
                BITS16(ring + 0x1B, 7, 0x1, 0);
            }
        } else {
            I16(ring + 0x7D)--;
        }
    }
    if ((((int32_t)(U16(burst + 0x1B) >> 4 & 0x1) && (int32_t)(U16((U32(at)) + 0x1B) >> 5 & 0x1)) && (int32_t)(U16((U32(at + 0x4)) + 0x1B) >> 5 & 0x1)) && (int32_t)(U16((U32(at + 0x8)) + 0x1B) >> 5 & 0x1)) {
        U16(burst + 0x1B) &= (~0xD0);
        U16(ring + 0x1B) &= (~0x80);
        U16((U32(at)) + 0x1B) &= (~0xB0);
        U16((U32(at + 0x4)) + 0x1B) &= (~0xB0);
        U16((U32(at + 0x8)) + 0x1B) &= (~0xB0);
    }
    FREE(0xC);
    return 0;
}
