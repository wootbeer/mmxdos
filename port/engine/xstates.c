/* Made by tools/port_c.py from match/xstates.c, which has the comments: not to be edited. */
#include "engine.h"

uint32_t e_player_beam_in(void)
{
    uint16_t cmd = 0;
    int32_t i = 0;
    int32_t parts = 0;
    if (I32(0x2AFE67) == 0) {
        I32(0x2B080E) = 0;
        I32(0x2B0445) = 0;
        for (parts = 0; parts < 5; parts++) {
            I32((0x2B0453 + (uint32_t)(parts) * 0xBF) + 0xB1) = 0;
        }
        I32(0x2AFE67) = 1;
    }
    e_anim_run(0x90068, 0x2B0394);
    cmd = U16(0x2AF792);
    parts = I16(0x2AF796);
    for (i = 0; i < parts; i++) {
        e_anim_run(0x9036E + (uint32_t)(i) * 0xB4, (0x2B0453 + (uint32_t)(i) * 0xBF));
        if (U16(0x2AF792) == (uint16_t)(2)) {
            I32((0x2B0453 + (uint32_t)(i) * 0xBF) + 0x25) = (I16(0x2AF796) + I32(0x29F214));
            I32((0x2B0453 + (uint32_t)(i) * 0xBF) + 0x31) = (I16(0x2AF798) + I32(0x29F204));
            CALL(0x121E9 /* object_set_frame */, (0x2B0453 + (uint32_t)(i) * 0xBF), U32(0x29F1B0));
        }
    }
    switch (cmd) {
    case 1:
        for (i = 0; i < parts; i++) {
            (int32_t)CALL(0x1BC11 /* sprite_list_3 */, I32(0x29F214), I32(0x29F204), (0x2B0453 + (uint32_t)(i) * 0xBF), U32((0x2B0453 + (uint32_t)(i) * 0xBF) + 0x1D));
        }
        break;
    case 3:
        I32(0x2AFE67) = 2;
        (int32_t)e_sound_play(0x1C);
        break;
    }
    return 0;
}

uint32_t e_player_beam_land(void)
{
    int16_t done = 0;
    I32(0x29F258) = 6;
    I32(0x29F230) = (-16);
    I32(0x29F25C) = 3;
    I32(0x29F234) = (-3);
    I32(0x29F240) = 0;
    I32(0x29F244) = 0;
    done = 0;
    if (I16(0x2AFEE4) == (int16_t)(0)) {
        I32(0x29F244) = 16;
        if ((I32(0x2AFE9C) + 16) >= I32(0x137706)) {
            if ((int16_t)((int16_t)CALL(0x35F87 /* layer_render */, 0x2AFE67, 1, 0) & 4)) {
                (int32_t)e_sound_play(0x17);
                I16(0x2AFEE4)++;
            }
            I32(0x2AFE98) += I32(0x29F244);
            e_camera_update(I32(0x29F244));
        } else {
            I32(0x2AFE98) += 16;
        }
        CALL(0x121E9 /* object_set_frame */, 0x2AFE67, 0x293688);
        if ((!((int32_t)((CALL(0x3622E /* map_attr_at */, I32(0x2AFE8C), (I32(0x2AFE9C) - 17), 1) >> 12) & 0x1))) && (int32_t)((CALL(0x3622E /* map_attr_at */, I32(0x2AFE8C), (I32(0x2AFE9C) - 1), 1) >> 12) & 0x1)) {
            I32(0x2AF953) = I32(0x2AFE8C);
            I32(0x2AF95F) = ((I32(0x2AFE9C) - 1) & (~0xF));
            U8(0x2AF9AD) = 0;
            CALL(0x230B0 /* object_spawn */, 0x2AF92E, 0x4C);
        }
    } else {
        if (I16(0x2AFEE4) < (int16_t)(2)) {
            ({ uint32_t t1 = (0x290718 + (uint32_t)(((I16(0x2AFEE4)++) + 138)) * 0x58); uint32_t t2 = 0x2AFE67; CALL(0x121E9 /* object_set_frame */, t2, t1); });
        } else {
            if (I16(0x2AFEE4) <= (int16_t)(4)) {
                ({ uint32_t t3 = (0x290718 + (uint32_t)(((I16(0x2AFEE4)++) + 80)) * 0x58); uint32_t t4 = 0x2AFE67; CALL(0x121E9 /* object_set_frame */, t4, t3); });
            } else {
                I16(0x2AFEE4) = 0;
                done = 1;
                I32(0x2AFE67)++;
            }
        }
    }
    (int32_t)CALL(0x1BB10 /* sprite_single */, I32(0x29F214), I32(0x29F204), 0x2AFE67, U32(0x2AFE84));
    return (uint32_t)done;
    return 0;
}

