/* Made by tools/port_asm.py from the machine code of MMXRUN.EXE (050C68-05FD32): not to be edited. */
#include "enemies.h"

/* the capsule's four parts */
void capsule_draw(uint32_t obj)
{
    uint32_t part1 = obj + OBJ_SIZE;
    uint32_t part2 = obj + 2 * OBJ_SIZE;
    uint32_t part3 = obj + 3 * OBJ_SIZE;

    object_set_frame(obj, EFFECT_FRAMES + (I32(LITE_SET) + 17) * FRAME_SIZE);
    I32(part1 + OBJ_SPEED_X) = I32(obj + OBJ_SPEED_X);
    I32(part1 + OBJ_SPEED_Y) = I32(obj + OBJ_SPEED_Y);
    I32(part1 + OBJ_X) = I32(obj + OBJ_BOXES + 0x10);
    I32(part1 + OBJ_Y) = I32(obj + OBJ_BOXES + 0x14);
    object_set_frame(part1, EFFECT_FRAMES + (I32(LITE_SET) + 18) * FRAME_SIZE);
    I32(part2 + OBJ_X) = I32(obj + OBJ_BOXES + 0x10);
    I32(part2 + OBJ_Y) = I32(obj + OBJ_BOXES + 0x14);
    object_set_frame(part2, EFFECT_FRAMES + (I32(LITE_SET) + I32(VENT_FRAMES + ((I16(part2 + OBJ_TIMER) >> 2) << 2)) + 23) * FRAME_SIZE);
    U16(part2 + OBJ_TIMER)++;
    if (I16(part2 + OBJ_TIMER) > 15)
        U16(part2 + OBJ_TIMER) = 0;
    I32(part3 + OBJ_SPEED_X) = I32(obj + OBJ_SPEED_X);
    I32(part3 + OBJ_SPEED_Y) = I32(obj + OBJ_SPEED_Y);
    I32(part3 + OBJ_X) = I32(obj + OBJ_BOXES + 0x18);
    I32(part3 + OBJ_Y) = I32(obj + OBJ_BOXES + 0x1C);
    object_set_frame(part3, U32(part3 + OBJ_FRAME));
}

/* boss of stage 2 */
#define FRAME 0x8
void enemy_46_chill_penguin(uint32_t obj)
{
    uint32_t at = LOCALS(FRAME);
    memset(M + at, 0, FRAME);
    int32_t n = 0, n3 = 0, n4 = 0, n5 = 0, n6 = 0, camera_y = 0, n7 = 0, n8 = 0, n9 = 0, n10 = 0;
    int32_t penguin_wind = 0, camera_y2 = 0, n11 = 0, pengboss_set = 0, n14 = 0, pengboss_set2 = 0;
    int32_t aim_x = 0, pengboss_set3 = 0, n15 = 0, n16 = 0, n17 = 0;

    I32(at) = obj + 0x17E;
    I32(at + 0x4) = obj + 0x23D;
    I32(PROBE_DY) = -20;
    I32(PROBE_H) = 20;
    if (U8(obj + 0xDA) & 0x80) {
        if (I16(obj + 0xD4) > 0) {
            if (U8(obj + 0xD9) & 0x80) {
                e_anim_run(CHILL_PENGUIN_SCRIPT, obj);
                int32_t anim_cmd = U16(ANIM_CMD) - 1;
                if ((uint16_t)anim_cmd <= 15) {
                    switch ((uint16_t)anim_cmd) {
                    case 0:
                        if (I32(PLAYER) != 3)
                            goto L1;
                        I32(PLAYER) = 18;
                        I32(PLAYER + OBJ_ANIM_STEP) = 0;
                        U16(X_POSED) = 0;
                        I32(obj + 0xB1)++;
                        n = 1;
                        goto L2;
                    case 1:
                        U8(obj + 0xD9) &= ~0x80;
                        U8(obj + 0xD8) |= 1;
                        goto L3;
                    case 2:
                        U8(obj + 0xD9) &= ~0x80;
                        U8(obj + 0xD8) |= 2;
                        goto L3;
                    case 3:
                        I32(PLAYER) = 3;
                        n = 2;
                        goto L2;
                    case 4:
                        U8(obj + 0xD9) |= 4;
                        U16(obj + 0xD2) = 9;
                        if (I32(PLAYER + OBJ_X) <= I32(obj + 0xE4))
                            U8(obj + 0x13E) = 0x80;
                        else
                            U8(obj + 0x13E) = 0;
                        object_set_frame(obj + 0xBF, U32(obj + 0xDC));
                        I32(PALETTE_TYPE) = ASM0(0x072981 /* rand */) & 0xFF;
                        if (!(U8(PALETTE_TYPE) & 3) && !(U8(obj + 0xD9) & 1) && !(U8(I32(at) + OBJ_FLAGS) & 0x40) && !(U8(I32(at + 0x4) + OBJ_FLAGS) & 0x40)) {
                            int32_t n2 = I32(CAMERA_X) + 0xA0 - I32(obj + 0xE4);
                            if (n2 < 0)
                                n2 = -n2;
                            if (n2 < 32) {
                                U8(obj + 0xD9) &= ~4;
                                n3 = 0x8005;
                                goto L4;
                            }
                        }
                        if (I32(PALETTE_TYPE) >= 48) {
                            if (I32(PALETTE_TYPE) >= 80) {
                                if (I32(PALETTE_TYPE) >= 96) {
                                    if (I32(PALETTE_TYPE) < 0x90 && !(U8(obj + 0xD9) & 1)) {
                                        U8(obj + 0xD9) &= ~4;
                                        n3 = 0x8006;
                                    } else
                                        n3 = 0x8007;
                                } else {
                                    U8(obj + 0xD9) &= ~4;
                                    n3 = 0x8003;
                                }
                            } else {
                                U8(obj + 0xD9) &= ~4;
                                U16(obj + 0xD2) = 0;
                                n3 = 0x8002;
                            }
                        } else
                            n3 = 0x8001;
L4:;
                        anim_call(CHILL_PENGUIN_SCRIPT, obj, n3);
                        goto L1;
                    case 5:
                        U8(obj + 0xD9) &= ~0x80;
                        U8(obj + 0xD8) |= 4;
                        U16(obj + 0x13C) = 16;
                        I32(obj + 0x161) = 14;
                        n4 = 59;
                        break;
                    case 6:
                        U8(obj + 0xD9) |= 0x20;
                        I32(SPAWNER + OBJ_X) = I32(obj + 0x108);
                        I32(SPAWNER + OBJ_Y) = I32(obj + 0x10C);
                        U8(SPAWNER + OBJ_FACING) = U8(obj + 0x13E);
                        if (ASM0(0x072981 /* rand */) & 1)
                            n5 = 51;
                        else
                            n5 = 52;
                        object_spawn(SPAWNER, n5);
                        if (I32(PLAYER + OBJ_X) <= I32(obj + 0xE4)) {
                            U8(obj + 0x13E) = 0x80;
                            goto L1;
                        }
                        U8(obj + 0x13E) = 0;
                        goto L1;
                    case 7:
                        U8(obj + 0xD9) &= ~0x80;
                        U8(obj + 0xD8) |= 8;
                        I32(obj + 0x161) = (I32(PLAYER + OBJ_X) - I32(obj + 0xE4)) / 33;
                        I32(obj + 0x165) = -16;
                        goto L1;
                    case 8: {
                        U16(obj + 0xD8) &= ~0x8008;
                        U8(obj + 0xD8) |= 8;
                        int32_t camera_x = I32(CAMERA_X);
                        I32(obj + 0x161) = (camera_x + 0xA0 - I32(obj + 0xE4)) / 16;
                        I32(obj + 0x165) = -16;
                        if (camera_x + 0xA0 >= I32(obj + 0xE4))
                            U8(obj + 0x13E) = 0;
                        else
                            U8(obj + 0x13E) = 0x80;
                        object_set_frame(obj + 0xBF, U32(obj + 0xDC));
                        goto L5;
                    }
                    case 9:
                        U16(obj + 0xD8) &= ~0x8080;
                        U8(obj + 0xD8) |= 0x80;
                        goto L1;
                    case 10:
                        U16(obj + 0xD8) &= ~0x8010;
                        U8(obj + 0xD8) |= 0x10;
                        goto L1;
                    case 11:
                        U16(obj + 0xD8) &= ~0x8020;
                        U8(obj + 0xD8) |= 0x20;
                        goto L1;
                    case 12:
                        U16(obj + 0xD8) &= ~0x8040;
                        U8(obj + 0xD8) |= 0x40;
                        U16(obj + 0x13C) = 0;
                        U16(obj + 0x13A) = 0;
                        n4 = 79;
                        break;
                    case 13:
                        U8(obj + 0xD9) |= 1;
                        I32(PENGUIN_WIND_TIME) = 60;
                        if (U8(obj + 0x13E) & 0x80)
                            n6 = -1;
                        else
                            n6 = 1;
                        I32(PENGUIN_WIND_WAY) = n6;
                        I32(PENGUIN_WIND) = 0;
                        if (I32(STAGE) >= 9) {
                            ASM(0x0350E5 /* block_picture_copy */, 0, 0x245, 1);
                            camera_y = I32(CAMERA_Y) + 0x100;
                        } else {
                            ASM(0x0350E5 /* block_picture_copy */, 0, 0x29F, 1);
                            camera_y = I32(CAMERA_Y) + 0xD0;
                        }
                        map_copy_area(I32(CAMERA_X), camera_y, 20, 13, I32(CAMERA_X), I32(CAMERA_Y), 2);
                        n4 = 80;
                        break;
                    case 14:
                        U8(obj + 0xD9) |= 4;
                        U8(obj + 0xD9) &= ~0x20;
                        goto L1;
                    case 15:
                        U8(obj + 0xD9) &= ~4;
                        goto L1;
                    }
                    e_sound_play(n4);
                    goto L1;
L3:;
                    U16(obj + 0x13C) = 0;
                    goto L1;
L2:;
                    e_music_play(n, 0);
L5:;
                }
            }
L1:;
            if (U8(obj + 0xDA) & 0x20 && !(U8(obj + 0xD9) & 2) && U16(obj + 0x138) == 23) {
                if (U8(obj + 0xD9) & 4) {
                    U8(obj + 0xD9) &= ~0x82;
                    U8(obj + 0xD9) |= 2;
                    if (U8(obj + 0x13E) & 0x80)
                        n7 = 4;
                    else
                        n7 = -4;
                    I32(obj + 0x141) = n7;
                    if (I32(obj + 0x145) < -4 || !I32(obj + 0x145))
                        I32(obj + 0x145) = -4;
                    if (I32(WEAPON) == 4) {
                        U8(obj + 0xD9) |= 0x40;
                        e_sound_play(81);
                    }
                } else if (U8(obj + 0xD9) & 0x20) {
                    U8(obj + 0xD9) |= 2;
                    if (U8(obj + 0x13E) & 0x80)
                        n8 = 4;
                    else
                        n8 = -4;
                    I32(obj + 0x141) = n8;
                }
            }
            if (U8(obj + 0xD9) & 1) {
                if (I32(PENGUIN_WIND_WAY) >= 0) {
                    if (I32(STAGE) >= 9) {
                        n9 = !(U8(PENGUIN_WIND_TIME) & 2) + 0x243;
                        n10 = 0x245;
                    } else {
                        n9 = !(U8(PENGUIN_WIND_TIME) & 2) + 0x29D;
                        n10 = 0x29F;
                    }
                } else if (I32(STAGE) >= 9) {
                    n9 = !(U8(PENGUIN_WIND_TIME) & 2) + 0x241;
                    n10 = 0x245;
                } else {
                    n9 = !(U8(PENGUIN_WIND_TIME) & 2) + 0x29B;
                    n10 = 0x29F;
                }
                ASM(0x0350E5 /* block_picture_copy */, (uint16_t)n9, n10, 1);
                if (I32(PENGUIN_WIND) >= 0)
                    penguin_wind = I32(PENGUIN_WIND);
                else
                    penguin_wind = -I32(PENGUIN_WIND);
                if (penguin_wind < 4)
                    I32(PENGUIN_WIND) += I32(PENGUIN_WIND_WAY);
                uint32_t part_ = U32(at);
                if (U8(part_ + OBJ_FLAGS) & 0x80) {
                    int32_t penguin_wind2 = I32(PENGUIN_WIND);
                    I32(part_ + OBJ_SPEED_X) += penguin_wind2 + penguin_wind2;
                }
                uint32_t part_n2 = U32(at + 0x4);
                if (U8(part_n2 + OBJ_FLAGS) & 0x80) {
                    int32_t penguin_wind3 = I32(PENGUIN_WIND);
                    I32(part_n2 + OBJ_SPEED_X) += penguin_wind3 + penguin_wind3;
                }
                U8(PLAYER_HIT_SIDE) |= 0x20;
                I32(PLAYER + OBJ_SPEED_X) += I32(PENGUIN_WIND);
                I32(PENGUIN_WIND_TIME)--;
                if (I32(PENGUIN_WIND_TIME) <= 0) {
                    U8(obj + 0xD9) &= ~1;
                    if (I32(STAGE) >= 9) {
                        ASM(0x0350E5 /* block_picture_copy */, 0, 0x245, 1);
                        camera_y2 = I32(CAMERA_Y) - 0x100;
                    } else {
                        ASM(0x0350E5 /* block_picture_copy */, 0, 0x29F, 1);
                        camera_y2 = I32(CAMERA_Y) + 0x1A0;
                    }
                    map_copy_area(I32(CAMERA_X), camera_y2, 20, 13, I32(CAMERA_X), I32(CAMERA_Y), 2);
                }
            }
            I32(PUSH_X) = 0;
            I32(PUSH_Y) = 0;
            if (U8(obj + 0xD8) & 1) {
                I32(obj + 0x141) = 0;
                if (I32(obj + 0xF0) >= I32(obj + 0x75))
                    U16(LAND_HIT) = ASM(0x035F87 /* layer_render */, obj + 0xBF, 1, 3);
                else {
                    I32(obj + 0x145) = 4;
                    I32(PUSH_Y) = 4;
                    U16(LAND_HIT) = 0;
                }
                I32(obj + 0xE4) += I32(PUSH_X);
                I32(obj + 0xF0) += I32(PUSH_Y);
                object_set_frame(obj + 0xBF, EFFECT_FRAMES + (I32(PENGBOSS_SET) + 9) * FRAME_SIZE);
                if (U8(LAND_HIT) & 4) {
                    U16(obj + 0xD8) &= ~0x8001;
                    U8(obj + 0xD9) |= 0x80;
                }
            } else if (U8(obj + 0xD8) & 2) {
                if (I16(obj + 0x13C) >= 4) {
                    if (I16(obj + 0x13C) >= 8) {
                        if (I16(obj + 0x13C) < 12) {
                            n11 = I32(PENGBOSS_SET) * FRAME_SIZE + 0xB0;
                            pengboss_set = EFFECT_FRAMES;
                            goto L6;
                        }
                        if (I16(obj + 0x13C) < 16) {
                            pengboss_set = I32(PENGBOSS_SET) + 10;
                            goto L7;
                        }
                        if (I16(obj + 0x13C) < 42) {
                            pengboss_set = I32(PENGBOSS_SET) + 16;
                            goto L7;
                        }
                        if (I16(obj + 0x13C) >= 44) {
                            if (I16(obj + 0x13C) >= 46) {
                                n11 = EFFECT_FRAMES;
                                pengboss_set = I32(PENGBOSS_SET) * FRAME_SIZE;
                                goto L6;
                            }
                            pengboss_set = I32(PENGBOSS_SET) + 2;
                            goto L7;
                        }
                    }
                    pengboss_set = I32(PENGBOSS_SET) + 1;
L7:;
                    pengboss_set = pengboss_set * FRAME_SIZE;
                } else
                    pengboss_set = I32(PENGBOSS_SET) * FRAME_SIZE;
                n11 = EFFECT_FRAMES;
L6:;
                object_set_frame(obj + 0xBF, pengboss_set + n11);
                U16(obj + 0x13C)++;
                if (I16(obj + 0x13C) > 63) {
                    U8(obj + 0xD9) |= 0x80;
                    U8(obj + 0xD8) &= ~2;
                }
                int32_t hits = U16(obj + 0xD4);
                if ((int16_t)hits <= 32) {
                    if ((int16_t)hits >= 32)
                        goto L8;
                    U16(obj + 0xD4)++;
                } else
                    U16(obj + 0xD4) = 1;
                e_sound_play(30);
            } else if (U8(obj + 0xD8) & 0x40) {
                if (U8(obj + 0xD9) & 2) {
                    U16(LAND_HIT) = ASM(0x035F87 /* layer_render */, obj + 0xBF, 1, 1);
                    I32(obj + 0xE4) += I32(PUSH_X);
                    U8(obj + 0xD9) &= ~0x42;
                }
                object_set_frame(obj + 0xBF, EFFECT_FRAMES + (I32(PENGBOSS_SET) + 11) * FRAME_SIZE);
                U16(obj + 0x13A)--;
                if (I16(obj + 0x13A) <= 0) {
                    I32(SPAWNER + OBJ_X) = I32(obj + 0x108);
                    I32(SPAWNER + OBJ_Y) = I32(obj + 0x10C);
                    U8(SPAWNER + OBJ_FACING) = U8(obj + 0x13E);
                    I32(SPAWNER + OBJ_AIM_X) = 4;
                    object_spawn(SPAWNER, 53);
                    U16(obj + 0x13A) = 4;
                    U16(obj + 0x13C)++;
                }
                if (U16(obj + 0x13C) == 4) {
                    int32_t n12 = 0;
                    int32_t n13 = 32;
                    for (;;) {
                        I32(I32(at + n12)) = 71;
                        if (U8(obj + 0x13E) & 0x80)
                            n14 = -n13;
                        else
                            n14 = n13;
                        I32(I32(at + n12) + OBJ_SPAWN_X) = I32(obj + 0x108) + n14;
                        I32(I32(at + n12) + OBJ_SPAWN_Y) = I32(obj + 0x10C);
                        U8(I32(at + n12) + OBJ_SPAWN_FACING) = U8(obj + 0x13E);
                        uint32_t part_n3 = U32(at + n12);
                        U8(part_n3 + OBJ_FLAGS) |= 0x40;
                        if (n12 + 4 == 8)
                            break;
                        n12 += 4;
                        n13 += 32;
                    }
                }
                if (U16(obj + 0x13C) == 12) {
                    U8(obj + 0xD9) |= 0x80;
                    U8(obj + 0xD8) &= ~0x40;
                }
            } else if (U8(obj + 0xD9) & 2) {
                U16(LAND_HIT) = ASM(0x035F87 /* layer_render */, obj + 0xBF, 1, 1);
                I32(obj + 0xE4) += I32(PUSH_X);
                I32(obj + 0xF0) += I32(PUSH_Y);
                if (U8(obj + 0xD9) & 0x40 && !(U8(obj + 0x138) & 2))
                    pengboss_set2 = I32(PENGBOSS_SET) + 15;
                else
                    pengboss_set2 = I32(PENGBOSS_SET) + 14;
                object_set_frame(obj + 0xBF, EFFECT_FRAMES + pengboss_set2 * FRAME_SIZE);
                if (U8(LAND_HIT) & 4) {
                    I32(obj + 0x141) = 0;
                    I32(obj + 0x145) = 0;
                    if (!(U8(obj + 0xD9) & 0x40) || I16(obj + 0x138) <= 0) {
                        U8(obj + 0xD9) &= ~0x42;
                        if (U8(obj + 0xD9) & 4) {
                            U8(obj + 0xD9) |= 0x80;
                            anim_goto(CHILL_PENGUIN_SCRIPT, obj, 0x8000);
                        }
                    }
                }
            } else if (U8(obj + 0xD8) & 4) {
                if (U8(obj + 0x13E) & 0x80)
                    aim_x = -I32(obj + 0x161);
                else
                    aim_x = I32(obj + 0x161);
                I32(obj + 0x141) = aim_x;
                U16(LAND_HIT) = ASM(0x035F87 /* layer_render */, obj + 0xBF, 1, 1);
                I32(obj + 0xE4) += I32(PUSH_X);
                I32(obj + 0xF0) += I32(PUSH_Y);
                U16(obj + 0x13C)--;
                if (I16(obj + 0x13C) <= 0) {
                    I32(obj + 0x161)--;
                    if (I32(obj + 0x161) > 0)
                        U16(obj + 0x13C) = 1;
                    else {
                        U8(obj + 0xD9) |= 0x80;
                        U8(obj + 0xD8) &= ~4;
                        U16(obj + 0xD2) = 9;
                    }
                }
                if (U8(LAND_HIT) & 8)
                    U8(obj + 0x13E) = 0;
                else if (U8(LAND_HIT) & 0x10)
                    U8(obj + 0x13E) = 0x80;
                object_set_frame(obj + 0xBF, EFFECT_FRAMES + (I32(PENGBOSS_SET) + 13) * FRAME_SIZE);
                if ((uint16_t)hitbox_collide(I32(at), obj + 0xBF) != 0) {
                    uint32_t part_n4 = U32(at);
                    if (U8(part_n4 + OBJ_FLAGS) & 0x80)
                        U16(part_n4 + OBJ_HITS) = 0;
                }
                if ((uint16_t)hitbox_collide(I32(at + 0x4), obj + 0xBF) != 0) {
                    uint32_t part_n5 = U32(at + 0x4);
                    if (U8(part_n5 + OBJ_FLAGS) & 0x80)
                        U16(part_n5 + OBJ_HITS) = 0;
                }
            } else if (U8(obj + 0xD8) & 8) {
                I32(obj + 0x141) = 0;
                I32(obj + 0x145) = 0;
                I32(PUSH_X) = I32(obj + 0x161);
                I32(PUSH_Y) = I32(obj + 0x165);
                ASM(0x035F87 /* layer_render */, obj + 0xBF, 1, 1);
                I32(obj + 0xE4) += I32(PUSH_X);
                I32(obj + 0xF0) += I32(PUSH_Y);
                object_set_frame(obj + 0xBF, EFFECT_FRAMES + (I32(PENGBOSS_SET) + 3) * FRAME_SIZE);
                U8(obj + 0xD9) |= 0x80;
                U8(obj + 0xD8) &= ~8;
            } else {
                if (U8(obj + 0xD8) & 0x10) {
                    U16(LAND_HIT) = ASM(0x035F87 /* layer_render */, obj + 0xBF, 1, 1);
                    I32(obj + 0xE4) += I32(PUSH_X);
                    I32(obj + 0xF0) += I32(PUSH_Y);
                    pengboss_set3 = EFFECT_FRAMES + (I32(PENGBOSS_SET) + 5) * FRAME_SIZE;
                    if (I32(obj + 0x145) >= 0) {
                        U8(obj + 0xD9) |= 0x80;
                        U8(obj + 0xD8) &= ~0x10;
                        goto L9;
                    }
                    if (I32(obj + 0x145) > -8)
                        goto L9;
                    pengboss_set3 = I32(PENGBOSS_SET) + 4;
                } else {
                    if (!(U8(obj + 0xD8) & 0x20)) {
                        if (!(U8(obj + 0xD8) & 0x80))
                            goto L8;
                        if (U8(obj + 0x13E) & 0x80)
                            n15 = I32(obj + 0x49) + I32(0x28A3F8 + I32(PENGBOSS_SET) * FRAME_SIZE);
                        else
                            n15 = I32(obj + 0x49) - I32(0x28A3F8 + I32(PENGBOSS_SET) * FRAME_SIZE);
                        I32(obj + 0xE4) = n15;
                        int32_t pengboss_set4 = I32(PENGBOSS_SET);
                        I32(obj + 0xF0) = I32(obj + 0x4D) - I32(0x28A3FC + pengboss_set4 * FRAME_SIZE);
                        object_set_frame(obj + 0xBF, EFFECT_FRAMES + (pengboss_set4 + 6) * FRAME_SIZE);
                        U8(obj + 0xD9) |= 0x80;
                        U8(obj + 0xD8) &= ~0x80;
                        I32(obj + 0x141) = 0;
                        I32(obj + 0x145) = 0;
                        goto L8;
                    }
                    int32_t hit2 = ASM(0x035F87 /* layer_render */, obj + 0xBF, 1, 1);
                    U16(LAND_HIT) = hit2;
                    I32(obj + 0xE4) += I32(PUSH_X);
                    I32(obj + 0xF0) += I32(PUSH_Y);
                    if (hit2 & 4) {
                        U8(obj + 0xD9) |= 0x80;
                        U8(obj + 0xD8) &= ~0x20;
                        pengboss_set3 = I32(PENGBOSS_SET) * FRAME_SIZE;
                        goto L10;
                    }
                    pengboss_set3 = I32(PENGBOSS_SET) + 9;
                }
                pengboss_set3 = pengboss_set3 * FRAME_SIZE;
L10:;
                pengboss_set3 += EFFECT_FRAMES;
L9:;
                object_set_frame(obj + 0xBF, pengboss_set3);
            }
L8:;
            if (I16(obj + 0xD4) <= 32)
                meter_draw(0x12C, 56, I16(obj + 0xD4), 32, BOSS_BAR_FRAME);
            if (!(U8(obj + 0xD9) & 0x40))
                e_object_flash(obj + 0xBF);
            if (U8(obj + 0xD8) & 0x40)
                { FREE(FRAME); return; }
            object_hurt_player(obj + 0xBF);
            { FREE(FRAME); return; }
        }
        if (!(U8(obj + 0xDA) & 0x10)) {
            I32(obj + 0xCE) = 0;
            U8(obj + 0xDA) |= 0x10;
            U8(obj + 0x1B) &= ~8;
            if (U8(obj + 0xD9) & 1) {
                U8(obj + 0xD9) &= ~1;
                if (I32(STAGE) >= 9)
                    n16 = 0x245;
                else
                    n16 = 0x29F;
                ASM(0x0350E5 /* block_picture_copy */, 0, n16, 1);
            }
            uint32_t part_n6 = U32(at);
            if (U8(part_n6 + OBJ_FLAGS) & 0x80)
                U16(part_n6 + OBJ_HITS) = 0;
            uint32_t part_n7 = U32(at + 0x4);
            if (U8(part_n7 + OBJ_FLAGS) & 0x80)
                U16(part_n7 + OBJ_HITS) = 0;
            I32(PLAYER) = 18;
            I32(PLAYER + OBJ_ANIM_STEP) = 0;
            U16(X_POSED) = 0;
            int32_t type = I32(obj);
            I32(PALETTE_TYPE) = type;
            palette_set_band(-1, U16(TYPE_BANDS + 2 + type * 4));
            palette_set_band(-1, U16(TYPE_BANDS + 2 + I32(PALETTE_TYPE) * 4) + 1);
            e_music_set_volume(0, 0x3E8);
            { FREE(FRAME); return; }
        }
        if (I32(obj + 0xCE) < 96) {
            int32_t random = ASM0(0x072981 /* rand */) & 0x7F;
            I32(SPAWNER + OBJ_X) = I32(obj + 0xE4) + random - 64;
            int32_t random2 = ASM0(0x072981 /* rand */) & 0x3F;
            I32(SPAWNER + OBJ_Y) = I32(obj + 0xF0) + random2 - 32;
            object_spawn(SPAWNER, 0);
            if (I32(obj + 0xCE) >= 32) {
                if (I32(obj + 0xCE) == 48) {
                    U8(obj + 0xDA) &= ~8;
                    I32(obj + 0xCE)++;
                    { FREE(FRAME); return; }
                }
                if (I32(obj + 0xCE) < 64) {
                    I32(obj + 0xCE)++;
                    { FREE(FRAME); return; }
                }
                n17 = I32(obj + 0xCE) - 64;
            } else
                n17 = 31 - I32(obj + 0xCE);
            I32(LIGHT_NEXT) = (n17 >> 1) + 16;
            I32(obj + 0xCE)++;
            { FREE(FRAME); return; }
        }
        I32(LIGHT_NEXT) = 15;
        int32_t i = 0;
        uint32_t part_n8 = obj;
        while (i < I32(TYPE_SLOTS + I32(obj) * 4)) {
            U16(part_n8 + OBJ_FLAGS) = 0;
            U16(part_n8 + OBJ_STATE) = 0;
            i++;
            part_n8 += OBJ_SIZE;
        }
        if (I32(STAGE) > 8) {
            I32(I32(STAGE_SCROLL) + 0x1C) = I32(ROOM_RIGHT);
            U16(CAMERA_FREE) = 1;
            U16(CAMERA_FREE_Y) = 1;
            U8(obj + 0x317) |= 0x10;
            I32(SPRITES_LOADED) = ASM0(I32(STAGE_LOAD_BOSS + I32(STAGE) * 4));
            I32(PLAYER) = 3;
            I32(PLAYER + OBJ_ANIM_STEP) = 0;
            e_music_play(0, 0);
            { FREE(FRAME); return; }
        }
        U8(STAGES_DONE) |= 4;
        I32(PLAYER) = 14;
    } else {
        int32_t player_x = I32(PLAYER + OBJ_X);
        if (player_x < I32(obj + 0x6D) || player_x > I32(obj + 0x69))
            { FREE(FRAME); return; }
        int32_t player_y = I32(PLAYER + OBJ_Y);
        if (player_y < I32(obj + 0x75) || player_y > I32(obj + 0x71) || U16(CAMERA_SLIDING))
            { FREE(FRAME); return; }
        if (!(U8(STAGES_DONE) & 4) || I32(STAGE) > 8) {
            int32_t type2 = I32(obj);
            I32(PALETTE_TYPE) = type2;
            palette_set_band(U16(TYPE_BANDS + type2 * 4), U16(TYPE_BANDS + 2 + type2 * 4));
            int32_t palette_type = I32(PALETTE_TYPE);
            palette_set_band(U16(TYPE_BANDS + palette_type * 4) + 1, U16(TYPE_BANDS + 2 + palette_type * 4) + 1);
            object_reset(obj + 0xBF, obj, 70, EFFECT_FRAMES + (I32(PENGBOSS_SET) + 9) * FRAME_SIZE, 33);
            object_reset(obj, obj, 70, EFFECT_FRAMES + (I32(PENGBOSS_SET) + 29) * FRAME_SIZE, 0);
            I32(obj + 0x25) = I32(obj + 0x6D) + 0x90;
            I32(obj + 0x31) = I32(obj + 0x75) + 8;
            U8(obj + 0x7F) = 0;
            object_set_frame(obj, EFFECT_FRAMES + (I32(PENGBOSS_SET) + 29) * FRAME_SIZE);
            U8(obj + 0x1B) |= 8;
            U8(obj + 0xDA) |= 0x8A;
            U16(obj + 0xD8) = 0;
            U8(obj + 0xD9) |= 0x80;
            U16(obj + 0xD2) = 9;
            U16(obj + 0xD6) = 6;
            U16(CAMERA_FREE) = 0;
            U16(CAMERA_FREE_Y) = 0;
            { FREE(FRAME); return; }
        }
        if (I32(PLAYER) != 3)
            { FREE(FRAME); return; }
        U16(obj + 0x1B) = 0;
        I32(PLAYER) = 9;
    }
    I32(PLAYER + OBJ_ANIM_STEP) = 0;
    FREE(FRAME);
}
#undef FRAME

/* Chill Penguin's statue of ice */
void enemy_47_ice_statue(uint32_t obj)
{
    I32(PROBE_DY) = -4;
    I32(PROBE_H) = 4;
    int32_t pengboss_set = I32(PENGBOSS_SET);
    if (U8(obj + OBJ_FLAGS) & 0x80) {
        if (I16(obj + OBJ_HITS) <= 0) {
            U16(obj + OBJ_FLAGS) = 0;
            U16(obj + OBJ_STATE) = 0;
            I32(SPAWNER + OBJ_X) = I32(obj + OBJ_X);
            I32(SPAWNER + OBJ_Y) = I32(obj + OBJ_Y);
            U8(SPAWNER + OBJ_FACING) = 0;
            I32(SPAWNER + OBJ_FRAME) = EFFECT_FRAMES + (I32(PENGBOSS_SET) + 28) * FRAME_SIZE;
            I32(SPAWNER + OBJ_AIM_X) = -4;
            I32(SPAWNER + OBJ_AIM_Y) = -4;
            object_spawn(SPAWNER, 1);
            I32(SPAWNER + OBJ_AIM_X) = 4;
            I32(SPAWNER + OBJ_AIM_Y) = -4;
            object_spawn(SPAWNER, 1);
            I32(SPAWNER + OBJ_AIM_X) = -4;
            I32(SPAWNER + OBJ_AIM_Y) = 0;
            object_spawn(SPAWNER, 1);
            I32(SPAWNER + OBJ_AIM_X) = 4;
            I32(SPAWNER + OBJ_AIM_Y) = 0;
            object_spawn(SPAWNER, 1);
        } else {
            if (U8(obj + OBJ_STATE) & 2) {
                int32_t steps = U16(obj + OBJ_STEPS);
                U16(obj + OBJ_STEPS) = steps + 1;
                object_set_frame(obj, EFFECT_FRAMES + (pengboss_set + ((int16_t)steps >> 4) + 19) * FRAME_SIZE);
                if (I16(obj + OBJ_STEPS) > 63) {
                    U8(obj + OBJ_STATE) &= ~6;
                    U8(obj + OBJ_STATE) |= 4;
                }
            } else if (U8(obj + OBJ_STATE) & 4) {
                U16(LAND_HIT) = ASM(0x035F87 /* layer_render */, obj, 1, 3);
                I32(obj + OBJ_X) += I32(PUSH_X);
                I32(obj + OBJ_Y) += I32(PUSH_Y);
                object_set_frame(obj, U32(obj + OBJ_FRAME));
                if (U8(LAND_HIT) & 4) {
                    U8(obj + OBJ_STATE) &= ~0xC;
                    U8(obj + OBJ_STATE) |= 8;
                    I32(obj + OBJ_SPEED_Y) = -4;
                }
            } else if (U8(obj + OBJ_STATE) & 8) {
                U16(LAND_HIT) = ASM(0x035F87 /* layer_render */, obj, 1, 3);
                I32(obj + OBJ_X) += I32(PUSH_X);
                I32(obj + OBJ_Y) += I32(PUSH_Y);
                object_set_frame(obj, U32(obj + OBJ_FRAME));
                if (U8(LAND_HIT) & 4) {
                    U8(obj + OBJ_STATE) &= ~8;
                    U8(obj + OBJ_FLAGS) |= 2;
                }
            } else {
                U16(LAND_HIT) = ASM(0x035F87 /* layer_render */, obj, 1, 1);
                I32(obj + OBJ_X) += I32(PUSH_X);
                I32(obj + OBJ_Y) += I32(PUSH_Y);
                object_set_frame(obj, U32(obj + OBJ_FRAME));
                if (U8(obj + OBJ_FLAGS) & 0x20)
                    U8(obj + OBJ_FLAGS) &= ~0x20;
                if (U8(LAND_HIT) & 0x18)
                    U16(obj + OBJ_HITS) = 0;
            }
            object_hurt_player(obj);
        }
    } else {
        object_reset(obj, obj, 71, EFFECT_FRAMES + (pengboss_set + 19) * FRAME_SIZE, 8);
        U8(obj + OBJ_FLAGS) |= 0x8A;
        U16(obj + OBJ_STATE) = 0;
        U8(obj + OBJ_STATE) |= 2;
        U16(obj + OBJ_WEAPON) = 3;
        U16(obj + OBJ_DAMAGE) = 4;
        I32(obj + OBJ_SPEED_X) = 0;
        I32(obj + OBJ_SPEED_Y) = 0;
    }
}

/* a woodcutter that knocks logs at X */
void enemy_28_axe_max(uint32_t obj)
{
    uint32_t part1 = obj + OBJ_SIZE;
    uint32_t part2 = obj + 2 * OBJ_SIZE;
    uint32_t part3 = obj + 3 * OBJ_SIZE;
    int32_t n = 0, axeman_set = 0, axeman_set2 = 0;

    if (U8(obj + OBJ_FLAGS) & 0x80) {
        if (I16(obj + OBJ_HITS) <= 0) {
            if (U8(obj + OBJ_FLAGS) & 0x80) {
                object_spawn(obj, 0);
                I32(obj + OBJ_X) = I32(obj + OBJ_BOXES + 0x10);
                I32(obj + OBJ_Y) = I32(obj + OBJ_BOXES + 0x14);
                drop_random_item(obj);
                U8(obj + OBJ_FLAGS) &= ~0x8A;
                n = 1;
            } else
                n = 1;
        } else {
            if (U8(obj + OBJ_STATE) & 1) {
                if (U8(obj + OBJ_STATE) & 4) {
                    object_set_frame(obj, EFFECT_FRAMES + (I32(AXEMAN_SET) + I32(AXE_MAX_LAUGH + ((I16(obj + OBJ_TIMER) >> 1) & 3) * 4)) * FRAME_SIZE);
                    U16(obj + OBJ_TIMER)++;
                    if (I16(obj + OBJ_TIMER) > 31)
                        U8(obj + OBJ_STATE) &= ~4;
                } else
                    object_set_frame(obj, EFFECT_FRAMES + I32(AXEMAN_SET) * FRAME_SIZE);
                if (U8(obj + OBJ_STATE) & 4 || !(U8(part1 + OBJ_FLAGS) & 0x80) || I16(part1 + OBJ_TIMER) < 12 || !(U8(part2 + OBJ_FLAGS) & 0x80) || I16(part2 + OBJ_TIMER) < 12) {
                    n = 1;
                    goto L1;
                }
                U8(obj + OBJ_STATE) &= ~1;
            } else {
                if (!(U8(obj + OBJ_STATE) & 2)) {
                    n = 1;
                    goto L1;
                }
                object_set_frame(obj, EFFECT_FRAMES + (I32(AXEMAN_SET) + I32(AXE_MAX_SWING + (I16(obj + OBJ_STEPS) >> 1) * 4) + 3) * FRAME_SIZE);
                U16(obj + OBJ_STEPS)++;
                if (I16(obj + OBJ_STEPS) < 32) {
                    if (U16(obj + OBJ_STEPS) == 12) {
                        if (U8(part2 + OBJ_FLAGS) & 0x80 && !(U8(part2 + OBJ_STATE + 1) & 0x20))
                            U8(part2 + OBJ_STATE + 1) |= 0x20;
                        else if (U8(part1 + OBJ_FLAGS) & 0x80 && !(U8(part1 + OBJ_STATE + 1) & 0x20))
                            U8(part1 + OBJ_STATE + 1) |= 0x20;
                    }
                    n = 0;
                    goto L1;
                }
                object_set_frame(obj, EFFECT_FRAMES + I32(AXEMAN_SET) * FRAME_SIZE);
                U8(obj + OBJ_STATE) &= ~2;
                U16(obj + OBJ_STEPS) = 0;
            }
            I32(obj + OBJ_ANIM_STEP)++;
            n = 1;
L1:;
            object_hurt_player(obj);
        }
    } else {
        if ((uint16_t)spawn_in_view(obj) != 0) {
            int32_t type = I32(obj + OBJ_TYPE);
            I32(PALETTE_TYPE) = type;
            palette_set_band(U16(TYPE_BANDS + type * 4), U16(TYPE_BANDS + 2 + type * 4));
            U8(obj + OBJ_FACING) = 0;
            object_reset(part3, obj, 40, EFFECT_FRAMES + (I32(AXEMAN_SET) + 11) * FRAME_SIZE, 0);
            U16(part3 + OBJ_STATE) = 0;
            U8(part3 + OBJ_FLAGS) |= 0x89;
            object_save_box(part3);
            U16(obj + OBJ_STATE) = 0;
            U8(obj + OBJ_FLAGS) |= 0x8A;
            U16(obj + OBJ_WEAPON) = 3;
            U16(obj + OBJ_HITS) = 8;
            U16(obj + OBJ_DAMAGE) = 3;
            U16(obj + OBJ_TIMER) = 0;
            U16(obj + OBJ_STEPS) = 0;
            I32(obj + OBJ_X) = I32(part3 + OBJ_BOXES + 0x10);
            I32(obj + OBJ_Y) = I32(part3 + OBJ_BOXES + 0x14);
            object_set_frame(obj, EFFECT_FRAMES + I32(AXEMAN_SET) * FRAME_SIZE);
            I32(obj + OBJ_ANIM_STEP) = 0;
        }
        if (U8(obj + OBJ_STATE) & 2) {
            U8(obj + OBJ_STATE) &= ~2;
            anim_goto(AXE_MAX_SCRIPT, obj, 0x8000);
            n = 1;
        } else
            n = 1;
    }
    if ((uint16_t)object_despawn_off(part2, 0) == 0) {
        if (!(U8(part2 + OBJ_FLAGS) & 0x80)) {
            if (!(U8(part3 + OBJ_FLAGS) & 0x80) || !(U8(obj + OBJ_STATE) & 1))
                goto L2;
            object_reset(part2, obj, 40, EFFECT_FRAMES + (I32(AXEMAN_SET) + 12) * FRAME_SIZE, 3);
            U16(part2 + OBJ_STATE) = 0;
            U8(part2 + OBJ_FLAGS) |= 0x8B;
            object_save_box(part2);
            U16(part2 + OBJ_WEAPON) = 3;
            U16(part2 + OBJ_DAMAGE) = 2;
            U16(part2 + OBJ_TIMER) = 0;
            I32(part2 + OBJ_SPEED_X) = 0;
            I32(part2 + OBJ_SPEED_Y) = 0;
            U16(part2 + OBJ_STEPS) = 16;
            if ((uint16_t)object_despawn_off(part2, 0) != 0)
                goto L2;
            e_sound_play(77);
            goto L2;
        }
        if (I16(part2 + OBJ_HITS) > 0) {
            if (U8(part2 + OBJ_STATE + 1) & 0x20) {
                I32(part2 + OBJ_SPEED_Y) = 0;
                I32(part2 + OBJ_SPEED_X) = -6;
                object_save_box(part2);
                I32(part2 + OBJ_X) += I32(part2 + OBJ_SPEED_X);
                axeman_set = I32(AXEMAN_SET) + 13;
            } else {
                I32(part2 + OBJ_SPEED_X) = 0;
                int32_t timer = U16(part2 + OBJ_TIMER);
                int32_t steps = U16(part2 + OBJ_STEPS);
                if ((int16_t)timer >= (int16_t)steps) {
                    if ((int16_t)timer <= (int16_t)steps)
                        I32(part2 + OBJ_SPEED_Y) = 0;
                    else {
                        U16(part2 + OBJ_TIMER) -= 2;
                        I32(part2 + OBJ_SPEED_Y) = 2;
                    }
                } else {
                    U16(part2 + OBJ_TIMER)++;
                    I32(part2 + OBJ_SPEED_Y) = -1;
                }
                I32(part2 + OBJ_Y) += I32(part2 + OBJ_SPEED_Y);
                object_save_box(part2);
                axeman_set = I32(AXEMAN_SET) + 12;
            }
            object_set_frame(part2, EFFECT_FRAMES + axeman_set * FRAME_SIZE);
            if (!(U8(part2 + OBJ_FLAGS2) & 8) && U8(part2 + OBJ_STATE + 1) & 0x20 && (uint16_t)object_hurt_player(part2) != 0) {
                object_spawn(part2, 0);
                U16(part2 + OBJ_FLAGS) = 0;
                U16(part2 + OBJ_STATE) = 0;
                if (!(U8(obj + OBJ_STATE) & 4)) {
                    U8(obj + OBJ_STATE) |= 4;
                    U16(obj + OBJ_TIMER) = 0;
                }
            }
            if (!(U8(part2 + OBJ_FLAGS2) & 8))
                goto L2;
            I32(PLAYER + OBJ_SPEED_Y) = I32(part2 + OBJ_SPEED_Y);
            goto L2;
        }
        object_spawn(part2, 0);
    }
    U16(part2 + OBJ_FLAGS) = 0;
    U16(part2 + OBJ_STATE) = 0;
L2:;
    if ((uint16_t)object_despawn_off(part1, 0) == 0) {
        if (!(U8(part1 + OBJ_FLAGS) & 0x80)) {
            if (!(U8(part3 + OBJ_FLAGS) & 0x80) || !(U8(obj + OBJ_STATE) & 1) || !(U8(part2 + OBJ_FLAGS) & 0x80) || I16(part2 + OBJ_TIMER) <= 12)
                goto L3;
            object_reset(part1, obj, 40, EFFECT_FRAMES + (I32(AXEMAN_SET) + 12) * FRAME_SIZE, 2);
            U16(part1 + OBJ_STATE) = 0;
            U8(part1 + OBJ_FLAGS) |= 0x8B;
            object_save_box(part1);
            U16(part1 + OBJ_WEAPON) = 3;
            U16(part1 + OBJ_DAMAGE) = 1;
            U16(part1 + OBJ_TIMER) = 0;
            I32(part1 + OBJ_SPEED_X) = 0;
            I32(part1 + OBJ_SPEED_Y) = 0;
            U16(part1 + OBJ_STEPS) = 32;
            if ((uint16_t)object_despawn_off(part1, 0) != 0)
                goto L3;
            e_sound_play(77);
            goto L3;
        }
        if (I16(part1 + OBJ_HITS) > 0) {
            if (U8(part1 + OBJ_STATE + 1) & 0x20) {
                I32(part1 + OBJ_SPEED_Y) = 0;
                I32(part1 + OBJ_SPEED_X) = -6;
                object_save_box(part1);
                I32(part1 + OBJ_X) += I32(part1 + OBJ_SPEED_X);
                axeman_set2 = I32(AXEMAN_SET) + 13;
            } else {
                if (U8(part2 + OBJ_FLAGS) & 0x80 && !(U8(part2 + OBJ_STATE + 1) & 0x20) && I16(part2 + OBJ_TIMER) >= 16)
                    U16(part1 + OBJ_STEPS) = 32;
                else
                    U16(part1 + OBJ_STEPS) = 16;
                I32(part1 + OBJ_SPEED_X) = 0;
                int32_t timer2 = U16(part1 + OBJ_TIMER);
                int32_t steps2 = U16(part1 + OBJ_STEPS);
                if ((int16_t)timer2 >= (int16_t)steps2) {
                    if ((int16_t)timer2 <= (int16_t)steps2)
                        I32(part1 + OBJ_SPEED_Y) = 0;
                    else {
                        U16(part1 + OBJ_TIMER) -= 2;
                        I32(part1 + OBJ_SPEED_Y) = 2;
                    }
                } else {
                    U16(part1 + OBJ_TIMER)++;
                    I32(part1 + OBJ_SPEED_Y) = -1;
                }
                I32(part1 + OBJ_Y) += I32(part1 + OBJ_SPEED_Y);
                object_save_box(part1);
                axeman_set2 = I32(AXEMAN_SET) + 12;
            }
            object_set_frame(part1, EFFECT_FRAMES + axeman_set2 * FRAME_SIZE);
            if (!(U8(part1 + OBJ_FLAGS2) & 8) && U8(part1 + OBJ_STATE + 1) & 0x20 && (uint16_t)object_hurt_player(part1) != 0) {
                object_spawn(part1, 0);
                U16(part1 + OBJ_FLAGS) = 0;
                U16(part1 + OBJ_STATE) = 0;
                if (!(U8(obj + OBJ_STATE) & 4)) {
                    U8(obj + OBJ_STATE) |= 4;
                    U16(obj + OBJ_TIMER) = 0;
                }
            }
            if (!(U8(part1 + OBJ_FLAGS2) & 8))
                goto L3;
            I32(PLAYER + OBJ_SPEED_Y) = I32(part1 + OBJ_SPEED_Y);
            goto L3;
        }
        object_spawn(part1, 0);
    }
    U16(part1 + OBJ_FLAGS) = 0;
    U16(part1 + OBJ_STATE) = 0;
L3:;
    if (U8(part3 + OBJ_FLAGS) & 0x80 && (uint16_t)n != 0) {
        e_anim_run(AXE_MAX_SCRIPT, obj);
        int32_t anim_cmd = U16(ANIM_CMD);
        switch ((uint16_t)anim_cmd) {
        case 0:
            break;
        case 1:
            U8(obj + OBJ_STATE) |= 1;
            U16(obj + OBJ_STEPS) = 0;
            break;
        case 2:
            U8(obj + OBJ_STATE) |= 2;
            break;
        }
    }
}

/* a big tortoise that throws grenades */
void enemy_20_mega_tortoise(uint32_t obj)
{
    uint32_t part1 = obj + OBJ_SIZE;
    uint32_t part2 = obj + 2 * OBJ_SIZE;
    uint32_t part3 = obj + 3 * OBJ_SIZE;
    uint32_t part4 = obj + 4 * OBJ_SIZE;
    uint32_t part5 = obj + 5 * OBJ_SIZE;
    uint32_t part6 = obj + 6 * OBJ_SIZE;
    int32_t n = 0, n2 = 0, hurt = 0;

    if ((uint16_t)object_despawn_off(part4, obj) != 0)
        U8(obj + OBJ_FLAGS) |= 0x40;
    else if (U8(part4 + OBJ_FLAGS) & 0x80) {
        if (I16(part4 + OBJ_HITS) <= 0) {
            object_spawn(part4, 0);
            drop_random_item(part4);
            int32_t i = 0;
            uint32_t part_ = obj;
            while (i < I32(TYPE_SLOTS + I32(obj + OBJ_TYPE) * 4)) {
                U16(part_ + OBJ_FLAGS) = 0;
                U16(part_ + OBJ_STATE) = 0;
                i++;
                part_ += OBJ_SIZE;
            }
        } else {
            int32_t megatrtl_set = I32(MEGATRTL_SET);
            if (U8(part4 + OBJ_STATE) & 1) {
                int32_t steps = U16(part3 + OBJ_STEPS);
                U16(part3 + OBJ_STEPS) = steps + 1;
                object_set_frame(part3, EFFECT_FRAMES + (megatrtl_set + ((int16_t)steps >> 1) + 6) * FRAME_SIZE);
                if (I16(part3 + OBJ_STEPS) <= 3) {
                    n = 2;
                    goto L1;
                }
                U8(part4 + OBJ_STATE) &= ~1;
            } else {
                if (!(U8(part4 + OBJ_STATE) & 2)) {
                    e_anim_run(MEGA_TORTOISE_SCRIPT, obj);
                    int32_t anim_cmd = U16(ANIM_CMD);
                    switch ((uint16_t)anim_cmd) {
                    case 0:
                        n = 0;
                        goto L1;
                    case 1:
                        I32(SPAWNER + OBJ_X) = I32(part3 + OBJ_BOXES + 0x10);
                        I32(SPAWNER + OBJ_Y) = I32(part3 + OBJ_BOXES + 0x14);
                        U8(SPAWNER + OBJ_FACING) = 0;
                        object_spawn(SPAWNER, 20);
                        object_spawn(SPAWNER, 21);
                        U16(part4 + OBJ_STEPS) = 0;
                        U8(part4 + OBJ_STATE) |= 1;
                        U16(part3 + OBJ_STEPS) = 0;
                        n2 = part1;
                        break;
                    case 2:
                        I32(SPAWNER + OBJ_X) = I32(part1 + OBJ_BOXES + 0x10);
                        I32(SPAWNER + OBJ_Y) = I32(part1 + OBJ_BOXES + 0x14);
                        U8(SPAWNER + OBJ_FACING) = 0;
                        object_spawn(SPAWNER, 20);
                        object_spawn(SPAWNER, 21);
                        U16(part4 + OBJ_STEPS) = 0;
                        U8(part4 + OBJ_STATE) |= 2;
                        U16(part1 + OBJ_STEPS) = 0;
                        n2 = part3;
                        break;
                    case 3:
                        U16(part4 + OBJ_STEPS)++;
                        n = 0;
                        goto L1;
                    default:
                        n = 0;
                        goto L1;
                    }
                    object_set_frame(n2, EFFECT_FRAMES + (I32(MEGATRTL_SET) + 5) * FRAME_SIZE);
                    U8(part6 + OBJ_FLAGS) |= 8;
                    n = 0;
                    goto L1;
                }
                int32_t steps2 = U16(part1 + OBJ_STEPS);
                U16(part1 + OBJ_STEPS) = steps2 + 1;
                object_set_frame(part1, EFFECT_FRAMES + (megatrtl_set + ((int16_t)steps2 >> 1) + 6) * FRAME_SIZE);
                if (I16(part1 + OBJ_STEPS) <= 3) {
                    n = 2;
                    goto L1;
                }
                U8(part4 + OBJ_STATE) &= ~2;
            }
            U8(part6 + OBJ_FLAGS) &= ~8;
            n = 2;
L1:;
            I32(part4 + OBJ_Y) = I32(part5 + OBJ_Y) + (I16(part4 + OBJ_STEPS) >> 2);
            object_set_frame(part4, EFFECT_FRAMES + I32(MEGATRTL_SET) * FRAME_SIZE);
            object_spawn_at(part6, part4, 0, 0, EFFECT_FRAMES + (I32(MEGATRTL_SET) + 1) * FRAME_SIZE);
            object_spawn_at(part2, part4, 0, n, EFFECT_FRAMES + (I32(MEGATRTL_SET) + 4) * FRAME_SIZE);
            I32(part3 + OBJ_X) = I32(part2 + OBJ_BOXES + 0x10);
            I32(part3 + OBJ_Y) = I32(part2 + OBJ_BOXES + 0x14);
            object_set_frame(part3, U32(part3 + OBJ_FRAME));
            I32(part1 + OBJ_X) = I32(part2 + OBJ_BOXES + 0x18);
            I32(part1 + OBJ_Y) = I32(part2 + OBJ_BOXES + 0x1C);
            object_set_frame(part1, U32(part1 + OBJ_FRAME));
            if (I16(part4 + OBJ_STEPS) <= 11)
                object_hurt_player(part4);
            else {
                U16(part4 + OBJ_STEPS) = 0;
                object_hurt_player(part4);
            }
        }
    } else if ((uint16_t)spawn_in_view(obj) != 0) {
        int32_t type = I32(obj + OBJ_TYPE);
        I32(PALETTE_TYPE) = type;
        palette_set_band(U16(TYPE_BANDS + type * 4), U16(TYPE_BANDS + 2 + type * 4));
        object_reset(obj, obj, 32, EFFECT_FRAMES + (I32(MEGATRTL_SET) + 3) * FRAME_SIZE, 0);
        object_reset(part1, obj, 32, EFFECT_FRAMES + (I32(MEGATRTL_SET) + 5) * FRAME_SIZE, 0);
        object_reset(part2, obj, 32, EFFECT_FRAMES + (I32(MEGATRTL_SET) + 4) * FRAME_SIZE, 0);
        object_reset(part3, obj, 32, EFFECT_FRAMES + (I32(MEGATRTL_SET) + 5) * FRAME_SIZE, 0);
        object_reset(part4, obj, 32, EFFECT_FRAMES + I32(MEGATRTL_SET) * FRAME_SIZE, 16);
        object_reset(part5, obj, 32, EFFECT_FRAMES + (I32(MEGATRTL_SET) + 2) * FRAME_SIZE, 0);
        object_reset(part6, obj, 32, EFFECT_FRAMES + (I32(MEGATRTL_SET) + 1) * FRAME_SIZE, 0);
        I32(part3 + OBJ_X) = I32(part2 + OBJ_BOXES + 0x10);
        I32(part3 + OBJ_Y) = I32(part2 + OBJ_BOXES + 0x14);
        object_set_frame(part3, EFFECT_FRAMES + (I32(MEGATRTL_SET) + 5) * FRAME_SIZE);
        I32(part1 + OBJ_X) = I32(part2 + OBJ_BOXES + 0x18);
        I32(part1 + OBJ_Y) = I32(part2 + OBJ_BOXES + 0x1C);
        object_set_frame(part1, EFFECT_FRAMES + (I32(MEGATRTL_SET) + 5) * FRAME_SIZE);
        U8(obj + OBJ_FLAGS) |= 8;
        U8(part1 + OBJ_FLAGS) |= 8;
        U8(part2 + OBJ_FLAGS) |= 8;
        U8(part3 + OBJ_FLAGS) |= 8;
        U8(part4 + OBJ_FLAGS) |= 0x8A;
        U8(part5 + OBJ_FLAGS) |= 8;
        U16(part4 + OBJ_WEAPON) = 3;
        U16(part4 + OBJ_DAMAGE) = 4;
    }
}

/* throws snow at X */
void enemy_2C_snow_shooter(uint32_t obj)
{
    uint32_t part1 = obj + OBJ_SIZE;
    uint32_t part2 = obj + 2 * OBJ_SIZE;

    if ((uint16_t)object_despawn_off(obj, obj) != 0)
        U8(obj + OBJ_FLAGS) |= 0x40;
    else if (U8(obj + OBJ_FLAGS) & 0x80) {
        if (I16(obj + OBJ_HITS) <= 0) {
            object_spawn(obj, 0);
            drop_random_item(obj);
            U8(obj + OBJ_FLAGS) &= ~0x8A;
            U8(part1 + OBJ_FLAGS) &= ~0x88;
            U8(part2 + OBJ_FLAGS) &= ~0x88;
        } else {
            if (U8(obj + OBJ_STATE) & 1) {
                if (I32(obj + OBJ_X) > I32(PLAYER + OBJ_X))
                    U8(obj + OBJ_FACING) = 0x80;
                else
                    U8(obj + OBJ_FACING) = 0;
                int32_t facing = U8(obj + OBJ_FACING);
                U8(part1 + OBJ_FACING) = facing;
                U8(part2 + OBJ_FACING) = facing;
                int32_t n = I32(obj + OBJ_X) - I32(PLAYER + OBJ_X);
                if (n < 0)
                    n = -n;
                int32_t n2 = I32(obj + OBJ_Y) - I32(PLAYER + OBJ_Y);
                if (n2 < 0)
                    n2 = -n2;
                if (n < n2)
                    anim_goto(SNOW_SHOOTER_SCRIPT, obj, 0x8000);
                U8(obj + OBJ_STATE) &= ~1;
            }
            if (U8(obj + OBJ_STATE) & 2) {
                object_set_frame(part2, EFFECT_FRAMES + ((I16(obj + OBJ_TIMER) >> 2) + I32(SNOWSHOT_SET) + 4) * FRAME_SIZE);
                int32_t snowshot_set = I32(SNOWSHOT_SET);
                if (I16(obj + OBJ_TIMER) >= 6) {
                    if (I16(obj + OBJ_TIMER) >= 12) {
                        if (U16(obj + OBJ_TIMER) != 24 || ((I32(PLAYER + OBJ_X) >= I32(obj + OBJ_X) || !(U8(obj + OBJ_FACING) & 0x80)) && (I32(PLAYER + OBJ_X) < I32(obj + OBJ_X) || U8(obj + OBJ_FACING) & 0x80)))
                            goto L1;
                        object_spawn(part2, 27);
                    } else {
                        I32(part1 + OBJ_Y)--;
                        I32(part2 + OBJ_Y)--;
                        object_set_frame(part1, EFFECT_FRAMES + (snowshot_set + ((11 - I16(obj + OBJ_TIMER)) >> 1) + 1) * FRAME_SIZE);
                    }
                } else {
                    I32(part1 + OBJ_Y)++;
                    I32(part2 + OBJ_Y)++;
                    object_set_frame(part1, EFFECT_FRAMES + (snowshot_set + (I16(obj + OBJ_TIMER) >> 1) + 1) * FRAME_SIZE);
                    if (U16(obj + OBJ_TIMER) != 2)
                        goto L1;
                    object_spawn(part1, 28);
                }
L1:;
                U16(obj + OBJ_TIMER)++;
                if (I16(obj + OBJ_TIMER) >= 32) {
                    object_set_frame(part2, EFFECT_FRAMES + (I32(SNOWSHOT_SET) + 4) * FRAME_SIZE);
                    U8(obj + OBJ_STATE) &= ~2;
                    U16(obj + OBJ_TIMER) = 0;
                    I32(obj + OBJ_ANIM_STEP)++;
                }
            } else {
                e_anim_run(SNOW_SHOOTER_SCRIPT, obj);
                int32_t anim_cmd = U16(ANIM_CMD);
                switch ((uint16_t)anim_cmd) {
                case 0:
                    break;
                case 1:
                    U8(obj + OBJ_STATE) |= 1;
                    break;
                case 2:
                    U8(obj + OBJ_STATE) |= 2;
                    U16(obj + OBJ_TIMER) = 0;
                    break;
                }
            }
            object_hurt_player(obj);
        }
    } else if ((uint16_t)spawn_in_view(obj) != 0) {
        int32_t type = I32(obj + OBJ_TYPE);
        I32(PALETTE_TYPE) = type;
        palette_set_band(U16(TYPE_BANDS + type * 4), U16(TYPE_BANDS + 2 + type * 4));
        object_reset(obj, obj, 44, EFFECT_FRAMES + I32(SNOWSHOT_SET) * FRAME_SIZE, 8);
        U16(obj + OBJ_STATE) = 0;
        U8(obj + OBJ_FLAGS) |= 0x8A;
        U16(obj + OBJ_WEAPON) = 1;
        U16(obj + OBJ_DAMAGE) = 3;
        object_reset(part1, obj, 44, EFFECT_FRAMES + (I32(SNOWSHOT_SET) + 1) * FRAME_SIZE, 0);
        U16(part1 + OBJ_STATE) = 0;
        U8(part1 + OBJ_FLAGS) |= 0x88;
        object_reset(part2, obj, 44, EFFECT_FRAMES + (I32(SNOWSHOT_SET) + 4) * FRAME_SIZE, 0);
        U16(part2 + OBJ_STATE) = 0;
        U8(part2 + OBJ_FLAGS) |= 0x88;
        I32(obj + OBJ_ANIM_STEP) = 0;
    }
}

/* a car without its driver: X can stand on it; falls apart after 900 frames or three hits */
void enemy_03_car_wreck(uint32_t obj)
{
    uint32_t part1 = obj + OBJ_SIZE;
    uint32_t part2 = obj + 2 * OBJ_SIZE;
    uint32_t part3 = obj + 3 * OBJ_SIZE;
    uint32_t part4 = obj + 4 * OBJ_SIZE;
    uint32_t part5 = obj + 5 * OBJ_SIZE;
    uint32_t part6 = obj + 6 * OBJ_SIZE;
    uint32_t part8 = obj + 8 * OBJ_SIZE;
    int32_t n = 0;

    I32(PROBE_W) = 6;
    I32(PROBE_DX) = -16;
    I32(PROBE_H) = 3;
    I32(PROBE_DY) = -3;
    I32(PUSH_X) = 0;
    I32(PUSH_Y) = 0;
    if (U8(obj + OBJ_STATE) & 4) {
        if ((uint16_t)object_despawn_off(part4, obj) != 0) {
            e_object_clear(part4);
            e_object_clear(obj);
            e_object_clear(part1);
            e_object_clear(part2);
            e_object_clear(part3);
            e_object_clear(part5);
            e_object_clear(part6);
            e_object_clear(part8);
            U8(obj + OBJ_STATE + 1) |= 0x80;
            return;
        }
    } else if ((uint16_t)object_despawn_off(part4, obj) != 0) {
        U8(obj + OBJ_FLAGS) |= 0x40;
        I32(obj + OBJ_TYPE) = 1;
        return;
    }
    if (U8(part4 + OBJ_FLAGS) & 0x80) {
        if (I16(part4 + OBJ_HITS) > 0 && I32(part4 + 0xF) > 0) {
            object_save_box(part4);
            ASM(0x035F87 /* layer_render */, part4, 1, 3);
            I32(part4 + OBJ_X) += I32(PUSH_X);
            I32(part4 + OBJ_Y) += I32(PUSH_Y);
            object_set_frame(part4, U32(part4 + OBJ_FRAME));
            if (U8(part4 + OBJ_STATE) & 8) {
                if (I16(part4 + OBJ_STEPS) >= 0 && I16(part4 + OBJ_STEPS) <= 2) {
                    object_set_frame(part4, EFFECT_FRAMES + (I32(PIECE_SET) + 5) * FRAME_SIZE);
                    n = 2;
                } else {
                    if (I16(part4 + OBJ_STEPS) < 3 || I16(part4 + OBJ_STEPS) > 5) {
                        if (I16(part4 + OBJ_STEPS) <= 6) {
                            I32(part4 + 0xF) = 0x384;
                            U16(part4 + OBJ_STEPS)++;
                        }
                        object_set_frame(part4, EFFECT_FRAMES + (I32(PIECE_SET) + 5) * FRAME_SIZE);
                        n = 2;
                        goto L1;
                    }
                    object_set_frame(part4, EFFECT_FRAMES + (I32(PIECE_SET) + 6) * FRAME_SIZE);
                    n = 4;
                }
                U16(part4 + OBJ_STEPS)++;
            } else {
                object_set_frame(part4, EFFECT_FRAMES + (I32(PIECE_SET) + 4) * FRAME_SIZE);
                n = 0;
            }
L1:;
            I32(part1 + OBJ_X) = I32(part4 + OBJ_X);
            int32_t timer = U16(part4 + OBJ_TIMER);
            U16(part4 + OBJ_TIMER) = timer + 1;
            I32(part1 + OBJ_Y) = I32(part4 + OBJ_Y) - ((int16_t)timer >> 1) + n;
            if (I16(part4 + OBJ_TIMER) > 6)
                U16(part4 + OBJ_TIMER) = 0;
            object_set_frame(part1, EFFECT_FRAMES + (I32(PIECE_SET) + (int16_t)(uint8_t)(U16(part4 + OBJ_TIMER) & 1) + 7) * FRAME_SIZE);
            I32(part4 + 0xF)--;
        } else {
            object_spawn(part4, 0);
            drop_random_item(part4);
            I32(part1 + OBJ_AIM_X) = (int32_t)ASM0(0x072981 /* rand */) % 21 - 10;
            I32(part1 + OBJ_AIM_Y) = -10;
            object_spawn(part1, 3);
            int32_t i = 0;
            do {
                int32_t random = ASM0(0x072981 /* rand */);
                I32(part8 + OBJ_X) = random % 41 + I32(part4 + OBJ_X) - 20;
                I32(part8 + OBJ_Y) = I32(part4 + OBJ_Y);
                I32(part8 + OBJ_AIM_X) = (int32_t)ASM0(0x072981 /* rand */) % 21 - 10;
                I32(part8 + OBJ_AIM_Y) = -10;
                U32(part8 + OBJ_FRAME) = EFFECT_FRAMES + (I32(PIECE_SET) + 31) * FRAME_SIZE;
                object_spawn(part8, 2);
                i++;
            } while (i < 3);
            I32(part8 + OBJ_AIM_X) = 0;
            I32(part8 + OBJ_AIM_Y) = -10;
            object_spawn_at(part8, part4, 0, 0, EFFECT_FRAMES + (I32(PIECE_SET) + 11) * FRAME_SIZE);
            object_spawn(part8, 1);
            I32(obj + OBJ_TYPE) = 1;
            if (U8(obj + OBJ_STATE) & 4)
                U8(obj + OBJ_FLAGS) &= ~0x40;
            U8(part4 + OBJ_FLAGS) &= 0x74;
            U8(part1 + OBJ_FLAGS) &= ~8;
            U8(part8 + OBJ_FLAGS) &= ~8;
        }
    } else {
        U8(part4 + OBJ_FLAGS) |= 0x8B;
        I32(part4 + OBJ_TYPE) = 3;
        U16(part4 + OBJ_HITS) = 3;
        I32(part4 + 0xF) = 0x384;
        I32(part4 + OBJ_SPEED_X) = 0;
        object_set_frame(part4, EFFECT_FRAMES + (I32(PIECE_SET) + 4) * FRAME_SIZE);
        U8(part1 + OBJ_FLAGS) |= 8;
        U8(part1 + OBJ_FACING) = U8(part4 + OBJ_FACING);
        I32(part1 + OBJ_X) = I32(part4 + OBJ_X);
        I32(part1 + OBJ_Y) = I32(part4 + OBJ_Y);
        object_set_frame(part1, EFFECT_FRAMES + (I32(PIECE_SET) + 7) * FRAME_SIZE);
    }
}

/* stays where it is and sends sparks along the ground */
void enemy_1D_ground_spark(uint32_t obj)
{
    if ((uint16_t)object_despawn_off(obj, obj) != 0)
        U8(obj + OBJ_FLAGS) |= 0x40;
    else if (U8(obj + OBJ_FLAGS) & 0x80) {
        e_anim_run(SPARK_SCRIPT, obj);
        if (U16(ANIM_CMD) == 1)
            object_spawn(obj, 18);
        object_hurt_player(obj);
    } else if (!(U8(STAGES_DONE) & 0x20) && (uint16_t)spawn_in_view(obj) != 0) {
        int32_t type = I32(obj + OBJ_TYPE);
        I32(PALETTE_TYPE) = type;
        palette_set_band(U16(TYPE_BANDS + type * 4), U16(TYPE_BANDS + 2 + type * 4));
        U8(obj + OBJ_SPAWN_X) &= 0xF0;
        object_reset(obj, obj, 29, EFFECT_FRAMES + I32(SPARK_SET) * FRAME_SIZE, 0);
        U16(obj + OBJ_FLAGS) |= 0x8088;
        U16(obj + OBJ_DAMAGE) = 1;
    }
}

/* Vile in his ride armor, at the end of the intro */
void enemy_17_vile_intro(uint32_t obj)
{
    uint32_t part1 = obj + OBJ_SIZE;
    uint32_t part2 = obj + 2 * OBJ_SIZE;
    uint32_t part3 = obj + 3 * OBJ_SIZE;
    uint32_t part4 = obj + 4 * OBJ_SIZE;
    int32_t n3 = 0, n4 = 0, right = 0, aim_x = 0, n6 = 0, player_distance = 0, n8 = 0, n9 = 0;
    int32_t n10 = 0, n12 = 0, n13 = 0, aim_x2 = 0;

    I32(PUSH_X) = 0;
    I32(PUSH_Y) = 0;
    if (U8(obj + OBJ_FLAGS) & 0x80) {
        if (U8(obj + OBJ_STATE) & 0x20) {
            object_save_box(obj);
            object_save_box(part1);
            object_save_box(part2);
            object_save_box(part3);
            if (U8(obj + OBJ_STATE) & 0x40) {
                if (!(U8(obj + OBJ_STATE) & 6)) {
                    U8(obj + OBJ_STATE) |= 2;
                    I32(obj + OBJ_AIM_Y) = -8;
                    U16(obj + OBJ_TIMER) = 5;
                }
                int32_t timer = U16(obj + OBJ_TIMER);
                U16(obj + OBJ_TIMER) = timer - 1;
                if ((uint16_t)timer == 0) {
                    U8(obj + OBJ_STATE) &= ~0x40;
                    U8(part4 + OBJ_FLAGS) &= ~8;
                }
            }
            if (U8(obj + 0x80) & 0x40) {
                int32_t steps = U16(obj + OBJ_STEPS);
                I32(PALETTE_TYPE) = (int16_t)steps + (int16_t)steps * 2;
                int32_t n = ((int16_t)steps + (int16_t)steps * 2) << 2;
                U16(obj + OBJ_STEPS) = steps + 1;
                if (I32(VILE_INTRO_PUNCH + n) < 0) {
                    U8(obj + 0x80) &= ~0x40;
                    U16(obj + OBJ_STEPS) = 0;
                } else {
                    object_set_frame(obj, EFFECT_FRAMES + (I32(RB_BSS01_SET) + I32(VILE_INTRO_PUNCH + n)) * FRAME_SIZE);
                    object_set_frame(part2, EFFECT_FRAMES + (I32(RB_BSS01_SET) + I32(VILE_INTRO_PUNCH_BODY + I32(PALETTE_TYPE) * 4)) * FRAME_SIZE);
                    object_set_frame(part3, EFFECT_FRAMES + (I32(RB_BSS01_SET) + I32(VILE_INTRO_PUNCH_ARM + I32(PALETTE_TYPE) * 4)) * FRAME_SIZE);
                }
                object_hurt_player(part3);
            }
            if (U8(obj + OBJ_STATE + 1) & 2) {
                int32_t steps2 = U16(part1 + OBJ_STEPS);
                I32(PALETTE_TYPE) = (int16_t)steps2;
                int32_t n2 = (int16_t)steps2 << 2;
                U16(part1 + OBJ_STEPS) = steps2 + 1;
                if (I32(VILE_INTRO_CROUCH + n2) < 0) {
                    U8(obj + OBJ_STATE + 1) &= ~6;
                    U8(obj + OBJ_STATE + 1) |= 4;
                    U16(part1 + OBJ_STEPS) = 0;
                    e_sound_play(59);
                    goto L1;
                }
                n3 = I32(RB_BSS01_SET) + I32(VILE_INTRO_CROUCH + n2);
            } else {
                if (U8(obj + OBJ_STATE + 1) & 4) {
                    if (U8(obj + OBJ_FACING) & 0x80)
                        n4 = -8;
                    else
                        n4 = 8;
                    I32(part1 + OBJ_X) += n4;
                    object_set_frame(part1, U32(part1 + OBJ_FRAME));
                    vile_seat(obj);
                    if (!(U8(obj + OBJ_TIMER) & 3)) {
                        if (U8(part2 + OBJ_FACING) & 0x80)
                            right = I32(part2 + OBJ_RIGHT);
                        else
                            right = I32(part2 + OBJ_LEFT);
                        I32(SPAWNER + OBJ_X) = right;
                        I32(SPAWNER + OBJ_Y) = I32(part2 + OBJ_BOTTOM);
                        U8(SPAWNER + OBJ_FACING) = U8(part2 + OBJ_FACING);
                        I32(SPAWNER + OBJ_AIM_X) = 0;
                        I32(SPAWNER + OBJ_AIM_Y) = 0;
                        object_spawn(SPAWNER, 4);
                    }
                    int32_t timer2 = U16(obj + OBJ_TIMER);
                    U16(obj + OBJ_TIMER) = timer2 - 1;
                    if ((uint16_t)timer2 != 0)
                        goto L2;
                    U8(obj + OBJ_STATE + 1) &= ~0xC;
                    U8(obj + OBJ_STATE + 1) |= 8;
                    U16(obj + OBJ_TIMER) = timer2;
                    goto L2;
                }
                if (!(U8(obj + OBJ_STATE + 1) & 8))
                    goto L2;
                int32_t steps3 = U16(part1 + OBJ_STEPS);
                I32(PALETTE_TYPE) = (int16_t)steps3;
                int32_t n5 = (int16_t)steps3 << 2;
                U16(part1 + OBJ_STEPS) = steps3 + 1;
                if (I32(VILE_INTRO_RISE + n5) < 0) {
                    U8(obj + OBJ_STATE + 1) &= ~8;
                    U16(part1 + OBJ_STEPS) = 0;
                    goto L2;
                }
                n3 = I32(RB_BSS01_SET) + I32(VILE_INTRO_RISE + n5);
            }
            object_set_frame(part1, EFFECT_FRAMES + n3 * FRAME_SIZE);
            vile_seat(obj);
L1:;
L2:;
            if (!(U8(obj + 0x80) & 8)) {
                if (!(U8(obj + OBJ_STATE) & 2)) {
                    if (U8(obj + OBJ_STATE) & 4) {
                        if (U8(obj + OBJ_FACING) & 0x80)
                            aim_x = -I32(obj + OBJ_AIM_X);
                        else
                            aim_x = I32(obj + OBJ_AIM_X);
                        I32(PUSH_X) = aim_x;
                        int32_t hit = ASM(0x035F87 /* layer_render */, part1, 1, 3);
                        I32(part1 + OBJ_X) += I32(PUSH_X);
                        I32(part1 + OBJ_Y) += I32(PUSH_Y);
                        object_set_frame(part1, EFFECT_FRAMES + (I32(RB_BSS01_SET) + 9) * FRAME_SIZE);
                        vile_seat(obj);
                        if (!(hit & 4) && !(U8(obj + OBJ_FLAGS2) & 4))
                            goto L3;
                        I32(part4 + OBJ_X) = I32(part2 + OBJ_BOXES + 0x10);
                        I32(part4 + OBJ_Y) = I32(part2 + OBJ_BOXES + 0x14);
                        U8(part4 + OBJ_FACING) = U8(part2 + OBJ_FACING);
                        object_spawn(part4, 14);
                        I32(part4 + OBJ_X) = I32(part2 + OBJ_BOXES + 0x18);
                        I32(part4 + OBJ_Y) = I32(part2 + OBJ_BOXES + 0x1C);
                        U8(part4 + OBJ_FACING) = U8(part2 + OBJ_FACING);
                        object_spawn(part4, 14);
                        U8(obj + OBJ_STATE) &= ~0xC;
                        U8(obj + OBJ_STATE) |= 8;
                        U16(part1 + OBJ_STEPS) = 0;
                        n6 = 58;
                        goto L4;
                    }
                    if (U8(obj + OBJ_STATE) & 8) {
                        int32_t steps4 = U16(part1 + OBJ_STEPS);
                        I32(PALETTE_TYPE) = (int16_t)steps4;
                        U16(part1 + OBJ_STEPS)++;
                        if (I32(VILE_INTRO_LAND + (int16_t)steps4 * 4) >= 0) {
                            object_set_frame(part1, EFFECT_FRAMES + (I32(RB_BSS01_SET) + I32(VILE_INTRO_LAND + (int16_t)steps4 * 4)) * FRAME_SIZE);
                            goto L5;
                        }
                        U8(obj + OBJ_STATE) &= ~8;
                    } else {
                        if (!(U8(obj + OBJ_STATE) & 0x10)) {
                            if (U8(obj + OBJ_STATE) & 0x80) {
                                int32_t steps5 = I16(obj + OBJ_STEPS) >> 2;
                                I32(PALETTE_TYPE) = steps5 + steps5 * 2;
                                U16(obj + OBJ_STEPS)++;
                                if (I32(VILE_INTRO_PUNCH + (steps5 + steps5 * 2) * 4) < 0) {
                                    U8(obj + OBJ_STATE) &= ~0x80;
                                    U16(obj + OBJ_STEPS) = 0;
                                } else {
                                    object_set_frame(obj, EFFECT_FRAMES + (I32(RB_BSS01_SET) + I32(VILE_INTRO_PUNCH + (steps5 + steps5 * 2) * 4)) * FRAME_SIZE);
                                    object_set_frame(part2, EFFECT_FRAMES + (I32(RB_BSS01_SET) + I32(VILE_INTRO_PUNCH_BODY + I32(PALETTE_TYPE) * 4)) * FRAME_SIZE);
                                    object_set_frame(part3, EFFECT_FRAMES + (I32(RB_BSS01_SET) + I32(VILE_INTRO_PUNCH_ARM + I32(PALETTE_TYPE) * 4)) * FRAME_SIZE);
                                }
                                if ((uint16_t)object_hurt_player(part3) == 0)
                                    goto L3;
                                n6 = 60;
                                goto L4;
                            }
                            if (U8(obj + OBJ_STATE + 1) & 1) {
                                U8(part1 + OBJ_FACING) ^= 0x80;
                                object_set_frame(part1, EFFECT_FRAMES + (I32(RB_BSS01_SET) + 10) * FRAME_SIZE);
                                vile_seat(obj);
                                U8(obj + OBJ_STATE + 1) &= ~1;
                                goto L3;
                            }
                            if (!(U8(obj + OBJ_STATE + 1) & 0x10)) {
                                if (U8(obj + OBJ_STATE + 1) & 0x20) {
                                    if (U8(part4 + OBJ_STATE) & 1)
                                        goto L3;
                                    U8(obj + OBJ_STATE + 1) &= ~0x20;
                                    goto L3;
                                }
                                if (U8(obj + 0x80) & 2) {
                                    I32(part1 + OBJ_X) += 8;
                                    object_set_frame(part1, EFFECT_FRAMES + (I32(RB_BSS01_SET) + 10) * FRAME_SIZE);
                                    vile_seat(obj);
                                    int32_t timer3 = U16(obj + OBJ_TIMER);
                                    U16(obj + OBJ_TIMER)--;
                                    if ((uint16_t)timer3 != 0)
                                        goto L3;
                                    U8(obj + 0x80) &= ~6;
                                    U8(obj + 0x80) |= 4;
                                    goto L3;
                                }
                                if (!(U8(obj + 0x80) & 0x20)) {
                                    e_anim_run(VILE_INTRO_SCRIPT, obj);
                                    int32_t anim_cmd = U16(ANIM_CMD) - 1;
                                    if ((uint16_t)anim_cmd > 15)
                                        goto L3;
                                    switch ((uint16_t)anim_cmd) {
                                    case 0: {
                                        if (U8(obj + OBJ_STATE + 1) & 0xE)
                                            goto L3;
                                        int32_t n7 = I32(PLAYER + OBJ_X) + 64 - I32(part2 + OBJ_X);
                                        I32(PLAYER_DISTANCE) = n7;
                                        if ((n7 >= 0 && U8(obj + OBJ_FACING) & 0x80) || (I32(PLAYER_DISTANCE) < 0 && !(U8(obj + OBJ_FACING) & 0x80)))
                                            goto L6;
                                        U8(obj + OBJ_STATE) |= 0x10;
                                        if (I32(PLAYER_DISTANCE) >= 0)
                                            player_distance = I32(PLAYER_DISTANCE);
                                        else
                                            player_distance = -I32(PLAYER_DISTANCE);
                                        U16(obj + OBJ_TIMER) = player_distance / 2;
                                        break;
                                    }
                                    case 1:
                                        if (I32(PLAYER + OBJ_X) < I32(obj + OBJ_X) && !(U8(obj + OBJ_FACING) & 0x80))
                                            goto L6;
                                        if (I32(PLAYER + OBJ_X) > I32(obj + OBJ_X)) {
                                            if (U8(obj + OBJ_FACING) & 0x80)
                                                goto L6;
                                        }
                                        break;
                                    case 2:
                                        object_set_frame(obj, EFFECT_FRAMES + (I32(RB_BSS01_SET) + I32(VILE_INTRO_HOLD + I16(ANIM_PART) * 4)) * FRAME_SIZE);
                                        object_set_frame(part2, EFFECT_FRAMES + (I32(RB_BSS01_SET) + I32(VILE_INTRO_HOLD_BODY + I16(ANIM_PART) * 4)) * FRAME_SIZE);
                                        n8 = part3;
                                        n9 = EFFECT_FRAMES + (I32(RB_BSS01_SET) + I32(VILE_INTRO_HOLD_ARM + I16(ANIM_PART) * 4)) * FRAME_SIZE;
                                        goto L7;
                                    case 3:
                                        I32(PLAYER) = 6;
                                        I32(PLAYER + OBJ_X) = I32(part3 + OBJ_BOXES + 0x10);
                                        I32(PLAYER + OBJ_Y) = I32(part3 + OBJ_BOXES + 0x14);
                                        U16(CAMERA_SLIDING) = 1;
                                        I32(CAMERA_TARGET_X) = I32(PLAYER + OBJ_X) - 0xA0;
                                        e_music_set_volume(0, 0x7D0);
                                        goto L8;
                                    case 4: {
                                        int32_t camera_sliding = U16(CAMERA_SLIDING);
                                        if ((uint16_t)camera_sliding != 0)
                                            goto L3;
                                        break;
                                    }
                                    case 5:
                                        if (!((ASM(0x015248 /* dialog_run */, I16(ANIM_PART), U16(ANIM_FRAME)) >> 8) & 0x80))
                                            goto L3;
                                        break;
                                    case 6:
                                        U8(obj + 0x80) |= 1;
                                        U16(VILE_SCENE) = 1;
                                        goto L3;
                                    case 7:
                                        if (!(U8(part1 + OBJ_FLAGS2) & 2))
                                            goto L3;
                                        object_spawn(part3, 0);
                                        I32(part3 + OBJ_AIM_X) = -16;
                                        I32(part3 + OBJ_AIM_Y) = -10;
                                        object_spawn(part3, 1);
                                        U8(part2 + OBJ_FLAGS2) &= ~2;
                                        I32(obj + OBJ_ANIM_STEP)++;
                                        U8(obj + 0x80) |= 2;
                                        U16(obj + OBJ_TIMER) = 12;
                                        object_set_frame(obj, EFFECT_FRAMES + (I32(RB_BSS01_SET) + 3) * FRAME_SIZE);
                                        object_set_frame(part2, EFFECT_FRAMES + I32(RB_BSS01_SET) * FRAME_SIZE);
                                        object_set_frame(part3, EFFECT_FRAMES + (I32(RB_BSS01_SET) + 14) * FRAME_SIZE);
                                        U16(part3 + OBJ_TIMER) = 0;
                                        I32(PLAYER) = 7;
                                        U8(PLAYER_HIT_SIDE) |= 1;
                                        I32(PLAYER + OBJ_ANIM_STEP) = 0;
                                        e_music_play(5, 0);
                                        goto L8;
                                    case 8:
                                        U8(obj + OBJ_STATE) |= 2;
                                        I32(obj + OBJ_AIM_Y) = -8;
                                        I32(part1 + OBJ_SPEED_Y) = 0;
                                        goto L9;
                                    case 9:
                                        U8(obj + 0x80) |= 0x20;
                                        goto L3;
                                    case 10: {
                                        ASM(0x035F87 /* layer_render */, part1, 1, 3);
                                        I32(part1 + OBJ_X) += I32(PUSH_X);
                                        I32(part1 + OBJ_Y) += I32(PUSH_Y);
                                        object_set_frame(part1, U32(part1 + OBJ_FRAME));
                                        vile_seat(obj);
                                        int32_t state = U8(obj + OBJ_STATE);
                                        if (state & 1)
                                            goto L3;
                                        break;
                                    }
                                    case 11:
                                        goto L3;
                                    case 12:
                                        U16(obj + OBJ_TIMER) = 40;
                                        U8(obj + OBJ_STATE + 1) |= 4;
                                        n6 = 59;
                                        goto L4;
                                    case 13:
                                        if (U8(obj + OBJ_STATE + 1) & 4) {
                                            U8(obj + 0x80) |= 0x40;
                                            goto L3;
                                        }
                                        break;
                                    case 14:
                                        if (!(U8(obj + 0x80) & 0x10))
                                            goto L3;
                                        U8(obj + 0x80) &= ~0x10;
                                        I32(PLAYER) = 3;
                                        break;
                                    case 15:
                                        if (!(U8(obj + 0x80) & 0x80)) {
                                            int32_t timer4 = U16(part3 + OBJ_TIMER);
                                            U16(part3 + OBJ_TIMER) = timer4 + 1;
                                            if (timer4 & 7)
                                                goto L3;
                                            I32(SPAWNER + OBJ_X) = I32(part3 + OBJ_BOXES + 0x10);
                                            I32(SPAWNER + OBJ_Y) = I32(part3 + OBJ_BOXES + 0x14);
                                            U8(SPAWNER + OBJ_FACING) = U8(part3 + OBJ_FACING);
                                            I32(SPAWNER + OBJ_AIM_Y) = -4;
                                            if (ASM0(0x072981 /* rand */) & 1) {
                                                I32(SPAWNER + OBJ_AIM_X) = -3;
                                                I32(SPAWNER + OBJ_Y) -= 8;
                                            } else
                                                I32(SPAWNER + OBJ_AIM_X) = 2;
                                            object_spawn(SPAWNER, 4);
                                            goto L8;
                                        }
                                        U8(obj + 0x80) &= ~0x80;
                                        U8(obj + OBJ_STATE) |= 2;
                                        I32(obj + OBJ_AIM_X) = 0;
                                        I32(obj + OBJ_AIM_Y) = -32;
                                        I32(part1 + OBJ_SPEED_X) = 0;
                                        I32(part1 + OBJ_SPEED_Y) = 0;
                                        break;
                                    }
                                    I32(obj + OBJ_ANIM_STEP)++;
                                    goto L3;
                                }
                                if (I32(PLAYER + OBJ_X) - I32(part2 + OBJ_X) >= 0)
                                    n10 = I32(PLAYER + OBJ_X) - I32(part2 + OBJ_X);
                                else
                                    n10 = -(I32(PLAYER + OBJ_X) - I32(part2 + OBJ_X));
                                I32(PLAYER_DISTANCE) = n10;
                                if ((I32(PLAYER + OBJ_X) >= I32(obj + OBJ_X) || U8(obj + OBJ_FACING) & 0x80) && (I32(PLAYER + OBJ_X) <= I32(obj + OBJ_X) || !(U8(obj + OBJ_FACING) & 0x80))) {
                                    if (U8(obj + OBJ_STATE + 1) & 0x80) {
                                        U8(obj + 0x80) &= ~0x20;
                                        goto L3;
                                    }
                                    if (U8(obj + OBJ_STATE + 1) & 0xE)
                                        goto L3;
                                    int32_t random = ASM0(0x072981 /* rand */);
                                    switch (random % 6) {
                                    case 0:
                                        U8(obj + OBJ_STATE) |= 0x10;
                                        U16(obj + OBJ_TIMER) = 7;
                                        goto L3;
                                    case 1:
                                        U8(obj + OBJ_STATE + 1) |= 2;
                                        U16(obj + OBJ_TIMER) = I32(PLAYER_DISTANCE) / 8;
                                        goto L3;
                                    case 2:
                                        U8(obj + OBJ_STATE) |= 0x40;
                                        I32(obj + OBJ_AIM_X) = I32(PLAYER_DISTANCE) / 9;
                                        goto L3;
                                    default:
                                        if (I32(PLAYER_DISTANCE) <= 32 && I16(PLAYER_ENERGY) > 4)
                                            U8(obj + OBJ_STATE) |= 0x80;
                                        if (I16(PLAYER_ENERGY) <= 4 && !((int32_t)ASM0(0x072981 /* rand */) % 2) && !(U8(part4 + OBJ_STATE) & 1) && !(U8(obj + OBJ_STATE + 1) & 0x80)) {
                                            U8(obj + OBJ_STATE + 1) |= 0x10;
                                            goto L3;
                                        }
                                        goto L3;
                                    }
                                }
L6:;
                                U8(obj + OBJ_STATE + 1) |= 1;
                                goto L3;
                            }
                            if (!(U8(part4 + OBJ_STATE) & 1)) {
                                object_spawn_at(part4, part2, 0, 0, EFFECT_FRAMES + (I32(RB_BSS01_SET) + 19) * FRAME_SIZE);
                                U16(part4 + OBJ_FLAGS) |= 0x2008;
                                U8(part4 + OBJ_STATE) |= 1;
                                U16(part4 + OBJ_STEPS) = 0;
                                U16(obj + OBJ_STEPS) = 0;
                            }
                            int32_t steps6 = U16(obj + OBJ_STEPS);
                            I32(PALETTE_TYPE) = (int16_t)steps6;
                            int32_t n11 = (int16_t)steps6 << 2;
                            U16(obj + OBJ_STEPS) = steps6 + 1;
                            if (I32(VILE_INTRO_FIRE + n11) < 0) {
                                U8(obj + OBJ_STATE + 1) &= ~0x30;
                                U8(obj + OBJ_STATE + 1) |= 0x20;
                                U16(obj + OBJ_STEPS) = 0;
                                goto L3;
                            }
                            n8 = obj;
                            n9 = EFFECT_FRAMES + (I32(RB_BSS01_SET) + I32(VILE_INTRO_FIRE + n11)) * FRAME_SIZE;
L7:;
                            object_set_frame(n8, n9);
L8:;
                            goto L3;
                        }
                        I32(PALETTE_TYPE) = I16(part1 + OBJ_STEPS) >> 1;
                        if (I16(part1 + OBJ_STEPS) > 13)
                            U16(part1 + OBJ_STEPS) = 0;
                        if (U8(obj + OBJ_FACING) & 0x80)
                            n12 = -2;
                        else
                            n12 = 2;
                        I32(part1 + OBJ_X) += n12;
                        object_set_frame(part1, EFFECT_FRAMES + (I32(RB_BSS02_SET) + I32(VILE_INTRO_WALK + I32(PALETTE_TYPE) * 4)) * FRAME_SIZE);
                        vile_seat(obj);
                        if (U16(part1 + OBJ_STEPS)) {
                            if (U16(part1 + OBJ_STEPS) != 6)
                                goto L10;
                            n13 = 58;
                        } else
                            n13 = 57;
                        e_sound_play(n13);
L10:;
                        U16(part1 + OBJ_STEPS)++;
                        int32_t timer5 = U16(obj + OBJ_TIMER);
                        U16(obj + OBJ_TIMER) = timer5 - 1;
                        if ((uint16_t)timer5 != 0)
                            goto L3;
                        object_set_frame(part1, EFFECT_FRAMES + (I32(RB_BSS01_SET) + 10) * FRAME_SIZE);
                        vile_seat(obj);
                        U8(obj + OBJ_STATE) &= ~0x10;
                    }
                    U16(part1 + OBJ_STEPS) = 0;
                    goto L3;
                }
                if (U8(obj + OBJ_FACING) & 0x80)
                    aim_x2 = -I32(obj + OBJ_AIM_X);
                else
                    aim_x2 = I32(obj + OBJ_AIM_X);
                I32(PUSH_X) = aim_x2;
                I32(PUSH_Y) = I32(obj + OBJ_AIM_Y);
                ASM(0x035F87 /* layer_render */, part1, 1, 3);
                I32(part1 + OBJ_X) += I32(PUSH_X);
                I32(part1 + OBJ_Y) += I32(PUSH_Y);
                object_set_frame(part1, EFFECT_FRAMES + (I32(RB_BSS01_SET) + 9) * FRAME_SIZE);
                vile_seat(obj);
                U8(obj + OBJ_FLAGS2) &= ~4;
                U8(obj + OBJ_STATE) &= ~6;
                U8(obj + OBJ_STATE) |= 4;
L9:;
                n6 = 56;
L4:;
                e_sound_play(n6);
                goto L11;
            }
            vile_seat(obj);
            I32(part2 + OBJ_Y) += I16(part2 + OBJ_STEPS);
            object_set_frame(part2, U32(part2 + OBJ_FRAME));
            object_spawn_at(obj, part2, 0, 0, U32(obj + OBJ_FRAME));
            object_spawn_at(part3, part2, 0, 0, U32(part3 + OBJ_FRAME));
            U16(part2 + OBJ_STEPS)++;
            if (I16(part2 + OBJ_STEPS) <= 4)
                goto L3;
            if (I16(part2 + OBJ_TIMER) <= 4) {
                U16(part2 + OBJ_TIMER)++;
                U16(part2 + OBJ_STEPS) = 0;
                goto L3;
            }
            U8(obj + 0x80) &= ~0x18;
            U8(obj + 0x80) |= 0x10;
L5:;
            vile_seat(obj);
L11:;
L3:;
            if (U8(obj + OBJ_STATE) & 0x40) {
                I32(part4 + OBJ_X) = I32(part2 + OBJ_BOXES + 0x20);
                I32(part4 + OBJ_Y) = I32(part2 + OBJ_BOXES + 0x24);
                U8(part4 + OBJ_FACING) = U8(part2 + OBJ_FACING);
                object_set_frame(part4, EFFECT_FRAMES + (I32(RB_BSS02_SET) + 15) * FRAME_SIZE);
                U8(part4 + OBJ_FLAGS) |= 8;
            }
        } else {
            U16(obj + OBJ_FLAGS) = 0;
            U16(part2 + OBJ_FLAGS) = 0;
            U16(part1 + OBJ_FLAGS) = 0;
            U16(part3 + OBJ_FLAGS) = 0;
            U16(part4 + OBJ_FLAGS) = 0;
        }
    } else {
        int32_t type = I32(obj + OBJ_TYPE);
        I32(PALETTE_TYPE) = type;
        palette_set_band(U16(TYPE_BANDS + type * 4), U16(TYPE_BANDS + 2 + type * 4));
        U8(obj + OBJ_FLAGS2) = 0;
        U8(obj + OBJ_FLAGS) &= 0x40;
        U8(obj + OBJ_FLAGS) |= 0x88;
        U8(obj + OBJ_STATE + 1) = 0;
        U8(obj + OBJ_STATE) &= 1;
        U8(obj + OBJ_STATE) |= 0x20;
        I32(obj + OBJ_AIM_X) = 0;
        object_reset(obj, obj, I32(obj + OBJ_TYPE), EFFECT_FRAMES + (I32(RB_BSS01_SET) + 3) * FRAME_SIZE, 0);
        U8(part2 + OBJ_FLAGS) |= 0x8A;
        U16(part2 + OBJ_WEAPON) = 3;
        U16(part2 + OBJ_DAMAGE) = 4;
        object_reset(part2, obj, I32(obj + OBJ_TYPE), EFFECT_FRAMES + I32(RB_BSS01_SET) * FRAME_SIZE, 64);
        I32(part1 + OBJ_TYPE) = I32(obj + OBJ_TYPE);
        U8(part1 + OBJ_FLAGS) |= 0x8A;
        U16(part1 + OBJ_WEAPON) = 3;
        object_reset(part1, obj, I32(obj + OBJ_TYPE), EFFECT_FRAMES + (I32(RB_BSS01_SET) + 10) * FRAME_SIZE, 64);
        U16(part3 + OBJ_FLAGS) |= 0x4088;
        U16(part3 + OBJ_DAMAGE) = 4;
        object_reset(part3, obj, I32(obj + OBJ_TYPE), EFFECT_FRAMES + (I32(RB_BSS01_SET) + 15) * FRAME_SIZE, 0);
        vile_seat(obj);
    }
    U16(part2 + OBJ_HITS) = 64;
    U16(part1 + OBJ_HITS) = 64;
    object_hurt_player(part2);
    if (I16(PLAYER_ENERGY) <= 0)
        U16(PLAYER_ENERGY) = 1;
    if (U8(part4 + OBJ_STATE) & 1 && (uint16_t)vile_catch_shot(part4) != 0)
        U8(obj + OBJ_STATE + 1) |= 0x80;
    if (U8(part2 + OBJ_FLAGS) & 0x20)
        obj += 0x17E;
    else {
        if (!(U8(part1 + OBJ_FLAGS) & 0x20))
            return;
        obj += OBJ_SIZE;
    }
    e_object_flash(obj);
}

/* Vile and his arm on the ride armor, where it is now */
void vile_seat(uint32_t obj)
{
    uint32_t part1 = obj + OBJ_SIZE;
    uint32_t part2 = obj + 2 * OBJ_SIZE;
    uint32_t part3 = obj + 3 * OBJ_SIZE;

    I32(part2 + OBJ_X) = I32(part1 + OBJ_X);
    I32(part2 + OBJ_Y) = I32(part1 + OBJ_TOP) - I32(U32(part2 + OBJ_FRAME) + 0x1C);
    U8(part2 + OBJ_FACING) = U8(part1 + OBJ_FACING);
    object_set_frame(part2, U32(part2 + OBJ_FRAME));
    object_spawn_at(obj, part2, 0, 0, U32(obj + OBJ_FRAME));
    object_spawn_at(part3, part2, 0, 0, U32(part3 + OBJ_FRAME));
}

/* the shot that holds X; returns 1 when it has him */
uint32_t vile_catch_shot(uint32_t obj)
{
    int32_t steps = I16(obj + OBJ_STEPS) >> 1;
    if (!steps) {
        U16(obj + OBJ_STEPS)++;
        return 0;
    }
    if (!(U8(obj + OBJ_FLAGS) & 8))
        U8(obj + OBJ_STATE) &= ~1;
    if (steps != 1) {
        int32_t rb_bss02_set = I32(RB_BSS02_SET);
        if (steps == 2) {
            U32(obj + OBJ_FRAME) = EFFECT_FRAMES + (rb_bss02_set + 8) * FRAME_SIZE;
            goto L1;
        }
        if (steps != 3) {
            U16(obj + OBJ_STEPS) = 6;
            U32(obj + OBJ_FRAME) = EFFECT_FRAMES + (rb_bss02_set + 8) * FRAME_SIZE;
            goto L2;
        }
    } else if (U16(obj + OBJ_STEPS) == 2) {
        I32(obj + OBJ_X) = I32(obj + OBJ_BOXES);
        I32(obj + OBJ_Y) = I32(obj + OBJ_BOXES + 0x8);
        object_aim_at(obj, I32(PLAYER + OBJ_X), I32(PLAYER + OBJ_Y), 4);
    }
    U32(obj + OBJ_FRAME) = EFFECT_FRAMES + (I32(RB_BSS02_SET) + 7) * FRAME_SIZE;
L1:;
    U16(obj + OBJ_STEPS)++;
L2:;
    I32(obj + OBJ_X) += I32(obj + OBJ_AIM_X);
    I32(obj + OBJ_Y) += I32(obj + OBJ_AIM_Y);
    object_step(obj);
    object_set_frame(obj, U32(obj + OBJ_FRAME));
    if (!(hitbox_collide(PLAYER, obj) & 2))
        return 0;
    U8(obj + OBJ_FLAGS) &= ~8;
    U8(obj + OBJ_STATE) &= ~1;
    I32(PLAYER) = 5;
    object_spawn(PLAYER, 15);
    return 1;
}

/* whether one of X's shots is close, to guard against */
uint32_t armadillo_shot_near(uint32_t obj, uint32_t b)
{
    if (!U16(ARMADILLO_ARMOR) || I32(WEAPON) == 6 || !(b & ASM0(0x072981 /* rand */)))
        return 0;
    for (int32_t n = 0; n < 0x23D; n += OBJ_SIZE) {
        if (U8(PLAYER_SHOT_FLAGS + n) & 0x80 && I32(obj + OBJ_LEFT) - 20 <= I32(PLAYER_SHOTS + OBJ_RIGHT + n) && I32(obj + OBJ_RIGHT) + 20 >= I32(PLAYER_SHOTS + OBJ_LEFT + n) && I32(PLAYER_SHOTS + OBJ_BOTTOM + n) >= I32(obj + OBJ_TOP) && I32(PLAYER_SHOTS + OBJ_TOP + n) <= I32(obj + OBJ_BOTTOM))
            return 1;
    }
    return 0;
}

/* boss of stage 3 */
void enemy_48_armored_armadillo(uint32_t obj)
{
    uint32_t part1 = obj + OBJ_SIZE;
    int32_t n = 0, diloboss_set = 0, diloboss_set2 = 0, n3 = 0, n4 = 0, diloboss_set3 = 0;
    int32_t n5 = 0, n6 = 0, n7 = 0, n8 = 0, diloboss_set4 = 0, diloboss_set5 = 0, diloboss_set6 = 0;
    int32_t diloboss_set7 = 0, n9 = 0, diloboss_set8 = 0, diloboss_set9 = 0, n10 = 0, n11 = 0;
    int32_t n12 = 0, left = 0, n13 = 0, left2 = 0, bottom2 = 0, n14 = 0, n16 = 0, diloboss_set10 = 0;
    int32_t diloboss_set11 = 0, diloboss_set12 = 0, diloboss_set13 = 0, diloboss_set14 = 0;
    int32_t n17 = 0, diloboss_set15 = 0, diloboss_set16 = 0, n18 = 0, diloboss_set17 = 0, diloboss_set18 = 0;
    int32_t n19 = 0;

    I32(PROBE_DY) = -32;
    I32(PROBE_H) = 32;
    if (U8(obj + OBJ_FLAGS) & 0x80) {
        if (I16(obj + OBJ_HITS) > 0) {
            if (U8(obj + OBJ_STATE) & 1) {
                e_anim_run(ARMORED_ARMADILLO_SCRIPT, obj);
                int32_t anim_cmd = U16(ANIM_CMD) - 1;
                if ((uint16_t)anim_cmd <= 12) {
                    switch ((uint16_t)anim_cmd) {
                    case 0:
                        if (I32(PLAYER) != 3)
                            goto L1;
                        I32(PLAYER) = 18;
                        I32(PLAYER + OBJ_ANIM_STEP) = 0;
                        U16(X_POSED) = 0;
                        I32(obj + OBJ_ANIM_STEP)++;
                        n = 1;
                        goto L2;
                    case 1:
                        U8(obj + OBJ_STATE) &= ~3;
                        U8(obj + OBJ_STATE) |= 2;
                        break;
                    case 2:
                        U8(obj + OBJ_STATE) &= ~5;
                        U8(obj + OBJ_STATE) |= 4;
                        break;
                    case 3:
                        U8(obj + OBJ_STATE) |= 0x10;
                        I32(PLAYER) = 3;
                        n = 2;
                        goto L2;
                    case 4:
                        U8(obj + OBJ_STATE) &= ~9;
                        U8(obj + OBJ_STATE) |= 8;
                        break;
                    case 5:
                        U8(obj + OBJ_STATE) &= ~0x21;
                        U8(obj + OBJ_STATE) |= 0x20;
                        U16(obj + OBJ_WEAPON) = 11;
                        I32(obj + OBJ_AIM_Y) = -4;
                        goto L1;
                    case 6:
                        U8(obj + OBJ_STATE) &= ~0x41;
                        U8(obj + OBJ_STATE) |= 0x40;
                        goto L1;
                    case 7:
                        U8(obj + OBJ_STATE) &= ~0x81;
                        U8(obj + OBJ_STATE) |= 0x80;
                        U16(obj + OBJ_STEPS) = 0;
                        if (!U16(ARMADILLO_ARMOR)) {
                            U16(obj + OBJ_WEAPON) = 11;
                            goto L1;
                        }
                        U16(obj + OBJ_WEAPON) = 0;
                        goto L1;
                    case 8: {
                        U16(obj + OBJ_STATE) &= ~0x101;
                        U8(obj + OBJ_STATE + 1) |= 1;
                        I32(obj + OBJ_AIM_Y) = 0;
                        U16(obj + OBJ_STEPS) = 0;
                        int32_t n2 = I32(PLAYER + OBJ_X) - I32(CAMERA_X);
                        if (n2 - 0xA0 >= 0)
                            n2 -= 0xA0;
                        else
                            n2 = -(n2 - 0xA0);
                        if (n2 >= 0x64 && ASM0(0x072981 /* rand */) & 1) {
                            U8(obj + OBJ_STATE) |= 0x10;
                            goto L1;
                        }
                        goto L1;
                    }
                    case 9:
                        if (U16(ARMADILLO_ARMOR))
                            diloboss_set = I32(DILOBOSS_SET) + 5;
                        else
                            diloboss_set = I32(DILOBOSS_SET) + 13;
                        object_set_frame(obj, EFFECT_FRAMES + diloboss_set * FRAME_SIZE);
                        U16(obj + OBJ_WEAPON) = 11;
                        U16(obj + OBJ_TIMER) = (uint8_t)(ASM0(0x072981 /* rand */) & 3) + 3;
                        goto L1;
                    case 10:
                        U16(obj + OBJ_TIMER)--;
                        if (I16(obj + OBJ_TIMER) <= 0) {
                            I32(obj + OBJ_ANIM_STEP)++;
                            goto L1;
                        }
                        U16(obj + OBJ_STATE) &= ~0x201;
                        U8(obj + OBJ_STATE + 1) |= 2;
                        break;
                    case 11:
                        if (U16(ARMADILLO_ARMOR))
                            diloboss_set2 = I32(DILOBOSS_SET) * FRAME_SIZE;
                        else
                            diloboss_set2 = I32(DILOBOSS_SET) * FRAME_SIZE + 0x420;
                        object_set_frame(obj, EFFECT_FRAMES + diloboss_set2);
                        goto L3;
                    case 12:
                        U16(obj + OBJ_STATE) &= ~0x8001;
                        U8(obj + OBJ_STATE + 1) |= 0x80;
                        U16(obj + OBJ_WEAPON) = 11;
                        U16(obj + OBJ_STEPS) = (uint8_t)(ASM0(0x072981 /* rand */) & 7) + 8;
                        goto L1;
                    }
                    U16(obj + OBJ_STEPS) = 0;
                    goto L1;
L2:;
                    e_music_play(n, 0);
L3:;
                }
            }
L1:;
            if (U8(obj + OBJ_FLAGS) & 0x20 && (U8(obj + OBJ_STATE + 1) & 0x80 || I32(WEAPON) == 6) && U16(obj + OBJ_GIVE) == 22) {
                if (U16(ARMADILLO_ARMOR) && I32(WEAPON) == 6) {
                    U16(obj + OBJ_STATE) &= ~0x801;
                    U8(obj + OBJ_STATE + 1) |= 8;
                    U16(obj + OBJ_WEAPON) = 11;
                    U16(obj + OBJ_STEPS) = 32;
                } else if (!(U8(obj + OBJ_STATE + 1) & 1)) {
                    U16(obj + OBJ_STATE) &= ~0x401;
                    U8(obj + OBJ_STATE + 1) |= 4;
                    if (U16(ARMADILLO_ARMOR) && I32(WEAPON) != 6)
                        U16(obj + OBJ_WEAPON) = 0;
                    else
                        U16(obj + OBJ_WEAPON) = 11;
                    if (U8(obj + OBJ_FACING) & 0x80)
                        n3 = 4;
                    else
                        n3 = -4;
                    I32(obj + OBJ_SPEED_X) = n3;
                    if (I32(obj + OBJ_SPEED_Y))
                        n4 = 0;
                    else
                        n4 = -8;
                    I32(obj + OBJ_SPEED_Y) = n4;
                }
            }
            I32(PUSH_X) = 0;
            I32(PUSH_Y) = 0;
            if (U8(obj + OBJ_STATE) & 2) {
                if (I32(obj + OBJ_Y) >= I32(obj + OBJ_CHECK_TOP))
                    U16(LAND_HIT) = ASM(0x035F87 /* layer_render */, obj, 1, 3);
                else {
                    I32(obj + OBJ_SPEED_Y)++;
                    I32(PUSH_Y) = I32(obj + OBJ_SPEED_Y);
                    int32_t bottom = I32(obj + OBJ_BOTTOM);
                    if (bottom < I32(obj + OBJ_CHECK_TOP) && bottom + I32(PUSH_Y) >= I32(obj + OBJ_CHECK_TOP)) {
                        map_copy_area(I32(obj + OBJ_SPAWN_X) - 16, I32(obj + OBJ_SPAWN_Y) - 16, 3, 2, I32(obj + OBJ_SPAWN_X) - 16, I32(obj + OBJ_SPAWN_Y) + 16, 1);
                        int32_t i = 0;
                        do {
                            int32_t random = ASM0(0x072981 /* rand */) & 0x1F;
                            I32(SPAWNER + OBJ_X) = random + I32(obj + OBJ_SPAWN_X) - 8;
                            int32_t random2 = ASM0(0x072981 /* rand */) & 0xF;
                            I32(SPAWNER + OBJ_Y) = random2 + I32(obj + OBJ_CHECK_TOP) - 8;
                            U8(SPAWNER + OBJ_FACING) = 0;
                            I32(SPAWNER + OBJ_AIM_X) = 0;
                            I32(SPAWNER + OBJ_AIM_Y) = 0;
                            object_spawn(SPAWNER, 4);
                            i++;
                        } while (i < 6);
                        I32(SHAKE) = 15;
                        e_sound_play(86);
                    }
                    U16(LAND_HIT) = 0;
                }
                I32(obj + OBJ_X) += I32(PUSH_X);
                I32(obj + OBJ_Y) += I32(PUSH_Y);
                object_set_frame(obj, EFFECT_FRAMES + ((I16(obj + OBJ_STEPS) >> 1) + I32(DILOBOSS_SET) + 21) * FRAME_SIZE);
                U16(obj + OBJ_STEPS)++;
                if (I16(obj + OBJ_STEPS) > 7)
                    U16(obj + OBJ_STEPS) = 0;
                if (U8(LAND_HIT) & 4) {
                    U8(obj + OBJ_STATE) &= ~3;
                    U8(obj + OBJ_STATE) |= 1;
                    I32(obj + OBJ_SPEED_Y) = -8;
                }
            } else {
                if (!(U8(obj + OBJ_STATE) & 4)) {
                    if (!(U8(obj + OBJ_STATE) & 8)) {
                        if (!(U8(obj + OBJ_STATE + 1) & 4)) {
                            if (U8(obj + OBJ_STATE + 1) & 8) {
                                if (U8(obj + OBJ_STEPS) & 2)
                                    diloboss_set3 = I32(DILOBOSS_SET) + 25;
                                else
                                    diloboss_set3 = I32(DILOBOSS_SET) + 11;
                                object_set_frame(obj, EFFECT_FRAMES + diloboss_set3 * FRAME_SIZE);
                                if (!(U8(obj + OBJ_STEPS) & 7))
                                    e_sound_play(87);
                                int32_t steps = U16(obj + OBJ_STEPS);
                                U16(obj + OBJ_STEPS) = steps - 1;
                                if ((uint16_t)steps != 0)
                                    goto L4;
                                U16(obj + OBJ_STATE) &= ~0x801;
                                U8(obj + OBJ_STATE) |= 1;
                                U16(obj + OBJ_WEAPON) = 11;
                                U16(ARMADILLO_ARMOR) = steps;
                                object_set_frame(obj, EFFECT_FRAMES + (I32(DILOBOSS_SET) + 12) * FRAME_SIZE);
                                I32(SPAWNER + OBJ_X) = I32(obj + OBJ_X);
                                I32(SPAWNER + OBJ_Y) = I32(obj + OBJ_Y);
                                U8(SPAWNER + OBJ_FACING) = U8(obj + OBJ_FACING);
                                I32(SPAWNER + OBJ_FRAME) = EFFECT_FRAMES + (I32(DILOBOSS_SET) + 26) * FRAME_SIZE;
                                if (U8(SPAWNER + OBJ_FACING) & 0x80)
                                    n5 = 8;
                                else
                                    n5 = -8;
                                I32(SPAWNER + OBJ_AIM_X) = n5;
                                I32(SPAWNER + OBJ_AIM_Y) = -4;
                                object_spawn(SPAWNER, 40);
                                I32(SPAWNER + OBJ_FRAME) = EFFECT_FRAMES + (I32(DILOBOSS_SET) + 27) * FRAME_SIZE;
                                if (U8(SPAWNER + OBJ_FACING) & 0x80)
                                    n6 = 8;
                                else
                                    n6 = -8;
                                I32(SPAWNER + OBJ_AIM_X) = n6;
                                I32(SPAWNER + OBJ_AIM_Y) = -4;
                                object_spawn(SPAWNER, 40);
                                I32(SPAWNER + OBJ_FRAME) = EFFECT_FRAMES + (I32(DILOBOSS_SET) + 28) * FRAME_SIZE;
                                if (U8(SPAWNER + OBJ_FACING) & 0x80)
                                    n7 = 8;
                                else
                                    n7 = -8;
                                I32(SPAWNER + OBJ_AIM_X) = n7;
                                I32(SPAWNER + OBJ_AIM_Y) = -4;
                                object_spawn(SPAWNER, 40);
                                I32(SPAWNER + OBJ_FRAME) = EFFECT_FRAMES + (I32(DILOBOSS_SET) + 29) * FRAME_SIZE;
                                if (U8(SPAWNER + OBJ_FACING) & 0x80)
                                    n8 = -8;
                                else
                                    n8 = 8;
                                I32(SPAWNER + OBJ_AIM_X) = n8;
                                I32(SPAWNER + OBJ_AIM_Y) = -4;
                                object_spawn(SPAWNER, 40);
                            } else {
                                if (U8(obj + OBJ_STATE) & 0x20) {
                                    if (I32(PLAYER + OBJ_X) >= I32(obj + OBJ_X))
                                        U8(obj + OBJ_FACING) = 0;
                                    else
                                        U8(obj + OBJ_FACING) = 0x80;
                                    I32(PUSH_Y) = I32(obj + OBJ_AIM_Y);
                                    I32(obj + OBJ_SPEED_X) = 0;
                                    I32(obj + OBJ_SPEED_Y) = 0;
                                    U16(LAND_HIT) = ASM(0x035F87 /* layer_render */, obj, 1, 3);
                                    I32(obj + OBJ_X) += I32(PUSH_X);
                                    I32(obj + OBJ_Y) += I32(PUSH_Y);
                                    if (U16(ARMADILLO_ARMOR))
                                        diloboss_set4 = I32(DILOBOSS_SET) + 7;
                                    else
                                        diloboss_set4 = I32(DILOBOSS_SET) + 20;
                                    object_set_frame(obj, EFFECT_FRAMES + diloboss_set4 * FRAME_SIZE);
                                    U8(obj + OBJ_STATE) &= ~0x21;
                                    goto L5;
                                }
                                if (U8(obj + OBJ_STATE) & 0x40) {
                                    U16(LAND_HIT) = ASM(0x035F87 /* layer_render */, obj, 1, 3);
                                    I32(obj + OBJ_X) += I32(PUSH_X);
                                    I32(obj + OBJ_Y) += I32(PUSH_Y);
                                    if (U16(ARMADILLO_ARMOR))
                                        diloboss_set5 = I32(DILOBOSS_SET) + 7;
                                    else
                                        diloboss_set5 = I32(DILOBOSS_SET) + 20;
                                    object_set_frame(obj, EFFECT_FRAMES + diloboss_set5 * FRAME_SIZE);
                                    if (I32(obj + OBJ_SPEED_Y) < 0)
                                        goto L4;
                                    U8(obj + OBJ_STATE) &= ~0x41;
                                    goto L5;
                                }
                                if (!(U8(obj + OBJ_STATE) & 0x80)) {
                                    if (!(U8(obj + OBJ_STATE + 1) & 1)) {
                                        if (!(U8(obj + OBJ_STATE + 1) & 2)) {
                                            if (!(U8(obj + OBJ_STATE + 1) & 0x80))
                                                goto L4;
                                            U16(LAND_HIT) = ASM(0x035F87 /* layer_render */, obj, 1, 3);
                                            I32(obj + OBJ_X) += I32(PUSH_X);
                                            I32(obj + OBJ_Y) += I32(PUSH_Y);
                                            if (I32(PLAYER + OBJ_X) >= I32(obj + OBJ_X))
                                                U8(obj + OBJ_FACING) = 0;
                                            else
                                                U8(obj + OBJ_FACING) = 0x80;
                                            U16(obj + OBJ_WEAPON) = 11;
                                            if (U16(ARMADILLO_ARMOR)) {
                                                if (U16(ARMADILLO_GUARD)) {
                                                    if (I32(WEAPON) != 6)
                                                        U16(obj + OBJ_WEAPON) = 0;
                                                    if (I16(ARMADILLO_GUARD) <= 1)
                                                        diloboss_set6 = I32(DILOBOSS_SET) * FRAME_SIZE;
                                                    else
                                                        diloboss_set6 = I32(DILOBOSS_SET) * FRAME_SIZE + 0x108;
                                                    object_set_frame(obj, EFFECT_FRAMES + diloboss_set6);
                                                    U16(ARMADILLO_GUARD)--;
                                                    goto L6;
                                                }
                                                diloboss_set7 = I32(DILOBOSS_SET) * FRAME_SIZE;
                                            } else
                                                diloboss_set7 = I32(DILOBOSS_SET) * FRAME_SIZE + 0x420;
                                            object_set_frame(obj, EFFECT_FRAMES + diloboss_set7);
L6:;
                                            if ((uint16_t)armadillo_shot_near(obj, 3) != 0) {
                                                U16(obj + OBJ_WEAPON) = 0;
                                                if (U8(obj + OBJ_FACING) & 0x80)
                                                    n9 = 4;
                                                else
                                                    n9 = -4;
                                                I32(obj + OBJ_SPEED_X) = n9;
                                                U16(ARMADILLO_GUARD) = 4;
                                                if (I16(obj + OBJ_STEPS) < 4)
                                                    U16(obj + OBJ_STEPS) = (uint8_t)(ASM0(0x072981 /* rand */) & 3) + 4;
                                            }
                                            U16(obj + OBJ_STEPS)--;
                                            if (I16(obj + OBJ_STEPS) > 0)
                                                goto L4;
                                            U8(obj + OBJ_STATE) |= 1;
                                            U8(obj + OBJ_STATE + 1) &= ~0x80;
                                            goto L4;
                                        }
                                        if (I32(PLAYER + OBJ_X) >= I32(obj + OBJ_X))
                                            U8(obj + OBJ_FACING) = 0;
                                        else
                                            U8(obj + OBJ_FACING) = 0x80;
                                        if (I16(obj + OBJ_STEPS) >= 2) {
                                            if (U16(ARMADILLO_ARMOR))
                                                diloboss_set8 = I32(DILOBOSS_SET) + 6;
                                            else
                                                diloboss_set8 = I32(DILOBOSS_SET) + 14;
                                        } else if (U16(ARMADILLO_ARMOR))
                                            diloboss_set8 = I32(DILOBOSS_SET) + 5;
                                        else
                                            diloboss_set8 = I32(DILOBOSS_SET) + 13;
                                        object_set_frame(obj, EFFECT_FRAMES + diloboss_set8 * FRAME_SIZE);
                                        U16(obj + OBJ_STEPS)++;
                                        if (U16(obj + OBJ_STEPS) != 2) {
                                            if (I16(obj + OBJ_STEPS) > 23) {
                                                U8(obj + OBJ_STATE) |= 1;
                                                U8(obj + OBJ_STATE + 1) &= ~2;
                                                if (U16(ARMADILLO_ARMOR))
                                                    diloboss_set9 = I32(DILOBOSS_SET) + 5;
                                                else
                                                    diloboss_set9 = I32(DILOBOSS_SET) + 13;
                                                object_set_frame(obj, EFFECT_FRAMES + diloboss_set9 * FRAME_SIZE);
                                            }
                                        } else {
                                            I32(SPAWNER + OBJ_X) = I32(obj + OBJ_BOXES + 0x10);
                                            I32(SPAWNER + OBJ_Y) = I32(obj + OBJ_BOXES + 0x14);
                                            U8(SPAWNER + OBJ_FACING) = U8(obj + OBJ_FACING);
                                            I32(SPAWNER + OBJ_AIM_X) = 4;
                                            object_spawn(SPAWNER, 61);
                                            e_sound_play(85);
                                        }
                                        if ((I16(obj + OBJ_GIVE) <= 0 || (uint16_t)armadillo_shot_near(obj, 3) == 0) && (I16(obj + OBJ_GIVE) > 0 || (uint16_t)armadillo_shot_near(obj, 3) == 0))
                                            goto L4;
                                        U8(obj + OBJ_STATE) |= 1;
                                        U8(obj + OBJ_STATE + 1) &= ~2;
                                        U16(obj + OBJ_WEAPON) = 0;
                                        if (U8(obj + OBJ_FACING) & 0x80)
                                            n10 = 4;
                                        else
                                            n10 = -4;
                                        I32(obj + OBJ_SPEED_X) = n10;
                                        U16(ARMADILLO_GUARD) = 4;
                                        n11 = 0x8005;
                                        goto L7;
                                    }
                                    if (U8(obj + OBJ_FACING) & 0x80)
                                        n12 = -8;
                                    else
                                        n12 = 8;
                                    I32(PUSH_X) = n12;
                                    I32(PUSH_Y) = I32(obj + OBJ_AIM_Y);
                                    U16(LAND_HIT) = ASM(0x035F87 /* layer_render */, obj, 1, 0);
                                    I32(obj + OBJ_X) += I32(PUSH_X);
                                    I32(obj + OBJ_Y) += I32(PUSH_Y);
                                    int32_t steps2 = U16(obj + OBJ_STEPS);
                                    U16(obj + OBJ_STEPS) = steps2 + 1;
                                    object_set_frame(obj, EFFECT_FRAMES + (I32(DILOBOSS_SET) + ((int16_t)steps2 >> 1) + 21) * FRAME_SIZE);
                                    if (I16(obj + OBJ_STEPS) > 7)
                                        U16(obj + OBJ_STEPS) = 0;
                                    if (!(U8(LAND_HIT) & 0x3C))
                                        goto L4;
                                    if (U8(LAND_HIT) & 0x20) {
                                        I32(SPAWNER + OBJ_X) = I32(obj + OBJ_X);
                                        I32(SPAWNER + OBJ_Y) = I32(obj + OBJ_TOP);
                                        I32(obj + OBJ_AIM_Y) = 7;
                                    } else if (!(U8(obj + OBJ_STATE) & 0x10) && (ASM0(0x072981 /* rand */) & 3 || !(U8(LAND_HIT) & 4))) {
                                        if (U8(LAND_HIT) & 4) {
                                            I32(SPAWNER + OBJ_X) = I32(obj + OBJ_X);
                                            I32(SPAWNER + OBJ_Y) = I32(obj + OBJ_BOTTOM);
                                            I32(obj + OBJ_AIM_Y) = -7;
                                        } else if (U8(LAND_HIT) & 0x18) {
                                            if (!I32(obj + OBJ_AIM_Y))
                                                I32(obj + OBJ_AIM_Y) = -7;
                                            if (U8(LAND_HIT) & 8)
                                                left = I32(obj + OBJ_LEFT);
                                            else
                                                left = I32(obj + OBJ_RIGHT);
                                            I32(SPAWNER + OBJ_X) = left;
                                            I32(SPAWNER + OBJ_Y) = I32(obj + OBJ_Y);
                                            U8(obj + OBJ_FACING) ^= 0x80;
                                        }
                                    } else {
                                        U8(obj + OBJ_STATE) &= ~0x10;
                                        if (U8(LAND_HIT) & 0x18) {
                                            if (U8(obj + OBJ_FACING) & 0x80)
                                                n13 = 8;
                                            else
                                                n13 = -8;
                                            I32(obj + OBJ_SPEED_X) = n13;
                                        }
                                        if (U8(LAND_HIT) & 8)
                                            left2 = I32(obj + OBJ_LEFT);
                                        else {
                                            if (!(U8(LAND_HIT) & 0x10)) {
                                                if (!(U8(LAND_HIT) & 4))
                                                    goto L8;
                                                I32(SPAWNER + OBJ_X) = I32(obj + OBJ_X);
                                                bottom2 = I32(obj + OBJ_BOTTOM);
                                                goto L9;
                                            }
                                            left2 = I32(obj + OBJ_RIGHT);
                                        }
                                        I32(SPAWNER + OBJ_X) = left2;
                                        bottom2 = I32(obj + OBJ_Y);
L9:;
                                        I32(SPAWNER + OBJ_Y) = bottom2;
L8:;
                                        U8(obj + OBJ_STATE) |= 1;
                                        U8(obj + OBJ_STATE + 1) &= ~1;
                                        U16(obj + OBJ_WEAPON) = 11;
                                        I32(obj + OBJ_SPEED_Y) -= 8;
                                    }
                                    U8(SPAWNER + OBJ_FACING) = 0;
                                    I32(SPAWNER + OBJ_AIM_X) = 0;
                                    I32(SPAWNER + OBJ_AIM_Y) = 0;
                                    object_spawn(SPAWNER, 4);
                                    I32(PALETTE_TYPE) = (ASM0(0x072981 /* rand */) & 3) + 2;
                                    for (int32_t j = 0; j < I32(PALETTE_TYPE); j++) {
                                        I32(SPAWNER + OBJ_AIM_X) = (ASM0(0x072981 /* rand */) & 0x1F) - 16;
                                        I32(SPAWNER + OBJ_AIM_Y) = -8;
                                        int32_t random3 = ASM0(0x072981 /* rand */);
                                        I32(SPAWNER + OBJ_FRAME) = EFFECT_FRAMES + (I32(DILOBOSS_SET) + random3 % 3 + 33) * FRAME_SIZE;
                                        object_spawn(SPAWNER, 40);
                                    }
                                    I32(SHAKE) = 15;
                                    n14 = 86;
                                    goto L10;
                                }
                                U16(LAND_HIT) = ASM(0x035F87 /* layer_render */, obj, 1, 3);
                                I32(obj + OBJ_X) += I32(PUSH_X);
                                I32(obj + OBJ_Y) += I32(PUSH_Y);
                                int32_t steps3 = U16(obj + OBJ_STEPS);
                                int32_t n15 = (int16_t)steps3 >> 1;
                                I32(PALETTE_TYPE) = n15;
                                U16(obj + OBJ_STEPS) = steps3 + 1;
                                switch (n15) {
                                case 0:
                                    if (U16(ARMADILLO_ARMOR)) {
                                        n16 = EFFECT_FRAMES + (I32(DILOBOSS_SET) + 11) * FRAME_SIZE;
                                        goto L11;
                                    }
                                    diloboss_set10 = I32(DILOBOSS_SET) + 19;
                                    break;
                                case 1:
                                    if (U16(ARMADILLO_ARMOR))
                                        diloboss_set10 = I32(DILOBOSS_SET) + 7;
                                    else
                                        diloboss_set10 = I32(DILOBOSS_SET) + 20;
                                    break;
                                case 2:
                                    if (U16(ARMADILLO_ARMOR))
                                        diloboss_set10 = I32(DILOBOSS_SET) + 8;
                                    else
                                        diloboss_set10 = I32(DILOBOSS_SET) + 16;
                                    break;
                                default:
                                    if (U16(ARMADILLO_ARMOR))
                                        diloboss_set11 = I32(DILOBOSS_SET) + 9;
                                    else
                                        diloboss_set11 = I32(DILOBOSS_SET) + 17;
                                    object_set_frame(obj, EFFECT_FRAMES + diloboss_set11 * FRAME_SIZE);
                                    if (!(U8(LAND_HIT) & 4))
                                        goto L4;
                                    U8(obj + OBJ_STATE) &= ~0x81;
                                    goto L5;
                                }
                                n16 = EFFECT_FRAMES + diloboss_set10 * FRAME_SIZE;
L11:;
                                object_set_frame(obj, n16);
                            }
                            goto L4;
                        }
                        U16(LAND_HIT) = ASM(0x035F87 /* layer_render */, obj, 1, 1);
                        I32(obj + OBJ_X) += I32(PUSH_X);
                        I32(obj + OBJ_Y) += I32(PUSH_Y);
                        if (U16(ARMADILLO_ARMOR))
                            diloboss_set12 = I32(DILOBOSS_SET) + 11;
                        else
                            diloboss_set12 = I32(DILOBOSS_SET) + 19;
                        object_set_frame(obj, EFFECT_FRAMES + diloboss_set12 * FRAME_SIZE);
                        if (!(U8(LAND_HIT) & 4))
                            goto L4;
                        U8(obj + OBJ_STATE) |= 1;
                        U8(obj + OBJ_STATE + 1) &= ~4;
                        U16(obj + OBJ_WEAPON) = 11;
                        if (U16(ARMADILLO_ARMOR))
                            diloboss_set13 = I32(DILOBOSS_SET) * FRAME_SIZE;
                        else
                            diloboss_set13 = I32(DILOBOSS_SET) * FRAME_SIZE + 0x420;
                        object_set_frame(obj, EFFECT_FRAMES + diloboss_set13);
                        if (ASM0(0x072981 /* rand */) & 1)
                            n11 = 0x8000;
                        else
                            n11 = 0x8001;
L7:;
                        anim_goto(ARMORED_ARMADILLO_SCRIPT, obj, n11);
                        goto L4;
                    }
                    U16(LAND_HIT) = ASM(0x035F87 /* layer_render */, obj, 1, 3);
                    I32(obj + OBJ_X) += I32(PUSH_X);
                    I32(obj + OBJ_Y) += I32(PUSH_Y);
                    if (I32(obj + OBJ_SPEED_Y) >= -1) {
                        if (I32(obj + OBJ_SPEED_Y) >= 2) {
                            if (U16(ARMADILLO_ARMOR))
                                diloboss_set14 = I32(DILOBOSS_SET) + 10;
                            else
                                diloboss_set14 = I32(DILOBOSS_SET) + 18;
                            n17 = EFFECT_FRAMES + diloboss_set14 * FRAME_SIZE;
                            goto L12;
                        }
                        if (U16(ARMADILLO_ARMOR)) {
                            diloboss_set15 = EFFECT_FRAMES;
                            n17 = I32(DILOBOSS_SET) * FRAME_SIZE + 0x2C0;
                            goto L13;
                        }
                        diloboss_set15 = I32(DILOBOSS_SET) + 16;
                    } else {
                        if (U16(ARMADILLO_ARMOR)) {
                            diloboss_set15 = EFFECT_FRAMES;
                            n17 = I32(DILOBOSS_SET) * FRAME_SIZE + 0x318;
                            goto L13;
                        }
                        diloboss_set15 = I32(DILOBOSS_SET) + 17;
                    }
                    diloboss_set15 = diloboss_set15 * FRAME_SIZE;
                    n17 = EFFECT_FRAMES;
L13:;
                    n17 += diloboss_set15;
L12:;
                    object_set_frame(obj, n17);
                    if (!(U8(LAND_HIT) & 4))
                        goto L4;
                    if (U16(ARMADILLO_ARMOR))
                        diloboss_set16 = I32(DILOBOSS_SET) * FRAME_SIZE;
                    else
                        diloboss_set16 = I32(DILOBOSS_SET) * FRAME_SIZE + 0x420;
                    object_set_frame(obj, EFFECT_FRAMES + diloboss_set16);
                    U8(obj + OBJ_STATE) &= ~9;
L5:;
                    U8(obj + OBJ_STATE) |= 1;
                    goto L4;
                }
                if (I16(obj + OBJ_STEPS) >= 8) {
                    if (I16(obj + OBJ_STEPS) >= 12) {
                        if (I16(obj + OBJ_STEPS) < 16) {
                            n18 = I32(DILOBOSS_SET) * FRAME_SIZE + 0x108;
                            diloboss_set17 = EFFECT_FRAMES;
                            goto L14;
                        }
                        if (I16(obj + OBJ_STEPS) >= 48) {
                            n18 = EFFECT_FRAMES;
                            diloboss_set17 = I32(DILOBOSS_SET) * FRAME_SIZE;
                            goto L14;
                        }
                        diloboss_set17 = I32(DILOBOSS_SET) + 4;
                    } else
                        diloboss_set17 = I32(DILOBOSS_SET) + 2;
                    diloboss_set17 = diloboss_set17 * FRAME_SIZE;
                } else
                    diloboss_set17 = I32(DILOBOSS_SET) * FRAME_SIZE;
                n18 = EFFECT_FRAMES;
L14:;
                object_set_frame(obj, diloboss_set17 + n18);
                U16(obj + OBJ_STEPS)++;
                if (I16(obj + OBJ_STEPS) > 63) {
                    U8(obj + OBJ_STATE) &= ~5;
                    U8(obj + OBJ_STATE) |= 1;
                    U16(obj + OBJ_WEAPON) = 11;
                    I32(PLAYER) = 3;
                }
                if (I16(obj + OBJ_HITS) > 32 && I16(obj + OBJ_STEPS) > 7) {
                    U16(obj + OBJ_HITS) = 1;
                    n14 = 30;
                } else {
                    if (I16(obj + OBJ_HITS) >= 32)
                        goto L4;
                    U16(obj + OBJ_HITS)++;
                    n14 = 30;
                }
L10:;
                e_sound_play(n14);
            }
L4:;
            if (I16(obj + OBJ_HITS) <= 32)
                meter_draw(0x12C, 56, I16(obj + OBJ_HITS), 32, BOSS_BAR_FRAME);
            e_object_flash(obj);
            object_hurt_player(obj);
            return;
        }
        if (!(U8(obj + OBJ_FLAGS) & 0x10)) {
            I32(obj + 0xF) = 0;
            U8(obj + OBJ_FLAGS) |= 0x10;
            if (U16(ARMADILLO_ARMOR))
                diloboss_set18 = I32(DILOBOSS_SET) + 11;
            else
                diloboss_set18 = I32(DILOBOSS_SET) + 19;
            object_set_frame(obj, EFFECT_FRAMES + diloboss_set18 * FRAME_SIZE);
            I32(PLAYER) = 18;
            I32(PLAYER + OBJ_ANIM_STEP) = 0;
            U16(X_POSED) = 0;
            int32_t type = I32(obj + OBJ_TYPE);
            I32(PALETTE_TYPE) = type;
            palette_set_band(-1, U16(TYPE_BANDS + 2 + type * 4));
            palette_set_band(-1, U16(TYPE_BANDS + 2 + I32(PALETTE_TYPE) * 4) + 1);
            e_music_set_volume(0, 0x3E8);
            return;
        }
        if (I32(obj + 0xF) < 96) {
            int32_t random4 = ASM0(0x072981 /* rand */) & 0x7F;
            I32(SPAWNER + OBJ_X) = I32(obj + OBJ_X) + random4 - 64;
            int32_t random5 = ASM0(0x072981 /* rand */) & 0x3F;
            I32(SPAWNER + OBJ_Y) = I32(obj + OBJ_Y) + random5 - 32;
            object_spawn(SPAWNER, 0);
            if (I32(obj + 0xF) >= 32) {
                if (I32(obj + 0xF) == 48) {
                    U8(obj + OBJ_FLAGS) &= ~8;
                    I32(obj + 0xF)++;
                    return;
                }
                if (I32(obj + 0xF) < 64) {
                    I32(obj + 0xF)++;
                    return;
                }
                n19 = I32(obj + 0xF) - 64;
            } else
                n19 = 31 - I32(obj + 0xF);
            I32(LIGHT_NEXT) = (n19 >> 1) + 16;
            I32(obj + 0xF)++;
            return;
        }
        I32(LIGHT_NEXT) = 15;
        int32_t k = 0;
        uint32_t part_ = obj;
        while (k < I32(TYPE_SLOTS + I32(obj + OBJ_TYPE) * 4)) {
            U16(part_ + OBJ_FLAGS) = 0;
            U16(part_ + OBJ_STATE) = 0;
            k++;
            part_ += OBJ_SIZE;
        }
        if (I32(STAGE) > 8) {
            I32(I32(STAGE_SCROLL) + 0x1C) = I32(ROOM_RIGHT);
            U16(CAMERA_FREE) = 1;
            U16(CAMERA_FREE_Y) = 1;
            U8(part1 + OBJ_FLAGS) |= 0x10;
            I32(SPRITES_LOADED) = ASM0(I32(STAGE_LOAD_BOSS + I32(STAGE) * 4));
            I32(PLAYER) = 3;
            I32(PLAYER + OBJ_ANIM_STEP) = 0;
            e_music_play(0, 0);
            return;
        }
        U8(STAGES_DONE) |= 8;
        I32(PLAYER) = 14;
    } else {
        int32_t player_x = I32(PLAYER + OBJ_X);
        if (player_x < I32(obj + OBJ_CHECK_LEFT) || player_x > I32(obj + OBJ_CHECK_RIGHT))
            return;
        int32_t player_y = I32(PLAYER + OBJ_Y);
        if (player_y < I32(obj + OBJ_CHECK_TOP) || player_y > I32(obj + OBJ_CHECK_BOTTOM) || U16(CAMERA_SLIDING))
            return;
        if (!(U8(STAGES_DONE) & 8) || I32(STAGE) > 8) {
            int32_t type2 = I32(obj + OBJ_TYPE);
            I32(PALETTE_TYPE) = type2;
            palette_set_band(U16(TYPE_BANDS + type2 * 4), U16(TYPE_BANDS + 2 + type2 * 4));
            int32_t palette_type = I32(PALETTE_TYPE);
            palette_set_band(U16(TYPE_BANDS + palette_type * 4) + 1, U16(TYPE_BANDS + 2 + palette_type * 4) + 1);
            object_reset(obj, obj, 72, EFFECT_FRAMES + (I32(DILOBOSS_SET) + 21) * FRAME_SIZE, 33);
            U8(obj + OBJ_FLAGS) |= 0x8A;
            U16(obj + OBJ_STATE) = 0;
            U8(obj + OBJ_STATE) |= 1;
            U16(obj + OBJ_WEAPON) = 0;
            U16(obj + OBJ_DAMAGE) = 6;
            U16(CAMERA_FREE) = 0;
            U16(CAMERA_FREE_Y) = 0;
            U16(ARMADILLO_ARMOR) = 1;
            U16(ARMADILLO_GUARD) = 0;
            return;
        }
        if (I32(PLAYER) != 3)
            return;
        U16(obj + OBJ_FLAGS) = 0;
        I32(PLAYER) = 9;
    }
    I32(PLAYER + OBJ_ANIM_STEP) = 0;
}

/* a bird on one leg */
void enemy_1B_flammingle(uint32_t obj)
{
    uint32_t part1 = obj + OBJ_SIZE;
    uint32_t part2 = obj + 2 * OBJ_SIZE;
    int32_t steps2 = 0, n = 0, n2 = 0, player_y = 0, player_x2 = 0, n3 = 0;

    if ((uint16_t)object_despawn_off(part1, obj) != 0)
        U8(obj + OBJ_FLAGS) |= 0x40;
    else {
        if (U8(part1 + OBJ_FLAGS) & 0x80) {
            if (I16(part1 + OBJ_HITS) <= 0) {
                drop_random_item(part1);
                object_spawn(part1, 0);
                I32(part1 + OBJ_Y) = I32(part1 + OBJ_BOTTOM) - 12;
                object_spawn(part1, 0);
                int32_t i = 0;
                uint32_t part_ = obj;
                while (i < I32(TYPE_SLOTS + I32(obj + OBJ_TYPE) * 4)) {
                    U16(part_ + OBJ_FLAGS) = 0;
                    U16(part_ + OBJ_STATE) = 0;
                    i++;
                    part_ += OBJ_SIZE;
                }
                U8(obj + OBJ_FLAGS) |= 0x40;
            } else {
                if (U8(part1 + OBJ_STATE) & 1) {
                    if (!(U8(part2 + OBJ_STATE + 1) & 0x10) && I32(PLAYER + OBJ_Y) <= I32(part1 + OBJ_BOTTOM)) {
                        int32_t player_x = I32(PLAYER + OBJ_X);
                        if (player_x >= I32(obj + OBJ_CHECK_LEFT) && player_x <= I32(obj + OBJ_CHECK_RIGHT)) {
                            U8(part1 + OBJ_STATE) &= ~1;
                            anim_goto(FLAMMINGLE_SCRIPT, obj, 0x8001);
                            goto L1;
                        }
                    }
                    U16(part1 + OBJ_STEPS)--;
                    if (I16(part1 + OBJ_STEPS) <= 0) {
                        U8(part1 + OBJ_STATE) &= ~1;
                        I32(obj + OBJ_ANIM_STEP)++;
                    }
                } else if (U8(part1 + OBJ_STATE) & 2) {
                    int32_t steps = U16(obj + OBJ_STEPS);
                    U16(obj + OBJ_STEPS)++;
                    object_set_frame(obj, EFFECT_FRAMES + ((int16_t)steps + I32(TORI_SET) + 4) * FRAME_SIZE);
                    if (I16(obj + OBJ_STEPS) > 2)
                        U8(part1 + OBJ_STATE) &= ~2;
                } else {
                    if (!(U8(part1 + OBJ_STATE) & 4)) {
                        if (U8(part1 + OBJ_STATE) & 8) {
                            if (U8(part2 + OBJ_STATE + 1) & 0x10 || !(U8(part2 + OBJ_FLAGS) & 8)) {
                                U8(part2 + OBJ_FLAGS) |= 8;
                                U8(part2 + OBJ_STATE + 1) &= ~0x10;
                                I32(part2 + OBJ_X) = I32(obj + OBJ_X);
                                I32(part2 + OBJ_Y) = I32(obj + OBJ_Y);
                                U8(part2 + OBJ_FACING) = U8(obj + OBJ_FACING);
                            }
                            if (U8(part2 + OBJ_STEPS) & 4)
                                steps2 = 3 - (int16_t)(uint8_t)(U16(part2 + OBJ_STEPS) & 3);
                            else
                                steps2 = (int16_t)(uint8_t)(U16(part2 + OBJ_STEPS) & 3);
                            object_set_frame(part2, EFFECT_FRAMES + ((steps2 >> 1) + I32(TORI_SET) + 7) * FRAME_SIZE);
                            U16(part2 + OBJ_STEPS)++;
                            if (I16(part2 + OBJ_STEPS) <= 7)
                                goto L1;
                            U8(part1 + OBJ_STATE) &= ~8;
                            U8(part2 + OBJ_FLAGS) &= ~8;
                            goto L1;
                        }
                        if (U8(part1 + OBJ_STATE) & 0x10) {
                            object_set_frame(obj, EFFECT_FRAMES + (I16(obj + OBJ_STEPS) + I32(TORI_SET) + 1) * FRAME_SIZE);
                            U16(obj + OBJ_STEPS)++;
                            if (I16(obj + OBJ_STEPS) <= 2)
                                goto L1;
                            U8(part1 + OBJ_STATE) &= ~0x10;
                            goto L1;
                        }
                        if (U8(part1 + OBJ_STATE) & 0x20) {
                            object_set_frame(obj, EFFECT_FRAMES + (I16(obj + OBJ_STEPS) + I32(TORI_SET) + 1) * FRAME_SIZE);
                            U16(obj + OBJ_STEPS)--;
                            if (I16(obj + OBJ_STEPS) >= 0)
                                goto L1;
                            U8(part1 + OBJ_STATE) &= ~0x20;
                            goto L1;
                        }
                        if (U8(part1 + OBJ_STATE) & 0x40) {
                            U16(part1 + OBJ_STEPS)++;
                            if (I16(part1 + OBJ_STEPS) <= 15) {
                                n = part1;
                                n2 = EFFECT_FRAMES + ((I16(part1 + OBJ_STEPS) >> 1) + I32(TORI_SET) + 10) * FRAME_SIZE;
                                goto L2;
                            }
                            object_set_frame(part1, EFFECT_FRAMES + I32(TORI_SET) * FRAME_SIZE);
                            object_set_frame(obj, EFFECT_FRAMES + (I32(TORI_SET) + 1) * FRAME_SIZE);
                            U8(part1 + OBJ_STATE) &= ~0x40;
                        } else {
                            if (!(U8(part1 + OBJ_STATE + 1) & 0x10)) {
                                e_anim_run(FLAMMINGLE_SCRIPT, obj);
                                int32_t anim_cmd = U16(ANIM_CMD) - 1;
                                if ((uint16_t)anim_cmd > 8)
                                    goto L1;
                                switch ((uint16_t)anim_cmd) {
                                case 0:
                                    U8(part1 + OBJ_STATE) |= 1;
                                    U16(part1 + OBJ_STEPS) = U16(ANIM_PART);
                                    goto L1;
                                case 1:
                                    U8(part1 + OBJ_STATE) |= 2;
                                    goto L3;
                                case 2:
                                    U8(part1 + OBJ_STATE) |= 4;
                                    goto L4;
                                case 3:
                                    U8(part1 + OBJ_STATE) |= 8;
                                    U16(part2 + OBJ_STEPS) = 0;
                                    goto L1;
                                case 4:
                                    U8(part1 + OBJ_STATE) |= 0x10;
                                    goto L3;
                                case 5:
                                    U8(part1 + OBJ_STATE) |= 0x20;
                                    goto L4;
                                case 6:
                                    n2 = EFFECT_FRAMES + (I32(TORI_SET) + 9) * FRAME_SIZE;
                                    goto L5;
                                case 7: {
                                    U8(obj + OBJ_FLAGS) &= ~8;
                                    U8(part2 + OBJ_FLAGS) |= 0x8A;
                                    U8(part2 + OBJ_STATE + 1) |= 0x10;
                                    U16(part2 + OBJ_WEAPON) = 3;
                                    U16(part2 + OBJ_HITS) = 4;
                                    U16(part2 + OBJ_DAMAGE) = 2;
                                    I32(part2 + OBJ_X) = I32(part1 + OBJ_BOXES + 0x10);
                                    I32(part2 + OBJ_Y) = I32(part1 + OBJ_BOXES + 0x14);
                                    U8(part2 + OBJ_FACING) = U8(part1 + OBJ_FACING);
                                    object_set_frame(part2, EFFECT_FRAMES + (I32(TORI_SET) + 18) * FRAME_SIZE);
                                    int32_t size = ASM(0x07376F /* abs_ */, I32(PLAYER + OBJ_Y) - I32(part2 + OBJ_Y));
                                    if ((int32_t)ASM(0x07376F /* abs_ */, I32(PLAYER + OBJ_X) - I32(part2 + OBJ_X)) >= size + size) {
                                        player_y = I32(PLAYER + OBJ_Y);
                                        player_x2 = I32(PLAYER + OBJ_X);
                                    } else {
                                        if (I32(PLAYER + OBJ_X) >= I32(part2 + OBJ_X))
                                            player_x2 = 4;
                                        else
                                            player_x2 = -4;
                                        if (I32(PLAYER + OBJ_Y) >= I32(part2 + OBJ_Y))
                                            player_y = 2;
                                        else
                                            player_y = -2;
                                        player_y += I32(part2 + OBJ_Y);
                                        player_x2 += I32(part2 + OBJ_X);
                                    }
                                    object_aim_at(part2, player_x2, player_y, 4);
                                    U16(part2 + OBJ_STEPS) = 0;
                                    break;
                                }
                                case 8:
                                    U8(obj + OBJ_FLAGS) &= ~8;
                                    break;
                                }
                                U8(part1 + OBJ_STATE) |= 0x40;
                                U16(part1 + OBJ_STEPS) = 0;
                                goto L1;
L4:;
                                U16(obj + OBJ_STEPS) = 2;
                                goto L1;
L3:;
                                U16(obj + OBJ_STEPS) = 0;
                                goto L1;
                            }
                            anim_goto(FLAMMINGLE_SCRIPT, obj, 0x8002);
                            object_set_frame(part1, EFFECT_FRAMES + I32(TORI_SET) * FRAME_SIZE);
                            object_set_frame(obj, EFFECT_FRAMES + (I32(TORI_SET) + 1) * FRAME_SIZE);
                            U8(part1 + OBJ_STATE + 1) &= ~0x10;
                        }
                        U8(obj + OBJ_FLAGS) |= 8;
                        goto L1;
                    }
                    U16(obj + OBJ_STEPS)--;
                    if (I16(obj + OBJ_STEPS) >= 0) {
                        n3 = (I16(obj + OBJ_STEPS) + I32(TORI_SET)) * FRAME_SIZE + 0x160;
                        n2 = EFFECT_FRAMES;
                    } else {
                        U8(part1 + OBJ_STATE) &= ~4;
                        n3 = EFFECT_FRAMES;
                        n2 = I32(TORI_SET) * FRAME_SIZE + 88;
                    }
                    n2 += n3;
L5:;
                    n = obj;
L2:;
                    object_set_frame(n, n2);
                }
L1:;
                object_hurt_player(part1);
            }
        } else if ((uint16_t)spawn_in_view(obj) != 0) {
            I32(PALETTE_TYPE) = I32(obj + OBJ_TYPE);
            palette_set_band(U16(TYPE_BANDS + I32(PALETTE_TYPE) * 4), U16(TYPE_BANDS + 2 + I32(PALETTE_TYPE) * 4));
            object_reset(part1, obj, 27, EFFECT_FRAMES + I32(TORI_SET) * FRAME_SIZE, 8);
            object_reset(obj, obj, 27, EFFECT_FRAMES + (I32(TORI_SET) + 1) * FRAME_SIZE, 0);
            U8(part1 + OBJ_FLAGS) |= 0x8A;
            U16(part1 + OBJ_STATE) = 0;
            U8(obj + OBJ_FLAGS) |= 8;
            U16(obj + OBJ_STATE) = 0;
            U16(part2 + OBJ_FLAGS) = 0;
            U16(part2 + OBJ_STATE) = 0;
            U16(part1 + OBJ_WEAPON) = 3;
            U16(part1 + OBJ_DAMAGE) = 3;
            I32(obj + OBJ_ANIM_STEP) = 0;
        }
        if (U8(part2 + OBJ_STATE + 1) & 0x10) {
            if (I16(part2 + OBJ_HITS) > 0 && (uint16_t)object_despawn_off(part2, 0) == 0) {
                I32(part2 + OBJ_X) += I32(part2 + OBJ_AIM_X);
                I32(part2 + OBJ_Y) += I32(part2 + OBJ_AIM_Y);
                object_step(part2);
                object_set_frame(part2, EFFECT_FRAMES + ((I16(part2 + OBJ_STEPS) >> 1) + I32(TORI_SET) + 18) * FRAME_SIZE);
                U16(part2 + OBJ_STEPS)++;
                if (I16(part2 + OBJ_STEPS) > 5)
                    U16(part2 + OBJ_STEPS) = 0;
                if ((uint16_t)object_hurt_player(part2) != 0)
                    U8(part1 + OBJ_STATE + 1) |= 0x10;
            } else {
                U16(part2 + OBJ_FLAGS) = 0;
                U8(part2 + OBJ_STATE + 1) &= ~0x10;
            }
        }
    }
}

/* an object over another's box */
void rt_55j_box(uint32_t a, uint32_t other)
{
    I32(other + OBJ_TOP) = I32(a + 0x41);
    I32(other + OBJ_BOTTOM) = I32(a + 0x45);
    I32(other + OBJ_LEFT) = I32(a + 0x39);
    I32(other + OBJ_RIGHT) = I32(a + 0x3D);
    I32(other + OBJ_X) = (I32(other + OBJ_LEFT) + I32(other + OBJ_RIGHT)) / 2;
    I32(other + OBJ_Y) = (I32(other + OBJ_TOP) + I32(other + OBJ_BOTTOM)) / 2;
    U8(other + OBJ_FACING) = U8(a + 0x7F);
}

/* stage 8's mid-boss */
#define FRAME 0x58
void enemy_49_rt_55j(uint32_t obj)
{
    uint32_t part1 = obj + OBJ_SIZE;
    uint32_t part2 = obj + 2 * OBJ_SIZE;
    uint32_t part11 = obj + 11 * OBJ_SIZE;
    uint32_t part12 = obj + 12 * OBJ_SIZE;
    uint32_t part13 = obj + 13 * OBJ_SIZE;
    uint32_t at = LOCALS(FRAME);
    memset(M + at, 0, FRAME);
    int32_t n4 = 0, new3 = 0, n6 = 0, n7 = 0, n9 = 0, rt_55j_set = 0, n11 = 0, n13 = 0, n15 = 0;
    int32_t n18 = 0, n20 = 0, n24 = 0;

    I32(at + 0x4C) = part11;
    I32(at + 0x48) = part13;
    int32_t n = part2;
    int32_t n2 = 0;
    for (;;) {
        I32(at + n2) = n;
        if (n2 + 4 == 36)
            break;
        n += OBJ_SIZE;
        n2 += 4;
    }
    I32(PROBE_DY) = -16;
    I32(PROBE_H) = 16;
    I32(PROBE_DX) = -16;
    I32(PROBE_W) = 16;
    if (U8(obj + OBJ_FLAGS) & 0x80) {
        if (I16(obj + OBJ_HITS) <= 0) {
            if (U8(obj + OBJ_FLAGS) & 0x10) {
                if (I32(obj + 0xF) >= 32) {
                    if (U8(UPGRADES) & 4 && !(U8(I32(at + 0x48) + OBJ_STATE) & 0x20)) {
                        if (I16(part12 + OBJ_STEPS) >= 6) {
                            int32_t i = 0;
                            uint32_t part_ = obj;
                            while (i < I32(TYPE_SLOTS + I32(obj + OBJ_TYPE) * 4)) {
                                U16(part_ + OBJ_FLAGS) = 0;
                                U16(part_ + OBJ_STATE) = 0;
                                i++;
                                part_ += OBJ_SIZE;
                            }
                            U16(part12 + OBJ_FLAGS) = 0;
                            U16(part12 + OBJ_STATE) = 0;
                            int32_t stage_scroll = I32(STAGE_SCROLL);
                            I32(stage_scroll + 0x18) = I32(ROOM_LEFT);
                            I32(stage_scroll + 0x1C) = I32(ROOM_RIGHT);
                            U16(CAMERA_FREE) = 1;
                            U16(CAMERA_FREE_Y) = 1;
                        } else {
                            U8(obj + OBJ_FLAGS) &= ~8;
                            I32(obj + 0xF)++;
                            if (!(U8(obj + 0xF) & 0xF)) {
                                int32_t x_ = I32(part12 + OBJ_X);
                                int32_t y = I32(part12 + OBJ_Y);
                                map_set_block(x_, y, 1, U16(RT_55J_BLOCKS + I16(part12 + OBJ_STEPS) * 8));
                                int32_t n3 = U16(RT_55J_BLOCKS + 2 + I16(part12 + OBJ_STEPS) * 8);
                                I32(at + 0x50) = x_ + 16;
                                map_set_block(x_ + 16, y, 1, (uint16_t)n3);
                                map_set_block(x_, y + 16, 1, U16(RT_55J_BLOCKS + 4 + I16(part12 + OBJ_STEPS) * 8));
                                map_set_block(I32(at + 0x50), y + 16, 1, U16(0x2B263A + I16(part12 + OBJ_STEPS) * 8));
                                I32(SPAWNER + OBJ_X) = I32(part12 + OBJ_X) + 16;
                                I32(SPAWNER + OBJ_Y) = I32(part12 + OBJ_Y) + 16;
                                U8(SPAWNER + OBJ_FACING) = 0;
                                object_spawn(part12, 0);
                                int32_t j = 0;
                                do {
                                    I32(SPAWNER + OBJ_AIM_X) = (ASM0(0x072981 /* rand */) & 7) - 4;
                                    I32(SPAWNER + OBJ_AIM_Y) = (ASM0(0x072981 /* rand */) & 7) - 5;
                                    I32(SPAWNER + OBJ_FRAME) = EFFECT_FRAMES + ((j & 3) + I32(BOULDERS_SET) + 1) * FRAME_SIZE;
                                    object_spawn(SPAWNER, 40);
                                    j++;
                                } while (j < 8);
                                I32(part12 + OBJ_Y) += 32;
                                U16(part12 + OBJ_STEPS)++;
                            }
                        }
                    } else {
                        U8(obj + OBJ_FLAGS) &= ~8;
                        if (!(U8(UPGRADES) & 4)) {
                            uint32_t part_n2 = U32(at + 0x48);
                            if (!(U8(part_n2 + OBJ_STATE) & 0x20))
                                U8(part_n2 + OBJ_STATE) |= 0x20;
                        }
                    }
                } else {
                    I32(obj + 0xF)++;
                    if (U8(obj + 0xF) & 1) {
                        int32_t random = ASM0(0x072981 /* rand */) & 0x3F;
                        I32(SPAWNER + OBJ_X) = I32(obj + OBJ_X) + random - 32;
                        int32_t random2 = ASM0(0x072981 /* rand */) & 0x1F;
                        I32(SPAWNER + OBJ_Y) = random2 + I32(obj + OBJ_Y) - 16;
                        obj = SPAWNER;
                        n4 = 0;
                        object_spawn(obj, n4);
                    }
                }
            } else {
                if (U8(part1 + OBJ_STATE) & 4) {
                    U8(part1 + OBJ_STATE) &= ~4;
                    I32(PLAYER) = 3;
                }
                I32(obj + 0xF) = 0;
                U8(obj + OBJ_FLAGS) |= 0x10;
                U16(part12 + OBJ_FLAGS) = 0;
                U16(part12 + OBJ_STATE) = 0;
                I32(part12 + OBJ_X) = I32(obj + OBJ_CHECK_LEFT) - 48;
                I32(part12 + OBJ_Y) = I32(obj + OBJ_CHECK_BOTTOM) - 0xBF;
                U16(part12 + OBJ_STEPS) = 0;
                for (int32_t n5 = 0; n5 != 36; n5 += 4) {
                    uint32_t part_n3 = U32(at + n5);
                    if (U8(part_n3 + OBJ_FLAGS) & 8) {
                        U16(part_n3 + OBJ_FLAGS) = 0;
                        int32_t random3 = ASM0(0x072981 /* rand */) & 7;
                        I32(I32(at + n5) + OBJ_AIM_X) = random3 - 4;
                        int32_t random4 = ASM0(0x072981 /* rand */) & 3;
                        I32(I32(at + n5) + OBJ_AIM_Y) = random4 - 5;
                        object_spawn(I32(at + n5), 40);
                    }
                }
                if (U8(part1 + OBJ_FLAGS) & 8) {
                    U16(part1 + OBJ_FLAGS) = 0;
                    U16(part1 + OBJ_STATE) = 0;
                    I32(part1 + OBJ_AIM_X) = (ASM0(0x072981 /* rand */) & 7) - 4;
                    I32(part1 + OBJ_AIM_Y) = (ASM0(0x072981 /* rand */) & 3) - 5;
                    obj += OBJ_SIZE;
                    n4 = 40;
                    object_spawn(obj, n4);
                }
            }
        } else {
            if (I16(obj + OBJ_HITS) >= 16) {
                if (I16(obj + OBJ_HITS) >= 32)
                    U16(obj + OBJ_STEPS) = 35;
                else
                    U16(obj + OBJ_STEPS)++;
            } else
                U16(obj + OBJ_STEPS) += 4;
            if (I16(obj + OBJ_STEPS) >= 40) {
                U16(obj + OBJ_STEPS) = 0;
                int32_t random5 = ASM0(0x072981 /* rand */);
                switch (random5 % 3) {
                case 0:
                    I32(SPAWNER + OBJ_X) = I32(obj + OBJ_BOXES + 0x10);
                    I32(SPAWNER + OBJ_Y) = I32(obj + OBJ_BOXES + 0x14);
                    if (U8(obj + OBJ_FACING) & 0x80)
                        n6 = 2;
                    else
                        n6 = -2;
                    break;
                case 1:
                    I32(SPAWNER + OBJ_X) = I32(obj + OBJ_BOXES + 0x18);
                    I32(SPAWNER + OBJ_Y) = I32(obj + OBJ_BOXES + 0x1C);
                    if (U8(obj + OBJ_FACING) & 0x80)
                        n7 = -2;
                    else
                        n7 = 2;
                    I32(SPAWNER + OBJ_AIM_X) = n7;
                    I32(SPAWNER + OBJ_AIM_Y) = -5;
                    goto L1;
                case 2:
                    I32(SPAWNER + OBJ_X) = I32(obj + OBJ_BOXES + 0x20);
                    I32(SPAWNER + OBJ_Y) = I32(obj + OBJ_BOXES + 0x24);
                    if (U8(obj + OBJ_FACING) & 0x80)
                        n6 = 1;
                    else
                        n6 = -1;
                    break;
                default:
                    goto L1;
                }
                I32(SPAWNER + OBJ_AIM_X) = n6;
                I32(SPAWNER + OBJ_AIM_Y) = -4;
L1:;
                U8(SPAWNER + OBJ_FACING) = U8(obj + OBJ_FACING);
                object_spawn(SPAWNER, 4);
            }
            e_anim_run(RT_55J_SCRIPT, obj);
            int32_t anim_cmd = U16(ANIM_CMD) - 1;
            if ((uint16_t)anim_cmd <= 13) {
                switch ((uint16_t)anim_cmd) {
                case 0: {
                    if (U16(CAMERA_SLIDING) || U16(CAMERA_SLIDING_Y))
                        goto L2;
                    int32_t stage_scroll2 = I32(STAGE_SCROLL);
                    I32(stage_scroll2 + 0x18) = I32(obj + OBJ_CHECK_LEFT) - 48;
                    I32(stage_scroll2 + 0x1C) = I32(obj + OBJ_CHECK_LEFT) + 0x110;
                    goto L3;
                }
                case 1:
                    if (!(U8(part12 + OBJ_FLAGS) & 0x80) && I16(obj + OBJ_TIMER) > 0) {
                        object_reset(part12, part12, 74, EFFECT_FRAMES + I32(BOULDERS_SET) * FRAME_SIZE, 1);
                        object_set_frame(part12, U32(part12 + OBJ_FRAME));
                        U8(part12 + OBJ_FLAGS) |= 0x88;
                        U8(part12 + OBJ_STATE) &= ~1;
                        I32(part12 + OBJ_SPEED_Y) = 0;
                        I32(part12 + OBJ_SPEED_X) = 0;
                        U16(obj + OBJ_TIMER)--;
                        goto L2;
                    }
                    if (U8(part12 + OBJ_FLAGS) & 0x80)
                        goto L2;
                    U8(obj + OBJ_FLAGS) |= 8;
                    goto L3;
                case 2:
                    U16(LAND_HIT) = ASM(0x035F87 /* layer_render */, obj, 1, 1);
                    I32(obj + OBJ_Y) += I32(PUSH_Y);
                    object_set_frame(obj, EFFECT_FRAMES + (I32(RT_55J_SET) + 8) * FRAME_SIZE);
                    if (!(U8(LAND_HIT) & 4))
                        goto L2;
                    I32(obj + OBJ_ANIM_STEP)++;
                    I32(PLAYER) = 3;
                    I32(SHAKE) = 16;
                    goto L4;
                case 3: {
                    object_face_player(obj);
                    int32_t n8 = I32(PLAYER + OBJ_X) - I32(obj + OBJ_X);
                    if (n8 < 0)
                        n8 = -n8;
                    if (n8 <= 0x6E && (int32_t)(ASM0(0x072981 /* rand */) & 0xFF) >= 0x80)
                        n9 = 0x8003;
                    else
                        n9 = 0x8002;
                    anim_goto(RT_55J_SCRIPT, obj, n9);
                    goto L2;
                }
                case 4:
                    object_face_player(obj);
                    I32(obj + OBJ_AIM_X) = (I32(PLAYER + OBJ_X) - I32(obj + OBJ_X)) / 29;
                    I32(obj + OBJ_SPEED_Y) = -15;
                    goto L2;
                case 5: {
                    I32(PUSH_X) = I32(obj + OBJ_AIM_X);
                    I32(obj + OBJ_SPEED_X) = 0;
                    U16(LAND_HIT) = ASM(0x035F87 /* layer_render */, obj, 1, 1);
                    I32(obj + OBJ_X) += I32(PUSH_X);
                    int32_t push_y = I32(PUSH_Y);
                    I32(obj + OBJ_Y) += push_y;
                    if (push_y > 0)
                        rt_55j_set = I32(RT_55J_SET) + 8;
                    else
                        rt_55j_set = I32(RT_55J_SET) + 7;
                    object_set_frame(obj, EFFECT_FRAMES + rt_55j_set * FRAME_SIZE);
                    if (!(U8(LAND_HIT) & 4))
                        goto L2;
                    object_face_player(obj);
                    I32(SHAKE) = 8;
                    I32(obj + OBJ_ANIM_STEP)++;
                    goto L4;
                }
                case 6: {
                    U16(part1 + OBJ_FLAGS) |= 0x400A;
                    U16(part1 + OBJ_STATE) = 0;
                    I32(part1 + OBJ_X) = I32(obj + OBJ_BOXES + 0x28);
                    I32(part1 + OBJ_Y) = I32(obj + OBJ_BOXES + 0x2C);
                    U8(part1 + OBJ_FACING) = U8(obj + OBJ_FACING);
                    I32(part1 + OBJ_ANIM_STEP) = 0;
                    I32(at + 0x2C) = 0;
                    int32_t n10 = 0;
                    int32_t k = 0;
                    for (;;) {
                        uint32_t part_n4 = U32(at + n10);
                        U8(part_n4 + OBJ_FLAGS) |= 8;
                        I32(I32(at + n10) + OBJ_X) = I32(part1 + OBJ_X);
                        I32(I32(at + n10) + OBJ_Y) = I32(part1 + OBJ_Y);
                        U8(I32(at + n10) + OBJ_FACING) = U8(part1 + OBJ_FACING);
                        I32(at + 0x50) = 12;
                        U16(I32(at + n10) + OBJ_STEPS) = I32(at + 0x2C) % I32(at + 0x50);
                        I32(at + 0x50) = 3;
                        U32(I32(at + n10) + OBJ_FRAME) = EFFECT_FRAMES + (I32(RT_55J_SET) + I32(RT_55J_LINK_FRAMES + k / I32(at + 0x50) * 4) + 17) * FRAME_SIZE;
                        I32(at + 0x2C) += 3;
                        if (k + 1 >= 9)
                            goto L2;
                        n10 += 4;
                        k++;
                    }
                    break;
                }
                case 7: {
                    if (U8(part1 + OBJ_FACING) & 0x80)
                        n11 = -9;
                    else
                        n11 = 9;
                    I32(PUSH_X) = n11;
                    U16(LAND_HIT) = ASM(0x035F87 /* layer_render */, part1, 1, 0);
                    I32(part1 + OBJ_X) += I32(PUSH_X);
                    e_anim_run(RT_55J_SCRIPT2, part1);
                    I32(at + 0x24) = 0;
                    int32_t n12 = 0;
                    for (;;) {
                        uint32_t part_n5 = U32(at + n12);
                        int32_t push_x = I32(PUSH_X);
                        I32(at + 0x50) = 9;
                        I32(part_n5 + OBJ_X) += I32(at + 0x24) * push_x / I32(at + 0x50);
                        uint32_t part_n6 = U32(at + n12);
                        U16(part_n6 + OBJ_STEPS)++;
                        uint32_t part_n7 = U32(at + n12);
                        int32_t steps = U16(part_n7 + OBJ_STEPS);
                        I32(at + 0x54) = 12;
                        U16(part_n7 + OBJ_STEPS) = (int16_t)steps % I16(at + 0x54);
                        uint32_t part_n8 = U32(at + n12);
                        int32_t steps2 = U16(part_n8 + OBJ_STEPS);
                        I32(at + 0x50) = 3;
                        object_set_frame(part_n8, EFFECT_FRAMES + (I32(RT_55J_SET) + I32(RT_55J_LINK_FRAMES + (int16_t)steps2 / I32(at + 0x50) * 4) + 17) * FRAME_SIZE);
                        I32(at + 0x24)++;
                        if (I32(at + 0x24) >= 9)
                            break;
                        n12 += 4;
                    }
                    if ((uint16_t)hitbox_collide(PLAYER, part1) != 0 && !(U8(PLAYER_STATUS) & 0x20) && !(U8(PLAYER + 0x80) & 0x1F)) {
                        I32(PLAYER + OBJ_X) = I32(part1 + OBJ_BOXES + 0x10);
                        I32(PLAYER + OBJ_Y) = I32(part1 + OBJ_BOXES + 0x14);
                        U8(PLAYER + OBJ_FACING) = U8(part1 + OBJ_FACING);
                        I32(PLAYER) = 13;
                        object_set_frame(PLAYER, X_FRAME_81);
                        U8(part1 + OBJ_STATE) |= 4;
                        U32(part1 + OBJ_FRAME) = EFFECT_FRAMES + (I32(RT_55J_SET) + 15) * FRAME_SIZE;
                        n13 = 0x8007;
                    } else {
                        if (!(U8(LAND_HIT) & 0x18))
                            goto L5;
                        if (!(U8(part1 + OBJ_STATE) & 1)) {
                            U8(part1 + OBJ_STATE) |= 2;
                            object_set_frame(part1, EFFECT_FRAMES + (I32(RT_55J_SET) + 13) * FRAME_SIZE);
                        }
                        n13 = 0x8004;
                    }
                    anim_goto(RT_55J_SCRIPT, obj, n13);
L5:;
                    if (!(U8(part1 + OBJ_STATE) & 4) && (uint16_t)object_hurt_player(part1) != 0) {
                        U8(part1 + OBJ_STATE) |= 1;
                        goto L2;
                    }
                    goto L2;
                }
                case 8: {
                    if (U8(part1 + OBJ_STATE) & 2)
                        goto L2;
                    e_anim_run(RT_55J_SCRIPT2, part1);
                    int32_t n14 = 0;
                    for (;;) {
                        uint32_t part_n9 = U32(at + n14);
                        U16(part_n9 + OBJ_STEPS)++;
                        uint32_t part_n10 = U32(at + n14);
                        int32_t steps3 = U16(part_n10 + OBJ_STEPS);
                        I32(at + 0x54) = 12;
                        U16(part_n10 + OBJ_STEPS) = (int16_t)steps3 % I16(at + 0x54);
                        uint32_t part_n11 = U32(at + n14);
                        int32_t steps4 = U16(part_n11 + OBJ_STEPS);
                        I32(at + 0x50) = 3;
                        object_set_frame(part_n11, EFFECT_FRAMES + (I32(RT_55J_SET) + I32(RT_55J_LINK_FRAMES + (int16_t)steps4 / I32(at + 0x50) * 4) + 17) * FRAME_SIZE);
                        if (n14 + 4 == 36)
                            goto L6;
                        n14 += 4;
                    }
                    break;
                }
                case 9: {
                    if (U8(part1 + OBJ_FACING) & 0x80) {
                        I32(PUSH_X) = 9;
                        n15 = I32(obj + OBJ_BOXES + 0x28) - I32(part1 + OBJ_X);
                        if (n15 > 9)
                            goto L7;
                    } else {
                        I32(PUSH_X) = -9;
                        n15 = I32(obj + OBJ_BOXES + 0x28) - I32(part1 + OBJ_X);
                        if (n15 < -9)
                            goto L7;
                    }
                    I32(PUSH_X) = n15;
                    anim_goto(RT_55J_SCRIPT, obj, 0x8006);
L7:;
                    I32(at + 0x44) = 0;
                    I32(at + 0x34) = 8;
                    int32_t n16 = 0;
                    for (;;) {
                        if (U8(part1 + OBJ_STATE) & 2) {
                            uint32_t part_n12 = U32(at + n16);
                            int32_t push_x2 = I32(PUSH_X);
                            I32(at + 0x50) = 9;
                            I32(part_n12 + OBJ_X) -= I32(at + 0x34) * push_x2 / I32(at + 0x50);
                        } else {
                            uint32_t part_n13 = U32(at + n16);
                            int32_t push_x3 = I32(PUSH_X);
                            I32(at + 0x50) = 9;
                            I32(part_n13 + OBJ_X) += I32(at + 0x44) * push_x3 / I32(at + 0x50);
                        }
                        uint32_t part_n14 = U32(at + n16);
                        U16(part_n14 + OBJ_STEPS)++;
                        uint32_t part_n15 = U32(at + n16);
                        int32_t steps5 = U16(part_n15 + OBJ_STEPS);
                        I32(at + 0x54) = 12;
                        U16(part_n15 + OBJ_STEPS) = (int16_t)steps5 % I16(at + 0x54);
                        uint32_t part_n16 = U32(at + n16);
                        int32_t steps6 = U16(part_n16 + OBJ_STEPS);
                        I32(at + 0x50) = 3;
                        object_set_frame(part_n16, EFFECT_FRAMES + (I32(RT_55J_SET) + I32(RT_55J_LINK_FRAMES + (int16_t)steps6 / I32(at + 0x50) * 4) + 17) * FRAME_SIZE);
                        I32(at + 0x34)--;
                        I32(at + 0x44)++;
                        if (I32(at + 0x44) >= 9)
                            break;
                        n16 += 4;
                    }
                    if (U8(part1 + OBJ_STATE) & 2) {
                        I32(obj + OBJ_X) -= I32(PUSH_X);
                        goto L2;
                    }
                    I32(part1 + OBJ_X) += I32(PUSH_X);
                    e_anim_run(RT_55J_SCRIPT2, part1);
                    goto L6;
                }
                case 10: {
                    U16(part1 + OBJ_FLAGS) &= ~0x400A;
                    U8(part1 + OBJ_STATE) &= ~2;
                    int32_t n17 = 0;
                    for (;;) {
                        uint32_t part_n17 = U32(at + n17);
                        U8(part_n17 + OBJ_FLAGS) &= ~8;
                        if (n17 + 4 == 36)
                            goto L2;
                        n17 += 4;
                    }
                    break;
                }
                case 11: {
                    if (U8(part1 + OBJ_FACING) & 0x80)
                        n18 = 9;
                    else
                        n18 = -9;
                    I32(PUSH_X) = n18;
                    int32_t n19 = I32(part1 + OBJ_X) - I32(obj + OBJ_BOXES + 0x28);
                    if (n19 < 0)
                        n19 = -n19;
                    if (n19 <= 9) {
                        if (I32(PUSH_X) >= 0)
                            n20 = I32(obj + OBJ_BOXES + 0x28) - I32(part1 + OBJ_X);
                        else
                            n20 = I32(part1 + OBJ_X) - I32(obj + OBJ_BOXES + 0x28);
                        I32(PUSH_X) = n20;
                        anim_goto(RT_55J_SCRIPT, obj, 0x8008);
                    }
                    I32(part1 + OBJ_X) += I32(PUSH_X);
                    object_set_frame(part1, U32(part1 + OBJ_FRAME));
                    I32(at + 0x40) = 0;
                    int32_t n21 = 0;
                    for (;;) {
                        uint32_t part_n18 = U32(at + n21);
                        int32_t push_x4 = I32(PUSH_X);
                        I32(at + 0x50) = 9;
                        I32(part_n18 + OBJ_X) += I32(at + 0x40) * push_x4 / I32(at + 0x50);
                        uint32_t part_n19 = U32(at + n21);
                        U16(part_n19 + OBJ_STEPS)++;
                        uint32_t part_n20 = U32(at + n21);
                        int32_t steps7 = U16(part_n20 + OBJ_STEPS);
                        I32(at + 0x54) = 12;
                        U16(part_n20 + OBJ_STEPS) = (int16_t)steps7 % I16(at + 0x54);
                        uint32_t part_n21 = U32(at + n21);
                        int32_t steps8 = U16(part_n21 + OBJ_STEPS);
                        I32(at + 0x50) = 3;
                        object_set_frame(part_n21, EFFECT_FRAMES + (I32(RT_55J_SET) + I32(RT_55J_LINK_FRAMES + (int16_t)steps8 / I32(at + 0x50) * 4) + 17) * FRAME_SIZE);
                        I32(at + 0x40)++;
                        if (I32(at + 0x40) >= 9)
                            break;
                        n21 += 4;
                    }
                    I32(PLAYER + OBJ_X) = I32(part1 + OBJ_BOXES + 0x10);
                    I32(PLAYER + OBJ_Y) = I32(part1 + OBJ_BOXES + 0x14);
                    break;
                }
                case 12: {
                    U8(part1 + OBJ_FLAGS) &= ~8;
                    for (int32_t n22 = 0; n22 != 36; n22 += 4) {
                        uint32_t part_n22 = U32(at + n22);
                        U8(part_n22 + OBJ_FLAGS) &= ~8;
                    }
                    I32(PLAYER + OBJ_X) = I32(obj + OBJ_BOXES + 0x28);
                    I32(PLAYER + OBJ_Y) = I32(obj + OBJ_BOXES + 0x2C);
                    U8(PLAYER + OBJ_FACING) = U8(obj + OBJ_FACING) ^ 0x80;
                    break;
                }
                case 13: {
                    U8(part1 + OBJ_FLAGS) |= 8;
                    I32(PLAYER + OBJ_X) = I32(part1 + OBJ_BOXES + 0x10);
                    I32(PLAYER + OBJ_Y) = I32(part1 + OBJ_BOXES + 0x14);
                    U8(PLAYER + OBJ_FACING) = U8(part1 + OBJ_FACING);
                    for (int32_t n23 = 0; n23 != 36; n23 += 4) {
                        uint32_t part_n23 = U32(at + n23);
                        U8(part_n23 + OBJ_FLAGS) |= 8;
                    }
                    if (U8(part1 + OBJ_FACING) & 0x80)
                        n24 = -18;
                    else
                        n24 = 18;
                    I32(PUSH_X) = n24;
                    U16(LAND_HIT) = ASM(0x035F87 /* layer_render */, part1, 1, 0);
                    I32(part1 + OBJ_X) += I32(PUSH_X);
                    object_set_frame(part1, U32(part1 + OBJ_FRAME));
                    I32(at + 0x28) = 0;
                    int32_t n25 = 0;
                    for (;;) {
                        uint32_t part_n24 = U32(at + n25);
                        int32_t push_x5 = I32(PUSH_X);
                        I32(at + 0x50) = 9;
                        I32(part_n24 + OBJ_X) += I32(at + 0x28) * push_x5 / I32(at + 0x50);
                        uint32_t part_n25 = U32(at + n25);
                        U16(part_n25 + OBJ_STEPS)++;
                        uint32_t part_n26 = U32(at + n25);
                        int32_t steps9 = U16(part_n26 + OBJ_STEPS);
                        I32(at + 0x54) = 12;
                        U16(part_n26 + OBJ_STEPS) = (int16_t)steps9 % I16(at + 0x54);
                        uint32_t part_n27 = U32(at + n25);
                        int32_t steps10 = U16(part_n27 + OBJ_STEPS);
                        I32(at + 0x50) = 3;
                        object_set_frame(part_n27, EFFECT_FRAMES + (I32(RT_55J_SET) + I32(RT_55J_LINK_FRAMES + (int16_t)steps10 / I32(at + 0x50) * 4) + 17) * FRAME_SIZE);
                        I32(at + 0x28)++;
                        if (I32(at + 0x28) >= 9)
                            break;
                        n25 += 4;
                    }
                    int32_t hit = ASM(0x035F87 /* layer_render */, PLAYER, 1, 0);
                    U16(LAND_HIT) |= hit;
                    I32(PLAYER + OBJ_X) += I32(PUSH_X);
                    object_set_frame(PLAYER, I32(PLAYER + OBJ_FRAME));
                    if (!(U8(LAND_HIT) & 0x18))
                        goto L2;
                    U8(part1 + OBJ_STATE) &= ~4;
                    I32(PLAYER) = 3;
                    anim_goto(RT_55J_SCRIPT, obj, 0x8005);
                    object_hurt_player(part1);
                    goto L8;
                }
                }
                object_set_frame(PLAYER, I32(PLAYER + OBJ_FRAME));
                goto L2;
L6:;
                object_hurt_player(part1);
                goto L8;
L4:;
                e_sound_play(0x71);
L8:;
                goto L2;
L3:;
                I32(obj + OBJ_ANIM_STEP)++;
            }
L2:;
            object_set_frame(obj, U32(obj + OBJ_FRAME));
            object_set_frame(part1, U32(part1 + OBJ_FRAME));
            rt_55j_box(obj, I32(at + 0x4C));
            e_object_flash(obj);
            if (!(U8(part1 + OBJ_STATE) & 4)) {
                object_hurt_player(obj);
                object_hurt_player(I32(at + 0x4C));
            }
        }
    } else {
        int32_t player_x = I32(PLAYER + OBJ_X);
        if (player_x >= I32(obj + OBJ_CHECK_LEFT) && player_x <= I32(obj + OBJ_CHECK_RIGHT) && I32(PLAYER + OBJ_Y) <= I32(obj + OBJ_CHECK_BOTTOM)) {
            int32_t type = I32(obj + OBJ_TYPE);
            I32(PALETTE_TYPE) = type;
            palette_set_band(U16(TYPE_BANDS + type * 4), U16(TYPE_BANDS + 2 + type * 4));
            object_reset(obj, obj, 73, EFFECT_FRAMES + (I32(RT_55J_SET) + 8) * FRAME_SIZE, 64);
            U8(obj + OBJ_FLAGS) |= 0x82;
            U16(obj + OBJ_WEAPON) = 6;
            U16(obj + OBJ_DAMAGE) = 2;
            I32(obj + OBJ_SPEED_X) = 0;
            I32(obj + OBJ_SPEED_Y) = 0;
            U16(obj + OBJ_STEPS) = 0;
            U16(obj + OBJ_TIMER) = 6;
            I32(obj + 0xF) = 60;
            uint32_t part_n28 = U32(at + 0x4C);
            U8(part_n28 + OBJ_FLAGS) |= 2;
            U16(part_n28 + OBJ_WEAPON) = 0;
            U16(part_n28 + OBJ_HITS) = 1;
            U16(part_n28 + OBJ_DAMAGE) = 2;
            U16(part1 + OBJ_WEAPON) = 0;
            U16(part1 + OBJ_DAMAGE) = 2;
            U16(part12 + OBJ_STEPS) = 0;
            uint32_t part_n29 = U32(at + 0x48);
            U8(part_n29 + OBJ_STATE) &= ~0x20;
            I32(PLAYER) = 18;
            U16(CAMERA_SLIDING) = 1;
            I32(CAMERA_TARGET_X) = I32(obj + OBJ_CHECK_LEFT) - 48;
            U16(CAMERA_SLIDING_Y) = 1;
            I32(CAMERA_TARGET_Y) = I32(obj + OBJ_CHECK_TOP);
            U16(CAMERA_FREE) = 0;
            U16(CAMERA_FREE_Y) = 0;
            int32_t camera_target_x = I32(CAMERA_TARGET_X);
            I32(at + 0x38) = camera_target_x;
            int32_t check_bottom = I32(obj + OBJ_CHECK_BOTTOM);
            I32(at + 0x30) = camera_target_x + 16;
            I32(at + 0x3C) = check_bottom - 0xAF;
            check_bottom -= 0xBF;
            int32_t n26 = 0;
            for (;;) {
                U16(RT_55J_BLOCKS + n26) = map_get_block(I32(at + 0x38), check_bottom, 1);
                U16(RT_55J_BLOCKS + 2 + n26) = map_get_block(I32(at + 0x30), check_bottom, 1);
                U16(RT_55J_BLOCKS + 4 + n26) = map_get_block(I32(at + 0x38), I32(at + 0x3C), 1);
                U16(0x2B263A + n26) = map_get_block(I32(at + 0x30), I32(at + 0x3C), 1);
                I32(at + 0x3C) += 32;
                if (n26 + 8 == 48)
                    break;
                check_bottom += 32;
                n26 += 8;
            }
            int32_t type2 = I32(part12 + OBJ_TYPE);
            I32(PALETTE_TYPE) = type2;
            palette_set_band(U16(TYPE_BANDS + type2 * 4), U16(TYPE_BANDS + 2 + type2 * 4));
            U8(part12 + OBJ_SPAWN_X) &= 0xF0;
            U8(part12 + OBJ_SPAWN_Y) &= 0xF0;
            U8(GAME_FLAGS) |= 0x10;
        }
    }
    FREE(FRAME);
}
#undef FRAME

/* the blocks that fall with RT-55J: bounce once, then are the map's */
void enemy_4A_rt_55j_block(uint32_t obj)
{
    if (U8(obj + OBJ_FLAGS) & 0x80) {
        I32(PROBE_W) = 12;
        U16(LAND_HIT) = ASM(0x035F87 /* layer_render */, obj, 1, 1);
        I32(obj + OBJ_Y) += I32(PUSH_Y);
        object_set_frame(obj, U32(obj + OBJ_FRAME));
        if (U8(LAND_HIT) & 4) {
            if (U8(obj + OBJ_STATE) & 1) {
                U8(obj + OBJ_FLAGS) &= ~0x88;
                map_copy_area(I32(obj + OBJ_CHECK_LEFT), I32(obj + OBJ_CHECK_TOP), 2, 2, I32(obj + OBJ_X), I32(obj + OBJ_Y), 1);
            } else {
                U8(obj + OBJ_STATE) |= 1;
                I32(obj + OBJ_SPEED_Y) = -5;
                I32(SHAKE) = 16;
                e_sound_play(0x71);
            }
        }
    }
}

/* Zero's charging sound, on and on */
void zero_sound_next(uint32_t a)
{
    if (U16(SOUND_EFFECTS_ON) && I32(ZERO_SAMPLE) < 8)
        e_sound_replay(a, 21, 0x5A5E9);
    else
        I32(ZERO_SAMPLE) = 8;
}

/* Zero saves X, at the end of the intro */
void enemy_18_zero_intro(uint32_t obj)
{
    uint32_t part1 = obj + OBJ_SIZE;
    uint32_t part2 = obj + 2 * OBJ_SIZE;
    uint32_t part3 = obj + 3 * OBJ_SIZE;
    int32_t n = 0, n2 = 0, zero_set = 0;

    if (U8(part1 + OBJ_FLAGS) & 0x80) {
        if (U8(part1 + OBJ_STATE) & 1) {
            if (!(U8(part2 + OBJ_FLAGS) & 8)) {
                U8(part2 + OBJ_FLAGS) |= 8;
                I32(part2 + OBJ_X) = I32(part1 + OBJ_X);
                I32(part2 + OBJ_Y) = I32(part1 + OBJ_Y);
                U8(part2 + OBJ_FACING) = U8(part1 + OBJ_FACING);
            }
            U16(ZERO_CHARGING) = 1;
            object_set_frame(part1, EFFECT_FRAMES + (I16(part2 + OBJ_STEPS) + I32(ZERO_SET) + 9) * FRAME_SIZE);
            object_set_frame(part2, EFFECT_FRAMES + (I16(part2 + OBJ_STEPS) + I32(ZERO_SET) + 34) * FRAME_SIZE);
            U16(part2 + OBJ_STEPS)++;
            if (I16(part2 + OBJ_STEPS) > 2) {
                U8(part1 + OBJ_STATE) &= ~1;
                U8(part2 + OBJ_FLAGS) &= ~8;
            }
        } else {
            if (!(U8(part1 + OBJ_STATE) & 4)) {
                if (!(U8(part1 + OBJ_STATE) & 2)) {
                    e_anim_run(ZERO_INTRO_SCRIPT, obj);
                    int32_t anim_cmd = U16(ANIM_CMD) - 1;
                    if ((uint16_t)anim_cmd > 15)
                        goto L1;
                    switch ((uint16_t)anim_cmd) {
                    case 0:
                        U8(part1 + OBJ_STATE) |= 2;
                        goto L1;
                    case 1:
                        if (U16(ANIM_PART) == 8 && U8(obj + 0x80) & 2) {
                            U8(obj + 0x80) &= ~2;
                            I32(obj + OBJ_ANIM_STEP)++;
                        }
                        U8(part1 + OBJ_STATE) |= 1;
                        U16(part2 + OBJ_STEPS) = 0;
                        goto L1;
                    case 2:
                        U8(part1 + OBJ_STATE) |= 4;
                        goto L1;
                    case 3:
                        if (!(U8(obj + OBJ_STATE) & 8))
                            goto L1;
                        U8(obj + OBJ_STATE) &= ~8;
                        n = 24;
                        goto L2;
                    case 4:
                        U16(CAMERA_SLIDING) = 1;
                        I32(CAMERA_TARGET_X) = I32(part1 + OBJ_X) - 0xA0;
                        goto L1;
                    case 5: {
                        int32_t camera_sliding = U16(CAMERA_SLIDING);
                        if ((uint16_t)camera_sliding != 0)
                            goto L1;
                        break;
                    }
                    case 6:
                        U8(obj + 0x80) |= 1;
                        goto L1;
                    case 7:
                        goto L1;
                    case 8:
                        n2 = EFFECT_FRAMES + (I32(ZERO_SET) + 12) * FRAME_SIZE;
                        goto L3;
                    case 9:
                        U16(part1 + OBJ_STEPS) = U16(ANIM_PART);
                        object_set_frame(part1, EFFECT_FRAMES + (I32(ZERO_SET) + 4) * FRAME_SIZE);
                        e_music_play(6, 0);
                        goto L4;
                    case 10: {
                        int32_t steps = U16(part1 + OBJ_STEPS);
                        U16(part1 + OBJ_STEPS) = steps - 1;
                        if ((uint16_t)steps != 0)
                            goto L1;
                        break;
                    }
                    case 11:
                        U8(part1 + OBJ_FACING) ^= 0x80;
                        object_set_frame(part1, U32(part1 + OBJ_FRAME));
                        I32(PLAYER + OBJ_ANIM_STEP)++;
                        goto L1;
                    case 12:
                        if (!(U8(PLAYER_HIT_SIDE) & 2))
                            goto L1;
                        U8(PLAYER_HIT_SIDE) &= ~2;
                        break;
                    case 13: {
                        uint32_t said = ASM(0x015248 /* dialog_run */, I16(ANIM_PART), U16(ANIM_FRAME));
                        if ((said >> 8) & 0x40)
                            object_set_frame(part1, EFFECT_FRAMES + ((said & 0x3FFF) + I32(ZERO_SET) + 4) * FRAME_SIZE);
                        if (!((said >> 8) & 0x80))
                            goto L1;
                        n = 29;
                        goto L2;
                    }
                    case 14:
                        I32(part1 + OBJ_Y) -= 16;
                        object_set_frame(part1, U32(part1 + OBJ_FRAME));
                        if (I32(part1 + OBJ_Y) >= I32(CAMERA_Y))
                            goto L1;
                        I32(obj + OBJ_ANIM_STEP)++;
                        U8(part1 + OBJ_FLAGS) &= ~8;
                        goto L1;
                    case 15:
                        I32(PLAYER) = 9;
                        U8(obj + OBJ_FLAGS) &= ~0xC0;
                        goto L1;
                    }
                    I32(obj + OBJ_ANIM_STEP)++;
                    goto L1;
L2:;
                    I32(obj + OBJ_ANIM_STEP)++;
                    goto L5;
                }
                I32(part1 + OBJ_X) += I32(part1 + OBJ_AIM_X);
                object_set_frame(part1, EFFECT_FRAMES + (I32(ZERO_SET) + 13) * FRAME_SIZE);
                int32_t steps2 = U16(part1 + OBJ_STEPS);
                U16(part1 + OBJ_STEPS) = steps2 - 1;
                if ((uint16_t)steps2 != 0) {
                    if (U8(part1 + OBJ_STEPS) & 2) {
                        U8(part2 + OBJ_FLAGS) &= ~8;
                        object_spawn_at(part2, part1, 0, 0, EFFECT_FRAMES + (I32(ZERO_SET) + 29) * FRAME_SIZE);
                        U8(obj + OBJ_FLAGS) |= 8;
                        zero_set = I32(ZERO_SET) + 27;
                    } else {
                        U8(part2 + OBJ_FLAGS) |= 8;
                        object_spawn_at(part2, part1, 0, 0, EFFECT_FRAMES + (I32(ZERO_SET) + 29) * FRAME_SIZE);
                        U8(obj + OBJ_FLAGS) |= 8;
                        zero_set = I32(ZERO_SET) + 28;
                    }
                    object_spawn_at(obj, part1, 0, 0, EFFECT_FRAMES + zero_set * FRAME_SIZE);
                    goto L1;
                }
                U8(part1 + OBJ_STATE) &= ~2;
                U8(obj + OBJ_FLAGS) &= ~8;
                U8(part2 + OBJ_FLAGS) &= ~8;
                n2 = EFFECT_FRAMES + (I32(ZERO_SET) + 4) * FRAME_SIZE;
L3:;
                object_set_frame(part1, n2);
L4:;
                goto L1;
            }
            U8(part1 + OBJ_STATE) &= ~4;
            I32(part3 + OBJ_TYPE) = 25;
            I32(part3 + OBJ_SPAWN_X) = I32(part1 + OBJ_X);
            I32(part3 + OBJ_SPAWN_Y) = I32(part1 + OBJ_Y);
            U8(part3 + OBJ_SPAWN_FACING) = U8(part1 + OBJ_FACING);
            U8(part3 + OBJ_FLAGS) |= 0x40;
            U16(ZERO_CHARGING) = 0;
            n = 2;
L5:;
            e_sound_play(n);
        }
    } else {
        I32(PALETTE_TYPE) = I32(obj + OBJ_TYPE);
        palette_set_band(U16(TYPE_BANDS + I32(PALETTE_TYPE) * 4), U16(TYPE_BANDS + 2 + I32(PALETTE_TYPE) * 4));
        U8(part1 + OBJ_FLAGS) |= 0x88;
        object_reset(part1, obj, 24, EFFECT_FRAMES + (I32(ZERO_SET) + 4) * FRAME_SIZE, 0);
        U16(ZERO_CHARGING) = 0;
    }
L1:;
    if (U16(ZERO_CHARGING) && I32(ZERO_SAMPLE) >= 8)
        I32(ZERO_SAMPLE) = e_sound_play_then(20, 0x5A5E9);
    else if (!U16(ZERO_CHARGING) && I32(ZERO_SAMPLE) < 8)
        I32(ZERO_SAMPLE) = 8;
}

/* Zero's shot: 20 pixels a frame, hits enemies */
void enemy_19_zero_shot(uint32_t obj)
{
    I32(PUSH_X) = 0;
    I32(PUSH_Y) = 0;
    if (U8(obj + OBJ_FLAGS) & 0x80) {
        if (U8(obj + OBJ_FLAGS) & 0x10) {
            if (I16(obj + OBJ_STEPS) >= 4)
                U8(obj + OBJ_FLAGS) &= 0x27;
            else {
                U32(obj + OBJ_FRAME) = (I16(obj + OBJ_STEPS) >> 1) * FRAME_SIZE + 0x288790;
                U16(obj + OBJ_STEPS)++;
            }
        } else {
            I32(PUSH_X) = (int8_t)(U8(obj + OBJ_FACING) | 1);
            if (I16(obj + OBJ_STEPS) >= 0 && I16(obj + OBJ_STEPS) <= 3) {
                U32(obj + OBJ_FRAME) = I16(obj + OBJ_STEPS) * FRAME_SIZE + 0x288790;
                U16(obj + OBJ_STEPS)++;
            } else {
                int32_t timer = U16(obj + OBJ_TIMER);
                U16(obj + OBJ_TIMER) = timer + 1;
                U32(obj + OBJ_FRAME) = FX_FRAME_16 + (int16_t)timer * FRAME_SIZE;
                if (I16(obj + OBJ_TIMER) > 2)
                    U16(obj + OBJ_TIMER) = 0;
            }
            for (int32_t i = 0; i < 20; i++) {
                int32_t push_x = I32(PUSH_X);
                I32(obj + OBJ_LEFT) += push_x;
                I32(obj + OBJ_X) += push_x;
                I32(obj + OBJ_RIGHT) += push_x;
                I32(obj + OBJ_BOXES) += push_x;
                I32(obj + OBJ_BOXES + 0x4) += push_x;
                int32_t j = 0;
                int32_t n = 0;
                while (j < I32(ENEMY_COUNT)) {
                    if (U8(ENEMIES + OBJ_FLAGS + n) & 2 && I16(ENEMIES + OBJ_HITS + n) > 0 && (uint16_t)hitbox_collide(obj, ENEMIES + n) != 0) {
                        U8(ENEMIES + OBJ_FLAGS2 + n) |= 2;
                        object_spawn(obj, 8);
                        if (!(U8(ENEMIES + OBJ_FLAGS2 + n) & 1))
                            U16(ENEMIES + OBJ_HITS + n) -= U16(obj + OBJ_DAMAGE);
                        U8(obj + OBJ_FLAGS) |= 0x10;
                        U16(obj + OBJ_STEPS) = 0;
                        i = 20;
                        break;
                    }
                    j++;
                    n += OBJ_SIZE;
                }
            }
        }
    } else {
        U8(obj + OBJ_FLAGS) |= 0x88;
        I32(obj + OBJ_X) = I32(obj + OBJ_SPAWN_X);
        I32(obj + OBJ_Y) = I32(obj + OBJ_SPAWN_Y);
        U8(obj + OBJ_FACING) = U8(obj + OBJ_SPAWN_FACING);
        U16(obj + OBJ_TIMER) = 0;
        U16(obj + OBJ_STEPS) = 0;
        U16(obj + OBJ_DAMAGE) = 2;
        object_set_frame(obj, FX_FRAME_16);
    }
}

/* a bat that hangs until X is near */
void enemy_29_batton(uint32_t obj)
{
    if ((uint16_t)object_despawn_off(obj, obj) != 0)
        U8(obj + OBJ_FLAGS) |= 0x40;
    else if (U8(obj + OBJ_FLAGS) & 0x80) {
        if (I16(obj + OBJ_HITS) <= 0) {
            object_spawn(obj, 0);
            drop_random_item(obj);
            U8(obj + OBJ_FLAGS) &= ~0x8A;
            U16(obj + OBJ_STATE) = 0;
        } else {
            if (U8(obj + OBJ_STATE) & 1) {
                I32(obj + OBJ_X) += I32(obj + OBJ_AIM_X);
                I32(obj + OBJ_Y) += I32(obj + OBJ_AIM_Y);
                object_step(obj);
                if (!U16(obj + OBJ_TIMER))
                    object_aim_at(obj, I32(PLAYER + OBJ_X), I32(PLAYER + OBJ_Y) - 12, 1);
            } else if (U8(obj + OBJ_STATE) & 2) {
                I32(PUSH_X) = 0;
                I32(PUSH_Y) = -4;
                I32(PROBE_DX) = -16;
                I32(PROBE_W) = 6;
                if (ASM(0x035F87 /* layer_render */, obj, 1, 0) & 0x20) {
                    U8(obj + OBJ_STATE) &= ~2;
                    I32(obj + OBJ_ANIM_STEP)++;
                }
                I32(obj + OBJ_X) += I32(PUSH_X);
                I32(obj + OBJ_Y) += I32(PUSH_Y);
                if (!(U8(obj + OBJ_FLAGS) & 8))
                    U8(obj + OBJ_FLAGS) &= ~0x8A;
            } else {
                e_anim_run(BATTON_SCRIPT, obj);
                int32_t anim_cmd = U16(ANIM_CMD);
                switch ((uint16_t)anim_cmd) {
                case 0:
                    break;
                case 1:
                    U8(obj + OBJ_STATE) |= 1;
                    object_aim_at(obj, I32(PLAYER + OBJ_X), I32(PLAYER + OBJ_Y) - 12, 1);
                    U16(obj + OBJ_TIMER) = 0;
                    break;
                case 2:
                    U8(obj + OBJ_STATE) |= 2;
                    break;
                case 3:
                    I32(obj + OBJ_Y) -= 4;
                    break;
                }
            }
            if (U8(obj + OBJ_STATE) & 7) {
                object_set_frame(obj, EFFECT_FRAMES + (I32(MECHBAT_SET) + I32(BATTON_WINGS + (I16(obj + OBJ_TIMER) >> 1) * 4) + 5) * FRAME_SIZE);
                if (!U16(obj + OBJ_TIMER))
                    object_spawn(obj, 24);
                U16(obj + OBJ_TIMER)++;
                if (I16(obj + OBJ_TIMER) >= 12)
                    U16(obj + OBJ_TIMER) = 0;
            }
            int32_t x_ = I32(obj + OBJ_X);
            if (x_ >= I32(obj + OBJ_CHECK_LEFT) && x_ <= I32(obj + OBJ_CHECK_RIGHT)) {
                int32_t y = I32(obj + OBJ_Y);
                if (y >= I32(obj + OBJ_CHECK_TOP) && y <= I32(obj + OBJ_CHECK_BOTTOM)) {
                    if ((uint16_t)object_hurt_player(obj) != 0 && U8(obj + OBJ_STATE) & 1) {
                        U8(obj + OBJ_STATE) &= ~1;
                        I32(obj + OBJ_ANIM_STEP)++;
                        return;
                    }
                    return;
                }
            }
            U8(obj + OBJ_STATE) &= ~3;
            anim_goto(BATTON_SCRIPT, obj, 0x8001);
        }
    } else if ((uint16_t)spawn_in_view(obj) != 0) {
        int32_t type = I32(obj + OBJ_TYPE);
        I32(PALETTE_TYPE) = type;
        palette_set_band(U16(TYPE_BANDS + type * 4), U16(TYPE_BANDS + 2 + type * 4));
        object_reset(obj, obj, 41, EFFECT_FRAMES + I32(MECHBAT_SET) * FRAME_SIZE, 2);
        U16(obj + OBJ_STATE) = 0;
        U8(obj + OBJ_FLAGS2) = 0;
        U8(obj + OBJ_FLAGS) &= 0x40;
        U8(obj + OBJ_FLAGS) |= 0x8A;
        U16(obj + OBJ_WEAPON) = 1;
        U16(obj + OBJ_DAMAGE) = 1;
        I32(obj + OBJ_ANIM_STEP) = 0;
    }
}

/* goes up and down a ladder */
void enemy_38_ladder_yadder(uint32_t obj)
{
    int32_t hurt = 0;

    if ((uint16_t)object_despawn_off(obj, obj) != 0)
        U8(obj + OBJ_FLAGS) |= 0x40;
    else if (U8(obj + OBJ_FLAGS) & 0x80) {
        if (I16(obj + OBJ_HITS) <= 0) {
            object_spawn(obj, 0);
            drop_random_item(obj);
            U8(obj + OBJ_FLAGS) &= ~0x8A;
        } else {
            e_anim_run(YADDER_SCRIPT, obj);
            if (U16(ANIM_CMD) != 1)
                object_hurt_player(obj);
            else {
                if (U8(obj + OBJ_STATE) & 1)
                    I32(obj + OBJ_Y) -= 2;
                else
                    I32(obj + OBJ_Y) += 2;
                if (U8(obj + OBJ_STATE) & 1 && I32(obj + OBJ_TOP) <= I32(obj + OBJ_CHECK_TOP)) {
                    anim_goto(YADDER_SCRIPT, obj, 0x8001);
                    U8(obj + OBJ_STATE) &= ~1;
                } else if (!(U8(obj + OBJ_STATE) & 1) && I32(obj + OBJ_BOTTOM) >= I32(obj + OBJ_CHECK_BOTTOM)) {
                    anim_goto(YADDER_SCRIPT, obj, 0x8001);
                    U8(obj + OBJ_STATE) |= 1;
                } else if (!(ASM0(0x072981 /* rand */) & 0x1F))
                    anim_goto(YADDER_SCRIPT, obj, 0x8001);
                object_set_frame(obj, U32(obj + OBJ_FRAME));
                object_hurt_player(obj);
            }
        }
    } else if ((uint16_t)spawn_in_view(obj) != 0) {
        int32_t type = I32(obj + OBJ_TYPE);
        I32(PALETTE_TYPE) = type;
        palette_set_band(U16(TYPE_BANDS + type * 4), U16(TYPE_BANDS + 2 + type * 4));
        object_reset(obj, obj, 56, EFFECT_FRAMES + I32(YADDAR_SET) * FRAME_SIZE, 3);
        U8(obj + OBJ_FLAGS) |= 0x8A;
        U8(obj + OBJ_STATE) |= 1;
        U16(obj + OBJ_WEAPON) = 3;
        U16(obj + OBJ_DAMAGE) = 2;
    }
}

/* a snowball that grows as it rolls */
void enemy_2B_snowball(uint32_t obj)
{
    int32_t n = 0, n2 = 0, n3 = 0, n4 = 0, n5 = 0, n6 = 0, hurt = 0;

    if (U8(obj + OBJ_FLAGS) & 0x80) {
        if (I16(obj + OBJ_HITS) <= 0) {
            object_spawn(obj, 0);
            drop_random_item(obj);
            U8(obj + OBJ_FLAGS) &= ~0x8A;
        } else if (U8(obj + OBJ_STATE) & 3) {
            if (U8(obj + OBJ_FACING) & 0x80)
                n = -1;
            else
                n = 1;
            I32(PUSH_X) = n;
            I32(PUSH_Y) = 0;
            I32(PROBE_DY) = -4;
            I32(PROBE_H) = 4;
            I32(PROBE_DX) = -6;
            I32(PROBE_W) = 4;
            int32_t hit = ASM(0x035F87 /* layer_render */, obj, 1, 1);
            I32(obj + OBJ_X) += I32(PUSH_X);
            I32(obj + OBJ_Y) += I32(PUSH_Y);
            object_set_frame(obj, EFFECT_FRAMES + ((((int16_t)(uint8_t)(U16(obj + OBJ_TIMER) & 7) | ((int16_t)(uint8_t)(U16(obj + OBJ_TIMER) & 0x30) >> 1)) >> 1) + I32(SNOWBALL_SET)) * FRAME_SIZE);
            if (!(U8(obj + OBJ_TIMER) & 7) && hit & 4)
                object_spawn(obj, 25);
            U16(obj + OBJ_TIMER)++;
            if (I16(obj + OBJ_TIMER) >= 16) {
                if (I16(obj + OBJ_TIMER) >= 32) {
                    if (I16(obj + OBJ_TIMER) >= 48)
                        U16(obj + OBJ_TIMER) = 32;
                    else
                        U16(obj + OBJ_DAMAGE) = 3;
                } else
                    U16(obj + OBJ_DAMAGE) = 2;
            } else
                U16(obj + OBJ_DAMAGE) = 1;
            if (!(U8(obj + OBJ_FRAC_X + 2) & 4) && hit & 4 && U8(obj + OBJ_STATE) & 1) {
                U8(obj + OBJ_STATE) &= ~3;
                U8(obj + OBJ_STATE) |= 2;
                I32(obj + OBJ_SPEED_Y) = -6;
            } else if (U8(obj + OBJ_STATE) & 2 && hit & 4) {
                U8(obj + OBJ_STATE) &= ~3;
                U8(obj + OBJ_STATE) |= 1;
                I32(obj + OBJ_ANIM_STEP)++;
            }
            U8(obj + OBJ_FRAC_X + 2) = hit;
            if (hit & 0x18) {
                U32(obj + OBJ_FRAME) = EFFECT_FRAMES + (I32(SNOWBALL_SET) + 13) * FRAME_SIZE;
                if (U8(obj + OBJ_FACING) & 0x80)
                    n2 = 4;
                else
                    n2 = -4;
                I32(obj + OBJ_AIM_X) = n2;
                I32(obj + OBJ_AIM_Y) = -2;
                object_spawn(obj, 26);
                U32(obj + OBJ_FRAME) = EFFECT_FRAMES + (I32(SNOWBALL_SET) + 14) * FRAME_SIZE;
                if (U8(obj + OBJ_FACING) & 0x80)
                    n3 = 6;
                else
                    n3 = -6;
                I32(obj + OBJ_AIM_X) = n3;
                I32(obj + OBJ_AIM_Y) = -2;
                object_spawn(obj, 26);
                U32(obj + OBJ_FRAME) = EFFECT_FRAMES + (I32(SNOWBALL_SET) + 14) * FRAME_SIZE;
                if (U8(obj + OBJ_FACING) & 0x80)
                    n4 = 2;
                else
                    n4 = -2;
                I32(obj + OBJ_AIM_X) = n4;
                I32(obj + OBJ_AIM_Y) = -6;
                object_spawn(obj, 26);
                U32(obj + OBJ_FRAME) = EFFECT_FRAMES + (I32(SNOWBALL_SET) + 15) * FRAME_SIZE;
                if (U8(obj + OBJ_FACING) & 0x80)
                    n5 = 8;
                else
                    n5 = -8;
                I32(obj + OBJ_AIM_X) = n5;
                I32(obj + OBJ_AIM_Y) = 0;
                object_spawn(obj, 26);
                U32(obj + OBJ_FRAME) = EFFECT_FRAMES + (I32(SNOWBALL_SET) + 15) * FRAME_SIZE;
                if (U8(obj + OBJ_FACING) & 0x80)
                    n6 = 1;
                else
                    n6 = -1;
                I32(obj + OBJ_AIM_X) = n6;
                I32(obj + OBJ_AIM_Y) = -10;
                object_spawn(obj, 26);
                U8(obj + OBJ_FLAGS) &= ~0x8A;
                e_sound_play(78);
                object_hurt_player(obj);
            } else
                object_hurt_player(obj);
        } else {
            e_anim_run(SNOWBALL_SCRIPT, obj);
            if (U16(ANIM_CMD) != 1)
                object_hurt_player(obj);
            else {
                U8(obj + OBJ_STATE) |= 1;
                object_hurt_player(obj);
            }
        }
    } else if ((uint16_t)spawn_in_view(obj) != 0) {
        int32_t type = I32(obj + OBJ_TYPE);
        I32(PALETTE_TYPE) = type;
        palette_set_band(U16(TYPE_BANDS + type * 4), U16(TYPE_BANDS + 2 + type * 4));
        object_reset(obj, obj, 43, EFFECT_FRAMES + I32(SNOWBALL_SET) * FRAME_SIZE, 4);
        U16(obj + OBJ_STATE) = 0;
        U8(obj + OBJ_FLAGS) |= 0x8A;
        I32(obj + OBJ_SPEED_Y) = 0;
        U8(obj + OBJ_FRAC_X + 2) = 4;
        U16(obj + OBJ_TIMER) = 0;
        U16(obj + OBJ_WEAPON) = 3;
        U16(obj + OBJ_DAMAGE) = 1;
        I32(obj + OBJ_ANIM_STEP) = 0;
    }
}

/* fire from the floor */
#define FRAME 0x20
void enemy_51_factory_fire(uint32_t obj)
{
    uint32_t part1 = obj + OBJ_SIZE;
    uint32_t at = LOCALS(FRAME);
    memset(M + at, 0, FRAME);
    int32_t random = 0, factfire_set = 0, factfire_set2 = 0, factfire_set3 = 0;

    if (!(U8(STAGES_DONE) & 4)) {
        int32_t n = obj;
        int32_t n2 = 0;
        for (;;) {
            I32(at + n2) = n + 0x17E;
            if (n2 + 4 == 28)
                break;
            n += OBJ_SIZE;
            n2 += 4;
        }
        if ((uint16_t)object_despawn_off(obj, obj) != 0)
            U8(obj + OBJ_FLAGS) |= 0x40;
        else if (U8(obj + OBJ_FLAGS) & 0x80) {
            e_anim_run(FACTORY_FIRE_SCRIPT, obj);
            int32_t anim_cmd = U16(ANIM_CMD);
            switch ((uint16_t)anim_cmd) {
            case 0:
                { FREE(FRAME); return; }
            case 1: {
                for (int32_t n3 = 0; n3 != 28; n3 += 4) {
                    uint32_t part_ = U32(at + n3);
                    I32(part_ + OBJ_Y) -= 3;
                    uint32_t part_n2 = U32(at + n3);
                    int32_t steps = I16(part_n2 + OBJ_STEPS) >> 1;
                    I32(at + 0x1C) = 3;
                    object_set_frame(part_n2, EFFECT_FRAMES + (steps % I32(at + 0x1C) + I32(FACTFIRE_SET)) * FRAME_SIZE);
                    object_hurt_player(I32(at + n3));
                    uint32_t part_n3 = U32(at + n3);
                    U16(part_n3 + OBJ_STEPS)++;
                    uint32_t part_n4 = U32(at + n3);
                    if (I32(part_n4 + OBJ_BOXES + 0x14) >= I32(obj + OBJ_Y))
                        U8(part_n4 + OBJ_FLAGS) &= ~8;
                    else
                        U8(part_n4 + OBJ_FLAGS) |= 8;
                }
                if (!(U8(obj + OBJ_STATE) & 1)) {
                    uint32_t part_n5 = U32(at + 0xC);
                    if (map_attr_at(I32(part_n5 + OBJ_X), I32(part_n5 + OBJ_Y), 1) & 0x81) {
                        U8(obj + OBJ_STATE) |= 1;
                        I32(SPAWNER + OBJ_X) = I32(I32(at) + OBJ_X);
                        I32(SPAWNER + OBJ_Y) = I32(I32(at) + OBJ_Y);
                        U8(SPAWNER + OBJ_FACING) = 0;
                        int32_t i = 0;
                        for (;;) {
                            if (ASM0(0x072981 /* rand */) & 1) {
                                I32(SPAWNER + OBJ_X) = I32(I32(at) + OBJ_X) + 16;
                                random = ASM0(0x072981 /* rand */);
                                random = random % 7;
                            } else {
                                I32(SPAWNER + OBJ_X) = I32(I32(at) + OBJ_X) - 16;
                                random = -((int32_t)ASM0(0x072981 /* rand */) % 7);
                            }
                            I32(SPAWNER + OBJ_AIM_X) = random;
                            I32(SPAWNER + OBJ_AIM_Y) = (ASM0(0x072981 /* rand */) & 3) - 9;
                            I32(SPAWNER + OBJ_FRAME) = EFFECT_FRAMES + (I32(FACTFIRE_SET) + i + 8) * FRAME_SIZE;
                            object_spawn(SPAWNER, 40);
                            if (i + 1 >= 4) {
                                map_copy_area(0, 0, 4, 2, I32(obj + OBJ_CHECK_LEFT), I32(obj + OBJ_CHECK_TOP), 1);
                                I32(SHAKE) = 31;
                                break;
                            }
                            i++;
                        }
                    }
                }
                U16(obj + OBJ_STEPS)++;
                if (I16(obj + OBJ_STEPS) < 35)
                    { FREE(FRAME); return; }
                break;
            }
            case 2: {
                for (int32_t n4 = 0; n4 != 28; n4 += 4) {
                    uint32_t part_n6 = U32(at + n4);
                    I32(part_n6 + OBJ_Y) += 3;
                    uint32_t part_n7 = U32(at + n4);
                    object_set_frame(part_n7, EFFECT_FRAMES + ((I16(part_n7 + OBJ_STEPS) >> 1) % 3 + I32(FACTFIRE_SET)) * FRAME_SIZE);
                    object_hurt_player(I32(at + n4));
                    uint32_t part_n8 = U32(at + n4);
                    U16(part_n8 + OBJ_STEPS)++;
                    uint32_t part_n9 = U32(at + n4);
                    if (I32(part_n9 + OBJ_BOXES + 0x14) >= I32(obj + OBJ_Y))
                        U8(part_n9 + OBJ_FLAGS) &= ~8;
                    else
                        U8(part_n9 + OBJ_FLAGS) |= 8;
                }
                U16(obj + OBJ_STEPS)++;
                if (I16(obj + OBJ_STEPS) < 35)
                    { FREE(FRAME); return; }
                for (int32_t n5 = 0; n5 != 28; n5 += 4) {
                    uint32_t part_n10 = U32(at + n5);
                    U8(part_n10 + OBJ_FLAGS) &= ~0x88;
                }
                break;
            }
            case 3: {
                int32_t steps2 = U16(obj + OBJ_STEPS);
                int32_t n6 = U8(SPAWNER + OBJ_FACING) & 0x7F;
                switch ((uint16_t)steps2) {
                case 0: case 2: case 4: case 13: case 14: case 15:
                    goto L1;
                case 1:
                    I32(SPAWNER + OBJ_X) = I32(obj + OBJ_X) + 15;
                    I32(SPAWNER + OBJ_Y) = I32(obj + OBJ_Y) - 10;
                    I32(SPAWNER + OBJ_AIM_X) = -3;
                    I32(SPAWNER + OBJ_AIM_Y) = -5;
                    U8(SPAWNER + OBJ_FACING) |= 0x80;
                    factfire_set = I32(FACTFIRE_SET) + 6;
                    goto L2;
                case 3:
                    I32(SPAWNER + OBJ_X) = I32(obj + OBJ_X) + 15;
                    I32(SPAWNER + OBJ_Y) = I32(obj + OBJ_Y) - 8;
                    I32(SPAWNER + OBJ_AIM_X) = 6;
                    I32(SPAWNER + OBJ_AIM_Y) = -5;
                    U8(SPAWNER + OBJ_FACING) = n6;
                    factfire_set = I32(FACTFIRE_SET) + 7;
                    goto L2;
                case 5:
                    I32(SPAWNER + OBJ_X) = I32(obj + OBJ_X) - 10;
                    I32(SPAWNER + OBJ_Y) = I32(obj + OBJ_Y) - 12;
                    I32(SPAWNER + OBJ_AIM_X) = 12;
                    I32(SPAWNER + OBJ_AIM_Y) = -1;
                    U8(SPAWNER + OBJ_FACING) = n6;
                    factfire_set2 = I32(FACTFIRE_SET) + 12;
                    goto L3;
                case 6:
                    I32(SPAWNER + OBJ_X) = I32(obj + OBJ_X) - 1;
                    I32(SPAWNER + OBJ_Y) = I32(obj + OBJ_Y) - 10;
                    I32(SPAWNER + OBJ_AIM_X) = 10;
                    I32(SPAWNER + OBJ_AIM_Y) = -1;
                    U8(SPAWNER + OBJ_FACING) = n6;
                    factfire_set2 = I32(FACTFIRE_SET) + 13;
                    goto L3;
                case 7:
                    I32(SPAWNER + OBJ_X) = I32(obj + OBJ_X) + 7;
                    I32(SPAWNER + OBJ_Y) = I32(obj + OBJ_Y) - 9;
                    I32(SPAWNER + OBJ_AIM_X) = 9;
                    I32(SPAWNER + OBJ_AIM_Y) = -1;
                    U8(SPAWNER + OBJ_FACING) = n6;
                    factfire_set2 = I32(FACTFIRE_SET) + 14;
                    goto L3;
                case 8:
                    I32(SPAWNER + OBJ_X) = I32(obj + OBJ_X) + 11;
                    I32(SPAWNER + OBJ_Y) = I32(obj + OBJ_Y) - 7;
                    I32(SPAWNER + OBJ_AIM_X) = 8;
                    I32(SPAWNER + OBJ_AIM_Y) = -1;
                    U8(SPAWNER + OBJ_FACING) = n6;
                    factfire_set2 = I32(FACTFIRE_SET) + 15;
                    goto L3;
                case 9: case 11:
                    goto L1;
                case 10:
                    U8(part1 + OBJ_FLAGS) |= 8;
                    U8(part1 + OBJ_FACING) &= ~0x80;
                    I32(part1 + OBJ_X) = I32(obj + OBJ_X);
                    I32(part1 + OBJ_Y) = I32(obj + OBJ_Y) - 3;
                    factfire_set3 = I32(FACTFIRE_SET) + 3;
                    break;
                case 12:
                    factfire_set3 = I32(FACTFIRE_SET) + 4;
                    break;
                case 16:
                    factfire_set3 = I32(FACTFIRE_SET) + 5;
                    break;
                case 20:
                    U8(part1 + OBJ_FLAGS) &= ~8;
                    goto L1;
                default:
                    goto L1;
                }
                object_set_frame(part1, EFFECT_FRAMES + factfire_set3 * FRAME_SIZE);
                goto L4;
L3:;
                I32(SPAWNER + OBJ_FRAME) = EFFECT_FRAMES + factfire_set2 * FRAME_SIZE;
                int32_t n7 = 58;
                goto L5;
L2:;
                I32(SPAWNER + OBJ_FRAME) = EFFECT_FRAMES + factfire_set * FRAME_SIZE;
                n7 = 59;
L5:;
                object_spawn(SPAWNER, n7);
L4:;
L1:;
                U16(obj + OBJ_STEPS)++;
                if (I16(obj + OBJ_STEPS) <= 20)
                    { FREE(FRAME); return; }
                U16(obj + OBJ_STEPS) = 0;
                I32(obj + OBJ_ANIM_STEP)++;
                e_sound_play(91);
                { FREE(FRAME); return; }
            }
            default:
                { FREE(FRAME); return; }
            }
            U16(obj + OBJ_STEPS) = 0;
            I32(obj + OBJ_ANIM_STEP)++;
        } else if ((uint16_t)spawn_in_view(obj) != 0) {
            I32(PALETTE_TYPE) = I32(obj + OBJ_TYPE);
            palette_set_band(U16(TYPE_BANDS + I32(PALETTE_TYPE) * 4), U16(TYPE_BANDS + 2 + I32(PALETTE_TYPE) * 4));
            object_reset(obj, obj, 81, EFFECT_FRAMES + I32(FACTFIRE_SET) * FRAME_SIZE, 1);
            U8(obj + OBJ_FLAGS) |= 0x80;
            I32(obj + OBJ_X) += 8;
            U16(obj + OBJ_DAMAGE) = 2;
            I32(I32(at) + OBJ_X) = I32(obj + OBJ_X);
            I32(I32(at) + OBJ_Y) = I32(obj + OBJ_Y) + 15;
            U16(I32(at) + OBJ_DAMAGE) = 2;
            object_set_frame(I32(at), EFFECT_FRAMES + I32(FACTFIRE_SET) * FRAME_SIZE);
            int32_t n8 = 0;
            int32_t j = 0;
            int32_t n9 = 0;
            for (;;) {
                I32(I32(at + n8) + OBJ_X) = I32(obj + OBJ_X);
                I32(at + 0x1C) = I32(I32(at) + OBJ_BOTTOM);
                I32(at + 0x1C) -= I32(I32(at) + 0x4D);
                I32(I32(at + n8) + OBJ_Y) = I32(obj + OBJ_Y) + I32(at + 0x1C) * j + 15;
                I32(at + 0x1C) = 6;
                U16(I32(at + n8) + OBJ_STEPS) = n9 % I32(at + 0x1C);
                U16(I32(at + n8) + OBJ_DAMAGE) = 2;
                if (j + 1 >= 7)
                    break;
                n8 += 4;
                j++;
                n9 += 2;
            }
        }
    }
    FREE(FRAME);
}
#undef FRAME

/* a fish that swallows X */
void enemy_30_gulpfer(uint32_t obj)
{
    uint32_t part1 = obj + OBJ_SIZE;
    uint32_t part2 = obj + 2 * OBJ_SIZE;
    int32_t gulper_set = 0, n2 = 0, n3 = 0;

    if ((uint16_t)object_despawn_off(part1, obj) != 0)
        U8(obj + OBJ_FLAGS) |= 0x40;
    else if (U8(part1 + OBJ_FLAGS) & 0x80) {
        if (I16(part1 + OBJ_HITS) <= 0) {
            object_spawn(part1, 33);
            object_spawn(part1, 34);
            object_spawn(part1, 0x64);
            U8(part1 + OBJ_FLAGS) &= ~0x8A;
            U8(obj + OBJ_FLAGS) &= ~8;
            U8(part2 + OBJ_FLAGS) &= ~8;
            U8(PLAYER_HIT_SIDE) &= ~0x10;
        } else {
            if (U8(part1 + OBJ_STATE) & 2) {
                if (U8(part1 + OBJ_FACING) & 0x80 && I32(part1 + OBJ_X) < I32(obj + OBJ_CHECK_LEFT)) {
                    U8(part1 + OBJ_FACING) = 0;
                    I32(part1 + OBJ_AIM_X) = ASM(0x07376F /* abs_ */, I32(part1 + OBJ_AIM_X));
                    U8(part1 + OBJ_DIR_X) = 1;
                } else if (!(U8(part1 + OBJ_FACING) & 0x80) && I32(part1 + OBJ_X) > I32(obj + OBJ_CHECK_RIGHT)) {
                    U8(part1 + OBJ_FACING) = 0x80;
                    I32(part1 + OBJ_AIM_X) = -ASM(0x07376F /* abs_ */, I32(part1 + OBJ_AIM_X));
                    U8(part1 + OBJ_DIR_X) = 0xFF;
                }
                I32(PUSH_X) = object_next_x(part1);
                I32(PUSH_Y) = object_next_y(part1);
                ASM(0x035F87 /* layer_render */, part1, 1, 0);
                I32(part1 + OBJ_X) += I32(PUSH_X);
                I32(part1 + OBJ_Y) += I32(PUSH_Y);
                if (I32(part1 + OBJ_Y) > I32(obj + OBJ_CHECK_BOTTOM))
                    I32(part1 + OBJ_Y) = I32(obj + OBJ_CHECK_BOTTOM);
                object_set_frame(part1, U32(part1 + OBJ_FRAME));
                int32_t steps = U16(part1 + OBJ_STEPS);
                U16(part1 + OBJ_STEPS) = steps - 1;
                if ((uint16_t)steps == 0)
                    U8(part1 + OBJ_STATE) &= ~2;
            } else if (U8(part1 + OBJ_STATE) & 1) {
                int32_t size = ASM(0x07376F /* abs_ */, I32(PLAYER + OBJ_X) - I32(part1 + OBJ_X));
                int32_t size2 = ASM(0x07376F /* abs_ */, I32(PLAYER + OBJ_Y) - I32(part1 + OBJ_Y));
                if (!(U8(PLAYER_STATUS) & 0x20) && !(U8(PLAYER_HIT_SIDE) & 0x30) && size < 0x64 && size2 + (size2 >> 1) <= size) {
                    if (U8(part1 + OBJ_FACING) & 0x80 && I32(PLAYER + OBJ_X) < I32(part1 + OBJ_X)) {
                        U8(PLAYER_HIT_SIDE) |= 0x20;
                        I32(PLAYER + OBJ_SPEED_X) += 2;
                    } else if (!(U8(part1 + OBJ_FACING) & 0x80) && I32(PLAYER + OBJ_X) > I32(part1 + OBJ_X)) {
                        U8(PLAYER_HIT_SIDE) |= 0x20;
                        I32(PLAYER + OBJ_SPEED_X) -= 2;
                    }
                    if (U8(PLAYER_HIT_SIDE) & 0x20) {
                        if (I32(PLAYER + OBJ_Y) < I32(part1 + OBJ_Y) && I32(PLAYER + OBJ_SPEED_Y) < 4)
                            I32(PLAYER + OBJ_SPEED_Y) += 2;
                        if (I32(PLAYER + OBJ_Y) > I32(part1 + OBJ_Y) && I32(PLAYER + OBJ_SPEED_Y) > -4) {
                            if (!(U8(PLAYER + 0x80) & 0x1F)) {
                                I32(PLAYER + OBJ_SPEED_Y) = 0;
                                U16(PLAYER + OBJ_STEPS) = 0;
                                U16(PLAYER + 0x80) &= 0x8FC0;
                                U8(PLAYER + 0x80) |= 0x10;
                            }
                            I32(PLAYER + OBJ_SPEED_Y) -= 2;
                        }
                        int32_t size3 = ASM(0x07376F /* abs_ */, I32(PLAYER + OBJ_X) - I32(part1 + OBJ_X));
                        if (size3 <= 40) {
                            gulper_set = EFFECT_FRAMES + (I32(GULPER_SET) + 1) * FRAME_SIZE;
                            if (size3 <= 32) {
                                if (size3 > 24) {
                                    gulper_set = I32(GULPER_SET) * FRAME_SIZE + 0xB0;
                                    goto L1;
                                }
                                if (size3 <= 16) {
                                    object_set_frame(part1, EFFECT_FRAMES + (I32(GULPER_SET) + 3) * FRAME_SIZE);
                                    U8(part1 + OBJ_STATE) &= ~1;
                                    anim_goto(GULPFER_SCRIPT, obj, 0x8001);
                                    U8(PLAYER_HIT_SIDE) |= 0x10;
                                    I32(PLAYER + OBJ_X) = I32(part1 + OBJ_X);
                                    I32(PLAYER + OBJ_Y) = I32(part1 + OBJ_Y);
                                    object_spawn(part1, 0x64);
                                    goto L2;
                                }
                            }
                            goto L3;
                        }
                    }
                    gulper_set = I32(GULPER_SET) * FRAME_SIZE;
L1:;
                    gulper_set += EFFECT_FRAMES;
L3:;
                    object_set_frame(part1, gulper_set);
                } else
                    object_set_frame(part1, EFFECT_FRAMES + I32(GULPER_SET) * FRAME_SIZE);
L2:;
                if ((I16(part1 + OBJ_TIMER) > 16) & !(U8(part1 + OBJ_TIMER) & 3)) {
                    int32_t n = 0x64 - (ASM0(0x072981 /* rand */) & 0x1F);
                    int32_t random = ASM0(0x072981 /* rand */) & 0x3F;
                    if (U8(part1 + OBJ_FACING) & 0x80)
                        n = -n;
                    I32(SPAWNER + OBJ_X) = n + I32(part1 + OBJ_X);
                    I32(SPAWNER + OBJ_Y) = I32(part1 + OBJ_Y) + random - 32;
                    I32(SPAWNER + OBJ_AIM_X) = I32(part1 + OBJ_BOXES + 0x10);
                    I32(SPAWNER + OBJ_AIM_Y) = I32(part1 + OBJ_BOXES + 0x14);
                    object_spawn(SPAWNER, 0x65);
                }
                int32_t timer = U16(part1 + OBJ_TIMER);
                U16(part1 + OBJ_TIMER) = timer - 1;
                if ((uint16_t)(timer - 1) == 0)
                    U8(part1 + OBJ_STATE) &= ~1;
            } else {
                e_anim_run(GULPFER_SCRIPT, obj);
                int32_t anim_cmd = U16(ANIM_CMD);
                switch ((uint16_t)anim_cmd) {
                case 0:
                    break;
                case 1:
                    U8(part1 + OBJ_STATE) |= 1;
                    U16(part1 + OBJ_TIMER) = 96;
                    break;
                case 2: {
                    object_aim_at(part1, I32(PLAYER + OBJ_X), I32(PLAYER + OBJ_Y), 1);
                    if (I16(part1 + OBJ_STEPS) > 64)
                        U16(part1 + OBJ_STEPS) = 64;
                    int32_t dir_x = U8(part1 + OBJ_DIR_X);
                    if ((int8_t)dir_x >= 0) {
                        if ((int8_t)dir_x > 0)
                            U8(part1 + OBJ_FACING) = 0;
                    } else
                        U8(part1 + OBJ_FACING) = 0x80;
                    object_set_frame(part1, EFFECT_FRAMES + I32(GULPER_SET) * FRAME_SIZE);
                    U8(part1 + OBJ_STATE) |= 2;
                    break;
                }
                case 3: {
                    if (U8(part1 + OBJ_FACING) & 0x80)
                        n2 = -1;
                    else
                        n2 = 1;
                    I32(PUSH_X) = n2;
                    I32(PUSH_Y) = 1;
                    U16(LAND_HIT) = ASM(0x035F87 /* layer_render */, part1, 1, 0);
                    int32_t push_x = I32(PUSH_X);
                    I32(part1 + OBJ_X) += push_x;
                    I32(PLAYER + OBJ_X) += push_x;
                    if (I32(PUSH_Y) < 0) {
                        int32_t push_y = I32(PUSH_Y);
                        I32(part1 + OBJ_Y) += push_y;
                        I32(PLAYER + OBJ_Y) += push_y;
                    }
                    object_set_frame(part1, U32(part1 + OBJ_FRAME));
                    if (U8(part1 + OBJ_FACING) & 0x80 && (I32(part1 + OBJ_X) < I32(obj + OBJ_CHECK_LEFT) || U8(LAND_HIT) & 0x80))
                        U8(part1 + OBJ_FACING) = 0;
                    else if (!(U8(part1 + OBJ_FACING) & 0x80) && (I32(part1 + OBJ_X) > I32(obj + OBJ_CHECK_RIGHT) || U8(LAND_HIT) & 0x80))
                        U8(part1 + OBJ_FACING) = 0x80;
                    if (U8(KEYS_HELD) & 0x40) {
                        U16(part1 + OBJ_HITS)--;
                        n3 = 0x8002;
                    } else {
                        if (!(U8(KEYS_HELD) & 3))
                            break;
                        n3 = 0x8003;
                    }
                    anim_call(GULPFER_SCRIPT, obj, n3);
                    break;
                }
                }
            }
            int32_t steps2 = U16(obj + OBJ_STEPS);
            U16(obj + OBJ_STEPS) = steps2 + 1;
            object_spawn_at(obj, part1, 0, 0, EFFECT_FRAMES + (I32(GULPER_SET) + ((int16_t)steps2 >> 1) + 10) * FRAME_SIZE);
            int32_t steps3 = U16(part2 + OBJ_STEPS);
            U16(part2 + OBJ_STEPS) = steps3 + 1;
            object_spawn_at(part2, part1, 0, 0, EFFECT_FRAMES + (I32(GULPER_SET) + ((int16_t)steps3 >> 1) + 8) * FRAME_SIZE);
            if (I16(obj + OBJ_STEPS) > 3)
                U16(obj + OBJ_STEPS) = 0;
            if (I16(part2 + OBJ_STEPS) > 3)
                U16(part2 + OBJ_STEPS) = 0;
            if (!(U8(PLAYER_HIT_SIDE) & 0x30))
                object_hurt_player(part1);
        }
    } else if ((uint16_t)spawn_in_view(obj) != 0) {
        int32_t type = I32(obj + OBJ_TYPE);
        I32(PALETTE_TYPE) = type;
        palette_set_band(U16(TYPE_BANDS + type * 4), U16(TYPE_BANDS + 2 + type * 4));
        object_reset(obj, obj, 48, EFFECT_FRAMES + (I32(GULPER_SET) + 10) * FRAME_SIZE, 0);
        object_reset(part1, obj, 48, EFFECT_FRAMES + I32(GULPER_SET) * FRAME_SIZE, 10);
        object_reset(part2, obj, 48, EFFECT_FRAMES + (I32(GULPER_SET) + 8) * FRAME_SIZE, 0);
        U8(obj + OBJ_FLAGS) |= 8;
        U8(part1 + OBJ_FLAGS) |= 0x8A;
        U16(part1 + OBJ_STATE) = 0;
        U8(part2 + OBJ_FLAGS) |= 8;
        U16(part1 + OBJ_WEAPON) = 3;
        U16(part1 + OBJ_DAMAGE) = 2;
    }
}

/* a firefly that lights the dark */
void enemy_21_hotarion(uint32_t obj)
{
    int32_t n = 0;

    if ((uint16_t)object_despawn_off(obj, obj) != 0)
        U8(obj + OBJ_FLAGS) |= 0x40;
    else if (U8(obj + OBJ_FLAGS) & 0x80) {
        if (I16(obj + OBJ_HITS) <= 0) {
            object_spawn(obj, 0);
            drop_random_item(obj);
            U8(obj + OBJ_FLAGS) &= ~0x8A;
        } else {
            if (U8(obj + OBJ_FACING) & 0x80)
                n = -12;
            else
                n = 12;
            I32(obj + OBJ_X) += n;
            object_set_frame(obj, EFFECT_FRAMES + I32(LIGHTBUG_SET) * FRAME_SIZE);
            U16(obj + OBJ_STEPS) += 2;
            if (I16(obj + OBJ_STEPS) > 4) {
                object_spawn(obj, 22);
                U16(obj + OBJ_STEPS) = 0;
            }
            U8(GAME_FLAGS) |= 0x10;
            object_hurt_player(obj);
        }
    } else if ((uint16_t)spawn_in_view(obj) != 0) {
        int32_t type = I32(obj + OBJ_TYPE);
        I32(PALETTE_TYPE) = type;
        palette_set_band(U16(TYPE_BANDS + type * 4), U16(TYPE_BANDS + 2 + type * 4));
        object_reset(obj, obj, 33, EFFECT_FRAMES + I32(LIGHTBUG_SET) * FRAME_SIZE, 2);
        U8(obj + OBJ_FLAGS) |= 0x8A;
        U16(obj + OBJ_WEAPON) = 1;
        U16(obj + OBJ_DAMAGE) = 2;
        if (I32(PLAYER + OBJ_X) >= I32(obj + OBJ_X))
            U8(obj + OBJ_FACING) = 0;
        else
            U8(obj + OBJ_FACING) = 0x80;
        e_sound_play(76);
    }
}

/* -1, 0 or 1 (never called) */
void sign_unused(uint32_t a)
{
}

/* falls in waves */
void enemy_39_sine_faller(uint32_t obj)
{
    int32_t gone = object_despawn_off(obj, obj);
    if ((uint16_t)gone != 0)
        U8(obj + OBJ_FLAGS) |= 0x40;
    else if (U8(obj + OBJ_FLAGS) & 0x80) {
        if (I16(obj + OBJ_HITS) <= 0) {
            object_spawn(obj, 0);
            drop_random_item(obj);
            U8(obj + OBJ_FLAGS) &= ~0x8A;
        } else {
            U16(obj + OBJ_STEPS)++;
            if (I16(obj + OBJ_STEPS) > 9)
                U16(obj + OBJ_STEPS) = gone;
            e_anim_run(SINE_FALLER_SCRIPT, obj);
            int32_t anim_cmd = U16(ANIM_CMD);
            switch ((uint16_t)anim_cmd) {
            case 0:
                break;
            case 1: {
                int32_t n = (I32(obj + OBJ_Y) - I32(obj + OBJ_SPAWN_Y)) >> 3;
                if (n + 4 <= 12)
                    n += 4;
                else
                    n = 12;
                if (U8(obj + OBJ_STEPS) & 1)
                    I32(obj + OBJ_Y)++;
                int32_t n2 = I32(obj + OBJ_X) - I32(PLAYER + OBJ_X);
                if (U8(obj + OBJ_STATE) & 1) {
                    I32(obj + OBJ_SPEED_X)++;
                    if (n >= I32(obj + OBJ_SPEED_X))
                        goto L1;
                } else {
                    n = -n;
                    I32(obj + OBJ_SPEED_X)--;
                    if (n <= I32(obj + OBJ_SPEED_X))
                        goto L1;
                }
                I32(obj + OBJ_SPEED_X) = n;
L1:;
                I32(obj + OBJ_X) += I32(obj + OBJ_SPEED_X);
                if (U8(obj + OBJ_STATE) & 1) {
                    if (n2 >= 12)
                        U8(obj + OBJ_STATE) &= ~1;
                } else if (n2 <= -12)
                    U8(obj + OBJ_STATE) |= 1;
                break;
            }
            case 2:
                I32(obj + OBJ_Y) -= 8;
                break;
            case 3:
                U16(obj + OBJ_TIMER)++;
                if (I16(obj + OBJ_TIMER) > 0x7F) {
                    U8(obj + OBJ_FLAGS) |= 0xA;
                    I32(obj + OBJ_Y)++;
                    if (U16(obj + OBJ_TIMER) != 0x80) {
                        if (I16(obj + OBJ_TIMER) > 0x93) {
                            U16(obj + OBJ_TIMER) = 0;
                            I32(obj + OBJ_ANIM_STEP)++;
                        }
                    } else
                        I32(obj + OBJ_Y) = I32(CAMERA_Y);
                }
                break;
            }
            object_set_frame(obj, EFFECT_FRAMES + ((I16(obj + OBJ_STEPS) >> 1) + I32(FALLER_SET)) * FRAME_SIZE);
            if (U8(obj + OBJ_FLAGS) & 8 && (uint16_t)object_hurt_player(obj) != 0)
                anim_goto(SINE_FALLER_SCRIPT, obj, 0x8002);
        }
    } else {
        int32_t player_x = I32(PLAYER + OBJ_X);
        if (player_x >= I32(obj + OBJ_CHECK_LEFT) && player_x <= I32(obj + OBJ_CHECK_RIGHT)) {
            int32_t player_y = I32(PLAYER + OBJ_Y);
            if (player_y >= I32(obj + OBJ_CHECK_TOP) && player_y <= I32(obj + OBJ_CHECK_BOTTOM)) {
                int32_t type = I32(obj + OBJ_TYPE);
                I32(PALETTE_TYPE) = type;
                palette_set_band(U16(TYPE_BANDS + type * 4), U16(TYPE_BANDS + 2 + type * 4));
                object_reset(obj, obj, 57, EFFECT_FRAMES + I32(FALLER_SET) * FRAME_SIZE, 1);
                U8(obj + OBJ_FLAGS) |= 0x80;
                U8(obj + OBJ_STATE) |= 1;
                U16(obj + OBJ_WEAPON) = 1;
                U16(obj + OBJ_DAMAGE) = 2;
                I32(obj + OBJ_SPEED_X) = 0;
                U16(obj + OBJ_STEPS) = 0;
                U16(obj + OBJ_TIMER) = 0;
            }
        }
    }
}

/* a small driller */
void enemy_1C_molebore(uint32_t obj)
{
    int32_t molebore_set = 0, molebore_set2 = 0, speed_x = 0, molebore_set3 = 0, n = 0, n2 = 0;
    int32_t n3 = 0, n4 = 0, n5 = 0;

    if ((uint16_t)object_despawn_off(obj, obj) != 0)
        U8(obj + OBJ_FLAGS) |= 0x40;
    else if (U8(obj + OBJ_FLAGS) & 0x80) {
        if (I16(obj + OBJ_HITS) <= 0) {
            object_spawn(obj, 0);
            drop_random_item(obj);
            U8(obj + OBJ_FLAGS) &= ~0x8A;
        } else {
            I32(PROBE_H) = 4;
            I32(PROBE_DY) = -4;
            if (U8(obj + OBJ_STATE) & 4) {
                I32(PUSH_Y) = 0;
                I32(PUSH_X) = 0;
                ASM(0x035F87 /* layer_render */, obj, 1, 1);
                I32(obj + OBJ_X) += I32(PUSH_X);
                I32(obj + OBJ_Y) += I32(PUSH_Y);
                U16(obj + OBJ_STEPS)++;
                if (I16(obj + OBJ_STEPS) >= 3) {
                    if (I16(obj + OBJ_STEPS) >= 5) {
                        if (I16(obj + OBJ_STEPS) >= 7) {
                            if (I16(obj + OBJ_STEPS) >= 9) {
                                if (U8(obj + OBJ_FACING) & 0x80)
                                    I32(obj + OBJ_SPEED_X) = -1;
                                else
                                    I32(obj + OBJ_SPEED_X) = 1;
                                U16(obj + OBJ_STEPS) = 0;
                                molebore_set = I32(MOLEBORE_SET) * FRAME_SIZE;
                            } else {
                                if (U16(obj + OBJ_STEPS) == 7)
                                    U8(obj + OBJ_FACING) ^= 0x80;
                                molebore_set = I32(MOLEBORE_SET) * FRAME_SIZE + 0xB0;
                            }
                            molebore_set += EFFECT_FRAMES;
                            goto L1;
                        }
                        I32(obj + OBJ_SPEED_X) = 0;
                        molebore_set2 = I32(MOLEBORE_SET) + 4;
                    } else
                        molebore_set2 = I32(MOLEBORE_SET) + 3;
                } else
                    molebore_set2 = I32(MOLEBORE_SET) + 2;
                molebore_set = EFFECT_FRAMES + molebore_set2 * FRAME_SIZE;
L1:;
                object_set_frame(obj, molebore_set);
            } else if (U8(obj + OBJ_STATE) & 1) {
                I32(PUSH_Y) = 0;
                I32(PUSH_X) = 0;
                ASM(0x035F87 /* layer_render */, obj, 1, 1);
                I32(obj + OBJ_X) += I32(PUSH_X);
                I32(obj + OBJ_Y) += I32(PUSH_Y);
                if (I32(obj + OBJ_SPEED_X) >= 0)
                    speed_x = I32(obj + OBJ_SPEED_X);
                else
                    speed_x = -I32(obj + OBJ_SPEED_X);
                U16(obj + OBJ_STEPS)++;
                if (I16(obj + OBJ_STEPS) >= 5) {
                    if (I16(obj + OBJ_STEPS) >= 9) {
                        if (I16(obj + OBJ_STEPS) >= 12) {
                            if (I16(obj + OBJ_STEPS) >= 18) {
                                U8(obj + OBJ_STATE) &= ~1;
                                U8(obj + OBJ_FACING) ^= 0x80;
                                I32(obj + OBJ_SPEED_X) = 0;
                                U16(obj + OBJ_STEPS) = 0;
                                molebore_set3 = I32(MOLEBORE_SET) * FRAME_SIZE;
                                goto L2;
                            }
                            int32_t steps = U16(obj + OBJ_STEPS);
                            if ((uint16_t)steps != 17)
                                goto L3;
                        } else {
                            int32_t steps2 = U16(obj + OBJ_STEPS);
                            if ((uint16_t)steps2 != 11)
                                goto L3;
                        }
                        if (speed_x > 0) {
                            if (I32(obj + OBJ_SPEED_X) >= 0)
                                n = -1;
                            else
                                n = 1;
                            I32(obj + OBJ_SPEED_X) += n;
                        }
L3:;
                        molebore_set3 = I32(MOLEBORE_SET) + 4;
                    } else {
                        if (U16(obj + OBJ_STEPS) == 8 && speed_x > 1) {
                            if (I32(obj + OBJ_SPEED_X) >= 0)
                                n2 = -1;
                            else
                                n2 = 1;
                            I32(obj + OBJ_SPEED_X) += n2;
                        }
                        molebore_set3 = I32(MOLEBORE_SET) + 3;
                    }
                } else {
                    if (U16(obj + OBJ_STEPS) == 4 && speed_x > 1) {
                        if (I32(obj + OBJ_SPEED_X) >= 0)
                            n3 = -1;
                        else
                            n3 = 1;
                        I32(obj + OBJ_SPEED_X) += n3;
                    }
                    molebore_set3 = I32(MOLEBORE_SET) + 2;
                }
                molebore_set3 = molebore_set3 * FRAME_SIZE;
L2:;
                object_set_frame(obj, EFFECT_FRAMES + molebore_set3);
                if (U16(obj + OBJ_GIVE) == 1 && !(ASM0(0x072981 /* rand */) & 7))
                    U8(obj + OBJ_STATE) |= 4;
            } else {
                if (U8(obj + OBJ_STATE) & 2) {
                    I32(PUSH_Y) = 0;
                    if (U8(obj + OBJ_FACING) & 0x80)
                        n4 = 2;
                    else
                        n4 = -2;
                    I32(PUSH_X) = n4;
                    I32(obj + OBJ_SPEED_X) = 0;
                    U16(LAND_HIT) = ASM(0x035F87 /* layer_render */, obj, 1, 1);
                    I32(obj + OBJ_X) += I32(PUSH_X);
                    I32(obj + OBJ_Y) += I32(PUSH_Y);
                    U16(obj + OBJ_STEPS)++;
                    if (I16(obj + OBJ_STEPS) > 3)
                        U16(obj + OBJ_STEPS) = 0;
                    object_set_frame(obj, EFFECT_FRAMES + ((I16(obj + OBJ_STEPS) >> 1) + I32(MOLEBORE_SET)) * FRAME_SIZE);
                    if (!(U8(LAND_HIT) & 4))
                        goto L4;
                    I32(obj + OBJ_AIM_Y) += 2;
                    if (I32(obj + OBJ_AIM_Y) < 0) {
                        I32(obj + OBJ_SPEED_Y) = I32(obj + OBJ_AIM_Y);
                        goto L4;
                    }
                    U8(obj + OBJ_STATE) &= ~2;
                } else {
                    I32(PUSH_Y) = 0;
                    if (U8(obj + OBJ_STEPS) & 1) {
                        if (U8(obj + OBJ_FACING) & 0x80)
                            n5 = -1;
                        else
                            n5 = 1;
                        I32(PUSH_X) = n5;
                    } else
                        I32(PUSH_X) = 0;
                    U16(LAND_HIT) = ASM(0x035F87 /* layer_render */, obj, 1, 1);
                    I32(obj + OBJ_X) += I32(PUSH_X);
                    I32(obj + OBJ_Y) += I32(PUSH_Y);
                    U16(obj + OBJ_STEPS)++;
                    if (I16(obj + OBJ_STEPS) > 3)
                        U16(obj + OBJ_STEPS) = 0;
                    object_set_frame(obj, EFFECT_FRAMES + ((I16(obj + OBJ_STEPS) >> 1) + I32(MOLEBORE_SET)) * FRAME_SIZE);
                    if (!(U8(LAND_HIT) & 4)) {
                        I32(obj + OBJ_SPEED_X) = 0;
                        goto L4;
                    }
                    if (U8(LAND_HIT) & 0x18) {
                        U8(obj + OBJ_STATE) |= 2;
                        I32(obj + OBJ_AIM_Y) = -6;
                        I32(obj + OBJ_SPEED_Y) = -6;
                        goto L4;
                    }
                    if (U8(obj + OBJ_FACING) & 0x80) {
                        if (I32(obj + OBJ_SPEED_X) > I32(PROBE_DY) || map_attr_at(I32(obj + OBJ_X) - 32, I32(obj + OBJ_BOTTOM) + 15, 1) & 0x81) {
                            if (I32(PLAYER + OBJ_X) - 16 <= I32(obj + OBJ_X) || I32(PROBE_DY) + 1 < I32(obj + OBJ_SPEED_X))
                                goto L4;
                        }
                    } else if (I32(obj + OBJ_SPEED_X) < I32(PROBE_H) || map_attr_at(I32(obj + OBJ_X) + 32, I32(obj + OBJ_BOTTOM) + 15, 1) & 0x81) {
                        if (I32(PLAYER + OBJ_X) + 16 < I32(obj + OBJ_X) && I32(PROBE_H) - 1 <= I32(obj + OBJ_SPEED_X)) {
                            U8(obj + OBJ_STATE) |= 1;
                            goto L5;
                        }
                        goto L4;
                    }
                    U8(obj + OBJ_STATE) |= 1;
                }
L5:;
                U16(obj + OBJ_STEPS) = 0;
            }
L4:;
            object_hurt_player(obj);
        }
    } else if ((uint16_t)spawn_in_view(obj) != 0) {
        I32(PALETTE_TYPE) = I32(obj + OBJ_TYPE);
        palette_set_band(U16(TYPE_BANDS + I32(PALETTE_TYPE) * 4), U16(TYPE_BANDS + 2 + I32(PALETTE_TYPE) * 4));
        object_reset(obj, obj, 28, EFFECT_FRAMES + I32(MOLEBORE_SET) * FRAME_SIZE, 6);
        U8(obj + OBJ_FLAGS) |= 0x8A;
        U16(obj + OBJ_STATE) = 0;
        U16(obj + OBJ_WEAPON) = 3;
        U16(obj + OBJ_DAMAGE) = 2;
    }
}

/* boss of stage 1 */
#define FRAME 0x54
void enemy_45_launch_octopus(uint32_t obj)
{
    uint32_t part1 = obj + OBJ_SIZE;
    uint32_t part2 = obj + 2 * OBJ_SIZE;
    uint32_t part3 = obj + 3 * OBJ_SIZE;
    uint32_t part4 = obj + 4 * OBJ_SIZE;
    uint32_t part5 = obj + 5 * OBJ_SIZE;
    uint32_t part6 = obj + 6 * OBJ_SIZE;
    uint32_t part7 = obj + 7 * OBJ_SIZE;
    uint32_t part8 = obj + 8 * OBJ_SIZE;
    uint32_t part15 = obj + 15 * OBJ_SIZE;
    uint32_t at = LOCALS(FRAME);
    memset(M + at, 0, FRAME);
    int32_t n2 = 0, n3 = 0, n5 = 0, n7 = 0, n10 = 0, n11 = 0, octoboss_set3 = 0, octoboss_set4 = 0;
    int32_t n14 = 0, n15 = 0, n16 = 0, n17 = 0;
    uint32_t part_n3 = 0, part_n6 = 0, part_n7 = 0;

    I32(at + 0x40) = part1;
    I32(at + 0x3C) = part2;
    I32(at + 0x2C) = part4;
    I32(at + 0x44) = part5;
    I32(at + 0x38) = part6;
    I32(at + 0x30) = part7;
    I32(at + 0x34) = part8;
    I32(at + 0x4C) = 0;
    do {
        int32_t n = U16(at + 0x4C);
        I32(at + (uint16_t)n * 4 + 0x4) = (uint16_t)n * OBJ_SIZE + obj + 0x6B7;
        I32(at + 0x4C)++;
    } while (U16(at + 0x4C) < 6);
    if (U8(part3 + OBJ_FLAGS) & 0x80) {
        if (I16(part3 + OBJ_HITS) <= 0) {
            if (U8(part3 + OBJ_FLAGS) & 0x10) {
                if (I32(part3 + 0xF) >= 96) {
                    I32(LIGHT_NEXT) = 15;
                    for (int32_t i = 0; (uint16_t)i < I32(TYPE_SLOTS + I32(obj + OBJ_TYPE) * 4); i++) {
                        U16(obj + (uint16_t)i * OBJ_SIZE + OBJ_FLAGS) = 0;
                        U16(obj + (uint16_t)i * OBJ_SIZE + OBJ_STATE) = 0;
                    }
                    if (I32(STAGE) <= 8) {
                        U8(STAGES_DONE) |= 2;
                        I32(PLAYER) = 14;
                        I32(PLAYER + OBJ_ANIM_STEP) = 0;
                    } else {
                        I32(I32(STAGE_SCROLL) + 0x1C) = I32(ROOM_RIGHT);
                        U16(CAMERA_FREE) = 1;
                        U16(CAMERA_FREE_Y) = 1;
                        U8(part15 + OBJ_FLAGS) |= 0x10;
                        I32(SPRITES_LOADED) = ASM0(I32(STAGE_LOAD_BOSS + I32(STAGE) * 4));
                        I32(PLAYER) = 3;
                        I32(PLAYER + OBJ_ANIM_STEP) = 0;
                        e_music_play(0, 0);
                    }
                } else {
                    int32_t random = ASM0(0x072981 /* rand */) & 0x7F;
                    I32(SPAWNER + OBJ_X) = I32(part3 + OBJ_X) + random - 64;
                    int32_t random2 = ASM0(0x072981 /* rand */) & 0x3F;
                    I32(SPAWNER + OBJ_Y) = I32(part3 + OBJ_Y) + random2 - 32;
                    object_spawn(SPAWNER, 0);
                    if (I32(part3 + 0xF) >= 32) {
                        if (I32(part3 + 0xF) == 48) {
                            for (int32_t j = 0; (uint16_t)j < I32(TYPE_SLOTS + I32(obj + OBJ_TYPE) * 4); j++)
                                U8(obj + (uint16_t)j * OBJ_SIZE + OBJ_FLAGS) &= ~8;
                            I32(part3 + 0xF)++;
                            { FREE(FRAME); return; }
                        }
                        if (I32(part3 + 0xF) < 64) {
                            I32(part3 + 0xF)++;
                            { FREE(FRAME); return; }
                        }
                        n2 = I32(part3 + 0xF) - 64;
                    } else
                        n2 = 31 - I32(part3 + 0xF);
                    I32(LIGHT_NEXT) = (n2 >> 1) + 16;
                    I32(part3 + 0xF)++;
                }
            } else {
                I32(part3 + 0xF) = 0;
                U8(part3 + OBJ_FLAGS) |= 0x10;
                I32(PLAYER) = 18;
                I32(PLAYER + OBJ_ANIM_STEP) = 0;
                U16(X_POSED) = 0;
                int32_t type = I32(obj + OBJ_TYPE);
                I32(PALETTE_TYPE) = type;
                palette_set_band(-1, U16(TYPE_BANDS + 2 + type * 4));
                palette_set_band(-1, U16(TYPE_BANDS + 2 + I32(PALETTE_TYPE) * 4) + 1);
                e_music_set_volume(0, 0x3E8);
            }
        } else {
            if (U8(part3 + OBJ_STATE + 1) & 0x80) {
                e_anim_run(LAUNCH_OCTOPUS_SCRIPT, obj);
                int32_t anim_cmd = U16(ANIM_CMD) - 1;
                if ((uint16_t)anim_cmd <= 17) {
                    switch ((uint16_t)anim_cmd) {
                    case 0:
                        if (I32(PLAYER) != 3)
                            goto L1;
                        I32(PLAYER) = 18;
                        I32(PLAYER + OBJ_ANIM_STEP) = 0;
                        U16(X_POSED) = 0;
                        I32(obj + OBJ_ANIM_STEP)++;
                        n3 = 1;
                        goto L2;
                    case 1:
                        U8(part3 + OBJ_STATE + 1) &= ~0x80;
                        U8(part3 + OBJ_STATE) |= 1;
                        goto L3;
                    case 2:
                        U8(part3 + OBJ_STATE + 1) &= ~0x80;
                        U8(part3 + OBJ_STATE) |= 0x42;
                        U8(part3 + OBJ_SPAWN_FACING + 1) &= ~1;
                        U16(part3 + OBJ_STEPS) = 0;
                        U16(part3 + OBJ_TIMER) = 72;
                        I32(part3 + OBJ_AIM_Y) = 2;
                        U16(part3 + OBJ_WEAPON) = 0;
                        goto L1;
                    case 3: {
                        int32_t n4 = (uint8_t)(ASM0(0x072981 /* rand */) & 7) - 20;
                        U8(part3 + OBJ_STATE + 1) &= ~0x80;
                        U8(part3 + OBJ_STATE) |= 4;
                        if ((int16_t)n4 + (int16_t)n4 >= 0)
                            n5 = (int16_t)n4 + (int16_t)n4;
                        else
                            n5 = -((int16_t)n4 + (int16_t)n4);
                        I32(at + 0x24) = n5;
                        int32_t n6 = I32(PLAYER + OBJ_X) - I32(part3 + OBJ_X);
                        I32(at + 0x1C) = I32(at + 0x24) + 1;
                        I32(part3 + OBJ_AIM_X) = n6 / 2 / I32(at + 0x1C);
                        I32(part3 + OBJ_AIM_Y) = (int16_t)n4;
                        goto L3;
                    }
                    case 4:
                        U8(part3 + OBJ_STATE + 1) &= ~0x80;
                        U8(part3 + OBJ_STATE) |= 8;
                        goto L1;
                    case 5:
                        U8(part3 + OBJ_STATE + 1) &= ~0x80;
                        U8(part3 + OBJ_STATE) |= 0x10;
                        U8(part3 + OBJ_STATE) &= ~0x80;
                        goto L1;
                    case 6:
                        U8(part3 + OBJ_STATE + 1) &= ~0xC0;
                        U8(part3 + OBJ_STATE + 1) |= 0x40;
                        goto L3;
                    case 7:
                        U8(part3 + OBJ_STATE + 1) &= ~0x82;
                        U8(part3 + OBJ_STATE + 1) |= 2;
                        goto L3;
                    case 8: {
                        octopus_turn(obj);
                        int32_t random3 = ASM0(0x072981 /* rand */) & 0xFF;
                        I32(PALETTE_TYPE) = random3;
                        if (random3 >= 24) {
                            if (random3 >= 64) {
                                if (random3 >= 0x78) {
                                    if (random3 >= 0xC0)
                                        goto L1;
                                    n7 = 0x8004;
                                } else
                                    n7 = 0x8003;
                                goto L4;
                            }
                            n7 = 0x8002;
                        } else
                            n7 = 0x8001;
L4:;
                        anim_call(LAUNCH_OCTOPUS_SCRIPT, obj, n7);
                        goto L1;
                    }
                    case 9: {
                        uint32_t part_ = U32(at + 0x34);
                        U8(part_ + OBJ_FLAGS) |= 8;
                        uint32_t part_n2 = U32(at + 0x34);
                        I32(part_n2 + OBJ_X) = I32(part3 + OBJ_X);
                        I32(part_n2 + OBJ_Y) = I32(part3 + OBJ_Y);
                        U8(part_n2 + OBJ_FACING) = U8(part3 + OBJ_FACING);
                        object_set_frame(part_n2, EFFECT_FRAMES + (I32(OCTOBOSS_SET) + 85) * FRAME_SIZE);
                        int32_t n8 = I32(at + 0x34);
                        octopus_missiles(I32(n8 + 0x49), I32(n8 + 0x4D), I8(I32(at + 0x34) + OBJ_FACING));
                        U8(part3 + OBJ_STATE + 1) |= 4;
                        part_n3 = U32(at + 0x34);
                        goto L5;
                    }
                    case 10: {
                        uint32_t part_n4 = U32(at + 0x30);
                        U8(part_n4 + OBJ_FLAGS) |= 8;
                        uint32_t part_n5 = U32(at + 0x30);
                        I32(part_n5 + OBJ_X) = I32(part3 + OBJ_X);
                        I32(part_n5 + OBJ_Y) = I32(part3 + OBJ_Y);
                        U8(part_n5 + OBJ_FACING) = U8(part3 + OBJ_FACING);
                        object_set_frame(part_n5, EFFECT_FRAMES + (I32(OCTOBOSS_SET) + 84) * FRAME_SIZE);
                        int32_t n9 = I32(at + 0x30);
                        octopus_missiles(I32(n9 + 0x49), I32(n9 + 0x4D), I8(I32(at + 0x30) + OBJ_FACING));
                        U8(part3 + OBJ_STATE + 1) |= 8;
                        part_n3 = U32(at + 0x30);
                        goto L5;
                    }
                    case 11:
                        U8(part3 + OBJ_STATE + 1) &= ~0x90;
                        U8(part3 + OBJ_STATE + 1) |= 0x10;
                        goto L3;
                    case 12:
                        U8(part3 + OBJ_STATE + 1) &= ~0xA0;
                        U8(part3 + OBJ_STATE + 1) |= 0x20;
                        goto L1;
                    case 13:
                        U8(part3 + OBJ_STATE + 1) &= ~0x80;
                        U8(obj + OBJ_STATE) |= 1;
                        break;
                    case 14:
                        U8(part3 + OBJ_STATE + 1) &= ~0x80;
                        U8(obj + OBJ_STATE) |= 2;
                        break;
                    case 15:
                        U16(part3 + OBJ_STATE) &= ~0x8004;
                        U8(part3 + OBJ_STATE) |= 4;
                        U16(part3 + OBJ_STEPS) = 0;
                        object_aim_at(part3, I32(PLAYER + OBJ_X), I32(CAMERA_Y), 2);
                        goto L1;
                    case 16:
                        I32(PLAYER) = 3;
                        n3 = 2;
                        goto L2;
                    case 17:
                        U8(part3 + OBJ_STATE + 1) &= ~0x80;
                        U8(part3 + OBJ_SPAWN_FACING + 1) |= 1;
                        I32(PLAYER) = 13;
                        U16(part3 + OBJ_STEPS) = 0;
                        U16(part3 + OBJ_TIMER) = 0;
                        goto L1;
                    case 18: case 21:
                        n10 = 0;
                        n11 = part3;
                        part_n6 = obj;
                        goto L6;
                    case 19:
                        n11 = part3;
                        part_n6 = obj;
                        goto L7;
                    case 20:
                        part_n7 = 0;
                        n11 = part3;
                        part_n6 = obj;
                        goto L8;
                    }
                    U16(obj + OBJ_STEPS) = 0;
                    goto L1;
L5:;
                    U16(part_n3 + OBJ_STEPS) = 30;
                    goto L1;
L3:;
                    U16(part3 + OBJ_STEPS) = 0;
                    goto L1;
L2:;
                    e_music_play(n3, 0);
                }
            }
L1:;
            if (U8(part3 + OBJ_FLAGS) & 0x20 && !(U8(obj + OBJ_STATE) & 4) && !(U8(part3 + OBJ_STATE) & 2) && U16(part3 + OBJ_GIVE) == 23) {
                if (U8(part3 + OBJ_SPAWN_FACING + 1) & 1) {
                    U8(part3 + OBJ_SPAWN_FACING + 1) &= ~1;
                    U8(part3 + OBJ_STATE + 1) |= 0x80;
                    I32(part3 + OBJ_AIM_X) = 0;
                    I32(part3 + OBJ_AIM_Y) = -1;
                    U16(part3 + OBJ_STEPS) = 0;
                    I32(PLAYER) = 3;
                }
                U16(OCTOPUS_STEPS_KEPT) = U16(obj + OBJ_STEPS);
                U8(obj + OBJ_STATE) |= 4;
                U16(obj + OBJ_STEPS) = 0;
            }
            if (U8(part3 + OBJ_STATE) & 0x40) {
                I32(I32(at + 0x4) + OBJ_X) = I32(part3 + OBJ_X);
                int32_t octoboss_set = I32(OCTOBOSS_SET);
                I32(I32(at + 0x4) + OBJ_Y) = I32(CAMERA_Y) - I32(0x28B040 + octoboss_set * FRAME_SIZE);
                U8(I32(at + 0x4) + OBJ_FACING) = 0;
                U16(I32(at + 0x4) + OBJ_STEPS) = 0;
                U16(I32(at + 0x4) + OBJ_HITS) = 1;
                object_set_frame(I32(at + 0x4), EFFECT_FRAMES + (octoboss_set + 42) * FRAME_SIZE);
                uint32_t part_n8 = U32(at + 0x4);
                U16(part_n8 + OBJ_FLAGS) |= 0x4008;
                I32(at + 0x50) = 1;
                do {
                    uint32_t part_n9 = U16(at + 0x50) << 2;
                    I32(at + 0x1C) = part_n9;
                    I32(I32(part_n9 + at + OBJ_SPAWN_X) + OBJ_X) = I32(part3 + OBJ_X);
                    int32_t octoboss_set2 = I32(OCTOBOSS_SET);
                    I32(I32(at + I32(at + 0x1C) + 0x4) + OBJ_Y) = I32(I32(at + I32(at + 0x1C)) + OBJ_BOTTOM) - I32(0x28B040 + octoboss_set2 * FRAME_SIZE);
                    U8(I32(at + I32(at + 0x1C) + 0x4) + OBJ_FACING) = 0;
                    U16(I32(at + I32(at + 0x1C) + 0x4) + OBJ_STEPS) = 0;
                    U16(I32(at + I32(at + 0x1C) + 0x4) + OBJ_HITS) = 1;
                    object_set_frame(I32(at + I32(at + 0x1C) + 0x4), EFFECT_FRAMES + (octoboss_set2 + 42) * FRAME_SIZE);
                    uint32_t part_n10 = U32(at + I32(at + 0x1C) + 0x4);
                    U16(part_n10 + OBJ_FLAGS) |= 0x4008;
                    I32(at + 0x50)++;
                } while (U16(at + 0x50) < 6);
                U8(part3 + OBJ_STATE) &= ~0xC0;
                U8(part3 + OBJ_STATE) |= 0x80;
                n11 = part3;
                part_n6 = obj;
                goto L9;
            }
            if (!(U8(part3 + OBJ_STATE) & 0x80)) {
                if (!(U8(part3 + OBJ_STATE + 1) & 1)) {
                    n11 = part3;
                    part_n6 = obj;
                    goto L9;
                }
                int32_t k = 0;
                for (;;) {
                    U16(I32(at + (uint16_t)k * 4 + 0x4) + OBJ_FLAGS) = 0;
                    if ((uint16_t)(k + 1) >= 6)
                        break;
                    k++;
                }
                U8(part3 + OBJ_STATE + 1) &= ~1;
                n11 = part3;
                part_n6 = obj;
                goto L9;
            }
            I32(at + 0x48) = 0;
            n11 = part3;
            part_n6 = obj;
L10:;
            part_n7 = U16(at + 0x48) << 2;
            uint32_t part_n11 = U32(part_n7 + at + OBJ_SPAWN_X);
            uint32_t steps = I16(part_n11 + OBJ_STEPS) >> 1;
            I32(PALETTE_TYPE) = steps;
            U16(part_n11 + OBJ_STEPS)++;
            I32(at + 0x28) = steps;
            if (steps > 3) {
                int32_t n12 = U16(at + 0x48);
                uint32_t part_n12 = U32(at + (uint16_t)n12 * 4 + 0x4);
                U8(part_n12 + OBJ_FACING) ^= 0x80;
                U16(I32(at + (uint16_t)n12 * 4 + 0x4) + OBJ_STEPS) = 0;
                octoboss_set3 = I32(OCTOBOSS_SET) + 42;
                goto L11;
            }
            I32(at + 0x20) = I32(OCTOBOSS_SET) * FRAME_SIZE + 0xE70;
            switch (steps) {
            case 0: case 3:
                n10 = EFFECT_FRAMES + I32(at + 0x20);
                goto L6;
            case 1:
                goto L7;
            case 2:
                break;
            }
L8:;
            uint32_t part_n13 = U32(part_n7 + at + OBJ_SPAWN_X);
            int32_t n13 = I32(at + 0x28);
            if (I16(part_n13 + OBJ_STEPS) == n13 + n13)
                U8(part_n13 + OBJ_FACING) ^= 0x80;
L7:;
            octoboss_set3 = I32(OCTOBOSS_SET) + 43;
            goto L11;
L6:;
            goto L12;
L11:;
            n10 = EFFECT_FRAMES + octoboss_set3 * FRAME_SIZE;
L12:;
            object_set_frame(I32(at + U16(at + 0x48) * 4 + 0x4), n10);
            I32(at + 0x48)++;
            if (U16(at + 0x48) < 6)
                goto L10;
            if (!U16(I32(at + 0x4) + OBJ_STEPS))
                e_sound_play(68);
L9:;
            I32(PUSH_X) = 0;
            I32(PUSH_Y) = 0;
            if (U8(n11 + 0x19) & 1) {
                U8(obj + OBJ_FLAGS) |= 8;
                octopus_turn(part_n6);
                I32(PROBE_W) = 4;
                I32(obj + OBJ_SPEED_X) = 0;
                if (I32(obj + OBJ_Y) >= I32(part_n6 + OBJ_CHECK_TOP))
                    U16(LAND_HIT) = ASM(0x035F87 /* layer_render */, obj, 1, 3);
                else {
                    int32_t probe_w = I32(PROBE_W);
                    I32(obj + OBJ_SPEED_Y) = probe_w;
                    I32(PUSH_Y) = probe_w;
                    U16(LAND_HIT) = 0;
                }
                I32(obj + OBJ_X) += I32(PUSH_X);
                I32(obj + OBJ_Y) += I32(PUSH_Y);
                if (U8(LAND_HIT) & 4) {
                    object_set_frame(obj, EFFECT_FRAMES + (I32(OCTOBOSS_SET) + 1) * FRAME_SIZE);
                    U16(n11 + 0x19) &= ~0x8001;
                    U8(n11 + 0x1A) |= 0x80;
                } else
                    object_set_frame(obj, EFFECT_FRAMES + (I32(OCTOBOSS_SET) + 3) * FRAME_SIZE);
                object_spawn_at(n11, obj, 0, 0, EFFECT_FRAMES + I32(OCTOBOSS_SET) * FRAME_SIZE);
                object_attach(I32(at + 0x44), n11, EFFECT_FRAMES + ((I16(n11 + 0x7D) >> 2) + I32(OCTOBOSS_SET) + 19) * FRAME_SIZE, 1);
                object_attach(I32(at + 0x40), n11, EFFECT_FRAMES + ((I16(n11 + 0x7D) >> 2) + I32(OCTOBOSS_SET) + 19) * FRAME_SIZE, 2);
                object_attach(I32(at + 0x38), n11, EFFECT_FRAMES + (I32(OCTOBOSS_SET) + (I16(n11 + 0x7D) >> 2) + 61) * FRAME_SIZE, 3);
                object_attach(I32(at + 0x3C), n11, EFFECT_FRAMES + (I32(OCTOBOSS_SET) + (I16(n11 + 0x7D) >> 2) + 61) * FRAME_SIZE, 4);
                U16(n11 + 0x7D)++;
                if (I16(n11 + 0x7D) > 27)
                    U16(n11 + 0x7D) = 0;
            } else if (U8(n11 + 0x1A) & 0x10) {
                int32_t steps2 = I16(n11 + 0x7D) >> 2;
                I32(PALETTE_TYPE) = steps2;
                object_set_frame(n11, EFFECT_FRAMES + (U16(OCTOPUS_POSE_FRAMES + steps2 * 12) + I32(OCTOBOSS_SET)) * FRAME_SIZE);
                object_set_frame(obj, EFFECT_FRAMES + (U16(OCTOPUS_POSE_FRAMES + 2 + I32(PALETTE_TYPE) * 12) + I32(OCTOBOSS_SET)) * FRAME_SIZE);
                object_attach(I32(at + 0x44), n11, EFFECT_FRAMES + (U16(OCTOPUS_POSE_FRAMES + 4 + I32(PALETTE_TYPE) * 12) + I32(OCTOBOSS_SET)) * FRAME_SIZE, 1);
                object_attach(I32(at + 0x40), n11, EFFECT_FRAMES + (U16(0x13EE66 + I32(PALETTE_TYPE) * 12) + I32(OCTOBOSS_SET)) * FRAME_SIZE, 2);
                object_attach(I32(at + 0x38), n11, EFFECT_FRAMES + (U16(0x13EE68 + I32(PALETTE_TYPE) * 12) + I32(OCTOBOSS_SET)) * FRAME_SIZE, 3);
                object_attach(I32(at + 0x3C), n11, EFFECT_FRAMES + (U16(0x13EE6A + I32(PALETTE_TYPE) * 12) + I32(OCTOBOSS_SET)) * FRAME_SIZE, 4);
                U16(n11 + 0x7D)++;
                if (I16(n11 + 0x7D) > 71) {
                    U8(n11 + 0x1A) |= 0x80;
                    U8(n11 + 0x1A) &= ~0x10;
                }
                int32_t hits = U16(n11 + 0x15);
                if ((int16_t)hits <= 32) {
                    if ((int16_t)hits >= 32)
                        goto L13;
                    U16(n11 + 0x15)++;
                } else
                    U16(n11 + 0x15) = 1;
                e_sound_play(30);
            } else if (U8(obj + OBJ_STATE) & 4) {
                U8(obj + OBJ_FLAGS) |= 8;
                int32_t steps3 = I16(obj + OBJ_STEPS) >> 2;
                I32(PALETTE_TYPE) = steps3;
                switch (steps3) {
                case 0: {
                    if (!U16(obj + OBJ_STEPS)) {
                        I32(OCTOPUS_BACK_ARM_KEPT) = U32(I32(at + 0x44) + OBJ_FRAME);
                        I32(OCTOPUS_BACK_LOW_KEPT) = U32(I32(at + 0x38) + OBJ_FRAME);
                        I32(OCTOPUS_FRONT_ARM_KEPT) = U32(I32(at + 0x40) + OBJ_FRAME);
                        I32(OCTOPUS_FRONT_LOW_KEPT) = U32(I32(at + 0x3C) + OBJ_FRAME);
                        I32(OCTOPUS_BODY_KEPT) = U32(n11 + 0x1D);
                        I32(OCTOPUS_LEGS_KEPT) = U32(obj + OBJ_FRAME);
                        if (!I32(obj + OBJ_SPEED_Y))
                            I32(obj + OBJ_Y) -= 2;
                    }
                    object_set_frame(obj, EFFECT_FRAMES + (I32(OCTOBOSS_SET) + 2) * FRAME_SIZE);
                    object_spawn_at(n11, obj, 0, 0, EFFECT_FRAMES + I32(OCTOBOSS_SET) * FRAME_SIZE);
                    uint32_t part_n14 = U32(at + 0x2C);
                    U8(part_n14 + OBJ_FLAGS) |= 8;
                    object_spawn_at(I32(at + 0x2C), n11, 0, 0, EFFECT_FRAMES + (I32(OCTOBOSS_SET) + 98) * FRAME_SIZE);
                    break;
                }
                case 1:
                    if (!I32(obj + OBJ_SPEED_Y) && U16(obj + OBJ_STEPS) == 4)
                        I32(obj + OBJ_Y) -= 2;
                    object_set_frame(obj, EFFECT_FRAMES + (I32(OCTOBOSS_SET) + 2) * FRAME_SIZE);
                    object_spawn_at(n11, obj, 0, 0, EFFECT_FRAMES + I32(OCTOBOSS_SET) * FRAME_SIZE);
                    object_spawn_at(I32(at + 0x2C), n11, 0, 0, EFFECT_FRAMES + (I32(OCTOBOSS_SET) + 98) * FRAME_SIZE);
                    object_set_frame(obj, EFFECT_FRAMES + (I32(OCTOBOSS_SET) + 2) * FRAME_SIZE);
                    object_attach(I32(at + 0x44), n11, EFFECT_FRAMES + (I32(OCTOBOSS_SET) + 95) * FRAME_SIZE, 1);
                    object_attach(I32(at + 0x40), n11, EFFECT_FRAMES + (I32(OCTOBOSS_SET) + 95) * FRAME_SIZE, 2);
                    object_attach(I32(at + 0x38), n11, EFFECT_FRAMES + (I32(OCTOBOSS_SET) + 97) * FRAME_SIZE, 3);
                    octoboss_set4 = I32(OCTOBOSS_SET) + 97;
                    goto L14;
                case 2:
                    if (!I32(obj + OBJ_SPEED_Y) && U16(obj + OBJ_STEPS) == 8)
                        I32(obj + OBJ_Y) += steps3;
                    object_set_frame(obj, EFFECT_FRAMES + (I32(OCTOBOSS_SET) + 2) * FRAME_SIZE);
                    object_spawn_at(n11, obj, 0, 0, EFFECT_FRAMES + I32(OCTOBOSS_SET) * FRAME_SIZE);
                    object_spawn_at(I32(at + 0x2C), n11, 0, 0, EFFECT_FRAMES + (I32(OCTOBOSS_SET) + 98) * FRAME_SIZE);
                    object_set_frame(obj, EFFECT_FRAMES + (I32(OCTOBOSS_SET) + 2) * FRAME_SIZE);
                    break;
                default: {
                    if (!I32(obj + OBJ_SPEED_Y))
                        I32(obj + OBJ_Y) += 2;
                    object_set_frame(obj, I32(OCTOPUS_LEGS_KEPT));
                    object_spawn_at(n11, obj, 0, 0, I32(OCTOPUS_BODY_KEPT));
                    object_attach(I32(at + 0x44), n11, I32(OCTOPUS_BACK_ARM_KEPT), 1);
                    object_attach(I32(at + 0x40), n11, I32(OCTOPUS_FRONT_ARM_KEPT), 2);
                    object_attach(I32(at + 0x38), n11, I32(OCTOPUS_BACK_LOW_KEPT), 3);
                    object_attach(I32(at + 0x3C), n11, I32(OCTOPUS_FRONT_LOW_KEPT), 4);
                    uint32_t part_n15 = U32(at + 0x2C);
                    U8(part_n15 + OBJ_FLAGS) &= ~8;
                    U16(obj + OBJ_STEPS) = U16(OCTOPUS_STEPS_KEPT);
                    U8(obj + OBJ_STATE) &= ~4;
                    goto L13;
                }
                }
                object_attach(I32(at + 0x44), n11, EFFECT_FRAMES + (I32(OCTOBOSS_SET) + 94) * FRAME_SIZE, 1);
                object_attach(I32(at + 0x40), n11, EFFECT_FRAMES + (I32(OCTOBOSS_SET) + 94) * FRAME_SIZE, 2);
                object_attach(I32(at + 0x38), n11, EFFECT_FRAMES + (I32(OCTOBOSS_SET) + 96) * FRAME_SIZE, 3);
                octoboss_set4 = I32(OCTOBOSS_SET) + 96;
L14:;
                object_attach(I32(at + 0x3C), n11, EFFECT_FRAMES + octoboss_set4 * FRAME_SIZE, 4);
                U16(obj + OBJ_STEPS)++;
            } else if (U8(n11 + 0x19) & 4) {
                octopus_turn(part_n6);
                I32(PUSH_X) = I32(n11 + 0xA2);
                I32(PUSH_Y) = I32(n11 + 0xA6);
                I32(obj + OBJ_SPEED_X) = 0;
                I32(obj + OBJ_SPEED_Y) = 0;
                U16(LAND_HIT) = ASM(0x035F87 /* layer_render */, obj, 1, 1);
                I32(obj + OBJ_X) += I32(PUSH_X);
                I32(obj + OBJ_Y) += I32(PUSH_Y);
                object_set_frame(obj, EFFECT_FRAMES + (I32(OCTOBOSS_SET) + 3) * FRAME_SIZE);
                object_spawn_at(n11, obj, 0, 0, EFFECT_FRAMES + I32(OCTOBOSS_SET) * FRAME_SIZE);
                object_attach(I32(at + 0x44), n11, EFFECT_FRAMES + (I32(OCTOBOSS_SET) + 19) * FRAME_SIZE, 1);
                object_attach(I32(at + 0x40), n11, EFFECT_FRAMES + (I32(OCTOBOSS_SET) + 19) * FRAME_SIZE, 2);
                object_attach(I32(at + 0x38), n11, EFFECT_FRAMES + (I32(OCTOBOSS_SET) + 61) * FRAME_SIZE, 3);
                object_attach(I32(at + 0x3C), n11, EFFECT_FRAMES + (I32(OCTOBOSS_SET) + 61) * FRAME_SIZE, 4);
                U8(n11 + 0x1A) |= 0x80;
                U8(n11 + 0x19) &= ~4;
            } else if (U8(n11 + 0x19) & 8) {
                octopus_turn(part_n6);
                U16(LAND_HIT) = ASM(0x035F87 /* layer_render */, obj, 1, 1);
                I32(obj + OBJ_X) += I32(PUSH_X);
                I32(obj + OBJ_Y) += I32(PUSH_Y);
                object_set_frame(obj, EFFECT_FRAMES + (I32(OCTOBOSS_SET) + 3) * FRAME_SIZE);
                object_spawn_at(n11, obj, 0, 0, EFFECT_FRAMES + I32(OCTOBOSS_SET) * FRAME_SIZE);
                object_attach(I32(at + 0x44), n11, EFFECT_FRAMES + (I32(OCTOBOSS_SET) + 19) * FRAME_SIZE, 1);
                object_attach(I32(at + 0x40), n11, EFFECT_FRAMES + (I32(OCTOBOSS_SET) + 19) * FRAME_SIZE, 2);
                object_attach(I32(at + 0x38), n11, EFFECT_FRAMES + (I32(OCTOBOSS_SET) + 61) * FRAME_SIZE, 3);
                object_attach(I32(at + 0x3C), n11, EFFECT_FRAMES + (I32(OCTOBOSS_SET) + 61) * FRAME_SIZE, 4);
                if (I32(obj + OBJ_SPEED_Y) > 0) {
                    U8(n11 + 0x1A) |= 0x80;
                    U8(n11 + 0x19) &= ~8;
                }
            } else if (U8(n11 + 0x19) & 0x10) {
                octopus_turn(part_n6);
                U16(LAND_HIT) = ASM(0x035F87 /* layer_render */, obj, 1, 1);
                I32(obj + OBJ_X) += I32(PUSH_X);
                I32(obj + OBJ_Y) += I32(PUSH_Y);
                if (U8(LAND_HIT) & 4) {
                    object_set_frame(obj, EFFECT_FRAMES + (I32(OCTOBOSS_SET) + 1) * FRAME_SIZE);
                    U8(n11 + 0x19) &= ~0x10;
                    U8(n11 + 0x1A) |= 0x80;
                } else
                    object_set_frame(obj, EFFECT_FRAMES + (I32(OCTOBOSS_SET) + 3) * FRAME_SIZE);
                object_spawn_at(n11, obj, 0, 0, EFFECT_FRAMES + I32(OCTOBOSS_SET) * FRAME_SIZE);
                object_attach(I32(at + 0x44), n11, EFFECT_FRAMES + (I32(OCTOBOSS_SET) + 19) * FRAME_SIZE, 1);
                object_attach(I32(at + 0x40), n11, EFFECT_FRAMES + (I32(OCTOBOSS_SET) + 19) * FRAME_SIZE, 2);
                object_attach(I32(at + 0x38), n11, EFFECT_FRAMES + (I32(OCTOBOSS_SET) + 61) * FRAME_SIZE, 3);
                object_attach(I32(at + 0x3C), n11, EFFECT_FRAMES + (I32(OCTOBOSS_SET) + 61) * FRAME_SIZE, 4);
            } else {
                if (U8(n11 + 0x1A) & 0x40) {
                    octopus_turn(part_n6);
                    object_spawn_at(n11, obj, 0, U16(OCTOPUS_SETTLE_BOB + (I16(n11 + 0x7D) >> 2) * 2), EFFECT_FRAMES + I32(OCTOBOSS_SET) * FRAME_SIZE);
                    object_attach(I32(at + 0x44), n11, EFFECT_FRAMES + ((I16(n11 + 0x7D) >> 2) + I32(OCTOBOSS_SET) + 26) * FRAME_SIZE, 1);
                    object_attach(I32(at + 0x40), n11, EFFECT_FRAMES + ((I16(n11 + 0x7D) >> 2) + I32(OCTOBOSS_SET) + 26) * FRAME_SIZE, 2);
                    object_attach(I32(at + 0x38), n11, EFFECT_FRAMES + ((I16(n11 + 0x7D) >> 2) + I32(OCTOBOSS_SET) + 68) * FRAME_SIZE, 3);
                    object_attach(I32(at + 0x3C), n11, EFFECT_FRAMES + (I32(OCTOBOSS_SET) + (I16(n11 + 0x7D) >> 2) + 68) * FRAME_SIZE, 4);
                    U16(n11 + 0x7D)++;
                    if (I16(n11 + 0x7D) <= 11)
                        goto L13;
                    U8(n11 + 0x1A) &= ~0xC0;
                } else {
                    if (U8(n11 + 0x1A) & 0x20) {
                        U8(obj + OBJ_FLAGS) |= 8;
                        I32(PUSH_X) = I32(n11 + 0xA2) << 2;
                        I32(PUSH_Y) = I32(n11 + 0xA6) << 2;
                        U16(LAND_HIT) = ASM(0x035F87 /* layer_render */, obj, 1, 0);
                        I32(obj + OBJ_X) += I32(PUSH_X);
                        I32(obj + OBJ_Y) += I32(PUSH_Y);
                        object_set_frame(obj, EFFECT_FRAMES + (I32(OCTOBOSS_SET) + 3) * FRAME_SIZE);
                        object_spawn_at(n11, obj, 0, 0, EFFECT_FRAMES + I32(OCTOBOSS_SET) * FRAME_SIZE);
                        object_attach(I32(at + 0x44), n11, EFFECT_FRAMES + ((I16(n11 + 0x7D) >> 2) + I32(OCTOBOSS_SET) + 19) * FRAME_SIZE, 1);
                        object_attach(I32(at + 0x40), n11, EFFECT_FRAMES + ((I16(n11 + 0x7D) >> 2) + I32(OCTOBOSS_SET) + 19) * FRAME_SIZE, 2);
                        object_attach(I32(at + 0x38), n11, EFFECT_FRAMES + ((I16(n11 + 0x7D) >> 2) + I32(OCTOBOSS_SET) + 61) * FRAME_SIZE, 3);
                        object_attach(I32(at + 0x3C), n11, EFFECT_FRAMES + ((I16(n11 + 0x7D) >> 2) + I32(OCTOBOSS_SET) + 61) * FRAME_SIZE, 4);
                        U16(n11 + 0x7D)++;
                        if (I16(n11 + 0x7D) > 27)
                            U16(n11 + 0x7D) = 0;
                        if (!(U8(LAND_HIT) & 0x20))
                            goto L13;
                        U8(n11 + 0x1A) |= 0x80;
                        U8(n11 + 0x1A) &= ~0x20;
                        goto L13;
                    }
                    if (U8(n11 + 0x19) & 2) {
                        U8(obj + OBJ_FLAGS) &= ~8;
                        U8(PLAYER_HIT_SIDE) |= 0x20;
                        if (I32(PLAYER + OBJ_X) <= I32(n11 + 0x25)) {
                            I32(PLAYER + OBJ_SPEED_X) += 3;
                            if (U8(KEYS_HELD) & 2 && I32(PLAYER + OBJ_SPEED_X) > 1)
                                I32(PLAYER + OBJ_SPEED_X) = 1;
                        } else {
                            I32(PLAYER + OBJ_SPEED_X) -= 3;
                            if (U8(KEYS_HELD) & 1 && I32(PLAYER + OBJ_SPEED_X) < -1)
                                I32(PLAYER + OBJ_SPEED_X) = -1;
                        }
                        I32(n11 + 0x31) += I32(n11 + 0xA6);
                        int32_t steps4 = I16(n11 + 0x7D) >> 2;
                        I32(PALETTE_TYPE) = steps4;
                        object_set_frame(n11, EFFECT_FRAMES + (U16(OCTOPUS_SPIN_FRAMES + steps4 * 10) + I32(OCTOBOSS_SET)) * FRAME_SIZE);
                        object_attach(I32(at + 0x44), n11, EFFECT_FRAMES + (U16(OCTOPUS_SPIN_FRAMES + 2 + I32(PALETTE_TYPE) * 10) + I32(OCTOBOSS_SET)) * FRAME_SIZE, 1);
                        object_attach(I32(at + 0x40), n11, EFFECT_FRAMES + (U16(OCTOPUS_SPIN_FRAMES + 4 + I32(PALETTE_TYPE) * 10) + I32(OCTOBOSS_SET)) * FRAME_SIZE, 2);
                        object_attach(I32(at + 0x38), n11, EFFECT_FRAMES + (U16(0x13EE16 + I32(PALETTE_TYPE) * 10) + I32(OCTOBOSS_SET)) * FRAME_SIZE, 3);
                        object_attach(I32(at + 0x3C), n11, EFFECT_FRAMES + (U16(0x13EE18 + I32(PALETTE_TYPE) * 10) + I32(OCTOBOSS_SET)) * FRAME_SIZE, 4);
                        if (U16(n11 + 0x7D) == 8)
                            U8(n11 + 0x7F) ^= 0x80;
                        if (U16(n11 + 0x7D) == 20)
                            U8(n11 + 0x7F) ^= 0x80;
                        U16(n11 + 0x7D)++;
                        if (I16(n11 + 0x7D) > 31)
                            U16(n11 + 0x7D) = 0;
                        if (I32(n11 + 0x2D) <= I32(part_n6 + OBJ_CHECK_TOP) && I32(n11 + 0xA6) < 0) {
                            object_set_frame(n11, EFFECT_FRAMES + I32(OCTOBOSS_SET) * FRAME_SIZE);
                            object_spawn_at(obj, n11, 0, 0, EFFECT_FRAMES + (I32(OCTOBOSS_SET) + 3) * FRAME_SIZE);
                            U8(obj + OBJ_FLAGS) |= 8;
                            U16(n11 + 0x19) &= ~0x8182;
                            U8(n11 + 0x1A) |= 0x81;
                            U16(n11 + 0x13) = 12;
                            anim_goto(LAUNCH_OCTOPUS_SCRIPT, part_n6, 0x8005);
                            goto L13;
                        }
                        if (I32(n11 + 0x35) >= I32(part_n6 + OBJ_CHECK_BOTTOM) && I32(n11 + 0xA6) > 0)
                            I32(n11 + 0xA6) = -4;
                        if (I32(n11 + 0x25) - 16 > I32(PLAYER + OBJ_X) || I32(n11 + 0x25) + 16 < I32(PLAYER + OBJ_X) || I32(n11 + 0x35) - 8 > I32(PLAYER + OBJ_Y) || I32(n11 + 0x35) + 16 < I32(PLAYER + OBJ_Y) || I32(PLAYER) != 3)
                            goto L13;
                        object_set_frame(n11, EFFECT_FRAMES + I32(OCTOBOSS_SET) * FRAME_SIZE);
                        object_spawn_at(obj, n11, 0, 0, EFFECT_FRAMES + (I32(OCTOBOSS_SET) + 3) * FRAME_SIZE);
                        U8(obj + OBJ_FLAGS) |= 8;
                        U16(n11 + 0x19) &= ~0x8182;
                        U8(n11 + 0x1A) |= 0x81;
                        U16(n11 + 0x13) = 12;
                        U8(PLAYER_STATUS) |= 0x20;
                        goto L13;
                    }
                    if (U8(n11 + 0xD) & 1) {
                        U8(obj + OBJ_FLAGS) &= ~8;
                        int32_t steps5 = I16(n11 + 0x7D) >> 2;
                        I32(PALETTE_TYPE) = steps5;
                        object_set_frame(n11, EFFECT_FRAMES + (I32(OCTOBOSS_SET) + I32(OCTOPUS_HOLD_FRAMES + steps5 * 4) + 9) * FRAME_SIZE);
                        I32(PLAYER + OBJ_X) = I32(n11 + 0x49);
                        I32(PLAYER + OBJ_Y) = I32(n11 + 0x4D);
                        U16(n11 + 0x7D)++;
                        if (I16(n11 + 0x7D) > 4)
                            object_set_frame(PLAYER, X_FRAME_73);
                        else {
                            object_set_frame(PLAYER, X_FRAME_72);
                            if (U16(n11 + 0x7D) == 1) {
                                U16(PLAYER_ENERGY)--;
                                if (I16(PLAYER_ENERGY) <= 0) {
                                    U8(n11 + 0xD) &= ~1;
                                    U8(n11 + 0x1A) |= 0x80;
                                    I32(n11 + 0xA2) = 0;
                                    I32(n11 + 0xA6) = -1;
                                    U16(n11 + 0x7D) = 0;
                                    I32(PLAYER) = 3;
                                }
                                e_sound_play(75);
                            }
                        }
                        if (I16(n11 + 0x7D) > 15)
                            U16(n11 + 0x7D) = 0;
                        U16(n11 + 0x7B)++;
                        if (I16(n11 + 0x7B) <= 64)
                            goto L13;
                        if (ASM0(0x072981 /* rand */) & 1 && U8(KEYS_HELD) & 0x30) {
                            U8(n11 + 0xD) &= ~1;
                            U8(n11 + 0x1A) |= 0x80;
                            I32(n11 + 0xA2) = 0;
                            I32(n11 + 0xA6) = -1;
                            U16(n11 + 0x7D) = 0;
                            I32(PLAYER) = 3;
                        }
                        U16(n11 + 0x7B) = 64;
                        goto L13;
                    }
                    if (U8(n11 + 0x1A) & 2) {
                        octopus_turn(part_n6);
                        object_spawn_at(n11, obj, 0, U16(OCTOPUS_LAUNCH_BOB + (I16(n11 + 0x7D) >> 2) * 2), EFFECT_FRAMES + I32(OCTOBOSS_SET) * FRAME_SIZE);
                        object_attach(I32(at + 0x44), n11, EFFECT_FRAMES + ((I16(n11 + 0x7D) >> 2) + I32(OCTOBOSS_SET) + 29) * FRAME_SIZE, 1);
                        object_attach(I32(at + 0x40), n11, EFFECT_FRAMES + ((I16(n11 + 0x7D) >> 2) + I32(OCTOBOSS_SET) + 29) * FRAME_SIZE, 2);
                        object_attach(I32(at + 0x38), n11, EFFECT_FRAMES + ((I16(n11 + 0x7D) >> 2) + I32(OCTOBOSS_SET) + 71) * FRAME_SIZE, 3);
                        object_attach(I32(at + 0x3C), n11, EFFECT_FRAMES + ((I16(n11 + 0x7D) >> 2) + I32(OCTOBOSS_SET) + 71) * FRAME_SIZE, 4);
                        if (U16(n11 + 0x7D) == 36) {
                            I32(SPAWNER + OBJ_X) = I32(I32(at + 0x44) + 0x49);
                            I32(SPAWNER + OBJ_Y) = I32(I32(at + 0x44) + 0x4D);
                            U8(SPAWNER + OBJ_FACING) = U8(n11 + 0x7F) ^ 0x80;
                            if (U8(n11 + 0x7F) & 0x80)
                                n14 = 0;
                            else
                                n14 = 8;
                            I32(SPAWNER + OBJ_AIM_X) = n14;
                            object_spawn(SPAWNER, 48);
                            I32(SPAWNER + OBJ_X) = I32(I32(at + 0x40) + 0x49);
                            I32(SPAWNER + OBJ_Y) = I32(I32(at + 0x40) + 0x4D);
                            U8(SPAWNER + OBJ_FACING) = U8(n11 + 0x7F) ^ 0x80;
                            if (U8(n11 + 0x7F) & 0x80)
                                n15 = 8;
                            else
                                n15 = 0;
                            I32(SPAWNER + OBJ_AIM_X) = n15;
                            object_spawn(SPAWNER, 48);
                            I32(SPAWNER + OBJ_X) = I32(I32(at + 0x38) + 0x49);
                            I32(SPAWNER + OBJ_Y) = I32(I32(at + 0x38) + 0x4D);
                            U8(SPAWNER + OBJ_FACING) = U8(n11 + 0x7F) ^ 0x80;
                            if (U8(n11 + 0x7F) & 0x80)
                                n16 = 0;
                            else
                                n16 = 8;
                            I32(SPAWNER + OBJ_AIM_X) = n16;
                            object_spawn(SPAWNER, 48);
                            I32(SPAWNER + OBJ_X) = I32(I32(at + 0x3C) + 0x49);
                            I32(SPAWNER + OBJ_Y) = I32(I32(at + 0x3C) + 0x4D);
                            U8(SPAWNER + OBJ_FACING) = U8(n11 + 0x7F) ^ 0x80;
                            if (U8(n11 + 0x7F) & 0x80)
                                n17 = 8;
                            else
                                n17 = 0;
                            I32(SPAWNER + OBJ_AIM_X) = n17;
                            object_spawn(SPAWNER, 48);
                            e_sound_play(74);
                        }
                        U16(n11 + 0x7D)++;
                        if (I16(n11 + 0x7D) <= 51)
                            goto L13;
                        U8(n11 + 0x1A) &= ~0x82;
                    } else if (U8(obj + OBJ_STATE) & 2) {
                        octopus_turn(part_n6);
                        if (!U16(obj + OBJ_STEPS)) {
                            uint32_t part_n16 = U32(at + 0x34);
                            U8(part_n16 + OBJ_FLAGS) |= 8;
                            object_spawn_at(I32(at + 0x34), n11, 0, 0, EFFECT_FRAMES + (I32(OCTOBOSS_SET) + 85) * FRAME_SIZE);
                            int32_t n18 = I32(at + 0x34);
                            octopus_missiles(I32(n18 + 0x49), I32(n18 + 0x4D), I8(I32(at + 0x34) + OBJ_FACING));
                            U8(n11 + 0x1A) |= 4;
                            U16(I32(at + 0x34) + OBJ_STEPS) = 30;
                        }
                        object_spawn_at(n11, obj, 0, U16(OCTOPUS_PORT_BOB + (I16(obj + OBJ_STEPS) >> 2) * 2), EFFECT_FRAMES + I32(OCTOBOSS_SET) * FRAME_SIZE);
                        object_attach(I32(at + 0x44), n11, EFFECT_FRAMES + (I32(OCTOBOSS_SET) + 19) * FRAME_SIZE, 1);
                        object_attach(I32(at + 0x40), n11, EFFECT_FRAMES + (I32(OCTOBOSS_SET) + 19) * FRAME_SIZE, 2);
                        object_attach(I32(at + 0x38), n11, EFFECT_FRAMES + (I32(OCTOBOSS_SET) + 61) * FRAME_SIZE, 3);
                        object_attach(I32(at + 0x3C), n11, EFFECT_FRAMES + (I32(OCTOBOSS_SET) + 61) * FRAME_SIZE, 4);
                        U16(obj + OBJ_STEPS)++;
                        if (I16(obj + OBJ_STEPS) <= 19)
                            goto L13;
                        U8(obj + OBJ_STATE) &= ~2;
                    } else {
                        if (!(U8(obj + OBJ_STATE) & 1))
                            goto L13;
                        octopus_turn(part_n6);
                        if (!U16(obj + OBJ_STEPS)) {
                            uint32_t part_n17 = U32(at + 0x30);
                            U8(part_n17 + OBJ_FLAGS) |= 8;
                            object_spawn_at(I32(at + 0x30), n11, 0, 0, EFFECT_FRAMES + (I32(OCTOBOSS_SET) + 84) * FRAME_SIZE);
                            int32_t n19 = I32(at + 0x30);
                            octopus_missiles(I32(n19 + 0x49), I32(n19 + 0x4D), I8(I32(at + 0x30) + OBJ_FACING));
                            U8(n11 + 0x1A) |= 8;
                            U16(I32(at + 0x30) + OBJ_STEPS) = 30;
                        }
                        object_spawn_at(n11, obj, 0, U16(OCTOPUS_PORT_BOB + (I16(obj + OBJ_STEPS) >> 2) * 2), EFFECT_FRAMES + I32(OCTOBOSS_SET) * FRAME_SIZE);
                        object_attach(I32(at + 0x44), n11, EFFECT_FRAMES + (I32(OCTOBOSS_SET) + 19) * FRAME_SIZE, 1);
                        object_attach(I32(at + 0x40), n11, EFFECT_FRAMES + (I32(OCTOBOSS_SET) + 19) * FRAME_SIZE, 2);
                        object_attach(I32(at + 0x38), n11, EFFECT_FRAMES + (I32(OCTOBOSS_SET) + 61) * FRAME_SIZE, 3);
                        object_attach(I32(at + 0x3C), n11, EFFECT_FRAMES + (I32(OCTOBOSS_SET) + 61) * FRAME_SIZE, 4);
                        U16(obj + OBJ_STEPS)++;
                        if (I16(obj + OBJ_STEPS) <= 19)
                            goto L13;
                        U8(obj + OBJ_STATE) &= ~1;
                    }
                }
                U8(n11 + 0x1A) |= 0x80;
            }
L13:;
            if (U8(n11 + 0x1A) & 4) {
                object_spawn_at(I32(at + 0x34), n11, 0, 0, EFFECT_FRAMES + (I32(OCTOBOSS_SET) + 85) * FRAME_SIZE);
                int32_t n20 = U16(I32(at + 0x34) + OBJ_STEPS);
                uint32_t part_n18 = U32(at + 0x34);
                U16(part_n18 + OBJ_STEPS) = n20 - 1;
                if ((uint16_t)n20 == 0) {
                    U8(n11 + 0x1A) &= ~4;
                    U8(part_n18 + OBJ_FLAGS) &= ~8;
                }
            }
            if (U8(n11 + 0x1A) & 8) {
                object_spawn_at(I32(at + 0x30), n11, 0, 0, EFFECT_FRAMES + (I32(OCTOBOSS_SET) + 84) * FRAME_SIZE);
                int32_t n21 = U16(I32(at + 0x30) + OBJ_STEPS);
                uint32_t part_n19 = U32(at + 0x30);
                U16(part_n19 + OBJ_STEPS) = n21 - 1;
                if ((uint16_t)n21 == 0) {
                    U8(n11 + 0x1A) &= ~8;
                    U8(part_n19 + OBJ_FLAGS) &= ~8;
                }
            }
            if (U8(n11 + 0xD) & 1) {
                uint32_t part_n20 = U32(at + 0x44);
                U8(part_n20 + OBJ_FLAGS) &= ~8;
                uint32_t part_n21 = U32(at + 0x40);
                U8(part_n21 + OBJ_FLAGS) &= ~8;
                uint32_t part_n22 = U32(at + 0x38);
                U8(part_n22 + OBJ_FLAGS) &= ~8;
                uint32_t part_n23 = U32(at + 0x3C);
                U8(part_n23 + OBJ_FLAGS) &= ~8;
            } else {
                uint32_t part_n24 = U32(at + 0x44);
                U8(part_n24 + OBJ_FLAGS) |= 8;
                uint32_t part_n25 = U32(at + 0x40);
                U8(part_n25 + OBJ_FLAGS) |= 8;
                uint32_t part_n26 = U32(at + 0x38);
                U8(part_n26 + OBJ_FLAGS) |= 8;
                uint32_t part_n27 = U32(at + 0x3C);
                U8(part_n27 + OBJ_FLAGS) |= 8;
            }
            if (I16(n11 + 0x15) <= 32)
                meter_draw(0x12C, 56, I16(n11 + 0x15), 32, BOSS_BAR_FRAME);
            e_object_flash(n11);
            if (!(U8(n11 + 0xD) & 1) || I32(n11 + 0x35) - 8 > I32(PLAYER + OBJ_Y))
                object_hurt_player(n11);
        }
    } else {
        int32_t player_x = I32(PLAYER + OBJ_X);
        if (player_x >= I32(obj + OBJ_CHECK_LEFT) && player_x <= I32(obj + OBJ_CHECK_RIGHT)) {
            int32_t player_y = I32(PLAYER + OBJ_Y);
            if (player_y >= I32(obj + OBJ_CHECK_TOP) && player_y <= I32(obj + OBJ_CHECK_BOTTOM) && !U16(CAMERA_SLIDING)) {
                if (U8(STAGES_DONE) & 2 && I32(STAGE) <= 8) {
                    if (I32(PLAYER) == 3) {
                        U16(obj + OBJ_FLAGS) = 0;
                        I32(PLAYER) = 9;
                    }
                } else {
                    int32_t type2 = I32(obj + OBJ_TYPE);
                    I32(PALETTE_TYPE) = type2;
                    palette_set_band(U16(TYPE_BANDS + type2 * 4), U16(TYPE_BANDS + 2 + type2 * 4));
                    int32_t palette_type = I32(PALETTE_TYPE);
                    palette_set_band(U16(TYPE_BANDS + palette_type * 4) + 1, U16(TYPE_BANDS + 2 + palette_type * 4) + 1);
                    int32_t palette_type2 = I32(PALETTE_TYPE);
                    palette_set_band(U16(TYPE_BANDS + palette_type2 * 4) + 2, U16(TYPE_BANDS + 2 + palette_type2 * 4) + 2);
                    object_reset(obj, obj, 69, EFFECT_FRAMES + (I32(OCTOBOSS_SET) + 3) * FRAME_SIZE, 0);
                    object_reset(part3, obj, 69, EFFECT_FRAMES + I32(OCTOBOSS_SET) * FRAME_SIZE, 33);
                    object_attach(I32(at + 0x44), part3, EFFECT_FRAMES + (I32(OCTOBOSS_SET) + 19) * FRAME_SIZE, 1);
                    object_attach(I32(at + 0x40), part3, EFFECT_FRAMES + (I32(OCTOBOSS_SET) + 19) * FRAME_SIZE, 2);
                    object_attach(I32(at + 0x38), part3, EFFECT_FRAMES + (I32(OCTOBOSS_SET) + 61) * FRAME_SIZE, 3);
                    object_attach(I32(at + 0x3C), part3, EFFECT_FRAMES + (I32(OCTOBOSS_SET) + 61) * FRAME_SIZE, 4);
                    U8(obj + OBJ_FLAGS) |= 8;
                    U16(obj + OBJ_STATE) = 0;
                    U8(part3 + OBJ_FLAGS) |= 0x8A;
                    U16(part3 + OBJ_WEAPON) = 12;
                    U16(part3 + OBJ_DAMAGE) = 4;
                    U16(part3 + OBJ_STATE) = 0;
                    U8(part3 + OBJ_STATE + 1) |= 0x80;
                    U16(part3 + OBJ_SPAWN_FACING + 1) = 0;
                    uint32_t part_n28 = U32(at + 0x44);
                    U8(part_n28 + OBJ_FLAGS) |= 8;
                    uint32_t part_n29 = U32(at + 0x40);
                    U8(part_n29 + OBJ_FLAGS) |= 8;
                    uint32_t part_n30 = U32(at + 0x38);
                    U8(part_n30 + OBJ_FLAGS) |= 8;
                    uint32_t part_n31 = U32(at + 0x3C);
                    U8(part_n31 + OBJ_FLAGS) |= 8;
                    U16(CAMERA_FREE) = 0;
                    U16(CAMERA_FREE_Y) = 0;
                }
            }
        }
    }
    FREE(FRAME);
}
#undef FRAME

void object_attach(uint32_t obj, uint32_t b, uint32_t c, uint32_t d)
{
    int32_t got = 0, n = 0, facing = 0;

    if ((uint16_t)(d - 1) > 3)
        object_set_frame(obj, c);
    else {
        switch ((uint16_t)(d - 1)) {
        case 0:
            I32(obj + OBJ_X) = I32(b + 0x49);
            n = I32(b + 0x4D);
            break;
        case 1:
            I32(obj + OBJ_X) = I32(b + 0x51);
            I32(obj + OBJ_Y) = I32(b + 0x55);
            facing = U8(b + 0x7F) ^ 0x80;
            goto L1;
        case 2:
            I32(obj + OBJ_X) = I32(b + 0x59);
            n = I32(b + 0x5D);
            break;
        case 3:
            I32(obj + OBJ_X) = I32(b + 0x61);
            I32(obj + OBJ_Y) = I32(b + 0x65);
            facing = U8(b + 0x7F) ^ 0x80;
            goto L1;
        }
        I32(obj + OBJ_Y) = n;
        facing = U8(b + 0x7F);
L1:;
        U8(obj + OBJ_FACING) = facing;
        object_set_frame(obj, c);
    }
}

/* three missiles */
void octopus_missiles(uint32_t a, uint32_t b, uint32_t c)
{
    I32(SPAWNER + OBJ_X) = a;
    I32(SPAWNER + OBJ_Y) = b;
    U8(SPAWNER + OBJ_FACING) = c;
    I32(SPAWNER + OBJ_AIM_X) = 8;
    I32(SPAWNER + OBJ_AIM_Y) = 2;
    object_spawn(SPAWNER, 50);
    I32(SPAWNER + OBJ_AIM_X) = 8;
    I32(SPAWNER + OBJ_AIM_Y) = 0;
    object_spawn(SPAWNER, 50);
    I32(SPAWNER + OBJ_AIM_X) = 8;
    I32(SPAWNER + OBJ_AIM_Y) = -1;
    object_spawn(SPAWNER, 50);
    e_sound_play(74);
}

/* turns to X, with his arms */
void octopus_turn(uint32_t obj)
{
    uint32_t part1 = obj + OBJ_SIZE;
    uint32_t part2 = obj + 2 * OBJ_SIZE;
    uint32_t part3 = obj + 3 * OBJ_SIZE;
    uint32_t part5 = obj + 5 * OBJ_SIZE;
    uint32_t part6 = obj + 6 * OBJ_SIZE;

    if ((I32(PLAYER + OBJ_X) < I32(part3 + OBJ_X) && !(U8(part3 + OBJ_FACING) & 0x80)) || (I32(PLAYER + OBJ_X) > I32(part3 + OBJ_X) && U8(part3 + OBJ_FACING) & 0x80)) {
        U8(obj + OBJ_FACING) ^= 0x80;
        object_set_frame(obj, EFFECT_FRAMES + (I32(OCTOBOSS_SET) + 1) * FRAME_SIZE);
        object_spawn_at(part3, obj, 0, 0, EFFECT_FRAMES + I32(OCTOBOSS_SET) * FRAME_SIZE);
        object_attach(part5, part3, EFFECT_FRAMES + (I32(OCTOBOSS_SET) + 19) * FRAME_SIZE, 1);
        object_attach(part1, part3, EFFECT_FRAMES + (I32(OCTOBOSS_SET) + 19) * FRAME_SIZE, 2);
        object_attach(part6, part3, EFFECT_FRAMES + (I32(OCTOBOSS_SET) + 61) * FRAME_SIZE, 3);
        object_attach(part2, part3, EFFECT_FRAMES + (I32(OCTOBOSS_SET) + 61) * FRAME_SIZE, 4);
    }
}

/* a sea horse */
void enemy_2F_sea_attacker(uint32_t obj)
{
    int32_t n = 0;

    if ((uint16_t)object_despawn_off_x(obj, obj) != 0)
        U8(obj + OBJ_FLAGS) |= 0x40;
    else if (U8(obj + OBJ_FLAGS) & 0x80) {
        if (I16(obj + OBJ_HITS) <= 0) {
            if (U8(obj + OBJ_FLAGS) & 8) {
                drop_random_item(obj);
                object_spawn(obj, 0);
            }
            U16(obj + OBJ_FLAGS) &= ~0x800A;
        }
        e_anim_run(SEA_ATTACKER_SCRIPT, obj);
        int32_t anim_cmd = U16(ANIM_CMD) - 1;
        if ((uint16_t)anim_cmd <= 4) {
            switch ((uint16_t)anim_cmd) {
            case 0: {
                if (U8(obj + OBJ_FACING) & 0x80)
                    n = -8;
                else
                    n = 8;
                I32(obj + OBJ_X) += n;
                object_set_frame(obj, U32(obj + OBJ_FRAME));
                int32_t x_ = I32(obj + OBJ_X);
                if (x_ >= I32(obj + OBJ_CHECK_LEFT) && x_ <= I32(obj + OBJ_CHECK_RIGHT))
                    goto L1;
                U16(obj + OBJ_STEPS) = 20;
                break;
            }
            case 1: {
                if (I16(obj + OBJ_HITS) > 0)
                    U8(obj + OBJ_FLAGS2) |= 0x80;
                I32(obj + OBJ_Y) += 8;
                if (I32(obj + OBJ_Y) > I32(obj + OBJ_CHECK_BOTTOM))
                    I32(obj + OBJ_Y) = I32(obj + OBJ_CHECK_BOTTOM);
                object_set_frame(obj, U32(obj + OBJ_FRAME));
                int32_t steps = U16(obj + OBJ_STEPS);
                U16(obj + OBJ_STEPS) = steps - 1;
                if ((uint16_t)(steps - 1) != 0)
                    goto L1;
                break;
            }
            case 2: {
                if (I16(obj + OBJ_HITS) > 0) {
                    U16(obj + OBJ_FLAGS) |= 0x800A;
                    U16(obj + OBJ_DAMAGE) = 1;
                }
                if (I32(obj + OBJ_X) >= I32(PLAYER + OBJ_X))
                    U8(obj + OBJ_FACING) = 0x80;
                else
                    U8(obj + OBJ_FACING) = 0;
                I32(obj + OBJ_Y) -= 16;
                if (I32(obj + OBJ_Y) < I32(obj + OBJ_CHECK_TOP))
                    I32(obj + OBJ_Y) = I32(obj + OBJ_CHECK_TOP);
                object_set_frame(obj, U32(obj + OBJ_FRAME));
                int32_t steps2 = U16(obj + OBJ_STEPS);
                U16(obj + OBJ_STEPS) = steps2 - 1;
                if ((uint16_t)(steps2 - 1) != 0)
                    goto L1;
                U8(obj + OBJ_FLAGS2) &= ~0x80;
                break;
            }
            case 3:
                U8(obj + OBJ_FLAGS) &= ~0x8A;
                goto L1;
            case 4:
                object_spawn(obj, 78);
                goto L1;
            }
            e_anim_return(obj);
        }
L1:;
        if (U8(obj + OBJ_FLAGS) & 8)
            object_hurt_player(obj);
    } else if ((uint16_t)spawn_in_view_x(obj, 1) != 0) {
        int32_t type = I32(obj + OBJ_TYPE);
        I32(PALETTE_TYPE) = type;
        palette_set_band(U16(TYPE_BANDS + type * 4), U16(TYPE_BANDS + 2 + type * 4));
        object_reset(obj, obj, 47, EFFECT_FRAMES + I32(SEAHORSE_SET) * FRAME_SIZE, 2);
        U8(obj + OBJ_FLAGS) |= 0x80;
        U8(obj + OBJ_FLAGS2) &= ~0x80;
        U16(obj + OBJ_STEPS) = 10;
        U16(obj + OBJ_WEAPON) = 3;
        U16(obj + OBJ_DAMAGE) = 2;
    }
}

/* the doors before a boss */
void enemy_44_boss_door(uint32_t obj)
{
    uint32_t part1 = obj + OBJ_SIZE;
    int32_t got3 = 0, n = 0, n2 = 0, sample = 0, check_left = 0, got7 = 0;

    if (U8(obj + OBJ_FLAGS) & 0x80) {
        object_save_box(obj);
        e_anim_run(BOSS_DOOR_SCRIPT, obj);
        int32_t anim_cmd = U16(ANIM_CMD) - 1;
        if ((uint16_t)anim_cmd <= 13) {
            switch ((uint16_t)anim_cmd) {
            case 0:
                if ((uint16_t)hitbox_collide(PLAYER, obj) == 0)
                    return;
                U16(CAMERA_FREE) = 0;
                U16(obj + OBJ_STEPS) = 0;
                U8(GAME_FLAGS) |= 8;
                I32(obj + OBJ_ANIM_STEP)++;
                I32(PLAYER) = 13;
                return;
            case 1:
                I32(I32(STAGE_SCROLL) + 0x18) = I32(obj + OBJ_SPAWN_X) + 8;
                return;
            case 2:
                I32(I32(STAGE_SCROLL) + 0x1C) = I32(obj + OBJ_SPAWN_X) + 0x148;
                return;
            case 3:
                U16(CAMERA_SLIDING) = 1;
                I32(CAMERA_TARGET_X) = I32(obj + OBJ_SPAWN_X) + 8;
                I32(PLAYER) = 19;
                return;
            case 4:
                if (!U16(CAMERA_SLIDING)) {
                    I32(obj + OBJ_ANIM_STEP)++;
                    return;
                }
                U16(obj + OBJ_STEPS)++;
                if (!(U8(obj + OBJ_STEPS) & 3)) {
                    object_set_frame(PLAYER, I32(PLAYER + OBJ_FRAME));
                    return;
                }
                if (U8(obj + OBJ_SPAWN_FACING) & 0x80)
                    n = -1;
                else
                    n = 1;
                I32(PLAYER + OBJ_X) += n;
                object_set_frame(PLAYER, I32(PLAYER + OBJ_FRAME));
                return;
            case 5:
                I32(obj + OBJ_X) += 16;
                object_set_frame(obj, U32(obj + OBJ_FRAME));
                I32(part1 + OBJ_X) += 16;
                object_set_frame(part1, U32(part1 + OBJ_FRAME));
                if (U8(GAME_FLAGS) & 4) {
                    n2 = 62;
                    e_sound_play(n2);
                    return;
                }
                break;
            case 6: {
                for (int32_t i = 0; (uint16_t)i < I32(TYPE_SLOTS + I32(obj + OBJ_TYPE) * 4); i++) {
                    U16(obj + (uint16_t)i * OBJ_SIZE + OBJ_FLAGS) = 0;
                    U16(obj + (uint16_t)i * OBJ_SIZE + OBJ_STATE) = 0;
                }
                if (!(U8(GAME_FLAGS) & 4) && I32(STAGE) < 9)
                    I32(SPRITES_LOADED) = ASM0(I32(STAGE_LOAD_BOSS + I32(STAGE) * 4));
                U8(GAME_FLAGS) |= 4;
                I32(PLAYER) = 3;
                I32(GAME_FLAGS) &= 0xFFF7;
                return;
            }
            case 7:
                map_copy_area(I32(obj + OBJ_CHECK_LEFT), I32(obj + OBJ_CHECK_TOP), 2, 3, I32(obj + OBJ_SPAWN_X) - 8, I32(obj + OBJ_SPAWN_Y) - 16, 1);
                if (I32(STAGE) != 10)
                    return;
                check_left = I32(obj + OBJ_CHECK_LEFT);
                map_copy_area(check_left, I32(obj + OBJ_CHECK_TOP), 2, 3, I32(obj + OBJ_SPAWN_X) - 8, I32(obj + OBJ_SPAWN_Y) - 16, 2);
                return;
            case 8:
                map_copy_area(I32(obj + OBJ_CHECK_RIGHT) + 1, I32(obj + OBJ_CHECK_TOP), 2, 3, I32(obj + OBJ_SPAWN_X) - 8, I32(obj + OBJ_SPAWN_Y) - 16, 1);
                if (I32(STAGE) != 10)
                    return;
                check_left = I32(obj + OBJ_CHECK_RIGHT) + 1;
                map_copy_area(check_left, I32(obj + OBJ_CHECK_TOP), 2, 3, I32(obj + OBJ_SPAWN_X) - 8, I32(obj + OBJ_SPAWN_Y) - 16, 2);
                return;
            case 9:
                U8(obj + OBJ_FLAGS) |= 8;
                return;
            case 10:
                U8(obj + OBJ_FLAGS) &= ~8;
                return;
            case 11:
                U8(part1 + OBJ_FLAGS) |= 8;
                return;
            case 12:
                U8(part1 + OBJ_FLAGS) &= ~8;
                return;
            case 13:
                break;
            }
            n2 = 61;
            e_sound_play(n2);
        }
    } else if (I32(CAMERA_X) - view_left - 32 <= I32(obj + OBJ_SPAWN_X) && I32(CAMERA_X) + view_right + 0x15F >= I32(obj + OBJ_SPAWN_X) && I32(CAMERA_Y) - 32 <= I32(obj + OBJ_SPAWN_Y) && I32(CAMERA_Y) + 0xE7 >= I32(obj + OBJ_SPAWN_Y)) {
        I32(PALETTE_TYPE) = I32(obj + OBJ_TYPE);
        palette_set_band(U16(TYPE_BANDS + I32(PALETTE_TYPE) * 4), U16(TYPE_BANDS + 2 + I32(PALETTE_TYPE) * 4));
        object_reset(obj, obj, 68, EFFECT_FRAMES + I32(BOSSDOOR_SET) * FRAME_SIZE, 0);
        U16(obj + OBJ_STEPS) = 0;
        I32(obj + OBJ_X) = I32(obj + OBJ_SPAWN_X) - 8;
        I32(obj + OBJ_Y) = I32(obj + OBJ_SPAWN_Y) - 16;
        U8(obj + OBJ_SPAWN_FACING) = 0;
        object_set_frame(obj, U32(obj + OBJ_FRAME));
        object_spawn_at(part1, obj, 0, 0, EFFECT_FRAMES + (I32(BOSSDOOR_SET) + 3) * FRAME_SIZE);
        U8(obj + OBJ_FLAGS) |= 0x88;
    }
}

/* the elevator's sound, on and on */
void elevator_sound_next(uint32_t a)
{
    if (U16(SOUND_EFFECTS_ON) && I32(ELEVATOR_SAMPLE) < 8 && (I32(PLAYER) == 3 || I32(PLAYER) == 20)) {
        e_sound_replay(a, 0x65, 0x5F7CD);
        I32(ELEVATOR_STARTED) = 1;
    } else
        I32(ELEVATOR_SAMPLE) = 8;
}

/* the tower's elevator */
void enemy_3B_elevator(uint32_t obj)
{
    if (U8(obj + OBJ_FLAGS) & 0x80) {
        object_save_box(obj);
        if (U8(obj + OBJ_STATE) & 1) {
            if (!(U8(obj + OBJ_STATE) & 2)) {
                if (!I32(ELEVATOR_STARTED) && U8(SOUND_FLAGS) & 8 && !(U8(SOUND_FLAGS) & 0x10))
                    goto L1;
                U8(obj + OBJ_STATE) |= 2;
                goto L1;
            }
            if (I32(obj + OBJ_TOP) <= I32(obj + OBJ_CHECK_TOP))
                goto L1;
            if (I32(obj + OBJ_Y) <= 0xF50 && I32(obj + OBJ_Y) >= 0xC50)
                I32(obj + OBJ_Y) -= 4;
            else
                I32(obj + OBJ_Y) -= 2;
            object_set_frame(obj, EFFECT_FRAMES + I32(ELEVATOR_SET) * FRAME_SIZE);
            if (I32(obj + OBJ_TOP) > I32(obj + OBJ_CHECK_TOP))
                goto L1;
            I32(obj + OBJ_Y) = I32(obj + OBJ_CHECK_TOP) + (I32(obj + OBJ_Y) - I32(obj + OBJ_TOP));
            object_set_frame(obj, EFFECT_FRAMES + I32(ELEVATOR_SET) * FRAME_SIZE);
            U16(ELEVATOR_MOVING) = 0;
            e_sound_play(0x66);
            goto L1;
        }
        if (!(U8(obj + OBJ_FLAGS2) & 8))
            goto L1;
        U8(obj + OBJ_STATE) |= 1;
        U16(ELEVATOR_MOVING) = 1;
    } else {
        if (I32(PLAYER + OBJ_Y) >= 0x10C0 && I32(PLAYER + OBJ_Y) < 0x1160) {
            int32_t type = I32(obj + OBJ_TYPE);
            I32(PALETTE_TYPE) = type;
            palette_set_band(U16(TYPE_BANDS + type * 4), U16(TYPE_BANDS + 2 + type * 4));
            object_reset(obj, obj, 59, EFFECT_FRAMES + I32(ELEVATOR_SET) * FRAME_SIZE, 1);
            U8(obj + OBJ_FLAGS) |= 0x89;
            U8(obj + OBJ_STATE) &= ~1;
            int32_t elevator_set = I32(ELEVATOR_SET);
            I32(obj + OBJ_X) -= 7;
            object_set_frame(obj, EFFECT_FRAMES + elevator_set * FRAME_SIZE);
        }
        U16(ELEVATOR_MOVING) = 0;
    }
    I32(ELEVATOR_STARTED) = 0;
L1:;
    if (U16(ELEVATOR_MOVING) && I32(ELEVATOR_SAMPLE) >= 8)
        I32(ELEVATOR_SAMPLE) = e_sound_play_then(0x64, 0x5F7CD);
    else if (!U16(ELEVATOR_MOVING) && I32(ELEVATOR_SAMPLE) < 8)
        I32(ELEVATOR_SAMPLE) = 8;
}

/* a cannon that turns a step at a time as it fires (0x1F: hanging from above) */
void enemy_1E_turn_cannon(uint32_t obj)
{
    int32_t n = 0, n2 = 0;

    if (U8(obj + OBJ_FLAGS) & 0x80) {
        if (I16(obj + OBJ_HITS) <= 0) {
            object_spawn(obj, 0);
            U8(obj + OBJ_FLAGS) &= ~0x8A;
            if (U8(obj + OBJ_STATE) & 2)
                U8(obj + OBJ_FLAGS) &= ~0x40;
            U16(obj + OBJ_STATE) = 0;
        } else {
            if (U8(obj + OBJ_STATE) & 2)
                n = TURN_CANNON_LIFT_SCRIPT;
            else if (I32(obj + OBJ_TYPE) != 30) {
                if (I32(obj + OBJ_TYPE) != 31)
                    goto L1;
                n = TURN_CANNON_HUNG_SCRIPT;
            } else
                n = TURN_CANNON_SCRIPT;
            e_anim_run(n, obj);
L1:;
            switch (U16(ANIM_CMD)) {
            case 1:
                U8(obj + OBJ_FACING) ^= 0x80;
                n2 = EFFECT_FRAMES + (I16(ANIM_PART) + I32(I32(FRAME_SET_PTR))) * FRAME_SIZE;
                goto L2;
            case 2:
                I32(SPAWNER + OBJ_X) = I32(obj + OBJ_BOXES + 0x10);
                I32(SPAWNER + OBJ_Y) = I32(obj + OBJ_BOXES + 0x14);
                U8(SPAWNER + OBJ_FACING) = 0;
                I32(SPAWNER + OBJ_AIM_X) = -4;
                I32(SPAWNER + OBJ_AIM_Y) = -4;
                object_spawn(SPAWNER, 19);
                I32(SPAWNER + OBJ_X) = I32(obj + OBJ_BOXES + 0x18);
                I32(SPAWNER + OBJ_Y) = I32(obj + OBJ_BOXES + 0x1C);
                U8(SPAWNER + OBJ_FACING) = 0;
                I32(SPAWNER + OBJ_AIM_X) = 4;
                I32(SPAWNER + OBJ_AIM_Y) = -4;
                break;
            case 3:
                I32(SPAWNER + OBJ_X) = I32(obj + OBJ_BOXES + 0x10);
                I32(SPAWNER + OBJ_Y) = I32(obj + OBJ_BOXES + 0x14);
                U8(SPAWNER + OBJ_FACING) = 0;
                I32(SPAWNER + OBJ_AIM_X) = -4;
                I32(SPAWNER + OBJ_AIM_Y) = 4;
                object_spawn(SPAWNER, 19);
                I32(SPAWNER + OBJ_X) = I32(obj + OBJ_BOXES + 0x18);
                I32(SPAWNER + OBJ_Y) = I32(obj + OBJ_BOXES + 0x1C);
                U8(SPAWNER + OBJ_FACING) = 0;
                I32(SPAWNER + OBJ_AIM_X) = 4;
                I32(SPAWNER + OBJ_AIM_Y) = 4;
                break;
            case 4:
                I32(SPAWNER + OBJ_X) = I32(obj + OBJ_BOXES + 0x10);
                I32(SPAWNER + OBJ_Y) = I32(obj + OBJ_BOXES + 0x14);
                U8(SPAWNER + OBJ_FACING) = 0;
                I32(SPAWNER + OBJ_AIM_X) = -4;
                I32(SPAWNER + OBJ_AIM_Y) = 0;
                object_spawn(SPAWNER, 19);
                I32(SPAWNER + OBJ_X) = I32(obj + OBJ_BOXES + 0x18);
                I32(SPAWNER + OBJ_Y) = I32(obj + OBJ_BOXES + 0x1C);
                U8(SPAWNER + OBJ_FACING) = 0;
                I32(SPAWNER + OBJ_AIM_X) = 4;
                I32(SPAWNER + OBJ_AIM_Y) = 0;
                break;
            case 5:
                U8(obj + OBJ_STATE) |= 1;
                goto L3;
            case 6:
                if (U8(obj + OBJ_STATE) & 1)
                    goto L3;
                I32(obj + OBJ_ANIM_STEP)++;
                goto L3;
            case 7:
                U8(obj + OBJ_STATE) |= 4;
                goto L3;
            case 8:
                U8(obj + OBJ_STATE) &= ~4;
                goto L3;
            case 0x7FFF:
                n2 = EFFECT_FRAMES + (I32(I32(FRAME_SET_PTR)) + I16(ANIM_PART)) * FRAME_SIZE;
                goto L2;
            default:
                goto L3;
            }
            object_spawn(SPAWNER, 19);
            goto L4;
L2:;
            object_set_frame(obj, n2);
L4:;
L3:;
            object_hurt_player(obj);
        }
    } else if ((uint16_t)spawn_in_view(obj) != 0 || U8(obj + OBJ_STATE) & 2) {
        int32_t type = I32(obj + OBJ_TYPE);
        I32(PALETTE_TYPE) = type;
        palette_set_band(U16(TYPE_BANDS + type * 4), U16(TYPE_BANDS + 2 + type * 4));
        if (I32(obj + OBJ_TYPE) != 30) {
            if (I32(obj + OBJ_TYPE) == 31) {
                object_reset(obj, obj, I32(obj + OBJ_TYPE), EFFECT_FRAMES + (I32(TCANNON_SET) + 4) * FRAME_SIZE, 5);
                int32_t tcannon_set = I32(TCANNON_SET);
                I32(obj + OBJ_Y) = I32(obj + OBJ_SPAWN_Y) - I32(0x28A330 + tcannon_set * FRAME_SIZE) - 16;
                object_set_frame(obj, EFFECT_FRAMES + (tcannon_set + 4) * FRAME_SIZE);
            }
        } else
            object_reset(obj, obj, I32(obj + OBJ_TYPE), EFFECT_FRAMES + I32(TCANNON_SET) * FRAME_SIZE, 5);
        U8(obj + OBJ_FLAGS) |= 0x8A;
        U16(obj + OBJ_WEAPON) = 3;
        U16(obj + OBJ_DAMAGE) = 3;
    }
}

/* a dragonfly, of five objects */
void enemy_2A_tombot(uint32_t obj)
{
    uint32_t part1 = obj + OBJ_SIZE;
    uint32_t part2 = obj + 2 * OBJ_SIZE;
    uint32_t part3 = obj + 3 * OBJ_SIZE;
    uint32_t part4 = obj + 4 * OBJ_SIZE;
    int32_t n2 = 0;

    if ((uint16_t)object_despawn_off(part1, 0) != 0) {
        int32_t n = ((uint32_t)U16(obj + OBJ_STATE) >> 8) & 0x80;
        int32_t i = 0;
        uint32_t part_ = obj;
        while (i < I32(TYPE_SLOTS + I32(obj + OBJ_TYPE) * 4)) {
            U16(part_ + OBJ_FLAGS) = 0;
            U16(part_ + OBJ_STATE) = 0;
            i++;
            part_ += OBJ_SIZE;
        }
        if ((uint16_t)(n << 8) != 0)
            return;
    } else {
        if (!(U8(part1 + OBJ_FLAGS) & 0x80)) {
            if (!(U8(obj + OBJ_STATE + 1) & 0x80) && (uint16_t)spawn_in_view(obj) == 0)
                return;
            int32_t type = I32(obj + OBJ_TYPE);
            I32(PALETTE_TYPE) = type;
            palette_set_band(U16(TYPE_BANDS + type * 4), U16(TYPE_BANDS + 2 + type * 4));
            object_reset(part1, obj, 42, EFFECT_FRAMES + I32(DRGNFLY_SET) * FRAME_SIZE, 2);
            U8(part1 + OBJ_FLAGS) |= 0x8A;
            U16(part1 + OBJ_STATE) = 0;
            if (U8(obj + OBJ_STATE + 1) & 0x80)
                U8(part1 + OBJ_FACING) = U8(obj + OBJ_SPAWN_FACING);
            else if (I32(PLAYER + OBJ_X) < I32(obj + OBJ_SPAWN_X))
                U8(part1 + OBJ_FACING) = 0x80;
            else
                U8(part1 + OBJ_FACING) = 0;
            U16(part1 + OBJ_WEAPON) = 1;
            U16(part1 + OBJ_DAMAGE) = 2;
            U8(obj + OBJ_FLAGS) |= 0x88;
            U32(obj + OBJ_FRAME) = EFFECT_FRAMES + (I32(DRGNFLY_SET) + 7) * FRAME_SIZE;
            U8(part2 + OBJ_FLAGS) |= 0x88;
            U32(part2 + OBJ_FRAME) = EFFECT_FRAMES + (I32(DRGNFLY_SET) + 10) * FRAME_SIZE;
            U8(part3 + OBJ_FLAGS2) = 0;
            U8(part3 + OBJ_FLAGS) &= 0x40;
            U8(part3 + OBJ_FLAGS) |= 0x88;
            I32(part3 + OBJ_X) = I32(part1 + OBJ_X);
            I32(part3 + OBJ_Y) = I32(part1 + OBJ_Y);
            U8(part3 + OBJ_FACING) = U8(part1 + OBJ_FACING);
            I32(part3 + OBJ_SPEED_X) = 0;
            I32(part3 + OBJ_SPEED_Y) = 0;
            U8(part4 + OBJ_FLAGS) |= 0x88;
            tombot_draw(obj);
            if (!(U8(obj + OBJ_STATE + 1) & 0x80)) {
                I32(obj + OBJ_ANIM_STEP) = 0;
                return;
            }
            I32(obj + OBJ_ANIM_STEP) = 1;
            return;
        }
        if (I16(part1 + OBJ_HITS) > 0) {
            int32_t drgnfly_set = I32(DRGNFLY_SET);
            int32_t drgnfly_set2 = I32(DRGNFLY_SET);
            int32_t drgnfly_set3 = I32(DRGNFLY_SET);
            if (U8(part1 + OBJ_STATE) & 0x10) {
                I32(part1 + OBJ_Y) -= 4;
                U32(part1 + OBJ_FRAME) = EFFECT_FRAMES + drgnfly_set3 * FRAME_SIZE;
                U32(obj + OBJ_FRAME) = EFFECT_FRAMES + (drgnfly_set2 + I32(TOMBOT_WINGS + ((I16(part1 + OBJ_TIMER) >> 1) & 3) * 4) + 7) * FRAME_SIZE;
                U32(part2 + OBJ_FRAME) = EFFECT_FRAMES + (drgnfly_set + I32(TOMBOT_WINGS + ((I16(part1 + OBJ_TIMER) >> 1) & 3) * 4) + 10) * FRAME_SIZE;
            } else {
                if (U8(part1 + OBJ_STATE) & 1) {
                    I32(part1 + OBJ_Y) -= 3;
                    I32(part3 + OBJ_Y) = I32(part1 + OBJ_Y);
                    U32(part1 + OBJ_FRAME) = EFFECT_FRAMES + drgnfly_set3 * FRAME_SIZE;
                    U32(obj + OBJ_FRAME) = EFFECT_FRAMES + (drgnfly_set2 + 7) * FRAME_SIZE;
                    U32(part2 + OBJ_FRAME) = EFFECT_FRAMES + (drgnfly_set + 10) * FRAME_SIZE;
                    U16(part1 + OBJ_TIMER)++;
                    if (I16(part1 + OBJ_TIMER) < 12)
                        goto L1;
                    U8(part1 + OBJ_STATE) &= ~1;
                } else {
                    if (!(U8(part1 + OBJ_STATE) & 2)) {
                        if (!(U8(part1 + OBJ_STATE) & 4)) {
                            e_anim_run(TOMBOT_SCRIPT, obj);
                            int32_t anim_cmd = U16(ANIM_CMD) - 1;
                            if ((uint16_t)anim_cmd > 3)
                                goto L1;
                            switch ((uint16_t)anim_cmd) {
                            case 0:
                                U8(part1 + OBJ_STATE) |= 1;
                                break;
                            case 1:
                                U8(part1 + OBJ_STATE) |= 2;
                                break;
                            case 2:
                                U8(part1 + OBJ_STATE) |= 4;
                                break;
                            case 3:
                                U8(part1 + OBJ_STATE) |= 0x10;
                                break;
                            }
                            U16(part1 + OBJ_TIMER) = 0;
                            goto L1;
                        }
                        if (!U16(part1 + OBJ_TIMER)) {
                            object_aim_at(part1, I32(PLAYER + OBJ_X), I32(PLAYER + OBJ_Y), 2);
                            if (I32(part1 + OBJ_X) >= I32(PLAYER + OBJ_X))
                                U8(part1 + OBJ_FACING) = 0x80;
                            else
                                U8(part1 + OBJ_FACING) = 0;
                        }
                        I32(part1 + OBJ_X) += I32(part1 + OBJ_AIM_X);
                        I32(part1 + OBJ_Y) += I32(part1 + OBJ_AIM_Y);
                        object_step(part1);
                        U32(part1 + OBJ_FRAME) = EFFECT_FRAMES + I32(DRGNFLY_SET) * FRAME_SIZE;
                        U32(obj + OBJ_FRAME) = EFFECT_FRAMES + (I32(TOMBOT_WINGS + ((I16(part1 + OBJ_TIMER) >> 1) & 3) * 4) + I32(DRGNFLY_SET) + 7) * FRAME_SIZE;
                        U32(part2 + OBJ_FRAME) = EFFECT_FRAMES + (I32(TOMBOT_WINGS + ((I16(part1 + OBJ_TIMER) >> 1) & 3) * 4) + I32(DRGNFLY_SET) + 10) * FRAME_SIZE;
                        U16(part1 + OBJ_TIMER)++;
                        if (I16(part1 + OBJ_TIMER) >= 32)
                            U16(part1 + OBJ_TIMER) = 0;
                        int32_t x_ = I32(part1 + OBJ_X);
                        if (x_ >= I32(obj + OBJ_CHECK_LEFT) && x_ <= I32(obj + OBJ_CHECK_RIGHT)) {
                            int32_t y = I32(part1 + OBJ_Y);
                            if (y >= I32(obj + OBJ_CHECK_TOP) && y <= I32(obj + OBJ_CHECK_BOTTOM))
                                goto L1;
                        }
                        U8(part1 + OBJ_STATE) &= ~4;
                        anim_goto(TOMBOT_SCRIPT, obj, 0x8001);
                        goto L1;
                    }
                    if (U8(part1 + OBJ_FACING) & 0x80)
                        n2 = -3;
                    else
                        n2 = 3;
                    I32(part1 + OBJ_X) += n2;
                    I32(part3 + OBJ_X) = I32(part1 + OBJ_X);
                    I32(part1 + OBJ_Y)--;
                    I32(part3 + OBJ_Y) = I32(part1 + OBJ_Y);
                    U32(part1 + OBJ_FRAME) = EFFECT_FRAMES + I32(DRGNFLY_SET) * FRAME_SIZE;
                    U32(obj + OBJ_FRAME) = EFFECT_FRAMES + (I32(DRGNFLY_SET) + 7) * FRAME_SIZE;
                    U32(part2 + OBJ_FRAME) = EFFECT_FRAMES + (I32(DRGNFLY_SET) + 10) * FRAME_SIZE;
                    U16(part1 + OBJ_TIMER)++;
                    if (I16(part1 + OBJ_TIMER) < 24)
                        goto L1;
                    U16(part4 + OBJ_FLAGS) = 0;
                    I32(part3 + OBJ_SPEED_X) = n2;
                    I32(part3 + OBJ_SPEED_Y) = 0;
                    U8(part1 + OBJ_STATE) &= ~2;
                    U8(part1 + OBJ_FLAGS2) |= 0x10;
                    U8(obj + OBJ_FLAGS2) |= 0x10;
                    U8(part2 + OBJ_FLAGS2) |= 0x10;
                    U8(part3 + OBJ_FLAGS2) |= 0x10;
                }
                I32(obj + OBJ_ANIM_STEP)++;
            }
L1:;
            if (!(U8(part1 + OBJ_STATE) & 3) && U8(part3 + OBJ_FLAGS) & 8) {
                I32(part3 + OBJ_X) += I32(part3 + OBJ_SPEED_X);
                I32(part3 + OBJ_SPEED_Y)++;
                if (I32(part3 + OBJ_SPEED_Y) > 12)
                    I32(part3 + OBJ_SPEED_Y) = 12;
                I32(part3 + OBJ_Y) += I32(part3 + OBJ_SPEED_Y);
                if ((uint16_t)object_despawn_off(part3, 0) != 0)
                    U16(part3 + OBJ_FLAGS) = 0;
            }
            tombot_draw(obj);
            object_hurt_player(part1);
            return;
        }
        object_spawn(part1, 0);
        drop_random_item(part1);
        int32_t n3 = ((uint32_t)U16(obj + OBJ_STATE) >> 8) & 0x80;
        int32_t j = 0;
        uint32_t part_n2 = obj;
        while (j < I32(TYPE_SLOTS + I32(obj + OBJ_TYPE) * 4)) {
            U16(part_n2 + OBJ_FLAGS) = 0;
            U16(part_n2 + OBJ_STATE) = 0;
            j++;
            part_n2 += OBJ_SIZE;
        }
        if ((uint16_t)(n3 << 8) != 0)
            return;
    }
    U8(obj + OBJ_FLAGS) |= 0x40;
}
