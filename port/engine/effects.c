/* Made by tools/port_c.py from match/effects.c, which has the comments: not to be edited. */
#include "engine.h"

uint32_t e_objects_restart(void)
{
    int32_t i = 0;
    for (i = 0; i < 32; i++) {
        if (I32(0x29F1B8) & 0x8008) {
            U16((0x29D418 + (uint32_t)(i) * 0xBF) + 0x1B) = 0;
        } else {
            if ((int32_t)(U16((0x29D418 + (uint32_t)(i) * 0xBF) + 0x1B) >> 6 & 0x1)) {
                I32(0x29F258) = 6;
                I32(0x29F230) = (-16);
                I32(0x29F25C) = 3;
                I32(0x29F234) = (-3);
                I32(0x29F240) = 0;
                I32(0x29F244) = 0;
                CALL(U32(0x8346A + (uint32_t)(I32(0x29D418 + (uint32_t)(i) * 0xBF)) * 0x4), (0x29D418 + (uint32_t)(i) * 0xBF));
            }
        }
    }
    return 0;
}

uint32_t e_object_4C_splash(uint32_t obj)
{
    int32_t i = 0;
    int32_t n = 0;
    if (!((int32_t)(U16(obj + 0x1B) >> 7 & 0x1))) {
        U16(obj + 0x1B) |= 0xC0;
        I32(obj) = 0x4C;
        I16(obj + 0x7D) = 1;
        I16(obj + 0x7B) = 0;
        CALL(0x121E9 /* object_set_frame */, obj, 0x2927C0);
        (int32_t)e_sound_play(0x1A);
        return 0;
    }
    if (I16(obj + 0x7D) < (int16_t)(14)) {
        CALL(0x121E9 /* object_set_frame */, obj, (0x290718 + (uint32_t)(((I16(obj + 0x7D) >> 1) + 95)) * 0x58));
        (int32_t)CALL(0x1BBB5 /* sprite_list_2 */, I32(0x29F214), I32(0x29F204), obj, U32(obj + 0x1D));
        I16(obj + 0x7D)++;
    }
    I16(obj + 0x7B)++;
    if ((I16(obj + 0x7B) < (int16_t)(24)) && (I32(0x2AFEE7) & 0x1F)) {
        if ((!(I32(0x29F248) & 1)) && (int32_t)((CALL(0x3622E /* map_attr_at */, I32(0x2AFE8C), (I32(0x2AFE9C) - 1), 1) >> 12) & 0x1)) {
            n = (((int32_t)CALL0(0x72981 /* rand */) & 1) + 1);
            for (i = 0; i < n; i++) {
                ({ int32_t t2 = ({ int32_t t1 = (((int32_t)CALL0(0x72981 /* rand */) & 0xF) - 8); (I32(0x2AFE8C) + t1); }); I32(0x2AF953) = t2; });
                I32(0x2AF95F) = (I32(0x2AFE9C) - 1);
                if ((int32_t)CALL0(0x72981 /* rand */) & 1) {
                    U8(0x2AF9AD) = 0x80;
                } else {
                    U8(0x2AF9AD) = 0;
                }
                CALL(0x230B0 /* object_spawn */, 0x2AF92E, 0x4D);
            }
        }
    } else {
        if (I16(obj + 0x7D) >= (int16_t)(14)) {
            U16(obj + 0x1B) = 0;
        }
    }
    return 0;
}

uint32_t e_object_4D_bubble(uint32_t obj)
{
    if (!((int32_t)(U16(obj + 0x1B) >> 7 & 0x1))) {
        U16(obj + 0x1B) |= 0xC0;
        I32(obj) = 0x4D;
        if ((int32_t)(U8(obj + 0x7F) >> 7 & 0x1)) {
            CALL(0x121E9 /* object_set_frame */, obj, 0x292A28);
        } else {
            CALL(0x121E9 /* object_set_frame */, obj, 0x292A80);
        }
        I16(obj + 0x7D) = 0;
    } else {
        I16(obj + 0x7D)++;
        if (I32(obj + 0x7D) & 2) {
            I32(obj + 0x25)++;
        } else {
            I32(obj + 0x25)--;
        }
        I32(obj + 0x31)--;
        CALL(0x121E9 /* object_set_frame */, obj, U32(obj + 0x1D));
    }
    if ((int32_t)((CALL(0x3622E /* map_attr_at */, I32(obj + 0x25), I32(obj + 0x31), 1) >> 12) & 0x1)) {
        CALL(0x23197 /* object_draw */, obj, (uint32_t)((uint16_t)(2)));
    } else {
        U16(obj + 0x1B) = 0;
    }
    return 0;
}

uint32_t e_object_52_x_sparkle(uint32_t obj)
{
    if (!((int32_t)(U16(obj + 0x1B) >> 7 & 0x1))) {
        U16(obj + 0x1B) |= 0xC0;
        I32(obj) = 0x52;
        I32(obj + 0x25) = I32(0x2AFE8C);
        I32(obj + 0x31) = I32(0x2AFE98);
        COPY(obj + 0x7F, 0x2AFEE6, 0x1);
        CALL(0x121E9 /* object_set_frame */, obj, 0x292EF8);
        I16(obj + 0x7D) = 0;
        (int32_t)e_sound_play(0xF);
    } else {
        CALL(0x121E9 /* object_set_frame */, obj, (0x290718 + (uint32_t)(((I16(obj + 0x7D) >> 1) + 116)) * 0x58));
        I16(obj + 0x7D)++;
        if (I16(obj + 0x7D) > (int16_t)(7)) {
            U16(obj + 0x1B) = 0;
        }
    }
    if ((int32_t)(U16(obj + 0x1B) >> 7 & 0x1)) {
        CALL(0x23197 /* object_draw */, obj, (uint32_t)((uint16_t)(2)));
    }
    return 0;
}

uint32_t e_object_45_fire_wave_end(uint32_t obj)
{
    if (I32(0x29F19C) != 4) {
        U16(obj + 0x1B) = 0;
        return 0;
    }
    if (!((int32_t)(U16(obj + 0x1B) >> 7 & 0x1))) {
        U16(obj + 0x1B) |= 0xC0;
        I32(obj) = 0x45;
        I16(obj + 0x7D) = 0;
        CALL(0x121E9 /* object_set_frame */, obj, 0x289970);
    } else {
        CALL(0x121E9 /* object_set_frame */, obj, (0x288370 + (uint32_t)((I16(obj + 0x7D) + 64)) * 0x58));
        I16(obj + 0x7D)++;
        if (I16(obj + 0x7D) > (int16_t)(3)) {
            U16(obj + 0x1B) = 0;
        }
    }
    if ((int32_t)(U16(obj + 0x1B) >> 7 & 0x1)) {
        CALL(0x23197 /* object_draw */, obj, (uint32_t)((uint16_t)(2)));
    }
    return 0;
}

uint32_t e_object_46_shotgun_ice_mist(uint32_t obj)
{
    if (I32(0x29F19C) != 8) {
        U16(obj + 0x1B) = 0;
        return 0;
    }
    if (!((int32_t)(U16(obj + 0x1B) >> 7 & 0x1))) {
        U16(obj + 0x1B) |= 0xC0;
        I32(obj) = 0x46;
        I32(obj + 0x86) = (-2);
        I16(obj + 0x7D) = 0;
        CALL(0x121E9 /* object_set_frame */, obj, 0x2898C0);
    } else {
        CALL(0x121E9 /* object_set_frame */, obj, (0x288370 + (uint32_t)((((I16(obj + 0x7D) & 0xF) >> 2) + 62)) * 0x58));
        if (!(I32(obj + 0x7D) & 3)) {
            I32(obj + 0x31) += I32(obj + 0x86);
            I32(obj + 0x86)++;
        }
        I16(obj + 0x7D)++;
        if (I16(obj + 0x7D) > (int16_t)(31)) {
            U16(obj + 0x1B) = 0;
        }
    }
    if ((int32_t)(U16(obj + 0x1B) >> 7 & 0x1)) {
        CALL(0x23197 /* object_draw */, obj, (uint32_t)((uint16_t)(2)));
    }
    return 0;
}

uint32_t e_object_47_ice_sled_chip(uint32_t obj)
{
    if (I32(0x29F19C) != 8) {
        U16(obj + 0x1B) = 0;
        return 0;
    }
    if (!((int32_t)(U16(obj + 0x1B) >> 7 & 0x1))) {
        U16(obj + 0x1B) |= 0xC0;
        I16(obj + 0x7D) = 0;
        if (I32(obj) == 0x47) {
            CALL(0x121E9 /* object_set_frame */, obj, 0x289DE8);
        } else {
            CALL(0x121E9 /* object_set_frame */, obj, 0x289E40);
        }
        I32(obj) = 0x47;
    } else {
        CALL(0x121E9 /* object_set_frame */, obj, U32(obj + 0x1D));
        I16(obj + 0x7D)++;
        if (!(I32(obj + 0x7D) & 1)) {
            I32(obj + 0xA6)++;
        }
        I32(obj + 0x25) += I32(obj + 0xA2);
        I32(obj + 0x31) += I32(obj + 0xA6);
    }
    if ((int32_t)(U16(obj + 0x1B) >> 7 & 0x1)) {
        CALL(0x23197 /* object_draw */, obj, (uint32_t)((uint16_t)(2)));
    }
    return 0;
}

uint32_t e_object_49_charged_shot_stopped(uint32_t obj)
{
    if (!((int32_t)(U16(obj + 0x1B) >> 7 & 0x1))) {
        U16(obj + 0x1B) |= 0xC0;
        I32(obj) = 0x49;
        I16(obj + 0x7D) = 0;
        CALL(0x121E9 /* object_set_frame */, obj, 0x2889F8);
    } else {
        CALL(0x121E9 /* object_set_frame */, obj, (0x288370 + (uint32_t)((I16(obj + 0x7D) + 19)) * 0x58));
        I16(obj + 0x7D)++;
        if (I16(obj + 0x7D) > (int16_t)(4)) {
            U16(obj + 0x1B) = 0;
        }
    }
    if ((int32_t)(U16(obj + 0x1B) >> 7 & 0x1)) {
        CALL(0x23197 /* object_draw */, obj, (uint32_t)((uint16_t)(2)));
    }
    return 0;
}

uint32_t e_object_4A_charge_2_mark(uint32_t obj)
{
    if (I32(0x29F19C) != 0) {
        U16(obj + 0x1B) = 0;
        return 0;
    }
    if (!((int32_t)(U16(obj + 0x1B) >> 7 & 0x1))) {
        U16(obj + 0x1B) |= 0xC0;
        I32(obj) = 0x4A;
        I16(obj + 0x7D) = 0;
        CALL(0x121E9 /* object_set_frame */, obj, 0x289AD0);
    } else {
        CALL(0x121E9 /* object_set_frame */, obj, (0x288370 + (uint32_t)((I16(obj + 0x7D) + 68)) * 0x58));
        I16(obj + 0x7D)++;
        if (I16(obj + 0x7D) > (int16_t)(4)) {
            U16(obj + 0x1B) = 0;
        }
    }
    if ((int32_t)(U16(obj + 0x1B) >> 7 & 0x1)) {
        CALL(0x23197 /* object_draw */, obj, (uint32_t)((uint16_t)(2)));
    }
    return 0;
}

