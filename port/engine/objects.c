/* Made by tools/port_c.py from match/objects.c, which has the comments: not to be edited. */
#include "engine.h"

uint32_t e_enemies_update(void)
{
    int32_t i = 0;
    int32_t j = 0;
    int32_t time = 0;
    for (i = 0; i < I32(0x29F00C); i++) {
        if ((int32_t)(U16((0x29F266 + (uint32_t)(i) * 0xBF) + 0x1B) >> 5 & 0x1) && (I16((0x29F266 + (uint32_t)(i) * 0xBF) + 0x79) <= (int16_t)(0))) {
            time = 4;
            for (j = 0; ; j++) {
                if ((U16(0x90CDC + (uint32_t)(j) * 0x4) == (uint16_t)(0)) && (U16((0x90CDC + (uint32_t)(j) * 0x4) + 0x2) == (uint16_t)(0))) {
                    break;
                }
                if (U16(0x90CDC + (uint32_t)(j) * 0x4) == I32(0x29F266 + (uint32_t)(i) * 0xBF)) {
                    time = U16((0x90CDC + (uint32_t)(j) * 0x4) + 0x2);
                    break;
                }
            }
            I16((0x29F266 + (uint32_t)(i) * 0xBF) + 0x79) = time;
        }
        if ((int32_t)(U16((0x29F266 + (uint32_t)(i) * 0xBF) + 0x1B) >> 6 & 0x1)) {
            I32(0x29F258) = 6;
            I32(0x29F230) = (-16);
            I32(0x29F25C) = 3;
            I32(0x29F234) = (-3);
            I32(0x29F240) = 0;
            I32(0x29F244) = 0;
            CALL(U32(0x82E8E + (uint32_t)(I32(0x29F266 + (uint32_t)(i) * 0xBF)) * 0x4), (0x29F266 + (uint32_t)(i) * 0xBF));
        }
        if ((int32_t)(U16((0x29F266 + (uint32_t)(i) * 0xBF) + 0x1B) >> 5 & 0x1)) {
            I16((0x29F266 + (uint32_t)(i) * 0xBF) + 0x79)--;
            if (I16((0x29F266 + (uint32_t)(i) * 0xBF) + 0x79) <= (int16_t)(0)) {
                BITS16((0x29F266 + (uint32_t)(i) * 0xBF) + 0x1B, 5, 0x1, 0);
                I16((0x29F266 + (uint32_t)(i) * 0xBF) + 0x79) = 0;
            }
        }
    }
    return 0;
}

uint32_t e_enemies_touch(void)
{
    int32_t i = 0;
    BITS16(0x2AFE82, 10, 0x1, 0);
    if ((!(I32(0x2AFEE7) & 0xE00)) && (!(I32(0x2AFE80) & 0x18))) {
        I16(0x82AF0) = 1;
        for (i = 0; i < I32(0x29F00C); i++) {
            if ((int32_t)(U16((0x29F266 + (uint32_t)(i) * 0xBF) + 0x1B) & 0x1)) {
                CALL(U32(0x83276 + (uint32_t)(I32(0x29F266 + (uint32_t)(i) * 0xBF)) * 0x4), (0x29F266 + (uint32_t)(i) * 0xBF));
            }
        }
        I16(0x82AF0) = 0;
    }
    return 0;
}

