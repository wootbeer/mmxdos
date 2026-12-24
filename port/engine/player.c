/* Made by tools/port_c.py from match/player.c, which has the comments: not to be edited. */
#include "engine.h"

uint32_t e_rubble_throw(uint32_t p0, uint32_t p1)
{
    int32_t x = (int32_t)p0;
    int32_t y = (int32_t)p1;
    switch (I32(0x29F1F4)) {
    case 3:
        CALL(0x12BB4 /* palette_set_band */, 0x16, 0xF, 3);
        break;
    case 5:
        CALL(0x12BB4 /* palette_set_band */, 0x15, 0xF, 3);
        break;
    case 8:
        CALL(0x12BB4 /* palette_set_band */, 0x13, 0xF, 3);
        break;
    case 4:
        ;
    default:
        CALL(0x12BB4 /* palette_set_band */, 0x14, 0xF, 3);
        break;
    }
    I32(0x2AF953) = ((x & (~0xF)) + 8);
    I32(0x2AF95F) = ((y & (~0xF)) + 8);
    U8(0x2AF9AD) = 0;
    ({ int32_t t1 = (((int32_t)CALL0(0x72981 /* rand */) & 0xF) - 8); I32(0x2AF9D0) = t1; });
    ({ int32_t t2 = (((int32_t)CALL0(0x72981 /* rand */) & 7) - 8); I32(0x2AF9D4) = t2; });
    U32(0x2AF94B) = (0x28A1C8 + (uint32_t)(I32(0x29F0C4)) * 0x58);
    CALL(0x230B0 /* object_spawn */, 0x2AF92E, 0x28);
    ({ int32_t t3 = (((int32_t)CALL0(0x72981 /* rand */) & 0xF) - 8); I32(0x2AF9D0) = t3; });
    ({ int32_t t4 = (((int32_t)CALL0(0x72981 /* rand */) & 7) - 8); I32(0x2AF9D4) = t4; });
    U32(0x2AF94B) = (0x28A1C8 + (uint32_t)((I32(0x29F0C4) + 1)) * 0x58);
    CALL(0x230B0 /* object_spawn */, 0x2AF92E, 0x28);
    ({ int32_t t5 = (((int32_t)CALL0(0x72981 /* rand */) & 0xF) - 8); I32(0x2AF9D0) = t5; });
    ({ int32_t t6 = (((int32_t)CALL0(0x72981 /* rand */) & 7) - 8); I32(0x2AF9D4) = t6; });
    U32(0x2AF94B) = (0x28A1C8 + (uint32_t)((I32(0x29F0C4) + 2)) * 0x58);
    CALL(0x230B0 /* object_spawn */, 0x2AF92E, 0x28);
    ({ int32_t t7 = (((int32_t)CALL0(0x72981 /* rand */) & 0xF) - 8); I32(0x2AF9D0) = t7; });
    ({ int32_t t8 = (((int32_t)CALL0(0x72981 /* rand */) & 7) - 8); I32(0x2AF9D4) = t8; });
    U32(0x2AF94B) = (0x28A1C8 + (uint32_t)((I32(0x29F0C4) + 3)) * 0x58);
    CALL(0x230B0 /* object_spawn */, 0x2AF92E, 0x28);
    return 0;
}

uint32_t e_charge_sound(uint32_t p0)
{
    int32_t sample = (int32_t)p0;
    if (((I16(0x82ABC) && (I32(0x8FFE4) < 8)) && ((uint16_t)(U16(0x2AFEE7) & 0xC0) == (uint16_t)(0x40))) && ((((I32(0x2AFE67) == 3) || (I32(0x2AFE67) == 0x10)) || (I32(0x2AFE67) == 0x11)) || (I32(0x2AFE67) == 0x14))) {
        e_sound_replay(sample, 0x15, 0x1910B);
        return 0;
    }
    I32(0x8FFE4) = 8;
    return 0;
}

uint32_t e_buster_charge(uint32_t p0, uint32_t p1)
{
    uint32_t at = LOCALS(0x8);
    U32(at + 0x0) = p0;
    U32(at + 0x4) = p1;
    int32_t i = 0;
    if (((int32_t)(U8(at) >> 5 & 0x1) && ((uint16_t)(U16(0x2AFEE7) & 0xC0) == (uint16_t)(0x80))) && ((I32(0x29F19C) == 0) || (int32_t)(U16(0x2AF790) >> 3 & 0x1))) {
        if (!((int32_t)(U16(0x2AFE82) >> 8 & 0x1))) {
            U16(0x2AFEE7) |= 0x40;
            U32(0x29F250) = 0;
        }
    } else {
        if ((int32_t)(U8(at) >> 5 & 0x1) && ((uint16_t)(U16(0x2AFEE7) & 0xC0) == (uint16_t)(0xC0))) {
            if (U32(0x29F250) >= 60) {
                U16(0x2AFEE7) &= (~0x80);
                U32(0x29F250) = 0;
                for (i = 0; i < 16; i++) {
                    BITS16((0x28FB28 + (uint32_t)(i) * 0xBF) + 0x1B, 7, 0x1, 0);
                }
                U32(0x29F228) = 0;
            }
        } else {
            if ((!((int32_t)(U8(at) >> 5 & 0x1))) && (I32(0x2AFE67) != 0x12)) {
                CALL(0x12BB4 /* palette_set_band */, I32(0x82AF2 + (uint32_t)(I32(0x29F19C)) * 0x4), 8, 3);
                I16(0x2B037E) = 0;
                if (I32(0x29F1BC)) {
                    if ((int32_t)(U8(at) & 0x1)) {
                        U8(0x2AFEE6) = 0;
                    } else {
                        if ((int32_t)(U8(at) >> 1 & 0x1)) {
                            U8(0x2AFEE6) = 0x80;
                        }
                    }
                    I32(0x29F1A0) = 9;
                }
                U16(0x2AFEE7) &= (~0xC0);
            }
        }
    }
    if ((uint16_t)(U16(0x2AFEE7) & 0xC0) == (uint16_t)(0x40)) {
        if (I32(0x8FFE4) >= 8) {
            ({ int32_t t1 = (int32_t)e_sound_play_then(0x14, 0x1910B); I32(0x8FFE4) = t1; });
        }
    } else {
        if (I32(0x8FFE4) < 8) {
            (int32_t)e_sound_stop(I32(0x8FFE4));
            I32(0x8FFE4) = 8;
        }
    }
    FREE(0x8);
    return 0;
}