uint32_t e_object_4B_charge_3_mark(uint32_t obj)
{
    if (I32(0x29F19C) != 0) {
        U16(obj + 0x1B) = 0;
        return 0;
    }
    if (!((int32_t)(U16(obj + 0x1B) >> 7 & 0x1))) {
        U16(obj + 0x1B) |= 0xC0;
        I32(obj) = 0x4B;
        I16(obj + 0x7D) = 0;
        CALL(0x121E9 /* object_set_frame */, obj, 0x28A0A8);
    } else {
        CALL(0x121E9 /* object_set_frame */, obj, (0x288370 + (uint32_t)((I16(obj + 0x7D) + 85)) * 0x58));
        I16(obj + 0x7D)++;
        if (I16(obj + 0x7D) > (int16_t)(2)) {
            U16(obj + 0x1B) = 0;
        }
    }
    if ((int32_t)(U16(obj + 0x1B) >> 7 & 0x1)) {
        CALL(0x23197 /* object_draw */, obj, (uint32_t)((uint16_t)(2)));
    }
    return 0;
}

uint32_t e_object_4F_capsule_light(uint32_t obj)
{
    int32_t second = 0;
    int32_t third = 0;
    second = (I32(0x29F0E0) + 9);
    third = (I32(0x29F0E0) + 27);
    if (!((int32_t)(U16(obj + 0x1B) >> 7 & 0x1))) {
        U16(obj + 0x1B) |= 0xC0;
        I32(obj + 0x25) = I32(0x2AFE8C);
        I32(obj + 0x31) = I32(0x2AFE98);
        COPY(obj + 0x7F, 0x2AFEE6, 0x1);
        I16(obj + 0x7D) = 0;
        switch (I32(0x29F1F4)) {
        case 5:
            U32(obj + 0x1D) = (0x28A1C8 + (uint32_t)(I32(0x29F0E0)) * 0x58);
            break;
        case 2:
            U32(obj + 0x1D) = (0x28A1C8 + (uint32_t)(second) * 0x58);
            break;
        case 8:
            U32(obj + 0x1D) = (0x28A1C8 + (uint32_t)(third) * 0x58);
            break;
        default:
            U32(obj + 0x1D) = (0x28A1C8 + (uint32_t)((I32(0x29F0E0) + 18)) * 0x58);
            break;
        }
        CALL(0x121E9 /* object_set_frame */, obj, U32(obj + 0x1D));
    } else {
        switch (I32(0x29F1F4)) {
        case 5:
            U32(obj + 0x1D) = (0x28A1C8 + (uint32_t)(((I16(obj + 0x7D) >> 1) + I32(0x29F0E0))) * 0x58);
            break;
        case 2:
            U32(obj + 0x1D) = (0x28A1C8 + (uint32_t)(((I16(obj + 0x7D) >> 1) + second)) * 0x58);
            break;
        case 8:
            U32(obj + 0x1D) = (0x28A1C8 + (uint32_t)(((I16(obj + 0x7D) >> 1) + third)) * 0x58);
            break;
        default:
            U32(obj + 0x1D) = (0x28A1C8 + (uint32_t)(((I32(0x29F0E0) + 18) + (I16(obj + 0x7D) >> 1))) * 0x58);
            break;
        }
        CALL(0x121E9 /* object_set_frame */, obj, U32(obj + 0x1D));
        I16(obj + 0x7D)++;
        if (I16(obj + 0x7D) > (int16_t)(13)) {
            U16(obj + 0x1B) = 0;
            CALL(0x121E9 /* object_set_frame */, 0x2AFE67, 0x290718);
        }
    }
    if ((int32_t)(U16(obj + 0x1B) >> 7 & 0x1)) {
        CALL(0x23197 /* object_draw */, obj, (uint32_t)((uint16_t)(2)));
    }
    return 0;
}

uint32_t e_object_50_capsule_light_end(uint32_t obj)
{
    if (!((int32_t)(U16(obj + 0x1B) >> 7 & 0x1))) {
        U16(obj + 0x1B) |= 0xC0;
        I32(obj + 0x25) = I32(0x2AFE8C);
        I32(obj + 0x31) = I32(0x2AFE98);
        COPY(obj + 0x7F, 0x2AFEE6, 0x1);
        I16(obj + 0x7D) = 0;
        switch (I32(0x29F1F4)) {
        case 5:
            U32(obj + 0x1D) = (0x28A1C8 + (uint32_t)((I32(0x29F0E0) + 7)) * 0x58);
            break;
        case 2:
            U32(obj + 0x1D) = (0x28A1C8 + (uint32_t)((I32(0x29F0E0) + 16)) * 0x58);
            break;
        case 8:
            U32(obj + 0x1D) = (0x28A1C8 + (uint32_t)((I32(0x29F0E0) + 34)) * 0x58);
            break;
        default:
            U32(obj + 0x1D) = (0x28A1C8 + (uint32_t)((I32(0x29F0E0) + 25)) * 0x58);
            break;
        }
        CALL(0x121E9 /* object_set_frame */, obj, U32(obj + 0x1D));
    } else {
        switch (I32(0x29F1F4)) {
        case 5:
            if (I16(obj + 0x7D) < (int16_t)(2)) {
                U32(obj + 0x1D) = (0x28A1C8 + (uint32_t)((I32(0x29F0E0) + 7)) * 0x58);
            } else {
                if (I16(obj + 0x7D) < (int16_t)(4)) {
                    U32(obj + 0x1D) = (0x28A1C8 + (uint32_t)((I32(0x29F0E0) + 6)) * 0x58);
                } else {
                    U32(obj + 0x1D) = (0x28A1C8 + (uint32_t)((I32(0x29F0E0) + 8)) * 0x58);
                }
            }
            break;
        case 2:
            if (I16(obj + 0x7D) < (int16_t)(2)) {
                U32(obj + 0x1D) = (0x28A1C8 + (uint32_t)((I32(0x29F0E0) + 16)) * 0x58);
            } else {
                if (I16(obj + 0x7D) < (int16_t)(4)) {
                    U32(obj + 0x1D) = (0x28A1C8 + (uint32_t)((I32(0x29F0E0) + 15)) * 0x58);
                } else {
                    U32(obj + 0x1D) = (0x28A1C8 + (uint32_t)((I32(0x29F0E0) + 17)) * 0x58);
                }
            }
            break;
        case 8:
            if (I16(obj + 0x7D) < (int16_t)(2)) {
                U32(obj + 0x1D) = (0x28A1C8 + (uint32_t)((I32(0x29F0E0) + 34)) * 0x58);
            } else {
                if (I16(obj + 0x7D) < (int16_t)(4)) {
                    U32(obj + 0x1D) = (0x28A1C8 + (uint32_t)((I32(0x29F0E0) + 33)) * 0x58);
                } else {
                    U32(obj + 0x1D) = (0x28A1C8 + (uint32_t)((I32(0x29F0E0) + 35)) * 0x58);
                }
            }
            break;
        default:
            if (I16(obj + 0x7D) < (int16_t)(2)) {
                U32(obj + 0x1D) = (0x28A1C8 + (uint32_t)((I32(0x29F0E0) + 25)) * 0x58);
            } else {
                if (I16(obj + 0x7D) < (int16_t)(4)) {
                    U32(obj + 0x1D) = (0x28A1C8 + (uint32_t)((I32(0x29F0E0) + 24)) * 0x58);
                } else {
                    U32(obj + 0x1D) = (0x28A1C8 + (uint32_t)((I32(0x29F0E0) + 26)) * 0x58);
                }
            }
            break;
        }
        CALL(0x121E9 /* object_set_frame */, obj, U32(obj + 0x1D));
        I16(obj + 0x7D)++;
        if (I16(obj + 0x7D) > (int16_t)(5)) {
            U16(obj + 0x1B) = 0;
        }
    }
    if ((int32_t)(U16(obj + 0x1B) >> 7 & 0x1)) {
        CALL(0x23197 /* object_draw */, obj, (uint32_t)((uint16_t)(2)));
    }
    return 0;
}

uint32_t e_object_51_capsule_beam(uint32_t obj)
{
    if (!((int32_t)(U16(obj + 0x1B) >> 7 & 0x1))) {
        U16(obj + 0x1B) |= 0xC0;
        I16(obj + 0x7D) = 0;
        (int32_t)e_sound_play(0x40);
    } else {
        if (I16(obj + 0x7D) < (int16_t)(6)) {
            I32(obj + 0x31) += 12;
        }
        U8(obj + 0x7F) ^= 0x80;
        I16(obj + 0x7D)++;
        if (I16(obj + 0x7D) > (int16_t)(7)) {
            U16(obj + 0x1B) = 0;
        }
    }
    if ((int32_t)(U16(obj + 0x1B) >> 7 & 0x1)) {
        (int32_t)CALL(0x1BBB5 /* sprite_list_2 */, I32(0x29F214), I32(0x29F204), obj, (0x28A1C8 + (uint32_t)((I32(0x29F10C) + 31)) * 0x58));
        (int32_t)CALL(0x1BBB5 /* sprite_list_2 */, I32(0x29F214), I32(0x29F204), obj, (0x28A1C8 + (uint32_t)((I32(0x29F10C) + 32)) * 0x58));
    }
    return 0;
}

uint32_t e_object_40_mammoth_flame(uint32_t obj)
{
    int32_t i = 0;
    int32_t j = 0;
    int32_t hit = 0;
    int32_t first = 0;
    first = (I32(0x29F0D4) + 35);
    if (!((int32_t)(U16(obj + 0x1B) >> 7 & 0x1))) {
        U16(obj + 0x1B) |= 0xC0;
        U16(obj + 0x19) = 0;
        I16(obj + 0x17) = 2;
        I16(obj + 0x7D) = 0;
        I16(obj + 0x7B) = 0;
        I32(obj + 0x82) = I32(obj + 0xA2);
        CALL(0x121E9 /* object_set_frame */, obj, (0x28A1C8 + (uint32_t)(first) * 0x58));
        (int32_t)e_sound_play(0x5D);
    } else {
        if (U16(obj + 0x19) == (uint16_t)(0)) {
            I16(obj + 0x7B)++;
            U32(obj + 0x1D) = (0x28A1C8 + (uint32_t)((first + ((I16(obj + 0x7B) >> 1) % 3))) * 0x58);
            for ((hit = 0), (i = 0); i < 3; i++) {
                I32(0x29F240) = 0;
                I32(0x29F244) = 0;
                I16(obj + 0x7D)++;
                hit = (uint16_t)((int16_t)CALL(0x35F87 /* layer_render */, obj, 1, 1));
                I32(obj + 0x25) += I32(0x29F240);
                I32(obj + 0x86)--;
                if ((hit & 4) || (hit & 0x18)) {
                    U16(obj + 0x19) = 1;
                    I16(obj + 0x7B) = 0;
                    if (hit & 4) {
                        for (j = 0; j < 4; j++) {
                            if ((I32(obj + 0x25) >= I32(0x2B25E8 + (uint32_t)(j) * 0x8)) && (I32(obj + 0x25) <= I32((0x2B25E8 + (uint32_t)(j) * 0x8) + 0x4))) {
                                I32(0x2B25E8 + (uint32_t)(j) * 0x8) = 0;
                                I32((0x2B25E8 + (uint32_t)(j) * 0x8) + 0x4) = 0;
                                CALL(0x121E9 /* object_set_frame */, obj, (0x28A1C8 + (uint32_t)((I32(0x29F0D4) + 38)) * 0x58));
                                U16(obj + 0x19) = 2;
                                (int32_t)e_sound_play(0x5E);
                            }
                        }
                    }
                    break;
                }
            }
            while (I16(obj + 0x7D) >= I32(obj + 0xA6)) {
                I16(obj + 0x7D) -= I32(obj + 0xA6);
                I32(obj + 0x86)++;
                I32(obj + 0x31) += I32(0x29F244);
            }
            CALL(0x121E9 /* object_set_frame */, obj, U32(obj + 0x1D));
            (int16_t)CALL(0x2266A /* object_hurt_player */, obj);
        } else {
            I16(obj + 0x7B)++;
            if (U16(obj + 0x19) == (uint16_t)(1)) {
                if (I16(obj + 0x7B) >= (int16_t)(16)) {
                    U16(obj + 0x1B) = 0;
                    return 0;
                }
                if (I16(obj + 0x7B) >= (int16_t)(8)) {
                    I32(obj + 0x31)--;
                }
                U32(obj + 0x1D) = (0x28A1C8 + (uint32_t)(((I32(0x29F0D4) + 35) + ((I16(obj + 0x7B) >> 2) + 4))) * 0x58);
                CALL(0x121E9 /* object_set_frame */, obj, U32(obj + 0x1D));
                if (I16(obj + 0x7B) < (int16_t)(2)) {
                    (int16_t)CALL(0x2266A /* object_hurt_player */, obj);
                }
            } else {
                I32(0x29F244) = 0;
                (int16_t)CALL(0x35F87 /* layer_render */, obj, 1, 1);
                I32(obj + 0x31) += I32(0x29F244);
                I32(obj + 0x25) += (I32(0x2B2610) ? (-1) : 1);
                if (((I16(obj + 0x7B) >= (int16_t)(2)) && (I16(obj + 0x7B) <= (int16_t)(6))) && (!(I32(obj + 0x7B) & 1))) {
                    I32(obj + 0x31) -= ((I16(obj + 0x7B) >> 1) * 12);
                    I32(obj + 0xA2) = (16 - (I16(obj + 0x7B) * 2));
                    CALL(0x230B0 /* object_spawn */, obj, 0x3F);
                    I32(obj + 0x31) += ((I16(obj + 0x7B) >> 1) * 12);
                }
                U32(obj + 0x1D) = (0x28A1C8 + (uint32_t)(((I32(0x29F0D4) + 35) + ((((I16(obj + 0x7B) - 2) >> 1) % 3) + 8))) * 0x58);
                if (((I16(obj + 0x7B) >= (int16_t)(90)) || (I32(obj + 0x29) <= I32(0x2B2608))) || (I32(obj + 0x21) >= I32(0x2B2614))) {
                    U16(obj + 0x1B) = 0;
                }
                CALL(0x121E9 /* object_set_frame */, obj, U32(obj + 0x1D));
                if ((int32_t)(U16(obj + 0x1B) >> 7 & 0x1)) {
                    (int16_t)CALL(0x2266A /* object_hurt_player */, obj);
                }
            }
        }
    }
    if ((int32_t)(U16(obj + 0x1B) >> 7 & 0x1)) {
        CALL(0x23197 /* object_draw */, obj, (uint32_t)((uint16_t)(1)));
    }
    return 0;
}