uint32_t e_player_drop(void)
{
    int16_t hit = 0;
    I32(0x29F258) = 6;
    I32(0x29F230) = (-16);
    I32(0x29F25C) = 3;
    I32(0x29F234) = (-3);
    I32(0x29F240) = 0;
    I32(0x29F244) = 0;
    ({ int16_t t1 = (hit = (int16_t)CALL(0x35F87 /* layer_render */, 0x2AFE67, 1, 3)); U16(0x2AF794) = t1; });
    I32(0x2AFE8C) += I32(0x29F240);
    I32(0x2AFE98) += I32(0x29F244);
    if ((int16_t)(hit & 4)) {
        U16(0x2AFEE7) = 0;
        I16(0x2AFEE4) = 0;
        CALL(0x121E9 /* object_set_frame */, 0x2AFE67, 0x292138);
    } else {
        CALL(0x121E9 /* object_set_frame */, 0x2AFE67, 0x292030);
    }
    (int32_t)CALL(0x1BB10 /* sprite_single */, I32(0x29F214), I32(0x29F204), 0x2AFE67, U32(0x2AFE84));
    return 0;
}

uint32_t e_player_stand(void)
{
    U8(0x2AFEE6) = 0;
    CALL(0x121E9 /* object_set_frame */, 0x2AFE67, 0x290718);
    (int32_t)CALL(0x1BB10 /* sprite_single */, I32(0x29F214), I32(0x29F204), 0x2AFE67, U32(0x2AFE84));
    return 0;
}

uint32_t e_player_pose(void)
{
    CALL(0x121E9 /* object_set_frame */, 0x2AFE67, 0x2922F0);
    (int32_t)CALL(0x1BB10 /* sprite_single */, I32(0x29F214), I32(0x29F204), 0x2AFE67, U32(0x2AFE84));
    return 0;
}

uint32_t e_player_beam_out(void)
{
    if (I32(0x2AFE67) == 9) {
        I32(0x2AFE67) = 10;
        I32(0x2AFF18) = 0;
        I16(0x82AD0) = 0;
    }
    e_anim_run(0x907B8, 0x2AFE67);
    switch (U16(0x2AF792)) {
    case 1:
        if (I32(0x2AFEE7) & 0x1F) {
            U8(0x2AFFE7) = 0;
            U8(0x2AFFE5) = 0;
            e_player_update();
        } else {
            if ((I32(0x29F214) + 152) > I32(0x2AFE8C)) {
                U8(0x2AFFE7) = 1;
                U8(0x2AFFE5) = 0;
                e_player_update();
            } else {
                if ((I32(0x29F214) + 168) < I32(0x2AFE8C)) {
                    U8(0x2AFFE7) = 2;
                    U8(0x2AFFE5) = 0;
                    e_player_update();
                } else {
                    I32(0x2AFF18)++;
                    (int32_t)e_sound_play(0x1D);
                }
            }
        }
        break;
    case 2:
        U8(0x2AFEE6) = 0;
        I32(0x2AFE98) -= 16;
        if (I32(0x2AFE98) < I32(0x29F204)) {
            I32(0x2AFF18)++;
        }
        break;
    case 4:
        I16(0x2AF7A0) = 1;
        break;
    }
    if (I32(0x29F010) <= 0) {
        (int32_t)CALL(0x1BB10 /* sprite_single */, I32(0x29F214), I32(0x29F204), 0x2AFE67, U32(0x2AFE84));
    }
    return (uint32_t)0;
    return 0;
}

uint32_t e_player_gone(void)
{
    if (I32(0x29F210) > 0) {
        I32(0x29F210)--;
    }
    if (I32(0x29F210) < 16) {
        I16(0x2AF7A2) = 1;
    }
    return 0;
}

