/* Made by tools/port_asm.py from the machine code of MMXRUN.EXE (07000E-0700CE): not to be edited. */
#include "enemies.h"

/* throws a piece: speed x, y, frame */
void sigma_piece(uint32_t a, uint32_t b, uint32_t c)
{
    I32(SPAWNER + OBJ_FRAME) = c;
    I32(SPAWNER + OBJ_AIM_X) = a;
    I32(SPAWNER + OBJ_AIM_Y) = b;
    object_spawn(SPAWNER, 40);
}

/* the last fight: Velguarder, Sigma, Wolf Sigma */
#define FRAME 0x14
void enemy_7C_sigma(uint32_t obj)
{
    uint32_t part1 = obj + OBJ_SIZE;
    uint32_t part2 = obj + 2 * OBJ_SIZE;
    uint32_t part3 = obj + 3 * OBJ_SIZE;
    uint32_t at = LOCALS(FRAME);
    memset(M + at, 0, FRAME);
    int32_t n = 0, n2 = 0, n4 = 0, dog_set = 0, n5 = 0, dog_set2 = 0, n6 = 0, n7 = 0, steps2 = 0;
    int32_t n8 = 0, dog_set3 = 0, n9 = 0, n11 = 0, n13 = 0, n14 = 0, dog_set4 = 0, sigma_set = 0;
    int32_t n15 = 0, sigma_set2 = 0, sigma_set3 = 0, n19 = 0, n20 = 0, n21 = 0, sigma_set4 = 0;
    int32_t sigma_set5 = 0, n22 = 0, steps5 = 0, spawn_x = 0, n23 = 0, aim_y = 0, aim_y2 = 0;
    int32_t n25 = 0, n26 = 0, n27 = 0, n31 = 0, n34 = 0, n35 = 0, sighead_set = 0, n41 = 0;
    int32_t n44 = 0, n45 = 0, check_right = 0;
    uint32_t part_n11 = 0;

    I32(at + 0x10) = part1;
    I32(at) = part2;
    I32(at + 0x4) = part3;
    if (U8(obj + OBJ_FLAGS) & 0x80) {
        if (!(U8(SIGMA_PROGRESS) & 0x20)) {
            if (!(U8(obj + OBJ_FLAGS) & 0x10) && I16(obj + OBJ_HITS) <= 0) {
                U8(obj + OBJ_FLAGS) |= 0x10;
                U16(obj + OBJ_STATE) = 0x8000;
                I32(PLAYER) = 18;
                I32(PLAYER + OBJ_ANIM_STEP) = 0;
                U16(X_POSED) = 0;
                anim_goto(SIGMA_SCRIPT, obj, 0x8009);
            }
            if (U8(obj + OBJ_STATE + 1) & 0x80) {
                e_anim_run(SIGMA_SCRIPT, obj);
                int32_t anim_cmd = U16(ANIM_CMD) - 1;
                if ((uint16_t)anim_cmd <= 14) {
                    int32_t player_x = I32(PLAYER + OBJ_X);
                    int32_t player_x2 = I32(PLAYER + OBJ_X);
                    switch ((uint16_t)anim_cmd) {
                    case 0:
                        if (U16(CAMERA_SLIDING_Y))
                            goto L1;
                        U8(obj + OBJ_STATE + 1) &= ~0x80;
                        U8(obj + OBJ_STATE) |= 1;
                        goto L2;
                    case 1:
                        U16(obj + OBJ_STATE) &= ~0x8004;
                        U8(obj + OBJ_STATE) |= 4;
                        U16(obj + OBJ_STEPS) = 0;
                        I32(obj + OBJ_AIM_X) = I32(obj + OBJ_X);
                        I32(obj + OBJ_AIM_Y) = I32(obj + OBJ_Y);
                        n = 3;
                        goto L3;
                    case 2:
                        if (!((ASM(0x015248 /* dialog_run */, I16(ANIM_PART), U16(ANIM_FRAME)) >> 8) & 0x80))
                            goto L1;
                        goto L2;
                    case 3:
                        U16(obj + OBJ_STATE) &= ~0x8002;
                        U8(obj + OBJ_STATE) |= 2;
                        break;
                    case 4:
                        I32(PLAYER) = 3;
                        n = 2;
                        goto L3;
                    case 5:
                        U16(obj + OBJ_STATE) &= ~0x8008;
                        U8(obj + OBJ_STATE) |= 8;
                        break;
                    case 6:
                        U16(obj + OBJ_STATE) &= ~0x8010;
                        U8(obj + OBJ_STATE) |= 0x10;
                        if (U8(obj + OBJ_FACING) & 0x80)
                            player_x -= 64;
                        else
                            player_x = player_x2 + 64;
                        I32(obj + OBJ_SPEED_X) = (player_x - I32(obj + OBJ_X)) / 17;
                        I32(obj + OBJ_SPEED_Y) = -9;
                        break;
                    case 7:
                        U16(obj + OBJ_STATE) &= ~0x8010;
                        U8(obj + OBJ_STATE) |= 0x10;
                        U16(obj + OBJ_STEPS) = 0;
                        if (U8(obj + OBJ_FACING) & 0x80)
                            n2 = -18;
                        else
                            n2 = 18;
                        I32(obj + OBJ_SPEED_X) = n2;
                        I32(obj + OBJ_SPEED_Y) = -10;
                        goto L1;
                    case 8:
                        U16(obj + OBJ_STATE) &= ~0x8020;
                        U8(obj + OBJ_STATE) |= 0x20;
                        break;
                    case 9:
                        U16(obj + OBJ_STATE) &= ~0x8040;
                        U8(obj + OBJ_STATE) |= 0x40;
                        I32(obj + OBJ_SPEED_X) = -(I32(obj + OBJ_SPEED_X) / 4);
                        I32(obj + OBJ_SPEED_Y) = -6;
                        break;
                    case 10: {
                        U16(obj + OBJ_STATE) &= ~0x8080;
                        U8(obj + OBJ_STATE) |= 0x80;
                        U16(obj + OBJ_STEPS) = 0;
                        if (U8(obj + OBJ_FACING) & 0x80)
                            player_x -= 64;
                        else
                            player_x = player_x2 + 64;
                        int32_t n3 = player_x - I32(obj + OBJ_X);
                        if (n3 < 0)
                            n3 = -n3;
                        U16(obj + OBJ_TIMER) = n3 / 6;
                        goto L1;
                    }
                    case 11:
                        U8(obj + OBJ_STATE + 1) &= ~0x81;
                        U8(obj + OBJ_STATE + 1) |= 1;
                        I32(obj + OBJ_AIM_X) = (I32(PLAYER + OBJ_X) - I32(obj + OBJ_X)) / 19;
                        break;
                    case 12:
                        U8(obj + OBJ_STATE + 1) &= ~0x82;
                        U8(obj + OBJ_STATE + 1) |= 2;
                        break;
                    case 13:
                        U8(obj + OBJ_STATE + 1) &= ~0xA0;
                        U8(obj + OBJ_STATE + 1) |= 0x20;
                        U16(obj + OBJ_STEPS) = 0;
                        I32(obj + OBJ_SPEED_Y) = -10;
                        if (U8(obj + OBJ_FACING) & 0x80)
                            n4 = 6;
                        else
                            n4 = -6;
                        I32(obj + OBJ_AIM_X) = n4;
                        goto L1;
                    case 14:
                        U8(obj + OBJ_STATE + 1) &= ~0xC0;
                        U8(obj + OBJ_STATE + 1) |= 0x40;
                        break;
                    case 15:
                        goto L4;
                    case 16:
                        goto L5;
                    case 17:
                        goto L6;
                    case 18:
                        goto L7;
                    case 19:
                        goto L8;
                    case 20:
                        goto L9;
                    case 21:
                        goto L10;
                    case 22:
                        goto L11;
                    case 23:
                        goto L12;
                    case 24:
                        goto L13;
                    case 25:
                        goto L14;
                    case 26:
                        goto L15;
                    case 27:
                        goto L16;
                    case 28:
                        goto L17;
                    case 29:
                        goto L18;
                    case 30:
                        goto L19;
                    case 31:
                        goto L20;
                    case 32:
                        goto L21;
                    case 33:
                        goto L22;
                    case 34:
                        goto L23;
                    case 35:
                        goto L24;
                    case 36:
                        goto L25;
                    }
                    U16(obj + OBJ_STEPS) = 0;
                    goto L1;
L3:;
                    e_music_play(n, 0);
                    goto L1;
L2:;
                    U16(obj + OBJ_STEPS) = 0;
                    I32(obj + OBJ_ANIM_STEP)++;
                }
            }
L1:;
            I32(PROBE_DY) = -16;
            I32(PROBE_H) = 16;
            I32(PROBE_DX) = -16;
            I32(PROBE_W) = 16;
            I32(PUSH_X) = 0;
            I32(PUSH_Y) = 0;
            if (U8(obj + OBJ_STATE) & 1) {
                U16(obj + OBJ_STEPS)++;
                if (U16(obj + OBJ_STEPS) != 3) {
                    int32_t steps = U16(obj + OBJ_STEPS);
                    if ((uint16_t)steps != 7) {
                        if ((int16_t)steps > 7) {
                            if (I32(obj + OBJ_CHECK_LEFT) + 48 >= I32(PLAYER + OBJ_X)) {
                                U8(obj + OBJ_STATE) &= ~1;
                                U8(obj + OBJ_STATE + 1) |= 0x80;
                                U16(obj + OBJ_STEPS) = 0;
                                U8(SCRIPT_KEYS) = 0;
                                I32(PLAYER) = 18;
                                U8(PLAYER + OBJ_FACING) = 0;
                                I32(PLAYER + OBJ_ANIM_STEP) = 0;
                                U16(X_POSED) = 0;
                            } else
                                U8(SCRIPT_KEYS) = 2;
                        }
                    } else {
                        map_set_block(0x90, 0xD0, 1, 52);
                        map_set_block(0xA0, 0xD0, 1, 53);
                        I32(PLAYER) = 20;
                        I32(PLAYER + OBJ_ANIM_STEP) = 0;
                        U8(SCRIPT_KEYS) = 0;
                        U8(SCRIPT_KEYS2) = 0;
                    }
                } else {
                    map_set_block(0x80, 0xD0, 1, 51);
                    map_set_block(0xB0, 0xD0, 1, 54);
                }
            } else {
                if (!(U8(obj + OBJ_STATE) & 4)) {
                    if (!(U8(obj + OBJ_STATE) & 2)) {
                        if (!(U8(obj + OBJ_STATE) & 8)) {
                            if (U8(obj + OBJ_STATE) & 0x10) {
                                if (I16(obj + OBJ_STEPS) >= 2) {
                                    if (I16(obj + OBJ_STEPS) >= 4) {
                                        U16(LAND_HIT) = ASM(0x035F87 /* layer_render */, obj, 1, 1);
                                        I32(obj + OBJ_X) += I32(PUSH_X);
                                        I32(obj + OBJ_Y) += I32(PUSH_Y);
                                        if (!(U8(LAND_HIT) & 0x18)) {
                                            if (!(U8(LAND_HIT) & 4)) {
                                                if (I32(obj + OBJ_SPEED_Y) > 0) {
                                                    dog_set = I32(DOG_SET) + 8;
                                                    goto L26;
                                                }
                                                dog_set = I32(DOG_SET) + 7;
                                                goto L26;
                                            }
                                            I32(obj + OBJ_SPEED_X) = 0;
                                            U16(obj + OBJ_STEPS)++;
                                            if (I16(obj + OBJ_STEPS) >= 7) {
                                                U8(obj + OBJ_STATE + 1) |= 0x80;
                                                U16(obj + OBJ_STATE) &= ~0x1010;
                                                goto L27;
                                            }
                                            dog_set = I32(DOG_SET) + 9;
                                            goto L26;
                                        }
                                        U8(obj + OBJ_STATE + 1) |= 0x80;
                                        U8(obj + OBJ_STATE) &= ~0x10;
                                        object_set_frame(obj, EFFECT_FRAMES + (I32(DOG_SET) + 11) * FRAME_SIZE);
                                        n5 = 0x8003;
                                        goto L28;
                                    }
                                    dog_set2 = I32(DOG_SET) + 6;
                                } else
                                    dog_set2 = I32(DOG_SET) + 3;
                                n6 = obj;
                                n7 = EFFECT_FRAMES + dog_set2 * FRAME_SIZE;
                                goto L29;
                            }
                            if (!(U8(obj + OBJ_STATE) & 0x20)) {
                                if (U8(obj + OBJ_STATE) & 0x40) {
                                    U16(LAND_HIT) = ASM(0x035F87 /* layer_render */, obj, 1, 1);
                                    I32(obj + OBJ_X) += I32(PUSH_X);
                                    I32(obj + OBJ_Y) += I32(PUSH_Y);
                                    U16(obj + OBJ_STEPS)++;
                                    object_set_frame(obj, EFFECT_FRAMES + (((I16(obj + OBJ_STEPS) >> 1) & 7) + I32(DOG_SET) + 15) * FRAME_SIZE);
                                    if (!(U8(LAND_HIT) & 4))
                                        goto L30;
                                    I32(obj + OBJ_SPEED_X) = 0;
                                    U8(obj + OBJ_STATE + 1) |= 0x80;
                                    U8(obj + OBJ_STATE) &= ~0x40;
                                    goto L27;
                                }
                                if (!(U8(obj + OBJ_STATE) & 0x80)) {
                                    if (U8(obj + OBJ_STATE + 1) & 1) {
                                        U16(obj + OBJ_STEPS)++;
                                        if (I16(obj + OBJ_STEPS) < 4) {
                                            steps2 = I16(obj + OBJ_STEPS) >> 1;
                                            dog_set = I32(DOG_SET) + 3;
                                            goto L31;
                                        }
                                        if (I16(obj + OBJ_STEPS) >= 16) {
                                            if (I16(obj + OBJ_STEPS) >= 24) {
                                                U8(obj + OBJ_STATE + 1) &= ~0x81;
                                                U8(obj + OBJ_STATE + 1) |= 0x80;
                                                U16(obj + OBJ_STEPS) = 0;
                                                n8 = 94;
                                                goto L32;
                                            }
                                            dog_set3 = ((I16(obj + OBJ_STEPS) >> 1) & 1) + I32(DOG_SET) + 3;
                                            goto L33;
                                        }
                                        object_set_frame(obj, EFFECT_FRAMES + (I32(DOG_SET) + 5) * FRAME_SIZE);
                                        if (U8(obj + OBJ_STEPS) & 1)
                                            goto L30;
                                        I32(SPAWNER + OBJ_X) = I32(obj + OBJ_BOXES + 0x10);
                                        I32(SPAWNER + OBJ_Y) = I32(obj + OBJ_BOXES + 0x14);
                                        U8(SPAWNER + OBJ_FACING) = U8(obj + OBJ_FACING);
                                        I32(SPAWNER + OBJ_AIM_X) = I32(obj + OBJ_AIM_X);
                                        I32(SPAWNER + OBJ_AIM_Y) = 7;
                                        n9 = 0x68;
                                    } else if (U8(obj + OBJ_STATE + 1) & 2) {
                                        U16(obj + OBJ_STEPS)++;
                                        if (I16(obj + OBJ_STEPS) >= 32) {
                                            U8(obj + OBJ_STATE + 1) &= ~0x82;
                                            goto L34;
                                        }
                                        object_set_frame(obj, EFFECT_FRAMES + (1 - ((I16(obj + OBJ_STEPS) >> 2) & 1) + I32(DOG_SET)) * FRAME_SIZE);
                                        if ((uint8_t)(U16(obj + OBJ_STEPS) & 7) != 6)
                                            goto L30;
                                        I32(SPAWNER + OBJ_X) = I32(obj + OBJ_BOXES + 0x10);
                                        I32(SPAWNER + OBJ_Y) = I32(obj + OBJ_BOXES + 0x14);
                                        U8(SPAWNER + OBJ_FACING) = U8(obj + OBJ_FACING);
                                        I32(SPAWNER + OBJ_AIM_X) = (I32(PLAYER + OBJ_X) - I32(obj + OBJ_X)) / 19;
                                        I32(SPAWNER + OBJ_AIM_Y) = -8;
                                        n9 = 0x69;
                                    } else {
                                        if (U8(obj + OBJ_STATE + 1) & 0x20) {
                                            I32(PUSH_X) = I32(obj + OBJ_AIM_X);
                                            I32(obj + OBJ_SPEED_X) = 0;
                                            U16(LAND_HIT) = ASM(0x035F87 /* layer_render */, obj, 1, 1);
                                            I32(obj + OBJ_X) += I32(PUSH_X);
                                            I32(obj + OBJ_Y) += I32(PUSH_Y);
                                            object_set_frame(obj, EFFECT_FRAMES + (I32(DOG_SET) + 14) * FRAME_SIZE);
                                            if (!(U8(LAND_HIT) & 4)) {
                                                if (!(U8(LAND_HIT) & 0x18))
                                                    goto L30;
                                                I32(obj + OBJ_AIM_X) = -I32(obj + OBJ_AIM_X);
                                                goto L30;
                                            }
                                            U8(obj + OBJ_STATE + 1) &= ~0xA0;
                                            goto L34;
                                        }
                                        if (!(U8(obj + OBJ_STATE + 1) & 0x40))
                                            goto L30;
                                        U8(obj + OBJ_FLAGS) &= ~8;
                                        U16(obj + OBJ_STEPS)++;
                                        if (U16(obj + OBJ_STEPS) == 1) {
                                            U8(SPAWNER + OBJ_FACING) = U8(obj + OBJ_FACING);
                                            I32(SPAWNER + OBJ_X) = I32(obj + OBJ_X);
                                            I32(SPAWNER + OBJ_Y) = I32(obj + OBJ_Y);
                                            int32_t i = 0;
                                            do {
                                                int32_t n10 = EFFECT_FRAMES + (I32(DOG_SET) + i + 23) * FRAME_SIZE;
                                                int32_t random = ASM0(0x072981 /* rand */) & 7;
                                                int32_t random2 = ASM0(0x072981 /* rand */) & 0xF;
                                                sigma_piece(random2 - 8, random - 8, n10);
                                                i++;
                                            } while (i < 5);
                                            n8 = 39;
                                            goto L32;
                                        }
                                        if (I16(obj + OBJ_STEPS) >= 32) {
                                            U8(obj + OBJ_FLAGS) &= ~0x10;
                                            U16(obj + OBJ_STATE) = 0;
                                            U8(obj + OBJ_STATE + 1) |= 0x80;
                                            U16(obj + OBJ_HITS) = 33;
                                            U16(obj + OBJ_STEPS) = 0;
                                            I32(obj + OBJ_ANIM_STEP) = 0;
                                            e_music_set_volume(0, 0x3E8);
                                            U8(SIGMA_PROGRESS) |= 0x20;
                                            goto L30;
                                        }
                                        int32_t random3 = ASM0(0x072981 /* rand */) & 0x3F;
                                        I32(SPAWNER + OBJ_X) = I32(obj + OBJ_X) + random3 - 32;
                                        int32_t random4 = ASM0(0x072981 /* rand */) & 0x3F;
                                        I32(SPAWNER + OBJ_Y) = I32(obj + OBJ_Y) + random4 - 32;
                                        n9 = 0;
                                    }
                                    object_spawn(SPAWNER, n9);
                                    goto L35;
                                }
                                if (U8(obj + OBJ_FACING) & 0x80)
                                    n11 = -6;
                                else
                                    n11 = 6;
                                I32(PUSH_X) = n11;
                                I32(obj + OBJ_SPEED_X) = 0;
                                U16(LAND_HIT) = ASM(0x035F87 /* layer_render */, obj, 1, 1);
                                I32(obj + OBJ_X) += I32(PUSH_X);
                                I32(obj + OBJ_Y) += I32(PUSH_Y);
                                object_set_frame(obj, EFFECT_FRAMES + (I32(DOG_SET) + (I16(obj + OBJ_STEPS) >> 1) + 6) * FRAME_SIZE);
                                U16(obj + OBJ_STEPS)++;
                                if (I16(obj + OBJ_STEPS) > 9)
                                    U16(obj + OBJ_STEPS) = 0;
                                U16(obj + OBJ_TIMER)--;
                                if (I16(obj + OBJ_TIMER) > 0 && !(U8(LAND_HIT) & 0x18))
                                    goto L30;
                                U8(obj + OBJ_STATE + 1) |= 0x80;
                                U8(obj + OBJ_STATE) &= ~0x80;
                                dog_set3 = I32(DOG_SET) + 2;
L33:;
                                dog_set = EFFECT_FRAMES + dog_set3 * FRAME_SIZE;
                                goto L36;
                            }
                            U16(obj + OBJ_STEPS)++;
                            if (I16(obj + OBJ_STEPS) >= 12) {
                                U8(obj + OBJ_STATE) &= ~0x20;
                                U16(obj + OBJ_STATE) |= 0x1010;
                                U16(obj + OBJ_STEPS) = 4;
                                if (U8(obj + OBJ_FACING) & 0x80) {
                                    U8(obj + OBJ_FACING) = 0;
                                    I32(obj + OBJ_SPEED_X) = 18;
                                } else {
                                    U8(obj + OBJ_FACING) = 0x80;
                                    I32(obj + OBJ_SPEED_X) = -18;
                                }
                                int32_t n12 = I32(PLAYER + OBJ_Y) - I32(obj + OBJ_Y);
                                if (n12 > -8) {
                                    if (n12 >= 32) {
                                        I32(obj + OBJ_SPEED_Y) = -4;
                                        goto L30;
                                    }
                                    I32(obj + OBJ_SPEED_Y) = -8;
                                    goto L30;
                                }
                                I32(obj + OBJ_SPEED_Y) = -12;
                                goto L30;
                            }
                            steps2 = I32(DOG_SET) + 11;
                            dog_set = I16(obj + OBJ_STEPS) >> 2;
L31:;
                            dog_set += steps2;
                            goto L26;
                        }
                        object_face_player(obj);
                        U16(obj + OBJ_STEPS)++;
                        if (I16(obj + OBJ_STEPS) < 8)
                            goto L27;
                        if (I16(obj + OBJ_STEPS) < 12) {
                            n13 = I32(DOG_SET) * FRAME_SIZE + 0x108;
                            dog_set = EFFECT_FRAMES;
                            goto L37;
                        }
                        if (I16(obj + OBJ_STEPS) < 20)
                            goto L27;
                        U8(obj + OBJ_STATE) &= ~8;
                        U8(obj + OBJ_STATE + 1) |= 0x80;
                        U16(obj + OBJ_STEPS) = 0;
                        int32_t random5 = ASM0(0x072981 /* rand */) & 0xFF;
                        if (I32(PLAYER + OBJ_Y) - I32(obj + OBJ_Y) >= 0)
                            n14 = I32(PLAYER + OBJ_Y) - I32(obj + OBJ_Y);
                        else
                            n14 = -(I32(PLAYER + OBJ_Y) - I32(obj + OBJ_Y));
                        if (n14 <= 40 && random5 >= 32) {
                            if (random5 >= 0x70) {
                                if (random5 >= 0xC0) {
                                    if (random5 >= 0xE0)
                                        n5 = 0x8007;
                                    else
                                        n5 = 0x8006;
                                } else
                                    n5 = 0x8005;
                            } else
                                n5 = 0x8001;
                        } else
                            n5 = 0x8002;
L28:;
                        anim_goto(SIGMA_SCRIPT, obj, n5);
                        goto L30;
L27:;
                        dog_set = I32(DOG_SET) + 2;
L26:;
                        n13 = EFFECT_FRAMES;
                        dog_set = dog_set * FRAME_SIZE;
L37:;
                        dog_set += n13;
L36:;
                        object_set_frame(obj, dog_set);
L35:;
                        goto L30;
                    }
                    U16(obj + OBJ_STEPS)++;
                    int32_t steps3 = U16(obj + OBJ_STEPS);
                    if ((int16_t)steps3 >= 8) {
                        if ((int16_t)steps3 >= 8) {
                            if (I16(obj + OBJ_STEPS) >= 32) {
                                if (I16(obj + OBJ_STEPS) >= 36) {
                                    if (I16(obj + OBJ_STEPS) < 64) {
                                        if ((int16_t)(uint8_t)(U16(obj + OBJ_STEPS) & 0xF) >= 2) {
                                            dog_set4 = ((I16(obj + OBJ_STEPS) >> 2) & 1) + I32(DOG_SET) + 3;
                                            goto L38;
                                        }
                                        dog_set4 = I32(DOG_SET) + 5;
                                        goto L38;
                                    }
                                    if (I16(obj + OBJ_STEPS) >= 68) {
                                        U8(obj + OBJ_STATE) &= ~2;
                                        U8(obj + OBJ_STATE + 1) |= 0x80;
                                        U16(obj + OBJ_STEPS) = 0;
                                        goto L39;
                                    }
                                }
                                dog_set4 = I32(DOG_SET) + 2;
L38:;
                                sigma_set = EFFECT_FRAMES + dog_set4 * FRAME_SIZE;
                            } else {
                                if (U16(obj + OBJ_STEPS) == 8) {
                                    U8(part1 + OBJ_FLAGS) &= ~8;
                                    e_sound_play(0x75);
                                }
                                sigma_set = EFFECT_FRAMES + (((I16(obj + OBJ_STEPS) >> 2) & 1) + I32(DOG_SET)) * FRAME_SIZE;
                            }
                            n15 = obj;
                            goto L40;
                        }
                        sigma_set2 = I32(SIGMA_SET);
                        I32(part1 + OBJ_Y) -= 32;
                        sigma_set2 = sigma_set2 * FRAME_SIZE;
                        sigma_set = EFFECT_FRAMES;
                    } else {
                        sigma_set = I32(SIGMA_SET);
                        I32(part1 + OBJ_Y) -= 32;
                        sigma_set2 = EFFECT_FRAMES;
                        sigma_set = sigma_set * FRAME_SIZE;
                    }
                    n15 = part1;
                    sigma_set += sigma_set2;
L40:;
                    object_set_frame(n15, sigma_set);
L39:;
                    if (I16(obj + OBJ_HITS) > 32 && I16(obj + OBJ_STEPS) > 31) {
                        U16(obj + OBJ_HITS) = 1;
                        n8 = 30;
                    } else {
                        if (I16(obj + OBJ_HITS) >= 32)
                            goto L30;
                        U16(obj + OBJ_HITS)++;
                        n8 = 30;
                    }
L32:;
                    e_sound_play(n8);
                    goto L30;
                }
                U8(obj + OBJ_FLAGS) |= 8;
                U8(part1 + OBJ_FLAGS) |= 8;
                if (I16(obj + OBJ_STEPS) >= 32) {
                    U8(obj + OBJ_STATE) &= ~4;
                    goto L34;
                }
                I32(obj + OBJ_Y) = I32(obj + OBJ_AIM_Y) + I32(SIGMA_ARRIVAL_Y + ((I16(obj + OBJ_STEPS) >> 1) << 2));
                U8(obj + OBJ_FACING) = 0x80;
                I32(part1 + OBJ_X) = I32(obj + OBJ_X) + 8;
                I32(part1 + OBJ_Y) = I32(obj + OBJ_BOTTOM) - I32(0x28A2DC + I32(SIGMA_SET) * FRAME_SIZE);
                U8(part1 + OBJ_FACING) = 0x80;
                object_set_frame(obj, EFFECT_FRAMES + (I32(DOG_SET) + 3) * FRAME_SIZE);
                n6 = part1;
                n7 = EFFECT_FRAMES + I32(SIGMA_SET) * FRAME_SIZE;
L29:;
                object_set_frame(n6, n7);
                U16(obj + OBJ_STEPS)++;
                goto L30;
L34:;
                U8(obj + OBJ_STATE + 1) |= 0x80;
                U16(obj + OBJ_STEPS) = 0;
            }
L30:;
            if (I16(obj + OBJ_HITS) <= 32)
                meter_draw(0x12C, 56, I16(obj + OBJ_HITS), 32, BOSS_BAR_FRAME);
            sigma_flash(obj, 0, 11);
            if ((uint16_t)object_hurt_player(obj) == 0 || !(U8(obj + OBJ_STATE + 1) & 0x10))
                { FREE(FRAME); return; }
            U8(obj + OBJ_STATE + 1) |= 0x80;
            U16(obj + OBJ_STATE) &= ~0x1010;
            anim_goto(SIGMA_SCRIPT, obj, 0x8004);
            { FREE(FRAME); return; }
        }
        if (U8(SIGMA_PROGRESS) & 0x40) {
            if (U8(SIGMA_PROGRESS) & 0x80) {
                if (!(U8(obj + OBJ_FLAGS) & 0x10)) {
                    I32(obj + 0xF) = 0;
                    U8(obj + OBJ_FLAGS) |= 0x10;
                    e_music_set_volume(0, 0x3E8);
                    { FREE(FRAME); return; }
                }
                if (I32(obj + 0xF) >= 0xBC) {
                    if (I32(obj + 0xF) < 0xBD) {
                        U16(I32(at) + OBJ_FLAGS) = 0;
                        U16(I32(at + 0x4) + OBJ_FLAGS) = 0;
                        ASM(0x015248 /* dialog_run */, 19, 0);
                        e_sound_play(0x73);
                        I32(obj + 0xF)++;
                        { FREE(FRAME); return; }
                    }
                    if (I32(obj + 0xF) >= 0xC0) {
                        if (I32(obj + 0xF) >= 0xE0) {
                            int32_t j = 0;
                            uint32_t part_ = obj;
                            while (j < I32(TYPE_SLOTS + I32(obj + OBJ_TYPE) * 4)) {
                                U16(part_ + OBJ_FLAGS) = 0;
                                U16(part_ + OBJ_STATE) = 0;
                                j++;
                                part_ += OBJ_SIZE;
                            }
                            U8(STAGES_DONE_HIGH) |= 0x10;
                            I32(PLAYER) = 10;
                            I32(PLAYER + OBJ_ANIM_STEP) = 1;
                            { FREE(FRAME); return; }
                        }
                        if (U8(obj + 0xF) & 1) {
                            int32_t random6 = ASM0(0x072981 /* rand */) & 0x7F;
                            I32(SPAWNER + OBJ_X) = I32(obj + OBJ_X) + random6 - 64;
                            int32_t random7 = ASM0(0x072981 /* rand */) & 0x3F;
                            I32(SPAWNER + OBJ_Y) = I32(obj + OBJ_Y) + random7 - 32;
                            object_spawn(SPAWNER, 0);
                        }
                        I32(LIGHT_NEXT) = ((0xDF - I32(obj + 0xF)) >> 1) + 32;
                        I32(obj + 0xF)++;
                        { FREE(FRAME); return; }
                    }
                    if ((I32(obj + 0xF) & 3) == 3) {
                        int32_t random8 = ASM0(0x072981 /* rand */) & 0x3F;
                        I32(SPAWNER + OBJ_X) = I32(obj + OBJ_X) + random8 - 32;
                        int32_t random9 = ASM0(0x072981 /* rand */) & 0x3F;
                        I32(SPAWNER + OBJ_Y) = I32(obj + OBJ_Y) + random9 - 32;
                        object_spawn(SPAWNER, 0);
                    }
                    I32(obj + 0xF)++;
                    if (I32(obj + 0xF) > 0xBF)
                        I32(obj + 0xF) = 0xBE;
                    if (!((ASM(0x015248 /* dialog_run */, 19, 1) >> 8) & 0x80))
                        { FREE(FRAME); return; }
                    I32(obj + 0xF) = 0xC0;
                    { FREE(FRAME); return; }
                }
                if (I32(obj + 0xF) > 95) {
                    I32(PUSH_X) = 0;
                    I32(PUSH_Y) = 0;
                    I32(obj + OBJ_SPEED_X) = 0;
                    U16(LAND_HIT) = ASM(0x035F87 /* layer_render */, obj, 1, 1);
                    I32(obj + OBJ_X) += I32(PUSH_X);
                    I32(obj + OBJ_Y) += I32(PUSH_Y);
                    object_set_frame(obj, EFFECT_FRAMES + (I32(SIGHEAD_SET) + 46) * FRAME_SIZE);
                    I32(part1 + OBJ_X) = I32(obj + OBJ_X);
                    I32(part1 + OBJ_Y) = I32(obj + OBJ_Y);
                    object_set_frame(part1, EFFECT_FRAMES + (I32(SIGHEAD_SET) + 47) * FRAME_SIZE);
                }
                if ((I32(obj + 0xF) & 3) == 3) {
                    int32_t random10 = ASM0(0x072981 /* rand */) & 0x3F;
                    I32(SPAWNER + OBJ_X) = I32(obj + OBJ_X) + random10 - 32;
                    int32_t random11 = ASM0(0x072981 /* rand */) & 0x3F;
                    I32(SPAWNER + OBJ_Y) = I32(obj + OBJ_Y) + random11 - 32;
                    object_spawn(SPAWNER, 0);
                }
                int32_t n16 = 0;
                int32_t k = 0;
                for (;;) {
                    I32(PUSH_X) = 0;
                    I32(PUSH_Y) = 0;
                    I32(I32(at + n16) + OBJ_SPEED_X) = 0;
                    U16(LAND_HIT) = ASM(0x035F87 /* layer_render */, I32(at + n16), 1, 1);
                    uint32_t part_n2 = U32(at + n16);
                    I32(part_n2 + OBJ_X) += I32(PUSH_X);
                    uint32_t part_n3 = U32(at + n16);
                    I32(part_n3 + OBJ_Y) += I32(PUSH_Y);
                    object_set_frame(I32(at + n16), EFFECT_FRAMES + I32(SIGHEAD_SET) * FRAME_SIZE);
                    if (U8(LAND_HIT) & 4 && (I32(obj + 0xF) & 3) == k) {
                        I32(at + 0x8) = I32(at + n16);
                        int32_t random12 = ASM0(0x072981 /* rand */) & 0x3F;
                        I32(SPAWNER + OBJ_X) = I32(I32(at + 0x8) + OBJ_X) + random12 - 32;
                        I32(at + 0x8) = I32(at + n16);
                        int32_t random13 = ASM0(0x072981 /* rand */) & 0x3F;
                        I32(SPAWNER + OBJ_Y) = random13 + I32(I32(at + 0x8) + OBJ_Y) - 32;
                        object_spawn(SPAWNER, 0);
                    }
                    if (k + 1 >= 2) {
                        I32(obj + 0xF)++;
                        { FREE(FRAME); return; }
                    }
                    n16 += 4;
                    k++;
                }
            } else {
                if (I16(obj + OBJ_HITS) <= 0) {
                    U16(obj + OBJ_STATE) = 0;
                    U16(obj + OBJ_STEPS) = 0;
                    I32(PLAYER) = 18;
                    I32(PLAYER + OBJ_ANIM_STEP) = 0;
                    U16(X_POSED) = 0;
                    U8(SIGMA_PROGRESS) |= 0x80;
                }
                if (!(U8(obj + OBJ_STATE + 1) & 0x80))
                    goto L24;
                e_anim_run(SIGMA_SCRIPT3, obj);
                int32_t anim_cmd2 = U16(ANIM_CMD) - 1;
                if ((uint16_t)anim_cmd2 > 8)
                    goto L24;
                switch ((uint16_t)anim_cmd2) {
                case 0:
                    goto L17;
                case 1:
                    goto L18;
                case 2:
                    goto L19;
                case 3:
                    goto L20;
                case 4:
                    goto L21;
                case 5:
                    goto L22;
                case 6:
                    goto L23;
                case 7:
                    goto L24;
                case 8:
                    goto L25;
                }
            }
        } else {
            if (!(U8(obj + OBJ_FLAGS) & 0x10) && I16(obj + OBJ_HITS) <= 0) {
                U8(obj + OBJ_FLAGS) |= 0x10;
                U16(obj + OBJ_STATE) = 0x8000;
                I32(PLAYER) = 18;
                I32(PLAYER + OBJ_ANIM_STEP) = 0;
                U16(X_POSED) = 0;
                anim_goto(SIGMA_SCRIPT2, obj, 0x8009);
            }
            if (!(U8(obj + OBJ_STATE + 1) & 0x80))
                goto L41;
            e_anim_run(SIGMA_SCRIPT2, obj);
            int32_t anim_cmd3 = U16(ANIM_CMD) - 1;
            if ((uint16_t)anim_cmd3 > 12)
                goto L41;
            switch ((uint16_t)anim_cmd3) {
            case 0:
                goto L4;
            case 1:
                goto L5;
            case 2:
                goto L6;
            case 3:
                goto L7;
            case 4:
                goto L8;
            case 5:
                goto L9;
            case 6:
                goto L10;
            case 7:
                goto L11;
            case 8:
                goto L12;
            case 9:
                goto L13;
            case 10:
                goto L14;
            case 11:
                goto L15;
            case 12:
                break;
            case 13:
                goto L17;
            case 14:
                goto L18;
            case 15:
                goto L19;
            case 16:
                goto L20;
            case 17:
                goto L21;
            case 18:
                goto L22;
            case 19:
                goto L23;
            case 20:
                goto L24;
            case 21:
                goto L25;
            }
        }
L16:;
        U8(obj + OBJ_STATE + 1) &= ~0xC0;
        U8(obj + OBJ_STATE + 1) |= 0x40;
        U16(obj + OBJ_STEPS) = 0;
        e_music_set_volume(0, 0x3E8);
        object_set_frame(obj, EFFECT_FRAMES + (I32(SIGMA_SET) + 15) * FRAME_SIZE);
        I32(PLAYER) = 20;
        I32(PLAYER + OBJ_ANIM_STEP) = 0;
        U8(SCRIPT_KEYS) = 0;
        U8(SCRIPT_KEYS2) = 0;
        int32_t n17 = 0x73;
        goto L42;
L15:;
        U8(obj + OBJ_STATE + 1) &= ~0x82;
        U8(obj + OBJ_STATE + 1) |= 2;
        U16(obj + OBJ_STEPS) = 0;
        I32(obj + OBJ_AIM_X) = I32(PLAYER + OBJ_X);
        I32(obj + OBJ_AIM_Y) = I32(PLAYER + OBJ_Y);
        goto L41;
L14:;
        if (I32(PLAYER + OBJ_Y) <= I32(obj + OBJ_Y)) {
            anim_goto(SIGMA_SCRIPT2, obj, 0x8003);
            goto L41;
        }
        U8(obj + OBJ_STATE + 1) &= ~0x81;
        U8(obj + OBJ_STATE + 1) |= 1;
        goto L43;
L13:;
        U16(obj + OBJ_STATE) &= ~0x8080;
        U8(obj + OBJ_STATE) |= 0x80;
        goto L43;
L12:;
        if ((int32_t)(ASM0(0x072981 /* rand */) & 0xFF) >= 80)
            goto L41;
        U16(obj + OBJ_STATE) &= ~0x8040;
        U8(obj + OBJ_STATE) |= 0x40;
        U16(obj + OBJ_STEPS) = 0;
        U16(obj + OBJ_WEAPON) = 0;
        goto L41;
L11:;
        U16(obj + OBJ_STATE) &= ~0x8020;
        U8(obj + OBJ_STATE) |= 0x20;
        U16(obj + OBJ_STEPS) = 0;
        U16(obj + OBJ_DAMAGE) = 14;
        n17 = 87;
L42:;
        e_sound_play(n17);
        goto L41;
L10:;
        U16(obj + OBJ_STATE) &= ~0x8010;
        U8(obj + OBJ_STATE) |= 0x10;
        goto L43;
L9:;
        U16(obj + OBJ_STATE) &= ~0x8008;
        U8(obj + OBJ_STATE) |= 8;
        goto L43;
L8:;
        I32(PLAYER) = 3;
        int32_t n18 = 7;
        goto L44;
L7:;
        U16(obj + OBJ_STATE) &= ~0x8002;
        U8(obj + OBJ_STATE) |= 2;
L43:;
        U16(obj + OBJ_STEPS) = 0;
        goto L41;
L6:;
        if (!((ASM(0x015248 /* dialog_run */, I16(ANIM_PART), U16(ANIM_FRAME)) >> 8) & 0x80))
            goto L41;
        U16(obj + OBJ_STEPS) = 0;
        goto L45;
L5:;
        U16(obj + OBJ_STATE) &= ~0x8004;
        U8(obj + OBJ_STATE) |= 4;
        U16(obj + OBJ_STEPS) = 0;
        I32(obj + OBJ_AIM_X) = I32(obj + OBJ_X);
        I32(obj + OBJ_AIM_Y) = I32(obj + OBJ_Y);
        n18 = 1;
L44:;
        e_music_play(n18, 0);
        goto L41;
L4:;
        object_reset(obj, obj, 0x7C, EFFECT_FRAMES + I32(SIGMA_SET) * FRAME_SIZE, 33);
        U16(obj + OBJ_WEAPON) = 18;
        U16(obj + OBJ_DAMAGE) = 10;
        U16(obj + OBJ_STATE) &= ~0x8001;
        U8(obj + OBJ_STATE) |= 1;
        U16(obj + OBJ_STEPS) = 0;
        U8(part1 + OBJ_FLAGS2) &= ~0x80;
        I32(PLAYER) = 20;
        I32(PLAYER + OBJ_ANIM_STEP) = 0;
        U8(SCRIPT_KEYS) = 0;
        U8(SCRIPT_KEYS2) = 0;
L45:;
        I32(obj + OBJ_ANIM_STEP)++;
L41:;
        I32(PROBE_DY) = -16;
        I32(PROBE_H) = 16;
        I32(PROBE_DX) = -16;
        I32(PROBE_W) = 16;
        I32(PUSH_X) = 0;
        I32(PUSH_Y) = 0;
        if (U8(obj + OBJ_STATE) & 1) {
            if (I32(obj + OBJ_CHECK_LEFT) + 52 >= I32(PLAYER + OBJ_X)) {
                if (I32(obj + OBJ_CHECK_LEFT) + 44 <= I32(PLAYER + OBJ_X)) {
                    U8(obj + OBJ_STATE) &= ~1;
                    U8(obj + OBJ_STATE + 1) |= 0x80;
                    U16(obj + OBJ_STEPS) = 0;
                    U8(SCRIPT_KEYS) = 0;
                    I32(PLAYER) = 18;
                    U8(PLAYER + OBJ_FACING) = 0;
                    I32(PLAYER + OBJ_ANIM_STEP) = 0;
                    U16(X_POSED) = 0;
                } else
                    U8(SCRIPT_KEYS) = 1;
            } else
                U8(SCRIPT_KEYS) = 2;
        } else {
            if (!(U8(obj + OBJ_STATE) & 4)) {
                if (U8(obj + OBJ_STATE) & 2) {
                    U16(obj + OBJ_STEPS)++;
                    if (I16(obj + OBJ_STEPS) >= 2) {
                        if (I16(obj + OBJ_STEPS) >= 64) {
                            U8(obj + OBJ_STATE) &= ~2;
                            U8(obj + OBJ_STATE + 1) |= 0x80;
                            U16(obj + OBJ_STEPS) = 0;
                            U8(part1 + OBJ_FLAGS) &= ~8;
                            goto L46;
                        }
                        if (U8(obj + OBJ_STEPS) & 1)
                            I32(part1 + OBJ_X)++;
                        if (U8(obj + OBJ_STEPS) & 2)
                            U8(part1 + OBJ_FLAGS) &= ~8;
                        else {
                            U8(part1 + OBJ_FLAGS) |= 8;
                            if (U8(obj + OBJ_STEPS) & 1)
                                I32(part1 + OBJ_Y)--;
                            object_set_frame(part1, EFFECT_FRAMES + (I32(SIGMA_SET) + 2) * FRAME_SIZE);
                        }
                        if (I16(obj + OBJ_STEPS) >= 8) {
                            if (I16(obj + OBJ_STEPS) >= 12) {
                                if (I16(obj + OBJ_STEPS) < 16) {
                                    object_set_frame(obj, EFFECT_FRAMES + (I32(SIGMA_SET) + 4) * FRAME_SIZE);
                                    if (U16(obj + OBJ_STEPS) != 12)
                                        goto L46;
                                    e_sound_play(0x76);
                                    goto L46;
                                }
                                if (I16(obj + OBJ_STEPS) >= 18) {
                                    if (I16(obj + OBJ_STEPS) >= 20)
                                        sigma_set3 = I32(SIGMA_SET) + 7;
                                    else
                                        sigma_set3 = I32(SIGMA_SET) + 6;
                                } else
                                    sigma_set3 = I32(SIGMA_SET) + 5;
                            } else
                                sigma_set3 = I32(SIGMA_SET) + 3;
                        } else
                            sigma_set3 = I32(SIGMA_SET) + 1;
                        n19 = obj;
                        n20 = EFFECT_FRAMES + sigma_set3 * FRAME_SIZE;
                    } else {
                        object_set_frame(obj, EFFECT_FRAMES + I32(SIGMA_SET) * FRAME_SIZE);
                        I32(part1 + OBJ_X) = I32(obj + OBJ_X);
                        I32(part1 + OBJ_Y) = I32(obj + OBJ_Y);
                        U8(part1 + OBJ_FACING) = U8(obj + OBJ_FACING);
                        n19 = part1;
                        n20 = EFFECT_FRAMES + (I32(SIGMA_SET) + 2) * FRAME_SIZE;
                    }
                    object_set_frame(n19, n20);
L46:;
                    if (I16(obj + OBJ_HITS) > 32 && I16(obj + OBJ_STEPS) > 31)
                        U16(obj + OBJ_HITS) = 1;
                    else {
                        if (I16(obj + OBJ_HITS) >= 32)
                            goto L47;
                        U16(obj + OBJ_HITS)++;
                    }
                    e_sound_play(30);
                    goto L47;
                }
                if (U8(obj + OBJ_STATE) & 8) {
                    object_face_player(obj);
                    U16(obj + OBJ_STEPS)++;
                    if (I16(obj + OBJ_STEPS) >= 4) {
                        U16(obj + OBJ_STEPS)++;
                        if (I16(obj + OBJ_STEPS) < 8)
                            goto L48;
                        U16(obj + OBJ_STEPS)++;
                        if (I16(obj + OBJ_STEPS) >= 12) {
                            U8(obj + OBJ_STATE) &= ~8;
                            U8(obj + OBJ_STATE + 1) |= 0x80;
                            U16(obj + OBJ_STEPS) = 0;
                            int32_t random14 = ASM0(0x072981 /* rand */) & 0xFF;
                            if (I32(PLAYER + OBJ_Y) - I32(obj + OBJ_Y) >= -40 && random14 >= 0x80) {
                                if (random14 >= 0xD0)
                                    n21 = 0x8005;
                                else
                                    n21 = 0x8001;
                                goto L49;
                            }
                            n21 = 0x8002;
                            goto L50;
                        }
                    }
                    sigma_set4 = I32(SIGMA_SET) + 7;
                    goto L51;
                }
                if (!(U8(obj + OBJ_STATE) & 0x10)) {
                    if (U8(obj + OBJ_STATE) & 0x20) {
                        U16(obj + OBJ_STEPS)++;
                        if (I16(obj + OBJ_STEPS) < 4) {
                            sigma_set4 = I32(SIGMA_SET) + 13;
                            goto L51;
                        }
                        if (I16(obj + OBJ_STEPS) < 8) {
                            sigma_set4 = I32(SIGMA_SET) + 10;
                            goto L51;
                        }
                        if (I16(obj + OBJ_STEPS) >= 16) {
                            U8(obj + OBJ_STATE) &= ~0x20;
                            U8(obj + OBJ_STATE + 1) |= 0x80;
                            U16(obj + OBJ_STEPS) = 0;
                            U16(obj + OBJ_DAMAGE) = 10;
                            goto L47;
                        }
                        sigma_set4 = I32(SIGMA_SET) + 11;
                        goto L51;
                    }
                    if (U8(obj + OBJ_STATE) & 0x40) {
                        object_face_player(obj);
                        object_set_frame(obj, EFFECT_FRAMES + (I32(SIGMA_SET) + 9) * FRAME_SIZE);
                        U16(obj + OBJ_STEPS)++;
                        if (I16(obj + OBJ_STEPS) <= 39)
                            goto L47;
                        U8(obj + OBJ_STATE) &= ~0x40;
                        U8(obj + OBJ_STATE + 1) |= 0x80;
                        U16(obj + OBJ_STEPS) = 0;
                        U16(obj + OBJ_WEAPON) = 18;
                        goto L47;
                    }
                    if (U8(obj + OBJ_STATE) & 0x80) {
                        if (I16(obj + OBJ_STEPS) > 0) {
                            int32_t steps4 = U16(obj + OBJ_STEPS);
                            U16(obj + OBJ_STEPS)++;
                            if ((int16_t)steps4 < 4)
                                goto L52;
                            U8(obj + OBJ_STATE) &= ~0x80;
                            U8(obj + OBJ_STATE + 1) |= 0x80;
                            U16(obj + OBJ_STEPS) = 0;
                            if (U8(obj + OBJ_FACING) & 0x80)
                                U8(obj + OBJ_FACING) = 0;
                            else
                                U8(obj + OBJ_FACING) = 0x80;
                            sigma_set5 = I32(SIGMA_SET) + 12;
                            goto L53;
                        }
                        if (U8(obj + OBJ_FACING) & 0x80)
                            n22 = -8;
                        else
                            n22 = 8;
                        I32(PUSH_X) = n22;
                        I32(PUSH_Y) = -1;
                        U16(LAND_HIT) = ASM(0x035F87 /* layer_render */, obj, 1, 0);
                        I32(obj + OBJ_X) += I32(PUSH_X);
                        I32(obj + OBJ_Y) += I32(PUSH_Y);
                        object_set_frame(obj, EFFECT_FRAMES + (I32(SIGMA_SET) + 12) * FRAME_SIZE);
                    } else {
                        if (!(U8(obj + OBJ_STATE + 1) & 1)) {
                            if (!(U8(obj + OBJ_STATE + 1) & 2)) {
                                if (!(U8(obj + OBJ_STATE + 1) & 0x40))
                                    goto L47;
                                if (I32(obj + OBJ_CHECK_LEFT) + 52 >= I32(PLAYER + OBJ_X)) {
                                    if (I32(obj + OBJ_CHECK_LEFT) + 44 <= I32(PLAYER + OBJ_X)) {
                                        U8(SCRIPT_KEYS) = 0;
                                        I32(PLAYER) = 18;
                                        U8(PLAYER + OBJ_FACING) = 0;
                                        I32(PLAYER + OBJ_ANIM_STEP) = 0;
                                        U16(X_POSED) = 0;
                                    } else
                                        U8(SCRIPT_KEYS) = 1;
                                } else
                                    U8(SCRIPT_KEYS) = 2;
                                if (I16(obj + OBJ_STEPS) < 96) {
                                    int32_t random15 = ASM0(0x072981 /* rand */) & 0x7F;
                                    I32(SPAWNER + OBJ_X) = I32(obj + OBJ_X) + random15 - 64;
                                    int32_t random16 = ASM0(0x072981 /* rand */) & 0x3F;
                                    I32(SPAWNER + OBJ_Y) = I32(obj + OBJ_Y) + random16 - 32;
                                    object_spawn(SPAWNER, 0);
                                }
                                if (I16(obj + OBJ_STEPS) > 63 && I16(obj + OBJ_STEPS) < 96)
                                    steps5 = 95 - I16(obj + OBJ_STEPS);
                                else {
                                    switch (U16(obj + OBJ_STEPS)) {
                                    case 96: {
                                        int32_t palette_type = I32(PALETTE_TYPE);
                                        palette_set_band(U16(TYPE_BANDS + palette_type * 4) + 5, U16(TYPE_BANDS + 2 + palette_type * 4));
                                        int32_t palette_type2 = I32(PALETTE_TYPE);
                                        palette_set_band(U16(TYPE_BANDS + palette_type2 * 4) + 10, U16(TYPE_BANDS + 2 + palette_type2 * 4) + 1);
                                        palette_set_band(40, 4);
                                        palette_set_band(41, 5);
                                        palette_set_band(42, 6);
                                        palette_set_band(43, 7);
                                        I32(obj + OBJ_X) = I32(obj + OBJ_CHECK_LEFT) + 0x8F;
                                        I32(obj + OBJ_Y) = I32(obj + OBJ_CHECK_TOP) + 44;
                                        U8(obj + OBJ_FACING) = 0;
                                        object_set_frame(obj, EFFECT_FRAMES + (I32(SIGHEAD_SET) + 43) * FRAME_SIZE);
                                        uint32_t part_n4 = U32(at + 0x10);
                                        U8(part_n4 + OBJ_FLAGS) |= 8;
                                        uint32_t part_n5 = U32(at + 0x10);
                                        I32(part_n5 + OBJ_X) = I32(obj + OBJ_CHECK_LEFT) + 0x8F;
                                        I32(part_n5 + OBJ_Y) = I32(obj + OBJ_CHECK_BOTTOM) + 6;
                                        U8(part_n5 + OBJ_FACING) = 0;
                                        object_set_frame(part_n5, EFFECT_FRAMES + (I32(SIGHEAD_SET) + 47) * FRAME_SIZE);
                                        uint32_t part_n6 = U32(at);
                                        U8(part_n6 + OBJ_FLAGS) |= 9;
                                        U8(I32(at) + OBJ_FACING) = 0;
                                        U16(I32(at) + 0xD) = 16;
                                        I32(I32(at) + OBJ_X) = I32(obj + OBJ_CHECK_LEFT) + I32(SIGMA_HAND_X + U16(I32(at) + 0xD) * 8) + 44;
                                        I32(I32(at) + OBJ_Y) = I32(obj + OBJ_CHECK_TOP) + I32(SIGMA_HAND_Y + U16(I32(at) + 0xD) * 8) + 96;
                                        object_set_frame(I32(at), EFFECT_FRAMES + I32(SIGHEAD_SET) * FRAME_SIZE);
                                        uint32_t part_n7 = U32(at + 0x4);
                                        U8(part_n7 + OBJ_FLAGS) |= 9;
                                        U8(I32(at + 0x4) + OBJ_FACING) = 0;
                                        U16(I32(at + 0x4) + 0xD) = 16;
                                        I32(I32(at + 0x4) + OBJ_X) = I32(obj + OBJ_CHECK_RIGHT) + I32(SIGMA_HAND_X + U16(I32(at + 0x4) + 0xD) * 8) - 45;
                                        I32(I32(at + 0x4) + OBJ_Y) = I32(obj + OBJ_CHECK_TOP) + I32(SIGMA_HAND_Y + U16(I32(at + 0x4) + 0xD) * 8) + 96;
                                        spawn_x = I32(at + 0x4);
                                        n23 = EFFECT_FRAMES + I32(SIGHEAD_SET) * FRAME_SIZE;
                                        goto L54;
                                    }
                                    case 0x70: case 0x71: case 0x72: case 0x73: case 0x74: case 0x75: case 0x76:
                                    case 0x77: case 0x78: case 0x79: case 0x7A: case 0x7B: case 0x7C: case 0x7D:
                                    case 0x7E: case 0x7F: case 0x80: case 0x81: case 0x82: case 0x83: case 0x84:
                                    case 0x85: case 0x86: case 0x87: case 0x88: case 0x89: case 0x8A: case 0x8B:
                                    case 0x8C: case 0x8D: case 0x8E: case 0x8F:
                                        steps5 = I16(obj + OBJ_STEPS) - 0x70;
                                        break;
                                    default:
                                        if (I16(obj + OBJ_STEPS) <= 0x8F)
                                            goto L55;
                                        I32(LIGHT_NEXT) = 15;
                                        U8(obj + OBJ_FLAGS) &= ~0x10;
                                        U16(obj + OBJ_STATE) = 0;
                                        U8(obj + OBJ_STATE + 1) |= 0x80;
                                        U16(obj + OBJ_HITS) = 33;
                                        U16(obj + OBJ_STEPS) = 0;
                                        I32(obj + OBJ_ANIM_STEP) = 0;
                                        e_music_set_volume(0, 0x3E8);
                                        U8(SIGMA_PROGRESS) |= 0x40;
                                        goto L55;
                                    }
                                }
                                I32(LIGHT_NEXT) = (steps5 >> 1) + 32;
                                goto L55;
                            }
                            U16(obj + OBJ_STEPS)++;
                            if (I16(obj + OBJ_STEPS) < 4)
                                goto L48;
                            if (I16(obj + OBJ_STEPS) >= 6) {
                                if (I16(obj + OBJ_STEPS) < 10)
                                    goto L48;
                                if (I16(obj + OBJ_STEPS) >= 12) {
                                    if (I16(obj + OBJ_STEPS) < 16)
                                        goto L48;
                                    if (I16(obj + OBJ_STEPS) >= 18) {
                                        if (I16(obj + OBJ_STEPS) < 22)
                                            goto L48;
                                        int32_t n24 = EFFECT_FRAMES + (I32(SIGMA_SET) + 7) * FRAME_SIZE;
                                        if (I16(obj + OBJ_STEPS) >= 24) {
                                            if (I16(obj + OBJ_STEPS) < 28) {
                                                sigma_set5 = I32(SIGMA_SET) + 8;
                                                goto L53;
                                            }
                                            if (I16(obj + OBJ_STEPS) >= 30) {
                                                U8(obj + OBJ_STATE + 1) &= ~0x82;
                                                goto L56;
                                            }
                                            object_set_frame(obj, n24);
                                            if (U16(obj + OBJ_STEPS) != 29)
                                                goto L47;
                                            I32(SPAWNER + OBJ_X) = I32(obj + OBJ_BOXES + 0x10);
                                            I32(SPAWNER + OBJ_Y) = I32(obj + OBJ_BOXES + 0x14);
                                            I32(SPAWNER + OBJ_AIM_X) = I32(obj + OBJ_AIM_X);
                                            aim_y = I32(obj + OBJ_AIM_Y) - 40;
                                        } else {
                                            object_set_frame(obj, n24);
                                            if (U16(obj + OBJ_STEPS) != 23)
                                                goto L47;
                                            I32(SPAWNER + OBJ_X) = I32(obj + OBJ_BOXES + 0x10);
                                            I32(SPAWNER + OBJ_Y) = I32(obj + OBJ_BOXES + 0x14);
                                            I32(SPAWNER + OBJ_AIM_X) = I32(obj + OBJ_AIM_X);
                                            aim_y = I32(obj + OBJ_AIM_Y) - 20;
                                        }
                                        I32(SPAWNER + OBJ_AIM_Y) = aim_y;
                                        goto L57;
                                    }
                                    object_set_frame(obj, EFFECT_FRAMES + (I32(SIGMA_SET) + 7) * FRAME_SIZE);
                                    if (U16(obj + OBJ_STEPS) != 17)
                                        goto L47;
                                    I32(SPAWNER + OBJ_X) = I32(obj + OBJ_BOXES + 0x10);
                                    I32(SPAWNER + OBJ_Y) = I32(obj + OBJ_BOXES + 0x14);
                                    I32(SPAWNER + OBJ_AIM_X) = I32(obj + OBJ_AIM_X);
                                    aim_y2 = I32(obj + OBJ_AIM_Y);
                                } else {
                                    object_set_frame(obj, EFFECT_FRAMES + (I32(SIGMA_SET) + 7) * FRAME_SIZE);
                                    if (U16(obj + OBJ_STEPS) != 11)
                                        goto L47;
                                    I32(SPAWNER + OBJ_X) = I32(obj + OBJ_BOXES + 0x10);
                                    I32(SPAWNER + OBJ_Y) = I32(obj + OBJ_BOXES + 0x14);
                                    I32(SPAWNER + OBJ_AIM_X) = I32(obj + OBJ_AIM_X);
                                    aim_y2 = I32(obj + OBJ_AIM_Y) + 32;
                                }
                            } else {
                                object_set_frame(obj, EFFECT_FRAMES + (I32(SIGMA_SET) + 7) * FRAME_SIZE);
                                if (U16(obj + OBJ_STEPS) != 5)
                                    goto L47;
                                I32(SPAWNER + OBJ_X) = I32(obj + OBJ_BOXES + 0x10);
                                I32(SPAWNER + OBJ_Y) = I32(obj + OBJ_BOXES + 0x14);
                                I32(SPAWNER + OBJ_AIM_X) = I32(obj + OBJ_AIM_X);
                                aim_y2 = I32(obj + OBJ_AIM_Y) + 64;
                            }
                            I32(SPAWNER + OBJ_AIM_Y) = aim_y2;
L57:;
                            object_spawn(SPAWNER, 0x6A);
                            goto L58;
                        }
                        if (I16(obj + OBJ_STEPS) > 0) {
                            int32_t steps6 = U16(obj + OBJ_STEPS);
                            U16(obj + OBJ_STEPS)++;
                            if ((int16_t)steps6 < 4)
                                goto L52;
                            U8(obj + OBJ_STATE + 1) &= ~0x81;
                            U8(obj + OBJ_STATE + 1) |= 0x80;
                            U16(obj + OBJ_STEPS) = 0;
                            if (U8(obj + OBJ_FACING) & 0x80)
                                U8(obj + OBJ_FACING) = 0;
                            else
                                U8(obj + OBJ_FACING) = 0x80;
                            object_set_frame(obj, EFFECT_FRAMES + (I32(SIGMA_SET) + 12) * FRAME_SIZE);
                            n21 = 0x8004;
                            goto L50;
                        }
                        if (U8(obj + OBJ_FACING) & 0x80)
                            n25 = -8;
                        else
                            n25 = 8;
                        I32(PUSH_X) = n25;
                        I32(PUSH_Y) = 2;
                        U16(LAND_HIT) = ASM(0x035F87 /* layer_render */, obj, 1, 0);
                        I32(obj + OBJ_X) += I32(PUSH_X);
                        I32(obj + OBJ_Y) += I32(PUSH_Y);
                        object_set_frame(obj, EFFECT_FRAMES + (I32(SIGMA_SET) + 12) * FRAME_SIZE);
                        if (U8(LAND_HIT) & 4) {
                            U8(obj + OBJ_STATE + 1) &= ~0x81;
                            goto L56;
                        }
                    }
                    if (!(U8(LAND_HIT) & 0x18))
                        goto L47;
                    goto L55;
L52:;
                    sigma_set4 = I32(SIGMA_SET) + 14;
                    goto L51;
L53:;
                    n26 = EFFECT_FRAMES + sigma_set5 * FRAME_SIZE;
                    goto L59;
                }
                if (U8(obj + OBJ_FACING) & 0x80)
                    n27 = -8;
                else
                    n27 = 8;
                I32(PUSH_X) = n27;
                I32(obj + OBJ_SPEED_X) = 0;
                U16(LAND_HIT) = ASM(0x035F87 /* layer_render */, obj, 1, 1);
                I32(obj + OBJ_X) += I32(PUSH_X);
                I32(obj + OBJ_Y) += I32(PUSH_Y);
                object_set_frame(obj, EFFECT_FRAMES + (I32(SIGMA_SET) + 12) * FRAME_SIZE);
                if (!(U8(LAND_HIT) & 0x18)) {
                    int32_t n28 = I32(obj + OBJ_X) - I32(PLAYER + OBJ_X);
                    if (n28 < 0)
                        n28 = -n28;
                    if (n28 >= 40)
                        goto L47;
                    U16(obj + OBJ_STATE) &= ~0x8010;
                    goto L56;
                }
                U16(obj + OBJ_STATE) &= ~0x8010;
                U8(obj + OBJ_STATE + 1) |= 0x80;
                U16(obj + OBJ_STEPS) = 0;
                n21 = 0x8000;
L50:;
L49:;
                anim_goto(SIGMA_SCRIPT2, obj, n21);
                goto L47;
L48:;
                sigma_set4 = I32(SIGMA_SET) + 8;
L51:;
                n26 = EFFECT_FRAMES + sigma_set4 * FRAME_SIZE;
L59:;
                object_set_frame(obj, n26);
L58:;
                goto L47;
            }
            U8(obj + OBJ_FLAGS) |= 8;
            if (I16(obj + OBJ_STEPS) < 32) {
                I32(obj + OBJ_Y) = I32(obj + OBJ_AIM_Y) + I32(SIGMA_ARRIVAL_Y + (I16(obj + OBJ_STEPS) >> 1) * 4);
                U8(obj + OBJ_FACING) = 0x80;
                spawn_x = obj;
                n23 = EFFECT_FRAMES + I32(SIGMA_SET) * FRAME_SIZE;
                goto L54;
            }
            U8(obj + OBJ_STATE) &= ~4;
L56:;
            U8(obj + OBJ_STATE + 1) |= 0x80;
            U16(obj + OBJ_STEPS) = 0;
            goto L47;
L54:;
            object_set_frame(spawn_x, n23);
L55:;
            U16(obj + OBJ_STEPS)++;
        }
L47:;
        if (I16(obj + OBJ_HITS) <= 32)
            meter_draw(0x12C, 56, I16(obj + OBJ_HITS), 32, BOSS_BAR_FRAME);
        int32_t n29 = 3;
        int32_t n30 = 14;
        goto L60;
L25:;
        U16(obj + OBJ_STATE) &= ~0x8010;
        U8(obj + OBJ_STATE) |= 0x10;
        goto L61;
L23:;
        U16(obj + OBJ_STATE) &= ~0x8008;
        U8(obj + OBJ_STATE) |= 8;
L61:;
        U16(obj + OBJ_STEPS) = 0;
        U16(obj + OBJ_TIMER) = (uint8_t)(ASM0(0x072981 /* rand */) & 1);
        goto L24;
L22:;
        U16(obj + OBJ_STATE) &= ~0x8004;
        U8(obj + OBJ_STATE) |= 4;
        goto L62;
L21:;
        int32_t random17 = ASM0(0x072981 /* rand */) & 0xFF;
        if (random17 >= 1) {
            if (random17 >= 2)
                goto L24;
            n31 = 0x8002;
        } else
            n31 = 0x8001;
        anim_goto(SIGMA_SCRIPT3, obj, n31);
        goto L24;
L20:;
        I32(PLAYER) = 3;
        int32_t n32 = 6;
        int32_t n33 = 0;
        goto L63;
L19:;
        U16(obj + OBJ_STATE) &= ~0x8001;
        U8(obj + OBJ_STATE) |= 1;
L62:;
        U16(obj + OBJ_STEPS) = 0;
        goto L24;
L18:;
        U16(obj + OBJ_STATE) &= ~0x8002;
        U8(obj + OBJ_STATE) |= 2;
        U16(obj + OBJ_STEPS) = 0;
        n32 = 5;
        n33 = 1;
L63:;
        e_music_play(n32, n33);
        goto L24;
L17:;
        U16(obj + OBJ_WEAPON) = 19;
        U16(obj + OBJ_DAMAGE) = 10;
        U16(obj + OBJ_STEPS) = 0;
        U16(I32(at) + OBJ_STATE) = 0;
        U16(I32(at) + OBJ_DAMAGE) = 8;
        U16(I32(at + 0x4) + OBJ_STATE) = 0;
        U16(I32(at + 0x4) + OBJ_DAMAGE) = 8;
L24:;
        I32(PROBE_DY) = -16;
        I32(PROBE_H) = 16;
        I32(PROBE_DX) = -16;
        I32(PROBE_W) = 16;
        I32(PUSH_X) = 0;
        I32(PUSH_Y) = 0;
        if (U8(obj + OBJ_STATE) & 2) {
            if (I32(I32(at + 0x10) + OBJ_Y) > I32(obj + OBJ_Y)) {
                uint32_t part_n8 = U32(at + 0x10);
                I32(part_n8 + OBJ_Y)--;
                object_set_frame(I32(at + 0x10), EFFECT_FRAMES + (I32(SIGHEAD_SET) + 47) * FRAME_SIZE);
                goto L64;
            }
            U16(obj + OBJ_STEPS)++;
            if (I16(obj + OBJ_STEPS) >= 16) {
                if (U16(obj + OBJ_STEPS) != 17) {
                    int32_t palette_type3 = I32(PALETTE_TYPE) << 2;
                    if (U16(obj + OBJ_STEPS) != 33) {
                        if (U16(obj + OBJ_STEPS) != 49) {
                            if (U16(obj + OBJ_STEPS) != 65) {
                                if (I16(obj + OBJ_STEPS) <= 79)
                                    goto L65;
                                U16(obj + OBJ_STATE) &= ~0x8002;
                                goto L66;
                            }
                            palette_set_band(U16(TYPE_BANDS + palette_type3) + 9, U16(TYPE_BANDS + 2 + palette_type3));
                            palette_set_band(60, 4);
                            palette_set_band(61, 5);
                            palette_set_band(62, 6);
                            n34 = 63;
                        } else {
                            palette_set_band(U16(TYPE_BANDS + palette_type3) + 8, U16(TYPE_BANDS + 2 + palette_type3));
                            palette_set_band(56, 4);
                            palette_set_band(57, 5);
                            palette_set_band(58, 6);
                            n34 = 59;
                        }
                    } else {
                        palette_set_band(U16(TYPE_BANDS + palette_type3) + 7, U16(TYPE_BANDS + 2 + palette_type3));
                        palette_set_band(52, 4);
                        palette_set_band(53, 5);
                        palette_set_band(54, 6);
                        n34 = 55;
                    }
                } else {
                    palette_set_band(U16(TYPE_BANDS + I32(PALETTE_TYPE) * 4) + 6, U16(TYPE_BANDS + 2 + I32(PALETTE_TYPE) * 4));
                    palette_set_band(44, 4);
                    palette_set_band(45, 5);
                    palette_set_band(46, 6);
                    n34 = 47;
                }
                palette_set_band(n34, 7);
                goto L65;
            }
            object_set_frame(obj, EFFECT_FRAMES + ((I16(obj + OBJ_STEPS) >> 2) + I32(SIGHEAD_SET) + 43) * FRAME_SIZE);
            if (U16(obj + OBJ_STEPS) != 12)
                goto L65;
            n35 = 0x6C;
        } else {
            if (!(U8(obj + OBJ_STATE) & 1)) {
                if (U8(obj + OBJ_STATE) & 4) {
                    if (U8(obj + OBJ_STEPS) & 2)
                        sighead_set = I32(SIGHEAD_SET) + 46;
                    else
                        sighead_set = I32(SIGHEAD_SET) + 43;
                    object_set_frame(obj, EFFECT_FRAMES + sighead_set * FRAME_SIZE);
                    U16(obj + OBJ_STEPS)++;
                    if (I16(obj + OBJ_STEPS) <= 31)
                        goto L65;
                    U16(obj + OBJ_STATE) &= ~0x8004;
                    goto L66;
                }
                if (!(U8(obj + OBJ_STATE) & 8)) {
                    if (!(U8(obj + OBJ_STATE) & 0x10))
                        goto L65;
                    if (I16(obj + OBJ_STEPS) >= 65) {
                        U16(obj + OBJ_STATE) &= ~0x8010;
                        goto L66;
                    }
                    if (!(U8(obj + OBJ_STEPS) & 7)) {
                        I32(SPAWNER + OBJ_X) = I32(obj + OBJ_BOXES + 0x10);
                        I32(SPAWNER + OBJ_Y) = I32(obj + OBJ_BOXES + 0x14);
                        I32(SPAWNER + OBJ_AIM_X) = ((I16(obj + OBJ_STEPS) >> 1) << 3) - 0x80;
                        if (U16(obj + OBJ_TIMER))
                            I32(SPAWNER + OBJ_AIM_X) = -I32(SPAWNER + OBJ_AIM_X);
                        I32(SPAWNER + OBJ_AIM_Y) = I32(obj + OBJ_CHECK_BOTTOM);
                        object_spawn(SPAWNER, 0x6E);
                    }
                    U16(obj + OBJ_STEPS)++;
                    goto L65;
                }
                U16(obj + OBJ_STEPS)++;
                if (I16(obj + OBJ_STEPS) >= 0x72) {
                    U16(obj + OBJ_STATE) &= ~0x8008;
                    goto L66;
                }
                if (!(U8(obj + OBJ_STEPS) & 1))
                    goto L65;
                I32(SPAWNER + OBJ_X) = I32(obj + OBJ_BOXES + 0x10);
                I32(SPAWNER + OBJ_Y) = I32(obj + OBJ_BOXES + 0x14);
                int32_t steps7 = I16(obj + OBJ_STEPS) >> 1;
                I32(SPAWNER + OBJ_AIM_X) = steps7 + (steps7 - 28) * 2 - 28;
                if (U16(obj + OBJ_TIMER))
                    I32(SPAWNER + OBJ_AIM_X) = -I32(SPAWNER + OBJ_AIM_X);
                I32(SPAWNER + OBJ_AIM_Y) = I32(obj + OBJ_CHECK_BOTTOM);
                object_spawn(SPAWNER, 0x6D);
                goto L64;
            }
            U16(obj + OBJ_STEPS)++;
            if (I16(obj + OBJ_STEPS) >= 2 && I16(obj + OBJ_STEPS) >= 64) {
                U16(obj + OBJ_STATE) &= ~0x8001;
                U8(obj + OBJ_STATE + 1) |= 0x80;
                U16(obj + OBJ_STEPS) = 0;
            }
            if (I16(obj + OBJ_HITS) > 32 && I16(obj + OBJ_STEPS) > 31) {
                U16(obj + OBJ_HITS) = 1;
                n35 = 30;
            } else {
                if (I16(obj + OBJ_HITS) >= 32)
                    goto L65;
                U16(obj + OBJ_HITS)++;
                n35 = 30;
            }
        }
        e_sound_play(n35);
        goto L65;
L64:;
        goto L65;
L66:;
        U8(obj + OBJ_STATE + 1) |= 0x80;
        U16(obj + OBJ_STEPS) = 0;
L65:;
        I32(at + 0xC) = 0;
        int32_t n36 = 0;
        for (;;) {
            object_save_box(I32(at + n36));
            int32_t n37 = I32(at + n36);
            if (U8(n37 + 0x1A) & 1) {
                if (I32(n37 + 0xF) >= 12) {
                    I32(n37 + 0x25) += I32(n37 + 0xA2);
                    uint32_t part_n9 = U32(at + n36);
                    I32(part_n9 + OBJ_Y) += I32(part_n9 + OBJ_AIM_Y);
                    object_step(I32(at + n36));
                    object_set_frame(I32(at + n36), EFFECT_FRAMES + (I32(SIGHEAD_SET) + 2) * FRAME_SIZE);
                    uint32_t part_n10 = U32(at + n36);
                    U16(part_n10 + OBJ_STEPS)--;
                    if (I16(part_n10 + OBJ_STEPS) <= 0) {
                        int32_t n38 = I32(at + n36);
                        U8(n38 + 0x1A) &= ~1;
                        int32_t n39 = I32(at + n36);
                        U8(n39 + 0x1A) |= 2;
                    }
                } else {
                    object_set_frame(n37, EFFECT_FRAMES + ((I32(n37 + 0xF) >> 2) + I32(SIGHEAD_SET)) * FRAME_SIZE);
                    int32_t n40 = I32(at + n36);
                    I32(n40 + 0xF)++;
                }
            } else {
                if (!(U8(n37 + 0x1A) & 2)) {
                    if (U8(n37 + 0x1A) & 4) {
                        U16(n37 + 0x7D)++;
                        if (I16(n37 + 0x7D) < 12) {
                            part_n11 = U32(at + n36);
                            n41 = EFFECT_FRAMES + ((I16(part_n11 + OBJ_STEPS) >> 2) + I32(SIGHEAD_SET)) * FRAME_SIZE;
                            goto L67;
                        }
                        int32_t n42 = I32(at + n36);
                        if (U16(n42 + 0x7D) == 12) {
                            I32(SPAWNER + OBJ_X) = I32(n42 + 0x51);
                            I32(SPAWNER + OBJ_Y) = I32(n42 + 0x55);
                            I32(SPAWNER + OBJ_AIM_Y) = I32(obj + OBJ_CHECK_TOP);
                            object_spawn(SPAWNER, 0x6B);
                            int32_t n43 = I32(at + n36);
                            I32(SPAWNER + OBJ_X) = I32(n43 + 0x49);
                            I32(SPAWNER + OBJ_Y) = I32(n43 + 0x4D);
                            I32(SPAWNER + OBJ_AIM_Y) = I32(obj + OBJ_CHECK_BOTTOM) + 1;
                            object_spawn(SPAWNER, 0x6C);
                            goto L68;
                        }
                        if (I16(n42 + 0x7D) <= 63)
                            goto L69;
                        U8(n42 + 0x1A) &= ~4;
                    } else {
                        if (I32(at + 0xC)) {
                            U16(n37 + 0xD) = (uint8_t)((U16(n37 + 0xD) + 1) & 0x3F);
                            n44 = I32(at + n36);
                            n45 = U16(n44 + 0xD);
                            check_right = I32(obj + OBJ_CHECK_RIGHT) - 45;
                        } else {
                            U16(n37 + 0xD) = (uint8_t)((U16(n37 + 0xD) - 1) & 0x3F);
                            n44 = I32(at + n36);
                            n45 = U16(n44 + 0xD);
                            check_right = I32(obj + OBJ_CHECK_LEFT) + 44;
                        }
                        I32(n44 + 0x25) = check_right + I32(SIGMA_HAND_X + n45 * 8);
                        int32_t n46 = I32(at + n36);
                        I32(n46 + 0x31) = I32(obj + OBJ_CHECK_TOP) + I32(SIGMA_HAND_Y + U16(n46 + 0xD) * 8) + 96;
                        object_set_frame(I32(at + n36), EFFECT_FRAMES + I32(SIGHEAD_SET) * FRAME_SIZE);
                        int32_t random18 = ASM0(0x072981 /* rand */) & 0xFF;
                        if (I32(PLAYER) != 3)
                            random18 = 0xFF;
                        if (random18 < 1) {
                            int32_t n47 = I32(at + n36);
                            U8(n47 + 0x1A) |= 1;
                            I32(I32(at + n36) + 0xF) = 0;
                            object_aim_at(I32(at + n36), I32(PLAYER + OBJ_X), I32(PLAYER + OBJ_Y), 10);
                            uint32_t part_n12 = U32(at + n36);
                            U16(part_n12 + OBJ_TIMER) = U16(part_n12 + OBJ_STEPS);
                            goto L69;
                        }
                        if (random18 >= 3)
                            goto L69;
                        int32_t n48 = I32(at + n36);
                        U8(n48 + 0x1A) |= 4;
                    }
                    U16(I32(at + n36) + OBJ_STEPS) = 0;
                    goto L69;
                }
                U16(n37 + 0x7D)--;
                if (I16(n37 + 0x7D) <= -32) {
                    int32_t n49 = I32(at + n36);
                    if (I16(n49 + 0x7B) <= 0) {
                        U8(n49 + 0x1A) &= ~2;
                        int32_t n50 = I32(at + n36);
                        U8(n50 + 0x1A) |= 4;
                        U16(I32(at + n36) + OBJ_STEPS) = 11;
                        goto L69;
                    }
                    I32(n49 + 0x25) -= I32(n49 + 0xA2);
                    uint32_t part_n13 = U32(at + n36);
                    I32(part_n13 + OBJ_Y) -= I32(part_n13 + OBJ_AIM_Y);
                    object_step_back(I32(at + n36));
                    object_set_frame(I32(at + n36), EFFECT_FRAMES + (I32(SIGHEAD_SET) + 2) * FRAME_SIZE);
                    uint32_t part_n14 = U32(at + n36);
                    U16(part_n14 + OBJ_TIMER)--;
                    goto L69;
                }
                part_n11 = U32(at + n36);
                n41 = EFFECT_FRAMES + (I32(SIGHEAD_SET) + 2) * FRAME_SIZE;
L67:;
                object_set_frame(part_n11, n41);
L68:;
            }
L69:;
            uint32_t part_n15 = U32(at + n36);
            I32(part_n15 + OBJ_SPEED_X) = I32(part_n15 + OBJ_LEFT) - I32(part_n15 + OBJ_LAST_LEFT);
            uint32_t part_n16 = U32(at + n36);
            I32(part_n16 + OBJ_SPEED_Y) = I32(part_n16 + OBJ_TOP) - I32(part_n16 + OBJ_LAST_TOP);
            uint32_t part_n17 = U32(at + n36);
            I32(part_n17 + OBJ_LAST_SPEED_X) = I32(part_n17 + OBJ_SPEED_X);
            uint32_t part_n18 = U32(at + n36);
            if (I32(PLAYER + OBJ_BOTTOM) > I32(part_n18 + OBJ_LAST_TOP))
                object_hurt_player(part_n18);
            I32(at + 0xC)++;
            if (I32(at + 0xC) >= 2)
                break;
            n36 += 4;
        }
        if (I16(obj + OBJ_HITS) <= 32)
            meter_draw(0x12C, 56, I16(obj + OBJ_HITS), 32, BOSS_BAR_FRAME);
        n29 = 9;
        n30 = 11;
L60:;
        sigma_flash(obj, n29, n30);
        object_hurt_player(obj);
    } else if (I32(obj + OBJ_CHECK_BOTTOM) + 1 >= I32(PLAYER + OBJ_BOTTOM)) {
        int32_t type = I32(obj + OBJ_TYPE);
        I32(PALETTE_TYPE) = type;
        palette_set_band(U16(TYPE_BANDS + type * 4), U16(TYPE_BANDS + 2 + type * 4));
        int32_t palette_type4 = I32(PALETTE_TYPE);
        palette_set_band(U16(TYPE_BANDS + palette_type4 * 4) + 1, U16(TYPE_BANDS + 2 + palette_type4 * 4) + 1);
        int32_t palette_type5 = I32(PALETTE_TYPE);
        palette_set_band(U16(TYPE_BANDS + palette_type5 * 4) + 3, U16(TYPE_BANDS + 2 + palette_type5 * 4) + 3);
        int32_t palette_type6 = I32(PALETTE_TYPE);
        palette_set_band(U16(TYPE_BANDS + palette_type6 * 4) + 4, U16(TYPE_BANDS + 2 + palette_type6 * 4) + 4);
        object_reset(obj, obj, 0x7C, EFFECT_FRAMES + (I32(DOG_SET) + 3) * FRAME_SIZE, 33);
        U8(obj + OBJ_FLAGS) |= 0x82;
        U16(obj + OBJ_STATE) = 0;
        U8(obj + OBJ_STATE + 1) |= 0x80;
        U16(obj + OBJ_WEAPON) = 10;
        U16(obj + OBJ_DAMAGE) = 6;
        U8(part1 + OBJ_FLAGS2) |= 0x80;
        U32(part1 + OBJ_FRAME) = EFFECT_FRAMES + (I32(SIGMA_SET) + 3) * FRAME_SIZE;
        int32_t type2 = I32(obj + OBJ_TYPE);
        I32(I32(at)) = type2;
        I32(I32(at + 0x4)) = type2;
        I32(PLAYER) = 13;
        I32(PLAYER + OBJ_ANIM_STEP) = 0;
        U16(CAMERA_FREE) = 0;
        U16(CAMERA_FREE_Y) = 0;
        U16(CAMERA_SLIDING_Y) = 1;
        I32(CAMERA_TARGET_Y) = I32(obj + OBJ_CHECK_TOP);
        e_music_set_volume(0, 0x3E8);
        U16(SIGMA_SABER_Y) = 0;
    }
    FREE(FRAME);
}
#undef FRAME