uint32_t e_object_41_mammoth_oil(uint32_t obj)
{
    /* a flare has burnt it: the original writes over that, and the oil stays */
    if (MENDS && U16(obj + 0x1B) >> 7 & 1 && U16(obj + 0x19) == 1 && !I32(0x2B25E8 + (uint32_t)I16(obj + 0x79) * 8)) {
        U16(obj + 0x1B) = 0;
        I32(0x2B260C)--;
        return 0;
    }
    int32_t i = 0;
    int32_t hit = 0;
    if (!((int32_t)(U16(obj + 0x1B) >> 7 & 0x1))) {
        for (i = 0; i < (32u / 8u); i++) {
            if (!(I32(0x2B25E8 + (uint32_t)(i) * 0x8))) {
                break;
            }
        }
        if (i >= 4) {
            return 0;
        }
        U16(obj + 0x1B) |= 0x40C0;
        I16(obj + 0x7D) = 0;
        I16(obj + 0x7B) = 0;
        U16(obj + 0x19) = 0;
        I16(obj + 0x79) = i;
        I32(obj + 0x82) = I32(obj + 0xA2);
        I32(obj + 0x86) = I32(obj + 0xA6);
        U32(obj + 0x1D) = (0x28A1C8 + (uint32_t)((I32(0x29F0D4) + 27)) * 0x58);
    } else {
        if (U16(obj + 0x19) == (uint16_t)(0)) {
            I16(obj + 0x7B)++;
            U32(obj + 0x1D) = (0x28A1C8 + (uint32_t)(((I32(0x29F0D4) + 27) + ((I16(obj + 0x7B) >> 2) % 3))) * 0x58);
            I32(0x29F234) = (-10);
            I32(0x29F25C) = 10;
            hit = (uint16_t)((int16_t)CALL(0x35F87 /* layer_render */, obj, 1, 1));
            I32(obj + 0x25) += I32(0x29F240);
            I32(obj + 0x31) += I32(0x29F244);
            if (hit & 0x18) {
                U16(obj + 0x1B) = 0;
                I32(0x2B25E8 + (uint32_t)(I16(obj + 0x79)) * 0x8) = 0;
                I32((0x2B25E8 + (uint32_t)(I16(obj + 0x79)) * 0x8) + 0x4) = 0;
                I32(0x2B260C)--;
                return 0;
            }
            if (hit & 4) {
                U16(obj + 0x19) = 1;
                I16(obj + 0x7B) = 0;
                (int32_t)e_sound_play(0x5C);
            }
        } else {
            I16(obj + 0x7B)++;
            if (I16(obj + 0x7B) <= (int16_t)(13)) {
                U32(obj + 0x1D) = (0x28A1C8 + (uint32_t)(((I32(0x29F0D4) + 30) + (I16(obj + 0x7B) >> 2))) * 0x58);
            }
            CALL(0x121E9 /* object_set_frame */, obj, U32(obj + 0x1D));
            I32(obj + 0x25) += (I32(0x2B2610) ? (-1) : 1);
            I32(0x29F244) = 1;
            (int16_t)CALL(0x35F87 /* layer_render */, obj, 1, 0);
            I32(obj + 0x31) += I32(0x29F244);
        }
    }
    CALL(0x121E9 /* object_set_frame */, obj, U32(obj + 0x1D));
    I32(0x2B25E8 + (uint32_t)(I16(obj + 0x79)) * 0x8) = I32(obj + 0x21);
    I32((0x2B25E8 + (uint32_t)(I16(obj + 0x79)) * 0x8) + 0x4) = I32(obj + 0x29);
    if (((!(I32(0x2B25E8 + (uint32_t)(I16(obj + 0x79)) * 0x8))) || (I32(obj + 0x29) <= I32(0x2B2608))) || (I32(obj + 0x21) >= I32(0x2B2614))) {
        U16(obj + 0x1B) = 0;
        I32(0x2B25E8 + (uint32_t)(I16(obj + 0x79)) * 0x8) = 0;
        I32((0x2B25E8 + (uint32_t)(I16(obj + 0x79)) * 0x8) + 0x4) = 0;
        I32(0x2B260C)--;
    }
    if ((int32_t)(U16(obj + 0x1B) >> 7 & 0x1)) {
        CALL(0x23197 /* object_draw */, obj, (uint32_t)((uint16_t)(1)));
    }
    return 0;
}

uint32_t e_object_42_cruiziler_bomb(uint32_t obj)
{
    int32_t hit = 0;
    if (!((int32_t)(U16(obj + 0x1B) >> 7 & 0x1))) {
        U16(obj + 0x1B) |= 0xC2;
        I16(obj + 0x13) = 0;
        I16(obj + 0x15) = 1;
        I16(obj + 0x17) = 3;
        I32(obj + 0x82) = I32(obj + 0xA2);
        I32(obj + 0x86) = I32(obj + 0xA6);
        U32(obj + 0x1D) = (0x28A1C8 + (uint32_t)((I32(0x29F150) + 14)) * 0x58);
        I16(obj + 0x7D) = 0;
        I16(obj + 0x79) = 0;
        ({ int32_t t1 = (((int32_t)CALL0(0x72981 /* rand */) & 0x1F) + 140); I16(obj + 0x7B) = t1; });
    } else {
        if (I16(obj + 0x7B) != (int16_t)(0)) {
            I32(0x29F244) = 0;
            I16(obj + 0x7B)--;
            if ((int32_t)((CALL(0x3622E /* map_attr_at */, I32(obj + 0x25), I32(obj + 0x31), 1) >> 12) & 0x1)) {
                if ((I16(obj + 0x79) == (int16_t)(0)) && (!((int32_t)CALL0(0x72981 /* rand */) & 0x7F))) {
                    I16(obj + 0x79) = 1;
                }
                if ((I16(obj + 0x79) != (int16_t)(0)) && (I32(obj + 0x86) > (-3))) {
                    I32(0x29F244) = (-1);
                } else {
                    I16(obj + 0x79) = 0;
                }
            } else {
                I16(obj + 0x79) = 0;
            }
            I32(0x29F234) = (-10);
            I32(0x29F25C) = 10;
            hit = (uint16_t)((int16_t)CALL(0x35F87 /* layer_render */, obj, 1, 1));
            if ((int32_t)((CALL(0x3622E /* map_attr_at */, I32(obj + 0x25), I32(obj + 0x31), 1) >> 12) & 0x1)) {
                I32(0x29F240) = 0;
                I32(obj + 0x82) = 0;
                if (I32(0x29F244) != 0) {
                    I32(0x29F244) = 2;
                }
            }
            I32(obj + 0x25) += I32(0x29F240);
            I32(obj + 0x31) += I32(0x29F244);
            U32(obj + 0x1D) = (0x28A1C8 + (uint32_t)(((I32(0x29F150) + 14) + I32(0x911E0 + (uint32_t)((I16(obj + 0x7D) / 2)) * 0x4))) * 0x58);
            I16(obj + 0x7D)++;
            I16(obj + 0x7D) %= (int16_t)(8);
            if (hit & 4) {
                I16(obj + 0x7B) = 0;
            }
        } else {
            if ((int16_t)((int32_t)CALL(0x1BAB4 /* sprite_list_1 */, I32(0x29F214), I32(0x29F204), obj, U32(obj + 0x1D)))) {
                CALL(0x230B0 /* object_spawn */, obj, 0);
            }
            U16(obj + 0x1B) = 0;
        }
    }
    CALL(0x121E9 /* object_set_frame */, obj, U32(obj + 0x1D));
    if ((int32_t)(U16(obj + 0x1B) >> 7 & 0x1)) {
        if ((int16_t)CALL(0x2266A /* object_hurt_player */, obj)) {
            I16(obj + 0x7B) = 0;
        }
        (int32_t)CALL(0x1BAB4 /* sprite_list_1 */, I32(0x29F214), I32(0x29F204), obj, U32(obj + 0x1D));
    }
    return 0;
}

uint32_t e_object_43_anglerge_suction(uint32_t obj)
{
    if (!((int32_t)(U16(obj + 0x1B) >> 7 & 0x1))) {
        U16(obj + 0x1B) |= 0xC0;
        U32(obj + 0x1D) = (0x28A1C8 + (uint32_t)((I32(0x29F13C) + 45)) * 0x58);
        CALL(0x223B2 /* object_aim_at */, obj, I32(obj + 0xA2), I32(obj + 0xA6), 4);
    } else {
        I32(obj + 0x25) += I32(obj + 0xA2);
        I32(obj + 0x31) += I32(obj + 0xA6);
        CALL(0x2254A /* object_step */, obj);
        if ((--I16(obj + 0x7D)) == 0) {
            U16(obj + 0x1B) = 0;
        }
    }
    if ((int32_t)(U16(obj + 0x1B) >> 7 & 0x1)) {
        CALL(0x121E9 /* object_set_frame */, obj, U32(obj + 0x1D));
        CALL(0x23197 /* object_draw */, obj, (uint32_t)((uint16_t)(1)));
    }
    return 0;
}