uint32_t e_enemies_draw(void)
{
    int32_t i = 0;
    int16_t seen = 0;
    for (i = 0; i < I32(0x29F00C); i++) {
        if ((int32_t)(U16((0x29F266 + (uint32_t)(i) * 0xBF) + 0x1B) >> 3 & 0x1)) {
            if ((int32_t)(U16((0x29F266 + (uint32_t)(i) * 0xBF) + 0x1B) >> 14 & 0x1)) {
                seen = (int32_t)CALL(0x1BBB5 /* sprite_list_2 */, I32(0x29F214), I32(0x29F204), (0x29F266 + (uint32_t)(i) * 0xBF), U32((0x29F266 + (uint32_t)(i) * 0xBF) + 0x1D));
            } else {
                if ((int32_t)(U16((0x29F266 + (uint32_t)(i) * 0xBF) + 0x1B) >> 15 & 0x1)) {
                    seen = (int32_t)CALL(0x1BA58 /* sprite_list_0 */, I32(0x29F214), I32(0x29F204), (0x29F266 + (uint32_t)(i) * 0xBF), U32((0x29F266 + (uint32_t)(i) * 0xBF) + 0x1D));
                } else {
                    if ((int32_t)(U16((0x29F266 + (uint32_t)(i) * 0xBF) + 0x1B) >> 12 & 0x1)) {
                        seen = (int32_t)CALL(0x1BC11 /* sprite_list_3 */, I32(0x29F214), I32(0x29F204), (0x29F266 + (uint32_t)(i) * 0xBF), U32((0x29F266 + (uint32_t)(i) * 0xBF) + 0x1D));
                    } else {
                        seen = (int32_t)CALL(0x1BAB4 /* sprite_list_1 */, I32(0x29F214), I32(0x29F204), (0x29F266 + (uint32_t)(i) * 0xBF), U32((0x29F266 + (uint32_t)(i) * 0xBF) + 0x1D));
                    }
                }
            }
            if ((!seen) && (int32_t)(U16((0x29F266 + (uint32_t)(i) * 0xBF) + 0x1B) >> 13 & 0x1)) {
                BITS16((0x29F266 + (uint32_t)(i) * 0xBF) + 0x1B, 3, 0x1, 0);
            }
        }
    }
    return 0;
}

uint32_t e_drop_item(uint32_t obj)
{
    int32_t r_ = 0;
    r_ = ((int32_t)CALL0(0x72981 /* rand */) % 57);
    if (r_ < 14) {
        CALL(0x230B0 /* object_spawn */, obj, 9);
    } else {
        if (r_ < 28) {
            CALL(0x230B0 /* object_spawn */, obj, 0xA);
        } else {
            if (r_ < 42) {
                CALL(0x230B0 /* object_spawn */, obj, 0xB);
            } else {
                if (r_ < 56) {
                    CALL(0x230B0 /* object_spawn */, obj, 0xC);
                } else {
                    if (r_ == 56) {
                        CALL(0x230B0 /* object_spawn */, obj, 0xD);
                    }
                }
            }
        }
    }
    return 0;
}

uint32_t e_sled_carry(uint32_t obj)
{
    I32(0x29F258) = 6;
    I32(0x29F230) = (-16);
    I32(0x29F25C) = 3;
    I32(0x29F234) = (-3);
    I32(0x29F240) = 0;
    I32(0x29F244) = 0;
    BITS16(obj + 0x1B, 11, 0x1, 0);
    if ((I32(0x29F224) <= I32(obj + 0x8E)) && (I32(0x2AFE9C) >= I32(obj + 0x2D))) {
        if ((int16_t)CALL(0x3617B /* hitbox_collide */, 0x2AFE67, obj)) {
            I32(0x29F240) = I32(obj + 0x9A);
            I32(0x29F244) = I32(0x92901);
            BITS16(0x2AFE82, 10, 0x1, 1);
            BITS16(obj + 0x1B, 11, 0x1, 1);
            if (I32(0x2AFEE7) & 0x1F) {
                U16(0x2AFEE7) &= 0xDFE0;
                U16(0x2AFEE7) |= 0x2000;
                I16(0x2AFEE2) = 0;
                I16(0x2AFEE4) = 0;
            }
            ;
            (int32_t)CALL(0x35F87 /* layer_render */, 0x2AFE67, 1, 0);
            I32(0x2AFE8C) += I32(0x29F240);
            I32(0x2AFE98) += I32(0x29F244);
            CALL(0x121E9 /* object_set_frame */, 0x2AFE67, U32(0x2AFE84));
            e_camera_update(I32(0x29F244));
            (int32_t)CALL(0x1BB10 /* sprite_single */, I32(0x29F214), I32(0x29F204), 0x2AFE67, U32(0x2AFE84));
        }
    } else {
        if ((I32(0x29F21C) <= I32(obj + 0x8A)) && (I32(0x2AFE90) >= I32(obj + 0x21))) {
            if ((int16_t)CALL(0x3617B /* hitbox_collide */, 0x2AFE67, obj)) {
                I32(0x29F240) = I32(0x928FD);
                I32(0x29F244) = 0;
                (int32_t)CALL(0x35F87 /* layer_render */, 0x2AFE67, 1, 0);
                I32(0x2AFE8C) += I32(0x29F240);
                CALL(0x121E9 /* object_set_frame */, 0x2AFE67, U32(0x2AFE84));
                e_camera_update(0);
                (int32_t)CALL(0x1BB10 /* sprite_single */, I32(0x29F214), I32(0x29F204), 0x2AFE67, U32(0x2AFE84));
            }
        } else {
            if ((I32(0x29F218) >= I32(obj + 0x92)) && (I32(0x2AFE88) <= I32(obj + 0x29))) {
                if ((int16_t)CALL(0x3617B /* hitbox_collide */, 0x2AFE67, obj)) {
                    I32(0x29F240) = I32(0x928FD);
                    I32(0x29F244) = 0;
                    (int32_t)CALL(0x35F87 /* layer_render */, 0x2AFE67, 1, 0);
                    I32(0x2AFE8C) += I32(0x29F240);
                    CALL(0x121E9 /* object_set_frame */, 0x2AFE67, U32(0x2AFE84));
                    e_camera_update(0);
                    (int32_t)CALL(0x1BB10 /* sprite_single */, I32(0x29F214), I32(0x29F204), 0x2AFE67, U32(0x2AFE84));
                }
            }
        }
    }
    return 0;
}