uint32_t e_player_upgrade(void)
{
    int16_t hit = 0;
    I32(0x29F258) = 6;
    I32(0x29F230) = (-16);
    I32(0x29F25C) = 3;
    I32(0x29F234) = (-3);
    I32(0x29F240) = 0;
    I32(0x29F244) = 0;
    e_anim_run(0x908D8, 0x2AFE67);
    switch (U16(0x2AF792)) {
    case 1:
        if ((int32_t)(U16(0x2AFE82) >> 10 & 0x1)) {
            CALL(0x121E9 /* object_set_frame */, 0x2AFE67, (0x290718 + (uint32_t)(((U16(0x2AF790) & 0xF) + 143)) * 0x58));
            I32(0x2AFF18)++;
        } else {
            I32(0x29F244) = 2;
            hit = (int16_t)CALL(0x35F87 /* layer_render */, 0x2AFE67, 1, 3);
            I32(0x2AFE8C) += I32(0x29F240);
            I32(0x2AFE98) += I32(0x29F244);
            if ((int16_t)(hit & 4)) {
                BITS16(0x2AFE82, 10, 0x1, 1);
                CALL(0x121E9 /* object_set_frame */, 0x2AFE67, (0x290718 + (uint32_t)(((U16(0x2AF790) & 0xF) + 143)) * 0x58));
                I32(0x2AFF18)++;
            } else {
                CALL(0x121E9 /* object_set_frame */, 0x2AFE67, 0x291218);
            }
        }
        break;
    case 2:
        CALL(0x121E9 /* object_set_frame */, 0x2AFE67, U32(0x2AFE84));
        break;
    }
    (int32_t)CALL(0x1BB10 /* sprite_single */, I32(0x29F214), I32(0x29F204), 0x2AFE67, U32(0x2AFE84));
    return 0;
}

uint32_t e_cos_deg(uint32_t p0)
{
    int32_t a = (int32_t)p0;
    while (a < 0) {
        a += 360;
    }
    while (a >= 360) {
        a -= 360;
    }
    if (a <= 90) {
        return (uint32_t)(I32(0x90920 + (uint32_t)((90 - a)) * 0x4));
    }
    if (a <= 180) {
        return (uint32_t)(-(I32(0x90920 + (uint32_t)((a - 90)) * 0x4)));
    }
    if (a <= 270) {
        return (uint32_t)(-(I32(0x90920 + (uint32_t)((270 - a)) * 0x4)));
    }
    return (uint32_t)(I32(0x90920 + (uint32_t)((a - 270)) * 0x4));
    return 0;
}

uint32_t e_sin_deg(uint32_t p0)
{
    int32_t a = (int32_t)p0;
    while (a < 0) {
        a += 360;
    }
    while (a >= 360) {
        a -= 360;
    }
    if (a <= 90) {
        return (uint32_t)(I32(0x90920 + (uint32_t)(a) * 0x4));
    }
    if (a <= 180) {
        return (uint32_t)(I32(0x90920 + (uint32_t)((int32_t)E_abs((a - 180))) * 0x4));
    }
    if (a <= 270) {
        return (uint32_t)(-(I32(0x90920 + (uint32_t)((a - 180)) * 0x4)));
    }
    return (uint32_t)(-(I32(0x90920 + (uint32_t)((int32_t)E_abs((a - 360))) * 0x4)));
    return 0;
}