uint32_t e_object_44_amenhopper_mine(uint32_t obj)
{
    int32_t hit = 0;
    if (!((int32_t)(U16(obj + 0x1B) >> 7 & 0x1))) {
        U16(obj + 0x1B) |= 0xC0;
        I16(obj + 0x17) = 1;
        U32(obj + 0x1D) = (0x28A1C8 + (uint32_t)((I32(0x29F054) + 8)) * 0x58);
        CALL(0x121E9 /* object_set_frame */, obj, U32(obj + 0x1D));
        if ((uint16_t)((uint16_t)CALL(0x3622E /* map_attr_at */, I32(obj + 0x25), I32(obj + 0x35), 1) & 0x20F1)) {
            U16(obj + 0x19) &= (~1);
            I16(obj + 0x7B) = 62;
        } else {
            U16(obj + 0x19) |= 1;
            ({ int32_t t1 = (((int32_t)CALL0(0x72981 /* rand */) % 18) + 190); I16(obj + 0x7B) = t1; });
        }
        I16(obj + 0x7D) = 0;
    } else {
        if (I16(obj + 0x7B) != (int16_t)(0)) {
            I16(obj + 0x7B)--;
            if (I32(obj + 0x19) & 1) {
                hit = (uint16_t)((int16_t)CALL(0x35F87 /* layer_render */, obj, 1, 1));
                I32(obj + 0x31) += I32(0x29F244);
                U32(obj + 0x1D) = (0x28A1C8 + (uint32_t)(((I32(0x29F054) + 8) + I32(0x911F0 + (uint32_t)((I16(obj + 0x7D) >> 1)) * 0x4))) * 0x58);
                I16(obj + 0x7D)++;
                if (I16(obj + 0x7D) > (int16_t)(9)) {
                    I16(obj + 0x7D) = 6;
                }
                if (hit & 4) {
                    I16(obj + 0x7B) = 0;
                }
            }
        } else {
            CALL(0x230B0 /* object_spawn */, obj, 0);
            U16(obj + 0x1B) = 0;
        }
    }
    if ((int32_t)(U16(obj + 0x1B) >> 7 & 0x1)) {
        CALL(0x121E9 /* object_set_frame */, obj, U32(obj + 0x1D));
        if ((int16_t)CALL(0x2266A /* object_hurt_player */, obj)) {
            I16(obj + 0x7B) = 0;
        }
        CALL(0x23197 /* object_draw */, obj, (uint32_t)((uint16_t)(1)));
    }
    return 0;
}

uint32_t e_object_65_gulpfer_suction(uint32_t obj)
{
    if (!((int32_t)(U16(obj + 0x1B) >> 7 & 0x1))) {
        U16(obj + 0x1B) |= 0xC0;
        U32(obj + 0x1D) = (0x28A1C8 + (uint32_t)((I32(0x29F17C) + 17)) * 0x58);
        CALL(0x223B2 /* object_aim_at */, obj, I32(obj + 0xA2), I32(obj + 0xA6), 4);
    } else {
        I32(obj + 0x25) += I32(obj + 0xA2);
        I32(obj + 0x31) += I32(obj + 0xA6);
        CALL(0x2254A /* object_step */, obj);
        if ((--I16(obj + 0x7D)) == 0) {
            U16(obj + 0x1B) = 0;
        }
    }
    if ((int32_t)(U16(obj + 0x1B) >> 7 & 0x1)) {
        CALL(0x121E9 /* object_set_frame */, obj, U32(obj + 0x1D));
        CALL(0x23197 /* object_draw */, obj, (uint32_t)((uint16_t)(1)));
    }
    return 0;
}

uint32_t e_object_64_gulpfer_bubble(uint32_t obj)
{
    uint32_t frame = 0;
    frame = (0x28A1C8 + (uint32_t)((I32(0x29F17C) + 18)) * 0x58);
    if (!((int32_t)(U16(obj + 0x1B) >> 7 & 0x1))) {
        U16(obj + 0x1B) |= 0xC0;
        I32(obj) = 0x64;
        I16(obj + 0x7D) = 0;
        I16(obj + 0x7B) = 0;
        CALL(0x121E9 /* object_set_frame */, obj, frame);
    } else {
        I16(obj + 0x7D)++;
        if (!(I32(obj + 0x7D) & 6)) {
            U32(obj + 0x1D) = frame;
        } else {
            if ((int16_t)(I16(obj + 0x7D) & 6) == (int16_t)(4)) {
                U32(obj + 0x1D) = (0x28A1C8 + (uint32_t)((I32(0x29F17C) + 20)) * 0x58);
            } else {
                U32(obj + 0x1D) = (0x28A1C8 + (uint32_t)((I32(0x29F17C) + 19)) * 0x58);
            }
        }
        I32(obj + 0x31) -= 2;
        CALL(0x121E9 /* object_set_frame */, obj, U32(obj + 0x1D));
    }
    if ((int32_t)((CALL(0x3622E /* map_attr_at */, I32(obj + 0x25), I32(obj + 0x2D), 1) >> 12) & 0x1)) {
        (int32_t)CALL(0x1BA58 /* sprite_list_0 */, I32(0x29F214), I32(0x29F204), obj, U32(obj + 0x1D));
        I16(obj + 0x7B) = 1;
    } else {
        if (I16(obj + 0x7B) == (int16_t)(0)) {
            if ((int32_t)(U16(obj + 0x1B) >> 7 & 0x1)) {
                (int32_t)CALL(0x1BA58 /* sprite_list_0 */, I32(0x29F214), I32(0x29F204), obj, U32(obj + 0x1D));
            }
        } else {
            U16(obj + 0x1B) = 0;
        }
    }
    return 0;
}

uint32_t e_object_4E_sea_attacker_bubble(uint32_t obj)
{
    uint32_t frame = 0;
    frame = (0x28A1C8 + (uint32_t)((I32(0x29F184) + 8)) * 0x58);
    if (!((int32_t)(U16(obj + 0x1B) >> 7 & 0x1))) {
        U16(obj + 0x1B) |= 0xC0;
        I32(obj) = 0x4E;
        I16(obj + 0x7D) = 0;
        I16(obj + 0x7B) = 0;
        CALL(0x121E9 /* object_set_frame */, obj, frame);
    } else {
        I16(obj + 0x7D)++;
        if (!(I32(obj + 0x7D) & 6)) {
            U32(obj + 0x1D) = frame;
        } else {
            if ((int16_t)(I16(obj + 0x7D) & 6) == (int16_t)(4)) {
                U32(obj + 0x1D) = (0x28A1C8 + (uint32_t)((I32(0x29F184) + 10)) * 0x58);
            } else {
                U32(obj + 0x1D) = (0x28A1C8 + (uint32_t)((I32(0x29F184) + 9)) * 0x58);
            }
        }
        I32(obj + 0x31) -= 2;
        CALL(0x121E9 /* object_set_frame */, obj, U32(obj + 0x1D));
    }
    if ((int32_t)((CALL(0x3622E /* map_attr_at */, I32(obj + 0x25), I32(obj + 0x2D), 1) >> 12) & 0x1)) {
        (int32_t)CALL(0x1BA58 /* sprite_list_0 */, I32(0x29F214), I32(0x29F204), obj, U32(obj + 0x1D));
        I16(obj + 0x7B) = 1;
    } else {
        if (I16(obj + 0x7B) == (int16_t)(0)) {
            if ((int32_t)(U16(obj + 0x1B) >> 7 & 0x1)) {
                (int32_t)CALL(0x1BA58 /* sprite_list_0 */, I32(0x29F214), I32(0x29F204), obj, U32(obj + 0x1D));
            }
        } else {
            U16(obj + 0x1B) = 0;
        }
    }
    return 0;
}

uint32_t e_object_53_cannon_disc(uint32_t obj)
{
    int32_t first = 0;
    first = (I32(0x29F078) + 5);
    if (!((int32_t)(U16(obj + 0x1B) >> 7 & 0x1))) {
        U16(obj + 0x1B) |= 0xC0;
        CALL(0x121E9 /* object_set_frame */, obj, (0x28A1C8 + (uint32_t)(first) * 0x58));
        I16(obj + 0x17) = 2;
        I16(obj + 0x7D) = 0;
    } else {
        I32(obj + 0x25) += I32(obj + 0xA2);
        CALL(0x121E9 /* object_set_frame */, obj, (0x28A1C8 + (uint32_t)((first + ((I16(obj + 0x7D) >> 2) & 3))) * 0x58));
        (int16_t)CALL(0x2266A /* object_hurt_player */, obj);
        I16(obj + 0x7D)++;
        if (I16(obj + 0x7D) > (int16_t)(63)) {
            U16(obj + 0x1B) = 0;
            CALL(0x230B0 /* object_spawn */, obj, 0);
        }
    }
    if ((int32_t)(U16(obj + 0x1B) >> 7 & 0x1)) {
        CALL(0x23197 /* object_draw */, obj, (uint32_t)((uint16_t)(1)));
    }
    return 0;
}

uint32_t e_object_54_airship_blast(uint32_t obj)
{
    int32_t first = 0;
    first = (I32(0x29F09C) + 7);
    if (!((int32_t)(U16(obj + 0x1B) >> 7 & 0x1))) {
        U16(obj + 0x1B) |= 0xC0;
        CALL(0x121E9 /* object_set_frame */, obj, (0x28A1C8 + (uint32_t)(first) * 0x58));
        I16(obj + 0x7D) = 0;
    } else {
        CALL(0x121E9 /* object_set_frame */, obj, (0x28A1C8 + (uint32_t)((first + (I16(obj + 0x7D) >> 2))) * 0x58));
        I16(obj + 0x7D)++;
        if (I16(obj + 0x7D) > (int16_t)(11)) {
            U16(obj + 0x1B) = 0;
        }
    }
    if ((int32_t)(U16(obj + 0x1B) >> 7 & 0x1)) {
        CALL(0x23197 /* object_draw */, obj, (uint32_t)((uint16_t)(2)));
    }
    return 0;
}

uint32_t e_object_55_gun_volt_wall(uint32_t obj)
{
    if (!((int32_t)(U16(obj + 0x1B) >> 7 & 0x1))) {
        U16(obj + 0x1B) |= 0xC0;
        I32(obj + 0xA6) = I32(obj + 0x31);
        I16(obj + 0x7D) = 0;
    } else {
        I16(obj + 0x7D)++;
        if (I16(obj + 0x7D) > (int16_t)(14)) {
            U16(obj + 0x1B) = 0;
        }
    }
    if ((int32_t)(U16(obj + 0x1B) >> 7 & 0x1)) {
        I32(obj + 0x31) = (I32(obj + 0xA6) + 0x20);
        CALL(0x121E9 /* object_set_frame */, obj, (0x28A1C8 + (uint32_t)(((I16(obj + 0x7D) >> 1) + I32(0x29F0A0))) * 0x58));
        CALL(0x23197 /* object_draw */, obj, (uint32_t)((uint16_t)(3)));
        I32(obj + 0x31) = (I32(obj + 0xA6) + 0x50);
        CALL(0x121E9 /* object_set_frame */, obj, (0x28A1C8 + (uint32_t)(((I32(0x29F0A0) + 8) + (I16(obj + 0x7D) >> 1))) * 0x58));
        CALL(0x23197 /* object_draw */, obj, (uint32_t)((uint16_t)(3)));
    }
    return 0;
}

uint32_t e_object_56_glass_breaking(uint32_t obj)
{
    if (!((int32_t)(U16(obj + 0x1B) >> 7 & 0x1))) {
        U16(obj + 0x1B) |= 0xC0;
        I32(obj + 0xA6) = I32(obj + 0x31);
        I16(obj + 0x7D) = 0;
    } else {
        I16(obj + 0x7D)++;
        if (I16(obj + 0x7D) > (int16_t)(2)) {
            U16(obj + 0x1B) = 0;
        }
    }
    if ((int32_t)(U16(obj + 0x1B) >> 7 & 0x1)) {
        I32(obj + 0x31) = (I32(obj + 0xA6) + 0x20);
        CALL(0x121E9 /* object_set_frame */, obj, (0x28A1C8 + (uint32_t)(((I32(0x29F0A0) + 16) + (I16(obj + 0x7D) >> 1))) * 0x58));
        CALL(0x23197 /* object_draw */, obj, (uint32_t)((uint16_t)(3)));
        I32(obj + 0x31) = (I32(obj + 0xA6) + 0x50);
        CALL(0x121E9 /* object_set_frame */, obj, (0x28A1C8 + (uint32_t)(((I32(0x29F0A0) + 18) + (I16(obj + 0x7D) >> 1))) * 0x58));
        CALL(0x23197 /* object_draw */, obj, (uint32_t)((uint16_t)(3)));
    }
    return 0;
}