uint32_t e_platform_carry(uint32_t obj)
{
    BITS16(obj + 0x1B, 11, 0x1, 0);
    if ((I32(0x29F224) <= I32(obj + 0x8E)) && (I32(0x2AFE9C) >= I32(obj + 0x2D))) {
        if ((int16_t)CALL(0x3617B /* hitbox_collide */, 0x2AFE67, obj)) {
            I32(0x29F240) = I32(obj + 0x9A);
            I32(0x29F244) = I32(0x92901);
            BITS16(0x2AFE82, 10, 0x1, 1);
            BITS16(obj + 0x1B, 11, 0x1, 1);
            if (I32(0x2AFEE7) & 0x1F) {
                U16(0x2AFEE7) &= 0xDFE0;
                U16(0x2AFEE7) |= 0x2000;
                I16(0x2AFEE2) = 0;
                I16(0x2AFEE4) = 0;
            }
            ;
            I32(0x2AFEED) = 0;
            (int32_t)CALL(0x35F87 /* layer_render */, 0x2AFE67, 1, 0);
            I32(0x2AFE8C) += I32(0x29F240);
            I32(0x2AFE98) += I32(0x29F244);
            CALL(0x121E9 /* object_set_frame */, 0x2AFE67, U32(0x2AFE84));
            e_camera_update(I32(0x29F244));
            (int32_t)CALL(0x1BB10 /* sprite_single */, I32(0x29F214), I32(0x29F204), 0x2AFE67, U32(0x2AFE84));
        }
    } else {
        if ((I32(0x29F21C) < I32(obj + 0x8A)) && (I32(0x2AFE90) >= I32(obj + 0x21))) {
            if ((int16_t)CALL(0x3617B /* hitbox_collide */, 0x2AFE67, obj)) {
                I32(0x29F240) = I32(0x928FD);
                I32(0x29F244) = 0;
                (int32_t)CALL(0x35F87 /* layer_render */, 0x2AFE67, 1, 0);
                I32(0x2AFE8C) += I32(0x29F240);
                I32(0x2AFE98) += I32(0x29F244);
                CALL(0x121E9 /* object_set_frame */, 0x2AFE67, U32(0x2AFE84));
                e_camera_update(0);
                (int32_t)CALL(0x1BB10 /* sprite_single */, I32(0x29F214), I32(0x29F204), 0x2AFE67, U32(0x2AFE84));
            }
        } else {
            if ((I32(0x29F218) > I32(obj + 0x92)) && (I32(0x2AFE88) <= I32(obj + 0x29))) {
                if ((int16_t)CALL(0x3617B /* hitbox_collide */, 0x2AFE67, obj)) {
                    I32(0x29F240) = I32(0x928FD);
                    I32(0x29F244) = 0;
                    (int32_t)CALL(0x35F87 /* layer_render */, 0x2AFE67, 1, 0);
                    I32(0x2AFE8C) += I32(0x29F240);
                    I32(0x2AFE98) += I32(0x29F244);
                    CALL(0x121E9 /* object_set_frame */, 0x2AFE67, U32(0x2AFE84));
                    e_camera_update(0);
                    (int32_t)CALL(0x1BB10 /* sprite_single */, I32(0x29F214), I32(0x29F204), 0x2AFE67, U32(0x2AFE84));
                }
            }
        }
    }
    return 0;
}