uint32_t e_player_die(void)
{
    /* the third ring waits for the second, and none of the balls starts half faded */
    if (MENDS && !I16(0x2AF7AC)) {
        for (uint32_t ball = 0; ball < 30; ball++)
            I32(0x2B0816 + ball * 0xBF + 0xA2) = 0;
    } else if (MENDS && I32(0x90A8C) < 3 && I16(0x2B0816 + 0xBF + 0x7D) < 50)
        I16(0x2B0812) = 0;
    int32_t i = 0;
    int32_t dx = 0;
    int32_t j = 0;
    int32_t r_ = 0;
    int32_t y = 0;
    int32_t dy = 0;
    int32_t n = 0;
    int32_t angle = 0;
    int32_t x = 0;
    if (!(I16(0x2AF7AC))) {
        I32(0x90A8C) = 1;
        I16(0x2B0814) = 0;
        I16(0x2B0812) = 0;
        I16(0x2AFEE2) = 0;
        I16(0x2AFEE4) = 0;
        CALL(0x121E9 /* object_set_frame */, 0x2AFE67, 0x291FD8);
        I16(0x2AF7AC) = 1;
        for (i = 0; i < 10; i++) {
            for (j = 0; j < 3; j++) {
                I16((0x2B0816 + (uint32_t)(i) * 0x23D + (uint32_t)(j) * 0xBF) + 0x7D) = 0;
                I16((0x2B0816 + (uint32_t)(i) * 0x23D + (uint32_t)(j) * 0xBF) + 0x7B) = 0;
            }
        }
        (int32_t)e_sound_play(0x1B);
    } else {
        if (I16(0x2AFEE4) == (int16_t)(0)) {
            if ((I16(0x2AFEE2) >= (int16_t)(0)) && (I16(0x2AFEE2) <= (int16_t)(4))) {
                CALL(0x121E9 /* object_set_frame */, 0x2AFE67, 0x291FD8);
                I16(0x2AFEE2)++;
            } else {
                if ((I16(0x2AFEE2) >= (int16_t)(5)) && (I16(0x2AFEE2) <= (int16_t)(9))) {
                    CALL(0x121E9 /* object_set_frame */, 0x2AFE67, 0x292030);
                    I16(0x2AFEE2)++;
                } else {
                    if ((I16(0x2AFEE2) >= (int16_t)(10)) && (I16(0x2AFEE2) <= (int16_t)(14))) {
                        (int32_t)e_sprite_list_extra(I32(0x29F214), I32(0x29F204), 0x2AFE67, 0x292C38);
                        I16(0x2AFEE2)++;
                    } else {
                        if ((I16(0x2AFEE2) >= (int16_t)(15)) && (I16(0x2AFEE2) <= (int16_t)(19))) {
                            (int32_t)e_sprite_list_extra(I32(0x29F214), I32(0x29F204), 0x2AFE67, 0x292C90);
                            I16(0x2AFEE2)++;
                        } else {
                            I16(0x2AFEE4)++;
                        }
                    }
                }
            }
        } else {
            if (I16(0x2AFEE4) == (int16_t)(1)) {
                x = I32(0x2AFE8C);
                y = I32(0x2AFE98);
                if (I16(0x2B0814) && (!(I16(0x2B0812)))) {
                    I32(0x90A8C) = 2;
                } else {
                    if (I16(0x2B0814) && I16(0x2B0812)) {
                        I32(0x90A8C) = 3;
                    }
                }
                for (i = 0; i < I32(0x90A8C); i++) {
                    for (n = 0; n < 10; n++) {
                        angle = (I16((0x2B0816 + (uint32_t)(n) * 0x23D + (uint32_t)(i) * 0xBF) + 0x7B) + (n * 36));
                        r_ = I16((0x2B0816 + (uint32_t)(n) * 0x23D + (uint32_t)(i) * 0xBF) + 0x7D);
                        if (I16((0x2B0816 + (uint32_t)(n) * 0x23D + (uint32_t)(i) * 0xBF) + 0x7D) < (int16_t)(50)) {
                            I16((0x2B0816 + (uint32_t)(n) * 0x23D + (uint32_t)(i) * 0xBF) + 0x7D) += 10;
                        } else {
                            if (I16((0x2B0816 + (uint32_t)(n) * 0x23D + (uint32_t)(i) * 0xBF) + 0x7D) < (int16_t)(140)) {
                                I16((0x2B0816 + (uint32_t)(n) * 0x23D + (uint32_t)(i) * 0xBF) + 0x7D) += 5;
                                if (I32((0x2B0816 + (uint32_t)(n) * 0x23D + (uint32_t)(i) * 0xBF) + 0xA2) < 5) {
                                    I32((0x2B0816 + (uint32_t)(n) * 0x23D + (uint32_t)(i) * 0xBF) + 0xA2)++;
                                }
                                if (!(I16(0x2B0814))) {
                                    I16(0x2B0814) = 1;
                                } else {
                                    if (!(I16(0x2B0812))) {
                                        I16(0x2B0812) = 1;
                                    }
                                }
                            } else {
                                if (I16((0x2B0816 + (uint32_t)(n) * 0x23D + (uint32_t)(i) * 0xBF) + 0x7D) < (int16_t)(150)) {
                                    I16((0x2B0816 + (uint32_t)(n) * 0x23D + (uint32_t)(i) * 0xBF) + 0x7D)++;
                                } else {
                                    I16((0x2B0816 + (uint32_t)(n) * 0x23D + (uint32_t)(i) * 0xBF) + 0x7D) = 0;
                                    I32((0x2B0816 + (uint32_t)(n) * 0x23D + (uint32_t)(i) * 0xBF) + 0xA2) = 0;
                                }
                            }
                        }
                        I16((0x2B0816 + (uint32_t)(n) * 0x23D + (uint32_t)(i) * 0xBF) + 0x7B) += 3;
                        dx = (({ int32_t t1 = (int32_t)e_cos_deg(angle); (t1 * r_); }) / 256);
                        dy = (({ int32_t t2 = (int32_t)e_sin_deg(angle); (t2 * r_); }) / 256);
                        I32((0x2B0816 + (uint32_t)(n) * 0x23D + (uint32_t)(i) * 0xBF) + 0x25) = (x + dx);
                        I32((0x2B0816 + (uint32_t)(n) * 0x23D + (uint32_t)(i) * 0xBF) + 0x31) = (y + dy);
                        CALL(0x121E9 /* object_set_frame */, (0x2B0816 + (uint32_t)(n) * 0x23D + (uint32_t)(i) * 0xBF), (0x290718 + (uint32_t)((I32((0x2B0816 + (uint32_t)(n) * 0x23D + (uint32_t)(i) * 0xBF) + 0xA2) + 110)) * 0x58));
                        (int32_t)CALL(0x1BAB4 /* sprite_list_1 */, I32(0x29F214), I32(0x29F204), (0x2B0816 + (uint32_t)(n) * 0x23D + (uint32_t)(i) * 0xBF), U32((0x2B0816 + (uint32_t)(n) * 0x23D + (uint32_t)(i) * 0xBF) + 0x1D));
                    }
                }
            }
        }
    }
    e_camera_update(0);
    I32(0x29F010) = 0;
    if (!(I32(0x2AFE80) & 0x10)) {
        (int32_t)CALL(0x1BB10 /* sprite_single */, I32(0x29F214), I32(0x29F204), 0x2AFE67, U32(0x2AFE84));
    }
    if (I32(0x29F210) > 0) {
        I32(0x29F210)--;
    }
    if (I32(0x29F210) < 16) {
        I16(0x2AF7A2) = 1;
    }
    return 0;
}