uint32_t e_object_57_eagle_egg(uint32_t obj)
{
    if (!((int32_t)(U16(obj + 0x1B) >> 7 & 0x1))) {
        U16(obj + 0x1B) |= 0xC0;
        I32(obj + 0x86) = 0;
        I32(obj + 0xA2) = ((int32_t)(U8(obj + 0x7F) >> 7 & 0x1) ? (-6) : 6);
        I16(obj + 0x7D) = 0;
        CALL(0x121E9 /* object_set_frame */, obj, (0x28A1C8 + (uint32_t)((I32(0x29F064) + 16)) * 0x58));
    } else {
        I32(obj + 0x82) = 0;
        if ((int16_t)((I16(obj + 0x7D)++) & 1)) {
            if (I32(obj + 0xA2) > 0) {
                I32(obj + 0xA2)--;
            }
            if (I32(obj + 0xA2) < 0) {
                I32(obj + 0xA2)++;
            }
        }
        I32(0x29F244) = 0;
        I32(0x29F240) = I32(obj + 0xA2);
        ({ int16_t t1 = (int16_t)CALL(0x35F87 /* layer_render */, obj, 1, 1); I16(0x2AF794) = t1; });
        I32(obj + 0x25) += I32(0x29F240);
        I32(obj + 0x31) += I32(0x29F244);
        CALL(0x121E9 /* object_set_frame */, obj, (0x28A1C8 + (uint32_t)((I32(0x29F064) + 16)) * 0x58));
        if (I32(0x2AF794) & 4) {
            I32(0x2AF953) = I32(obj + 0x25);
            I32(0x2AF95F) = I32(obj + 0x31);
            ({ int32_t t2 = (((int32_t)CALL0(0x72981 /* rand */) & 7) - 4); I32(0x2AF9D0) = t2; });
            ({ int32_t t3 = (((int32_t)CALL0(0x72981 /* rand */) & 3) - 5); I32(0x2AF9D4) = t3; });
            U32(0x2AF94B) = (0x28A1C8 + (uint32_t)((I32(0x29F064) + 17)) * 0x58);
            CALL(0x230B0 /* object_spawn */, 0x2AF92E, 0x28);
            ({ int32_t t4 = (((int32_t)CALL0(0x72981 /* rand */) & 7) - 4); I32(0x2AF9D0) = t4; });
            ({ int32_t t5 = (((int32_t)CALL0(0x72981 /* rand */) & 3) - 5); I32(0x2AF9D4) = t5; });
            CALL(0x230B0 /* object_spawn */, 0x2AF92E, 0x28);
            ({ int32_t t6 = (((int32_t)CALL0(0x72981 /* rand */) & 7) - 4); I32(0x2AF9D0) = t6; });
            ({ int32_t t7 = (((int32_t)CALL0(0x72981 /* rand */) & 3) - 5); I32(0x2AF9D4) = t7; });
            CALL(0x230B0 /* object_spawn */, 0x2AF92E, 0x28);
            I32(0x2AF953) = I32(obj + 0x25);
            I32(0x2AF95F) = I32(obj + 0x31);
            U8(0x2AF9AD) = 0x80;
            I32(0x2AF9D0) = (-4);
            I32(0x2AF9D4) = (-3);
            CALL(0x230B0 /* object_spawn */, 0x2AF92E, 0x58);
            U8(0x2AF9AD) = 0;
            I32(0x2AF9D0) = 4;
            I32(0x2AF9D4) = (-3);
            CALL(0x230B0 /* object_spawn */, 0x2AF92E, 0x58);
            U8(0x2AF9AD) = 0x80;
            I32(0x2AF9D0) = (-4);
            I32(0x2AF9D4) = 3;
            CALL(0x230B0 /* object_spawn */, 0x2AF92E, 0x58);
            U8(0x2AF9AD) = 0;
            I32(0x2AF9D0) = 4;
            I32(0x2AF9D4) = 3;
            CALL(0x230B0 /* object_spawn */, 0x2AF92E, 0x58);
            U16(obj + 0x1B) = 0;
        }
    }
    if ((int32_t)(U16(obj + 0x1B) >> 7 & 0x1)) {
        CALL(0x23197 /* object_draw */, obj, (uint32_t)((uint16_t)(2)));
    }
    return 0;
}

uint32_t e_object_58_eagle_chick(uint32_t obj)
{
    if (!((int32_t)(U16(obj + 0x1B) >> 7 & 0x1))) {
        U16(obj + 0x1B) |= 0xC2;
        I16(obj + 0x15) = 1;
        I16(obj + 0x13) = 1;
        I16(obj + 0x17) = 1;
        I16(obj + 0x7D) = 0;
        I16(obj + 0x7B) = 0;
        CALL(0x121E9 /* object_set_frame */, obj, (0x28A1C8 + (uint32_t)((I32(0x29F064) + 18)) * 0x58));
    } else {
        if (I16(obj + 0x15) > (int16_t)(0)) {
            I32(obj + 0x25) += I32(obj + 0xA2);
            I32(obj + 0x31) += I32(obj + 0xA6);
            I16(obj + 0x7B)++;
            if (I16(obj + 0x7B) > (int16_t)(7)) {
                if (I16(obj + 0x7B) == (int16_t)(8)) {
                    CALL(0x223B2 /* object_aim_at */, obj, I32(0x2AFE8C), I32(0x2AFE98), 4);
                    if (I32(obj + 0x25) > I32(0x2AFE8C)) {
                        U8(obj + 0x7F) = 0x80;
                    } else {
                        U8(obj + 0x7F) = 0;
                    }
                } else {
                    I16(obj + 0x7B) = 8;
                }
                CALL(0x2254A /* object_step */, obj);
            }
            I16(obj + 0x7D)++;
            if (I16(obj + 0x7D) > (int16_t)(5)) {
                I16(obj + 0x7D) = 0;
            }
            CALL(0x121E9 /* object_set_frame */, obj, (0x28A1C8 + (uint32_t)(((I32(0x29F064) + 18) + (I16(obj + 0x7D) >> 1))) * 0x58));
        } else {
            U16(obj + 0x1B) = 0;
        }
    }
    if ((int32_t)(U16(obj + 0x1B) >> 7 & 0x1)) {
        if ((int16_t)CALL(0x2266A /* object_hurt_player */, obj)) {
            U16(obj + 0x1B) = 0;
        }
        CALL(0x23197 /* object_draw */, obj, (uint32_t)((uint16_t)(2)));
    }
    return 0;
}

uint32_t e_object_59_slimer_flash(uint32_t obj)
{
    int32_t first = 0;
    first = (I32(0x29F044) + 16);
    if (!((int32_t)(U16(obj + 0x1B) >> 7 & 0x1))) {
        U16(obj + 0x1B) |= 0xC0;
        U16(obj + 0x19) = 0;
        I16(obj + 0x7D) = 0;
        CALL(0x121E9 /* object_set_frame */, obj, (0x28A1C8 + (uint32_t)(first) * 0x58));
    } else {
        CALL(0x121E9 /* object_set_frame */, obj, (0x28A1C8 + (uint32_t)((first + (I16(obj + 0x7D) >> 1))) * 0x58));
        I16(obj + 0x7D)++;
        if (I16(obj + 0x7D) > (int16_t)(3)) {
            U16(obj + 0x1B) = 0;
        }
    }
    if ((int32_t)(U16(obj + 0x1B) >> 7 & 0x1)) {
        CALL(0x23197 /* object_draw */, obj, (uint32_t)((uint16_t)(2)));
    }
    return 0;
}

uint32_t e_object_5A_slimer_foam(uint32_t obj)
{
    if (!((int32_t)(U16(obj + 0x1B) >> 7 & 0x1))) {
        U16(obj + 0x1B) |= 0xC0;
        U16(obj + 0x19) = 0;
        I16(obj + 0x17) = 4;
        I16(obj + 0x7D) = 0;
        I32(obj + 0x82) = 0;
        I32(obj + 0x86) = 0;
        CALL(0x121E9 /* object_set_frame */, obj, (0x28A1C8 + (uint32_t)((I32(0x29F044) + 18)) * 0x58));
        (int32_t)e_sound_play(0x31);
    } else {
        I32(0x29F258) = 32;
        I32(0x29F244) = 32;
        I32(0x29F240) = 0;
        I32(obj + 0x86) = 0;
        ({ int16_t t1 = (int16_t)CALL(0x35F87 /* layer_render */, obj, 1, 0); I16(0x2AF794) = t1; });
        I32(obj + 0x25) += I32(0x29F240);
        I32(obj + 0x31) += I32(0x29F244);
        if (!((int16_t)(I16(0x2AF794) & 4))) {
            U16(obj + 0x19) |= 1;
            I16(obj + 0x7D) ^= 1;
            CALL(0x121E9 /* object_set_frame */, obj, (0x28A1C8 + (uint32_t)(((I32(0x29F044) + 18) + I16(obj + 0x7D))) * 0x58));
        } else {
            if (I16(obj + 0x7D) < (int16_t)(2)) {
                I16(obj + 0x7D) = 2;
                I32(obj + 0xA6) = (-1);
                CALL(0x230B0 /* object_spawn */, obj, 0x5B);
            }
            CALL(0x121E9 /* object_set_frame */, obj, (0x28A1C8 + (uint32_t)(((I32(0x29F044) + 18) + (I16(obj + 0x7D) >> 1))) * 0x58));
            I16(obj + 0x7D)++;
            if (I16(obj + 0x7D) > (int16_t)(7)) {
                U16(obj + 0x1B) = 0;
            }
        }
    }
    if ((int32_t)(U16(obj + 0x1B) >> 7 & 0x1)) {
        (int16_t)CALL(0x2266A /* object_hurt_player */, obj);
        CALL(0x23197 /* object_draw */, obj, (uint32_t)((uint16_t)(1)));
    }
    return 0;
}

uint32_t e_object_5B_slimer_splash(uint32_t obj)
{
    int32_t first = 0;
    first = (I32(0x29F044) + 11);
    if (!((int32_t)(U16(obj + 0x1B) >> 7 & 0x1))) {
        U16(obj + 0x1B) |= 0xC0;
        U16(obj + 0x19) = 0;
        I16(obj + 0x7D) = 0;
        CALL(0x121E9 /* object_set_frame */, obj, (0x28A1C8 + (uint32_t)(first) * 0x58));
    } else {
        I32(obj + 0x31) += I32(obj + 0xA6);
        CALL(0x121E9 /* object_set_frame */, obj, (0x28A1C8 + (uint32_t)((first + (I16(obj + 0x7D) >> 1))) * 0x58));
        I16(obj + 0x7D)++;
        if (I16(obj + 0x7D) > (int16_t)(9)) {
            U16(obj + 0x1B) = 0;
        }
    }
    if ((int32_t)(U16(obj + 0x1B) >> 7 & 0x1)) {
        CALL(0x23197 /* object_draw */, obj, (uint32_t)((uint16_t)(1)));
    }
    return 0;
}