uint32_t e_platform_carry_state(uint32_t obj)
{
    if ((I32(0x29F224) <= I32(obj + 0x8E)) && (I32(0x2AFE9C) >= I32(obj + 0x2D))) {
        if ((int16_t)CALL(0x3617B /* hitbox_collide */, 0x2AFE67, obj)) {
            I32(0x29F240) = I32(obj + 0x9A);
            I32(0x29F244) = I32(0x92901);
            BITS16(0x2AFE82, 10, 0x1, 1);
            if (!(I32(obj + 0x19) & 8)) {
                U16(obj + 0x19) |= 8;
                I16(obj + 0x7D) = 0;
            }
            if (I32(0x2AFEE7) & 0x1F) {
                U16(0x2AFEE7) &= 0xDFE0;
                U16(0x2AFEE7) |= 0x2000;
                I16(0x2AFEE2) = 0;
                I16(0x2AFEE4) = 0;
            }
            ;
            I32(0x2AFEED) = 0;
            (int32_t)CALL(0x35F87 /* layer_render */, 0x2AFE67, 1, 0);
            I32(0x2AFE8C) += I32(0x29F240);
            I32(0x2AFE98) += I32(0x29F244);
            CALL(0x121E9 /* object_set_frame */, 0x2AFE67, U32(0x2AFE84));
            e_camera_update(I32(0x29F244));
            (int32_t)CALL(0x1BB10 /* sprite_single */, I32(0x29F214), I32(0x29F204), 0x2AFE67, U32(0x2AFE84));
        }
    } else {
        if ((I32(0x29F21C) <= I32(obj + 0x8A)) && (I32(0x2AFE90) >= I32(obj + 0x21))) {
            if ((int16_t)CALL(0x3617B /* hitbox_collide */, 0x2AFE67, obj)) {
                I32(0x29F240) = I32(0x928FD);
                I32(0x29F244) = 0;
                (int32_t)CALL(0x35F87 /* layer_render */, 0x2AFE67, 1, 0);
                I32(0x2AFE8C) += I32(0x29F240);
                I32(0x2AFE98) += I32(0x29F244);
                CALL(0x121E9 /* object_set_frame */, 0x2AFE67, U32(0x2AFE84));
                e_camera_update(0);
                (int32_t)CALL(0x1BB10 /* sprite_single */, I32(0x29F214), I32(0x29F204), 0x2AFE67, U32(0x2AFE84));
            }
        } else {
            if ((I32(0x29F218) >= I32(obj + 0x92)) && (I32(0x2AFE88) <= I32(obj + 0x29))) {
                if ((int16_t)CALL(0x3617B /* hitbox_collide */, 0x2AFE67, obj)) {
                    I32(0x29F240) = I32(0x928FD);
                    I32(0x29F244) = 0;
                    (int32_t)CALL(0x35F87 /* layer_render */, 0x2AFE67, 1, 0);
                    I32(0x2AFE8C) += I32(0x29F240);
                    I32(0x2AFE98) += I32(0x29F244);
                    CALL(0x121E9 /* object_set_frame */, 0x2AFE67, U32(0x2AFE84));
                    e_camera_update(0);
                    (int32_t)CALL(0x1BB10 /* sprite_single */, I32(0x29F214), I32(0x29F204), 0x2AFE67, U32(0x2AFE84));
                }
            }
        }
        if ((I32(obj + 0x19) & 8) && (I16(obj + 0x7D) > (int16_t)(6))) {
            U16(obj + 0x19) &= (~8);
        }
    }
    return 0;
}