uint32_t e_player_show(void)
{
    if (!((int32_t)(U16(0x2AFE82) >> 15 & 0x1))) {
        (int32_t)CALL(0x1BB10 /* sprite_single */, I32(0x29F214), I32(0x29F204), 0x2AFE67, U32(0x2AFE84));
    } else {
        (int32_t)CALL(0x1BA58 /* sprite_list_0 */, I32(0x29F214), I32(0x29F204), 0x2AFE67, U32(0x2AFE84));
        I32(0x29F010) = 0;
    }
    return 0;
}

uint32_t e_player_door(void)
{
    int16_t hit = 0;
    I32(0x29F258) = 6;
    I32(0x29F230) = (-16);
    I32(0x29F25C) = 3;
    I32(0x29F234) = (-3);
    I32(0x29F240) = 0;
    I32(0x29F244) = 1;
    if (I16(0x82AD4)) {
        if (!(I32(0x2AFEE7) & 0x503F)) {
            I16(0x2AFEE2)++;
            if (I16(0x2AFEE2) > (int16_t)(19)) {
                I16(0x2AFEE2) = 0;
            }
            if (I16(0x2AFEE2) < (int16_t)(0)) {
                I16(0x2AFEE2) = 0;
            }
            CALL(0x121E9 /* object_set_frame */, 0x2AFE67, (0x290718 + (uint32_t)((8 + (I16(0x2AFEE2) >> 1))) * 0x58));
        } else {
            CALL(0x121E9 /* object_set_frame */, 0x2AFE67, U32(0x2AFE84));
        }
    } else {
        hit = (int16_t)CALL(0x35F87 /* layer_render */, 0x2AFE67, 1, 3);
        I32(0x2AFE8C) += I32(0x29F240);
        I32(0x2AFE98) += I32(0x29F244);
        if ((int16_t)(hit & 4)) {
            CALL(0x121E9 /* object_set_frame */, 0x2AFE67, 0x290718);
            U16(0x2AFEE7) &= 0xC0;
        } else {
            CALL(0x121E9 /* object_set_frame */, 0x2AFE67, 0x291218);
        }
    }
    (int32_t)CALL(0x1BB10 /* sprite_single */, I32(0x29F214), I32(0x29F204), 0x2AFE67, U32(0x2AFE84));
    return 0;
}