uint32_t e_object_5C_slimer_drop(uint32_t obj)
{
    uint32_t frame = 0;
    frame = (0x28A1C8 + (uint32_t)((I32(0x29F044) + 23)) * 0x58);
    if (!((int32_t)(U16(obj + 0x1B) >> 7 & 0x1))) {
        U16(obj + 0x1B) |= 0xC0;
        U16(obj + 0x19) = 0;
        I32(obj + 0x86) = I32(obj + 0xA6);
        CALL(0x121E9 /* object_set_frame */, obj, frame);
    } else {
        I32(obj + 0x25) += I32(obj + 0xA2);
        I32(obj + 0x31) += I32(obj + 0x86);
        CALL(0x121E9 /* object_set_frame */, obj, frame);
        I32(obj + 0x86)++;
        if (I32(obj + 0x86) > 12) {
            I32(obj + 0x86) = 12;
        }
    }
    if ((int32_t)(U16(obj + 0x1B) >> 7 & 0x1)) {
        CALL(0x23197 /* object_draw */, obj, (uint32_t)((uint16_t)(2)));
    }
    return 0;
}

uint32_t e_object_5D_slimer_foam_trap(uint32_t obj)
{
    int16_t hit = 0;
    if (!((int32_t)(U16(obj + 0x1B) >> 7 & 0x1))) {
        U16(obj + 0x1B) |= 0xC0;
        U16(obj + 0x19) = 0;
        I16(obj + 0x7D) = 2;
        I16(obj + 0x7B) = 0;
        I32(obj + 0x86) = I32(obj + 0xA6);
        CALL(0x121E9 /* object_set_frame */, obj, (0x28A1C8 + (uint32_t)((I32(0x29F044) + 23)) * 0x58));
    } else {
        if (I16(obj + 0x7D) < (int16_t)(8)) {
            I32(0x29F234) = (-6);
            I32(0x29F25C) = 6;
            I32(0x29F244) = 0;
            I32(0x29F240) = I32(obj + 0xA2);
            I32(obj + 0x82) = 0;
            ({ int16_t t1 = (hit = (int16_t)CALL(0x35F87 /* layer_render */, obj, 1, 1)); I16(0x2AF794) = t1; });
            I32(obj + 0x25) += I32(0x29F240);
            I32(obj + 0x31) += I32(0x29F244);
            if (!((int16_t)(hit & 4))) {
                if ((int16_t)(hit & 0x18)) {
                    I32(obj + 0xA2) = (-(I32(obj + 0xA2)));
                }
                if ((int16_t)((int16_t)CALL(0x3617B /* hitbox_collide */, 0x2AFE67, obj) & 2)) {
                    if (I32(0x2AFE67) == 3) {
                        I32(obj + 0x25) = I32(0x2AFE8C);
                        I32(obj + 0x31) = I32(0x2AFE98);
                        I32(obj + 0xA2) = 0;
                        I32(0x2AFE67) = 21;
                        if (I32(0x2AFEE7) & 0x1F) {
                            I32(obj + 0x86) = I32(0x2AFEED);
                        }
                    }
                    CALL(0x121E9 /* object_set_frame */, obj, (0x28A1C8 + (uint32_t)((I32(0x29F044) + 31)) * 0x58));
                } else {
                    if (I32(obj + 0x86) < 0) {
                        CALL(0x121E9 /* object_set_frame */, obj, (0x28A1C8 + (uint32_t)((I32(0x29F044) + 23)) * 0x58));
                    } else {
                        CALL(0x121E9 /* object_set_frame */, obj, (0x28A1C8 + (uint32_t)((I32(0x29F044) + 22)) * 0x58));
                    }
                }
            } else {
                CALL(0x121E9 /* object_set_frame */, obj, (0x28A1C8 + (uint32_t)(((I32(0x29F044) + 22) + (I16(obj + 0x7D) >> 1))) * 0x58));
                I16(obj + 0x7D)++;
            }
        } else {
            if (I16(obj + 0x7B) < (int16_t)(72)) {
                if ((int16_t)((int16_t)CALL(0x3617B /* hitbox_collide */, 0x2AFE67, obj) & 2)) {
                    if (I32(0x2AFE67) == 3) {
                        I32(0x2AFE67) = 21;
                        I32(obj + 0x25) = I32(0x2AFE8C);
                    }
                    CALL(0x121E9 /* object_set_frame */, obj, (0x28A1C8 + (uint32_t)(((I32(0x29F044) + 29) + ((I16(obj + 0x7B) >> 2) & 1))) * 0x58));
                } else {
                    CALL(0x121E9 /* object_set_frame */, obj, (0x28A1C8 + (uint32_t)(((I32(0x29F044) + 26) + I32(0x91204 + (uint32_t)(((I16(obj + 0x7B) >> 2) & 3)) * 0x4))) * 0x58));
                }
                I16(obj + 0x7B)++;
                if (((I32(0x2AFE67) == 21) && (int16_t)((int16_t)CALL(0x3617B /* hitbox_collide */, 0x2AFE67, obj) & 2)) && (uint8_t)(U8(0x9291C) & 3)) {
                    I16(obj + 0x7B)++;
                }
            } else {
                if ((I32(0x2AFE67) == 21) && (int16_t)((int16_t)CALL(0x3617B /* hitbox_collide */, 0x2AFE67, obj) & 2)) {
                    I32(0x2AFE67) = 3;
                }
                CALL(0x121E9 /* object_set_frame */, obj, (0x28A1C8 + (uint32_t)(((I32(0x29F044) + 31) + ((I16(obj + 0x7B) - 72) >> 1))) * 0x58));
                I16(obj + 0x7B)++;
                if (I16(obj + 0x7B) > (int16_t)(81)) {
                    U16(obj + 0x1B) = 0;
                }
            }
        }
    }
    if ((int32_t)(U16(obj + 0x1B) >> 7 & 0x1)) {
        CALL(0x23197 /* object_draw */, obj, (uint32_t)((uint16_t)(2)));
    }
    return 0;
}

uint32_t e_object_5E_vile_field_piece(uint32_t obj)
{
    int32_t first = 0;
    first = (I32(0x29F03C) + 12);
    if (!((int32_t)(U16(obj + 0x1B) >> 7 & 0x1))) {
        U16(obj + 0x1B) |= 0xC0;
        CALL(0x121E9 /* object_set_frame */, obj, (0x28A1C8 + (uint32_t)(first) * 0x58));
        I16(obj + 0x7D) = 0;
    } else {
        I32(obj + 0x25) += I32(obj + 0xA2);
        I32(obj + 0x31) += I32(obj + 0xA6);
        CALL(0x121E9 /* object_set_frame */, obj, (0x28A1C8 + (uint32_t)((first + ((I16(obj + 0x7D) >> 1) & 1))) * 0x58));
        I16(obj + 0x7D)++;
    }
    if ((int32_t)(U16(obj + 0x1B) >> 7 & 0x1)) {
        CALL(0x23197 /* object_draw */, obj, (uint32_t)((uint16_t)(2)));
    }
    return 0;
}

uint32_t e_object_5F_vile_stun_shot(uint32_t obj)
{
    int32_t first = 0;
    first = (I32(0x29F03C) + 12);
    if (!((int32_t)(U16(obj + 0x1B) >> 7 & 0x1))) {
        U16(obj + 0x1B) |= 0xC0;
        CALL(0x121E9 /* object_set_frame */, obj, (0x28A1C8 + (uint32_t)(first) * 0x58));
        I16(obj + 0x7D) = 0;
    } else {
        I32(obj + 0x25) += I32(obj + 0xA2);
        CALL(0x121E9 /* object_set_frame */, obj, (0x28A1C8 + (uint32_t)((first + ((I16(obj + 0x7D) >> 1) & 1))) * 0x58));
        I16(obj + 0x7D)++;
        if ((int16_t)((int16_t)CALL(0x3617B /* hitbox_collide */, 0x2AFE67, obj) & 2) && (I32(0x2AFE67) != 22)) {
            U16(obj + 0x1B) = 0;
            I32(0x2AFE67) = 22;
            I16(0x2AFEE2) = 0;
            CALL(0x230B0 /* object_spawn */, 0x2AFE67, 0xF);
            if ((int32_t)(U16(0x2AFE82) >> 5 & 0x1)) {
                BITS16(0x2AFE82, 5, 0x1, 0);
                I16(0x2AFEE0) = 0;
            }
        }
    }
    if ((int32_t)(U16(obj + 0x1B) >> 7 & 0x1)) {
        CALL(0x23197 /* object_draw */, obj, (uint32_t)((uint16_t)(2)));
    }
    return 0;
}

uint32_t e_object_60_vile_bomb(uint32_t obj)
{
    I32(0x29F240) = 0;
    I32(0x29F244) = 0;
    if (!((int32_t)(U16(obj + 0x1B) >> 7 & 0x1))) {
        U16(obj + 0x1B) |= 0xC0;
        CALL(0x121E9 /* object_set_frame */, obj, (0x28A1C8 + (uint32_t)((I32(0x29F03C) + 14)) * 0x58));
        I32(obj + 0x86) = 0;
        if ((int32_t)(U8(obj + 0x7F) >> 7 & 0x1)) {
            I32(obj + 0xA2) = (-(I32(obj + 0xA2)));
        }
    } else {
        I32(0x29F240) = I32(obj + 0xA2);
        I32(obj + 0x82) = 0;
        ({ int16_t t1 = (int16_t)CALL(0x35F87 /* layer_render */, obj, 1, 3); I16(0x2AF794) = t1; });
        I32(obj + 0x25) += I32(0x29F240);
        I32(obj + 0x31) += I32(0x29F244);
        CALL(0x121E9 /* object_set_frame */, obj, (0x28A1C8 + (uint32_t)((I32(0x29F03C) + 14)) * 0x58));
        if (I32(0x2AF794) & 4) {
            I32(0x2AF953) = I32(obj + 0x25);
            I32(0x2AF95F) = I32(obj + 0x31);
            COPY(0x2AF9AD, obj + 0x7F, 0x1);
            I32(0x2AF9D0) = 8;
            CALL(0x230B0 /* object_spawn */, 0x2AF92E, 0x61);
            I32(0x2AF9D0) = (-8);
            CALL(0x230B0 /* object_spawn */, 0x2AF92E, 0x61);
            U16(obj + 0x1B) = 0;
        }
    }
    if ((int32_t)(U16(obj + 0x1B) >> 7 & 0x1)) {
        CALL(0x23197 /* object_draw */, obj, (uint32_t)((uint16_t)(1)));
    }
    return 0;
}

uint32_t e_object_61_vile_floor_fire(uint32_t obj)
{
    if (!((int32_t)(U16(obj + 0x1B) >> 7 & 0x1))) {
        U16(obj + 0x1B) |= 0xC0;
        I16(obj + 0x17) = 4;
        CALL(0x121E9 /* object_set_frame */, obj, 0x2889F8);
        I16(obj + 0x7D) = 0;
    } else {
        I32(obj + 0x25) += I32(obj + 0xA2);
        I16(obj + 0x7D)++;
        if (I16(obj + 0x7D) < (int16_t)(2)) {
            CALL(0x121E9 /* object_set_frame */, obj, 0x2889F8);
        } else {
            CALL(0x121E9 /* object_set_frame */, obj, (0x28A1C8 + (uint32_t)(((I32(0x29F03C) + 10) + ((I16(obj + 0x7D) >> 1) & 1))) * 0x58));
        }
        (int16_t)CALL(0x2266A /* object_hurt_player */, obj);
    }
    if ((int32_t)(U16(obj + 0x1B) >> 7 & 0x1)) {
        CALL(0x23197 /* object_draw */, obj, (uint32_t)((uint16_t)(1)));
    }
    return 0;
}