uint32_t e_block_carry(uint32_t obj)
{
    I32(0x29F258) = 6;
    I32(0x29F230) = (-16);
    I32(0x29F25C) = 3;
    I32(0x29F234) = (-3);
    I32(0x29F240) = 0;
    I32(0x29F244) = 0;
    if ((I32(0x29F224) <= I32(obj + 0x8E)) && (I32(0x2AFE9C) >= I32(obj + 0x2D))) {
        if ((int16_t)CALL(0x3617B /* hitbox_collide */, 0x2AFE67, obj)) {
            I32(0x29F240) = I32(obj + 0x9A);
            I32(0x29F244) = I32(0x92901);
            BITS16(0x2AFE82, 10, 0x1, 1);
            BITS16(obj + 0x1B, 11, 0x1, 1);
            if (I32(0x2AFEE7) & 0x1F) {
                U16(0x2AFEE7) &= 0xDFE0;
                U16(0x2AFEE7) |= 0x2000;
                I16(0x2AFEE2) = 0;
                I16(0x2AFEE4) = 0;
            }
            ;
            (int32_t)CALL(0x35F87 /* layer_render */, 0x2AFE67, 1, 0);
            I32(0x2AFE8C) += I32(0x29F240);
            I32(0x2AFE98) += I32(0x29F244);
            CALL(0x121E9 /* object_set_frame */, 0x2AFE67, U32(0x2AFE84));
            e_camera_update(I32(0x29F244));
            (int32_t)CALL(0x1BB10 /* sprite_single */, I32(0x29F214), I32(0x29F204), 0x2AFE67, U32(0x2AFE84));
        }
    } else {
        if ((I32(0x29F220) >= I32(obj + 0x96)) && (I32(0x2AFE94) <= I32(obj + 0x35))) {
            if ((int16_t)CALL(0x3617B /* hitbox_collide */, 0x2AFE67, obj)) {
                I32(0x29F240) = 0;
                I32(0x29F244) = I32(0x92901);
                if (I32(0x2AFEE7) & 0x1F) {
                    U16(0x2AFEE7) &= (~0x1F);
                    U16(0x2AFEE7) |= 0x10;
                    I32(0x2AFEED) = 0;
                }
                (int32_t)CALL(0x35F87 /* layer_render */, 0x2AFE67, 1, 0);
                I32(0x2AFE98) += I32(0x29F244);
                CALL(0x121E9 /* object_set_frame */, 0x2AFE67, U32(0x2AFE84));
                e_camera_update(I32(0x29F244));
                (int32_t)CALL(0x1BB10 /* sprite_single */, I32(0x29F214), I32(0x29F204), 0x2AFE67, U32(0x2AFE84));
            }
        } else {
            if ((I32(0x29F21C) <= I32(obj + 0x8A)) && (I32(0x2AFE90) >= I32(obj + 0x21))) {
                if ((int16_t)CALL(0x3617B /* hitbox_collide */, 0x2AFE67, obj)) {
                    BITS16(obj + 0x1B, 9, 0x1, 1);
                    I32(0x29F240) = I32(0x928FD);
                    I32(0x29F244) = 0;
                    (int32_t)CALL(0x35F87 /* layer_render */, 0x2AFE67, 1, 0);
                    I32(0x2AFE8C) += I32(0x29F240);
                    CALL(0x121E9 /* object_set_frame */, 0x2AFE67, U32(0x2AFE84));
                    e_camera_update(0);
                    (int32_t)CALL(0x1BB10 /* sprite_single */, I32(0x29F214), I32(0x29F204), 0x2AFE67, U32(0x2AFE84));
                }
            } else {
                if ((I32(0x29F218) >= I32(obj + 0x92)) && (I32(0x2AFE88) <= I32(obj + 0x29))) {
                    if ((int16_t)CALL(0x3617B /* hitbox_collide */, 0x2AFE67, obj)) {
                        BITS16(obj + 0x1B, 9, 0x1, 1);
                        I32(0x29F240) = I32(0x928FD);
                        I32(0x29F244) = 0;
                        (int32_t)CALL(0x35F87 /* layer_render */, 0x2AFE67, 1, 0);
                        I32(0x2AFE8C) += I32(0x29F240);
                        CALL(0x121E9 /* object_set_frame */, 0x2AFE67, U32(0x2AFE84));
                        e_camera_update(0);
                        (int32_t)CALL(0x1BB10 /* sprite_single */, I32(0x29F214), I32(0x29F204), 0x2AFE67, U32(0x2AFE84));
                    }
                }
            }
        }
    }
    return 0;
}