uint32_t e_player_climb(uint32_t p0, uint32_t p1)
{
    uint32_t at = LOCALS(0x14);
    U32(at + 0x0) = p0;
    U32(at + 0x4) = p1;
    uint32_t frame = 0;
    ({ uint32_t t1 = CALL(0x3622E /* map_attr_at */, I32(0x2AFE8C), (I32(0x2AFE94) - 2), 1); U16(at + 0x8) = t1; });
    ({ uint32_t t2 = CALL(0x3622E /* map_attr_at */, I32(0x2AFE8C), I32(0x2AFE98), 1); U16(at + 0xC) = t2; });
    ({ uint32_t t3 = CALL(0x3622E /* map_attr_at */, I32(0x2AFE8C), I32(0x2AFE9C), 1); U16(at + 0x10) = t3; });
    I32(0x82ADC) = (-3);
    I32(0x82AE0) = 3;
    I32(0x2AFEED) = 0;
    if ((int32_t)(U16(0x2AFEE7) >> 10 & 0x1)) {
        if ((int32_t)(U16(0x2AFEE7) >> 11 & 0x1)) {
            I16(0x2AFEE4)++;
            if (I16(0x2AFEE4) < (int16_t)(4)) {
                frame = 0x291B08;
            } else {
                if (I16(0x2AFEE4) < (int16_t)(8)) {
                    frame = 0x291AB0;
                } else {
                    U16(0x2AFEE7) &= (~0xC00);
                    I16(0x2AFEE4) = 0;
                    I32(0x29F244) = (I32(0x2AFE9C) - I32(0x2AFE98));
                    frame = (I32(0x29F1A0) ? 0x291B60 : U32(0x28A1B0));
                }
            }
        } else {
            if (I16(0x2B0380)) {
                I16(0x2AFEE4)++;
                if (I16(0x2AFEE4) < (int16_t)(4)) {
                    frame = 0x291AB0;
                } else {
                    if (I16(0x2AFEE4) < (int16_t)(8)) {
                        frame = 0x291B08;
                    } else {
                        I16(0x2B0380) = 0;
                        U16(0x2AFEE7) &= (~0x600);
                        I16(0x2AFEE4) = 0;
                        frame = 0x290718;
                        frame = e_shooting_frame(frame);
                    }
                }
            } else {
                I16(0x2AFEE4)++;
                if (I16(0x2AFEE4) < (int16_t)(4)) {
                    frame = 0x2918F8;
                } else {
                    U16(0x2AFEE7) &= (~0x400);
                    I16(0x2AFEE4) = 0;
                    frame = (I32(0x29F1A0) ? 0x291B60 : U32(0x28A1B0));
                }
            }
        }
    } else {
        if ((int32_t)(U16(at + 0xC) >> 8 & 0x1)) {
            if ((int32_t)(U8(at) >> 7 & 0x1)) {
                if ((int32_t)(U8(at) & 0x1)) {
                    U8(0x2AFEE6) = 0;
                } else {
                    if ((int32_t)(U8(at) >> 1 & 0x1)) {
                        U8(0x2AFEE6) = 0x80;
                    }
                }
                U16(0x2AFEE7) |= 0x80;
                e_player_shoot();
                frame = 0x291B60;
            } else {
                if (I32(0x29F1A0)) {
                    frame = 0x291B60;
                } else {
                    if ((int32_t)(U8(at) >> 3 & 0x1)) {
                        if ((!((uint16_t)((int32_t)(U16(at + 0x8)) & 0x82))) || (int32_t)(U16(at + 0x8) >> 8 & 0x1)) {
                            I32(0x29F244) = (-2);
                            I16(0x2AFEE4)++;
                        }
                        if (I16(0x2AFEE4) > (int16_t)(0x17)) {
                            I16(0x2AFEE4) = 0;
                        }
                        if (I16(0x2AFEE4) < (int16_t)(0)) {
                            I16(0x2AFEE4) = 0;
                        }
                        frame = U32(0x28A1B0 + (uint32_t)((I16(0x2AFEE4) >> 2)) * 0x4);
                    } else {
                        if ((int32_t)(U8(at) >> 2 & 0x1)) {
                            if ((uint16_t)((int32_t)(U16(at + 0x10) & 0xFF) & 0x81) && (!((int32_t)(U16(at + 0x10) >> 8 & 0x1)))) {
                                U16(0x2AFEE7) &= (~0xA00);
                                I16(0x2AFEE4) = 0;
                                I16(0x2AFEE2) = 0;
                                frame = 0x2918F8;
                            } else {
                                I16(0x2AFEE4)--;
                                if (I16(0x2AFEE4) < (int16_t)(0)) {
                                    I16(0x2AFEE4) = 0x17;
                                }
                                if (I16(0x2AFEE4) > (int16_t)(0x17)) {
                                    I16(0x2AFEE4) = 0x17;
                                }
                                I32(0x29F244) = 2;
                                frame = U32(0x28A1B0 + (uint32_t)((I16(0x2AFEE4) >> 2)) * 0x4);
                            }
                        } else {
                            if (I16(0x2AFEE4) > (int16_t)(0x17)) {
                                I16(0x2AFEE4) = 0x17;
                            }
                            if (I16(0x2AFEE4) < (int16_t)(0)) {
                                I16(0x2AFEE4) = 0;
                            }
                            frame = U32(0x28A1B0 + (uint32_t)((I16(0x2AFEE4) >> 2)) * 0x4);
                        }
                    }
                }
            }
            if ((int32_t)(U8(at) >> 6 & 0x1)) {
                U16(0x2AFEE7) &= 0xC0;
                U16(0x2AFEE7) |= 0x10;
                frame = (I32(0x29F1A0) ? 0x291428 : 0x2911C0);
            }
        } else {
            if ((int32_t)(U16(at + 0x10) >> 8 & 0x1)) {
                I16(0x2B0380) = 1;
                U16(0x2AFEE7) |= 0x400;
                I16(0x2AFEE4) = 0;
                I32(0x29F244) = (((I32(0x2AFE98) + 0x10) & (~0xF)) - I32(0x2AFE9C));
                frame = 0x291AB0;
            } else {
                if ((int32_t)(U16(at + 0x8) >> 8 & 0x1)) {
                    U16(0x2AFEE7) &= 0xC0;
                    U16(0x2AFEE7) |= 0x10;
                    frame = (I32(0x29F1A0) ? 0x291428 : 0x2911C0);
                }
            }
        }
    }
    CALL(0x121E9 /* object_set_frame */, 0x2AFE67, frame);
    FREE(0x14);
    return 0;
}