uint32_t e_object_62_bospider_crawler(uint32_t obj)
{
    int32_t step = 0;
    I32(0x29F240) = 0;
    I32(0x29F244) = 0;
    if (!((int32_t)(U16(obj + 0x1B) >> 7 & 0x1))) {
        U16(obj + 0x1B) |= 0xC2;
        U16(obj + 0x19) = 0;
        I16(obj + 0x15) = 2;
        I16(obj + 0x13) = 3;
        I16(obj + 0x17) = 4;
        U8(obj + 0x7F) = 0;
        I32(obj + 0x86) = I32(obj + 0xA6);
        I16(obj + 0x7D) = 0;
        I16(obj + 0x7B) = 0;
        CALL(0x121E9 /* object_set_frame */, obj, (0x28A1C8 + (uint32_t)((I32(0x29F040) + 8)) * 0x58));
    } else {
        if (I16(obj + 0x15) <= (int16_t)(0)) {
            U16(obj + 0x1B) = 0;
            U16(obj + 0x19) = 0;
        } else {
            if (U16(obj + 0x19) == (uint16_t)(0)) {
                I32(0x29F240) = I32(obj + 0xA2);
                I32(obj + 0x82) = 0;
                ({ int16_t t1 = (int16_t)CALL(0x35F87 /* layer_render */, obj, 1, 3); I16(0x2AF794) = t1; });
                I32(obj + 0x25) += I32(0x29F240);
                I32(obj + 0x31) += I32(0x29F244);
                CALL(0x121E9 /* object_set_frame */, obj, (0x28A1C8 + (uint32_t)((I32(0x29F040) + 8)) * 0x58));
                if (I32(0x2AF794) & 4) {
                    U16(obj + 0x19) = 1;
                    I16(obj + 0x7D) = 0;
                }
            } else {
                if (U16(obj + 0x19) == (uint16_t)(1)) {
                    I16(obj + 0x7D)++;
                    if (I16(obj + 0x7D) < (int16_t)(6)) {
                        CALL(0x121E9 /* object_set_frame */, obj, (0x28A1C8 + (uint32_t)((I32(0x29F040) + 9)) * 0x58));
                    } else {
                        if (I16(obj + 0x7D) < (int16_t)(8)) {
                            CALL(0x121E9 /* object_set_frame */, obj, (0x28A1C8 + (uint32_t)((I32(0x29F040) + 10)) * 0x58));
                        } else {
                            if (I16(obj + 0x7D) < (int16_t)(10)) {
                                CALL(0x121E9 /* object_set_frame */, obj, (0x28A1C8 + (uint32_t)((I32(0x29F040) + 11)) * 0x58));
                            } else {
                                if (I16(obj + 0x7D) < (int16_t)(12)) {
                                    CALL(0x121E9 /* object_set_frame */, obj, (0x28A1C8 + (uint32_t)((I32(0x29F040) + 10)) * 0x58));
                                } else {
                                    if (I32(0x2AFE8C) < I32(obj + 0x25)) {
                                        U8(obj + 0x7F) = 0x80;
                                        step = (-((I32(obj + 0xA2) < 0) ? (-(I32(obj + 0xA2))) : I32(obj + 0xA2)));
                                        I32(obj + 0xA2) = step;
                                    } else {
                                        U8(obj + 0x7F) = 0;
                                        step = ((I32(obj + 0xA2) < 0) ? (-(I32(obj + 0xA2))) : I32(obj + 0xA2));
                                        I32(obj + 0xA2) = step;
                                    }
                                    CALL(0x121E9 /* object_set_frame */, obj, (0x28A1C8 + (uint32_t)((I32(0x29F040) + 9)) * 0x58));
                                    U16(obj + 0x19) = 2;
                                    I16(obj + 0x7D) = 0;
                                }
                            }
                        }
                    }
                } else {
                    if (U16(obj + 0x19) == (uint16_t)(2)) {
                        I32(0x29F240) = I32(obj + 0xA2);
                        I32(obj + 0x82) = 0;
                        ({ int16_t t2 = (int16_t)CALL(0x35F87 /* layer_render */, obj, 1, 3); I16(0x2AF794) = t2; });
                        I32(obj + 0x25) += I32(0x29F240);
                        I32(obj + 0x31) += I32(0x29F244);
                        I16(obj + 0x7D)++;
                        CALL(0x121E9 /* object_set_frame */, obj, (0x28A1C8 + (uint32_t)(((I32(0x29F040) + 9) + ((I16(obj + 0x7D) >> 1) & 1))) * 0x58));
                        if (I32(0x2AF794) & 0x18) {
                            if ((I16(obj + 0x7B)++) < (int16_t)(2)) {
                                CALL(0x121E9 /* object_set_frame */, obj, (0x28A1C8 + (uint32_t)((I32(0x29F040) + 12)) * 0x58));
                            } else {
                                CALL(0x121E9 /* object_set_frame */, obj, (0x28A1C8 + (uint32_t)((I32(0x29F040) + 13)) * 0x58));
                                U16(obj + 0x19) = 3;
                                I16(obj + 0x7D) = 0;
                            }
                        }
                    } else {
                        I32(obj + 0x31) -= ((I32(obj + 0xA2) < 0) ? (-(I32(obj + 0xA2))) : I32(obj + 0xA2));
                        I16(obj + 0x7D)++;
                        CALL(0x121E9 /* object_set_frame */, obj, (0x28A1C8 + (uint32_t)(((I32(0x29F040) + 13) + ((I16(obj + 0x7D) >> 1) & 1))) * 0x58));
                    }
                }
            }
        }
    }
    if ((int32_t)(U16(obj + 0x1B) >> 7 & 0x1)) {
        (int16_t)CALL(0x2266A /* object_hurt_player */, obj);
        if ((!((int16_t)((int32_t)CALL(0x1BAB4 /* sprite_list_1 */, I32(0x29F214), I32(0x29F204), obj, U32(obj + 0x1D))))) && (U16(obj + 0x19) != (uint16_t)(0))) {
            U16(obj + 0x1B) = 0;
        }
    }
    return 0;
}

uint32_t e_object_63_rangda_shot(uint32_t obj)
{
    int32_t first = 0;
    first = (I32(0x29F048) + 10);
    if (!((int32_t)(U16(obj + 0x1B) >> 7 & 0x1))) {
        U16(obj + 0x1B) |= 0xC0;
        I16(obj + 0x17) = 2;
        I16(obj + 0x7D) = 0;
        U8(obj + 0x7F) = 0;
    } else {
        I32(obj + 0x25) += I32(obj + 0xA2);
        I32(obj + 0x31) += I32(obj + 0xA6);
        I16(obj + 0x7D)++;
        first += ((I16(obj + 0x7D) >> 1) & 1);
    }
    CALL(0x121E9 /* object_set_frame */, obj, (0x28A1C8 + (uint32_t)(first) * 0x58));
    if ((int32_t)(U16(obj + 0x1B) >> 7 & 0x1)) {
        (int16_t)CALL(0x2266A /* object_hurt_player */, obj);
        CALL(0x23197 /* object_draw */, obj, (uint32_t)((uint16_t)(1)));
    }
    return 0;
}

uint32_t e_object_66_d_rex_vent(uint32_t obj)
{
    int32_t first = 0;
    first = (I32(0x29F058) + 17);
    if (!((int32_t)(U16(obj + 0x1B) >> 7 & 0x1))) {
        U16(obj + 0x1B) |= 0xC0;
        I32(obj) = 0x66;
        I16(obj + 0x7D) = 0;
        CALL(0x121E9 /* object_set_frame */, obj, (0x28A1C8 + (uint32_t)(first) * 0x58));
    } else {
        CALL(0x121E9 /* object_set_frame */, obj, (0x28A1C8 + (uint32_t)((first + (I16(obj + 0x7D) >> 2))) * 0x58));
        I16(obj + 0x7D)++;
        if (I16(obj + 0x7D) >= (int16_t)(16)) {
            U16(obj + 0x1B) = 0;
        }
    }
    if ((int32_t)(U16(obj + 0x1B) >> 7 & 0x1)) {
        CALL(0x23197 /* object_draw */, obj, (uint32_t)((uint16_t)(3)));
    }
    return 0;
}

uint32_t e_object_67_d_rex_vent_2(uint32_t obj)
{
    int32_t first = 0;
    first = (I32(0x29F058) + 21);
    if (!((int32_t)(U16(obj + 0x1B) >> 7 & 0x1))) {
        U16(obj + 0x1B) |= 0xC0;
        I32(obj) = 0x67;
        I16(obj + 0x7D) = 0;
        CALL(0x121E9 /* object_set_frame */, obj, (0x28A1C8 + (uint32_t)(first) * 0x58));
    } else {
        CALL(0x121E9 /* object_set_frame */, obj, (0x28A1C8 + (uint32_t)((first + (I16(obj + 0x7D) >> 2))) * 0x58));
        I16(obj + 0x7D)++;
        if (I16(obj + 0x7D) >= (int16_t)(16)) {
            U16(obj + 0x1B) = 0;
        }
    }
    if ((int32_t)(U16(obj + 0x1B) >> 7 & 0x1)) {
        CALL(0x23197 /* object_draw */, obj, (uint32_t)((uint16_t)(3)));
    }
    return 0;
}

uint32_t e_object_68_velguarder_flame(uint32_t obj)
{
    if (!((int32_t)(U16(obj + 0x1B) >> 7 & 0x1))) {
        U16(obj + 0x1B) |= 0xC0;
        I32(obj) = 0x68;
        I16(obj + 0x17) = 4;
        I16(obj + 0x7D) = 0;
        CALL(0x121E9 /* object_set_frame */, obj, (0x28A1C8 + (uint32_t)((I32(0x29F05C) + 32)) * 0x58));
    } else {
        I32(obj + 0x25) += I32(obj + 0xA2);
        I32(obj + 0x31) += I32(obj + 0xA6);
        I32(obj + 0xA6)--;
        if (I32(obj + 0xA6) < (-8)) {
            I32(obj + 0xA6) = (-8);
        }
        CALL(0x121E9 /* object_set_frame */, obj, (0x28A1C8 + (uint32_t)(((I32(0x29F05C) + 32) + (I16(obj + 0x7D) >> 1))) * 0x58));
        I16(obj + 0x7D)++;
        if (I16(obj + 0x7D) > (int16_t)(5)) {
            I16(obj + 0x7D) = 0;
        }
    }
    if ((int32_t)(U16(obj + 0x1B) >> 7 & 0x1)) {
        (int16_t)CALL(0x2266A /* object_hurt_player */, obj);
        if ((!((int16_t)((int32_t)CALL(0x1BBB5 /* sprite_list_2 */, I32(0x29F214), I32(0x29F204), obj, U32(obj + 0x1D))))) && (I32(obj + 0xA6) < (-7))) {
            U16(obj + 0x1B) = 0;
        }
    }
    return 0;
}

uint32_t e_object_69_velguarder_flame_2(uint32_t obj)
{
    if (!((int32_t)(U16(obj + 0x1B) >> 7 & 0x1))) {
        U16(obj + 0x1B) |= 0xC0;
        I32(obj) = 0x69;
        I16(obj + 0x17) = 4;
        I16(obj + 0x7D) = 0;
        CALL(0x121E9 /* object_set_frame */, obj, (0x28A1C8 + (uint32_t)((I32(0x29F05C) + 28)) * 0x58));
    } else {
        I32(obj + 0x25) += I32(obj + 0xA2);
        I32(obj + 0x31) += I32(obj + 0xA6);
        I32(obj + 0xA6)++;
        if (I32(obj + 0xA6) > 16) {
            I32(obj + 0xA6) = 16;
        }
        I16(obj + 0x7D)++;
        CALL(0x121E9 /* object_set_frame */, obj, (0x28A1C8 + (uint32_t)(((I32(0x29F05C) + 28) + ((I16(obj + 0x7D) >> 1) & 3))) * 0x58));
    }
    if ((int32_t)(U16(obj + 0x1B) >> 7 & 0x1)) {
        (int16_t)CALL(0x2266A /* object_hurt_player */, obj);
        CALL(0x23197 /* object_draw */, obj, (uint32_t)((uint16_t)(2)));
    }
    return 0;
}