uint32_t e_ledge_carry(uint32_t obj)
{
    I32(0x29F258) = 6;
    I32(0x29F230) = (-16);
    I32(0x29F25C) = 3;
    I32(0x29F234) = (-3);
    I32(0x29F240) = 0;
    I32(0x29F244) = 0;
    BITS16(obj + 0x1B, 11, 0x1, 0);
    if ((I32(0x29F224) <= I32(obj + 0x8E)) && (I32(0x2AFE9C) >= I32(obj + 0x2D))) {
        if ((int16_t)CALL(0x3617B /* hitbox_collide */, 0x2AFE67, obj)) {
            I32(0x29F240) = I32(obj + 0x9A);
            I32(0x29F244) = I32(0x92901);
            BITS16(0x2AFE82, 10, 0x1, 1);
            BITS16(obj + 0x1B, 11, 0x1, 1);
            if (I32(0x2AFEE7) & 0x1F) {
                U16(0x2AFEE7) &= 0xDFE0;
                U16(0x2AFEE7) |= 0x2000;
                I16(0x2AFEE2) = 0;
                I16(0x2AFEE4) = 0;
            }
            ;
            I32(0x2AFE8C) += I32(0x29F240);
            I32(0x2AFE98) += I32(0x29F244);
            CALL(0x121E9 /* object_set_frame */, 0x2AFE67, U32(0x2AFE84));
            e_camera_update(I32(0x29F244));
            (int32_t)CALL(0x1BB10 /* sprite_single */, I32(0x29F214), I32(0x29F204), 0x2AFE67, U32(0x2AFE84));
        }
    }
    return 0;
}

uint32_t e_platform_carry_objects(uint32_t obj)
{
    int32_t i = 0;
    BITS16(obj + 0x1B, 11, 0x1, 0);
    for (i = 0; i < I32(0x29F00C); i++) {
        if (((0x29F266 + (uint32_t)(i) * 0xBF) != obj) && (int32_t)(U16((0x29F266 + (uint32_t)(i) * 0xBF) + 0x1B) >> 7 & 0x1)) {
            CALL(0x22262 /* object_ride */, obj, (0x29F266 + (uint32_t)(i) * 0xBF));
        }
    }
    return 0;
}

uint32_t e_object_flash(uint32_t obj)
{
    int32_t i = 0;
    int32_t first = 0;
    if ((int32_t)(U16(obj + 0x1B) >> 5 & 0x1) && (I16(obj + 0x79) != (int16_t)(0))) {
        if (!(I32(obj + 0x79) & 2)) {
            I32(0x29EFD4) = I32(obj);
            CALL(0x12BB4 /* palette_set_band */, (int32_t)(U16(0x82B9E + (uint32_t)(I32(0x29EFD4)) * 0x4)), (int32_t)(U16((0x82B9E + (uint32_t)(I32(0x29EFD4)) * 0x4) + 0x2)), 3);
        } else {
            first = (U16((0x82B9E + (uint32_t)(I32(obj)) * 0x4) + 0x2) * 16);
            for (i = 0; i < 16; i++) {
                CALL(0x12B87 /* palette_set_color */, (first + i), 63, 63, 63);
            }
        }
    }
    return 0;
}