uint32_t e_player_air(uint32_t keys, uint32_t keys2)
{
    uint32_t at = LOCALS(0xC4);
    uint32_t frame = 0;
    uint16_t wall_r = 0;
    uint16_t wall_l = 0;
    if (keys & 0x80) {
        U16(0x2AFEE7) |= 0x80;
        e_player_shoot();
    }
    if (I16(0x2B037C)) {
        if (I16(0x2B037C) < (int16_t)(5)) {
            frame = (I32(0x29F1A0) ? 0x291848 : 0x291798);
        } else {
            frame = (I32(0x29F1A0) ? 0x2918A0 : 0x2917F0);
        }
    } else {
        if (!((int32_t)(U16(0x2AFEE7) >> 8 & 0x1))) {
            if (I32(0x2AFEED) < (-12)) {
                frame = (I32(0x29F1A0) ? 0x291320 : 0x2910B8);
            } else {
                if (I32(0x2AFEED) < (-8)) {
                    frame = (I32(0x29F1A0) ? 0x291378 : 0x291110);
                } else {
                    if (I32(0x2AFEED) <= 0) {
                        frame = (I32(0x29F1A0) ? 0x2913D0 : 0x291168);
                    } else {
                        if (I32(0x2AFEED) <= 2) {
                            frame = (I32(0x29F1A0) ? 0x2913D0 : 0x2911C0);
                        } else {
                            frame = (I32(0x29F1A0) ? 0x291480 : 0x291218);
                        }
                    }
                }
            }
        }
    }
    if (keys & 3) {
        if (keys & 1) {
            wall_r = (uint16_t)CALL(0x3622E /* map_attr_at */, (I32(0x2AFE90) + 1), I32(0x2AFE98), 1);
            ({ int32_t t1 = (int32_t)e_solid_at((I32(0x2AFE90) + 1), I32(0x2AFE98)); wall_r |= t1; });
            ({ uint16_t t2 = (uint16_t)CALL(0x3622E /* map_attr_at */, (I32(0x2AFE90) + 1), (I32(0x2AFE9C) - 1), 1); wall_r |= t2; });
            ({ int32_t t3 = (int32_t)e_solid_at((I32(0x2AFE90) + 1), (I32(0x2AFE9C) - 1)); wall_r |= t3; });
            wall_r &= 0x80;
            I32(0x29F240) = 1;
        } else {
            wall_r = (uint16_t)CALL(0x3622E /* map_attr_at */, (I32(0x2AFE88) - 1), I32(0x2AFE98), 1);
            ({ int32_t t4 = (int32_t)e_solid_at((I32(0x2AFE88) - 1), I32(0x2AFE98)); wall_r |= t4; });
            ({ uint16_t t5 = (uint16_t)CALL(0x3622E /* map_attr_at */, (I32(0x2AFE88) - 1), (I32(0x2AFE9C) - 1), 1); wall_r |= t5; });
            ({ int32_t t6 = (int32_t)e_solid_at((I32(0x2AFE88) - 1), (I32(0x2AFE9C) - 1)); wall_r |= t6; });
            wall_r &= 0x80;
            I32(0x29F240) = (-1);
        }
        if ((wall_r && (int32_t)(U16(0x2AFEE7) >> 4 & 0x1)) && (!(I16(0x2B037C)))) {
            if (!((int32_t)(U16(0x2AFEE7) >> 8 & 0x1))) {
                I32(0x82ADC) = (-3);
                I32(0x82AE0) = 3;
                U16(0x2AFEE7) |= 0x100;
                I16(0x2AFEE2) = 0;
                I16(0x2AFEE4) = 0;
                I32(0x2AFEED) = 0;
                frame = (I32(0x29F1A0) ? 0x291690 : 0x291588);
                (int32_t)e_sound_play(0x17);
            } else {
                if (I16(0x2AFEE2) < (int16_t)(4)) {
                    I32(0x2AFEED) = 0;
                    I16(0x2AFEE2)++;
                    if (keys & 1) {
                        U8(0x2AFEE6) = 0x80;
                    } else {
                        U8(0x2AFEE6) = 0;
                    }
                    frame = (I32(0x29F1A0) ? 0x2916E8 : 0x2915E0);
                } else {
                    if (I32(0x2AFEED) > 2) {
                        I32(0x2AFEED) = 2;
                    }
                    if (keys & 1) {
                        U8(0x2AFEE6) = 0x80;
                    } else {
                        U8(0x2AFEE6) = 0;
                    }
                    frame = (I32(0x29F1A0) ? 0x291740 : 0x291638);
                    I16(at + 0xC0) = I16(0x2AFEE4);
                    I16(0x2AFEE4) = (I16(at + 0xC0) + 1);
                    if ((int32_t)(U16(at + 0xC0) >> 1 & 0x1)) {
                        I32(at + 0x25) = ((keys & 1) ? (I32(0x2AFE90) + 8) : (I32(0x2AFE88) - 8));
                        I32(at + 0x31) = (I32(0x2AFE9C) - 8);
                        I32(at + 0xA2) = 0;
                        I32(at + 0xA6) = 0;
                        CALL(0x230B0 /* object_spawn */, at, 4);
                    }
                }
            }
        } else {
            if ((int32_t)(U16(0x2AFEE7) >> 8 & 0x1)) {
                U16(0x2AFEE7) &= (~0x100);
                I16(0x2AFEE2) = 0;
                I16(0x2AFEE4) = 0;
                frame = (I32(0x29F1A0) ? 0x291480 : 0x291218);
            }
            if (keys & 1) {
                U8(0x2AFEE6) = 0;
            } else {
                U8(0x2AFEE6) = 0x80;
            }
        }
    } else {
        if ((int32_t)(U16(0x2AFEE7) >> 8 & 0x1)) {
            U16(0x2AFEE7) &= (~0x100);
            I16(0x2AFEE2) = 0;
            I16(0x2AFEE4) = 0;
            frame = (I32(0x29F1A0) ? 0x291480 : 0x291218);
        }
    }
    if ((keys & 8) && (int32_t)((CALL(0x3622E /* map_attr_at */, I32(0x2AFE8C), I32(0x2AFE98), 1) >> 8) & 0x1)) {
        U16(0x2AFEE7) &= 0xC0;
        U16(0x2AFEE7) |= 0x600;
        I16(0x2AFEE4) = 0;
        I32(0x2AFEE9) = 0;
        I32(0x2AFEED) = 0;
        I32(0x29F240) = 0;
        I32(0x29F244) = 0;
        I32(0x2AFE8C) = ((I32(0x2AFE8C) & (~0xF)) + 8);
        frame = 0x2918F8;
    }
    if (keys & 0x10) {
        if (!((int32_t)(U16(0x2AFEE7) >> 4 & 0x1))) {
            U16(0x2AFEE7)++;
        } else {
            if (I16(0x2B037C)) {
                I16(0x2B037C)++;
                if (I16(0x2B037C) == (int16_t)(2)) {
                    I32(0x29F240) = I32(0x2B0378);
                    I32(0x29F244) = I32(0x2B0374);
                } else {
                    if (I16(0x2B037C) > (int16_t)(6)) {
                        I16(0x2B037C) = 0;
                    }
                }
            }
        }
    } else {
        if (I16(0x2B037C) || (!(I32(0x2AFEE7) & 0x210))) {
            U16(0x2AFEE7) &= 0xC0;
            U16(0x2AFEE7) |= 0x10;
            I32(0x2AFEED) = 0;
            if (I16(0x2B037C)) {
                if (I16(0x2B037C) == (int16_t)(1)) {
                    I32(0x29F240) = I32(0x2B0378);
                    I32(0x29F244) = I32(0x2B0374);
                }
                I16(0x2B037C) = 0;
            }
        }
    }
    if (keys & 0x40) {
        U8(0x9291C) &= (~0x40);
        U8(0x9291F) &= (~0x40);
        U8(0x92920) &= (~0x40);
        U8(0x2AFFE6) &= 0xC0;
        wall_r = (uint16_t)CALL(0x3622E /* map_attr_at */, (I32(0x2AFE90) + 3), I32(0x2AFE94), 1);
        ({ uint16_t t7 = (uint16_t)CALL(0x3622E /* map_attr_at */, (I32(0x2AFE90) + 3), I32(0x2AFE98), 1); wall_r |= t7; });
        ({ uint16_t t8 = (uint16_t)CALL(0x3622E /* map_attr_at */, (I32(0x2AFE90) + 3), (I32(0x2AFE98) + 8), 1); wall_r |= t8; });
        ({ uint16_t t9 = (uint16_t)CALL(0x3622E /* map_attr_at */, (I32(0x2AFE90) + 3), (I32(0x2AFE9C) - 1), 1); wall_r |= t9; });
        ({ int32_t t10 = (int32_t)e_solid_at((I32(0x2AFE90) + 3), I32(0x2AFE94)); wall_r |= t10; });
        ({ int32_t t11 = (int32_t)e_solid_at((I32(0x2AFE90) + 3), (I32(0x2AFE98) - 6)); wall_r |= t11; });
        ({ int32_t t12 = (int32_t)e_solid_at((I32(0x2AFE90) + 3), I32(0x2AFE98)); wall_r |= t12; });
        ({ int32_t t13 = (int32_t)e_solid_at((I32(0x2AFE90) + 3), (I32(0x2AFE98) + 6)); wall_r |= t13; });
        ({ int32_t t14 = (int32_t)e_solid_at((I32(0x2AFE90) + 3), (I32(0x2AFE98) + 12)); wall_r |= t14; });
        ({ int32_t t15 = (int32_t)e_solid_at((I32(0x2AFE90) + 3), (I32(0x2AFE9C) - 1)); wall_r |= t15; });
        wall_r &= 0x80;
        wall_l = (uint16_t)CALL(0x3622E /* map_attr_at */, (I32(0x2AFE88) - 3), I32(0x2AFE94), 1);
        ({ uint16_t t16 = (uint16_t)CALL(0x3622E /* map_attr_at */, (I32(0x2AFE88) - 3), I32(0x2AFE98), 1); wall_l |= t16; });
        ({ uint16_t t17 = (uint16_t)CALL(0x3622E /* map_attr_at */, (I32(0x2AFE88) - 3), (I32(0x2AFE98) + 8), 1); wall_l |= t17; });
        ({ uint16_t t18 = (uint16_t)CALL(0x3622E /* map_attr_at */, (I32(0x2AFE88) - 3), (I32(0x2AFE9C) - 1), 1); wall_l |= t18; });
        ({ int32_t t19 = (int32_t)e_solid_at((I32(0x2AFE88) - 3), I32(0x2AFE94)); wall_l |= t19; });
        ({ int32_t t20 = (int32_t)e_solid_at((I32(0x2AFE88) - 3), (I32(0x2AFE98) - 6)); wall_l |= t20; });
        ({ int32_t t21 = (int32_t)e_solid_at((I32(0x2AFE88) - 3), I32(0x2AFE98)); wall_l |= t21; });
        ({ int32_t t22 = (int32_t)e_solid_at((I32(0x2AFE88) - 3), (I32(0x2AFE98) + 6)); wall_l |= t22; });
        ({ int32_t t23 = (int32_t)e_solid_at((I32(0x2AFE88) - 3), (I32(0x2AFE98) + 12)); wall_l |= t23; });
        ({ int32_t t24 = (int32_t)e_solid_at((I32(0x2AFE88) - 3), (I32(0x2AFE9C) - 1)); wall_l |= t24; });
        wall_l &= 0x80;
        if (wall_r || wall_l) {
            if (((wall_r && (keys & 2)) || (wall_l && (keys & 1))) && (int32_t)(U16(0x2AF790) >> 1 & 0x1)) {
                I32(0x82ADC) = (-7);
                I32(0x82AE0) = 7;
            } else {
                I32(0x82ADC) = (-3);
                I32(0x82AE0) = 3;
            }
            U16(0x2AFEE7) &= (~0x100);
            I16(0x2B037C) = 1;
            I32(0x2B0374) = (-13);
            if (wall_r) {
                if ((keys & 2) && (int32_t)(U16(0x2AF790) >> 1 & 0x1)) {
                    I32(0x2B0378) = (-6);
                } else {
                    I32(0x2B0378) = (-3);
                }
                U8(0x2AFEE6) = 0;
                if ((int32_t)(U16(0x2AF790) & 0x1)) {
                    if ((int32_t)((CALL(0x3622E /* map_attr_at */, (I32(0x2AFE90) + 3), I32(0x2AFE98), 1) >> 9) & 0x1)) {
                        ({ uint32_t t25 = (uint32_t)((uint16_t)(((uint16_t)CALL(0x3636E /* map_get_block */, (I32(0x2AFE90) + 3), I32(0x2AFE98), 1) + 1))); uint32_t t26 = 1; uint32_t t27 = I32(0x2AFE98); uint32_t t28 = (I32(0x2AFE90) + 3); CALL(0x36312 /* map_set_block */, t28, t27, t26, t25); }), e_rubble_throw((I32(0x2AFE90) + 3), I32(0x2AFE98)), (int32_t)e_sound_play(0x28);
                    } else {
                        if ((int32_t)((CALL(0x3622E /* map_attr_at */, (I32(0x2AFE90) + 3), (I32(0x2AFE9C) - 9), 1) >> 9) & 0x1)) {
                            ({ uint32_t t29 = (uint32_t)((uint16_t)(((uint16_t)CALL(0x3636E /* map_get_block */, (I32(0x2AFE90) + 3), (I32(0x2AFE9C) - 9), 1) + 1))); uint32_t t30 = 1; uint32_t t31 = (I32(0x2AFE9C) - 9); uint32_t t32 = (I32(0x2AFE90) + 3); CALL(0x36312 /* map_set_block */, t32, t31, t30, t29); }), e_rubble_throw((I32(0x2AFE90) + 3), (I32(0x2AFE9C) - 9)), (int32_t)e_sound_play(0x28);
                        } else {
                            if ((int32_t)((CALL(0x3622E /* map_attr_at */, (I32(0x2AFE90) + 3), (I32(0x2AFE94) + 8), 1) >> 9) & 0x1)) {
                                ({ uint32_t t33 = (uint32_t)((uint16_t)(((uint16_t)CALL(0x3636E /* map_get_block */, (I32(0x2AFE90) + 3), (I32(0x2AFE94) + 8), 1) + 1))); uint32_t t34 = 1; uint32_t t35 = (I32(0x2AFE94) + 8); uint32_t t36 = (I32(0x2AFE90) + 3); CALL(0x36312 /* map_set_block */, t36, t35, t34, t33); }), e_rubble_throw((I32(0x2AFE90) + 3), (I32(0x2AFE94) + 8)), (int32_t)e_sound_play(0x28);
                            }
                        }
                    }
                }
            } else {
                if ((keys & 1) && (int32_t)(U16(0x2AF790) >> 1 & 0x1)) {
                    I32(0x2B0378) = 6;
                } else {
                    I32(0x2B0378) = 3;
                }
                U8(0x2AFEE6) = 0x80;
                if ((int32_t)(U16(0x2AF790) & 0x1)) {
                    if ((int32_t)((CALL(0x3622E /* map_attr_at */, (I32(0x2AFE88) - 3), I32(0x2AFE98), 1) >> 9) & 0x1)) {
                        ({ uint32_t t37 = (uint32_t)((uint16_t)(((uint16_t)CALL(0x3636E /* map_get_block */, (I32(0x2AFE88) - 3), I32(0x2AFE98), 1) + 1))); uint32_t t38 = 1; uint32_t t39 = I32(0x2AFE98); uint32_t t40 = (I32(0x2AFE88) - 3); CALL(0x36312 /* map_set_block */, t40, t39, t38, t37); }), e_rubble_throw((I32(0x2AFE88) - 3), I32(0x2AFE98)), (int32_t)e_sound_play(0x28);
                    } else {
                        if ((int32_t)((CALL(0x3622E /* map_attr_at */, (I32(0x2AFE88) - 3), (I32(0x2AFE9C) - 9), 1) >> 9) & 0x1)) {
                            ({ uint32_t t41 = (uint32_t)((uint16_t)(((uint16_t)CALL(0x3636E /* map_get_block */, (I32(0x2AFE88) - 3), (I32(0x2AFE9C) - 9), 1) + 1))); uint32_t t42 = 1; uint32_t t43 = (I32(0x2AFE9C) - 9); uint32_t t44 = (I32(0x2AFE88) - 3); CALL(0x36312 /* map_set_block */, t44, t43, t42, t41); }), e_rubble_throw((I32(0x2AFE88) - 3), (I32(0x2AFE9C) - 9)), (int32_t)e_sound_play(0x28);
                        } else {
                            if ((int32_t)((CALL(0x3622E /* map_attr_at */, (I32(0x2AFE88) - 3), (I32(0x2AFE94) + 8), 1) >> 9) & 0x1)) {
                                ({ uint32_t t45 = (uint32_t)((uint16_t)(((uint16_t)CALL(0x3636E /* map_get_block */, (I32(0x2AFE88) - 3), (I32(0x2AFE94) + 8), 1) + 1))); uint32_t t46 = 1; uint32_t t47 = (I32(0x2AFE94) + 8); uint32_t t48 = (I32(0x2AFE88) - 3); CALL(0x36312 /* map_set_block */, t48, t47, t46, t45); }), e_rubble_throw((I32(0x2AFE88) - 3), (I32(0x2AFE94) + 8)), (int32_t)e_sound_play(0x28);
                            }
                        }
                    }
                }
            }
            I16(0x2AFEE4) = 0;
            I32(0x2AFEED) = 0;
            ({ uint32_t t49 = (frame = (I32(0x29F1A0) ? 0x291848 : 0x291798)); uint32_t t50 = 0x2AFE67; CALL(0x121E9 /* object_set_frame */, t50, t49); });
            if (wall_r) {
                I32(at + 0x25) = I32(0x2AFE90);
            } else {
                I32(at + 0x25) = I32(0x2AFE88);
            }
            I32(at + 0x31) = I32(0x2AFE9C);
            U8(at + 0x7F) = 0;
            CALL(0x121E9 /* object_set_frame */, at, 0x2885D8);
            (int32_t)CALL(0x1BAB4 /* sprite_list_1 */, I32(0x29F214), I32(0x29F204), at, U32(at + 0x1D));
            (int32_t)e_sound_play(0x16);
        } else {
            if (I32(0x2AFE80) & 0x40) {
                U8(0x2AFFE6) &= 0xC0;
                I32(0x29F244) = (-11);
                I32(0x2AFEED) = 0;
                I16(0x2AFEE4) = 0;
                U16(0x2AFEE7) &= 0xC0;
                U16(0x2AFEE7) |= 1;
                frame = (I32(0x29F1A0) ? 0x291320 : 0x2910B8);
                (int32_t)e_sound_play(0x16);
            }
        }
    }
    CALL(0x121E9 /* object_set_frame */, 0x2AFE67, frame);
    FREE(0xC4);
    return 0;
}