uint32_t e_object_6A_sigma_shot(uint32_t obj)
{
    if (!((int32_t)(U16(obj + 0x1B) >> 7 & 0x1))) {
        U16(obj + 0x1B) |= 0xC0;
        I32(obj) = 0x6A;
        I16(obj + 0x17) = 8;
        I16(obj + 0x7D) = 0;
        CALL(0x223B2 /* object_aim_at */, obj, I32(obj + 0xA2), I32(obj + 0xA6), 9);
        CALL(0x121E9 /* object_set_frame */, obj, (0x28A1C8 + (uint32_t)((I32(0x29F04C) + 18)) * 0x58));
        (int32_t)e_sound_play(0x4C);
    } else {
        I16(obj + 0x7D)++;
        if (I16(obj + 0x7D) < (int16_t)(2)) {
            CALL(0x121E9 /* object_set_frame */, obj, (0x28A1C8 + (uint32_t)((I32(0x29F04C) + 18)) * 0x58));
        } else {
            if (I16(obj + 0x7D) < (int16_t)(4)) {
                CALL(0x121E9 /* object_set_frame */, obj, (0x28A1C8 + (uint32_t)((I32(0x29F04C) + 17)) * 0x58));
            } else {
                if (I16(obj + 0x7D) < (int16_t)(6)) {
                    CALL(0x121E9 /* object_set_frame */, obj, (0x28A1C8 + (uint32_t)((I32(0x29F04C) + 16)) * 0x58));
                } else {
                    I32(obj + 0x25) += I32(obj + 0xA2);
                    I32(obj + 0x31) += I32(obj + 0xA6);
                    CALL(0x2254A /* object_step */, obj);
                    CALL(0x121E9 /* object_set_frame */, obj, (0x28A1C8 + (uint32_t)((I32(0x29F04C) + 16)) * 0x58));
                }
            }
        }
    }
    if ((int32_t)(U16(obj + 0x1B) >> 7 & 0x1)) {
        (int16_t)CALL(0x2266A /* object_hurt_player */, obj);
        CALL(0x23197 /* object_draw */, obj, (uint32_t)((uint16_t)(2)));
    }
    return 0;
}

uint32_t e_object_6B_wolf_hand_beam_up(uint32_t obj)
{
    int32_t first = 0;
    first = (I32(0x29F018) + 3);
    if (!((int32_t)(U16(obj + 0x1B) >> 7 & 0x1))) {
        U16(obj + 0x1B) |= 0xC0;
        I16(obj + 0x17) = 12;
        I16(obj + 0x7D) = 0;
        I16(obj + 0x7B) = 0;
        CALL(0x121E9 /* object_set_frame */, obj, (0x28A1C8 + (uint32_t)(first) * 0x58));
    } else {
        if (I16(obj + 0x7B) == (int16_t)(0)) {
            CALL(0x121E9 /* object_set_frame */, obj, (0x28A1C8 + (uint32_t)((first + ((I16(obj + 0x7D) >> 2) & 1))) * 0x58));
            I16(obj + 0x7D)++;
            if (I16(obj + 0x7D) > (int16_t)(15)) {
                I16(obj + 0x7D) = 0;
                I16(obj + 0x7B) = 1;
                (int32_t)e_sound_play(0x40);
            }
        } else {
            if (I16(obj + 0x7B) == (int16_t)(1)) {
                if (I16(obj + 0x7D) < (int16_t)(9)) {
                    CALL(0x121E9 /* object_set_frame */, obj, (0x28A1C8 + (uint32_t)((first + ((I16(obj + 0x7D) >> 1) + 2))) * 0x58));
                    I16(obj + 0x7D)++;
                } else {
                    I32(obj + 0x31) -= 12;
                    CALL(0x121E9 /* object_set_frame */, obj, (0x28A1C8 + (uint32_t)((I32(0x29F018) + 9)) * 0x58));
                }
                if (I32(obj + 0x2D) <= I32(obj + 0xA6)) {
                    I32(obj + 0x31) += (I32(obj + 0xA6) - I32(obj + 0x2D));
                    CALL(0x121E9 /* object_set_frame */, obj, (0x28A1C8 + (uint32_t)((I32(0x29F018) + 10)) * 0x58));
                    I16(obj + 0x7D) = 0;
                    I16(obj + 0x7B) = 2;
                }
                (int16_t)CALL(0x2266A /* object_hurt_player */, obj);
            } else {
                if (I16(obj + 0x7B) == (int16_t)(2)) {
                    I16(obj + 0x7D)++;
                    if (I16(obj + 0x7D) < (int16_t)(10)) {
                        CALL(0x121E9 /* object_set_frame */, obj, (0x28A1C8 + (uint32_t)(((I32(0x29F018) + 10) + (I16(obj + 0x7D) >> 1))) * 0x58));
                    } else {
                        U16(obj + 0x1B) = 0;
                    }
                    if (I16(obj + 0x7D) < (int16_t)(8)) {
                        (int16_t)CALL(0x2266A /* object_hurt_player */, obj);
                    }
                }
            }
        }
    }
    if ((int32_t)(U16(obj + 0x1B) >> 7 & 0x1)) {
        (int32_t)CALL(0x1BAB4 /* sprite_list_1 */, I32(0x29F214), I32(0x29F204), obj, U32(obj + 0x1D));
    }
    return 0;
}

uint32_t e_object_6C_wolf_hand_beam_down(uint32_t obj)
{
    int32_t first = 0;
    first = (I32(0x29F018) + 15);
    if (!((int32_t)(U16(obj + 0x1B) >> 7 & 0x1))) {
        U16(obj + 0x1B) |= 0xC0;
        I16(obj + 0x17) = 12;
        I16(obj + 0x7D) = 0;
        I16(obj + 0x7B) = 0;
        CALL(0x121E9 /* object_set_frame */, obj, (0x28A1C8 + (uint32_t)(first) * 0x58));
    } else {
        if (I16(obj + 0x7B) == (int16_t)(0)) {
            CALL(0x121E9 /* object_set_frame */, obj, (0x28A1C8 + (uint32_t)((first + ((I16(obj + 0x7D) >> 2) & 1))) * 0x58));
            I16(obj + 0x7D)++;
            if (I16(obj + 0x7D) > (int16_t)(15)) {
                I16(obj + 0x7D) = 0;
                I16(obj + 0x7B) = 1;
            }
        } else {
            if (I16(obj + 0x7B) == (int16_t)(1)) {
                if (I16(obj + 0x7D) < (int16_t)(9)) {
                    CALL(0x121E9 /* object_set_frame */, obj, (0x28A1C8 + (uint32_t)((first + ((I16(obj + 0x7D) >> 1) + 2))) * 0x58));
                    I16(obj + 0x7D)++;
                } else {
                    I32(obj + 0x31) += 12;
                    CALL(0x121E9 /* object_set_frame */, obj, (0x28A1C8 + (uint32_t)((I32(0x29F018) + 21)) * 0x58));
                }
                if (I32(obj + 0x35) >= I32(obj + 0xA6)) {
                    I32(obj + 0x31) -= (I32(obj + 0x35) - I32(obj + 0xA6));
                    CALL(0x121E9 /* object_set_frame */, obj, (0x28A1C8 + (uint32_t)((I32(0x29F018) + 22)) * 0x58));
                    I16(obj + 0x7D) = 0;
                    I16(obj + 0x7B) = 2;
                }
                (int16_t)CALL(0x2266A /* object_hurt_player */, obj);
            } else {
                if (I16(obj + 0x7B) == (int16_t)(2)) {
                    I16(obj + 0x7D)++;
                    if (I16(obj + 0x7D) < (int16_t)(10)) {
                        CALL(0x121E9 /* object_set_frame */, obj, (0x28A1C8 + (uint32_t)(((I32(0x29F018) + 22) + (I16(obj + 0x7D) >> 1))) * 0x58));
                    } else {
                        U16(obj + 0x1B) = 0;
                    }
                    if (I16(obj + 0x7D) < (int16_t)(8)) {
                        (int16_t)CALL(0x2266A /* object_hurt_player */, obj);
                    }
                }
            }
        }
    }
    if ((int32_t)(U16(obj + 0x1B) >> 7 & 0x1)) {
        (int32_t)CALL(0x1BAB4 /* sprite_list_1 */, I32(0x29F214), I32(0x29F204), obj, U32(obj + 0x1D));
    }
    return 0;
}

uint32_t e_object_6D_wolf_sigma_flame(uint32_t obj)
{
    if (!((int32_t)(U16(obj + 0x1B) >> 7 & 0x1))) {
        U16(obj + 0x1B) |= 0xC0;
        I16(obj + 0x17) = 8;
        I16(obj + 0x7D) = 0;
        I16(obj + 0x7B) = 0;
        CALL(0x121E9 /* object_set_frame */, obj, (0x28A1C8 + (uint32_t)((I32(0x29F018) + 34)) * 0x58));
        CALL(0x223B2 /* object_aim_at */, obj, (I32(obj + 0x25) + I32(obj + 0xA2)), I32(obj + 0xA6), 12);
    } else {
        I32(obj + 0x25) += I32(obj + 0xA2);
        I32(obj + 0x31) += I32(obj + 0xA6);
        CALL(0x2254A /* object_step */, obj);
        CALL(0x121E9 /* object_set_frame */, obj, (0x28A1C8 + (uint32_t)(((I32(0x29F018) + 34) + I16(obj + 0x7B))) * 0x58));
        I16(obj + 0x7B)++;
        if (I16(obj + 0x7B) > (int16_t)(8)) {
            U16(obj + 0x1B) = 0;
        }
    }
    if ((int32_t)(U16(obj + 0x1B) >> 7 & 0x1)) {
        (int16_t)CALL(0x2266A /* object_hurt_player */, obj);
        CALL(0x23197 /* object_draw */, obj, (uint32_t)((uint16_t)(2)));
    }
    return 0;
}

uint32_t e_object_6E_wolf_sigma_shot(uint32_t obj)
{
    int32_t first = 0;
    first = (I32(0x29F018) + 27);
    if (!((int32_t)(U16(obj + 0x1B) >> 7 & 0x1))) {
        U16(obj + 0x1B) |= 0xC0;
        I16(obj + 0x17) = 8;
        I16(obj + 0x7D) = 0;
        I16(obj + 0x7B) = 0;
        I16(obj + 0x79) = 0;
        CALL(0x121E9 /* object_set_frame */, obj, (0x28A1C8 + (uint32_t)(first) * 0x58));
        CALL(0x223B2 /* object_aim_at */, obj, (I32(obj + 0x25) + I32(obj + 0xA2)), I32(obj + 0xA6), 12);
    } else {
        if (I16(obj + 0x79) < (int16_t)(8)) {
            CALL(0x121E9 /* object_set_frame */, obj, (0x28A1C8 + (uint32_t)((first + (I16(obj + 0x79) >> 1))) * 0x58));
            I16(obj + 0x79)++;
        } else {
            I32(obj + 0x25) += I32(obj + 0xA2);
            I32(obj + 0x31) += I32(obj + 0xA6);
            CALL(0x2254A /* object_step */, obj);
            CALL(0x121E9 /* object_set_frame */, obj, (0x28A1C8 + (uint32_t)(((I32(0x29F018) + 31) + (I16(obj + 0x7B) >> 1))) * 0x58));
            I16(obj + 0x7B)++;
            if (I16(obj + 0x7B) > (int16_t)(5)) {
                I16(obj + 0x7B) = 0;
            }
        }
    }
    if ((int32_t)(U16(obj + 0x1B) >> 7 & 0x1)) {
        (int16_t)CALL(0x2266A /* object_hurt_player */, obj);
        CALL(0x23197 /* object_draw */, obj, (uint32_t)((uint16_t)(2)));
    }
    return 0;
}