uint32_t e_weapon_pickup_update(uint32_t obj)
{
    int32_t i = 0;
    int16_t hit = 0;
    if (!((int32_t)(U16(obj + 0x1B) >> 7 & 0x1))) {
        U16(obj + 0x1B) |= 0x88;
        U16(obj + 0x19) &= (~0x20);
        CALL(0x222FE /* object_reset */, obj, obj, I32(obj), 0x2896B0, 0);
        I16(obj + 0x7B) = 0;
        I16(obj + 0x7D) = 0;
        I16(obj + 0x79) = 6;
    } else {
        if (I16(obj + 0x7D) == (int16_t)(0)) {
            CALL(0x121E9 /* object_set_frame */, obj, (0x288370 + (uint32_t)(((((I16(obj + 0x7B) < (int16_t)(6)) ? I16(obj + 0x7B) : (10 - I16(obj + 0x7B))) >> 1) + 56)) * 0x58));
            I16(obj + 0x7B)++;
            if (I16(obj + 0x7B) > (int16_t)(9)) {
                I16(obj + 0x7B) = 0;
            }
            if ((int16_t)CALL(0x3617B /* hitbox_collide */, 0x2AFE67, obj)) {
                I16(obj + 0x7D) = 1;
                (int32_t)e_sound_play(0x1E);
            } else {
                if (I32(0x29F19C) == 7) {
                    for ((hit = 0), (i = 0); i < 3; i++) {
                        if ((int32_t)(U16((0x2AFAAC + (uint32_t)(i) * 0xBF) + 0x1B) >> 7 & 0x1) && (hit = (int16_t)CALL(0x3617B /* hitbox_collide */, (0x2AFAAC + (uint32_t)(i) * 0xBF), obj))) {
                            I32(obj + 0x25) = I32((0x2AFAAC + (uint32_t)(i) * 0xBF) + 0x25);
                            I32(obj + 0x31) = I32((0x2AFAAC + (uint32_t)(i) * 0xBF) + 0x31);
                            CALL(0x121E9 /* object_set_frame */, obj, U32(obj + 0x1D));
                            break;
                        }
                    }
                }
            }
        } else {
            if (I16(obj + 0x79) > (int16_t)(0)) {
                if (I32(0x29EBF8 + (uint32_t)(I32(0x29F19C)) * 0x4) < 28) {
                    I32(0x29EBF8 + (uint32_t)(I32(0x29F19C)) * 0x4)++;
                    (int32_t)e_sound_play(0x1E);
                } else {
                    for (i = 1; i < (36u / 4u); i++) {
                        if (I32(0x29EBF8 + (uint32_t)(i) * 0x4) < 28) {
                            I32(0x29EBF8 + (uint32_t)(i) * 0x4)++;
                            (int32_t)e_sound_play(0x1E);
                            break;
                        }
                    }
                }
                I16(obj + 0x79)--;
            } else {
                U16(obj + 0x1B) = 0;
            }
        }
    }
    return 0;
}

uint32_t e_life_pickup_update(uint32_t obj)
{
    int32_t i = 0;
    int16_t hit = 0;
    if (!((int32_t)(U16(obj + 0x1B) >> 7 & 0x1))) {
        U16(obj + 0x1B) |= 0x88;
        U16(obj + 0x19) &= (~0x20);
        CALL(0x222FE /* object_reset */, obj, obj, I32(obj), 0x2897B8, 0);
        I16(obj + 0x7B) = 0;
        I16(obj + 0x7D) = 0;
    } else {
        if (I16(obj + 0x7D) == (int16_t)(0)) {
            CALL(0x121E9 /* object_set_frame */, obj, (0x288370 + (uint32_t)(((I16(obj + 0x7B) >> 1) + 59)) * 0x58));
            I16(obj + 0x7B)++;
            if (I16(obj + 0x7B) > (int16_t)(3)) {
                I16(obj + 0x7B) = 0;
            }
            if ((int16_t)CALL(0x3617B /* hitbox_collide */, 0x2AFE67, obj)) {
                I16(obj + 0x7D) = 1;
            } else {
                if (I32(0x29F19C) == 7) {
                    for ((hit = 0), (i = 0); i < 3; i++) {
                        if ((int32_t)(U16((0x2AFAAC + (uint32_t)(i) * 0xBF) + 0x1B) >> 7 & 0x1) && (hit = (int16_t)CALL(0x3617B /* hitbox_collide */, (0x2AFAAC + (uint32_t)(i) * 0xBF), obj))) {
                            I32(obj + 0x25) = I32((0x2AFAAC + (uint32_t)(i) * 0xBF) + 0x25);
                            I32(obj + 0x31) = I32((0x2AFAAC + (uint32_t)(i) * 0xBF) + 0x31);
                            CALL(0x121E9 /* object_set_frame */, obj, U32(obj + 0x1D));
                            break;
                        }
                    }
                }
            }
        } else {
            if (I32(0x29F1F0) < 10) {
                I32(0x29F1F0)++;
            }
            (int32_t)e_sound_play(0x21);
            U16(obj + 0x1B) = 0;
        }
    }
    return 0;
}