uint32_t e_player_shot_pose(void)
{
    uint32_t frame = 0;
    if (I32(0x29F1A0) > 30) {
        frame = 0x293738;
    } else {
        if (I32(0x29F1A0) > 27) {
            frame = 0x293790;
        } else {
            frame = 0x2937E8;
        }
    }
    if (I32(0x29F1A0) <= 10) {
        I32(0x29F1A0) = 0;
    }
    CALL(0x121E9 /* object_set_frame */, 0x2AFE67, frame);
    return 0;
}

uint32_t e_player_ground(uint32_t p0, uint32_t p1)
{
    uint32_t at = LOCALS(0xC8);
    U32(at + 0x0) = p0;
    U32(at + 0x4) = p1;
    uint32_t frame = 0;
    uint16_t wall = 0;
    int16_t n = 0;
    if ((((U32(at) & 0x80) && (U32(0x29F238) >= 24)) || (U32(0x9291D) & 8)) && (!(I32(0x2AFEE7) & 0x6000))) {
        U32(0x9291D) &= (~8);
        U8(0x9291C) &= (~0x80);
        U8(0x9291F) &= (~0x80);
        U8(0x92920) &= (~0x80);
        U8(0x9291C) &= (~0x40);
        U8(0x9291F) &= (~0x40);
        U8(0x92920) &= (~0x40);
        U8(at) = 0;
        U8(at + 0x4) = 0;
        U32(0x29F238) = 0;
        I32(0x29F1A0) = 33;
        frame = 0x293738;
    } else {
        if (U32(at) & 0x80) {
            U16(0x2AFEE7) |= 0x80;
            e_player_shoot();
        }
    }
    if (U32(at) & 0x40) {
        U8(0x9291C) &= (~0x40);
        U8(0x9291F) &= (~0x40);
        U8(0x92920) &= (~0x40);
        U8(0x2AFFE6) &= 0xC0;
        if ((int32_t)(U8(0x2AFEE6) >> 7 & 0x1) && (I32(0x82ADC) < (-7))) {
            I32(0x29F240) = I32(0x82ADC);
        } else {
            if ((!((int32_t)(U8(0x2AFEE6) >> 7 & 0x1))) && (I32(0x82AE0) > 7)) {
                I32(0x29F240) = I32(0x82AE0);
            }
        }
        I32(0x29F244) = (-11);
        I32(0x2AFEED) = 0;
        I16(0x2AFEE4) = 0;
        U16(0x2AFEE7) &= 0xC0;
        U16(0x2AFEE7) |= 1;
        frame = (I32(0x29F1A0) ? 0x290D48 : 0x2909D8);
        (int32_t)e_sound_play(0x16);
    } else {
        if (((U32(at) & 3) && (!(I32(0x2AFEE7) & 0x20))) && (!((int32_t)(U16(0x2AF790) >> 1 & 0x1) && (U32(at + 0x4) & 0x30)))) {
            I32(0x82ADC) = (-3);
            I32(0x82AE0) = 3;
            U16(0x2AFEE7) &= 0xC0;
            if (U32(at) & 1) {
                I32(0x29F240) = 1;
                U8(0x2AFEE6) = 0;
                wall = ((uint16_t)CALL(0x3622E /* map_attr_at */, (I32(0x2AFE90) + 1), I32(0x2AFE98), 1) & 0x80);
            } else {
                I32(0x29F240) = (-1);
                U8(0x2AFEE6) = 0x80;
                wall = ((uint16_t)CALL(0x3622E /* map_attr_at */, (I32(0x2AFE88) - 1), I32(0x2AFE98), 1) & 0x80);
            }
            if (wall) {
                I16(0x2AFEE4) = 0;
                U16(0x2AFEE7) |= 0x1000;
                frame = e_shooting_frame(0x290718);
            } else {
                if ((I16(0x2AFEE4)++) < (int16_t)(4)) {
                    frame = e_shooting_frame(0x290820);
                } else {
                    if ((++I16(0x2AFEE2)) > (int16_t)(19)) {
                        I16(0x2AFEE2) = 0;
                    }
                    if (I16(0x2AFEE2) < (int16_t)(0)) {
                        I16(0x2AFEE2) = 0;
                    }
                    n = (I16(0x2AFEE2) >> 1);
                    if ((int32_t)((CALL(0x3622E /* map_attr_at */, I32(0x2AFE8C), (I32(0x2AFE9C) - 4), 1) >> 13) & 0x1)) {
                        n >>= 1;
                    }
                    frame = (I32(0x29F1A0) ? (0x290718 + (uint32_t)((n + 18)) * 0x58) : (0x290718 + (uint32_t)((n + 8)) * 0x58));
                    I16(0x2AFEE4) = 4;
                }
            }
        } else {
            if (((U32(at + 0x4) & 0x30) && (int32_t)(U16(0x2AF790) >> 1 & 0x1)) || (I32(0x2AFEE7) & 0x20)) {
                U16(0x2AFEE7) &= 0xE0;
                if (!(I32(0x2AFEE7) & 0x20)) {
                    I32(0x82ADC) = (-7);
                    I32(0x82AE0) = 7;
                    U16(0x2AFEE7) |= 0x20;
                    I16(0x2AFEE4) = 0;
                    I16(0x2AFEE2) = 0;
                    frame = (I32(0x29F1A0) ? 0x291C68 : 0x291BB8);
                    I32(0x2AFF57) = I32(0x2AFE98);
                    I32(0x2AFF4B) = I32(0x2AFE8C);
                    U8(0x2AFFA5) = U8(0x2AFEE6);
                    CALL(0x121E9 /* object_set_frame */, 0x2AFF26, 0x292AD8);
                    (int32_t)CALL(0x1BAB4 /* sprite_list_1 */, I32(0x29F214), I32(0x29F204), 0x2AFF26, U32(0x2AFF43));
                    (int32_t)e_sound_play(0x18);
                } else {
                    if ((U32(at + 0x4) & 0x30) && (I16(0x2AFEE4) < (int16_t)(20))) {
                        if (((!((int32_t)(U8(0x2AFEE6) >> 7 & 0x1))) && (U32(at + 0x4) & 0x10)) || ((int32_t)(U8(0x2AFEE6) >> 7 & 0x1) && (U32(at + 0x4) & 0x20))) {
                            if (I16(0x2AFEE4) < (int16_t)(4)) {
                                frame = (I32(0x29F1A0) ? 0x291C68 : 0x291BB8);
                            } else {
                                frame = (I32(0x29F1A0) ? 0x291CC0 : 0x291C10);
                            }
                            if ((int32_t)(U8(0x2AFEE6) >> 7 & 0x1)) {
                                I32(0x29F240) = (-10);
                            } else {
                                I32(0x29F240) = 10;
                            }
                            if (I16(0x2AFEE4) < (int16_t)(15)) {
                                CALL(0x121E9 /* object_set_frame */, 0x2AFF26, (0x290718 + (uint32_t)(((I16(0x2AFEE4) >> 2) + 104)) * 0x58));
                                (int32_t)CALL(0x1BAB4 /* sprite_list_1 */, I32(0x29F214), I32(0x29F204), 0x2AFF26, U32(0x2AFF43));
                            }
                            if (I32(0x2AFEE4) & 1) {
                                I32((at + 0x8) + 0x25) = I32(0x2AFE88);
                                I32((at + 0x8) + 0x31) = I32(0x2AFE9C);
                                I32((at + 0x8) + 0xA2) = 0;
                                I32((at + 0x8) + 0xA6) = (-1);
                                CALL(0x230B0 /* object_spawn */, (at + 0x8), 4);
                            }
                            I16(0x2AFEE4)++;
                        } else {
                            U8(0x2AFFE6) &= 0xC0;
                            U16(0x2AFEE7) &= (~0x4020);
                            U16(0x2AFEE7) |= 0x4000;
                            I16(0x2AFEE4) = 0;
                            frame = (I32(0x29F1A0) ? 0x291CC0 : 0x291C10);
                        }
                    } else {
                        U8(0x2AFFE6) &= 0xC0;
                        U16(0x2AFEE7) &= (~0x4020);
                        U16(0x2AFEE7) |= 0x4000;
                        I16(0x2AFEE4) = 0;
                        frame = (I32(0x29F1A0) ? 0x291CC0 : 0x291C10);
                    }
                }
            } else {
                if (I32(0x2AFEE7) & 0x4000) {
                    frame = (I32(0x29F1A0) ? 0x291C68 : 0x291BB8);
                    if ((I16(0x2AFEE4)++) < (int16_t)(4)) {
                        I32(0x82ADC) = (-3);
                        I32(0x82AE0) = 3;
                        U16(0x2AFEE7) &= (~0x4000);
                        I16(0x2AFEE4) = 0;
                    }
                } else {
                    if (I32(0x2AFEE7) & 0x2000) {
                        I32(0x82ADC) = (-3);
                        I32(0x82AE0) = 3;
                        I32(0x2AFEE9) = 0;
                        if ((++I16(0x2AFEE4)) <= (int16_t)(3)) {
                            frame = (I32(0x29F1A0) ? 0x2914D8 : 0x291270);
                        } else {
                            if (I16(0x2AFEE4) <= (int16_t)(6)) {
                                frame = (I32(0x29F1A0) ? 0x291530 : 0x2912C8);
                            } else {
                                U16(0x2AFEE7) &= (~0x2000);
                                frame = (I32(0x29F1A0) ? 0x290928 : 0x290718);
                                I16(0x2AFEE4) = 0;
                            }
                        }
                    } else {
                        if (!(I32(0x2AFEE7) & 0x1000)) {
                            I32(0x82ADC) = (-3);
                            I32(0x82AE0) = 3;
                            U16(0x2AFEE7) |= 0x1000;
                            I16(0x2AFEE2) = 0;
                            I16(0x2AFEE4) = 0;
                            frame = e_shooting_frame(0x290718);
                        }
                    }
                }
            }
        }
    }
    if (I32(0x2AFEE7) & 0x1000) {
        if (I32(0x29F1A0)) {
            frame = e_shooting_frame(0x290718);
        } else {
            if (I16(0x2AFE7C) > (int16_t)(4)) {
                if ((++I16(0x2AFEE2)) > (int16_t)(103)) {
                    I16(0x2AFEE2) = 0;
                }
                if ((I16(0x2AFEE2) >= (int16_t)(60)) && (I16(0x2AFEE2) <= (int16_t)(63))) {
                    frame = 0x290770;
                } else {
                    if ((I16(0x2AFEE2) >= (int16_t)(64)) && (I16(0x2AFEE2) <= (int16_t)(67))) {
                        frame = 0x2907C8;
                    } else {
                        if ((I16(0x2AFEE2) >= (int16_t)(68)) && (I16(0x2AFEE2) <= (int16_t)(71))) {
                            frame = 0x290770;
                        } else {
                            if ((I16(0x2AFEE2) >= (int16_t)(90)) && (I16(0x2AFEE2) <= (int16_t)(91))) {
                                frame = 0x290770;
                            } else {
                                if ((I16(0x2AFEE2) >= (int16_t)(92)) && (I16(0x2AFEE2) <= (int16_t)(93))) {
                                    frame = 0x2907C8;
                                } else {
                                    if ((I16(0x2AFEE2) >= (int16_t)(94)) && (I16(0x2AFEE2) <= (int16_t)(95))) {
                                        frame = 0x290770;
                                    } else {
                                        if ((I16(0x2AFEE2) >= (int16_t)(98)) && (I16(0x2AFEE2) <= (int16_t)(99))) {
                                            frame = 0x290770;
                                        } else {
                                            if ((I16(0x2AFEE2) >= (int16_t)(100)) && (I16(0x2AFEE2) <= (int16_t)(101))) {
                                                frame = 0x2907C8;
                                            } else {
                                                if ((I16(0x2AFEE2) >= (int16_t)(102)) && (I16(0x2AFEE2) <= (int16_t)(103))) {
                                                    frame = 0x290770;
                                                } else {
                                                    frame = 0x290718;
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
                if ((++I16(0x2AFEE2)) > (int16_t)(95)) {
                    I16(0x2AFEE2) = 0;
                }
                if ((I16(0x2AFEE2) >= (int16_t)(8)) && (I16(0x2AFEE2) <= (int16_t)(15))) {
                    frame = 0x2908D0;
                } else {
                    if ((I16(0x2AFEE2) >= (int16_t)(24)) && (I16(0x2AFEE2) <= (int16_t)(31))) {
                        frame = 0x290878;
                    } else {
                        if ((I16(0x2AFEE2) >= (int16_t)(40)) && (I16(0x2AFEE2) <= (int16_t)(47))) {
                            frame = 0x2908D0;
                        } else {
                            if ((I16(0x2AFEE2) >= (int16_t)(56)) && (I16(0x2AFEE2) <= (int16_t)(63))) {
                                frame = 0x290878;
                            } else {
                                if ((I16(0x2AFEE2) >= (int16_t)(72)) && (I16(0x2AFEE2) <= (int16_t)(79))) {
                                    frame = 0x2908D0;
                                } else {
                                    if ((I16(0x2AFEE2) >= (int16_t)(81)) && (I16(0x2AFEE2) <= (int16_t)(82))) {
                                        frame = 0x290770;
                                    } else {
                                        if ((I16(0x2AFEE2) >= (int16_t)(83)) && (I16(0x2AFEE2) <= (int16_t)(84))) {
                                            frame = 0x2907C8;
                                        } else {
                                            if ((I16(0x2AFEE2) >= (int16_t)(85)) && (I16(0x2AFEE2) <= (int16_t)(86))) {
                                                frame = 0x290770;
                                            } else {
                                                if ((I16(0x2AFEE2) >= (int16_t)(88)) && (I16(0x2AFEE2) <= (int16_t)(95))) {
                                                    frame = 0x290878;
                                                } else {
                                                    frame = 0x290718;
                                                }
                                            }
                                        }
                                    }
                                }
                            }
                        }
                    }
                }
                if ((I32(0x29F1F4) == 2) && (((I16(0x2AFEE2) == (int16_t)(25)) || (I16(0x2AFEE2) == (int16_t)(57))) || (I16(0x2AFEE2) == (int16_t)(89)))) {
                    I32((at + 0x8) + 0x25) = I32(0x2AFEB0);
                    I32((at + 0x8) + 0x31) = I32(0x2AFEB4);
                    I32((at + 0x8) + 0xA2) = 0;
                    I32((at + 0x8) + 0xA6) = (-1);
                    CALL(0x230B0 /* object_spawn */, (at + 0x8), 0x2E);
                }
            }
        }
        U16(0x2AFEE7) &= 0x10C0;
        I16(0x2AFEE4) = 0;
    }
    if (U32(at) & 8) {
        if ((int32_t)((CALL(0x3622E /* map_attr_at */, I32(0x2AFE8C), I32(0x2AFE98), 1) >> 8) & 0x1)) {
            U16(0x2AFEE7) &= 0xC0;
            U16(0x2AFEE7) |= 0x600;
            I32(0x2AFEED) = 0;
            I32(0x2AFEE9) = 0;
            I16(0x2AFEE4) = 0;
            I32(0x2AFE8C) = ((I32(0x2AFE8C) & (~0xF)) + 8);
            I32(0x29F240) = 0;
            I32(0x29F244) = 0;
            frame = 0x2918F8;
        }
    } else {
        if (U32(at) & 4) {
            if ((int32_t)((CALL(0x3622E /* map_attr_at */, I32(0x2AFE8C), I32(0x2AFE9C), 1) >> 8) & 0x1)) {
                U16(0x2AFEE7) &= 0xC0;
                U16(0x2AFEE7) |= 0xE00;
                I32(0x2AFEED) = 0;
                I32(0x2AFEE9) = 0;
                I16(0x2AFEE4) = 0;
                I32(0x2AFE8C) = ((I32(0x2AFE8C) & (~0xF)) + 8);
                I32(0x29F240) = 0;
                I32(0x29F244) = 0;
                frame = 0x291B08;
            }
        }
    }
    CALL(0x121E9 /* object_set_frame */, 0x2AFE67, frame);
    FREE(0xC8);
    return 0;
}