uint32_t e_player_frozen(void)
{
    uint32_t at = LOCALS(0xC0);
    I32(0x29F258) = 6;
    I32(0x29F230) = (-16);
    I32(0x29F25C) = 3;
    I32(0x29F234) = (-3);
    I32(0x29F240) = 0;
    I32(0x29F244) = 0;
    if (I32(0x2AFE67) == 16) {
        I16(0x2B1E8D) = 12;
        I16(0x2B1EF5) = 160;
        I32(0x2AFE67) = 17;
    }
    if (I16(0x2B1E8D) > (int16_t)(0)) {
        (int16_t)CALL(0x35F87 /* layer_render */, 0x2AFE67, 1, 3);
        I32(0x2AFE8C) += I32(0x29F240);
        I32(0x2AFE98) += I32(0x29F244);
        CALL(0x121E9 /* object_set_frame */, 0x2AFE67, 0x290718);
        I32(0x2B1E9D) = I32(0x2AFE8C);
        I32(0x2B1EA9) = I32(0x2AFE98);
        COPY(0x2B1EF7, 0x2AFEE6, 0x1);
        CALL(0x121E9 /* object_set_frame */, 0x2B1E78, (0x28A1C8 + (uint32_t)((I32(0x29F0F4) + 23)) * 0x58));
        (int32_t)CALL(0x1BBB5 /* sprite_list_2 */, I32(0x29F214), I32(0x29F204), 0x2B1E78, U32(0x2B1E95));
        (int32_t)CALL(0x1BB10 /* sprite_single */, I32(0x29F214), I32(0x29F204), 0x2AFE67, U32(0x2AFE84));
        if ((I16(0x2B1EF5)--) == (int16_t)(0)) {
            I16(0x2B1E8D) = 0;
        }
        if ((uint8_t)(U8(0x9291C) & 0x83)) {
            if ((uint8_t)(U8(0x9291C) & 0x80)) {
                U8(0x9291C) &= (~0x80);
                U8(0x9291F) &= (~0x80);
                U8(0x92920) &= (~0x80);
            }
            I16(0x2B1E8D)--;
        }
        if ((int32_t)(U16(0x2AFE82) >> 5 & 0x1)) {
            U16(0x2AFE80) &= 0x80;
            U8(0x2AFEE6) ^= U16(0x2AFE80);
            CALL0(0x192D1 /* player_hurt */);
            I16(0x2B1E8D) = 0;
        }
    } else {
        I32(0x2AFE67) = 3;
        I16(0x2AFEE4) = 0;
        I32(at + 0x25) = I32(0x2AFE8C);
        I32(at + 0x31) = I32(0x2AFE98);
        U8(at + 0x7F) = 0;
        U32(at + 0x1D) = (0x28A1C8 + (uint32_t)((I32(0x29F0F4) + 28)) * 0x58);
        I32(at + 0xA2) = (-8);
        I32(at + 0xA6) = (-4);
        CALL(0x230B0 /* object_spawn */, at, 1);
        I32(at + 0xA2) = 8;
        I32(at + 0xA6) = (-4);
        CALL(0x230B0 /* object_spawn */, at, 1);
        I32(at + 0xA2) = (-4);
        I32(at + 0xA6) = 0;
        CALL(0x230B0 /* object_spawn */, at, 1);
        I32(at + 0xA2) = 4;
        I32(at + 0xA6) = 0;
        CALL(0x230B0 /* object_spawn */, at, 1);
    }
    FREE(0xC0);
    return 0;
}

uint32_t e_player_stunned(void)
{
    int16_t hit = 0;
    I32(0x29F258) = 6;
    I32(0x29F230) = (-16);
    I32(0x29F25C) = 3;
    I32(0x29F234) = (-3);
    I32(0x29F240) = 0;
    I32(0x29F244) = 0;
    ({ int16_t t1 = (hit = (int16_t)CALL(0x35F87 /* layer_render */, 0x2AFE67, 1, 3)); U16(0x2AF794) = t1; });
    I32(0x2AFE8C) += I32(0x29F240);
    I32(0x2AFE98) += I32(0x29F244);
    if ((int16_t)(hit & 4)) {
        U16(0x2AFEE7) = 0;
        I16(0x2AFEE4) = 0;
        CALL(0x121E9 /* object_set_frame */, 0x2AFE67, 0x292138);
    } else {
        CALL(0x121E9 /* object_set_frame */, 0x2AFE67, 0x292030);
    }
    if ((int32_t)(U16(0x2AFE82) >> 5 & 0x1) || ((++I16(0x2AFEE2)) > (int16_t)(63))) {
        U16(0x2AFE80) |= 1;
        I32(0x2AFE67) = 3;
        I32(0x2AFF18) = 0;
        I16(0x2AFEE0) = 0;
        I16(0x2AFEE4) = 0;
        I16(0x2AFEE2) = 0;
    }
    (int32_t)CALL(0x1BB10 /* sprite_single */, I32(0x29F214), I32(0x29F204), 0x2AFE67, U32(0x2AFE84));
    return 0;
}
