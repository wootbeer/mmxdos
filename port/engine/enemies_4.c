/* Made by tools/port_asm.py from the machine code of MMXRUN.EXE (04508B-04FF46): not to be edited. */
#include "enemies.h"

/* a guard with a shield and a ball on a chain */
#define FRAME 0x1C
void enemy_26_hoganmer(uint32_t obj)
{
    uint32_t part1 = obj + OBJ_SIZE;
    uint32_t part7 = obj + 7 * OBJ_SIZE;
    uint32_t at = LOCALS(FRAME);
    memset(M + at, 0, FRAME);
    int32_t hoganmer_set = 0, n4 = 0, check_left = 0, hoganmer_set2 = 0, step_x = 0, step_y = 0;
    int32_t step_x2 = 0, step_y2 = 0, hoganmer_set3 = 0;

    int32_t n = part1;
    int32_t n2 = 0;
    for (;;) {
        I32(at + n2) = n;
        if (n2 + 4 == 24)
            break;
        n += OBJ_SIZE;
        n2 += 4;
    }
    if ((uint16_t)object_despawn_off(obj, obj) != 0)
        U8(obj + OBJ_FLAGS) |= 0x40;
    else if (U8(obj + OBJ_FLAGS) & 0x80) {
        if (I16(obj + OBJ_HITS) <= 0) {
            object_spawn(obj, 0);
            drop_random_item(obj);
            if (!(U8(part7 + OBJ_FLAGS) & 8)) {
                int32_t random = ASM0(0x072981 /* rand */) & 7;
                I32(part7 + OBJ_X) = random + I32(obj + OBJ_X) - 4;
                int32_t random2 = ASM0(0x072981 /* rand */) & 7;
                I32(part7 + OBJ_Y) = random2 + I32(obj + OBJ_Y) - 4;
            }
            U32(part7 + OBJ_FRAME) = EFFECT_FRAMES + (I32(HOGANMER_SET) + 8) * FRAME_SIZE;
            I32(part7 + OBJ_AIM_X) = (ASM0(0x072981 /* rand */) & 7) - 4;
            I32(part7 + OBJ_AIM_Y) = (ASM0(0x072981 /* rand */) & 3) - 5;
            object_spawn(part7, 40);
            for (int32_t n3 = 0; n3 != 24; n3 += 4) {
                if (!(U8(I32(at + n3) + OBJ_FLAGS) & 8)) {
                    int32_t random3 = ASM0(0x072981 /* rand */) & 7;
                    I32(I32(at + n3) + OBJ_X) = I32(obj + OBJ_X) + random3 - 4;
                    int32_t random4 = ASM0(0x072981 /* rand */) & 7;
                    I32(I32(at + n3) + OBJ_Y) = I32(obj + OBJ_Y) + random4 - 4;
                }
                U32(I32(at + n3) + OBJ_FRAME) = EFFECT_FRAMES + (I32(HOGANMER_SET) + 7) * FRAME_SIZE;
                int32_t random5 = ASM0(0x072981 /* rand */) & 7;
                I32(I32(at + n3) + OBJ_AIM_X) = random5 - 4;
                int32_t random6 = ASM0(0x072981 /* rand */) & 3;
                I32(I32(at + n3) + OBJ_AIM_Y) = random6 - 5;
                object_spawn(I32(at + n3), 40);
            }
            int32_t i = 0;
            uint32_t part_ = obj;
            while (i < I32(TYPE_SLOTS + I32(obj + OBJ_TYPE) * 4)) {
                U16(part_ + OBJ_FLAGS) = 0;
                U16(part_ + OBJ_STATE) = 0;
                i++;
                part_ += OBJ_SIZE;
            }
        } else {
            if (U8(obj + OBJ_STATE) & 1) {
                U16(obj + OBJ_STEPS)++;
                if (I16(obj + OBJ_STEPS) >= 2) {
                    if (I16(obj + OBJ_STEPS) >= 8) {
                        U8(obj + OBJ_STATE) &= ~1;
                        goto L1;
                    }
                    object_set_frame(obj, EFFECT_FRAMES + (((I16(obj + OBJ_STEPS) - 2) >> 1) + I32(HOGANMER_SET) + 4) * FRAME_SIZE);
                    I32(part7 + OBJ_X) = I32(obj + OBJ_BOXES + 0x10);
                    I32(part7 + OBJ_Y) = I32(obj + OBJ_BOXES + 0x14);
                    hoganmer_set = I32(HOGANMER_SET) + 8;
                } else {
                    object_set_frame(obj, EFFECT_FRAMES + (I32(HOGANMER_SET) + 1) * FRAME_SIZE);
                    hoganmer_set = I32(HOGANMER_SET) + 3;
                }
                n4 = EFFECT_FRAMES + hoganmer_set * FRAME_SIZE;
            } else if (U8(obj + OBJ_STATE) & 2) {
                int32_t steps = U16(obj + OBJ_STEPS);
                U16(obj + OBJ_STEPS) = steps - 1;
                if ((uint16_t)steps == 0) {
                    U8(obj + OBJ_STATE) &= ~2;
                    goto L1;
                }
                I32(part7 + OBJ_X) += I32(part7 + OBJ_AIM_X);
                I32(part7 + OBJ_Y) += I32(part7 + OBJ_AIM_Y);
                object_step(part7);
                object_set_frame(part7, EFFECT_FRAMES + (I32(HOGANMER_SET) + 8) * FRAME_SIZE);
                int32_t n5 = 0;
                for (;;) {
                    uint32_t part_n2 = U32(at + n5);
                    I32(part_n2 + OBJ_X) += I32(part_n2 + OBJ_AIM_X);
                    uint32_t part_n3 = U32(at + n5);
                    I32(part_n3 + OBJ_Y) += I32(part_n3 + OBJ_AIM_Y);
                    object_step(I32(at + n5));
                    object_set_frame(I32(at + n5), EFFECT_FRAMES + (I32(HOGANMER_SET) + 7) * FRAME_SIZE);
                    if (n5 + 4 == 24)
                        goto L1;
                    n5 += 4;
                }
            } else if (U8(obj + OBJ_STATE) & 4) {
                int32_t steps2 = U16(obj + OBJ_STEPS);
                U16(obj + OBJ_STEPS) = steps2 - 1;
                if ((uint16_t)steps2 == 0) {
                    for (int32_t n6 = 0; n6 != 24; n6 += 4) {
                        uint32_t part_n4 = U32(at + n6);
                        U8(part_n4 + OBJ_FLAGS) &= ~8;
                    }
                    U8(obj + OBJ_STATE) &= ~4;
                    goto L1;
                }
                I32(part7 + OBJ_X) -= I32(part7 + OBJ_AIM_X);
                I32(part7 + OBJ_Y) -= I32(part7 + OBJ_AIM_Y);
                object_step_back(part7);
                object_set_frame(part7, EFFECT_FRAMES + (I32(HOGANMER_SET) + 8) * FRAME_SIZE);
                int32_t n7 = 0;
                for (;;) {
                    uint32_t part_n5 = U32(at + n7);
                    I32(part_n5 + OBJ_X) -= I32(part_n5 + OBJ_AIM_X);
                    uint32_t part_n6 = U32(at + n7);
                    I32(part_n6 + OBJ_Y) -= I32(part_n6 + OBJ_AIM_Y);
                    object_step_back(I32(at + n7));
                    object_set_frame(I32(at + n7), EFFECT_FRAMES + (I32(HOGANMER_SET) + 7) * FRAME_SIZE);
                    if (n7 + 4 == 24)
                        goto L1;
                    n7 += 4;
                }
            } else {
                if (!(U8(obj + OBJ_STATE) & 8)) {
                    e_anim_run(HOGANMER_SCRIPT, obj);
                    int32_t anim_cmd = U16(ANIM_CMD) - 1;
                    if ((uint16_t)anim_cmd > 4)
                        goto L1;
                    switch ((uint16_t)anim_cmd) {
                    case 0: {
                        if (I16(obj + OBJ_STEPS) < 4)
                            object_face_player(obj);
                        object_set_frame(obj, EFFECT_FRAMES + I32(HOGANMER_SET) * FRAME_SIZE);
                        I32(part7 + OBJ_X) = I32(obj + OBJ_X);
                        I32(part7 + OBJ_Y) = I32(obj + OBJ_Y);
                        U8(part7 + OBJ_FACING) = U8(obj + OBJ_FACING);
                        object_set_frame(part7, EFFECT_FRAMES + (I32(HOGANMER_SET) + 2) * FRAME_SIZE);
                        if (I16(obj + OBJ_STEPS) > 0)
                            U16(obj + OBJ_STEPS)--;
                        int32_t player_x = I32(PLAYER + OBJ_X);
                        if (player_x < I32(obj + OBJ_CHECK_LEFT) || player_x > I32(obj + OBJ_CHECK_RIGHT))
                            goto L1;
                        int32_t player_y = I32(PLAYER + OBJ_Y);
                        if (player_y < I32(obj + OBJ_CHECK_TOP) || player_y > I32(obj + OBJ_CHECK_BOTTOM) || U16(obj + OBJ_STEPS))
                            goto L1;
                        I32(part7 + OBJ_X) = I32(obj + OBJ_BOXES + 0x10);
                        I32(part7 + OBJ_Y) = I32(obj + OBJ_BOXES + 0x14);
                        if (U8(obj + OBJ_FACING) & 0x80)
                            check_left = I32(obj + OBJ_CHECK_LEFT);
                        else
                            check_left = I32(obj + OBJ_CHECK_RIGHT);
                        object_aim_at(part7, check_left, I32(PLAYER + OBJ_Y), 1);
                        I32(part7 + OBJ_X) = I32(obj + OBJ_X);
                        I32(part7 + OBJ_Y) = I32(obj + OBJ_Y);
                        I32(obj + OBJ_ANIM_STEP)++;
                        goto L1;
                    }
                    case 1:
                        U8(obj + OBJ_STATE) |= 1;
                        U16(obj + OBJ_STEPS) = 0;
                        object_set_frame(obj, EFFECT_FRAMES + (I32(HOGANMER_SET) + 1) * FRAME_SIZE);
                        hoganmer_set2 = I32(HOGANMER_SET) + 3;
                        goto L2;
                    case 2: {
                        I32(part7 + OBJ_X) = I32(obj + OBJ_BOXES + 0x10);
                        I32(part7 + OBJ_Y) = I32(obj + OBJ_BOXES + 0x14);
                        I32(at + 0x18) = 0;
                        int32_t n8 = 0;
                        for (;;) {
                            I32(I32(at + n8) + OBJ_X) = I32(obj + OBJ_BOXES + 0x10);
                            I32(I32(at + n8) + OBJ_Y) = I32(obj + OBJ_BOXES + 0x14);
                            U8(I32(at + n8) + OBJ_FACING) = U8(obj + OBJ_FACING);
                            int32_t aim_x = I32(part7 + OBJ_AIM_X) << 8;
                            if (I8(part7 + OBJ_DIR_X) >= 0)
                                step_x = U8(part7 + OBJ_STEP_X);
                            else
                                step_x = -U8(part7 + OBJ_STEP_X);
                            int32_t n9 = aim_x + step_x;
                            int32_t n10 = I32(at + 0x18);
                            int32_t n11 = n9 * (n10 + 1);
                            if (I8(part7 + OBJ_DIR_X) < 0)
                                n11 = -n11;
                            U8(I32(at + n8) + OBJ_STEP_X) = n11;
                            I32(I32(at + n8) + OBJ_AIM_X) = n9 * (n10 + 1) / 0x100;
                            U8(I32(at + n8) + OBJ_FRAC_X) = 0;
                            U8(I32(at + n8) + OBJ_DIR_X) = U8(part7 + OBJ_DIR_X);
                            int32_t aim_y = I32(part7 + OBJ_AIM_Y) << 8;
                            if (I8(part7 + OBJ_DIR_Y) >= 0)
                                step_y = U8(part7 + OBJ_STEP_Y);
                            else
                                step_y = -U8(part7 + OBJ_STEP_Y);
                            int32_t n12 = aim_y + step_y;
                            int32_t n13 = I32(at + 0x18);
                            int32_t n14 = n12 * (n13 + 1);
                            if (I8(part7 + OBJ_DIR_Y) < 0)
                                n14 = -n14;
                            U8(I32(at + n8) + OBJ_STEP_Y) = n14;
                            I32(I32(at + n8) + OBJ_AIM_Y) = n12 * (n13 + 1) / 0x100;
                            U8(I32(at + n8) + OBJ_FRAC_Y) = 0;
                            U8(I32(at + n8) + OBJ_DIR_Y) = U8(part7 + OBJ_DIR_Y);
                            uint32_t part_n7 = U32(at + n8);
                            U8(part_n7 + OBJ_FLAGS) |= 8;
                            object_set_frame(I32(at + n8), EFFECT_FRAMES + (I32(HOGANMER_SET) + 7) * FRAME_SIZE);
                            I32(at + 0x18)++;
                            if (I32(at + 0x18) >= 6)
                                break;
                            n8 += 4;
                        }
                        int32_t aim_x2 = I32(part7 + OBJ_AIM_X) << 8;
                        if (I8(part7 + OBJ_DIR_X) >= 0)
                            step_x2 = U8(part7 + OBJ_STEP_X);
                        else
                            step_x2 = -U8(part7 + OBJ_STEP_X);
                        int32_t n15 = aim_x2 + step_x2;
                        int32_t n16 = n15 * 7;
                        if (I8(part7 + OBJ_DIR_X) < 0)
                            n16 = -n16;
                        U8(part7 + OBJ_STEP_X) = n16;
                        I32(part7 + OBJ_AIM_X) = n15 * 7 / 0x100;
                        int32_t aim_y2 = I32(part7 + OBJ_AIM_Y) << 8;
                        if (I8(part7 + OBJ_DIR_Y) >= 0)
                            step_y2 = U8(part7 + OBJ_STEP_Y);
                        else
                            step_y2 = -U8(part7 + OBJ_STEP_Y);
                        int32_t n17 = aim_y2 + step_y2;
                        int32_t n18 = n17 * 7;
                        if (I8(part7 + OBJ_DIR_Y) < 0)
                            n18 = -n18;
                        U8(part7 + OBJ_STEP_Y) = n18;
                        I32(part7 + OBJ_AIM_Y) = n17 * 7 / 0x100;
                        object_set_frame(part7, EFFECT_FRAMES + (I32(HOGANMER_SET) + 8) * FRAME_SIZE);
                        U8(obj + OBJ_STATE) |= 2;
                        break;
                    }
                    case 3:
                        U8(obj + OBJ_STATE) |= 4;
                        break;
                    case 4:
                        U8(obj + OBJ_STATE) |= 8;
                        U16(obj + OBJ_STEPS) = 0;
                        hoganmer_set3 = I32(HOGANMER_SET) + 6;
                        goto L3;
                    }
                    U16(obj + OBJ_STEPS) = 19;
                    goto L1;
                }
                U16(obj + OBJ_STEPS)++;
                if (I16(obj + OBJ_STEPS) >= 6) {
                    if (I16(obj + OBJ_STEPS) >= 10) {
                        U8(obj + OBJ_STATE) &= ~8;
                        U16(part7 + OBJ_STEPS) = 32;
                        goto L1;
                    }
                    object_set_frame(obj, EFFECT_FRAMES + (((9 - I16(obj + OBJ_STEPS)) >> 1) + I32(HOGANMER_SET)) * FRAME_SIZE);
                    I32(part7 + OBJ_X) = I32(obj + OBJ_X);
                    I32(part7 + OBJ_Y) = I32(obj + OBJ_Y);
                    hoganmer_set2 = ((9 - I16(obj + OBJ_STEPS)) >> 1) + I32(HOGANMER_SET) + 2;
                    goto L2;
                }
                hoganmer_set3 = ((5 - I16(obj + OBJ_STEPS)) >> 1) + I32(HOGANMER_SET) + 4;
L3:;
                object_set_frame(obj, EFFECT_FRAMES + hoganmer_set3 * FRAME_SIZE);
                I32(part7 + OBJ_X) = I32(obj + OBJ_BOXES + 0x10);
                I32(part7 + OBJ_Y) = I32(obj + OBJ_BOXES + 0x14);
                hoganmer_set2 = I32(HOGANMER_SET) + 8;
L2:;
                n4 = EFFECT_FRAMES + hoganmer_set2 * FRAME_SIZE;
            }
            object_set_frame(part7, n4);
L1:;
            object_hurt_player(obj);
            if (U8(obj + OBJ_STATE) & 6)
                object_hurt_player(part7);
        }
    } else if ((uint16_t)spawn_in_view(obj) != 0) {
        I32(PALETTE_TYPE) = I32(obj + OBJ_TYPE);
        palette_set_band(U16(TYPE_BANDS + I32(PALETTE_TYPE) * 4), U16(TYPE_BANDS + 2 + I32(PALETTE_TYPE) * 4));
        object_reset(obj, obj, 38, EFFECT_FRAMES + I32(HOGANMER_SET) * FRAME_SIZE, 8);
        U16(obj + OBJ_STATE) = 0;
        U8(obj + OBJ_FLAGS) |= 0x8A;
        U16(obj + OBJ_WEAPON) = 3;
        U16(obj + OBJ_DAMAGE) = 3;
        U8(part7 + OBJ_FLAGS) |= 0xA;
        U16(part7 + OBJ_WEAPON) = 0;
        U16(part7 + OBJ_HITS) = 1;
        U16(part7 + OBJ_DAMAGE) = 2;
        I32(part7 + OBJ_X) = I32(obj + OBJ_X);
        I32(part7 + OBJ_Y) = I32(obj + OBJ_Y);
        U8(part7 + OBJ_FACING) = U8(obj + OBJ_FACING);
        object_set_frame(part7, EFFECT_FRAMES + (I32(HOGANMER_SET) + 2) * FRAME_SIZE);
        U16(part7 + OBJ_STEPS) = 32;
    }
    FREE(FRAME);
}
#undef FRAME

/* a rabbit that hops and fires */
void enemy_27_ray_bit(uint32_t obj)
{
    int32_t raybit_set = 0, frame = 0;

    if ((uint16_t)object_despawn_off(obj, obj) != 0)
        U8(obj + OBJ_FLAGS) |= 0x40;
    else if (U8(obj + OBJ_FLAGS) & 0x80) {
        if (I16(obj + OBJ_HITS) <= 0) {
            object_spawn(obj, 0);
            drop_random_item(obj);
            U8(obj + OBJ_FLAGS) &= ~0x8A;
        } else {
            if (U8(obj + OBJ_STATE) & 1) {
                object_set_frame(obj, EFFECT_FRAMES + I32(RAYBIT_SET) * FRAME_SIZE);
                int32_t x_ = I32(obj + OBJ_X);
                if (x_ >= I32(obj + OBJ_CHECK_LEFT) && (x_ > I32(obj + OBJ_CHECK_RIGHT) || x_ >= I32(PLAYER + OBJ_X)))
                    U8(obj + OBJ_FACING) = 0x80;
                else
                    U8(obj + OBJ_FACING) = 0;
                U8(obj + OBJ_STATE) &= ~1;
                if ((int32_t)(ASM0(0x072981 /* rand */) & 0xFF) >= 96)
                    anim_goto(RAY_BIT_SCRIPT, obj, 0x8001);
            } else {
                if (!(U8(obj + OBJ_STATE) & 2)) {
                    if (!(U8(obj + OBJ_STATE) & 4)) {
                        e_anim_run(RAY_BIT_SCRIPT, obj);
                        int32_t anim_cmd = U16(ANIM_CMD);
                        switch ((uint16_t)anim_cmd) {
                        case 0:
                            goto L1;
                        case 1:
                            U8(obj + OBJ_STATE) |= 1;
                            break;
                        case 2:
                            U8(obj + OBJ_STATE) |= 2;
                            break;
                        case 3:
                            U8(obj + OBJ_STATE) |= 4;
                            U16(obj + OBJ_STEPS) = 0;
                            I32(obj + OBJ_SPEED_X) = 0;
                            I32(obj + OBJ_SPEED_Y) = 0;
                            goto L1;
                        default:
                            goto L1;
                        }
                        U16(obj + OBJ_STEPS) = 0;
                        goto L1;
                    }
                    if (I16(obj + OBJ_STEPS) > 4) {
                        if (U8(obj + OBJ_FACING) & 0x80)
                            I32(PUSH_X) = -4;
                        else
                            I32(PUSH_X) = 4;
                        I32(PUSH_Y) = 0;
                        int32_t hit = ASM(0x035F87 /* layer_render */, obj, 1, 1);
                        I32(obj + OBJ_X) += I32(PUSH_X);
                        I32(obj + OBJ_Y) += I32(PUSH_Y);
                        if (hit & 4) {
                            U8(obj + OBJ_STATE) &= ~4;
                            object_set_frame(obj, EFFECT_FRAMES + I32(RAYBIT_SET) * FRAME_SIZE);
                            goto L2;
                        }
                        if (I32(obj + OBJ_SPEED_Y) >= 0)
                            raybit_set = I32(RAYBIT_SET) + 2;
                        else
                            raybit_set = I32(RAYBIT_SET) + 3;
                        frame = EFFECT_FRAMES + raybit_set * FRAME_SIZE;
                    } else {
                        object_set_frame(obj, EFFECT_FRAMES + ((I16(obj + OBJ_STEPS) >> 1) + I32(RAYBIT_SET) + 1) * FRAME_SIZE);
                        U16(obj + OBJ_STEPS)++;
                        if (I16(obj + OBJ_STEPS) <= 4)
                            goto L1;
                        if (U8(obj + OBJ_FACING) & 0x80)
                            I32(PUSH_X) = -4;
                        else
                            I32(PUSH_X) = 4;
                        I32(PUSH_Y) = -8;
                        ASM(0x035F87 /* layer_render */, obj, 1, 1);
                        I32(obj + OBJ_X) += I32(PUSH_X);
                        I32(obj + OBJ_Y) += I32(PUSH_Y);
                        frame = I32(obj + OBJ_FRAME);
                    }
                    object_set_frame(obj, frame);
                    goto L1;
                }
                object_set_frame(obj, EFFECT_FRAMES + (I32(RAYBIT_SET) + 4) * FRAME_SIZE);
                U16(obj + OBJ_STEPS)++;
                if (U16(obj + OBJ_STEPS) == 2)
                    object_spawn(obj, 23);
                if (I16(obj + OBJ_STEPS) <= 8)
                    goto L1;
                U8(obj + OBJ_STATE) &= ~2;
L2:;
                I32(obj + OBJ_ANIM_STEP)++;
            }
L1:;
            object_hurt_player(obj);
        }
    } else if ((uint16_t)spawn_in_view(obj) != 0) {
        I32(PALETTE_TYPE) = I32(obj + OBJ_TYPE);
        palette_set_band(U16(TYPE_BANDS + I32(PALETTE_TYPE) * 4), U16(TYPE_BANDS + 2 + I32(PALETTE_TYPE) * 4));
        object_reset(obj, obj, 39, EFFECT_FRAMES + I32(RAYBIT_SET) * FRAME_SIZE, 4);
        U16(obj + OBJ_STATE) = 0;
        U8(obj + OBJ_FLAGS) |= 0x8A;
        U16(obj + OBJ_WEAPON) = 1;
        U16(obj + OBJ_DAMAGE) = 4;
        I32(obj + OBJ_ANIM_STEP) = 0;
    }
}

/* throws the robot's three pieces */
void scrap_robo_burst(uint32_t obj)
{
    I32(SPAWNER + OBJ_X) = I32(obj + OBJ_X);
    I32(SPAWNER + OBJ_Y) = I32(obj + OBJ_Y);
    I32(SPAWNER + OBJ_FRAME) = EFFECT_FRAMES + (I32(PRESMACH_SET) + 12) * FRAME_SIZE;
    I32(SPAWNER + OBJ_AIM_X) = -7;
    I32(SPAWNER + OBJ_AIM_Y) = -7;
    object_spawn(SPAWNER, 40);
    I32(SPAWNER + OBJ_FRAME) = EFFECT_FRAMES + (I32(PRESMACH_SET) + 13) * FRAME_SIZE;
    I32(SPAWNER + OBJ_AIM_X) = -1;
    I32(SPAWNER + OBJ_AIM_Y) = -9;
    object_spawn(SPAWNER, 40);
    I32(SPAWNER + OBJ_FRAME) = EFFECT_FRAMES + (I32(PRESMACH_SET) + 14) * FRAME_SIZE;
    I32(SPAWNER + OBJ_AIM_X) = 6;
    I32(SPAWNER + OBJ_AIM_Y) = -8;
    object_spawn(SPAWNER, 40);
    e_sound_play(89);
}

/* throws the broken robot's three pieces */
void scrap_robo_half_burst(uint32_t obj)
{
    I32(SPAWNER + OBJ_X) = I32(obj + OBJ_X);
    I32(SPAWNER + OBJ_Y) = I32(obj + OBJ_Y);
    I32(SPAWNER + OBJ_FRAME) = EFFECT_FRAMES + (I32(PRESMACH_SET) + 18) * FRAME_SIZE;
    I32(SPAWNER + OBJ_AIM_X) = -7;
    I32(SPAWNER + OBJ_AIM_Y) = -7;
    object_spawn(SPAWNER, 40);
    I32(SPAWNER + OBJ_FRAME) = EFFECT_FRAMES + (I32(PRESMACH_SET) + 19) * FRAME_SIZE;
    I32(SPAWNER + OBJ_AIM_X) = -1;
    I32(SPAWNER + OBJ_AIM_Y) = -9;
    object_spawn(SPAWNER, 40);
    int32_t presmach_set = I32(PRESMACH_SET);
    I32(SPAWNER + OBJ_FRAME) = EFFECT_FRAMES + (presmach_set + 20) * FRAME_SIZE;
    I32(SPAWNER + OBJ_AIM_X) = 6;
    I32(SPAWNER + OBJ_AIM_Y) = -8;
    object_spawn(SPAWNER, 40);
    e_sound_play(89);
}

/* a robot from the scrap (0x50 lets them out) */
void enemy_4E_scrap_robo(uint32_t obj)
{
    uint32_t part1 = obj + OBJ_SIZE;
    int32_t presmach_set = 0, presmach_set2 = 0, presmach_set3 = 0;

    if (U8(obj + OBJ_FLAGS) & 0x80) {
        if (I16(obj + OBJ_HITS) <= 0) {
            object_spawn(obj, 0);
            scrap_robo_burst(obj);
            U16(obj + OBJ_FLAGS) = 0;
            U16(obj + OBJ_STATE) = 0;
            U16(part1 + OBJ_FLAGS) = 0;
            return;
        }
        e_anim_run(SCRAP_ROBO_SCRIPT, obj);
        int32_t anim_cmd = U16(ANIM_CMD);
        switch ((uint16_t)anim_cmd) {
        case 0:
            return;
        case 1: {
            int32_t hit = ASM(0x035F87 /* layer_render */, obj, 1, 1);
            I32(obj + OBJ_Y) += I32(PUSH_Y);
            object_set_frame(obj, U32(obj + OBJ_FRAME));
            if (hit & 4) {
                if (U8(obj + OBJ_STATE) & 4) {
                    U8(obj + OBJ_STATE) &= ~4;
                    I32(obj + OBJ_ANIM_STEP)++;
                } else {
                    U32(obj + OBJ_FRAME) = EFFECT_FRAMES + (I32(PRESMACH_SET) + 3) * FRAME_SIZE;
                    I32(obj + OBJ_SPEED_Y) = -3;
                    U8(obj + OBJ_STATE) |= 4;
                    scrap_robo_burst(obj);
                }
            }
            break;
        }
        case 2: case 3: case 4: case 5: case 8: {
            if (U16(ANIM_CMD) != 5)
                object_face_player(obj);
            I32(obj + OBJ_SPEED_Y) = 0;
            int32_t hit2 = ASM(0x035F87 /* layer_render */, obj, 1, 3);
            I32(obj + OBJ_SPEED_X) = I32(PUSH_X);
            object_save_box(obj);
            I32(obj + OBJ_X) += I32(PUSH_X);
            I32(obj + OBJ_Y) += I32(PUSH_Y);
            if (!(U8(obj + OBJ_STATE) & 1)) {
                U16(obj + OBJ_TIMER)++;
                U8(obj + OBJ_TIMER + 1) = 0;
                U8(obj + OBJ_TIMER) &= 7;
                if (I16(obj + OBJ_TIMER) >= 4)
                    presmach_set = I32(PRESMACH_SET) + 4;
                else
                    presmach_set = I32(PRESMACH_SET) + 3;
                U32(obj + OBJ_FRAME) = EFFECT_FRAMES + presmach_set * FRAME_SIZE;
            }
            object_set_frame(obj, U32(obj + OBJ_FRAME));
            if (!(hit2 & 4))
                anim_goto(SCRAP_ROBO_SCRIPT, obj, 0x8003);
            int32_t n = EFFECT_FRAMES + (I32(PRESMACH_SET) + 3) * FRAME_SIZE;
            switch (U16(ANIM_CMD)) {
            case 3: {
                object_set_frame(obj, n);
                U16(obj + OBJ_STEPS)++;
                int32_t steps = U16(obj + OBJ_STEPS);
                if ((int16_t)steps <= 32)
                    goto L1;
                break;
            }
            case 4: {
                object_set_frame(obj, n);
                U16(obj + OBJ_STEPS)++;
                int32_t steps2 = U16(obj + OBJ_STEPS);
                if ((int16_t)steps2 <= 24)
                    goto L1;
                break;
            }
            case 5:
                U8(part1 + OBJ_FLAGS) |= 8;
                U8(part1 + OBJ_FACING) = U8(obj + OBJ_FACING);
                U16(obj + OBJ_STEPS)++;
                if (I16(obj + OBJ_STEPS) < 12) {
                    I32(part1 + OBJ_X) = I32(obj + OBJ_BOXES + 0x10);
                    I32(part1 + OBJ_Y) = I32(obj + OBJ_BOXES + 0x14);
                }
                if (I16(obj + OBJ_STEPS) >= 4) {
                    if (I16(obj + OBJ_STEPS) >= 7) {
                        if (I16(obj + OBJ_STEPS) >= 10) {
                            U8(part1 + OBJ_FLAGS) &= ~8;
                            if (U8(obj + OBJ_FACING) & 0x80)
                                I32(part1 + OBJ_AIM_X) = -8;
                            else
                                I32(part1 + OBJ_AIM_X) = 8;
                            I32(part1 + OBJ_AIM_Y) = 0;
                            U32(part1 + OBJ_FRAME) = EFFECT_FRAMES + (I32(PRESMACH_SET) + 10) * FRAME_SIZE;
                            object_spawn(part1, 57);
                            U16(obj + OBJ_STEPS) = 0;
                            I32(obj + OBJ_ANIM_STEP)++;
                            e_sound_play(90);
                            goto L1;
                        }
                        presmach_set2 = I32(PRESMACH_SET) + 10;
                    } else
                        presmach_set2 = I32(PRESMACH_SET) + 9;
                } else
                    presmach_set2 = I32(PRESMACH_SET) + 8;
                object_set_frame(part1, EFFECT_FRAMES + presmach_set2 * FRAME_SIZE);
                goto L1;
            case 8:
                if (I16(obj + OBJ_STEPS) >= 3 && I16(obj + OBJ_STEPS) <= 8)
                    presmach_set3 = I32(PRESMACH_SET) + 7;
                else
                    presmach_set3 = I32(PRESMACH_SET) + 6;
                object_set_frame(obj, EFFECT_FRAMES + presmach_set3 * FRAME_SIZE);
                U16(obj + OBJ_STEPS)++;
                if (I16(obj + OBJ_STEPS) < 12)
                    goto L1;
                goto L2;
            default:
                goto L1;
            }
L2:;
            U16(obj + OBJ_STEPS) = 0;
            I32(obj + OBJ_ANIM_STEP)++;
L1:;
            if (U8(obj + OBJ_STATE) & 1)
                return;
            break;
        }
        case 6:
            U16(obj + OBJ_STEPS) = 0;
            U16(obj + OBJ_TIMER) = 0;
            goto L3;
        case 7: {
            U16(part1 + OBJ_FLAGS) = 0;
            int32_t hit3 = ASM(0x035F87 /* layer_render */, obj, 1, 1);
            I32(obj + OBJ_SPEED_X) = 0;
            if (hit3 & 4) {
                if (U8(STAGES_DONE) & 4)
                    U16(obj + OBJ_HITS) = 0;
                else {
                    int32_t n2 = I32(obj + OBJ_BOTTOM) - I32(obj + OBJ_TOP);
                    int32_t timer = U16(obj + OBJ_TIMER);
                    if ((int16_t)timer < n2) {
                        if ((int16_t)timer == n2 / 4 && !(U8(obj + OBJ_STATE) & 0x20)) {
                            I32(SPAWNER + OBJ_AIM_X) = 0;
                            I32(SPAWNER + OBJ_AIM_Y) = -2;
                            I32(SPAWNER + OBJ_X) = I32(obj + OBJ_X);
                            I32(SPAWNER + OBJ_Y) = I32(obj + OBJ_TOP) + 4;
                            object_spawn(SPAWNER, 4);
                            I32(SPAWNER + OBJ_X) = I32(obj + OBJ_X) - 10;
                            I32(SPAWNER + OBJ_Y) = I32(obj + OBJ_TOP) + 8;
                            object_spawn(SPAWNER, 4);
                            I32(SPAWNER + OBJ_X) = I32(obj + OBJ_X) + 10;
                            I32(SPAWNER + OBJ_Y) = I32(obj + OBJ_TOP) + 8;
                            object_spawn(SPAWNER, 4);
                            U8(obj + OBJ_STATE) |= 0x20;
                        }
                    } else {
                        U16(obj + OBJ_FLAGS) = 0;
                        U16(obj + OBJ_STATE) = 0;
                        U16(part1 + OBJ_FLAGS) = 0;
                    }
                }
                if (!(U8(obj + OBJ_STATE) & 0x10)) {
                    U8(obj + OBJ_STATE) |= 0x10;
                    U16(obj + OBJ_TIMER) = 0;
                }
                I32(PUSH_Y) += I16(obj + OBJ_TIMER);
                U16(obj + OBJ_TIMER)++;
            }
            object_save_box(obj);
            I32(obj + OBJ_Y) += I32(PUSH_Y);
            object_set_frame(obj, U32(obj + OBJ_FRAME));
            break;
        }
        case 9: {
            int32_t hit4 = ASM(0x035F87 /* layer_render */, obj, 1, 3);
            I32(obj + OBJ_SPEED_X) = I32(PUSH_X);
            object_save_box(obj);
            I32(obj + OBJ_X) += I32(PUSH_X);
            I32(obj + OBJ_Y) += I32(PUSH_Y);
            object_set_frame(obj, EFFECT_FRAMES + (I32(PRESMACH_SET) + 11) * FRAME_SIZE);
            if (hit4 & 4)
                return;
            anim_goto(SCRAP_ROBO_SCRIPT, obj, 0x8003);
            return;
        }
        default:
            return;
        }
        object_hurt_player(obj);
        return;
    }
    U16(obj + OBJ_FLAGS) = 0;
    U8(obj + OBJ_FLAGS) |= 0xCA;
    U16(obj + OBJ_STATE) = 0;
    U8(obj + OBJ_STATE) |= 2;
    U16(obj + OBJ_WEAPON) = 1;
    U16(obj + OBJ_HITS) = 8;
    U16(obj + OBJ_DAMAGE) = 3;
    U16(obj + OBJ_TIMER) = 0;
    object_set_frame(obj, EFFECT_FRAMES + (I32(PRESMACH_SET) + 2) * FRAME_SIZE);
    I32(obj + OBJ_ANIM_STEP) = 0;
L3:;
    object_face_player(obj);
}

/* a broken one, crawling */
void enemy_4F_scrap_robo_half(uint32_t obj)
{
    int32_t hurt = 0;

    if (U8(obj + OBJ_FLAGS) & 0x80) {
        if (I16(obj + OBJ_HITS) <= 0) {
            object_spawn(obj, 0);
            scrap_robo_half_burst(obj);
            U16(obj + OBJ_FLAGS) = 0;
            U16(obj + OBJ_STATE) = 0;
        } else {
            e_anim_run(SCRAP_ROBO_HALF_SCRIPT, obj);
            int32_t anim_cmd = U16(ANIM_CMD);
            switch ((uint16_t)anim_cmd) {
            case 0:
                break;
            case 1: {
                int32_t hit = ASM(0x035F87 /* layer_render */, obj, 1, 1);
                I32(obj + OBJ_SPEED_X) = 0;
                I32(obj + OBJ_Y) += I32(PUSH_Y);
                object_set_frame(obj, U32(obj + OBJ_FRAME));
                if (hit & 4) {
                    if (U8(obj + OBJ_STATE) & 4) {
                        U8(obj + OBJ_STATE) &= ~4;
                        I32(obj + OBJ_ANIM_STEP)++;
                        object_hurt_player(obj);
                    } else {
                        I32(obj + OBJ_SPEED_Y) = -3;
                        U8(obj + OBJ_STATE) |= 4;
                        scrap_robo_half_burst(obj);
                        object_hurt_player(obj);
                    }
                } else
                    object_hurt_player(obj);
                break;
            }
            case 2: {
                I32(obj + OBJ_SPEED_Y) = 0;
                int32_t hit2 = ASM(0x035F87 /* layer_render */, obj, 1, 3);
                I32(obj + OBJ_SPEED_X) = I32(PUSH_X);
                object_save_box(obj);
                I32(obj + OBJ_X) += I32(PUSH_X);
                I32(obj + OBJ_Y) += I32(PUSH_Y);
                object_set_frame(obj, U32(obj + OBJ_FRAME));
                if (!(hit2 & 4))
                    I32(obj + OBJ_ANIM_STEP)++;
                break;
            }
            case 7: {
                int32_t hit3 = ASM(0x035F87 /* layer_render */, obj, 1, 1);
                I32(obj + OBJ_SPEED_X) = 0;
                if (hit3 & 4 || U8(obj + OBJ_STATE) & 0x10) {
                    if (U8(STAGES_DONE) & 4)
                        U16(obj + OBJ_HITS) = 0;
                    else {
                        int32_t n = I32(obj + OBJ_BOTTOM) - I32(obj + OBJ_TOP);
                        int32_t timer = U16(obj + OBJ_TIMER);
                        if ((int16_t)timer < n) {
                            if ((int16_t)timer == n / 4 && !(U8(obj + OBJ_STATE) & 0x20)) {
                                I32(SPAWNER + OBJ_AIM_X) = 0;
                                I32(SPAWNER + OBJ_AIM_Y) = -2;
                                I32(SPAWNER + OBJ_X) = I32(obj + OBJ_X);
                                I32(SPAWNER + OBJ_Y) = I32(obj + OBJ_TOP) + 14;
                                object_spawn(SPAWNER, 4);
                                I32(SPAWNER + OBJ_X) = I32(obj + OBJ_X) - 10;
                                I32(SPAWNER + OBJ_Y) = I32(obj + OBJ_TOP) + 18;
                                object_spawn(SPAWNER, 4);
                                I32(SPAWNER + OBJ_X) = I32(obj + OBJ_X) + 10;
                                I32(SPAWNER + OBJ_Y) = I32(obj + OBJ_TOP) + 18;
                                object_spawn(SPAWNER, 4);
                                U8(obj + OBJ_STATE) |= 0x20;
                            }
                        } else {
                            U16(obj + OBJ_FLAGS) = 0;
                            U16(obj + OBJ_STATE) = 0;
                        }
                    }
                    U8(obj + OBJ_STATE) |= 0x10;
                    I32(PUSH_Y) += I16(obj + OBJ_TIMER);
                    U16(obj + OBJ_TIMER)++;
                }
                object_save_box(obj);
                I32(obj + OBJ_Y) += I32(PUSH_Y);
                object_set_frame(obj, U32(obj + OBJ_FRAME));
                object_hurt_player(obj);
                break;
            }
            }
        }
    } else {
        U16(obj + OBJ_FLAGS) = 0;
        U8(obj + OBJ_FLAGS) |= 0xCB;
        U16(obj + OBJ_STATE) = 0;
        U8(obj + OBJ_FACING) = 0x80;
        U16(obj + OBJ_WEAPON) = 1;
        U16(obj + OBJ_HITS) = 12;
        U16(obj + OBJ_DAMAGE) = 3;
        object_set_frame(obj, EFFECT_FRAMES + (I32(PRESMACH_SET) + 16) * FRAME_SIZE);
        I32(obj + OBJ_ANIM_STEP) = 0;
    }
}

/* the scrap press: crushes the robots on the belt */
#define FRAME 0x44
void enemy_4D_press(uint32_t obj)
{
    uint32_t part1 = obj + OBJ_SIZE;
    uint32_t part2 = obj + 2 * OBJ_SIZE;
    uint32_t part3 = obj + 3 * OBJ_SIZE;
    uint32_t part4 = obj + 4 * OBJ_SIZE;
    uint32_t part5 = obj + 5 * OBJ_SIZE;
    uint32_t part6 = obj + 6 * OBJ_SIZE;
    uint32_t at = LOCALS(FRAME);
    memset(M + at, 0, FRAME);
    int32_t spawn_x = 0, n11 = 0, n13 = 0;

    I32(at + 0x28) = part1;
    I32(at + 0x2C) = part2;
    I32(at + 0x30) = part3;
    I32(at + 0x34) = part4;
    int32_t n = part5;
    int32_t n2 = 0;
    int32_t n3 = part6;
    for (;;) {
        I32(at + n2) = n;
        I32(at + n2 + 0x14) = n3;
        if (n2 + 4 == 20)
            break;
        n += 0x17E;
        n2 += 4;
        n3 += 0x17E;
    }
    if ((uint16_t)object_despawn_off(obj, 0) != 0) {
        U8(obj + OBJ_FLAGS) &= ~0x80;
        for (int32_t n4 = 0; n4 != 20; n4 += 4) {
            U16(I32(at + n4) + OBJ_FLAGS) = 0;
            U16(I32(at + n4) + OBJ_STATE) = 0;
        }
    } else if (U8(obj + OBJ_FLAGS) & 0x80) {
        e_anim_run(PRESS_SCRIPT, obj);
        int32_t anim_cmd = U16(ANIM_CMD) - 1;
        if ((uint16_t)anim_cmd <= 4) {
            switch ((uint16_t)anim_cmd) {
            case 0: {
                I32(PUSH_Y) = 8;
                I32(at + 0x40) = (uint16_t)ASM(0x035F87 /* layer_render */, obj, 1, 0);
                object_save_box(obj);
                I32(obj + OBJ_Y) += I32(PUSH_Y);
                object_set_frame(obj, U32(obj + OBJ_FRAME));
                for (uint32_t part_ = 0; part_ != 20; part_ += 4) {
                    uint32_t part_n2 = U32(part_ + at + OBJ_TYPE);
                    if (U8(part_n2 + OBJ_FLAGS) & 0x40 && !(U8(part_n2 + OBJ_STATE) & 1) && (uint16_t)hitbox_collide(part_n2, obj) != 0) {
                        uint32_t part_n3 = U32(part_ + at + OBJ_TYPE);
                        if (I32(obj + OBJ_Y) - I32(part_n3 + OBJ_Y) < 10) {
                            U8(part_n3 + OBJ_FLAGS) &= ~2;
                            uint32_t part_n4 = U32(part_ + at + OBJ_TYPE);
                            U8(part_n4 + OBJ_STATE) |= 1;
                            uint32_t part_n5 = U32(part_ + at + OBJ_TYPE);
                            if (U8(part_n5 + OBJ_STATE) & 2) {
                                U8(part_n5 + OBJ_FLAGS) |= 1;
                                U16(I32(part_ + at + OBJ_WEAPON + 1) + OBJ_FLAGS) = 0;
                                scrap_robo_burst(I32(part_ + at + OBJ_TYPE));
                                object_set_frame(I32(part_ + at + OBJ_TYPE), EFFECT_FRAMES + (I32(PRESMACH_SET) + 11) * FRAME_SIZE);
                                anim_goto(SCRAP_ROBO_SCRIPT, I32(part_ + at + OBJ_TYPE), 0x8002);
                            } else {
                                scrap_robo_half_burst(part_n5);
                                object_set_frame(I32(part_ + at + OBJ_TYPE), EFFECT_FRAMES + (I32(PRESMACH_SET) + 17) * FRAME_SIZE);
                            }
                            I32(obj + OBJ_Y) = I32(I32(part_ + at + OBJ_TYPE) + OBJ_BOTTOM) - 7;
                            U8(at + 0x40) |= 4;
                        }
                    }
                }
                if (U8(at + 0x40) & 4) {
                    U16(obj + OBJ_STEPS) = 0;
                    I32(obj + OBJ_ANIM_STEP)++;
                    e_sound_play(88);
                }
                object_set_frame(obj, U32(obj + OBJ_FRAME));
                I32(I32(at + 0x28) + OBJ_Y) = I32(obj + OBJ_BOXES + 0x14);
                object_save_box(I32(at + 0x28));
                uint32_t part_n6 = U32(at + 0x28);
                object_set_frame(part_n6, U32(part_n6 + OBJ_FRAME));
                int32_t n5 = 4;
                for (;;) {
                    I32(I32(at + n5 + 0x28) + OBJ_Y) = I32(I32(at + n5 + 0x24) + 0x4D);
                    object_save_box(I32(at + n5 + 0x28));
                    uint32_t part_n7 = U32(at + n5 + 0x28);
                    object_set_frame(part_n7, U32(part_n7 + OBJ_FRAME));
                    if (n5 + 4 == 16)
                        goto L1;
                    n5 += 4;
                }
                break;
            }
            case 1: {
                I32(PUSH_Y) = -4;
                I32(at + 0x38) = (uint16_t)ASM(0x035F87 /* layer_render */, obj, 1, 0);
                object_save_box(obj);
                I32(obj + OBJ_Y) += I32(PUSH_Y);
                object_set_frame(obj, U32(obj + OBJ_FRAME));
                if (U8(at + 0x38) & 0x20) {
                    U16(obj + OBJ_STEPS) = 0;
                    I32(obj + OBJ_ANIM_STEP)++;
                }
                object_set_frame(obj, U32(obj + OBJ_FRAME));
                I32(I32(at + 0x28) + OBJ_Y) = I32(obj + OBJ_BOXES + 0x14);
                object_save_box(I32(at + 0x28));
                uint32_t part_n8 = U32(at + 0x28);
                object_set_frame(part_n8, U32(part_n8 + OBJ_FRAME));
                int32_t n6 = 4;
                for (;;) {
                    I32(I32(at + n6 + 0x28) + OBJ_Y) = I32(I32(at + n6 + 0x24) + 0x4D);
                    object_save_box(I32(at + n6 + 0x28));
                    uint32_t part_n9 = U32(at + n6 + 0x28);
                    object_set_frame(part_n9, U32(part_n9 + OBJ_FRAME));
                    if (n6 + 4 == 16)
                        goto L1;
                    n6 += 4;
                }
                break;
            }
            case 2: {
                int32_t n7 = I32(PLAYER + OBJ_X) - I32(obj + OBJ_X);
                if (n7 < 0)
                    n7 = -n7;
                if (n7 >= 75) {
                    I32(at + 0x3C) = 0;
                    for (int32_t n8 = 0; n8 < 20; n8 += 4) {
                        int32_t n9 = I32(obj + OBJ_X) - I32(I32(at + n8) + OBJ_X);
                        if (n9 < 0)
                            n9 = -n9;
                        if (n9 <= 45 && !(U8(I32(at + n8) + OBJ_STATE) & 1))
                            break;
                        I32(at + 0x3C)++;
                    }
                    if (I32(at + 0x3C) >= 5)
                        goto L1;
                }
                break;
            }
            case 3:
                if (U8(obj + OBJ_STEPS) & 1)
                    spawn_x = I32(obj + OBJ_SPAWN_X) - 9;
                else
                    spawn_x = I32(obj + OBJ_SPAWN_X) - 7;
                I32(obj + OBJ_X) = spawn_x;
                if (I16(obj + OBJ_STEPS) > 20) {
                    U16(obj + OBJ_STEPS) = 0;
                    I32(obj + OBJ_ANIM_STEP)++;
                }
                U16(obj + OBJ_STEPS)++;
                goto L1;
            case 4:
                I32(obj + OBJ_SPEED_Y) = 0;
                object_save_box(obj);
                if (I16(obj + OBJ_STEPS) > 0) {
                    I32(I32(at + 0x28) + OBJ_Y) = I32(obj + OBJ_BOXES + 0x14) + 1;
                    object_save_box(I32(at + 0x28));
                    uint32_t part_n10 = U32(at + 0x28);
                    object_set_frame(part_n10, U32(part_n10 + OBJ_FRAME));
                    int32_t i = 1;
                    int32_t n10 = 4;
                    while (i < I16(obj + OBJ_STEPS)) {
                        I32(I32(at + n10 + 0x28) + OBJ_Y) = I32(I32(at + n10 + 0x24) + 0x4D) + 1;
                        object_save_box(I32(at + n10 + 0x28));
                        uint32_t part_n11 = U32(at + n10 + 0x28);
                        object_set_frame(part_n11, U32(part_n11 + OBJ_FRAME));
                        i++;
                        n10 += 4;
                    }
                    for (i = i << 2; i < 16; i += 4) {
                        I32(I32(at + i + 0x28) + OBJ_Y) = I32(I32(at + i + 0x24) + 0x4D);
                        object_save_box(I32(at + i + 0x28));
                        uint32_t part_n12 = U32(at + i + 0x28);
                        object_set_frame(part_n12, U32(part_n12 + OBJ_FRAME));
                    }
                }
                if (!(U8(obj + OBJ_STATE) & 1)) {
                    U16(obj + OBJ_STEPS)++;
                    if (I16(obj + OBJ_STEPS) < 4)
                        goto L1;
                    U8(obj + OBJ_STATE) |= 1;
                    goto L1;
                }
                U16(obj + OBJ_STEPS)--;
                if (I16(obj + OBJ_STEPS) >= 0)
                    goto L1;
                U8(obj + OBJ_STATE) &= ~1;
                break;
            }
            I32(obj + OBJ_ANIM_STEP)++;
        }
L1:;
        if (I32(PLAYER + OBJ_BOTTOM) >= I32(obj + OBJ_BOTTOM))
            object_hurt_player(obj);
        if (I32(PRESS_WAIT) > 0x78 && U8(obj + OBJ_STATE) & 4) {
            I32(PRESS_WAIT) = 0;
            if (U8(I32(at) + OBJ_FLAGS) & 0x40) {
                if (U8(I32(at + 0x4) + OBJ_FLAGS) & 0x40) {
                    if (U8(I32(at + 0x8) + OBJ_FLAGS) & 0x40)
                        n11 = -1;
                    else
                        n11 = 2;
                } else
                    n11 = 1;
            } else
                n11 = 0;
            if (n11 >= 0) {
                int32_t n12 = I32(PLAYER + OBJ_X) - (I32(obj + OBJ_CHECK_LEFT) + I32(obj + OBJ_CHECK_RIGHT)) / 2;
                if (n12 < 0)
                    n12 = -n12;
                if (n12 > 25) {
                    I32(I32(at + n11 * 4) + OBJ_X) = (I32(obj + OBJ_CHECK_LEFT) + I32(obj + OBJ_CHECK_RIGHT)) / 2;
                    I32(I32(at + n11 * 4) + OBJ_Y) = (I32(obj + OBJ_CHECK_TOP) + I32(obj + OBJ_CHECK_BOTTOM)) / 2;
                    if (I32(obj + OBJ_CHECK_RIGHT) >= I32(obj + OBJ_X))
                        n13 = -1;
                    else
                        n13 = 1;
                    int32_t n14 = n11 << 2;
                    I32(I32(at + n14) + OBJ_AIM_X) = n13;
                    I32(I32(at + n14) + OBJ_SPEED_Y) = 0;
                    uint32_t part_n13 = U32(at + n14);
                    U8(part_n13 + OBJ_FLAGS) |= 0x40;
                    uint32_t part_n14 = U32(at + n14);
                    U8(part_n14 + OBJ_FLAGS) &= ~0x80;
                    if (ASM0(0x072981 /* rand */) & 1) {
                        I32(I32(at + n14)) = 78;
                        uint32_t part_n15 = U32(at + n14);
                        U8(part_n15 + OBJ_STATE) |= 2;
                    } else {
                        I32(I32(at + n14)) = 79;
                        uint32_t part_n16 = U32(at + n14);
                        U8(part_n16 + OBJ_STATE) &= ~2;
                    }
                }
            }
        } else
            I32(PRESS_WAIT)++;
    } else if ((uint16_t)spawn_in_view(obj) != 0) {
        int32_t type = I32(obj + OBJ_TYPE);
        I32(PALETTE_TYPE) = type;
        palette_set_band(U16(TYPE_BANDS + type * 4), U16(TYPE_BANDS + 2 + type * 4));
        int32_t palette_type = I32(PALETTE_TYPE);
        palette_set_band(U16(TYPE_BANDS + palette_type * 4) + 1, U16(TYPE_BANDS + 2 + palette_type * 4) + 1);
        object_reset(obj, obj, 77, EFFECT_FRAMES + I32(PRESMACH_SET) * FRAME_SIZE, 1);
        U16(obj + OBJ_FLAGS) |= 0x408B;
        if (I32(obj + OBJ_CHECK_LEFT) <= I32(obj + OBJ_X) && I32(obj + OBJ_CHECK_RIGHT) >= I32(obj + OBJ_X))
            U8(obj + OBJ_STATE) &= ~4;
        else
            U8(obj + OBJ_STATE) |= 4;
        U16(obj + OBJ_WEAPON) = 0;
        U16(obj + OBJ_DAMAGE) = 4;
        I32(obj + OBJ_X) -= 8;
        I32(obj + OBJ_Y) -= 8;
        object_set_frame(obj, U32(obj + OBJ_FRAME));
        uint32_t part_n17 = U32(at + 0x28);
        U8(part_n17 + OBJ_FLAGS) |= 9;
        I32(I32(at + 0x28)) = I32(PALETTE_TYPE);
        I32(I32(at + 0x28) + OBJ_X) = I32(obj + OBJ_BOXES + 0x10);
        I32(I32(at + 0x28) + OBJ_Y) = I32(obj + OBJ_BOXES + 0x14);
        object_set_frame(I32(at + 0x28), EFFECT_FRAMES + (I32(PRESMACH_SET) + 1) * FRAME_SIZE);
        for (int32_t n15 = 4; n15 != 16; n15 += 4) {
            uint32_t part_n18 = U32(at + n15 + 0x28);
            U8(part_n18 + OBJ_FLAGS) |= 9;
            I32(I32(at + n15 + 0x28)) = I32(PALETTE_TYPE);
            I32(I32(at + n15 + 0x28) + OBJ_X) = I32(I32(at + n15 + 0x24) + 0x49);
            I32(I32(at + n15 + 0x28) + OBJ_Y) = I32(I32(at + n15 + 0x24) + 0x4D);
            object_set_frame(I32(at + n15 + 0x28), EFFECT_FRAMES + (I32(PRESMACH_SET) + 1) * FRAME_SIZE);
        }
    }
    FREE(FRAME);
}
#undef FRAME

/* lets out scrap robots, up to five */
#define FRAME 0x28
void enemy_50_scrap_chute(uint32_t obj)
{
    uint32_t part1 = obj + OBJ_SIZE;
    uint32_t part2 = obj + 2 * OBJ_SIZE;
    uint32_t at = LOCALS(FRAME);
    memset(M + at, 0, FRAME);
    int32_t n7 = 0;

    int32_t n = part1;
    int32_t n2 = 0;
    int32_t n3 = part2;
    for (;;) {
        I32(at + n2) = n;
        I32(at + n2 + 0x14) = n3;
        if (n2 + 4 == 20)
            break;
        n += 0x17E;
        n2 += 4;
        n3 += 0x17E;
    }
    int32_t gone = object_despawn_off(obj, 0);
    if ((uint16_t)gone != 0)
        U8(obj + OBJ_FLAGS) &= ~0x80;
    else if (U8(obj + OBJ_FLAGS) & 0x80) {
        if (I16(obj + OBJ_STEPS) <= 0x64)
            U16(obj + OBJ_STEPS)++;
        else {
            U16(obj + OBJ_STEPS) = gone;
            int32_t i = 0;
            int32_t n4 = -1;
            int32_t n5 = 0;
            while (i < 5 && n4 < 0) {
                if (!(U8(I32(at + n5) + OBJ_FLAGS) & 0x40))
                    n4 = i;
                i++;
                n5 += 4;
            }
            if (n4 >= 0) {
                int32_t n6 = I32(PLAYER + OBJ_X) - I32(obj + OBJ_X);
                if (n6 < 0)
                    n6 = -n6;
                if (n6 > 25) {
                    I32(I32(at + n4 * 4) + OBJ_X) = I32(obj + OBJ_X);
                    I32(I32(at + n4 * 4) + OBJ_Y) = I32(obj + OBJ_Y);
                    if (U8(obj + OBJ_FACING) & 0x80)
                        n7 = -1;
                    else
                        n7 = 1;
                    int32_t n8 = n4 << 2;
                    I32(I32(at + n8) + OBJ_AIM_X) = n7;
                    I32(I32(at + n8) + OBJ_SPEED_Y) = 0;
                    uint32_t part_ = U32(at + n8);
                    U8(part_ + OBJ_FLAGS) |= 0x40;
                    uint32_t part_n2 = U32(at + n8);
                    U8(part_n2 + OBJ_FLAGS) &= ~0x80;
                    if (ASM0(0x072981 /* rand */) & 1) {
                        I32(I32(at + n8)) = 78;
                        uint32_t part_n3 = U32(at + n8);
                        U8(part_n3 + OBJ_STATE) |= 2;
                    } else {
                        I32(I32(at + n8)) = 79;
                        uint32_t part_n4 = U32(at + n8);
                        U8(part_n4 + OBJ_STATE) &= ~2;
                    }
                }
            }
        }
    } else if ((uint16_t)spawn_in_view(obj) != 0) {
        int32_t type = I32(obj + OBJ_TYPE);
        I32(PALETTE_TYPE) = type;
        palette_set_band(U16(TYPE_BANDS + type * 4), U16(TYPE_BANDS + 2 + type * 4));
        U8(obj + OBJ_FLAGS) |= 0x80;
        I32(obj + OBJ_X) = (I32(obj + OBJ_CHECK_LEFT) + I32(obj + OBJ_CHECK_RIGHT)) / 2;
        I32(obj + OBJ_Y) = (I32(obj + OBJ_CHECK_TOP) + I32(obj + OBJ_CHECK_BOTTOM)) / 2;
        U16(obj + OBJ_STEPS) = 0;
    }
    FREE(FRAME);
}
#undef FRAME

/* a miner that throws his pickaxe */
void enemy_41_dig_labour(uint32_t obj)
{
    uint32_t part1 = obj + OBJ_SIZE;
    int32_t n = 0;

    if ((uint16_t)object_despawn_off(obj, 0) != 0) {
        U8(obj + OBJ_FLAGS2) = 0;
        U8(obj + OBJ_FLAGS) &= 0x40;
    } else {
        if (!(U8(obj + OBJ_FLAGS) & 0x80)) {
            if ((uint16_t)spawn_in_view(obj) == 0)
                return;
            int32_t type = I32(obj + OBJ_TYPE);
            I32(PALETTE_TYPE) = type;
            palette_set_band(U16(TYPE_BANDS + type * 4), U16(TYPE_BANDS + 2 + type * 4));
            object_reset(obj, obj, 65, EFFECT_FRAMES + I32(MINEMAN_SET) * FRAME_SIZE, 8);
            U8(obj + OBJ_FLAGS) |= 0x8A;
            U16(obj + OBJ_WEAPON) = 1;
            U16(obj + OBJ_DAMAGE) = 3;
            return;
        }
        if (I16(obj + OBJ_HITS) > 0) {
            e_anim_run(DIG_LABOUR_SCRIPT, obj);
            int32_t anim_cmd = U16(ANIM_CMD);
            switch ((uint16_t)anim_cmd) {
            case 0:
                break;
            case 1:
                if (I32(PLAYER + OBJ_X) < I32(obj + OBJ_X) && !(U8(obj + OBJ_FACING) & 0x80))
                    U8(obj + OBJ_FACING) ^= 0x80;
                else {
                    if (I32(PLAYER + OBJ_X) <= I32(obj + OBJ_X) || !(U8(obj + OBJ_FACING) & 0x80)) {
                        if (U8(part1 + OBJ_FLAGS) & 0x40)
                            break;
                        if (U8(part1 + OBJ_STATE) & 1) {
                            U8(part1 + OBJ_STATE) &= ~1;
                            n = 0x8002;
                        } else
                            n = 0x8001;
                        anim_call(DIG_LABOUR_SCRIPT, obj, n);
                        break;
                    }
                    U8(obj + OBJ_FACING) ^= 0x80;
                }
                object_set_frame(obj, U32(obj + OBJ_FRAME));
                break;
            case 2:
                I32(part1 + OBJ_TYPE) = 66;
                I32(part1 + OBJ_SPAWN_X) = I32(obj + OBJ_BOXES + 0x10);
                I32(part1 + OBJ_SPAWN_Y) = I32(obj + OBJ_BOXES + 0x14);
                U8(part1 + OBJ_SPAWN_FACING) = U8(obj + OBJ_FACING);
                U8(part1 + OBJ_FLAGS) |= 0x40;
                U16(part1 + OBJ_STATE) = 0;
                break;
            }
            object_hurt_player(obj);
            return;
        }
        object_spawn(obj, 0);
        drop_random_item(obj);
        U16(obj + OBJ_FLAGS) = 0;
        U8(obj + OBJ_FLAGS) |= 0x40;
    }
    U16(obj + OBJ_STATE) = 0;
}

/* the Dig Labour's pickaxe */
void enemy_42_pickaxe(uint32_t obj)
{
    I32(PROBE_DY) = -32;
    I32(PROBE_H) = 32;
    I32(PROBE_DX) = -32;
    I32(PROBE_W) = 32;
    if ((uint16_t)object_despawn_off(obj, 0) != 0) {
        U16(obj + OBJ_FLAGS) = 0;
        U16(obj + OBJ_STATE) = 0;
    } else {
        if (U8(obj + OBJ_FLAGS) & 0x80) {
            e_anim_run(PICKAXE_SCRIPT, obj);
            if (U16(ANIM_CMD) == 1)
                U8(obj + OBJ_FACING) ^= 0x80;
            if (U8(obj + OBJ_STATE) & 2) {
                int32_t player_x = I32(PLAYER + OBJ_X);
                int32_t x_ = I32(obj + OBJ_X);
                if (player_x >= x_) {
                    if (player_x <= x_)
                        U8(obj + OBJ_DIR_X) = 0;
                    else
                        U8(obj + OBJ_DIR_X) = 1;
                } else
                    U8(obj + OBJ_DIR_X) = 0xFF;
                if (U8(obj + OBJ_DIR_X)) {
                    int32_t n = I32(PLAYER + OBJ_X) - I32(obj + OBJ_X);
                    if (n < 0)
                        n = -n;
                    int32_t n2 = I32(PLAYER + OBJ_X) - I32(obj + OBJ_X);
                    if (n2 < 0)
                        n2 = -n2;
                    U8(obj + OBJ_STEP_X) = (uint16_t)(n % 25 << 8) / n2;
                } else
                    U8(obj + OBJ_STEP_X) = 0;
                U8(obj + OBJ_FRAC_X) = 0;
                I32(obj + OBJ_SPEED_X) = (I32(PLAYER + OBJ_X) - I32(obj + OBJ_X)) / 25;
                I32(obj + OBJ_SPEED_Y) = -12;
                U8(obj + OBJ_STATE) &= ~2;
            }
            I32(obj + OBJ_SPEED_Y)++;
            I32(obj + OBJ_X) += I32(obj + OBJ_SPEED_X);
            I32(obj + OBJ_Y) += I32(obj + OBJ_SPEED_Y);
            uint32_t n3 = U8(obj + OBJ_FRAC_X) + U8(obj + OBJ_STEP_X);
            U8(obj + OBJ_FRAC_X) = n3;
            if ((uint8_t)(n3 >> 8) != 0)
                I32(obj + OBJ_X) += I8(obj + OBJ_DIR_X);
            object_set_frame(obj, U32(obj + OBJ_FRAME));
        } else {
            I32(obj + OBJ_X) = I32(obj + OBJ_SPAWN_X);
            I32(obj + OBJ_Y) = I32(obj + OBJ_SPAWN_Y);
            U8(obj + OBJ_FACING) = U8(obj + OBJ_SPAWN_FACING);
            I32(obj + OBJ_SPEED_X) = 0;
            I32(obj + OBJ_SPEED_Y) = 0;
            I32(obj + OBJ_ANIM_STEP) = 0;
            object_set_frame(obj, EFFECT_FRAMES + (I32(MINEMAN_SET) + 6) * FRAME_SIZE);
            U8(obj + OBJ_FLAGS) |= 0x88;
            U8(obj + OBJ_STATE) |= 2;
            U16(obj + OBJ_STEPS) = 0;
            U16(obj + OBJ_DAMAGE) = 2;
        }
        if ((uint16_t)object_hurt_player(obj) != 0) {
            U16(obj + OBJ_FLAGS) = 0;
            U8(obj + OBJ_STATE) |= 1;
        }
    }
}

/* a sensor's level beam */
void enemy_3E_sensor_h(uint32_t obj)
{
    if (U8(obj + OBJ_FLAGS) & 0x80) {
        if (U8(obj + OBJ_STATE) & 1) {
            I32(GAME_FLAGS) &= 0xFFEF;
            U8(obj + OBJ_STATE) &= ~1;
        }
        e_anim_run(SENSOR_H_SCRIPT, obj);
        if (U16(ANIM_CMD) == 1 && (uint16_t)hitbox_collide(PLAYER, obj) != 0) {
            U8(GAME_FLAGS) |= 0x10;
            U8(obj + OBJ_STATE) |= 1;
        }
    } else if ((uint16_t)spawn_in_view(obj) != 0) {
        int32_t type = I32(obj + OBJ_TYPE);
        I32(PALETTE_TYPE) = type;
        palette_set_band(U16(TYPE_BANDS + type * 4), U16(TYPE_BANDS + 2 + type * 4));
        object_reset(obj, obj, 62, EFFECT_FRAMES + I32(LAZERH_SET) * FRAME_SIZE, 1);
        U8(obj + OBJ_FLAGS) |= 0x88;
        U16(obj + OBJ_WEAPON) = 5;
        I32(obj + OBJ_X) -= 8;
        I32(obj + OBJ_Y) -= 8;
        object_set_frame(obj, U32(obj + OBJ_FRAME));
    }
}

/* a sensor's upright beam */
void enemy_3F_sensor_v(uint32_t obj)
{
    if (U8(obj + OBJ_FLAGS) & 0x80) {
        if (U8(obj + OBJ_STATE) & 1) {
            I32(GAME_FLAGS) &= 0xFFEF;
            U8(obj + OBJ_STATE) &= ~1;
        }
        e_anim_run(SENSOR_V_SCRIPT, obj);
        if (U16(ANIM_CMD) == 1 && (uint16_t)hitbox_collide(PLAYER, obj) != 0) {
            U8(GAME_FLAGS) |= 0x10;
            U8(obj + OBJ_STATE) |= 1;
        }
    } else if ((uint16_t)spawn_in_view(obj) != 0) {
        int32_t type = I32(obj + OBJ_TYPE);
        I32(PALETTE_TYPE) = type;
        palette_set_band(U16(TYPE_BANDS + type * 4), U16(TYPE_BANDS + 2 + type * 4));
        object_reset(obj, obj, 63, EFFECT_FRAMES + I32(LAZERV_SET) * FRAME_SIZE, 1);
        U8(obj + OBJ_FLAGS) |= 0x88;
        U16(obj + OBJ_WEAPON) = 5;
    }
}

/* fires a ray when a sensor (0x3E, 0x3F) sees X */
void enemy_3D_ray_trap(uint32_t obj)
{
    int32_t n = 0, n2 = 0, n3 = 0, n4 = 0, n5 = 0, lzrtrap_set = 0;

    if ((uint16_t)object_despawn_off(obj, obj) != 0)
        U8(obj + OBJ_FLAGS) |= 0x40;
    else if (U8(obj + OBJ_FLAGS) & 0x80) {
        object_save_box(obj);
        e_anim_run(RAY_TRAP_SCRIPT, obj);
        int32_t anim_cmd = U16(ANIM_CMD);
        switch ((uint16_t)anim_cmd) {
        case 0: case 1:
            break;
        case 2: {
            U16(obj + OBJ_STEPS) = 4;
            object_aim_at(obj, I32(PLAYER + OBJ_X), I32(PLAYER + OBJ_Y), 2);
            if (U8(obj + OBJ_STEP_X) & 0x80)
                I32(obj + OBJ_AIM_X) += I8(obj + OBJ_DIR_X);
            if (U8(obj + OBJ_STEP_Y) & 0x80)
                I32(obj + OBJ_AIM_Y) += I8(obj + OBJ_DIR_Y);
            int32_t aim_x = I32(obj + OBJ_AIM_X);
            int32_t aim_y = I32(obj + OBJ_AIM_Y);
            if (aim_y >= 0) {
                I32(SPAWNER + OBJ_X) = I32(obj + OBJ_X);
                I32(SPAWNER + OBJ_Y) = I32(obj + OBJ_Y);
                I32(SPAWNER + OBJ_AIM_X) = aim_x;
                I32(SPAWNER + OBJ_AIM_Y) = aim_y;
                if (aim_x >= 0)
                    n = 0;
                else
                    n = 0x80;
                U8(SPAWNER + OBJ_FACING) = n;
                if (aim_x >= 0)
                    n2 = aim_x;
                else
                    n2 = -aim_x;
                if (aim_y >= 0)
                    n3 = aim_y;
                else
                    n3 = -aim_y;
                if (n2 != n3) {
                    if (aim_x) {
                        if (aim_y) {
                            if (aim_x >= 0)
                                n4 = aim_x;
                            else
                                n4 = -aim_x;
                            if (aim_y >= 0)
                                n5 = aim_y;
                            else
                                n5 = -aim_y;
                            if (n4 <= n5) {
                                if (aim_x < 0)
                                    aim_x = -aim_x;
                                if (aim_y < 0)
                                    aim_y = -aim_y;
                                if (aim_x >= aim_y)
                                    goto L1;
                                lzrtrap_set = I32(LZRTRAP_SET) + 3;
                            } else
                                lzrtrap_set = I32(LZRTRAP_SET) + 5;
                        } else
                            lzrtrap_set = I32(LZRTRAP_SET) + 6;
                    } else
                        lzrtrap_set = I32(LZRTRAP_SET) + 2;
                } else
                    lzrtrap_set = I32(LZRTRAP_SET) + 4;
                I32(SPAWNER + OBJ_FRAME) = EFFECT_FRAMES + lzrtrap_set * FRAME_SIZE;
L1:;
                object_spawn(SPAWNER, 43);
                e_sound_play(90);
            }
            break;
        }
        case 3: {
            if (U8(obj + OBJ_TIMER) & 1) {
                if (I16(obj + OBJ_TIMER) >= 4 && I16(obj + OBJ_TIMER) <= 11)
                    I32(obj + OBJ_AIM_Y) = -1;
                else
                    I32(obj + OBJ_AIM_Y) = 1;
            } else
                I32(obj + OBJ_AIM_Y) = 0;
            int32_t aim_y2 = I32(obj + OBJ_AIM_Y);
            I32(obj + OBJ_SPEED_Y) = aim_y2;
            I32(obj + OBJ_Y) += aim_y2;
            object_set_frame(obj, U32(obj + OBJ_FRAME));
            U16(obj + OBJ_TIMER)++;
            if (I16(obj + OBJ_TIMER) > 15)
                U16(obj + OBJ_TIMER) = 0;
            U16(obj + OBJ_STEPS)--;
            if (I16(obj + OBJ_STEPS) < 1) {
                U16(obj + OBJ_STEPS) = 1;
                if (U8(GAME_FLAGS) & 0x10) {
                    int32_t n6 = I32(PLAYER + OBJ_X) - I32(obj + OBJ_X);
                    if (n6 < 0)
                        n6 = -n6;
                    if (n6 < 0xA0)
                        I32(obj + OBJ_ANIM_STEP)++;
                }
            }
            break;
        }
        }
        object_hurt_player(obj);
    } else if ((uint16_t)spawn_in_view(obj) != 0) {
        int32_t type = I32(obj + OBJ_TYPE);
        I32(PALETTE_TYPE) = type;
        palette_set_band(U16(TYPE_BANDS + type * 4), U16(TYPE_BANDS + 2 + type * 4));
        object_reset(obj, obj, 61, EFFECT_FRAMES + I32(LZRTRAP_SET) * FRAME_SIZE, 1);
        U8(obj + OBJ_FLAGS) |= 0x8B;
        U16(obj + OBJ_WEAPON) = 0;
        U16(obj + OBJ_HITS) = 1;
        U16(obj + OBJ_DAMAGE) = 1;
        U16(obj + OBJ_STEPS) = 0;
        U16(obj + OBJ_TIMER) = 0;
    }
}

/* a flying machine, placed in rows */
void enemy_43_metal_wing(uint32_t obj)
{
    uint32_t part1 = obj + OBJ_SIZE;

    if ((uint16_t)object_despawn_off(obj, obj) != 0)
        U8(obj + OBJ_FLAGS) |= 0x40;
    else if (U8(obj + OBJ_FLAGS) & 0x80) {
        e_anim_run(METAL_WING_SCRIPT, obj);
        int32_t anim_cmd = U16(ANIM_CMD);
        if ((uint16_t)anim_cmd >= 1) {
            if ((uint16_t)anim_cmd <= 1) {
                U8(obj + OBJ_STATE) &= ~1;
                U8(part1 + OBJ_FLAGS) &= ~8;
            } else if ((uint16_t)anim_cmd == 2) {
                U8(obj + OBJ_STATE) |= 1;
                U8(part1 + OBJ_FLAGS) |= 8;
                U16(part1 + OBJ_STEPS) = 0;
            }
        }
        U16(obj + OBJ_STEPS)++;
        if (I16(obj + OBJ_STEPS) > 11) {
            if (U8(obj + OBJ_STATE) & 2)
                I32(obj + OBJ_AIM_Y)++;
            else {
                I32(obj + OBJ_AIM_X) = (ASM0(0x072981 /* rand */) & 3) + 7;
                I32(obj + OBJ_AIM_Y) = (int32_t)ASM0(0x072981 /* rand */) % 3 - 1;
            }
            U16(obj + OBJ_STEPS) = 0;
        }
        I32(obj + OBJ_X) += I32(obj + OBJ_AIM_X);
        if (U8(obj + OBJ_STATE) & 2 || !(U8(obj + OBJ_STEPS) & 3))
            I32(obj + OBJ_Y) += I32(obj + OBJ_AIM_Y);
        object_set_frame(obj, U32(obj + OBJ_FRAME));
        if (U8(obj + OBJ_STATE) & 1) {
            object_spawn_at(part1, obj, 0, 0, EFFECT_FRAMES + ((I16(part1 + OBJ_STEPS) >> 1) + I32(MTLWING_SET) + 1) * FRAME_SIZE);
            U16(part1 + OBJ_STEPS)++;
            if (I16(part1 + OBJ_STEPS) > 7)
                U16(part1 + OBJ_STEPS) = 0;
        }
        if (I16(obj + OBJ_HITS) <= 0) {
            if (!(U8(obj + OBJ_STATE) & 2)) {
                U8(obj + OBJ_STATE) |= 2;
                I32(obj + OBJ_AIM_X) = 5;
                I32(obj + OBJ_AIM_Y) = 0;
                anim_call(METAL_WING_SCRIPT, obj, 0x8001);
            }
        } else
            object_hurt_player(obj);
        if (U8(obj + OBJ_STATE) & 2) {
            if (!(U8(obj + OBJ_STEPS) & 3)) {
                int32_t random = ASM0(0x072981 /* rand */) & 7;
                I32(SPAWNER + OBJ_X) = random + I32(obj + OBJ_X) - 4;
                int32_t random2 = ASM0(0x072981 /* rand */) & 7;
                I32(SPAWNER + OBJ_Y) = I32(obj + OBJ_Y) - random2;
                U8(SPAWNER + OBJ_FACING) = U8(obj + OBJ_FACING);
                I32(SPAWNER + OBJ_AIM_X) = 3;
                I32(SPAWNER + OBJ_AIM_Y) = (ASM0(0x072981 /* rand */) & 3) - 2;
                object_spawn(SPAWNER, 4);
            }
            if (map_attr_at(I32(obj + OBJ_X), I32(obj + OBJ_Y), 1) & 0x20F1) {
                object_spawn(obj, 0);
                U16(obj + OBJ_FLAGS) = 0;
                U16(obj + OBJ_STATE) = 0;
                U16(part1 + OBJ_FLAGS) = 0;
                U8(obj + OBJ_FLAGS) |= 0x40;
            }
        }
    } else if ((uint16_t)spawn_in_view(obj) != 0 && I32(obj + OBJ_SPAWN_X) > I32(CAMERA_X)) {
        int32_t type = I32(obj + OBJ_TYPE);
        I32(PALETTE_TYPE) = type;
        palette_set_band(U16(TYPE_BANDS + type * 4), U16(TYPE_BANDS + 2 + type * 4));
        object_reset(obj, obj, 67, EFFECT_FRAMES + I32(MTLWING_SET) * FRAME_SIZE, 2);
        object_reset(part1, obj, 67, EFFECT_FRAMES + (I32(MTLWING_SET) + 1) * FRAME_SIZE, 0);
        U8(obj + OBJ_FLAGS) |= 0x8A;
        U16(obj + OBJ_STATE) = 0;
        U16(obj + OBJ_WEAPON) = 1;
        U16(obj + OBJ_HITS) = 2;
        U16(obj + OBJ_DAMAGE) = 3;
        U16(obj + OBJ_STEPS) = 0;
        I32(obj + OBJ_AIM_X) = 7;
        I32(obj + OBJ_AIM_Y) = 0;
    }
}

/* his tongue (obj), hanging by it: which way it swings */
void chameleon_tongue(uint32_t obj, uint32_t b, uint32_t c)
{
    int32_t stngboss_set3 = 0, n = 0;

    if (c <= 4) {
        int32_t stngboss_set = I32(STNGBOSS_SET);
        int32_t stngboss_set2 = I32(STNGBOSS_SET);
        switch (c) {
        case 0:
            U32(obj + OBJ_FRAME) = EFFECT_FRAMES + (stngboss_set + 34) * FRAME_SIZE;
            stngboss_set3 = I32(STNGBOSS_SET) + 35;
            break;
        case 1:
            U32(obj + OBJ_FRAME) = EFFECT_FRAMES + (stngboss_set2 + 33) * FRAME_SIZE;
            stngboss_set3 = I32(STNGBOSS_SET) + 36;
            break;
        case 2:
            U32(obj + OBJ_FRAME) = EFFECT_FRAMES + (I32(STNGBOSS_SET) + 32) * FRAME_SIZE;
            stngboss_set3 = I32(STNGBOSS_SET) + 37;
            break;
        case 3:
            U32(obj + OBJ_FRAME) = EFFECT_FRAMES + (stngboss_set2 + 33) * FRAME_SIZE;
            stngboss_set3 = I32(STNGBOSS_SET) + 38;
            break;
        case 4:
            U32(obj + OBJ_FRAME) = EFFECT_FRAMES + (stngboss_set + 34) * FRAME_SIZE;
            stngboss_set3 = I32(STNGBOSS_SET) + 39;
            break;
        }
        U32(b + 0x1D) = EFFECT_FRAMES + stngboss_set3 * FRAME_SIZE;
    }
    object_set_frame(b, U32(b + 0x1D));
    if (U8(obj + OBJ_FACING) & 0x80)
        n = I32(b + 0x49) + I32(U32(obj + OBJ_FRAME) + 0x20);
    else
        n = I32(b + 0x49) - I32(U32(obj + OBJ_FRAME) + 0x20);
    I32(obj + OBJ_X) = n;
    I32(obj + OBJ_Y) = I32(b + 0x4D) - I32(U32(obj + OBJ_FRAME) + 0x24);
    object_set_frame(obj, U32(obj + OBJ_FRAME));
}

/* the tongue's frame */
void chameleon_tongue_frame(uint32_t a, uint32_t other, uint32_t c)
{
    int32_t stngboss_set = 0;

    int32_t steps = U16(other + OBJ_STEPS);
    switch ((uint16_t)steps) {
    case 0:
        stngboss_set = I32(STNGBOSS_SET) + 23;
        break;
    case 1:
        stngboss_set = I32(STNGBOSS_SET) + 9;
        break;
    case 2:
        stngboss_set = I32(STNGBOSS_SET) + 12;
        break;
    default:
        return;
    }
    object_set_frame(other, EFFECT_FRAMES + (stngboss_set + c) * FRAME_SIZE);
}

/* a dart from his tail, at an angle: 0, 30, 45, 60, 90, either side */
void chameleon_dart(uint32_t a, uint32_t b)
{
    int32_t stngboss_set = 0, new = 0;
    uint32_t n = 0;

    I32(SPAWNER + OBJ_X) = I32(b + 0x49);
    I32(SPAWNER + OBJ_Y) = I32(b + 0x4D);
    U8(SPAWNER + OBJ_FACING) = U8(b + 0x7F);
    if ((int32_t)a >= 0)
        n = a;
    else
        n = -a;
    if (n < 45) {
        if (n) {
            if (n != 30)
                goto L1;
            I32(SPAWNER + OBJ_AIM_X) = 3;
            I32(SPAWNER + OBJ_AIM_Y) = 7;
            stngboss_set = I32(STNGBOSS_SET) + 43;
        } else {
            I32(SPAWNER + OBJ_AIM_X) = 0;
            I32(SPAWNER + OBJ_AIM_Y) = 8;
            stngboss_set = I32(STNGBOSS_SET) + 44;
        }
    } else if (n <= 45) {
        I32(SPAWNER + OBJ_AIM_X) = 5;
        I32(SPAWNER + OBJ_AIM_Y) = 5;
        stngboss_set = I32(STNGBOSS_SET) + 42;
    } else {
        if (n < 60)
            goto L1;
        if (n <= 60) {
            I32(SPAWNER + OBJ_AIM_X) = 7;
            I32(SPAWNER + OBJ_AIM_Y) = 3;
            stngboss_set = I32(STNGBOSS_SET) + 41;
        } else {
            if (n != 90)
                goto L1;
            I32(SPAWNER + OBJ_AIM_X) = 8;
            I32(SPAWNER + OBJ_AIM_Y) = 0;
            stngboss_set = I32(STNGBOSS_SET) + 40;
        }
    }
    I32(SPAWNER + OBJ_FRAME) = EFFECT_FRAMES + stngboss_set * FRAME_SIZE;
L1:;
    if ((int32_t)a < 0) {
        U8(SPAWNER + OBJ_FACING) ^= 0x80;
        I32(SPAWNER + OBJ_AIM_X) = -I32(SPAWNER + OBJ_AIM_X);
    }
    if (U8(b + 0x7F) & 0x80) {
        I32(SPAWNER + OBJ_AIM_X) = -I32(SPAWNER + OBJ_AIM_X);
        object_spawn(SPAWNER, 56);
    } else
        object_spawn(SPAWNER, 56);
}

/* boss of stage 8 */
void enemy_4B_sting_chameleon(uint32_t obj)
{
    uint32_t part1 = obj + OBJ_SIZE;
    uint32_t part2 = obj + 2 * OBJ_SIZE;
    int32_t n = 0, n2 = 0, n3 = 0, check_right = 0, check_right2 = 0, stngboss_set = 0, n5 = 0;
    int32_t n6 = 0, stngboss_set2 = 0, n8 = 0, stngboss_set3 = 0, n9 = 0, n10 = 0, stngboss_set4 = 0;
    int32_t stngboss_set5 = 0, n11 = 0, stngboss_set6 = 0, stngboss_set7 = 0, n14 = 0, stngboss_set8 = 0;
    int32_t n16 = 0, n18 = 0, n19 = 0, n20 = 0, stngboss_set9 = 0, n21 = 0, n23 = 0, n24 = 0;
    int32_t stngboss_set10 = 0, stngboss_set11 = 0, n25 = 0;

    if (U8(obj + OBJ_FLAGS) & 0x80) {
        if (I16(obj + OBJ_HITS) > 0) {
            if (U8(obj + OBJ_STATE + 1) & 0x80) {
                e_anim_run(STING_CHAMELEON_SCRIPT, obj);
                int32_t anim_cmd = U16(ANIM_CMD) - 1;
                if ((uint16_t)anim_cmd <= 13) {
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
                        U8(obj + OBJ_FLAGS) |= 8;
                        U8(obj + OBJ_STATE + 1) &= ~0x80;
                        U8(obj + OBJ_STATE) |= 1;
                        U16(obj + OBJ_STEPS) = 0;
                        I32(obj + OBJ_SPEED_X) = -4;
                        I32(obj + OBJ_SPEED_Y) = 0;
                        goto L1;
                    case 2:
                        U8(obj + OBJ_STATE + 1) &= ~0x80;
                        U8(obj + OBJ_STATE) |= 2;
                        U16(obj + OBJ_STEPS) = 0;
                        goto L1;
                    case 3:
                        I32(PLAYER) = 3;
                        n = 2;
                        goto L2;
                    case 4: {
                        int32_t random = ASM0(0x072981 /* rand */) & 0xFF;
                        if (random >= 32) {
                            if (random >= 0x80)
                                n2 = 0x8003;
                            else
                                n2 = 0x8005;
                        } else
                            n2 = 0x8001;
                        anim_call(STING_CHAMELEON_SCRIPT, obj, n2);
                        goto L3;
                    }
                    case 5:
                        U8(obj + OBJ_STATE + 1) &= ~0xC0;
                        U8(obj + OBJ_STATE) |= 4;
                        I32(obj + OBJ_SPEED_X) = 0;
                        I32(obj + OBJ_SPEED_Y) = 0;
                        U16(obj + OBJ_STEPS) = 0;
                        n3 = EFFECT_FRAMES + (I32(STNGBOSS_SET) + 8) * FRAME_SIZE;
                        goto L4;
                    case 6: {
                        U16(obj + OBJ_STATE) &= ~0xC008;
                        U8(obj + OBJ_STATE) |= 8;
                        int32_t random2 = ASM0(0x072981 /* rand */) & 0xFF;
                        int32_t n4 = I32(obj + OBJ_CHECK_LEFT) + I32(obj + OBJ_CHECK_RIGHT);
                        if (random2 >= 0xA0) {
                            if (n4 / 2 > I32(obj + OBJ_X)) {
                                U8(obj + OBJ_FACING) = 0;
                                check_right = I32(obj + OBJ_CHECK_RIGHT) - 64;
                            } else {
                                U8(obj + OBJ_FACING) = 0x80;
                                check_right = I32(obj + OBJ_CHECK_LEFT) + 64;
                            }
                            I32(obj + OBJ_AIM_X) = (check_right - I32(obj + OBJ_X)) / 13;
                            I32(obj + OBJ_SPEED_X) = 0;
                            I32(obj + OBJ_SPEED_Y) = -13;
                        } else {
                            if (n4 / 2 > I32(obj + OBJ_X)) {
                                U8(obj + OBJ_FACING) = 0;
                                check_right2 = I32(obj + OBJ_CHECK_RIGHT) - 32;
                            } else {
                                U8(obj + OBJ_FACING) = 0x80;
                                check_right2 = I32(obj + OBJ_CHECK_LEFT) + 32;
                            }
                            I32(obj + OBJ_AIM_X) = (check_right2 - I32(obj + OBJ_X)) / 15;
                            I32(obj + OBJ_SPEED_X) = 0;
                            I32(obj + OBJ_SPEED_Y) = -15;
                            anim_goto(STING_CHAMELEON_SCRIPT, obj, 0x8004);
                        }
                        stngboss_set = I32(STNGBOSS_SET) + 8;
                        goto L5;
                    }
                    case 7:
                        U16(obj + OBJ_STATE) &= ~0xC010;
                        U8(obj + OBJ_STATE) |= 0x10;
                        if (U8(obj + OBJ_FACING) & 0x80) {
                            U8(obj + OBJ_FACING) = 0;
                            U8(part1 + OBJ_FACING) = 0;
                        } else {
                            U8(obj + OBJ_FACING) = 0x80;
                            U8(part1 + OBJ_FACING) = 0x80;
                        }
                        U8(part1 + OBJ_FLAGS) |= 8;
                        I32(part1 + OBJ_X) = I32(obj + OBJ_X);
                        I32(part1 + OBJ_Y) = I32(obj + OBJ_CHECK_TOP);
                        U16(part1 + OBJ_TIMER) = (uint8_t)(ASM0(0x072981 /* rand */) & 3) + 3;
                        U16(part1 + OBJ_STEPS) = 0;
                        chameleon_tongue(obj, part1, 2);
                        goto L3;
                    case 8:
                        goto L1;
                    case 9: {
                        U16(obj + OBJ_STATE) &= ~0xC020;
                        U8(obj + OBJ_STATE) |= 0x20;
                        U16(obj + OBJ_TIMER) = 0;
                        if (I32(obj + OBJ_CHECK_LEFT) + 0x90 > I32(PLAYER + OBJ_X)) {
                            int32_t check_left = I32(obj + OBJ_CHECK_LEFT);
                            n5 = check_left + (ASM0(0x072981 /* rand */) & 0x1F) + 28;
                        } else {
                            int32_t check_right3 = I32(obj + OBJ_CHECK_RIGHT);
                            n5 = check_right3 - 28 - (ASM0(0x072981 /* rand */) & 0x1F);
                        }
                        int32_t check_top = I32(obj + OBJ_CHECK_TOP);
                        n6 = (ASM0(0x072981 /* rand */) & 0xF) + check_top + 28;
                        break;
                    }
                    case 10:
                        U16(obj + OBJ_STATE) &= ~0xC040;
                        U8(obj + OBJ_STATE) |= 0x40;
                        object_face_player(obj);
                        object_set_frame(obj, EFFECT_FRAMES + (I32(STNGBOSS_SET) + 26) * FRAME_SIZE);
                        U8(part1 + OBJ_FLAGS) |= 8;
                        I32(part1 + OBJ_X) = I32(obj + OBJ_X);
                        I32(part1 + OBJ_Y) = I32(obj + OBJ_Y);
                        U8(part1 + OBJ_FACING) = U8(obj + OBJ_FACING);
                        object_set_frame(part1, EFFECT_FRAMES + (I32(STNGBOSS_SET) + 29) * FRAME_SIZE);
                        U16(part1 + OBJ_TIMER) = (uint8_t)(ASM0(0x072981 /* rand */) & 3) + 1;
                        U16(part1 + OBJ_STEPS) = 0;
                        goto L1;
                    case 11: {
                        U16(obj + OBJ_STATE) &= ~0xE020;
                        U16(obj + OBJ_STATE) |= 0x2020;
                        U16(obj + OBJ_TIMER) = 0;
                        if (I32(obj + OBJ_CHECK_LEFT) + 0x90 > I32(PLAYER + OBJ_X)) {
                            int32_t player_x = I32(PLAYER + OBJ_X);
                            n5 = player_x + (ASM0(0x072981 /* rand */) & 7) + 56;
                        } else {
                            int32_t player_x2 = I32(PLAYER + OBJ_X);
                            n5 = player_x2 - 56 - (ASM0(0x072981 /* rand */) & 7);
                        }
                        int32_t check_bottom = I32(obj + OBJ_CHECK_BOTTOM);
                        n6 = check_bottom - 56 - (ASM0(0x072981 /* rand */) & 0xF);
                        break;
                    }
                    case 12:
                        U16(obj + OBJ_STATE) &= ~0xC080;
                        U8(obj + OBJ_STATE) |= 0x80;
                        object_face_player(obj);
                        U16(obj + OBJ_STEPS) = 0;
                        U16(part1 + OBJ_TIMER) = (uint8_t)(ASM0(0x072981 /* rand */) & 3) + 1;
                        n3 = EFFECT_FRAMES + (I32(STNGBOSS_SET) + 4) * FRAME_SIZE;
                        goto L4;
                    case 13: {
                        int32_t n7 = I32(PLAYER + OBJ_X) - I32(obj + OBJ_X);
                        if (n7 < 0)
                            n7 = -n7;
                        if (n7 >= 64) {
                            U8(obj + OBJ_STATE + 1) |= 0x80;
                            goto L1;
                        }
                        U8(obj + OBJ_STATE + 1) &= ~0xC1;
                        U8(obj + OBJ_STATE + 1) |= 1;
                        object_face_player(obj);
                        U16(obj + OBJ_STEPS) = 0;
                        U16(part1 + OBJ_TIMER) = (uint8_t)(ASM0(0x072981 /* rand */) & 1) + 1;
                        stngboss_set = I32(STNGBOSS_SET) + 15;
                        goto L5;
                    }
                    }
                    object_aim_at(obj, n5, n6, 4);
                    stngboss_set = I32(STNGBOSS_SET) + 3;
L5:;
                    n3 = EFFECT_FRAMES + stngboss_set * FRAME_SIZE;
                    goto L6;
L4:;
L6:;
                    object_set_frame(obj, n3);
                    goto L7;
L3:;
                    goto L1;
L2:;
                    e_music_play(n, 0);
L7:;
                }
            }
L1:;
            if (U8(obj + OBJ_FLAGS) & 0x20 && U16(obj + OBJ_GIVE) == 22 && (U8(obj + OBJ_STATE + 1) & 0x40 || (!(U8(obj + OBJ_STATE) & 0xC) && I32(WEAPON) == 7))) {
                U8(obj + OBJ_STATE + 1) &= ~0x80;
                U16(obj + OBJ_STATE) = 0;
                U8(obj + OBJ_STATE) |= 4;
                U8(part1 + OBJ_FLAGS) &= ~8;
                I32(obj + OBJ_SPEED_X) = 0;
                I32(obj + OBJ_SPEED_Y) = 0;
                U16(obj + OBJ_STEPS) = 0;
                anim_goto(STING_CHAMELEON_SCRIPT, obj, 0x8002);
                object_set_frame(obj, EFFECT_FRAMES + (I32(STNGBOSS_SET) + 8) * FRAME_SIZE);
            }
            I32(PROBE_DY) = -16;
            I32(PROBE_H) = 16;
            I32(PUSH_X) = 0;
            I32(PUSH_Y) = 0;
            if (!(U8(obj + OBJ_STATE) & 1)) {
                if (U8(obj + OBJ_STATE) & 2) {
                    if (I16(obj + OBJ_STEPS) >= 2) {
                        if (I16(obj + OBJ_STEPS) >= 4) {
                            if (I16(obj + OBJ_STEPS) >= 6) {
                                if (I16(obj + OBJ_STEPS) >= 10) {
                                    if (I16(obj + OBJ_STEPS) < 14) {
                                        stngboss_set2 = I32(STNGBOSS_SET) + 19;
                                        goto L8;
                                    }
                                    if (I16(obj + OBJ_STEPS) >= 18) {
                                        if (I16(obj + OBJ_STEPS) < 20)
                                            goto L9;
                                        if (I16(obj + OBJ_STEPS) < 22)
                                            goto L10;
                                        if (I16(obj + OBJ_STEPS) < 26) {
                                            stngboss_set2 = I32(STNGBOSS_SET) + 20;
                                            goto L8;
                                        }
                                        if (I16(obj + OBJ_STEPS) < 30)
                                            goto L10;
                                        if (I16(obj + OBJ_STEPS) < 34) {
                                            stngboss_set2 = I32(STNGBOSS_SET) + 21;
                                            goto L8;
                                        }
                                        if (I16(obj + OBJ_STEPS) < 38)
                                            goto L9;
                                        if (I16(obj + OBJ_STEPS) >= 40) {
                                            if (I16(obj + OBJ_STEPS) >= 42) {
                                                if (I16(obj + OBJ_STEPS) >= 44) {
                                                    if (I16(obj + OBJ_STEPS) < 46)
                                                        goto L11;
                                                    if (I16(obj + OBJ_STEPS) < 48)
                                                        goto L12;
                                                    if (I16(obj + OBJ_STEPS) >= 52) {
                                                        if (I16(obj + OBJ_STEPS) < 54)
                                                            goto L13;
                                                        if (I16(obj + OBJ_STEPS) >= 56) {
                                                            if (I16(obj + OBJ_STEPS) < 58)
                                                                goto L14;
                                                            if (I16(obj + OBJ_STEPS) >= 60) {
                                                                if (I16(obj + OBJ_STEPS) < 62)
                                                                    goto L12;
                                                                if (I16(obj + OBJ_STEPS) >= 64)
                                                                    goto L15;
                                                                n8 = obj;
                                                                goto L16;
                                                            }
                                                        }
                                                        stngboss_set3 = I32(STNGBOSS_SET) + 24;
                                                        goto L17;
                                                    }
                                                    n8 = part1;
L16:;
                                                    object_set_frame(n8, EFFECT_FRAMES + (I32(STNGBOSS_SET) + 16) * FRAME_SIZE);
                                                    U8(part1 + OBJ_FLAGS) &= ~8;
                                                    goto L15;
                                                }
L14:;
                                                stngboss_set3 = I32(STNGBOSS_SET) + 25;
                                                goto L17;
                                            }
L11:;
                                            n9 = I32(STNGBOSS_SET) * FRAME_SIZE + 0x840;
                                            stngboss_set3 = EFFECT_FRAMES;
                                            goto L18;
                                        }
L13:;
                                        object_set_frame(obj, EFFECT_FRAMES + (I32(STNGBOSS_SET) + 22) * FRAME_SIZE);
                                        U8(part1 + OBJ_FLAGS) |= 8;
                                        I32(part1 + OBJ_X) = I32(obj + OBJ_BOXES + 0x10);
                                        I32(part1 + OBJ_Y) = I32(obj + OBJ_BOXES + 0x14);
                                        U8(part1 + OBJ_FACING) = U8(obj + OBJ_FACING);
L12:;
                                        stngboss_set3 = I32(STNGBOSS_SET) + 23;
L17:;
                                        n9 = EFFECT_FRAMES;
                                        stngboss_set3 = stngboss_set3 * FRAME_SIZE;
L18:;
                                        n10 = part1;
                                        stngboss_set3 += n9;
                                        goto L19;
                                    }
                                }
                                stngboss_set2 = I32(STNGBOSS_SET) + 18;
                                goto L8;
                            }
L10:;
                            stngboss_set2 = I32(STNGBOSS_SET) + 17;
                            goto L8;
                        }
L9:;
                        stngboss_set2 = I32(STNGBOSS_SET) + 16;
                    } else
                        stngboss_set2 = I32(STNGBOSS_SET) + 15;
L8:;
                    n10 = obj;
                    stngboss_set3 = EFFECT_FRAMES + stngboss_set2 * FRAME_SIZE;
L19:;
                    object_set_frame(n10, stngboss_set3);
L15:;
                    U16(obj + OBJ_STEPS)++;
                    if (I16(obj + OBJ_STEPS) > 63) {
                        U8(obj + OBJ_STATE + 1) |= 0x80;
                        U8(obj + OBJ_STATE) &= ~2;
                    }
                    int32_t hits = U16(obj + OBJ_HITS);
                    if ((int16_t)hits <= 32) {
                        if ((int16_t)hits >= 32)
                            goto L20;
                        U16(obj + OBJ_HITS)++;
                    } else
                        U16(obj + OBJ_HITS) = 1;
                    e_sound_play(30);
                } else {
                    if (U8(obj + OBJ_STATE) & 4) {
                        U16(LAND_HIT) = ASM(0x035F87 /* layer_render */, obj, 1, 1);
                        I32(obj + OBJ_X) += I32(PUSH_X);
                        I32(obj + OBJ_Y) += I32(PUSH_Y);
                        if (!(U8(LAND_HIT) & 4)) {
                            stngboss_set4 = I32(STNGBOSS_SET) + 8;
                            goto L21;
                        }
                        if (I16(obj + OBJ_STEPS) >= 2) {
                            if (I16(obj + OBJ_STEPS) >= 4) {
                                if (I16(obj + OBJ_STEPS) < 6) {
                                    stngboss_set5 = I32(STNGBOSS_SET) + 17;
                                    goto L22;
                                }
                                if (I16(obj + OBJ_STEPS) >= 8) {
                                    stngboss_set5 = I32(STNGBOSS_SET) + 15;
                                    goto L22;
                                }
                            }
                            stngboss_set5 = I32(STNGBOSS_SET) + 16;
                        } else
                            stngboss_set5 = I32(STNGBOSS_SET) + 15;
L22:;
                        object_set_frame(obj, EFFECT_FRAMES + stngboss_set5 * FRAME_SIZE);
                        U16(obj + OBJ_STEPS)++;
                        if (I16(obj + OBJ_STEPS) <= 9)
                            goto L20;
                        U8(obj + OBJ_STATE + 1) |= 0x80;
                        U8(obj + OBJ_STATE) &= ~4;
                        goto L20;
                    }
                    if (U8(obj + OBJ_STATE) & 8) {
                        I32(PUSH_Y) = 0;
                        I32(PUSH_X) = I32(obj + OBJ_AIM_X);
                        I32(obj + OBJ_SPEED_X) = 0;
                        U16(LAND_HIT) = ASM(0x035F87 /* layer_render */, obj, 1, 1);
                        I32(obj + OBJ_X) += I32(PUSH_X);
                        I32(obj + OBJ_Y) += I32(PUSH_Y);
                        object_set_frame(obj, EFFECT_FRAMES + (I32(STNGBOSS_SET) + 8) * FRAME_SIZE);
                        if (I32(obj + OBJ_SPEED_Y) < 0)
                            goto L20;
                        U8(obj + OBJ_STATE + 1) |= 0x80;
                        U8(obj + OBJ_STATE) &= ~8;
                        goto L20;
                    }
                    if (U8(obj + OBJ_STATE) & 0x10) {
                        U16(part1 + OBJ_STEPS)++;
                        if (I16(part1 + OBJ_STEPS) >= 4) {
                            if (I16(part1 + OBJ_STEPS) >= 8) {
                                if (I16(part1 + OBJ_STEPS) < 12) {
                                    n11 = 0;
                                    goto L23;
                                }
                                if (I16(part1 + OBJ_STEPS) >= 16) {
                                    if (I16(part1 + OBJ_STEPS) < 20)
                                        goto L24;
                                    if (I16(part1 + OBJ_STEPS) >= 24) {
                                        if (I16(part1 + OBJ_STEPS) < 28) {
                                            n11 = 4;
                                            goto L23;
                                        }
                                        if (I16(part1 + OBJ_STEPS) >= 32) {
                                            if (I16(part1 + OBJ_STEPS) < 36)
                                                goto L24;
                                            U16(part1 + OBJ_TIMER)--;
                                            if (I16(part1 + OBJ_TIMER) <= 0) {
                                                U8(obj + OBJ_STATE + 1) |= 0x80;
                                                U8(obj + OBJ_STATE) &= ~0x10;
                                                U8(part1 + OBJ_FLAGS) &= ~8;
                                                object_set_frame(obj, EFFECT_FRAMES + (I32(STNGBOSS_SET) + 4) * FRAME_SIZE);
                                                goto L25;
                                            }
                                            chameleon_tongue(obj, part1, 1);
                                            U16(part1 + OBJ_STEPS) = 4;
                                            goto L25;
                                        }
                                    }
                                    n11 = 3;
                                    goto L23;
                                }
                            }
                            n11 = 1;
                            goto L23;
                        }
L24:;
                        n11 = 2;
L23:;
                        chameleon_tongue(obj, part1, n11);
L25:;
                        if (U8(part1 + OBJ_STEPS) & 3)
                            goto L20;
                        int32_t n12 = (int32_t)ASM0(0x072981 /* rand */) % 17 << 4;
                        I32(SPAWNER + OBJ_X) = n12 + I32(obj + OBJ_CHECK_LEFT) + 16;
                        I32(SPAWNER + OBJ_Y) = I32(obj + OBJ_CHECK_TOP) - 16;
                        U8(SPAWNER + OBJ_FACING) = 0;
                        object_spawn(SPAWNER, 55);
                        I32(SHAKE_TIME) = 4;
                        goto L20;
                    }
                    if (U8(obj + OBJ_STATE) & 0x20) {
                        U16(obj + OBJ_TIMER)++;
                        if (I16(obj + OBJ_TIMER) >= 6) {
                            if (I16(obj + OBJ_TIMER) < 12)
                                goto L26;
                            if (I16(obj + OBJ_TIMER) < 24) {
                                if (!(U8(obj + OBJ_TIMER) & 2)) {
                                    stngboss_set6 = I32(STNGBOSS_SET) + 1;
                                    goto L27;
                                }
                                stngboss_set4 = I32(STNGBOSS_SET) * FRAME_SIZE;
                                goto L28;
                            }
                            if (I16(obj + OBJ_STEPS) > 0) {
                                if (U8(obj + OBJ_TIMER) & 2)
                                    stngboss_set7 = I32(STNGBOSS_SET) * FRAME_SIZE;
                                else
                                    stngboss_set7 = I32(STNGBOSS_SET) * FRAME_SIZE + 88;
                                object_set_frame(obj, EFFECT_FRAMES + stngboss_set7);
                                I32(obj + OBJ_X) += I32(obj + OBJ_AIM_X);
                                I32(obj + OBJ_Y) += I32(obj + OBJ_AIM_Y);
                                object_step(obj);
                                U16(obj + OBJ_STEPS)--;
                                if (I16(obj + OBJ_STEPS) > 0)
                                    goto L20;
                                if (U8(obj + OBJ_STATE + 1) & 0x20) {
                                    int32_t n13 = I32(PLAYER + OBJ_X) - I32(obj + OBJ_X);
                                    if (n13 < 0)
                                        n13 = -n13;
                                    if (n13 > 63) {
                                        if (I32(obj + OBJ_CHECK_LEFT) + 0x90 > I32(PLAYER + OBJ_X)) {
                                            int32_t player_x3 = I32(PLAYER + OBJ_X);
                                            n14 = player_x3 + (ASM0(0x072981 /* rand */) & 0xF) + 48;
                                        } else {
                                            int32_t player_x4 = I32(PLAYER + OBJ_X);
                                            n14 = player_x4 - 48 - (ASM0(0x072981 /* rand */) & 0xF);
                                        }
                                        int32_t check_bottom2 = I32(obj + OBJ_CHECK_BOTTOM);
                                        int32_t n15 = check_bottom2 - 48 - (ASM0(0x072981 /* rand */) & 0xF);
                                        object_aim_at(obj, n14, n15, 4);
                                        goto L20;
                                    }
                                }
                                U16(obj + OBJ_TIMER) = 23;
                                goto L20;
                            }
                            if (I16(obj + OBJ_TIMER) < 30)
                                goto L26;
                            if (I16(obj + OBJ_TIMER) >= 36) {
                                U8(obj + OBJ_STATE + 1) |= 0x80;
                                U16(obj + OBJ_STATE) &= ~0x2020;
                                goto L29;
                            }
                        }
                        stngboss_set4 = I32(STNGBOSS_SET) + 3;
                        goto L21;
                    }
                    if (U8(obj + OBJ_STATE) & 0x40) {
                        U16(part1 + OBJ_STEPS)++;
                        if (I16(part1 + OBJ_STEPS) >= 4) {
                            if (I16(part1 + OBJ_STEPS) >= 6) {
                                if (I16(part1 + OBJ_STEPS) < 10) {
                                    stngboss_set8 = I32(STNGBOSS_SET) + 27;
                                    goto L30;
                                }
                                if (I16(part1 + OBJ_STEPS) >= 12) {
                                    if (I16(part1 + OBJ_STEPS) >= 14) {
                                        if (I16(part1 + OBJ_STEPS) >= 16) {
                                            if (I16(part1 + OBJ_STEPS) < 28) {
                                                U8(obj + OBJ_STATE + 1) |= 0x40;
                                                stngboss_set8 = I32(STNGBOSS_SET) + 31;
                                                goto L30;
                                            }
                                            if (I16(part1 + OBJ_STEPS) >= 32) {
                                                U16(part1 + OBJ_TIMER)--;
                                                if (I16(part1 + OBJ_TIMER) <= 0) {
                                                    U8(obj + OBJ_STATE + 1) |= 0x80;
                                                    U8(obj + OBJ_STATE + 1) &= ~0x40;
                                                    U8(obj + OBJ_STATE) &= ~0x40;
                                                    U8(part1 + OBJ_FLAGS) &= ~8;
                                                    goto L29;
                                                }
                                                U8(obj + OBJ_STATE + 1) &= ~0x40;
                                                object_set_frame(part1, EFFECT_FRAMES + (I32(STNGBOSS_SET) + 29) * FRAME_SIZE);
                                                object_face_player(obj);
                                                U8(part1 + OBJ_FACING) = U8(obj + OBJ_FACING);
                                                U16(part1 + OBJ_STEPS) = 0;
                                                goto L20;
                                            }
                                        }
                                        stngboss_set8 = I32(STNGBOSS_SET) + 30;
                                        goto L30;
                                    }
                                    object_set_frame(part1, EFFECT_FRAMES + (I32(STNGBOSS_SET) + 29) * FRAME_SIZE);
                                    if (U16(part1 + OBJ_STEPS) != 12)
                                        goto L20;
                                    if (I32(PLAYER + OBJ_X) - I32(obj + OBJ_X) >= 0)
                                        n16 = I32(PLAYER + OBJ_X) - I32(obj + OBJ_X);
                                    else
                                        n16 = -(I32(PLAYER + OBJ_X) - I32(obj + OBJ_X));
                                    int32_t n17 = I32(PLAYER + OBJ_Y) - I32(obj + OBJ_Y);
                                    if (n17 < 0)
                                        n17 = -n17;
                                    if (n16 >= 32) {
                                        if (n16 < n17 + n17) {
                                            if (n16 + n16 > n17) {
                                                chameleon_dart(45, part1);
                                                chameleon_dart(30, part1);
                                                n18 = 60;
                                            } else {
                                                chameleon_dart(30, part1);
                                                chameleon_dart(0, part1);
                                                n18 = 45;
                                            }
                                        } else {
                                            chameleon_dart(60, part1);
                                            chameleon_dart(45, part1);
                                            n18 = 90;
                                        }
                                    } else {
                                        chameleon_dart(0, part1);
                                        chameleon_dart(-30, part1);
                                        n18 = 30;
                                    }
                                    chameleon_dart(n18, part1);
                                    goto L31;
                                }
                            }
                            stngboss_set8 = I32(STNGBOSS_SET) + 28;
                        } else
                            stngboss_set8 = I32(STNGBOSS_SET) + 29;
L30:;
                        n19 = part1;
                        stngboss_set4 = EFFECT_FRAMES + stngboss_set8 * FRAME_SIZE;
                        goto L32;
                    }
                    if (U8(obj + OBJ_STATE) & 0x80) {
                        U16(obj + OBJ_STEPS)++;
                        if (I16(obj + OBJ_STEPS) >= 4) {
                            if (I16(obj + OBJ_STEPS) >= 8) {
                                if (I16(obj + OBJ_STEPS) >= 12) {
                                    if (I16(obj + OBJ_STEPS) >= 14) {
                                        if (I16(obj + OBJ_STEPS) >= 16) {
                                            if (I16(obj + OBJ_STEPS) < 18) {
                                                n20 = 2;
                                                goto L33;
                                            }
                                            if (I16(obj + OBJ_STEPS) >= 20) {
                                                if (I16(obj + OBJ_STEPS) < 22)
                                                    goto L34;
                                                if (I16(obj + OBJ_STEPS) < 26) {
                                                    U8(obj + OBJ_STATE + 1) |= 0x40;
                                                    U8(part1 + OBJ_FLAGS) &= ~8;
                                                    stngboss_set9 = I32(STNGBOSS_SET) + 6;
                                                    goto L35;
                                                }
                                                if (I16(obj + OBJ_STEPS) < 30)
                                                    goto L36;
                                                U16(part1 + OBJ_TIMER)--;
                                                if (I16(part1 + OBJ_TIMER) <= 0) {
                                                    U8(obj + OBJ_STATE + 1) |= 0x80;
                                                    U8(obj + OBJ_STATE + 1) &= ~0x40;
                                                    U8(obj + OBJ_STATE) &= ~0x80;
                                                    stngboss_set9 = I32(STNGBOSS_SET) + 4;
                                                    goto L35;
                                                }
                                                object_face_player(obj);
                                                object_set_frame(obj, EFFECT_FRAMES + (I32(STNGBOSS_SET) + 4) * FRAME_SIZE);
                                                U16(obj + OBJ_STEPS) = 0;
                                                goto L37;
                                            }
                                        }
                                        n20 = 1;
                                        goto L33;
                                    }
                                    U8(part1 + OBJ_FLAGS) |= 8;
L34:;
                                    n20 = 0;
L33:;
                                    chameleon_tongue_frame(obj, part1, n20);
                                    goto L37;
                                }
                                U8(obj + OBJ_STATE + 1) &= ~0x40;
                                object_set_frame(obj, EFFECT_FRAMES + (I32(STNGBOSS_SET) + 6) * FRAME_SIZE);
                                I32(part1 + OBJ_X) = I32(obj + OBJ_BOXES + 0x10);
                                I32(part1 + OBJ_Y) = I32(obj + OBJ_BOXES + 0x14);
                                U8(part1 + OBJ_FACING) = U8(obj + OBJ_FACING);
                                if (I32(PLAYER + OBJ_X) - I32(part1 + OBJ_X) >= 0)
                                    n21 = I32(PLAYER + OBJ_X) - I32(part1 + OBJ_X);
                                else
                                    n21 = -(I32(PLAYER + OBJ_X) - I32(part1 + OBJ_X));
                                int32_t n22 = I32(PLAYER + OBJ_Y) - I32(part1 + OBJ_Y);
                                if (n22 < 0)
                                    n22 = -n22;
                                if (n21 < n22 + n22) {
                                    if (n21 + n21 > n22) {
                                        U16(part1 + OBJ_STEPS) = 1;
                                        goto L37;
                                    }
                                    U16(part1 + OBJ_STEPS) = 2;
                                    goto L37;
                                }
                                U16(part1 + OBJ_STEPS) = 0;
                                goto L37;
                            }
L36:;
                            stngboss_set9 = I32(STNGBOSS_SET) + 5;
                        } else {
                            U8(obj + OBJ_STATE + 1) |= 0x40;
                            stngboss_set9 = I32(STNGBOSS_SET) + 4;
                        }
L35:;
                        object_set_frame(obj, EFFECT_FRAMES + stngboss_set9 * FRAME_SIZE);
L37:;
                        if (!(U8(part1 + OBJ_FLAGS) & 8))
                            goto L20;
                        object_hurt_player(part1);
                        object_hurt_player_box(part1);
                    } else {
                        if (!(U8(obj + OBJ_STATE + 1) & 1))
                            goto L20;
                        U16(obj + OBJ_STEPS)++;
                        if (I16(obj + OBJ_STEPS) >= 2) {
                            if (I16(obj + OBJ_STEPS) >= 6) {
                                if (I16(obj + OBJ_STEPS) < 8) {
                                    object_set_frame(obj, EFFECT_FRAMES + (I32(STNGBOSS_SET) + 22) * FRAME_SIZE);
                                    I32(part1 + OBJ_X) = I32(obj + OBJ_BOXES + 0x10);
                                    I32(part1 + OBJ_Y) = I32(obj + OBJ_BOXES + 0x14);
                                    U8(part1 + OBJ_FACING) = U8(obj + OBJ_FACING);
                                    U16(part1 + OBJ_STEPS) = 0;
                                    goto L38;
                                }
                                if (I16(obj + OBJ_STEPS) >= 10) {
                                    if (I16(obj + OBJ_STEPS) >= 12) {
                                        if (I16(obj + OBJ_STEPS) < 14) {
                                            n23 = 2;
                                            goto L39;
                                        }
                                        if (I16(obj + OBJ_STEPS) >= 16) {
                                            if (I16(obj + OBJ_STEPS) < 18)
                                                goto L40;
                                            n24 = EFFECT_FRAMES + (I32(STNGBOSS_SET) + 15) * FRAME_SIZE;
                                            if (I16(obj + OBJ_STEPS) < 20) {
                                                U8(part1 + OBJ_FLAGS) &= ~8;
                                                goto L41;
                                            }
                                            U16(part1 + OBJ_TIMER)--;
                                            if (I16(part1 + OBJ_TIMER) <= 0) {
                                                U8(obj + OBJ_STATE + 1) |= 0x80;
                                                U8(obj + OBJ_STATE + 1) &= ~0x41;
                                                goto L41;
                                            }
                                            object_face_player(obj);
                                            object_set_frame(obj, EFFECT_FRAMES + (I32(STNGBOSS_SET) + 15) * FRAME_SIZE);
                                            U16(obj + OBJ_STEPS) = 0;
                                            goto L38;
                                        }
                                    }
                                    n23 = 1;
                                    goto L39;
                                }
                                U8(part1 + OBJ_FLAGS) |= 8;
L40:;
                                n23 = 0;
L39:;
                                chameleon_tongue_frame(obj, part1, n23);
                                goto L38;
                            }
                            stngboss_set10 = I32(STNGBOSS_SET) + 32;
                        } else
                            stngboss_set10 = I32(STNGBOSS_SET) + 33;
                        n24 = EFFECT_FRAMES + stngboss_set10 * FRAME_SIZE;
L41:;
                        object_set_frame(obj, n24);
L38:;
                        if (!(U8(part1 + OBJ_FLAGS) & 8))
                            goto L20;
                        object_hurt_player(part1);
                        object_hurt_player_box(part1);
                    }
                }
                goto L20;
            }
            U16(obj + OBJ_STEPS)++;
            if (I16(obj + OBJ_STEPS) < 32) {
                if (I16(obj + OBJ_STEPS) > 15)
                    I32(obj + OBJ_Y) += 2;
                stngboss_set4 = EFFECT_FRAMES + (((I16(obj + OBJ_STEPS) >> 1) & 1) + I32(STNGBOSS_SET)) * FRAME_SIZE;
                goto L42;
            }
            if (I16(obj + OBJ_STEPS) >= 36) {
                if (I16(obj + OBJ_STEPS) < 40)
                    goto L26;
                if (I16(obj + OBJ_STEPS) < 44)
                    goto L29;
                U16(LAND_HIT) = ASM(0x035F87 /* layer_render */, obj, 1, 3);
                I32(obj + OBJ_X) += I32(PUSH_X);
                I32(obj + OBJ_Y) += I32(PUSH_Y);
                if (I16(obj + OBJ_STEPS) >= 46) {
                    if (I16(obj + OBJ_STEPS) >= 48)
                        stngboss_set11 = I32(STNGBOSS_SET) + 7;
                    else
                        stngboss_set11 = I32(STNGBOSS_SET) + 6;
                } else
                    stngboss_set11 = I32(STNGBOSS_SET) + 5;
                object_set_frame(obj, EFFECT_FRAMES + stngboss_set11 * FRAME_SIZE);
                if (!(U8(LAND_HIT) & 4))
                    goto L20;
                U16(obj + OBJ_STATE) &= ~0x8001;
                U8(obj + OBJ_STATE + 1) |= 0x80;
                goto L20;
            }
            stngboss_set6 = I32(STNGBOSS_SET) + 2;
L27:;
            stngboss_set6 = stngboss_set6 * FRAME_SIZE;
            stngboss_set4 = EFFECT_FRAMES;
            goto L43;
L26:;
            stngboss_set4 = I32(STNGBOSS_SET) + 2;
            goto L21;
L29:;
            stngboss_set4 = I32(STNGBOSS_SET) + 4;
L21:;
            stngboss_set4 = stngboss_set4 * FRAME_SIZE;
L28:;
            stngboss_set6 = EFFECT_FRAMES;
L43:;
            stngboss_set4 += stngboss_set6;
L42:;
            n19 = obj;
L32:;
            object_set_frame(n19, stngboss_set4);
L31:;
L20:;
            if (I16(obj + OBJ_HITS) <= 32)
                meter_draw(0x12C, 56, I16(obj + OBJ_HITS), 32, BOSS_BAR_FRAME);
            e_object_flash(obj);
            if (U8(obj + OBJ_STATE) & 0x20) {
                U8(obj + OBJ_FLAGS) &= ~2;
                return;
            }
            U8(obj + OBJ_FLAGS) |= 2;
            object_hurt_player(obj);
            return;
        }
        if (!(U8(obj + OBJ_FLAGS) & 0x10)) {
            I32(obj + 0xF) = 0;
            U8(obj + OBJ_FLAGS) |= 0x10;
            U16(part1 + OBJ_FLAGS) = 0;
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
            int32_t random3 = ASM0(0x072981 /* rand */) & 0x7F;
            I32(SPAWNER + OBJ_X) = I32(obj + OBJ_X) + random3 - 64;
            int32_t random4 = ASM0(0x072981 /* rand */) & 0x3F;
            I32(SPAWNER + OBJ_Y) = I32(obj + OBJ_Y) + random4 - 32;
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
                n25 = I32(obj + 0xF) - 64;
            } else
                n25 = 31 - I32(obj + 0xF);
            I32(LIGHT_NEXT) = (n25 >> 1) + 16;
            I32(obj + 0xF)++;
            return;
        }
        I32(LIGHT_NEXT) = 15;
        int32_t i = 0;
        uint32_t part_ = obj;
        while (i < I32(TYPE_SLOTS + I32(obj + OBJ_TYPE) * 4)) {
            U16(part_ + OBJ_FLAGS) = 0;
            U16(part_ + OBJ_STATE) = 0;
            i++;
            part_ += OBJ_SIZE;
        }
        if (I32(STAGE) > 8) {
            I32(I32(STAGE_SCROLL) + 0x1C) = I32(ROOM_RIGHT);
            U16(CAMERA_FREE) = 1;
            U16(CAMERA_FREE_Y) = 1;
            U8(part2 + OBJ_FLAGS) |= 0x10;
            I32(SPRITES_LOADED) = ASM0(I32(STAGE_LOAD_BOSS + I32(STAGE) * 4));
            I32(PLAYER) = 3;
            I32(PLAYER + OBJ_ANIM_STEP) = 0;
            e_music_play(0, 0);
            return;
        }
        U8(STAGES_DONE_HIGH) |= 1;
        I32(PLAYER) = 14;
    } else {
        int32_t player_x5 = I32(PLAYER + OBJ_X);
        if (player_x5 < I32(obj + OBJ_CHECK_LEFT) || player_x5 > I32(obj + OBJ_CHECK_RIGHT))
            return;
        int32_t player_y = I32(PLAYER + OBJ_Y);
        if (player_y < I32(obj + OBJ_CHECK_TOP) || player_y > I32(obj + OBJ_CHECK_BOTTOM) || U16(CAMERA_SLIDING))
            return;
        if (!(U8(STAGES_DONE_HIGH) & 1) || I32(STAGE) > 8) {
            int32_t type2 = I32(obj + OBJ_TYPE);
            I32(PALETTE_TYPE) = type2;
            palette_set_band(U16(TYPE_BANDS + type2 * 4), U16(TYPE_BANDS + 2 + type2 * 4));
            object_reset(obj, obj, 75, EFFECT_FRAMES + I32(STNGBOSS_SET) * FRAME_SIZE, 33);
            U8(obj + OBJ_FLAGS) |= 0x82;
            U16(obj + OBJ_STATE) = 0;
            U8(obj + OBJ_STATE + 1) |= 0x80;
            U16(obj + OBJ_WEAPON) = 6;
            U16(obj + OBJ_DAMAGE) = 4;
            I32(obj + OBJ_SPEED_X) = 0;
            I32(obj + OBJ_SPEED_Y) = 0;
            I32(part1 + OBJ_X) = I32(obj + OBJ_BOXES + 0x10);
            I32(part1 + OBJ_Y) = I32(obj + OBJ_BOXES + 0x14);
            U8(part1 + OBJ_FACING) = 0;
            object_set_frame(part1, EFFECT_FRAMES + (I32(STNGBOSS_SET) + 27) * FRAME_SIZE);
            U8(part1 + OBJ_FACING) = U8(obj + OBJ_FACING);
            U16(part1 + OBJ_STEPS) = 0;
            U16(part1 + OBJ_DAMAGE) = 4;
            U16(CAMERA_FREE) = 0;
            U16(CAMERA_FREE_Y) = 0;
            return;
        }
        if (I32(PLAYER) != 3)
            return;
        U16(obj + OBJ_FLAGS) = 0;
        I32(PLAYER) = 9;
    }
    I32(PLAYER + OBJ_ANIM_STEP) = 0;
}

/* drops of lava */
void enemy_52_lava_drips(uint32_t obj)
{
    uint32_t part1 = obj + OBJ_SIZE;
    int32_t drips_set = 0;

    if ((uint16_t)object_despawn_off(obj, obj) != 0) {
        U8(obj + OBJ_FLAGS) |= 0x40;
        U8(part1 + OBJ_FLAGS) &= ~0x88;
    } else if (U8(obj + OBJ_FLAGS) & 0x80) {
        e_anim_run(LAVA_DRIPS_SCRIPT, obj);
        int32_t anim_cmd = U16(ANIM_CMD);
        switch ((uint16_t)anim_cmd) {
        case 0:
            goto L1;
        case 1:
            if (U8(obj + OBJ_STEPS) & 1)
                drips_set = I32(DRIPS_SET) + 5;
            else
                drips_set = I32(DRIPS_SET) + 1;
            object_set_frame(obj, EFFECT_FRAMES + drips_set * FRAME_SIZE);
            U16(obj + OBJ_STEPS)++;
            if (I16(obj + OBJ_STEPS) <= 20)
                goto L1;
            break;
        case 2:
            object_set_frame(obj, EFFECT_FRAMES + (I16(obj + OBJ_STEPS) / 5 + I32(DRIPS_SET) + 1) * FRAME_SIZE);
            if (U16(obj + OBJ_STEPS) == 15) {
                U8(part1 + OBJ_FLAGS) |= 8;
                I32(part1 + OBJ_X) = I32(obj + OBJ_BOXES + 0x10);
                I32(part1 + OBJ_Y) = I32(obj + OBJ_BOXES + 0x14);
                I32(part1 + OBJ_SPEED_X) = 0;
                I32(part1 + OBJ_SPEED_Y) = 0;
                U16(part1 + OBJ_STEPS) = 0;
                U16(part1 + OBJ_TIMER) = 0;
                object_set_frame(part1, EFFECT_FRAMES + (I32(DRIPS_SET) + 6) * FRAME_SIZE);
            }
            U16(obj + OBJ_STEPS)++;
            if (I16(obj + OBJ_STEPS) < 25)
                goto L1;
            break;
        default:
            goto L1;
        }
        U16(obj + OBJ_STEPS) = 0;
        I32(obj + OBJ_ANIM_STEP)++;
L1:;
        if (U8(part1 + OBJ_FLAGS) & 8) {
            int32_t hit = ASM(0x035F87 /* layer_render */, part1, 1, 1);
            I32(part1 + OBJ_Y) += I32(PUSH_Y);
            object_set_frame(part1, U32(part1 + OBJ_FRAME));
            if (hit & 4) {
                object_set_frame(part1, EFFECT_FRAMES + ((I16(part1 + OBJ_TIMER) >> 2) + I32(DRIPS_SET) + 7) * FRAME_SIZE);
                U16(part1 + OBJ_TIMER)++;
                if (I16(part1 + OBJ_TIMER) > 7) {
                    U8(part1 + OBJ_FLAGS) &= ~8;
                    I32(part1 + OBJ_Y) -= 3;
                    object_spawn(part1, 60);
                }
            }
            object_hurt_player(part1);
        }
        object_hurt_player(obj);
    } else if ((uint16_t)spawn_in_view(obj) != 0) {
        int32_t type = I32(obj + OBJ_TYPE);
        I32(PALETTE_TYPE) = type;
        palette_set_band(U16(TYPE_BANDS + type * 4), U16(TYPE_BANDS + 2 + type * 4));
        object_reset(obj, obj, 82, EFFECT_FRAMES + I32(DRIPS_SET) * FRAME_SIZE, 1);
        U8(obj + OBJ_FLAGS) |= 0x88;
        U16(obj + OBJ_WEAPON) = 1;
        U16(obj + OBJ_DAMAGE) = 2;
        U16(obj + OBJ_STEPS) = 0;
        U8(obj + OBJ_FACING) &= ~0x80;
        U8(obj + OBJ_X) &= 0xF0;
        U8(obj + OBJ_Y) &= 0xF0;
        U16(part1 + OBJ_DAMAGE) = 2;
    }
}

/* hides under its helmet */
void enemy_2D_metall(uint32_t obj)
{
    int32_t ground = 0, n = 0;

    if ((uint16_t)object_despawn_off(obj, obj) != 0)
        U8(obj + OBJ_FLAGS) |= 0x40;
    else if (U8(obj + OBJ_FLAGS) & 0x80) {
        if (I16(obj + OBJ_HITS) <= 0) {
            object_spawn(obj, 0);
            drop_random_item(obj);
            U16(obj + OBJ_FLAGS) = 0;
            U8(obj + OBJ_FLAGS) |= 0x40;
            U16(obj + OBJ_STATE) = 0;
        } else {
            if (U8(obj + OBJ_STATE) & 1) {
                object_set_frame(obj, EFFECT_FRAMES + (I32(HATMAN_SET) + (I16(obj + OBJ_STEPS) >> 2) + 1) * FRAME_SIZE);
                U16(obj + OBJ_STEPS)++;
                if (I16(obj + OBJ_STEPS) <= 7) {
                    if (I16(obj + OBJ_STEPS) > 5)
                        U16(obj + OBJ_WEAPON) = 1;
                } else
                    U8(obj + OBJ_STATE) &= ~1;
            } else if (U8(obj + OBJ_STATE) & 2) {
                U16(obj + OBJ_STEPS)++;
                if (I16(obj + OBJ_STEPS) >= 8) {
                    object_set_frame(obj, EFFECT_FRAMES + I32(HATMAN_SET) * FRAME_SIZE);
                    U8(obj + OBJ_STATE) &= ~2;
                } else {
                    object_set_frame(obj, EFFECT_FRAMES + ((I16(obj + OBJ_STEPS) >> 2) + I32(HATMAN_SET) + 3) * FRAME_SIZE);
                    if (I16(obj + OBJ_STEPS) > 5)
                        U16(obj + OBJ_WEAPON) = 0;
                }
            } else if (U8(obj + OBJ_STATE) & 4) {
                I32(PROBE_DY) = -4;
                I32(PROBE_H) = 4;
                I32(obj + OBJ_SPEED_Y) = 4;
                if (U8(obj + OBJ_FACING) & 0x80) {
                    ground = map_attr_at(I32(obj + OBJ_X) - 16, I32(obj + OBJ_BOTTOM) + 15, 1);
                    I32(PUSH_X) = -1;
                } else {
                    ground = map_attr_at(I32(obj + OBJ_X) + 16, I32(obj + OBJ_BOTTOM) + 15, 1);
                    I32(PUSH_X) = 1;
                }
                if (ground & 0xF1) {
                    ASM(0x035F87 /* layer_render */, obj, 1, 1);
                    I32(obj + OBJ_X) += I32(PUSH_X);
                    I32(obj + OBJ_Y) += I32(PUSH_Y);
                } else
                    U8(obj + OBJ_STATE) &= ~4;
                if ((int8_t)(U8(obj + OBJ_FACING) & 0x80) != (int8_t)(U8(PLAYER + OBJ_FACING) & 0x80) || U8(PLAYER_STATUS) & 0x20)
                    U8(obj + OBJ_STATE) &= ~4;
                object_set_frame(obj, EFFECT_FRAMES + ((I16(obj + OBJ_STEPS) >> 2) + I32(HATMAN_SET) + 5) * FRAME_SIZE);
                U16(obj + OBJ_STEPS)++;
                if (I16(obj + OBJ_STEPS) > 7)
                    U16(obj + OBJ_STEPS) = 0;
            } else {
                e_anim_run(METALL_SCRIPT, obj);
                int32_t anim_cmd = U16(ANIM_CMD) - 1;
                if ((uint16_t)anim_cmd <= 4) {
                    switch ((uint16_t)anim_cmd) {
                    case 0:
                        U8(obj + OBJ_STATE) |= 1;
                        break;
                    case 1:
                        U8(obj + OBJ_STATE) |= 2;
                        break;
                    case 2:
                        U8(obj + OBJ_STATE) |= 4;
                        I32(obj + OBJ_SPEED_X) = 0;
                        break;
                    case 3:
                        object_spawn(obj, 32);
                        goto L1;
                    case 4:
                        if (I32(PLAYER + OBJ_X) <= I32(obj + OBJ_X))
                            U8(obj + OBJ_FACING) = 0x80;
                        else
                            U8(obj + OBJ_FACING) = 0;
                        if ((!(U8(obj + OBJ_FACING) & 0x80) || U8(PLAYER + OBJ_FACING) & 0x80 || I32(obj + OBJ_X) - 80 > I32(PLAYER + OBJ_X)) && (U8(obj + OBJ_FACING) & 0x80 || !(U8(PLAYER + OBJ_FACING) & 0x80) || I32(obj + OBJ_X) + 80 < I32(PLAYER + OBJ_X))) {
                            if (U8(obj + OBJ_FACING) & 0x80 && U8(PLAYER + OBJ_FACING) & 0x80 && !(U8(PLAYER + 0x80) & 0x1F) && !(U8(PLAYER_STATUS) & 0x20) && map_attr_at(I32(obj + OBJ_X) - 16, I32(obj + OBJ_BOTTOM) + 15, 1) & 0xF1)
                                n = 0x8002;
                            else {
                                if (U8(obj + OBJ_FACING) & 0x80 || U8(PLAYER + OBJ_FACING) & 0x80 || U8(PLAYER + 0x80) & 0x1F || U8(PLAYER_STATUS) & 0x20 || !(map_attr_at(I32(obj + OBJ_X) + 16, I32(obj + OBJ_BOTTOM) + 15, 1) & 0xF1))
                                    goto L2;
                                n = 0x8002;
                            }
                        } else {
                            if (U16(obj + OBJ_TIMER))
                                goto L2;
                            n = 0x8001;
                        }
                        anim_call(METALL_SCRIPT, obj, n);
L2:;
                        U16(obj + OBJ_TIMER)++;
                        if (I16(obj + OBJ_TIMER) <= 63)
                            goto L1;
                        U16(obj + OBJ_TIMER) = 0;
                        goto L1;
                    }
                    U16(obj + OBJ_STEPS) = 0;
                }
            }
L1:;
            object_hurt_player(obj);
        }
    } else if ((uint16_t)spawn_in_view(obj) != 0) {
        int32_t type = I32(obj + OBJ_TYPE);
        I32(PALETTE_TYPE) = type;
        palette_set_band(U16(TYPE_BANDS + type * 4), U16(TYPE_BANDS + 2 + type * 4));
        object_reset(obj, obj, 45, EFFECT_FRAMES + I32(HATMAN_SET) * FRAME_SIZE, 2);
        U8(obj + OBJ_FLAGS) |= 0x8A;
        U16(obj + OBJ_WEAPON) = 0;
        U16(obj + OBJ_DAMAGE) = 2;
        U16(obj + OBJ_TIMER) = 0;
        U16(obj + OBJ_STEPS) = 0;
    }
}

/* the mine cart's sound, on and on while it rolls */
void cart_sound_next(uint32_t a)
{
    if (U16(SOUND_EFFECTS_ON) && I32(CART_SAMPLE) < 8 && (I32(PLAYER) == 3 || I32(PLAYER) == 20))
        e_sound_replay(a, 82, 0x496CB);
    else
        I32(CART_SAMPLE) = 8;
}

/* a cart X rides; it runs enemies over */
void enemy_40_mine_cart(uint32_t obj)
{
    uint32_t part1 = obj + OBJ_SIZE;

    I32(PROBE_H) = 10;
    I32(PROBE_DY) = -10;
    int32_t gone = object_despawn_off_x(obj, obj);
    if ((uint16_t)gone != 0) {
        U16(CART_ROLLING) = 0;
        I32(CART_SAMPLE) = 8;
        U8(obj + OBJ_FLAGS) |= 0x40;
    } else {
        if (U8(obj + OBJ_FLAGS) & 0x80) {
            if (I16(obj + OBJ_HITS) <= 0) {
                U16(CART_ROLLING) = gone;
                object_spawn(obj, 0);
                U8(obj + OBJ_FLAGS) &= ~0x88;
                U16(obj + OBJ_STATE) = 0;
                U16(part1 + OBJ_FLAGS) = 0;
                U16(part1 + OBJ_STATE) = 0;
            } else {
                object_save_box(obj);
                object_save_box(part1);
                if (U8(obj + OBJ_STATE) & 1) {
                    I32(PUSH_X) = 0;
                    I32(PUSH_Y) = 0;
                    U16(LAND_HIT) = ASM(0x035F87 /* layer_render */, obj, 1, 1);
                    I32(obj + OBJ_Y) += I32(PUSH_Y);
                    object_set_frame(obj, EFFECT_FRAMES + I32(HANDCAR_SET) * FRAME_SIZE);
                    if (U8(LAND_HIT) & 4)
                        U8(obj + OBJ_STATE) |= 4;
                    if (U8(part1 + OBJ_FLAGS2) & 8) {
                        I32(obj + OBJ_AIM_X) = 1;
                        U8(obj + OBJ_STATE) &= ~3;
                        U8(obj + OBJ_STATE) |= 2;
                    }
                } else {
                    I32(PUSH_X) = I32(obj + OBJ_AIM_X);
                    if (U8(obj + OBJ_STATE) & 4)
                        I32(PUSH_Y) = I32(PROBE_W);
                    else if (U16(obj + OBJ_TIMER) && U16(obj + OBJ_TIMER) != 4)
                        I32(PUSH_Y) = -1;
                    else
                        I32(PUSH_Y) = 0;
                    U16(obj + OBJ_TIMER)++;
                    if (I16(obj + OBJ_TIMER) > 6)
                        U16(obj + OBJ_TIMER) = 0;
                    int32_t hit = ASM(0x035F87 /* layer_render */, obj, 1, 1);
                    U16(LAND_HIT) = hit;
                    if (hit & 4 && (!(U8(obj + OBJ_STATE) & 4) || I32(obj + OBJ_AIM_Y) >= 0 || I32(PUSH_Y) < 0)) {
                        if (U8(LAND_HIT) & 4) {
                            if (!(U8(obj + OBJ_STATE) & 4))
                                object_spawn(obj, 45);
                            U8(obj + OBJ_STATE) |= 4;
                            U16(CART_ROLLING) = 1;
                        }
                    } else {
                        if (U8(LAND_HIT) & 4) {
                            if (I32(obj + OBJ_AIM_Y) >= -3)
                                I32(PUSH_Y) = -3;
                            else
                                I32(PUSH_Y) = -4;
                        } else if (U8(obj + OBJ_STATE) & 4)
                            I32(PUSH_Y) = -1;
                        I32(obj + OBJ_SPEED_Y) = I32(PUSH_Y);
                        U8(obj + OBJ_STATE) &= ~4;
                        U16(CART_ROLLING) = 0;
                    }
                    if (U8(LAND_HIT) & 0x18) {
                        I32(obj + OBJ_SPEED_X) = -I32(obj + OBJ_LAST_SPEED_X);
                        I32(obj + OBJ_AIM_X) = -I32(obj + OBJ_AIM_X);
                    }
                    I32(obj + OBJ_X) += I32(PUSH_X);
                    int32_t push_y = I32(PUSH_Y);
                    I32(obj + OBJ_Y) += push_y;
                    I32(obj + OBJ_AIM_Y) = push_y;
                    object_set_frame(obj, EFFECT_FRAMES + ((I16(obj + OBJ_STEPS) >> 1) + I32(HANDCAR_SET)) * FRAME_SIZE);
                    U16(obj + OBJ_STEPS)++;
                    if (I16(obj + OBJ_STEPS) > 3)
                        U16(obj + OBJ_STEPS) = 0;
                    if (!I32(SHAKE) && U8(part1 + OBJ_FLAGS2) & 8)
                        I32(SHAKE) = 15;
                    if (U8(LAND_HIT_HIGH) & 4)
                        U16(obj + OBJ_HITS) = 0;
                    if (U8(part1 + OBJ_FLAGS2) & 8) {
                        I32(PLAYER + OBJ_SPEED_Y) = I32(PUSH_Y);
                        I32(PLAYER_SPEED_LIMIT) = -10;
                        I32(PLAYER_SPEED_LIMIT + 4) = 10;
                    }
                }
                object_spawn_at(part1, obj, 0, 0, EFFECT_FRAMES + (I32(HANDCAR_SET) + 2) * FRAME_SIZE);
                I32(part1 + OBJ_LAST_SPEED_X) = I32(PUSH_X);
                I32(part1 + OBJ_LAST_SPEED_Y) = I32(PUSH_Y);
                I32(part1 + OBJ_SPEED_X) = I32(PUSH_X);
                I32(part1 + OBJ_SPEED_Y) = I32(PUSH_Y);
                for (int32_t i = 0; (uint16_t)i < I32(ENEMY_COUNT); i++) {
                    if (U8(ENEMIES + OBJ_FLAGS + (uint16_t)i * OBJ_SIZE) & 2) {
                        int32_t n = ENEMIES + (uint16_t)i * OBJ_SIZE;
                        if (n != obj && (uint16_t)hitbox_collide(n, part1) != 0)
                            U16(ENEMIES + OBJ_HITS + (uint16_t)i * OBJ_SIZE) = 0;
                    }
                }
                if (I32(PLAYER + OBJ_BOTTOM) >= I32(part1 + OBJ_BOTTOM) && (I32(WEAPON) != 3 || !(U8(PLAYER_SHOT_FLAGS) & 0x80) || I32(PLAYER_SHOTS) != 15)) {
                    I32(PLAYER + OBJ_LEFT) -= 6;
                    I32(PLAYER + OBJ_RIGHT) += 6;
                    object_hurt_player(part1);
                    I32(PLAYER + OBJ_LEFT) += 6;
                    I32(PLAYER + OBJ_RIGHT) -= 6;
                }
            }
        } else {
            if ((uint16_t)spawn_in_view_x(obj, 0) != 0 || (I32(obj + OBJ_SPAWN_X) < 0x1E0 && I32(PLAYER + OBJ_X) < 0x1E0 && !U16(SCREEN_LIT))) {
                int32_t type = I32(obj + OBJ_TYPE);
                I32(PALETTE_TYPE) = type;
                palette_set_band(U16(TYPE_BANDS + type * 4), U16(TYPE_BANDS + 2 + type * 4));
                object_reset(obj, obj, 64, EFFECT_FRAMES + I32(HANDCAR_SET) * FRAME_SIZE, 1);
                U8(obj + OBJ_FLAGS) |= 0x88;
                U16(obj + OBJ_STATE) = 0;
                U8(obj + OBJ_STATE) |= 1;
                I32(obj + OBJ_SPEED_X) = 0;
                I32(obj + OBJ_SPEED_Y) = 0;
                I32(obj + OBJ_AIM_X) = 0;
                I32(obj + OBJ_AIM_Y) = 0;
                U16(obj + OBJ_STEPS) = 0;
                U16(obj + OBJ_TIMER) = 0;
                U16(obj + OBJ_DAMAGE) = 0;
                object_spawn_at(part1, obj, 0, 0, EFFECT_FRAMES + (I32(HANDCAR_SET) + 2) * FRAME_SIZE);
                I32(part1 + OBJ_TYPE) = I32(obj + OBJ_TYPE);
                U8(part1 + OBJ_FLAGS) |= 9;
                U16(part1 + OBJ_STATE) = 0;
                U16(part1 + OBJ_DAMAGE) = 2;
            }
            U16(CART_ROLLING) = 0;
        }
        if (U16(CART_ROLLING) && I32(CART_SAMPLE) >= 8)
            I32(CART_SAMPLE) = e_sound_play_then(82, 0x496CB);
        else if (!U16(CART_ROLLING) && I32(CART_SAMPLE) < 8)
            I32(CART_SAMPLE) = 8;
    }
}

/* a flying claw that grabs X */
void enemy_22_sky_claw(uint32_t obj)
{
    uint32_t part1 = obj + OBJ_SIZE;
    uint32_t part2 = obj + 2 * OBJ_SIZE;
    int32_t n = 0;

    if (U8(obj + OBJ_FLAGS) & 0x80) {
        if (I16(obj + OBJ_HITS) <= 0) {
            U8(PLAYER_HIT_SIDE) &= ~8;
            object_spawn(obj, 0);
            drop_random_item(obj);
            int32_t i = 0;
            uint32_t part_ = obj;
            while (i < I32(TYPE_SLOTS + I32(obj + OBJ_TYPE) * 4)) {
                U16(part_ + OBJ_FLAGS) = 0;
                U16(part_ + OBJ_STATE) = 0;
                i++;
                part_ += OBJ_SIZE;
            }
            if (I32(STAGE) != 1)
                U8(obj + OBJ_FLAGS) |= 0x40;
        } else {
            if ((uint16_t)spawn_in_view(obj) != 0) {
                int32_t type = I32(obj + OBJ_TYPE);
                I32(PALETTE_TYPE) = type;
                palette_set_band(U16(TYPE_BANDS + type * 4), U16(TYPE_BANDS + 2 + type * 4));
            }
            if (U8(obj + OBJ_STATE) & 0x20) {
                if (I32(obj + OBJ_Y) <= I32(obj + OBJ_CHECK_TOP)) {
                    U8(obj + OBJ_STATE) &= ~0x20;
                    U8(part2 + OBJ_FLAGS2) |= 0x40;
                } else
                    I32(obj + OBJ_Y) -= 2;
                object_set_frame(obj, U32(obj + OBJ_FRAME));
            } else if (U8(obj + OBJ_STATE) & 0x11) {
                I32(obj + OBJ_X) += I32(obj + OBJ_AIM_X);
                int32_t steps = U16(obj + OBJ_STEPS);
                U16(obj + OBJ_STEPS) = steps + 1;
                if (steps & 1)
                    n = -1;
                else
                    n = 1;
                I32(obj + OBJ_Y) += n;
                if (I32(obj + OBJ_X) > I32(obj + OBJ_CHECK_RIGHT) && I32(obj + OBJ_AIM_X) > 0)
                    I32(obj + OBJ_AIM_X) = -3;
                if (I32(obj + OBJ_X) < I32(obj + OBJ_CHECK_LEFT) && I32(obj + OBJ_AIM_X) < 0)
                    I32(obj + OBJ_AIM_X) = 3;
                object_set_frame(obj, EFFECT_FRAMES + I32(SKYCLAW_SET) * FRAME_SIZE);
                if (I32(PLAYER + OBJ_X) - 4 <= I32(obj + OBJ_X) && I32(PLAYER + OBJ_X) + 4 >= I32(obj + OBJ_X) && I32(PLAYER + OBJ_Y) - 32 > I32(obj + OBJ_Y) && U8(obj + OBJ_STATE) & 1 && !(U8(PLAYER_HIT_SIDE) & 8))
                    U8(obj + OBJ_STATE) &= ~1;
                else if (U8(obj + OBJ_STATE) & 0x10 && I16(obj + OBJ_STEPS) > I16(obj + OBJ_TIMER))
                    U8(obj + OBJ_STATE) &= ~0x10;
                if (U8(obj + OBJ_STATE) & 1)
                    object_hurt_player(obj);
            } else {
                int32_t n2 = EFFECT_FRAMES + I32(SKYCLAW_SET) * FRAME_SIZE;
                if (U8(obj + OBJ_STATE) & 2) {
                    I32(obj + OBJ_Y) += 4;
                    object_set_frame(obj, n2);
                    if (I32(obj + OBJ_Y) > I32(obj + OBJ_CHECK_BOTTOM) || I32(obj + OBJ_BOXES + 0x14) >= I32(PLAYER + OBJ_Y))
                        U8(obj + OBJ_STATE) &= ~2;
                } else if (U8(obj + OBJ_STATE) & 4) {
                    I32(obj + OBJ_Y) -= 2;
                    object_set_frame(obj, n2);
                    U16(obj + OBJ_STEPS)++;
                    if (U16(obj + OBJ_STEPS) == 2)
                        U32(part2 + OBJ_FRAME) = EFFECT_FRAMES + (I32(SKYCLAW_SET) + 4) * FRAME_SIZE;
                    if (I32(obj + OBJ_Y) <= I32(obj + OBJ_CHECK_TOP))
                        U8(obj + OBJ_STATE) &= ~4;
                } else {
                    e_anim_run(SKY_CLAW_SCRIPT, obj);
                    int32_t anim_cmd = U16(ANIM_CMD) - 1;
                    if ((uint16_t)anim_cmd <= 5) {
                        int32_t skyclaw_set = I32(SKYCLAW_SET);
                        switch ((uint16_t)anim_cmd) {
                        case 0:
                            U8(obj + OBJ_STATE) |= 1;
                            U16(obj + OBJ_STEPS) = 0;
                            break;
                        case 1:
                            U8(obj + OBJ_STATE) |= 2;
                            U32(part2 + OBJ_FRAME) = EFFECT_FRAMES + (I32(SKYCLAW_SET) + 5) * FRAME_SIZE;
                            goto L1;
                        case 2: {
                            int32_t n3 = I32(obj + OBJ_BOXES + 0x14);
                            if (n3 >= I32(PLAYER + OBJ_TOP) && n3 <= I32(PLAYER + OBJ_BOTTOM)) {
                                int32_t n4 = I32(obj + OBJ_BOXES + 0x10);
                                if (n4 >= I32(PLAYER + OBJ_LEFT) && n4 <= I32(PLAYER + OBJ_RIGHT) && !(U8(PLAYER_HIT_SIDE) & 8)) {
                                    U8(PLAYER_HIT_SIDE) |= 8;
                                    U8(obj + OBJ_STATE) |= 8;
                                }
                            }
                            U8(obj + OBJ_STATE) |= 4;
                            U32(part2 + OBJ_FRAME) = EFFECT_FRAMES + (I32(SKYCLAW_SET) + 6) * FRAME_SIZE;
                            U16(obj + OBJ_STEPS) = 0;
                            goto L1;
                        }
                        case 3:
                            if (!(U8(obj + OBJ_STATE) & 8)) {
                                anim_goto(SKY_CLAW_SCRIPT, obj, 0x8000);
                                goto L1;
                            }
                            U8(obj + OBJ_STATE) |= 0x10;
                            U16(obj + OBJ_STEPS) = 0;
                            U16(obj + OBJ_TIMER) = 50;
                            break;
                        case 4:
                            if (U8(PLAYER_HIT_SIDE) & 8)
                                object_hurt_player(obj);
                            U16(obj + OBJ_HITS) = 0;
                            goto L1;
                        case 5:
                            U8(obj + OBJ_STATE) |= 0x20;
                            goto L1;
                        }
                        U32(part2 + OBJ_FRAME) = EFFECT_FRAMES + (skyclaw_set + 4) * FRAME_SIZE;
                    }
                }
            }
L1:;
            object_spawn_at(part1, obj, 0, 0, EFFECT_FRAMES + ((I16(part1 + OBJ_STEPS) >> 1) + I32(SKYCLAW_SET) + 1) * FRAME_SIZE);
            object_spawn_at(part2, obj, 0, 0, U32(part2 + OBJ_FRAME));
            U16(part1 + OBJ_STEPS)++;
            if (I16(part1 + OBJ_STEPS) > 5)
                U16(part1 + OBJ_STEPS) = 0;
            if (U8(obj + OBJ_STATE) & 8) {
                I32(PLAYER + OBJ_X) = I32(obj + OBJ_BOXES + 0x10);
                I32(PLAYER + OBJ_Y) = I32(obj + OBJ_BOXES + 0x14);
                U16(PLAYER + OBJ_STEPS) = 2;
                U8(PLAYER + 0x81) = 0;
                U8(PLAYER + 0x80) &= 0xC0;
                U8(PLAYER + 0x80) |= 0x10;
                I32(PLAYER + OBJ_SPEED_Y) = 0;
            }
        }
    } else if ((uint16_t)spawn_in_view(obj) != 0 || I32(STAGE) == 1) {
        int32_t type2 = I32(obj + OBJ_TYPE);
        I32(PALETTE_TYPE) = type2;
        palette_set_band(U16(TYPE_BANDS + type2 * 4), U16(TYPE_BANDS + 2 + type2 * 4));
        object_reset(obj, obj, 34, EFFECT_FRAMES + I32(SKYCLAW_SET) * FRAME_SIZE, 2);
        object_reset(part1, obj, 34, EFFECT_FRAMES + (I32(SKYCLAW_SET) + 1) * FRAME_SIZE, 0);
        object_reset(part2, obj, 34, EFFECT_FRAMES + (I32(SKYCLAW_SET) + 4) * FRAME_SIZE, 0);
        U8(obj + OBJ_FLAGS) |= 0x8A;
        U8(part1 + OBJ_FLAGS) |= 8;
        U8(part2 + OBJ_FLAGS) |= 8;
        U8(part2 + OBJ_FACING) = 0;
        I32(obj + OBJ_AIM_X) = 3;
        U16(obj + OBJ_WEAPON) = 3;
        U16(obj + OBJ_DAMAGE) = 2;
        I32(obj + OBJ_ANIM_STEP) = 0;
    }
}

/* the belt's blocks in the map, for the way it runs */
void belt_draw(uint32_t obj)
{
    int32_t check_bottom = 0, got = 0;

    if (I32(BELT_LEFT)) {
        check_bottom = I32(obj + OBJ_CHECK_BOTTOM) + 96;
        map_copy_area(I32(obj + OBJ_CHECK_LEFT), check_bottom, 25, 1, I32(obj + OBJ_CHECK_LEFT), I32(obj + OBJ_CHECK_BOTTOM) + 16, 1);
    } else {
        check_bottom = I32(obj + OBJ_CHECK_BOTTOM) + 80;
        map_copy_area(I32(obj + OBJ_CHECK_LEFT), check_bottom, 25, 1, I32(obj + OBJ_CHECK_LEFT), I32(obj + OBJ_CHECK_BOTTOM) + 16, 1);
    }
}

/* the belt runs the other way */
void belt_turn(uint32_t a)
{
    U8(BELT_LEFT) ^= 1;
    belt_draw(a);
    I32(BELT_TIME) = 0;
}

/* every 100 frames, half the time */
void belt_maybe_turn(uint32_t a)
{
    I32(BELT_TIME)++;
    if (I32(BELT_TIME) >= 0x64) {
        if (ASM0(0x072981 /* rand */) & 1)
            belt_turn(a);
        I32(BELT_TIME) = 0;
    }
}

/* whether he faces against the way the belt runs */
uint32_t mammoth_against_belt(uint32_t obj)
{
    if (!(U8(obj + OBJ_FACING) & 0x80)) {
        if (!I32(BELT_LEFT))
            return 0;
        return 1;
    }
    if (!I32(BELT_LEFT))
        return 1;
    return 0;
}

/* whether he faces the wall he's nearer to */
uint32_t mammoth_should_turn(uint32_t obj)
{
    int32_t n3 = 0;

    int32_t n = I32(obj + OBJ_X) - I32(obj + OBJ_CHECK_LEFT);
    if (n < 0)
        n = -n;
    int32_t n2 = I32(obj + OBJ_X) - I32(obj + OBJ_CHECK_RIGHT);
    if (n2 < 0)
        n2 = -n2;
    if (n >= n2) {
        n3 = 0x80;
        return (int8_t)(U8(obj + OBJ_FACING) & 0x80) != n3;
    }
    n3 = 0;
    return (int8_t)(U8(obj + OBJ_FACING) & 0x80) != n3;
}

/* boss of stage 4 */
void enemy_53_flame_mammoth(uint32_t obj)
{
    uint32_t part1 = obj + OBJ_SIZE;
    uint32_t part4 = obj + 4 * OBJ_SIZE;
    int32_t n = 0, n2 = 0, n3 = 0, n4 = 0, n7 = 0, flamboss_set2 = 0, n8 = 0, flamboss_set3 = 0;
    int32_t n9 = 0, flamboss_set5 = 0, n10 = 0, flamboss_set6 = 0, n11 = 0, flamboss_set8 = 0;
    int32_t flamboss_set9 = 0, n14 = 0;

    I32(PROBE_DY) = -32;
    I32(PROBE_H) = 32;
    if (U8(obj + OBJ_FLAGS) & 0x80) {
        if (I16(obj + OBJ_HITS) <= 0) {
            if (U8(obj + OBJ_FLAGS) & 0x10) {
                if (I32(obj + 0xF) < 96) {
                    int32_t random = ASM0(0x072981 /* rand */) & 0x7F;
                    I32(SPAWNER + OBJ_X) = I32(obj + OBJ_X) + random - 64;
                    int32_t random2 = ASM0(0x072981 /* rand */) & 0x3F;
                    I32(SPAWNER + OBJ_Y) = I32(obj + OBJ_Y) + random2 - 32;
                    object_spawn(SPAWNER, 0);
                    if (I32(obj + 0xF) >= 32) {
                        if (I32(obj + 0xF) == 48) {
                            U8(obj + OBJ_FLAGS) &= ~8;
                            U8(part1 + OBJ_FLAGS) &= ~8;
                            goto L1;
                        }
                        if (I32(obj + 0xF) < 64)
                            goto L1;
                        n = I32(obj + 0xF) - 64;
                    } else
                        n = 31 - I32(obj + 0xF);
                    I32(LIGHT_NEXT) = (n >> 1) + 16;
L1:;
                    I32(obj + 0xF)++;
                    goto L2;
                }
                I32(LIGHT_NEXT) = 15;
                int32_t i = 0;
                uint32_t part_ = obj;
                while (i < I32(TYPE_SLOTS + I32(obj + OBJ_TYPE) * 4)) {
                    U16(part_ + OBJ_FLAGS) = 0;
                    U16(part_ + OBJ_STATE) = 0;
                    i++;
                    part_ += OBJ_SIZE;
                }
                if (I32(STAGE) <= 8) {
                    U8(STAGES_DONE) |= 0x10;
                    I32(PLAYER) = 14;
                    I32(PLAYER + OBJ_ANIM_STEP) = 0;
                    goto L2;
                }
                I32(I32(STAGE_SCROLL) + 0x1C) = I32(ROOM_RIGHT);
                U16(CAMERA_FREE) = 1;
                U16(CAMERA_FREE_Y) = 1;
                U8(part4 + OBJ_FLAGS) |= 0x10;
                I32(SPRITES_LOADED) = ASM0(I32(STAGE_LOAD_BOSS + I32(STAGE) * 4));
                I32(PLAYER) = 3;
                I32(PLAYER + OBJ_ANIM_STEP) = 0;
                e_music_play(0, 0);
            } else {
                I32(obj + 0xF) = 0;
                U8(obj + OBJ_FLAGS) |= 0x10;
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
            I32(PUSH_X) = 0;
            I32(PUSH_Y) = 0;
            if (U8(obj + OBJ_STATE + 1) & 0x80) {
                e_anim_run(FLAME_MAMMOTH_SCRIPT, obj);
                int32_t anim_cmd = U16(ANIM_CMD) - 1;
                if ((uint16_t)anim_cmd <= 10) {
                    int32_t flamboss_set = I32(FLAMBOSS_SET);
                    switch ((uint16_t)anim_cmd) {
                    case 0:
                        if (I32(PLAYER) != 3)
                            goto L3;
                        I32(PLAYER) = 18;
                        I32(PLAYER + OBJ_ANIM_STEP) = 0;
                        U16(X_POSED) = 0;
                        I32(obj + OBJ_ANIM_STEP)++;
                        n2 = 1;
                        goto L4;
                    case 1:
                        if (I32(I32(STAGE_SCROLL) + 0x1C) - 0x140 > I32(CAMERA_X))
                            goto L3;
                        I32(PLAYER) = 13;
                        U16(CAMERA_FREE) = 0;
                        I32(obj + OBJ_ANIM_STEP)++;
                        goto L3;
                    case 2:
                        U16(obj + OBJ_STATE) &= ~0x8002;
                        U8(obj + OBJ_STATE) |= 2;
                        break;
                    case 3:
                        I32(PLAYER) = 3;
                        U8(obj + OBJ_STATE + 1) |= 0x10;
                        U16(obj + OBJ_STEPS) = 20;
                        U16(X_POSED) = 0;
                        U16(CAMERA_FREE) = 1;
                        n2 = 2;
                        goto L4;
                    case 4: {
                        U32(obj + OBJ_FRAME) = EFFECT_FRAMES + (I32(FLAMBOSS_SET) + 3) * FRAME_SIZE;
                        U32(part1 + OBJ_FRAME) = EFFECT_FRAMES + (flamboss_set + 15) * FRAME_SIZE;
                        if (mammoth_against_belt(obj))
                            belt_maybe_turn(obj);
                        if (I16(obj + OBJ_STEPS) <= 29) {
                            if (I32(BELT_LEFT))
                                n3 = -1;
                            else
                                n3 = 1;
                            I32(obj + OBJ_SPEED_X) = n3;
                            int32_t hit = ASM(0x035F87 /* layer_render */, obj, 1, 1);
                            U16(LAND_HIT) = hit;
                            I32(obj + OBJ_X) += I32(PUSH_X);
                            I32(obj + OBJ_Y) += I32(PUSH_Y);
                            if (hit & 0x18)
                                belt_turn(obj);
                            object_face_player(obj);
                            U16(obj + OBJ_STEPS)++;
                            goto L3;
                        }
                        if (U8(obj + OBJ_FACING) & 0x80)
                            n4 = -1;
                        else
                            n4 = 1;
                        int32_t n5 = I32(obj + OBJ_X) + n4 * 60;
                        int32_t random3 = ASM0(0x072981 /* rand */) & 0xFF;
                        if (I32(obj + OBJ_CHECK_RIGHT) - 32 >= n5 && I32(obj + OBJ_CHECK_LEFT) + 32 <= n5) {
                            int32_t n6 = I32(PLAYER + OBJ_X) - I32(obj + OBJ_X);
                            if (n6 < 0)
                                n6 = -n6;
                            if (n6 <= 0xB4 && random3 >= 48) {
                                if (random3 < 0x90) {
                                    U16(obj + OBJ_TIMER) = 0;
                                    n7 = 0x8005;
                                    goto L5;
                                }
                                if (random3 < 0xE0 && I32(OIL_COUNT) < 4) {
                                    U16(obj + OBJ_TIMER) = 0;
                                    n7 = 0x8007;
                                    goto L5;
                                }
                                if (random3 < 0xF0 && !(U8(obj + OBJ_STATE + 1) & 0x10)) {
                                    n7 = 0x8003;
                                    goto L5;
                                }
                                U16(LAND_HIT) = ASM(0x035F87 /* layer_render */, obj, 1, 1);
                                I32(obj + OBJ_X) += I32(PUSH_X);
                                I32(obj + OBJ_Y) += I32(PUSH_Y);
                                U16(obj + OBJ_STEPS) = 20;
                                goto L3;
                            }
                        }
                        U8(obj + OBJ_STATE + 1) &= ~0x10;
                        I32(obj + OBJ_SPEED_Y) = -14;
                        U16(obj + OBJ_TIMER) = U16(PLAYER + OBJ_X) - U16(obj + OBJ_X);
                        U16(obj + OBJ_STEPS) = 0;
                        n7 = 0x8001;
L5:;
                        anim_call(FLAME_MAMMOTH_SCRIPT, obj, n7);
                        goto L3;
                    }
                    case 5:
                        U16(obj + OBJ_STATE) &= ~0x8004;
                        U8(obj + OBJ_STATE) |= 4;
                        I32(obj + OBJ_SPEED_X) = (I32(PLAYER + OBJ_X) - I32(obj + OBJ_X)) / 25;
                        I32(obj + OBJ_SPEED_Y) = -12;
                        break;
                    case 6:
                        U16(obj + OBJ_STATE) &= ~0x8008;
                        U8(obj + OBJ_STATE) |= 8;
                        break;
                    case 7:
                        U16(obj + OBJ_STATE) &= ~0x8010;
                        U8(obj + OBJ_STATE) |= 0x10;
                        U16(obj + OBJ_STEPS) = 0;
                        e_sound_play(96);
                        goto L3;
                    case 8:
                        U16(obj + OBJ_STATE) &= ~0x8020;
                        U8(obj + OBJ_STATE) |= 0x20;
                        U16(obj + OBJ_STEPS) = 0;
                        U16(obj + OBJ_TIMER) = (uint8_t)(ASM0(0x072981 /* rand */) & 3) + 1;
                        goto L3;
                    case 9:
                        U16(obj + OBJ_STATE) &= ~0x8040;
                        U8(obj + OBJ_STATE) |= 0x40;
                        break;
                    case 10:
                        U16(obj + OBJ_STATE) &= ~0x8080;
                        U8(obj + OBJ_STATE) |= 0x80;
                        U16(obj + OBJ_STEPS) = 0;
                        U32(obj + OBJ_FRAME) = EFFECT_FRAMES + I32(FLAMBOSS_SET) * FRAME_SIZE;
                        U32(part1 + OBJ_FRAME) = EFFECT_FRAMES + (flamboss_set + 15) * FRAME_SIZE;
                        goto L3;
                    }
                    U16(obj + OBJ_STEPS) = 0;
                    goto L3;
L4:;
                    e_music_play(n2, 0);
                }
            }
L3:;
            I32(PUSH_X) = 0;
            I32(PUSH_Y) = 0;
            if (U8(obj + OBJ_STATE) & 2) {
                if (I16(obj + OBJ_STEPS) >= 4) {
                    if (I16(obj + OBJ_STEPS) < 8) {
                        U32(part1 + OBJ_FRAME) = EFFECT_FRAMES + (I32(FLAMBOSS_SET) + 19) * FRAME_SIZE;
                        goto L6;
                    }
                    if (I16(obj + OBJ_STEPS) >= 12) {
                        if (I16(obj + OBJ_STEPS) >= 14) {
                            if (I16(obj + OBJ_STEPS) >= 18)
                                goto L6;
                            flamboss_set2 = I32(FLAMBOSS_SET) + 17;
                        } else {
                            U32(obj + OBJ_FRAME) = EFFECT_FRAMES + (I32(FLAMBOSS_SET) + 12) * FRAME_SIZE;
                            flamboss_set2 = I32(FLAMBOSS_SET) + 16;
                        }
                    } else
                        flamboss_set2 = I32(FLAMBOSS_SET) + 21;
                } else {
                    U32(obj + OBJ_FRAME) = EFFECT_FRAMES + (I32(FLAMBOSS_SET) + 6) * FRAME_SIZE;
                    flamboss_set2 = I32(FLAMBOSS_SET) + 15;
                }
                U32(part1 + OBJ_FRAME) = EFFECT_FRAMES + flamboss_set2 * FRAME_SIZE;
L6:;
                U16(obj + OBJ_STEPS)++;
                if (I16(obj + OBJ_STEPS) > 63) {
                    U8(obj + OBJ_STATE + 1) |= 0x80;
                    U8(obj + OBJ_STATE) &= ~2;
                }
                int32_t hits = U16(obj + OBJ_HITS);
                if ((int16_t)hits <= 32) {
                    if ((int16_t)hits >= 32)
                        goto L7;
                    U16(obj + OBJ_HITS)++;
                    n8 = 30;
                } else {
                    U16(obj + OBJ_HITS) = 1;
                    n8 = 30;
                }
            } else {
                if (U8(obj + OBJ_STATE) & 4) {
                    ASM(0x035F87 /* layer_render */, obj, 1, 1);
                    I32(obj + OBJ_X) += I32(PUSH_X);
                    I32(obj + OBJ_Y) += I32(PUSH_Y);
                    if (I16(obj + OBJ_STEPS) >= 4) {
                        if (I16(obj + OBJ_STEPS) >= 8) {
                            U8(obj + OBJ_STATE + 1) |= 0x80;
                            U8(obj + OBJ_STATE) &= ~4;
                            goto L7;
                        }
                        U32(obj + OBJ_FRAME) = EFFECT_FRAMES + (I32(FLAMBOSS_SET) + 3) * FRAME_SIZE;
                        flamboss_set3 = I32(FLAMBOSS_SET) + 15;
                    } else {
                        U32(obj + OBJ_FRAME) = EFFECT_FRAMES + (I32(FLAMBOSS_SET) + 6) * FRAME_SIZE;
                        flamboss_set3 = I32(FLAMBOSS_SET) + 14;
                    }
                    U32(part1 + OBJ_FRAME) = EFFECT_FRAMES + flamboss_set3 * FRAME_SIZE;
                    U16(obj + OBJ_STEPS)++;
                    goto L7;
                }
                if (!(U8(obj + OBJ_STATE) & 8)) {
                    if (!(U8(obj + OBJ_STATE) & 0x10)) {
                        if (U8(obj + OBJ_STATE) & 0x20) {
                            int32_t hit3 = ASM(0x035F87 /* layer_render */, obj, 1, 1);
                            U16(LAND_HIT) = hit3;
                            I32(obj + OBJ_X) += I32(PUSH_X);
                            I32(obj + OBJ_Y) += I32(PUSH_Y);
                            if (hit3 & 0x18 && mammoth_should_turn(obj)) {
                                U8(obj + OBJ_STATE + 1) |= 0x80;
                                U8(obj + OBJ_STATE) &= ~0x20;
                                U16(obj + OBJ_STEPS) = 0;
                                goto L8;
                            }
                            U16(obj + OBJ_STEPS)++;
                            if (I16(obj + OBJ_STEPS) >= 17) {
                                U8(obj + OBJ_STATE + 1) |= 0x80;
                                U8(obj + OBJ_STATE) &= ~0x20;
                                goto L9;
                            }
                            n9 = I32(FLAMBOSS_SET) * FRAME_SIZE + 0x1B8;
                        } else {
                            if (!(U8(obj + OBJ_STATE) & 0x40)) {
                                if (!(U8(obj + OBJ_STATE) & 0x80))
                                    goto L7;
                                U16(LAND_HIT) = ASM(0x035F87 /* layer_render */, obj, 1, 1);
                                I32(obj + OBJ_X) += I32(PUSH_X);
                                I32(obj + OBJ_Y) += I32(PUSH_Y);
                                U16(obj + OBJ_STEPS)++;
                                int32_t flamboss_set4 = I32(FLAMBOSS_SET);
                                if (I16(obj + OBJ_STEPS) < 4) {
                                    U32(obj + OBJ_FRAME) = EFFECT_FRAMES + I32(FLAMBOSS_SET) * FRAME_SIZE;
                                    flamboss_set5 = flamboss_set4 * FRAME_SIZE + 0x528;
                                    goto L10;
                                }
                                if (I16(obj + OBJ_STEPS) >= 7) {
                                    if (I16(obj + OBJ_STEPS) < 10) {
                                        flamboss_set5 = I32(FLAMBOSS_SET) + 19;
                                        goto L11;
                                    }
                                    if (I16(obj + OBJ_STEPS) < 13) {
                                        flamboss_set5 = I32(FLAMBOSS_SET) + 20;
                                        goto L11;
                                    }
                                    if (I16(obj + OBJ_STEPS) < 16) {
                                        U32(obj + OBJ_FRAME) = EFFECT_FRAMES + (I32(FLAMBOSS_SET) + 2) * FRAME_SIZE;
                                        U32(part1 + OBJ_FRAME) = EFFECT_FRAMES + (I32(FLAMBOSS_SET) + 21) * FRAME_SIZE;
                                        if (U16(obj + OBJ_STEPS) != 13)
                                            goto L7;
                                        object_set_frame(obj, U32(obj + OBJ_FRAME));
                                        U8(part1 + OBJ_FACING) = U8(obj + OBJ_FACING);
                                        I32(part1 + OBJ_X) = I32(obj + OBJ_BOXES + 0x10);
                                        I32(part1 + OBJ_Y) = I32(obj + OBJ_BOXES + 0x14);
                                        object_set_frame(part1, U32(part1 + OBJ_FRAME));
                                        I32(SPAWNER + OBJ_X) = I32(part1 + OBJ_BOXES + 0x10);
                                        I32(SPAWNER + OBJ_Y) = I32(part1 + OBJ_BOXES + 0x14);
                                        U8(SPAWNER + OBJ_FACING) = 0;
                                        I32(SPAWNER + OBJ_AIM_Y) = -10;
                                        if (I32(PLAYER + OBJ_X) <= I32(obj + OBJ_X))
                                            n10 = -4;
                                        else
                                            n10 = 4;
                                        I32(SPAWNER + OBJ_AIM_X) = n10;
                                        object_spawn(SPAWNER, 65);
                                        I32(OIL_COUNT)++;
                                        goto L7;
                                    }
                                    if (I16(obj + OBJ_STEPS) < 22) {
                                        flamboss_set5 = I32(FLAMBOSS_SET) + 26;
                                        goto L11;
                                    }
                                    if (I16(obj + OBJ_STEPS) < 25) {
                                        flamboss_set5 = flamboss_set4 * FRAME_SIZE + 0x528;
                                        goto L10;
                                    }
                                    if (I16(obj + OBJ_STEPS) >= 27) {
                                        U8(obj + OBJ_STATE + 1) |= 0x80;
                                        U8(obj + OBJ_STATE) &= ~0x80;
                                        goto L9;
                                    }
                                    flamboss_set6 = I32(FLAMBOSS_SET) + 3;
                                } else
                                    flamboss_set6 = I32(FLAMBOSS_SET) + 1;
                                U32(obj + OBJ_FRAME) = EFFECT_FRAMES + flamboss_set6 * FRAME_SIZE;
                                goto L7;
                            }
                            int32_t hit4 = ASM(0x035F87 /* layer_render */, obj, 1, 1);
                            U16(LAND_HIT) = hit4;
                            I32(obj + OBJ_X) += I32(PUSH_X);
                            I32(obj + OBJ_Y) += I32(PUSH_Y);
                            if (hit4 & 0x18 && mammoth_should_turn(obj)) {
                                U8(obj + OBJ_STATE + 1) |= 0x80;
                                U8(obj + OBJ_STATE) &= ~0x40;
                                U16(obj + OBJ_STEPS) = 0;
                                goto L8;
                            }
                            U16(obj + OBJ_STEPS)++;
                            if (I16(obj + OBJ_STEPS) < 4) {
                                U32(obj + OBJ_FRAME) = EFFECT_FRAMES + (I32(FLAMBOSS_SET) + 4) * FRAME_SIZE;
                                U32(part1 + OBJ_FRAME) = EFFECT_FRAMES + (I32(FLAMBOSS_SET) + 23) * FRAME_SIZE;
                                if (U16(obj + OBJ_STEPS) != 1)
                                    goto L7;
                                object_set_frame(obj, U32(obj + OBJ_FRAME));
                                U8(part1 + OBJ_FACING) = U8(obj + OBJ_FACING);
                                I32(part1 + OBJ_X) = I32(obj + OBJ_BOXES + 0x10);
                                I32(part1 + OBJ_Y) = I32(obj + OBJ_BOXES + 0x14);
                                object_set_frame(part1, U32(part1 + OBJ_FRAME));
                                I32(SPAWNER + OBJ_X) = I32(obj + OBJ_BOXES + 0x18);
                                I32(SPAWNER + OBJ_Y) = I32(obj + OBJ_BOXES + 0x1C);
                                U8(SPAWNER + OBJ_FACING) = 0;
                                if (U8(obj + OBJ_FACING) & 0x80)
                                    n11 = -3;
                                else
                                    n11 = 3;
                                I32(SPAWNER + OBJ_AIM_X) = n11;
                                int32_t n12 = I32(PLAYER + OBJ_X) - I32(obj + OBJ_X);
                                if (n12 < 0)
                                    n12 = -n12;
                                I32(SPAWNER + OBJ_AIM_Y) = n12 / 24;
                                if (!(n12 / 24))
                                    I32(SPAWNER + OBJ_AIM_Y)++;
                                object_spawn(SPAWNER, 64);
                                goto L7;
                            }
                            int32_t flamboss_set7 = I32(FLAMBOSS_SET);
                            if (I16(obj + OBJ_STEPS) < 6) {
                                U32(obj + OBJ_FRAME) = EFFECT_FRAMES + (flamboss_set7 + 5) * FRAME_SIZE;
                                flamboss_set5 = I32(FLAMBOSS_SET) + 22;
                                goto L11;
                            }
                            if (I16(obj + OBJ_STEPS) >= 24) {
                                U8(obj + OBJ_STATE + 1) |= 0x80;
                                U8(obj + OBJ_STATE) &= ~0x40;
                                U16(obj + OBJ_STEPS) = 0;
                                U16(obj + OBJ_TIMER)--;
                                if (I16(obj + OBJ_TIMER) >= 1)
                                    goto L7;
                                I32(obj + OBJ_ANIM_STEP)++;
                                goto L7;
                            }
                            n9 = flamboss_set7 * FRAME_SIZE + 0x1B8;
                        }
                        U32(obj + OBJ_FRAME) = EFFECT_FRAMES + n9;
                        flamboss_set5 = I32(FLAMBOSS_SET) + 21;
                        goto L11;
L8:;
                        anim_goto(FLAME_MAMMOTH_SCRIPT, obj, 0x8000);
                        goto L7;
L11:;
                        flamboss_set5 = flamboss_set5 * FRAME_SIZE;
L10:;
                        U32(part1 + OBJ_FRAME) = EFFECT_FRAMES + flamboss_set5;
                        goto L7;
                    }
                    ASM(0x035F87 /* layer_render */, obj, 1, 1);
                    I32(obj + OBJ_X) += I32(PUSH_X);
                    I32(obj + OBJ_Y) += I32(PUSH_Y);
                    if (I16(obj + OBJ_STEPS) >= 4) {
                        if (I16(obj + OBJ_STEPS) >= 8) {
                            if (I16(obj + OBJ_STEPS) >= 12) {
                                if (I16(obj + OBJ_STEPS) >= 14) {
                                    if (I16(obj + OBJ_STEPS) >= 18)
                                        goto L12;
                                    flamboss_set8 = I32(FLAMBOSS_SET) + 17;
                                } else {
                                    U32(obj + OBJ_FRAME) = EFFECT_FRAMES + (I32(FLAMBOSS_SET) + 12) * FRAME_SIZE;
                                    flamboss_set8 = I32(FLAMBOSS_SET) + 16;
                                }
                            } else
                                flamboss_set8 = I32(FLAMBOSS_SET) + 21;
                        } else
                            flamboss_set8 = I32(FLAMBOSS_SET) + 19;
                    } else {
                        U32(obj + OBJ_FRAME) = EFFECT_FRAMES + (I32(FLAMBOSS_SET) + 6) * FRAME_SIZE;
                        flamboss_set8 = I32(FLAMBOSS_SET) + 15;
                    }
                    U32(part1 + OBJ_FRAME) = EFFECT_FRAMES + flamboss_set8 * FRAME_SIZE;
L12:;
                    U16(obj + OBJ_STEPS)++;
                    if (I16(obj + OBJ_STEPS) <= 25)
                        goto L7;
                    U16(obj + OBJ_STATE) &= ~0x9010;
                    U8(obj + OBJ_STATE + 1) |= 0x90;
L9:;
                    U16(obj + OBJ_STEPS) = 0;
                    goto L7;
                }
                U16(LAND_HIT) = ASM(0x035F87 /* layer_render */, obj, 1, 1);
                I32(obj + OBJ_X) += I32(PUSH_X);
                I32(obj + OBJ_Y) += I32(PUSH_Y);
                if (I32(obj + OBJ_SPEED_Y) <= 0)
                    flamboss_set9 = I32(FLAMBOSS_SET) + 9;
                else
                    flamboss_set9 = I32(FLAMBOSS_SET) + 10;
                U32(obj + OBJ_FRAME) = EFFECT_FRAMES + flamboss_set9 * FRAME_SIZE;
                U32(part1 + OBJ_FRAME) = EFFECT_FRAMES + (I32(FLAMBOSS_SET) + 13) * FRAME_SIZE;
                if (!(U8(LAND_HIT) & 4))
                    goto L7;
                U16(obj + OBJ_STATE) &= ~0x8808;
                U8(obj + OBJ_STATE + 1) |= 0x88;
                U16(obj + OBJ_STEPS) = 0;
                I32(SHAKE) = 35;
                n8 = 95;
            }
            e_sound_play(n8);
L7:;
            if (I16(obj + OBJ_HITS) <= 32)
                meter_draw(0x12C, 56, I16(obj + OBJ_HITS), 32, BOSS_BAR_FRAME);
            e_object_flash(obj);
            object_hurt_player(obj);
        }
    } else {
        int32_t player_x = I32(PLAYER + OBJ_X);
        if (player_x >= I32(obj + OBJ_CHECK_LEFT) && player_x <= I32(obj + OBJ_CHECK_RIGHT)) {
            int32_t player_y = I32(PLAYER + OBJ_Y);
            if (player_y >= I32(obj + OBJ_CHECK_TOP) && player_y <= I32(obj + OBJ_CHECK_BOTTOM) && !U16(CAMERA_SLIDING)) {
                if (U8(STAGES_DONE) & 0x10 && I32(STAGE) <= 8) {
                    if (I32(PLAYER) == 3) {
                        U16(obj + OBJ_FLAGS) = 0;
                        I32(PLAYER) = 9;
                        I32(PLAYER + OBJ_ANIM_STEP) = 0;
                        return;
                    }
                } else {
                    int32_t type2 = I32(obj + OBJ_TYPE);
                    I32(PALETTE_TYPE) = type2;
                    palette_set_band(U16(TYPE_BANDS + type2 * 4), U16(TYPE_BANDS + 2 + type2 * 4));
                    int32_t palette_type = I32(PALETTE_TYPE);
                    palette_set_band(U16(TYPE_BANDS + palette_type * 4) + 1, U16(TYPE_BANDS + 2 + palette_type * 4) + 1);
                    object_reset(obj, obj, 83, EFFECT_FRAMES + (I32(FLAMBOSS_SET) + 3) * FRAME_SIZE, 33);
                    U8(obj + OBJ_FLAGS) |= 0x8A;
                    U16(obj + OBJ_STATE) = 0;
                    U8(obj + OBJ_STATE + 1) |= 0x80;
                    U16(obj + OBJ_WEAPON) = 8;
                    U16(obj + OBJ_DAMAGE) = 4;
                    U8(part1 + OBJ_FLAGS) |= 8;
                    U32(part1 + OBJ_FRAME) = EFFECT_FRAMES + (I32(FLAMBOSS_SET) + 14) * FRAME_SIZE;
                    I32(ARENA_LEFT) = I32(obj + OBJ_CHECK_LEFT) + 24;
                    I32(ARENA_RIGHT) = I32(obj + OBJ_CHECK_RIGHT) - 24;
                    for (int32_t n13 = 0; n13 != 32; n13 += 8) {
                        I32(OIL + n13) = 0;
                        I32(OIL_RIGHT + n13) = 0;
                    }
                    I32(BELT_TIME) = 0;
                    I32(BELT_LEFT) = 0;
                    U16(X_POSED) = 0;
                    int32_t check_right = I32(obj + OBJ_CHECK_RIGHT);
                    I32(I32(STAGE_SCROLL) + 0x1C) = ((check_right + 31) & ~0xFF) | (uint8_t)((check_right + 31) & 0xF0);
                    U16(CAMERA_FREE) = 1;
                    U16(CAMERA_FREE_Y) = 0;
                }
            }
        }
    }
L2:;
    object_set_frame(obj, U32(obj + OBJ_FRAME));
    U8(part1 + OBJ_FACING) = U8(obj + OBJ_FACING);
    I32(part1 + OBJ_X) = I32(obj + OBJ_BOXES + 0x10);
    I32(part1 + OBJ_Y) = I32(obj + OBJ_BOXES + 0x14);
    object_set_frame(part1, U32(part1 + OBJ_FRAME));
    if (U8(obj + OBJ_STATE + 1) & 8) {
        if (I32(SHAKE)) {
            if (U8(obj + OBJ_STATE + 1) & 0x40) {
                I32(PUSH_Y) = I32(PLAYER + OBJ_SPEED_Y);
                if (!(U8(obj + OBJ_STATE + 1) & 0x20)) {
                    if (U8(PLAYER + OBJ_FACING) & 0x80)
                        n14 = 1;
                    else
                        n14 = -1;
                    I32(PUSH_X) = n14;
                }
                int32_t hit6 = ASM(0x035F87 /* layer_render */, PLAYER, 1, 0);
                U16(LAND_HIT) = hit6;
                I32(PLAYER + OBJ_X) += I32(PUSH_X);
                if (hit6 & 4 && !(U8(obj + OBJ_STATE + 1) & 0x20)) {
                    I32(PLAYER + OBJ_SPEED_Y) = -4;
                    U8(obj + OBJ_STATE + 1) |= 0x20;
                }
                object_set_frame(PLAYER, I32(PLAYER + OBJ_FRAME));
            } else if (I32(PLAYER) != 18 && !(U8(PLAYER_STATUS) & 0x20) && !(U8(PLAYER + 0x80) & 0x1F) && I32(SHAKE) > 18) {
                U8(obj + OBJ_STATE + 1) |= 0x40;
                U8(obj + OBJ_STATE + 1) &= ~0x20;
                I32(PLAYER) = 18;
                I32(PLAYER + OBJ_SPEED_X) = 0;
                I32(PLAYER + OBJ_SPEED_Y) = -6;
                I32(PLAYER + OBJ_Y) -= 12;
                object_set_frame(PLAYER, X_FRAME_75);
                U16(X_POSED) = 1;
            }
        } else {
            if (U8(obj + OBJ_STATE + 1) & 0x40) {
                U8(obj + OBJ_STATE + 1) &= ~0x60;
                I32(PLAYER) = 3;
                I32(PLAYER + OBJ_FRAME) = X_FRAMES;
                I32(PLAYER + OBJ_SPEED_X) = 0;
                I32(PLAYER + OBJ_SPEED_Y) = 0;
                U16(X_POSED) = 0;
            }
            U8(obj + OBJ_STATE + 1) &= ~8;
        }
        object_set_frame(PLAYER, I32(PLAYER + OBJ_FRAME));
    }
}

/* a flying platform with a Flamer on it */
void enemy_24_burner_platform(uint32_t obj)
{
    uint32_t part1 = obj + OBJ_SIZE;
    uint32_t part2 = obj + 2 * OBJ_SIZE;
    uint32_t part3 = obj + 3 * OBJ_SIZE;
    uint32_t part4 = obj + 4 * OBJ_SIZE;
    int32_t n2 = 0, n3 = 0;

    if (U8(part1 + OBJ_FLAGS) & 0x80) {
        if (U8(obj + OBJ_STATE + 1) & 0x80 && (uint16_t)spawn_in_view_x(obj, 0) != 0) {
            int32_t type = I32(obj + OBJ_TYPE);
            I32(PALETTE_TYPE) = type;
            palette_set_band(U16(TYPE_BANDS + type * 4), U16(TYPE_BANDS + 2 + type * 4));
            if (U8(part4 + OBJ_FLAGS) & 0x40) {
                int32_t type2 = I32(part4 + OBJ_TYPE);
                I32(PALETTE_TYPE) = type2;
                palette_set_band(U16(TYPE_BANDS + type2 * 4), U16(TYPE_BANDS + 2 + type2 * 4));
            }
            U8(obj + OBJ_STATE + 1) &= ~0x80;
        }
        if ((uint16_t)object_despawn_off_x(obj, 0) != 0)
            U8(obj + OBJ_STATE + 1) |= 0x80;
        object_save_box(part1);
        int32_t n = EFFECT_FRAMES + I32(PLATFRM1_SET) * FRAME_SIZE;
        if (U8(part1 + OBJ_STATE) & 1) {
            I32(part1 + OBJ_Y) -= 2;
            object_set_frame(part1, n);
            if (I16(part1 + OBJ_STEPS) >= 6) {
                I32(part2 + OBJ_X) = I32(part1 + OBJ_BOXES + 0x18);
                n2 = I32(part1 + OBJ_BOXES + 0x1C);
            } else {
                I32(part2 + OBJ_X) = I32(part1 + OBJ_BOXES + 0x10);
                n2 = I32(part1 + OBJ_BOXES + 0x14);
            }
            I32(part2 + OBJ_Y) = n2;
            U8(part2 + OBJ_FLAGS) |= 8;
            object_set_frame(part2, EFFECT_FRAMES + (I32(PLATFRM1_SET) + 1) * FRAME_SIZE);
            object_spawn_at(part3, part1, 0, 0, EFFECT_FRAMES + (I32(PLATFRM1_SET) + (I16(part1 + OBJ_STEPS) % 6 >> 1) + 2) * FRAME_SIZE);
            U8(part3 + OBJ_FLAGS) |= 8;
            U16(part1 + OBJ_STEPS)++;
            if (I16(part1 + OBJ_STEPS) > 11)
                U16(part1 + OBJ_STEPS) = 0;
            if (I32(part1 + OBJ_Y) >= I32(obj + OBJ_CHECK_TOP))
                goto L1;
            U8(part1 + OBJ_STATE) &= ~1;
        } else {
            if (!(U8(part1 + OBJ_STATE) & 2)) {
                e_anim_run(BURNER_PLATFORM_SCRIPT, obj);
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
                    goto L2;
                case 3:
                    if (U8(part1 + OBJ_STATE) & 4)
                        goto L1;
                    I32(obj + OBJ_ANIM_STEP)++;
                    goto L1;
                case 4:
                    n3 = 0;
                    goto L3;
                case 5: case 7: case 9: case 11:
                    goto L4;
                case 6:
                    goto L5;
                case 8:
                    goto L6;
                case 10:
                    n3 = 0;
                    goto L7;
                case 12:
                    goto L8;
                case 13: case 15:
                    goto L9;
                case 14:
                    goto L10;
                }
                U16(part1 + OBJ_STEPS) = 0;
L2:;
                U16(obj + OBJ_STEPS) = 0;
                goto L1;
            }
            I32(part1 + OBJ_Y) += 2;
            object_set_frame(part1, n);
            I32(part2 + OBJ_X) = I32(part1 + OBJ_BOXES + 0x10);
            I32(part2 + OBJ_Y) = I32(part1 + OBJ_BOXES + 0x14);
            U8(part2 + OBJ_FLAGS) |= 8;
            object_set_frame(part2, EFFECT_FRAMES + (I32(PLATFRM1_SET) + 1) * FRAME_SIZE);
            object_spawn_at(part3, part1, 0, 0, EFFECT_FRAMES + (I32(PLATFRM1_SET) + (2 - (I16(part1 + OBJ_STEPS) % 6 >> 1)) + 2) * FRAME_SIZE);
            U8(part3 + OBJ_FLAGS) |= 8;
            U16(part1 + OBJ_STEPS)++;
            if (I16(part1 + OBJ_STEPS) > 11)
                U16(part1 + OBJ_STEPS) = 0;
            if (I32(part1 + OBJ_Y) <= I32(obj + OBJ_CHECK_BOTTOM))
                goto L1;
            U8(part1 + OBJ_STATE) &= ~2;
        }
        U8(obj + OBJ_FLAGS) &= ~8;
        U8(part2 + OBJ_FLAGS) &= ~8;
        U8(part3 + OBJ_FLAGS) &= ~8;
L1:;
        n3 = EFFECT_FRAMES + (I32(PLATFRM1_SET) + 6) * FRAME_SIZE;
        if (U8(part1 + OBJ_STATE) & 1) {
            int32_t steps = U16(obj + OBJ_STEPS);
            U16(obj + OBJ_STEPS) = steps + 1;
            if ((uint16_t)steps > 3)
                goto L11;
            switch ((uint16_t)steps) {
            case 0:
                goto L3;
            case 1: case 3: case 5: case 7:
                goto L4;
            case 2:
                break;
            case 4:
                goto L6;
            case 6:
                goto L7;
            case 8:
                goto L8;
            case 9: case 11:
                goto L9;
            case 10:
                goto L10;
            }
        } else if (U8(part1 + OBJ_STATE) & 2) {
            int32_t steps2 = U16(obj + OBJ_STEPS);
            U16(obj + OBJ_STEPS) = steps2 + 1;
            if ((uint16_t)steps2 > 3)
                goto L11;
            switch ((uint16_t)steps2) {
            case 0:
                goto L6;
            case 1: case 3:
                goto L4;
            case 2:
                goto L7;
            case 4:
                goto L8;
            case 5: case 7:
                goto L9;
            case 6:
                goto L10;
            }
        } else {
            if (!(U8(part1 + OBJ_STATE) & 4))
                goto L12;
            int32_t steps3 = U16(obj + OBJ_STEPS);
            U16(obj + OBJ_STEPS) = steps3 + 1;
            if ((uint16_t)steps3 > 3)
                goto L13;
            switch ((uint16_t)steps3) {
            case 0:
                goto L8;
            case 1: case 3:
                goto L9;
            case 2:
                goto L10;
            }
        }
L5:;
        n3 = EFFECT_FRAMES + (I32(PLATFRM1_SET) + 7) * FRAME_SIZE;
        goto L14;
L3:;
L14:;
        object_spawn_at(obj, part1, 0, 0, n3);
        U8(obj + OBJ_FLAGS) |= 8;
        goto L11;
L7:;
        goto L15;
L4:;
        U8(obj + OBJ_FLAGS) &= ~8;
        goto L11;
L6:;
        n3 = EFFECT_FRAMES + (I32(PLATFRM1_SET) + 5) * FRAME_SIZE;
L15:;
        object_spawn_at(obj, part1, 0, 0, n3);
        U8(obj + OBJ_FLAGS) |= 8;
L11:;
        if (I16(obj + OBJ_STEPS) <= 3)
            goto L12;
        U16(obj + OBJ_STEPS) = 0;
        goto L12;
L10:;
        int32_t platfrm1_set = I32(PLATFRM1_SET) + 9;
        goto L16;
L9:;
        U8(obj + OBJ_FLAGS) &= ~8;
        goto L13;
L8:;
        platfrm1_set = I32(PLATFRM1_SET) + 8;
L16:;
        object_spawn_at(obj, part1, 0, 0, EFFECT_FRAMES + platfrm1_set * FRAME_SIZE);
        U8(obj + OBJ_FLAGS) |= 8;
L13:;
        if (I16(obj + OBJ_STEPS) > 3)
            U8(part1 + OBJ_STATE) &= ~4;
L12:;
        I32(part4 + OBJ_X) = I32(part1 + OBJ_X);
        I32(part4 + OBJ_Y) = I32(part1 + OBJ_Y);
        object_set_frame(part4, U32(part4 + OBJ_FRAME));
    } else {
        int32_t type3 = I32(obj + OBJ_TYPE);
        I32(PALETTE_TYPE) = type3;
        palette_set_band(U16(TYPE_BANDS + type3 * 4), U16(TYPE_BANDS + 2 + type3 * 4));
        object_reset(obj, obj, 36, EFFECT_FRAMES + (I32(PLATFRM1_SET) + 5) * FRAME_SIZE, 0);
        object_reset(part1, obj, 36, EFFECT_FRAMES + I32(PLATFRM1_SET) * FRAME_SIZE, 0);
        object_reset(part2, obj, 36, EFFECT_FRAMES + (I32(PLATFRM1_SET) + 1) * FRAME_SIZE, 0);
        object_reset(part3, obj, 36, EFFECT_FRAMES + (I32(PLATFRM1_SET) + 2) * FRAME_SIZE, 0);
        object_reset(part4, obj, 37, EFFECT_FRAMES + I32(BURNER_SET) * FRAME_SIZE, 6);
        U8(part1 + OBJ_FLAGS) |= 0x89;
        U16(part1 + OBJ_WEAPON) = 5;
        U8(part4 + OBJ_FLAGS) |= 0x40;
        U8(obj + OBJ_STATE + 1) |= 0x80;
        if (I32(obj + OBJ_SPAWN_Y) < I32(obj + OBJ_CHECK_BOTTOM))
            anim_goto(BURNER_PLATFORM_SCRIPT, obj, 0x8001);
    }
}

/* a fire jet on a platform (0x24) */
#define FRAME 0x10
void enemy_25_flamer(uint32_t obj)
{
    uint32_t part1 = obj + OBJ_SIZE;
    uint32_t at = LOCALS(FRAME);
    memset(M + at, 0, FRAME);

    int32_t n = part1;
    int32_t n2 = 0;
    for (;;) {
        I32(at + n2) = n;
        if (n2 + 4 == 16)
            break;
        n += OBJ_SIZE;
        n2 += 4;
    }
    if (U8(obj + OBJ_FLAGS) & 0x80) {
        if (I16(obj + OBJ_HITS) <= 0) {
            object_spawn(obj, 0);
            int32_t i = 0;
            uint32_t part_ = obj;
            while (i < I32(TYPE_SLOTS + I32(obj + OBJ_TYPE) * 4)) {
                U16(part_ + OBJ_FLAGS) = 0;
                U16(part_ + OBJ_STATE) = 0;
                i++;
                part_ += OBJ_SIZE;
            }
        } else {
            if (U8(obj + OBJ_STATE) & 1) {
                int32_t steps = U16(obj + OBJ_STEPS);
                U16(obj + OBJ_STEPS) = steps + 1;
                object_set_frame(obj, EFFECT_FRAMES + (I32(BURNER_SET) + ((int16_t)steps >> 2)) * FRAME_SIZE);
                if (I16(obj + OBJ_STEPS) > 15)
                    U16(obj + OBJ_STEPS) = 0;
                int32_t n3 = 0;
                int32_t n4 = 0;
                for (;;) {
                    uint32_t part_n2 = U32(at + n3);
                    if (I32(obj + OBJ_X) - n4 < I32(part_n2 + OBJ_X))
                        I32(part_n2 + OBJ_X)--;
                    I32(I32(at + n3) + OBJ_Y) = I32(obj + OBJ_Y);
                    uint32_t part_n3 = U32(at + n3);
                    int32_t steps2 = U16(part_n3 + OBJ_STEPS);
                    U16(part_n3 + OBJ_STEPS) = steps2 + 1;
                    object_set_frame(I32(at + n3), EFFECT_FRAMES + (I32(BURNER_SET) + ((int16_t)steps2 >> 2) + 4) * FRAME_SIZE);
                    uint32_t part_n4 = U32(at + n3);
                    if (I16(part_n4 + OBJ_STEPS) > 11)
                        U16(part_n4 + OBJ_STEPS) = 0;
                    object_hurt_player(I32(at + n3));
                    if (n3 + 4 == 16)
                        break;
                    n3 += 4;
                    n4 += 16;
                }
                int32_t timer = U16(obj + OBJ_TIMER);
                U16(obj + OBJ_TIMER) = timer - 1;
                if ((uint16_t)timer == 0) {
                    U8(obj + OBJ_STATE) &= ~3;
                    U8(obj + OBJ_STATE) |= 2;
                    for (int32_t n5 = 0; n5 != 16; n5 += 4)
                        U16(I32(at + n5) + OBJ_STEPS) = 0;
                }
            } else if (U8(obj + OBJ_STATE) & 2) {
                for (int32_t n6 = 0; n6 != 16; n6 += 4) {
                    uint32_t part_n5 = U32(at + n6);
                    int32_t steps3 = U16(part_n5 + OBJ_STEPS);
                    U16(part_n5 + OBJ_STEPS) = steps3 + 1;
                    object_set_frame(I32(at + n6), EFFECT_FRAMES + (I32(BURNER_SET) + ((int16_t)steps3 >> 2) + 7) * FRAME_SIZE);
                    if (I16(I32(at + n6) + OBJ_STEPS) > 11) {
                        U8(obj + OBJ_STATE) &= ~2;
                        uint32_t part_n6 = U32(at + n6);
                        U8(part_n6 + OBJ_FLAGS) &= ~8;
                    }
                }
            } else {
                e_anim_run(FLAMER_SCRIPT, obj);
                int32_t anim_cmd = U16(ANIM_CMD);
                switch ((uint16_t)anim_cmd) {
                case 0:
                    break;
                case 1:
                    object_set_frame(obj, EFFECT_FRAMES + I32(BURNER_SET) * FRAME_SIZE);
                    if (I32(obj + OBJ_X) - 80 < I32(PLAYER + OBJ_RIGHT) && I32(PLAYER + OBJ_LEFT) < I32(obj + OBJ_X) && I32(PLAYER + OBJ_BOTTOM) > I32(obj + OBJ_TOP) && I32(PLAYER + OBJ_TOP) < I32(obj + OBJ_BOTTOM))
                        I32(obj + OBJ_ANIM_STEP)++;
                    break;
                case 2: {
                    U8(obj + OBJ_STATE) |= 1;
                    U16(obj + OBJ_STEPS) = 0;
                    U16(obj + OBJ_TIMER) = 0x96;
                    for (int32_t n7 = 0; n7 != 16; n7 += 4) {
                        I32(I32(at + n7) + OBJ_X) = I32(obj + OBJ_X);
                        I32(I32(at + n7) + OBJ_Y) = I32(obj + OBJ_Y);
                        U8(I32(at + n7) + OBJ_FACING) = U8(obj + OBJ_FACING);
                        U16(I32(at + n7) + OBJ_STEPS) = 0;
                        object_set_frame(I32(at + n7), EFFECT_FRAMES + (I32(BURNER_SET) + 4) * FRAME_SIZE);
                        uint32_t part_n7 = U32(at + n7);
                        U8(part_n7 + OBJ_FLAGS) |= 8;
                    }
                    break;
                }
                }
            }
            object_hurt_player(obj);
        }
    } else {
        int32_t type = I32(obj + OBJ_TYPE);
        I32(PALETTE_TYPE) = type;
        palette_set_band(U16(TYPE_BANDS + type * 4), U16(TYPE_BANDS + 2 + type * 4));
        U8(obj + OBJ_FLAGS) |= 0x8A;
        U16(obj + OBJ_WEAPON) = 1;
        U16(obj + OBJ_HITS) = 6;
        U16(obj + OBJ_DAMAGE) = 3;
        for (int32_t n8 = 0; n8 != 16; n8 += 4)
            U16(I32(at + n8) + OBJ_DAMAGE) = 2;
    }
    FREE(FRAME);
}
#undef FRAME

/* a digging bird */
#define FRAME 0x8
void enemy_32_mad_pecker(uint32_t obj)
{
    uint32_t part1 = obj + OBJ_SIZE;
    uint32_t part2 = obj + 2 * OBJ_SIZE;
    uint32_t at = LOCALS(FRAME);
    memset(M + at, 0, FRAME);
    int32_t check_left = 0, x_ = 0, n = 0, n2 = 0;

    I32(at) = part1;
    I32(at + 0x4) = part2;
    if ((uint16_t)object_despawn_off(obj, 0) != 0) {
        U8(obj + OBJ_FLAGS2) = 0;
        U8(obj + OBJ_FLAGS) &= 0x40;
        U16(obj + OBJ_STATE) = 0;
    } else if (U8(obj + OBJ_FLAGS) & 0x80) {
        if (I16(obj + OBJ_HITS) <= 0) {
            object_spawn(obj, 0);
            drop_random_item(obj);
            U8(obj + OBJ_FLAGS) &= ~0x8A;
        } else {
            e_anim_run(MAD_PECKER_SCRIPT, obj);
            int32_t anim_cmd = U16(ANIM_CMD);
            switch ((uint16_t)anim_cmd) {
            case 0:
                break;
            case 1:
                if (!(U8(I32(at) + OBJ_FLAGS) & 0x40) || !(U8(I32(at + 0x4) + OBJ_FLAGS) & 0x40)) {
                    if (U8(obj + OBJ_FACING) & 0x80) {
                        check_left = I32(obj + OBJ_CHECK_LEFT);
                        x_ = I32(obj + OBJ_X);
                    } else {
                        check_left = I32(obj + OBJ_X);
                        x_ = I32(obj + OBJ_CHECK_RIGHT);
                    }
                    U16(obj + OBJ_STEPS)++;
                    if (I16(obj + OBJ_STEPS) > 23 && check_left <= I32(PLAYER + OBJ_X) && x_ >= I32(PLAYER + OBJ_X) && (int32_t)(ASM0(0x072981 /* rand */) & 0xFF) < 64) {
                        anim_call(MAD_PECKER_SCRIPT, obj, 0x8001);
                        U16(obj + OBJ_STEPS) = 0;
                    }
                }
                break;
            case 2:
                if (U8(I32(at) + OBJ_FLAGS) & 0x40) {
                    if (U8(I32(at + 0x4) + OBJ_FLAGS) & 0x40)
                        break;
                    n = 1;
                } else
                    n = 0;
                I32(I32(at + n * 4)) = 51;
                U16(I32(at + n * 4) + OBJ_FLAGS) = 64;
                U16(I32(at + n * 4) + OBJ_STATE) = 1;
                I32(I32(at + n * 4) + OBJ_SPAWN_X) = I32(obj + OBJ_BOXES + 0x10);
                I32(I32(at + n * 4) + OBJ_SPAWN_Y) = I32(obj + OBJ_BOXES + 0x14);
                U8(I32(at + n * 4) + OBJ_SPAWN_FACING) = U8(obj + OBJ_FACING);
                break;
            case 6: {
                if (U8(I32(at) + OBJ_STATE) & 1)
                    n2 = 0;
                else {
                    if (!(U8(I32(at + 0x4) + OBJ_STATE) & 1))
                        break;
                    n2 = 1;
                }
                uint32_t part_ = U32(at + n2 * 4);
                U8(part_ + OBJ_STATE) &= ~1;
                I32(I32(at + n2 * 4) + OBJ_X) = I32(obj + OBJ_BOXES + 0x10);
                I32(I32(at + n2 * 4) + OBJ_Y) = I32(obj + OBJ_BOXES + 0x14);
                break;
            }
            }
            object_hurt_player(obj);
        }
    } else if ((uint16_t)spawn_in_view(obj) != 0) {
        int32_t type = I32(obj + OBJ_TYPE);
        I32(PALETTE_TYPE) = type;
        palette_set_band(U16(TYPE_BANDS + type * 4), U16(TYPE_BANDS + 2 + type * 4));
        object_reset(obj, obj, 50, EFFECT_FRAMES + I32(PECKER_SET) * FRAME_SIZE, 6);
        U8(obj + OBJ_FLAGS) |= 0x8A;
        U16(obj + OBJ_WEAPON) = 3;
        U16(obj + OBJ_DAMAGE) = 2;
        U16(obj + OBJ_STEPS) = 0;
        object_face_player(obj);
    }
    FREE(FRAME);
}
#undef FRAME

/* what the Mad Pecker sends out: along the ground, turning at walls */
void enemy_33_pecker_drill(uint32_t obj)
{
    int32_t n = 0, n2 = 0, n3 = 0;

    if ((uint16_t)object_despawn_off(obj, 0) == 0) {
        if (!(U8(obj + OBJ_FLAGS) & 0x80)) {
            object_reset(obj, obj, 51, EFFECT_FRAMES + (I32(PECKER_SET) + 5) * FRAME_SIZE, 1);
            U8(obj + OBJ_FLAGS) |= 0x8A;
            U16(obj + OBJ_WEAPON) = 1;
            U16(obj + OBJ_DAMAGE) = 1;
            I32(obj + OBJ_SPEED_X) = 0;
            I32(obj + OBJ_SPEED_Y) = 0;
            return;
        }
        if (I16(obj + OBJ_HITS) > 0) {
            I32(PROBE_W) = 16;
            e_anim_run(PECKER_DRILL_SCRIPT, obj);
            int32_t anim_cmd = U16(ANIM_CMD);
            switch ((uint16_t)anim_cmd) {
            case 0: case 1: case 2:
                goto L1;
            case 3:
                if (U8(obj + OBJ_STATE) & 1)
                    goto L1;
                I32(obj + OBJ_ANIM_STEP)++;
                goto L1;
            case 4: {
                if (U8(obj + OBJ_FACING) & 0x80)
                    n = -2;
                else
                    n = 2;
                I32(PUSH_X) = n;
                I32(obj + OBJ_SPEED_X) = 0;
                int32_t hit = ASM(0x035F87 /* layer_render */, obj, 1, 1);
                U16(LAND_HIT) = hit;
                I32(obj + OBJ_X) += I32(PUSH_X);
                I32(obj + OBJ_Y) += I32(PUSH_Y);
                if (hit & 0x18)
                    U8(obj + OBJ_FACING) ^= 0x80;
                if (!(U8(LAND_HIT) & 4))
                    goto L1;
                if (I32(PLAYER + OBJ_X) >= I32(obj + OBJ_X))
                    U8(obj + OBJ_FACING) = 0;
                else
                    U8(obj + OBJ_FACING) = 0x80;
                n2 = 0x8001;
                break;
            }
            case 5: {
                if (U8(obj + OBJ_FACING) & 0x80)
                    n3 = -1;
                else
                    n3 = 1;
                I32(PUSH_X) = n3;
                I32(PUSH_Y) = 1;
                I32(obj + OBJ_SPEED_X) = 0;
                int32_t hit2 = ASM(0x035F87 /* layer_render */, obj, 1, 1);
                U16(LAND_HIT) = hit2;
                I32(obj + OBJ_X) += I32(PUSH_X);
                I32(obj + OBJ_Y) += I32(PUSH_Y);
                if (hit2 & 0x18)
                    U8(obj + OBJ_FACING) ^= 0x80;
                if (U8(LAND_HIT) & 4)
                    goto L1;
                n2 = 0x8000;
                break;
            }
            default:
                goto L1;
            }
            anim_goto(PECKER_DRILL_SCRIPT, obj, n2);
L1:;
            object_set_frame(obj, U32(obj + OBJ_FRAME));
            object_hurt_player(obj);
            return;
        }
        object_spawn(obj, 0);
        drop_random_item(obj);
    }
    U16(obj + OBJ_FLAGS) = 0;
    U16(obj + OBJ_STATE) = 0;
}

/* a platform on a route */
void enemy_23_moving_platform(uint32_t obj)
{
    uint32_t part1 = obj + OBJ_SIZE;
    int32_t n = 0, n2 = 0;

    if (U8(obj + OBJ_FLAGS) & 0x80) {
        if (U8(obj + OBJ_STATE + 1) & 0x80 && (uint16_t)spawn_in_view_x(obj, 0) != 0) {
            int32_t type = I32(obj + OBJ_TYPE);
            I32(PALETTE_TYPE) = type;
            palette_set_band(U16(TYPE_BANDS + type * 4), U16(TYPE_BANDS + 2 + type * 4));
            U8(obj + OBJ_STATE + 1) &= ~0x80;
        }
        if ((uint16_t)object_despawn_off_x(obj, 0) != 0)
            U8(obj + OBJ_STATE + 1) |= 0x80;
        object_save_box(obj);
        e_anim_run(MOVING_PLATFORM_SCRIPT, obj);
        int32_t anim_cmd = U16(ANIM_CMD) - 1;
        if ((uint16_t)anim_cmd <= 5) {
            switch ((uint16_t)anim_cmd) {
            case 0: {
                I32(obj + OBJ_X) -= 2;
                I32(obj + OBJ_LAST_SPEED_X) = -2;
                int32_t anim_part = U16(ANIM_PART);
                if ((int16_t)anim_part < I32(obj + OBJ_X))
                    goto L1;
                n = (int16_t)anim_part;
                goto L2;
            }
            case 1:
                I32(obj + OBJ_Y) -= 2;
                I32(obj + OBJ_LAST_SPEED_X) = 0;
                break;
            case 2:
                I32(obj + OBJ_Y) -= 2;
                I32(obj + OBJ_X) += 2;
                I32(obj + OBJ_LAST_SPEED_X) = 2;
                break;
            case 3: {
                I32(obj + OBJ_X) += 2;
                I32(obj + OBJ_LAST_SPEED_X) = 2;
                int32_t anim_part2 = U16(ANIM_PART);
                if ((int16_t)anim_part2 > I32(obj + OBJ_X))
                    goto L1;
                n = (int16_t)anim_part2;
                goto L2;
            }
            case 4: {
                I32(obj + OBJ_Y) += 2;
                I32(obj + OBJ_LAST_SPEED_X) = 0;
                int32_t anim_part3 = U16(ANIM_PART);
                if ((int16_t)anim_part3 > I32(obj + OBJ_Y))
                    goto L1;
                I32(obj + OBJ_Y) = (int16_t)anim_part3;
                goto L3;
            }
            case 5:
                if (I16(ANIM_FRAME) <= I32(obj + OBJ_SPAWN_X) && I16(ANIM_ARG_4) >= I32(obj + OBJ_SPAWN_X) && I16(ANIM_DX) <= I32(obj + OBJ_SPAWN_Y) && I16(ANIM_ARG_5) >= I32(obj + OBJ_SPAWN_Y) && (I32(STAGE) < 9 || I16(ANIM_PART) > -0x7FF8)) {
                    anim_goto(MOVING_PLATFORM_SCRIPT, obj, U16(ANIM_PART));
                    goto L1;
                }
                goto L1;
            case 6:
                return;
            case 7:
                n2 = 0;
                goto L4;
            case 8: case 10:
                n2 = obj;
                goto L5;
            case 9:
                goto L6;
            case 11:
                n2 = 0;
                goto L7;
            case 12:
                U8(part1 + OBJ_FLAGS) &= ~8;
                return;
            }
            int32_t anim_part4 = U16(ANIM_PART);
            if ((int16_t)anim_part4 < I32(obj + OBJ_Y))
                goto L1;
            I32(obj + OBJ_Y) = (int16_t)anim_part4;
            goto L3;
L2:;
            I32(obj + OBJ_X) = n;
L3:;
            I32(obj + OBJ_ANIM_STEP)++;
        }
L1:;
        int32_t steps = U16(obj + OBJ_STEPS);
        U16(obj + OBJ_STEPS) = steps + 1;
        object_set_frame(obj, EFFECT_FRAMES + (((int16_t)steps >> 2) + I32(PLATFRM2_SET)) * FRAME_SIZE);
        if (I16(obj + OBJ_STEPS) > 11)
            U16(obj + OBJ_STEPS) = 0;
        int32_t steps2 = U16(part1 + OBJ_STEPS);
        uint32_t n3 = (int16_t)steps2 >> 2;
        U16(part1 + OBJ_STEPS) = steps2 + 1;
        if (n3 > 6) {
            U16(part1 + OBJ_STEPS) = 0;
            return;
        }
        n2 = EFFECT_FRAMES + (I32(PLATFRM2_SET) + 3) * FRAME_SIZE;
        switch (n3) {
        case 0:
            return;
        case 1:
            goto L4;
        case 2: case 4:
            n2 = EFFECT_FRAMES + (I32(PLATFRM2_SET) + 4) * FRAME_SIZE;
            goto L5;
        case 3:
            break;
        case 5:
            goto L7;
        case 6:
            U8(part1 + OBJ_FLAGS) &= ~8;
            return;
        }
L6:;
        n2 = EFFECT_FRAMES + (I32(PLATFRM2_SET) + 5) * FRAME_SIZE;
        object_spawn_at(part1, obj, 0, 0, n2);
        return;
L5:;
        object_spawn_at(part1, obj, 0, 0, n2);
        return;
L4:;
        U8(part1 + OBJ_FLAGS) |= 8;
L7:;
        object_spawn_at(part1, obj, 0, 0, n2);
    } else {
        object_reset(obj, obj, 35, EFFECT_FRAMES + I32(PLATFRM2_SET) * FRAME_SIZE, 0);
        object_reset(part1, obj, 35, EFFECT_FRAMES + (I32(PLATFRM2_SET) + 3) * FRAME_SIZE, 0);
        U8(obj + OBJ_FLAGS) |= 0x89;
        U16(obj + OBJ_WEAPON) = 5;
        U8(obj + OBJ_STATE + 1) |= 0x80;
    }
}

/* a column of plates that carries a Turn Cannon up and down */
#define FRAME 0x34
void enemy_2E_cannon_lift(uint32_t obj)
{
    uint32_t part1 = obj + OBJ_SIZE;
    uint32_t part8 = obj + 8 * OBJ_SIZE;
    uint32_t at = LOCALS(FRAME);
    memset(M + at, 0, FRAME);

    I32(at + 0x20) = part1;
    int32_t i = 0;
    for (;;) {
        I32(at + 0x1C) = (uint16_t)i * OBJ_SIZE;
        I32(at + (uint16_t)i * 4) = I32(at + 0x20) + I32(at + 0x1C);
        if ((uint16_t)(i + 1) >= 7)
            break;
        i++;
    }
    if (U8(obj + OBJ_FLAGS) & 0x80) {
        if ((uint16_t)spawn_in_view(obj) != 0) {
            int32_t type = I32(obj + OBJ_TYPE);
            I32(PALETTE_TYPE) = type;
            palette_set_band(U16(TYPE_BANDS + type * 4), U16(TYPE_BANDS + 2 + type * 4));
        }
        object_save_box(obj);
        I32(at + 0x2C) = 0;
        do {
            object_save_box(I32(at + U16(at + 0x2C) * 4));
            I32(at + 0x2C)++;
        } while (U16(at + 0x2C) < 7);
        if (U8(obj + OBJ_STATE) & 1) {
            if (!(U8(part8 + OBJ_STATE) & 4))
                I32(obj + OBJ_Y) -= 2;
            if (I32(obj + OBJ_Y) <= I32(obj + OBJ_AIM_Y)) {
                I32(obj + OBJ_Y) = I32(obj + OBJ_AIM_Y);
                if (!(U8(part8 + OBJ_FLAGS) & 0x40) || U8(part8 + OBJ_STATE) & 4)
                    U8(obj + OBJ_STATE) &= ~1;
            }
            object_set_frame(obj, EFFECT_FRAMES + I32(TCANPLAT_SET) * FRAME_SIZE);
            I32(at + 0x30) = 0;
            do {
                int32_t n = U16(at + 0x30);
                I32(I32(at + (uint16_t)n * 4)) = 46;
                I32(I32(at + (uint16_t)n * 4) + OBJ_X) = I32(obj + OBJ_BOXES + 0x18);
                int32_t tcanplat_set = I32(TCANPLAT_SET);
                I32(I32(at + (uint16_t)n * 4) + OBJ_Y) = I32(obj + (uint16_t)n * OBJ_SIZE + OBJ_BOXES + 0x1C) - I32(0x28A244 + tcanplat_set * FRAME_SIZE);
                object_set_frame(I32(at + (uint16_t)n * 4), EFFECT_FRAMES + (tcanplat_set + 1) * FRAME_SIZE);
                uint32_t part_ = U32(at + (uint16_t)n * 4);
                U8(part_ + OBJ_FLAGS) |= 9;
                I32(at + 0x30)++;
            } while (U16(at + 0x30) < 7);
        } else if (U8(obj + OBJ_STATE) & 2) {
            if (!(U8(part8 + OBJ_STATE) & 4))
                I32(obj + OBJ_Y) += 2;
            if (I32(obj + OBJ_BOTTOM) >= I32(obj + OBJ_SPAWN_Y)) {
                I32(obj + OBJ_Y) = I32(obj + OBJ_SPAWN_Y) - I32(0x28A1D4 + I32(TCANPLAT_SET) * FRAME_SIZE);
                if (!(U8(part8 + OBJ_FLAGS) & 0x40) || U8(part8 + OBJ_STATE) & 4)
                    U8(obj + OBJ_STATE) &= ~2;
            }
            object_set_frame(obj, EFFECT_FRAMES + I32(TCANPLAT_SET) * FRAME_SIZE);
            I32(at + 0x28) = 0;
            do {
                int32_t n2 = U16(at + 0x28);
                I32(I32(at + (uint16_t)n2 * 4)) = 46;
                I32(I32(at + (uint16_t)n2 * 4) + OBJ_X) = I32(obj + OBJ_BOXES + 0x18);
                int32_t tcanplat_set2 = I32(TCANPLAT_SET);
                I32(I32(at + (uint16_t)n2 * 4) + OBJ_Y) = I32(obj + (uint16_t)n2 * OBJ_SIZE + OBJ_BOXES + 0x1C) - I32(0x28A244 + tcanplat_set2 * FRAME_SIZE);
                object_set_frame(I32(at + (uint16_t)n2 * 4), EFFECT_FRAMES + (tcanplat_set2 + 1) * FRAME_SIZE);
                uint32_t part_n2 = U32(at + (uint16_t)n2 * 4);
                U8(part_n2 + OBJ_FLAGS) |= 9;
                I32(at + 0x28)++;
            } while (U16(at + 0x28) < 7);
        } else {
            if (!(U8(part8 + OBJ_FLAGS) & 0x40)) {
                if (I16(obj + OBJ_STEPS) >= 32) {
                    if (U8(obj + OBJ_FLAGS2) & 8) {
                        I32(obj + OBJ_AIM_Y) = I32(obj + OBJ_CHECK_TOP);
                        U8(obj + OBJ_STATE) |= 1;
                    } else
                        U8(obj + OBJ_STATE) |= 2;
                    U16(obj + OBJ_STEPS) = 0;
                    goto L1;
                }
                U16(obj + OBJ_STEPS)++;
                goto L1;
            }
            e_anim_run(CANNON_LIFT_SCRIPT, obj);
            int32_t anim_cmd = U16(ANIM_CMD);
            switch ((uint16_t)anim_cmd) {
            case 0:
                goto L1;
            case 1: {
                int32_t n3 = (ASM0(0x072981 /* rand */) & 7) << 4;
                I32(obj + OBJ_AIM_Y) = I32(obj + OBJ_CHECK_BOTTOM) + n3;
                U8(obj + OBJ_STATE) |= 1;
                goto L1;
            }
            case 2:
                U8(obj + OBJ_STATE) |= 2;
                goto L1;
            default:
                goto L1;
            }
        }
        if (U8(part8 + OBJ_FLAGS) & 0x40)
            U8(part8 + OBJ_STATE) &= ~1;
L1:;
        if (U8(part8 + OBJ_FLAGS) & 0x40) {
            I32(part8 + OBJ_X) = I32(obj + OBJ_BOXES + 0x10);
            I32(part8 + OBJ_Y) = I32(obj + OBJ_BOXES + 0x14) - I32(U32(part8 + OBJ_FRAME) + 0xC);
            object_set_frame(part8, U32(part8 + OBJ_FRAME));
        }
    } else if ((uint16_t)spawn_in_view(obj) != 0) {
        int32_t type2 = I32(obj + OBJ_TYPE);
        I32(PALETTE_TYPE) = type2;
        palette_set_band(U16(TYPE_BANDS + type2 * 4), U16(TYPE_BANDS + 2 + type2 * 4));
        object_reset(obj, obj, 46, EFFECT_FRAMES + I32(TCANPLAT_SET) * FRAME_SIZE, 0);
        U8(obj + OBJ_FLAGS) |= 0x89;
        U16(obj + OBJ_STEPS) = 32;
        I32(at + 0x24) = 0;
        do {
            int32_t n4 = U16(at + 0x24);
            I32(I32(at + (uint16_t)n4 * 4)) = 46;
            I32(I32(at + (uint16_t)n4 * 4) + OBJ_X) = I32(obj + OBJ_BOXES + 0x18);
            int32_t tcanplat_set3 = I32(TCANPLAT_SET);
            I32(I32(at + (uint16_t)n4 * 4) + OBJ_Y) = I32(obj + (uint16_t)n4 * OBJ_SIZE + OBJ_BOXES + 0x1C) - I32(0x28A244 + tcanplat_set3 * FRAME_SIZE);
            object_set_frame(I32(at + (uint16_t)n4 * 4), EFFECT_FRAMES + (tcanplat_set3 + 1) * FRAME_SIZE);
            uint32_t part_n3 = U32(at + (uint16_t)n4 * 4);
            U8(part_n3 + OBJ_FLAGS) |= 9;
            I32(at + 0x24)++;
        } while (U16(at + 0x24) < 7);
        U8(obj + OBJ_FLAGS) |= 0x88;
        I32(part8 + OBJ_TYPE) = 30;
        I32(part8 + OBJ_SPAWN_X) = I32(obj + OBJ_BOXES + 0x10);
        I32(part8 + OBJ_SPAWN_Y) = I32(obj + OBJ_BOXES + 0x14);
        U8(part8 + OBJ_FACING) = 0;
        U16(part8 + OBJ_STATE) = 0;
        U16(part8 + OBJ_FLAGS) = 0;
        U8(part8 + OBJ_FLAGS) |= 0x40;
        U8(part8 + OBJ_STATE) |= 2;
        U16(part8 + OBJ_WEAPON) = 1;
    }
    FREE(FRAME);
}
#undef FRAME

/* moves both parts; returns 1 at the end of its rail */
uint32_t slide_cannon_move(uint32_t obj, uint32_t other, uint32_t c)
{
    int32_t n = 0;

    I32(obj + OBJ_X) += c;
    I32(obj + OBJ_SPEED_X) = c;
    I32(obj + OBJ_LAST_SPEED_X) = c;
    object_set_frame(obj, U32(obj + OBJ_FRAME));
    int32_t left = I32(obj + OBJ_LEFT);
    if (left <= I32(obj + OBJ_CHECK_RIGHT))
        n = 0;
    else {
        int32_t n2 = I32(obj + OBJ_CHECK_RIGHT) - left;
        I32(obj + OBJ_X) += n2;
        I32(obj + OBJ_SPEED_X) += n2;
        I32(obj + OBJ_LAST_SPEED_X) += n2;
        n = 1;
    }
    int32_t right = I32(obj + OBJ_RIGHT);
    if (right < I32(obj + OBJ_CHECK_RIGHT)) {
        int32_t n3 = I32(obj + OBJ_CHECK_RIGHT) - right;
        I32(obj + OBJ_X) += n3;
        I32(obj + OBJ_SPEED_X) += n3;
        I32(obj + OBJ_LAST_SPEED_X) += n3;
        n = 1;
    }
    object_set_frame(obj, U32(obj + OBJ_FRAME));
    I32(other + OBJ_X) = I32(obj + OBJ_LEFT) + (I32(other + OBJ_X) - I32(other + OBJ_LEFT));
    object_set_frame(other, U32(other + OBJ_FRAME));
    return n;
}

/* a cannon that slides on the floor, pushing X */
void enemy_3C_slide_cannon(uint32_t obj)
{
    uint32_t part1 = obj + OBJ_SIZE;
    int32_t n = 0;

    if ((uint16_t)object_despawn_off(obj, obj) != 0)
        U8(obj + OBJ_FLAGS) |= 0x40;
    else {
        if (U8(obj + OBJ_FLAGS) & 0x80) {
            object_save_box(obj);
            if (U8(part1 + OBJ_STATE) & 2) {
                e_anim_run(SLIDE_CANNON_SCRIPT2, part1);
                if (U16(ANIM_CMD) == 4) {
                    U8(part1 + OBJ_STATE) &= ~2;
                    if (I16(part1 + OBJ_HITS) > 0)
                        object_spawn(part1, 42);
                }
            } else {
                e_anim_run(SLIDE_CANNON_SCRIPT, obj);
                int32_t anim_cmd = U16(ANIM_CMD);
                switch ((uint16_t)anim_cmd) {
                case 0:
                    goto L1;
                case 1:
                    if (!slide_cannon_move(obj, part1, 2))
                        goto L1;
                    U8(part1 + OBJ_STATE) |= 2;
                    n = 0x8002;
                    break;
                case 2:
                    if (!slide_cannon_move(obj, part1, -2))
                        goto L1;
                    n = 0x8000;
                    break;
                case 3:
                    slide_cannon_move(obj, part1, 0);
                    goto L2;
                default:
                    goto L1;
                }
                anim_goto(SLIDE_CANNON_SCRIPT, obj, n);
L2:;
            }
L1:;
            if (I16(part1 + OBJ_HITS) <= 0) {
                if (U8(part1 + OBJ_STATE) & 1) {
                    object_spawn(part1, 0);
                    U16(part1 + OBJ_FLAGS) = 0;
                    U16(part1 + OBJ_STATE) = 0;
                }
            } else
                object_hurt_player(part1);
        } else if ((uint16_t)spawn_in_view(obj) != 0) {
            int32_t type = I32(obj + OBJ_TYPE);
            I32(PALETTE_TYPE) = type;
            palette_set_band(U16(TYPE_BANDS + type * 4), U16(TYPE_BANDS + 2 + type * 4));
            object_reset(obj, obj, 60, EFFECT_FRAMES + I32(SLDCANON_SET) * FRAME_SIZE, 1);
            object_reset(part1, obj, 60, EFFECT_FRAMES + (I32(SLDCANON_SET) + 1) * FRAME_SIZE, 3);
            I32(obj + OBJ_X) = I32(obj + OBJ_SPAWN_X) - (I32(obj + OBJ_RIGHT) - I32(obj + OBJ_X));
            object_set_frame(obj, U32(obj + OBJ_FRAME));
            U8(obj + OBJ_FLAGS) |= 0x89;
            U16(obj + OBJ_WEAPON) = 5;
            U8(part1 + OBJ_FLAGS) |= 0x8A;
            U8(part1 + OBJ_STATE) |= 1;
            U16(part1 + OBJ_WEAPON) = 3;
            U16(part1 + OBJ_DAMAGE) = 2;
            I32(part1 + OBJ_X) = I32(obj + OBJ_LEFT) + (I32(part1 + OBJ_X) - I32(part1 + OBJ_LEFT));
            I32(part1 + OBJ_Y) = I32(obj + OBJ_TOP) - (I32(part1 + OBJ_BOTTOM) - I32(part1 + OBJ_Y));
        }
        if (U8(part1 + OBJ_FLAGS) & 0x80) {
            if (I32(part1 + OBJ_RIGHT) >= I32(obj + OBJ_SPAWN_X))
                U8(part1 + OBJ_FLAGS) |= 2;
            else
                U8(part1 + OBJ_FLAGS) &= ~2;
        }
    }
}

/* whether its middle is in a box (never called) */
void slide_cannon_in_box(uint32_t obj, uint32_t b)
{
    int32_t x_ = I32(obj + OBJ_X);
    if (x_ >= I32(b + 0x39) && x_ <= I32(b + 0x3D)) {
        int32_t y = I32(obj + OBJ_Y);
    }
}

/* boss of stage 6 */
void enemy_4C_boomer_kuwanger(uint32_t obj)
{
    uint32_t part1 = obj + OBJ_SIZE;
    uint32_t part2 = obj + 2 * OBJ_SIZE;
    uint32_t part3 = obj + 3 * OBJ_SIZE;
    int32_t n = 0, n4 = 0, boomer_set = 0, boomer_set2 = 0, boomer_set3 = 0, boomer_set4 = 0;
    int32_t n7 = 0, n8 = 0, boomer_set5 = 0, check_left = 0, check_right = 0, n9 = 0, boomer_set6 = 0;
    int32_t boomer_set7 = 0, n13 = 0, boomer_set8 = 0, n14 = 0, x_ = 0, boomer_set9 = 0, give = 0;
    int32_t n21 = 0;

    if (U8(obj + OBJ_FLAGS) & 0x80) {
        if (I16(obj + OBJ_HITS) > 0) {
            U8(part2 + OBJ_FLAGS) &= ~8;
            if (U8(obj + OBJ_STATE + 1) & 0x80) {
                e_anim_run(BOOMER_KUWANGER_SCRIPT, obj);
                int32_t anim_cmd = U16(ANIM_CMD) - 1;
                if ((uint16_t)anim_cmd <= 9) {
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
                        U8(obj + OBJ_STATE + 1) &= ~0x80;
                        U8(obj + OBJ_STATE) |= 1;
                        U16(obj + OBJ_STEPS) = 0;
                        I32(obj + OBJ_AIM_X) = I32(obj + OBJ_X);
                        I32(obj + OBJ_AIM_Y) = I32(obj + OBJ_Y);
                        goto L1;
                    case 2:
                        U8(obj + OBJ_STATE + 1) &= ~0x80;
                        U8(obj + OBJ_STATE) |= 2;
                        goto L3;
                    case 3:
                        I32(PLAYER) = 3;
                        n = 2;
                        goto L2;
                    case 4:
                        U8(obj + OBJ_STATE + 1) &= ~0x40;
                        object_face_player(obj);
                        if (I16(obj + OBJ_TIMER) > 15) {
                            int32_t random = ASM0(0x072981 /* rand */) & 0xFF;
                            if (!(U8(obj + OBJ_STATE + 1) & 0x10)) {
                                int32_t n2 = I32(PLAYER + OBJ_Y) - I32(obj + OBJ_Y);
                                if (n2 < 0)
                                    n2 = -n2;
                                if (n2 >= 48) {
                                    if (random < 48)
                                        goto L4;
                                    if (random < 0xD0)
                                        goto L5;
                                    if (random >= 0xE0)
                                        goto L6;
                                } else {
                                    if (random < 0x70)
                                        goto L4;
                                    if (random < 0xC0) {
                                        int32_t n3 = I32(obj + OBJ_X) - I32(PLAYER + OBJ_X);
                                        if (n3 < 0)
                                            n3 = -n3;
                                        if (n3 >= 64)
                                            goto L5;
                                    }
                                    if (random >= 0xE0)
                                        goto L6;
                                }
                                n4 = 0x8003;
                                goto L7;
L5:;
                                n4 = 0x8004;
                                goto L7;
L4:;
                                n4 = 0x8001;
L7:;
                                goto L8;
                            }
                            if (!(U8(obj + OBJ_STATE + 1) & 8) && random < 0xE0) {
                                n4 = 0x8001;
                                goto L8;
                            }
L6:;
                            U16(obj + OBJ_TIMER) = 0;
                            goto L9;
L8:;
                            anim_call(BOOMER_KUWANGER_SCRIPT, obj, n4);
                        }
L9:;
                        if (I16(obj + OBJ_TIMER) >= 16)
                            goto L1;
                        U8(obj + OBJ_STATE + 1) |= 0x40;
                        if (U8(obj + OBJ_STATE + 1) & 0x10) {
                            if (I16(obj + OBJ_TIMER) >= 3 && I16(obj + OBJ_TIMER) <= 5)
                                boomer_set = I32(BOOMER_SET) + 7;
                            else
                                boomer_set = I32(BOOMER_SET) + 6;
                            boomer_set = boomer_set * FRAME_SIZE;
                        } else if (I16(obj + OBJ_TIMER) >= 3 && I16(obj + OBJ_TIMER) <= 5)
                            boomer_set = I32(BOOMER_SET) * FRAME_SIZE + 88;
                        else
                            boomer_set = I32(BOOMER_SET) * FRAME_SIZE;
                        object_set_frame(obj, EFFECT_FRAMES + boomer_set);
                        U16(obj + OBJ_TIMER)++;
                        goto L1;
                    case 5: {
                        U16(obj + OBJ_STATE) &= ~0xE004;
                        U16(obj + OBJ_STATE) |= 0x6004;
                        int32_t n5 = I32(PLAYER + OBJ_X) - I32(obj + OBJ_X);
                        if (n5 < 0)
                            n5 = -n5;
                        U16(obj + OBJ_TIMER) = n5 / 12;
                        break;
                    }
                    case 6: {
                        U16(obj + OBJ_STATE) &= ~0xC004;
                        U16(obj + OBJ_STATE) |= 0x4004;
                        int32_t n6 = I32(PLAYER + OBJ_X) - I32(obj + OBJ_X);
                        if (n6 < 0)
                            n6 = -n6;
                        U16(obj + OBJ_TIMER) = n6 / 12;
                        if (ASM0(0x072981 /* rand */) & 3) {
                            U8(obj + OBJ_STATE + 1) &= ~0x20;
                            U16(obj + OBJ_TIMER) = I16(obj + OBJ_TIMER) >> 1;
                            if (I16(obj + OBJ_TIMER) <= 0)
                                U16(obj + OBJ_TIMER) = 1;
                            else {
                                int32_t timer = U16(obj + OBJ_TIMER);
                                int32_t random2 = ASM0(0x072981 /* rand */);
                                U16(obj + OBJ_TIMER) += random2 % (int16_t)timer;
                            }
                        } else
                            U8(obj + OBJ_STATE + 1) |= 0x20;
                        break;
                    }
                    case 7:
                        U16(obj + OBJ_STATE) &= ~0x8010;
                        U8(obj + OBJ_STATE) |= 0x10;
                        goto L3;
                    case 8:
                        U16(obj + OBJ_STATE) &= ~0xC020;
                        U16(obj + OBJ_STATE) |= 0x4020;
                        goto L3;
                    case 9:
                        U16(obj + OBJ_STATE) &= ~0x8040;
                        U8(obj + OBJ_STATE) |= 0x40;
                        goto L3;
                    }
                    U16(obj + OBJ_STEPS) = 0;
                    e_sound_play(0x68);
                    goto L1;
L3:;
                    U16(obj + OBJ_STEPS) = 0;
                    goto L1;
L2:;
                    e_music_play(n, 0);
                }
            }
L1:;
            if (U8(obj + OBJ_FLAGS) & 0x20 && U8(obj + OBJ_STATE + 1) & 0x40 && U16(obj + OBJ_GIVE) == 22) {
                U16(obj + OBJ_STATE) &= ~0x807C;
                U8(obj + OBJ_STATE) |= 8;
                U16(obj + OBJ_STEPS) = ((int32_t)(ASM0(0x072981 /* rand */) & 3) >> 1) + 8;
            }
            I32(PROBE_DY) = -12;
            I32(PROBE_H) = 12;
            I32(PUSH_X) = 0;
            I32(PUSH_Y) = 0;
            if (!(U8(obj + OBJ_STATE) & 1)) {
                if (U8(obj + OBJ_STATE) & 2) {
                    if (I16(obj + OBJ_STEPS) >= 8) {
                        if (I16(obj + OBJ_STEPS) >= 16) {
                            if (I16(obj + OBJ_STEPS) >= 20) {
                                if (I16(obj + OBJ_STEPS) >= 22) {
                                    if (I16(obj + OBJ_STEPS) >= 26) {
                                        boomer_set2 = EFFECT_FRAMES;
                                        boomer_set3 = I32(BOOMER_SET) * FRAME_SIZE + 0x1B8;
                                        goto L10;
                                    }
                                    boomer_set3 = I32(BOOMER_SET) + 4;
                                } else
                                    boomer_set3 = I32(BOOMER_SET) + 3;
                            } else
                                boomer_set3 = I32(BOOMER_SET) + 2;
                            boomer_set2 = EFFECT_FRAMES;
                            boomer_set3 = boomer_set3 * FRAME_SIZE;
                            goto L10;
                        }
                        boomer_set2 = I32(BOOMER_SET) * FRAME_SIZE + 88;
                    } else
                        boomer_set2 = I32(BOOMER_SET) * FRAME_SIZE;
                    boomer_set3 = EFFECT_FRAMES;
L10:;
                    object_set_frame(obj, boomer_set3 + boomer_set2);
                    U16(obj + OBJ_STEPS)++;
                    if (I16(obj + OBJ_STEPS) > 63) {
                        U16(obj + OBJ_STATE) &= ~0x8002;
                        U8(obj + OBJ_STATE + 1) |= 0x80;
                        U16(obj + OBJ_WEAPON) = 13;
                        I32(PLAYER) = 3;
                    }
                    if (I16(obj + OBJ_HITS) > 32 && I16(obj + OBJ_STEPS) > 7)
                        U16(obj + OBJ_HITS) = 1;
                    else {
                        if (I16(obj + OBJ_HITS) >= 32)
                            goto L11;
                        U16(obj + OBJ_HITS)++;
                    }
                    e_sound_play(30);
                    goto L11;
                }
                if (U8(obj + OBJ_STATE) & 8) {
                    if (U8(obj + OBJ_STATE + 1) & 0x10)
                        boomer_set4 = I32(BOOMER_SET) + 32;
                    else
                        boomer_set4 = I32(BOOMER_SET) + 31;
                    object_set_frame(obj, EFFECT_FRAMES + boomer_set4 * FRAME_SIZE);
                    I32(obj + OBJ_SPEED_X) = 0;
                    if (U8(obj + OBJ_FACING) & 0x80)
                        n7 = 3;
                    else
                        n7 = -3;
                    I32(PUSH_X) = n7;
                    U16(LAND_HIT) = ASM(0x035F87 /* layer_render */, obj, 1, 1);
                    I32(obj + OBJ_X) += I32(PUSH_X);
                    object_set_frame(obj, U32(obj + OBJ_FRAME));
                    U16(obj + OBJ_STEPS)--;
                    if (I16(obj + OBJ_STEPS) >= 1 && !(U8(LAND_HIT) & 0x18))
                        goto L11;
                    U16(obj + OBJ_STATE) &= ~0x8008;
                    U8(obj + OBJ_STATE + 1) |= 0x80;
                    U16(obj + OBJ_TIMER) = 6;
                    if (!(U8(obj + OBJ_STATE + 1) & 0x20))
                        goto L11;
                    n8 = 0x8005;
                } else {
                    if (!(U8(obj + OBJ_STATE) & 4)) {
                        if (!(U8(obj + OBJ_STATE) & 0x10)) {
                            if (!(U8(obj + OBJ_STATE) & 0x20)) {
                                if (!(U8(obj + OBJ_STATE) & 0x40))
                                    goto L11;
                                if (I16(obj + OBJ_STEPS) >= 2) {
                                    if (I16(obj + OBJ_STEPS) >= 4) {
                                        boomer_set5 = EFFECT_FRAMES + (I32(BOOMER_SET) + 20) * FRAME_SIZE;
                                        if (I16(obj + OBJ_STEPS) < 6)
                                            goto L12;
                                        if (I16(obj + OBJ_STEPS) >= 8) {
                                            if (I16(obj + OBJ_STEPS) < 10)
                                                goto L12;
                                            U16(obj + OBJ_STATE) &= ~0x8040;
                                            U8(obj + OBJ_STATE + 1) |= 0x80;
                                            U16(obj + OBJ_TIMER) = 0;
                                            goto L13;
                                        }
                                        object_set_frame(obj, EFFECT_FRAMES + (I32(BOOMER_SET) + 21) * FRAME_SIZE);
                                        if (U16(obj + OBJ_STEPS) != 6)
                                            goto L13;
                                        U8(obj + OBJ_STATE + 1) |= 0x50;
                                        U8(part1 + OBJ_FLAGS) |= 8;
                                        I32(part1 + OBJ_X) = I32(obj + OBJ_BOXES + 0x10);
                                        I32(part1 + OBJ_Y) = I32(obj + OBJ_BOXES + 0x14);
                                        U8(part1 + OBJ_FACING) = U8(obj + OBJ_FACING);
                                        U16(part1 + OBJ_TIMER) = 2;
                                        I32(part1 + OBJ_ANIM_STEP) = 0;
                                        object_aim_at(part1, I32(PLAYER + OBJ_X), I32(PLAYER + OBJ_Y), 8);
                                        goto L13;
                                    }
                                    boomer_set5 = I32(BOOMER_SET) + 19;
                                } else
                                    boomer_set5 = I32(BOOMER_SET) + 18;
                                boomer_set5 = boomer_set5 * FRAME_SIZE;
                                goto L14;
                            }
                            if (I16(obj + OBJ_STEPS) >= 2) {
                                if (I16(obj + OBJ_STEPS) >= 4) {
                                    if (I16(obj + OBJ_STEPS) >= 6) {
                                        if (I16(obj + OBJ_STEPS) >= 8) {
                                            if (I16(obj + OBJ_STEPS) >= 22) {
                                                if (I16(obj + OBJ_STEPS) < 32) {
                                                    U8(obj + OBJ_FLAGS) &= ~8;
                                                    if (U16(obj + OBJ_STEPS) != 31)
                                                        goto L13;
                                                    if ((int32_t)(ASM0(0x072981 /* rand */) & 0xFF) >= 96) {
                                                        check_left = I32(obj + OBJ_CHECK_LEFT) + 20;
                                                        check_right = I32(obj + OBJ_CHECK_RIGHT) - 20;
                                                    } else {
                                                        check_left = I32(PLAYER + OBJ_X);
                                                        if (check_left - 31 >= I32(obj + OBJ_CHECK_LEFT) + 20)
                                                            check_left -= 31;
                                                        else
                                                            check_left = I32(obj + OBJ_CHECK_LEFT) + 20;
                                                        check_right = I32(PLAYER + OBJ_X);
                                                        int32_t check_right2 = I32(obj + OBJ_CHECK_RIGHT);
                                                        if (check_right + 31 <= check_right2 - 20)
                                                            check_right += 31;
                                                        else
                                                            check_right = check_right2 - 20;
                                                    }
                                                    I32(obj + OBJ_X) = (int32_t)ASM0(0x072981 /* rand */) % (check_left - check_right + 1) + check_left;
                                                    object_face_player(obj);
                                                    object_set_frame(obj, EFFECT_FRAMES + (I32(BOOMER_SET) + 30) * FRAME_SIZE);
                                                    goto L15;
                                                }
                                                if (I16(obj + OBJ_STEPS) >= 46) {
                                                    if (I16(obj + OBJ_STEPS) < 48) {
                                                        U8(obj + OBJ_FLAGS) |= 0xA;
                                                        U8(obj + OBJ_STATE + 1) |= 0x40;
                                                        goto L13;
                                                    }
                                                    if (I16(obj + OBJ_STEPS) < 50)
                                                        goto L16;
                                                    if (I16(obj + OBJ_STEPS) < 52)
                                                        goto L17;
                                                    if (I16(obj + OBJ_STEPS) < 54)
                                                        goto L18;
                                                    U16(obj + OBJ_STATE) &= ~0x8020;
                                                    U8(obj + OBJ_STATE + 1) |= 0x80;
                                                    U16(obj + OBJ_TIMER) = 0;
                                                    if (U8(obj + OBJ_STATE + 1) & 0x10 || U8(PLAYER_STATUS) & 0x20)
                                                        goto L13;
                                                    if (I32(PLAYER + OBJ_X) - I32(obj + OBJ_X) >= 0)
                                                        n9 = I32(PLAYER + OBJ_X) - I32(obj + OBJ_X);
                                                    else
                                                        n9 = -(I32(PLAYER + OBJ_X) - I32(obj + OBJ_X));
                                                    if (n9 >= 34)
                                                        goto L13;
                                                    int32_t n10 = I32(PLAYER + OBJ_Y) - I32(obj + OBJ_Y);
                                                    if (n10 < 0)
                                                        n10 = -n10;
                                                    if (n10 < 34 && ASM0(0x072981 /* rand */) & 3) {
                                                        anim_goto(BOOMER_KUWANGER_SCRIPT, obj, 0x8002);
                                                        goto L13;
                                                    }
                                                    goto L13;
                                                }
                                            } else
                                                U8(obj + OBJ_FLAGS) &= ~2;
                                            if (U8(obj + OBJ_STEPS) & 1)
                                                goto L13;
                                            U8(obj + OBJ_FLAGS) ^= 8;
                                            goto L13;
                                        }
                                        object_set_frame(obj, EFFECT_FRAMES + (I32(BOOMER_SET) + 30) * FRAME_SIZE);
                                        U8(obj + OBJ_STATE + 1) &= ~0x40;
                                        if (U16(obj + OBJ_STEPS) != 7)
                                            goto L13;
L15:;
                                        e_sound_play(0x67);
                                        goto L13;
                                    }
L16:;
                                    boomer_set6 = I32(BOOMER_SET) + 29;
                                    goto L19;
                                }
L17:;
                                boomer_set6 = I32(BOOMER_SET) + 28;
                                goto L19;
                            }
L18:;
                            boomer_set6 = I32(BOOMER_SET) + 27;
L19:;
                            object_set_frame(obj, EFFECT_FRAMES + boomer_set6 * FRAME_SIZE);
                            goto L13;
                        }
                        if (I16(obj + OBJ_STEPS) >= 2) {
                            if (I16(obj + OBJ_STEPS) >= 6) {
                                if (I16(obj + OBJ_STEPS) < 10) {
                                    boomer_set7 = I32(BOOMER_SET) + 25;
                                    goto L20;
                                }
                                if (I16(obj + OBJ_STEPS) >= 12) {
                                    boomer_set7 = I32(BOOMER_SET) + 26;
                                    goto L20;
                                }
                            }
                            boomer_set7 = I32(BOOMER_SET) + 24;
                        } else
                            boomer_set7 = I32(BOOMER_SET) + 23;
L20:;
                        object_set_frame(obj, EFFECT_FRAMES + boomer_set7 * FRAME_SIZE);
                        if (I32(PLAYER) != 13 && I16(obj + OBJ_STEPS) > 3 && I16(obj + OBJ_STEPS) < 6) {
                            int32_t n11 = I32(PLAYER + OBJ_X) - I32(obj + OBJ_BOXES + 0x10);
                            if (n11 < 0)
                                n11 = -n11;
                            if (n11 < 10) {
                                int32_t n12 = I32(PLAYER + OBJ_Y) - I32(obj + OBJ_BOXES + 0x14);
                                if (n12 < 0)
                                    n12 = -n12;
                                if (n12 < 10) {
                                    I32(PLAYER) = 13;
                                    U16(PLAYER + OBJ_STEPS) = U16(obj + OBJ_STEPS);
                                    U16(obj + OBJ_TIMER) = 0;
                                    e_sound_play(0x69);
                                }
                            }
                        }
                        if (I32(PLAYER) != 13) {
                            U16(obj + OBJ_STEPS)++;
                            if (I16(obj + OBJ_STEPS) <= 19)
                                goto L11;
                            U16(obj + OBJ_STATE) &= ~0x8010;
                            U8(obj + OBJ_STATE + 1) |= 0x80;
                            U16(obj + OBJ_TIMER) = 0;
                            goto L11;
                        }
                        U16(obj + OBJ_TIMER)++;
                        if (I16(obj + OBJ_TIMER) <= 2)
                            n13 = X_FRAME_72;
                        else
                            n13 = X_FRAME_73;
                        object_set_frame(PLAYER, n13);
                        int32_t steps = U16(obj + OBJ_STEPS);
                        U16(obj + OBJ_STEPS) = steps + 1;
                        if ((int16_t)steps >= 12)
                            goto L11;
                        I32(PLAYER + OBJ_X) = I32(obj + OBJ_BOXES + 0x10);
                        I32(PLAYER + OBJ_Y) = I32(obj + OBJ_BOXES + 0x14);
                        goto L11;
                    }
                    if (U8(obj + OBJ_STATE + 1) & 0x10) {
                        if (I16(obj + OBJ_STEPS) >= 2)
                            boomer_set8 = ((I16(obj + OBJ_STEPS) - 2) >> 1) + I32(BOOMER_SET) + 12;
                        else
                            boomer_set8 = I32(BOOMER_SET) + 11;
                    } else if (I16(obj + OBJ_STEPS) >= 2)
                        boomer_set8 = ((I16(obj + OBJ_STEPS) - 2) >> 1) + I32(BOOMER_SET) + 9;
                    else
                        boomer_set8 = I32(BOOMER_SET) + 8;
                    object_set_frame(obj, EFFECT_FRAMES + boomer_set8 * FRAME_SIZE);
                    U16(obj + OBJ_STEPS)++;
                    if (I16(obj + OBJ_STEPS) > 5)
                        U16(obj + OBJ_STEPS) = 2;
                    I32(obj + OBJ_SPEED_X) = 0;
                    if (U8(obj + OBJ_FACING) & 0x80)
                        n14 = -12;
                    else
                        n14 = 12;
                    I32(PUSH_X) = n14;
                    U16(LAND_HIT) = ASM(0x035F87 /* layer_render */, obj, 1, 1);
                    I32(obj + OBJ_X) += I32(PUSH_X);
                    object_set_frame(obj, U32(obj + OBJ_FRAME));
                    if (U8(obj + OBJ_TIMER) & 1) {
                        if (U8(obj + OBJ_FACING) & 0x80)
                            x_ = I32(obj + OBJ_X) + 28;
                        else
                            x_ = I32(obj + OBJ_X) - 28;
                        I32(part2 + OBJ_X) = x_;
                        I32(part2 + OBJ_Y) = I32(obj + OBJ_Y);
                        U8(part2 + OBJ_FACING) = U8(obj + OBJ_FACING);
                        U8(part2 + OBJ_FLAGS) |= 8;
                        if (U8(obj + OBJ_STATE + 1) & 0x10)
                            boomer_set9 = I32(BOOMER_SET) + 16;
                        else
                            boomer_set9 = I32(BOOMER_SET) + 14;
                        object_set_frame(part2, EFFECT_FRAMES + (((I16(obj + OBJ_STEPS) - 2) >> 1) + boomer_set9) * FRAME_SIZE);
                    }
                    U16(obj + OBJ_TIMER)--;
                    if (I16(obj + OBJ_TIMER) >= 1 && !(U8(LAND_HIT) & 0x18)) {
                        int32_t n15 = I32(PLAYER + OBJ_X) - I32(obj + OBJ_X);
                        if (n15 < 0)
                            n15 = -n15;
                        if (n15 >= 34 || ASM0(0x072981 /* rand */) & 3)
                            goto L11;
                    }
                    U16(obj + OBJ_STATE) &= ~0xA004;
                    U8(obj + OBJ_STATE + 1) |= 0x80;
                    U16(obj + OBJ_TIMER) = 0;
                    if (U8(obj + OBJ_STATE + 1) & 0x10 || U8(PLAYER_STATUS) & 0x20)
                        goto L11;
                    int32_t n16 = I32(PLAYER + OBJ_X) - I32(obj + OBJ_X);
                    if (n16 < 0)
                        n16 = -n16;
                    if (n16 >= 34)
                        goto L11;
                    int32_t n17 = I32(PLAYER + OBJ_Y) - I32(obj + OBJ_Y);
                    if (n17 < 0)
                        n17 = -n17;
                    if (n17 >= 34 || !(ASM0(0x072981 /* rand */) & 3))
                        goto L11;
                    n8 = 0x8002;
                }
                anim_goto(BOOMER_KUWANGER_SCRIPT, obj, n8);
                goto L11;
            }
            U8(obj + OBJ_FLAGS) |= 8;
            if (I16(obj + OBJ_STEPS) >= 72) {
                U8(obj + OBJ_STATE) &= ~1;
                U8(obj + OBJ_STATE + 1) |= 0x80;
                goto L11;
            }
            I32(obj + OBJ_X) = I32(obj + OBJ_AIM_X) + I32(BOOMER_KUWANGER_ENTRY + (I16(obj + OBJ_STEPS) >> 1) * 8);
            I32(obj + OBJ_Y) = I32(obj + OBJ_AIM_Y) + I32(BOOMER_KUWANGER_ENTRY + 4 + (I16(obj + OBJ_STEPS) >> 1) * 8);
            if (I16(obj + OBJ_STEPS) >= 24)
                U8(obj + OBJ_FACING) = 0x80;
            else
                U8(obj + OBJ_FACING) = 0;
            boomer_set5 = I32(BOOMER_SET) * FRAME_SIZE;
L14:;
            boomer_set5 += EFFECT_FRAMES;
L12:;
            object_set_frame(obj, boomer_set5);
L13:;
            U16(obj + OBJ_STEPS)++;
L11:;
            if (U8(obj + OBJ_STATE + 1) & 0x10) {
                e_anim_run(BOOMER_KUWANGER_SCRIPT2, part1);
                int32_t anim_cmd2 = U16(ANIM_CMD);
                switch ((uint16_t)anim_cmd2) {
                case 0:
                    goto L21;
                case 1:
                    I32(part1 + OBJ_X) += I32(part1 + OBJ_AIM_X);
                    I32(part1 + OBJ_Y) += I32(part1 + OBJ_AIM_Y);
                    object_step(part1);
                    U16(part1 + OBJ_STEPS)--;
                    if (I16(part1 + OBJ_STEPS) >= 1)
                        goto L21;
                    U16(part1 + OBJ_GIVE) = object_aim_dir(part1, I32(part1 + OBJ_X) + I32(part1 + OBJ_AIM_X), I32(part1 + OBJ_Y) + I32(part1 + OBJ_AIM_Y)) - 1;
                    I32(part1 + OBJ_ANIM_STEP)++;
                    goto L21;
                case 2: {
                    int32_t dir = object_aim_dir(part1, I32(obj + OBJ_BOXES + 0x18), I32(obj + OBJ_BOXES + 0x1C)) + 7;
                    int32_t n18 = (dir - U16(part1 + OBJ_GIVE)) & 0xF;
                    if (n18 >= 8) {
                        if (n18 <= 8) {
                            object_aim_at(part1, I32(obj + OBJ_BOXES + 0x18), I32(obj + OBJ_BOXES + 0x1C), 8);
                            U8(obj + OBJ_STATE + 1) |= 8;
                            if (U8(obj + OBJ_STATE) & 4) {
                                U16(obj + OBJ_STATE) &= ~0x8004;
                                U8(obj + OBJ_STATE + 1) |= 0x80;
                                U16(obj + OBJ_TIMER) = 0;
                                anim_goto(BOOMER_KUWANGER_SCRIPT, obj, 0x8000);
                            }
                            I32(part1 + OBJ_ANIM_STEP)++;
                            goto L22;
                        }
                        give = U16(part1 + OBJ_GIVE) + 1;
                    } else
                        give = U16(part1 + OBJ_GIVE) - 1;
                    U16(part1 + OBJ_GIVE) = (uint8_t)(give & 0xF);
L22:;
                    if (!(U8(obj + OBJ_STATE + 1) & 8)) {
                        I32(part1 + OBJ_X) += I32(AIM_DIRECTIONS + I16(part1 + OBJ_GIVE) * 8) * 3;
                        I32(part1 + OBJ_Y) += I32(AIM_DIRECTIONS_Y + I16(part1 + OBJ_GIVE) * 8) * 3;
                    }
                    int32_t n19 = I32(part1 + OBJ_X) - I32(obj + OBJ_X);
                    if (n19 < 0)
                        n19 = -n19;
                    if (n19 >= 28)
                        goto L21;
                    int32_t n20 = I32(part1 + OBJ_Y) - I32(obj + OBJ_Y);
                    if (n20 < 0)
                        n20 = -n20;
                    if (n20 >= 28)
                        goto L21;
                    break;
                }
                case 4:
                    I32(part1 + OBJ_X) += I32(part1 + OBJ_AIM_X);
                    I32(part1 + OBJ_Y) += I32(part1 + OBJ_AIM_Y);
                    object_step(part1);
                    U16(part1 + OBJ_STEPS)--;
                    if (I16(part1 + OBJ_STEPS) >= 1)
                        goto L21;
                    break;
                default:
                    goto L21;
                }
                U8(obj + OBJ_STATE + 1) &= ~0x18;
                U8(part1 + OBJ_FLAGS) &= ~8;
L21:;
                object_set_frame(part1, EFFECT_FRAMES + ((I16(part1 + OBJ_TIMER) >> 1) + I32(BOOMER_SET) + 33) * FRAME_SIZE);
                U16(part1 + OBJ_TIMER)++;
                if (I16(part1 + OBJ_TIMER) > 15)
                    U16(part1 + OBJ_TIMER) = 0;
                if (!(U8(part1 + OBJ_TIMER) & 7))
                    e_sound_play(0x6A);
                object_hurt_player(part1);
            }
            if (I32(PLAYER) == 13 && (!(U8(obj + OBJ_STATE) & 0x10) || I16(obj + OBJ_STEPS) >= 12)) {
                I32(PUSH_Y) = -12;
                I32(PUSH_X) = 0;
                U16(LAND_HIT) = ASM(0x035F87 /* layer_render */, PLAYER, 1, 0);
                I32(PLAYER + OBJ_Y) += I32(PUSH_Y);
                object_set_frame(PLAYER, X_FRAME_73);
                if (U8(LAND_HIT) & 0x20) {
                    U8(PLAYER_STATUS) |= 0x20;
                    if (U8(UPGRADES) & 4)
                        U16(PLAYER_ENERGY) -= 2;
                    else
                        U16(PLAYER_ENERGY) -= 4;
                    I32(PLAYER) = 3;
                }
            }
            if (I16(obj + OBJ_HITS) <= 32)
                meter_draw(0x12C, 56, I16(obj + OBJ_HITS), 32, BOSS_BAR_FRAME);
            e_object_flash(obj);
            if (U8(obj + OBJ_STATE) & 0x30)
                return;
            object_hurt_player(obj);
            return;
        }
        if (!(U8(obj + OBJ_FLAGS) & 0x10)) {
            I32(obj + 0xF) = 0;
            U8(obj + OBJ_FLAGS) |= 0x10;
            U16(part1 + OBJ_FLAGS) = 0;
            U16(part2 + OBJ_FLAGS) = 0;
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
            int32_t random3 = ASM0(0x072981 /* rand */) & 0x7F;
            I32(SPAWNER + OBJ_X) = I32(obj + OBJ_X) + random3 - 64;
            int32_t random4 = ASM0(0x072981 /* rand */) & 0x3F;
            I32(SPAWNER + OBJ_Y) = I32(obj + OBJ_Y) + random4 - 32;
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
                n21 = I32(obj + 0xF) - 64;
            } else
                n21 = 31 - I32(obj + 0xF);
            I32(LIGHT_NEXT) = (n21 >> 1) + 16;
            I32(obj + 0xF)++;
            return;
        }
        I32(LIGHT_NEXT) = 15;
        int32_t i = 0;
        uint32_t part_ = obj;
        while (i < I32(TYPE_SLOTS + I32(obj + OBJ_TYPE) * 4)) {
            U16(part_ + OBJ_FLAGS) = 0;
            U16(part_ + OBJ_STATE) = 0;
            i++;
            part_ += OBJ_SIZE;
        }
        if (I32(STAGE) > 8) {
            I32(I32(STAGE_SCROLL) + 0x1C) = I32(ROOM_RIGHT);
            U16(CAMERA_FREE) = 1;
            U16(CAMERA_FREE_Y) = 1;
            U8(part3 + OBJ_FLAGS) |= 0x10;
            I32(SPRITES_LOADED) = ASM0(I32(STAGE_LOAD_BOSS + I32(STAGE) * 4));
            I32(PLAYER) = 3;
            I32(PLAYER + OBJ_ANIM_STEP) = 0;
            e_music_play(0, 0);
            return;
        }
        U8(STAGES_DONE) |= 0x40;
        I32(PLAYER) = 14;
    } else {
        int32_t player_x = I32(PLAYER + OBJ_X);
        if (player_x < I32(obj + OBJ_CHECK_LEFT) || player_x > I32(obj + OBJ_CHECK_RIGHT))
            return;
        int32_t player_y = I32(PLAYER + OBJ_Y);
        if (player_y < I32(obj + OBJ_CHECK_TOP) || player_y > I32(obj + OBJ_CHECK_BOTTOM) || U16(CAMERA_SLIDING))
            return;
        if (!(U8(STAGES_DONE) & 0x40) || I32(STAGE) > 8) {
            int32_t type2 = I32(obj + OBJ_TYPE);
            I32(PALETTE_TYPE) = type2;
            palette_set_band(U16(TYPE_BANDS + type2 * 4), U16(TYPE_BANDS + 2 + type2 * 4));
            int32_t palette_type = I32(PALETTE_TYPE);
            palette_set_band(U16(TYPE_BANDS + palette_type * 4) + 1, U16(TYPE_BANDS + 2 + palette_type * 4) + 1);
            object_reset(obj, obj, 76, EFFECT_FRAMES + I32(BOOMER_SET) * FRAME_SIZE, 33);
            U16(obj + OBJ_FLAGS) |= 0x4082;
            U16(obj + OBJ_STATE) = 0;
            U8(obj + OBJ_STATE + 1) |= 0x80;
            U16(obj + OBJ_WEAPON) = 13;
            U16(obj + OBJ_DAMAGE) = 4;
            U8(obj + OBJ_FACING) = 0;
            U16(part1 + OBJ_DAMAGE) = 2;
            U16(CAMERA_FREE) = 0;
            U16(CAMERA_FREE_Y) = 0;
            return;
        }
        if (I32(PLAYER) != 3)
            return;
        U16(obj + OBJ_FLAGS) = 0;
        I32(PLAYER) = 9;
    }
    I32(PLAYER + OBJ_ANIM_STEP) = 0;
}

/* a water strider */
void enemy_34_amenhopper(uint32_t obj)
{
    int32_t n = 0, hopper_set = 0, hopper_set2 = 0, n2 = 0, hopper_set3 = 0, left = 0, n3 = 0;
    int32_t n4 = 0;

    if ((uint16_t)object_despawn_off(obj, obj) != 0)
        U8(obj + OBJ_FLAGS) |= 0x40;
    else if (U8(obj + OBJ_FLAGS) & 0x80) {
        if (I16(obj + OBJ_HITS) <= 0) {
            object_spawn(obj, 0);
            drop_random_item(obj);
            U8(obj + OBJ_FLAGS) &= ~0x8A;
        } else {
            if (U8(obj + OBJ_STATE) & 1) {
                if (U8(obj + OBJ_FACING) & 0x80)
                    n = -4;
                else
                    n = 4;
                I32(PUSH_X) = n;
                int32_t hit = ASM(0x035F87 /* layer_render */, obj, 1, 1);
                I32(obj + OBJ_X) += I32(PUSH_X);
                int32_t push_y = I32(PUSH_Y);
                I32(obj + OBJ_Y) += push_y;
                I32(obj + OBJ_BOTTOM) += push_y;
                U16(LAND_HIT) = (uint8_t)(hit & 4);
                if ((map_attr_at(I32(obj + OBJ_X), I32(obj + OBJ_BOTTOM), 1) >> 8) & 0x10) {
                    I32(obj + OBJ_Y) -= I32(obj + OBJ_BOTTOM) & 0xF;
                    I32(obj + OBJ_SPEED_X) = 0;
                    I32(obj + OBJ_SPEED_Y) = 0;
                    U16(LAND_HIT) |= 0x1004;
                }
                if (I32(PUSH_Y) >= 0)
                    hopper_set = I32(HOPPER_SET) + 3;
                else
                    hopper_set = I32(HOPPER_SET) + 2;
                object_set_frame(obj, EFFECT_FRAMES + hopper_set * FRAME_SIZE);
                if (!(U8(LAND_HIT) & 4))
                    goto L1;
                U8(obj + OBJ_STATE) &= ~1;
                if (U8(LAND_HIT_HIGH) & 0x10)
                    hopper_set2 = I32(HOPPER_SET) + 5;
                else
                    hopper_set2 = I32(HOPPER_SET) + 4;
            } else if (U8(obj + OBJ_STATE) & 2) {
                int32_t steps = U16(obj + OBJ_STEPS);
                U16(obj + OBJ_STEPS) = steps + 1;
                if (!(steps & 3)) {
                    if (U8(obj + OBJ_FACING) & 0x80)
                        n2 = 1;
                    else
                        n2 = -1;
                    I32(obj + OBJ_SPEED_X) += n2;
                }
                I32(PROBE_DY) = -8;
                I32(PROBE_H) = 8;
                I32(PUSH_X) = I32(obj + OBJ_SPEED_X);
                U16(LAND_HIT) = ASM(0x035F87 /* layer_render */, obj, 1, 0);
                I32(obj + OBJ_X) += I32(PUSH_X);
                if (U8(obj + OBJ_STEPS) & 2)
                    hopper_set3 = I32(HOPPER_SET) + 6;
                else
                    hopper_set3 = I32(HOPPER_SET) + 7;
                object_set_frame(obj, EFFECT_FRAMES + hopper_set3 * FRAME_SIZE);
                if (I32(obj + OBJ_SPEED_X))
                    goto L1;
                U8(obj + OBJ_STATE) &= ~2;
                hopper_set2 = I32(HOPPER_SET) + 1;
            } else {
                e_anim_run(AMENHOPPER_SCRIPT, obj);
                int32_t anim_cmd = U16(ANIM_CMD);
                switch ((uint16_t)anim_cmd) {
                case 0:
                    goto L1;
                case 1: {
                    int32_t x_ = I32(obj + OBJ_X);
                    if (x_ >= I32(obj + OBJ_CHECK_LEFT) && (x_ > I32(obj + OBJ_CHECK_RIGHT) || I32(PLAYER + OBJ_X) - I32(obj + OBJ_X) <= 0))
                        U8(obj + OBJ_FACING) = 0x80;
                    else
                        U8(obj + OBJ_FACING) = 0;
                    object_set_frame(obj, EFFECT_FRAMES + I32(HOPPER_SET) * FRAME_SIZE);
                    if (ASM0(0x072981 /* rand */) & 0x1F)
                        goto L1;
                    object_spawn(obj, 68);
                    goto L1;
                }
                case 2: {
                    U16(LAND_HIT) = ((map_attr_at(I32(obj + OBJ_X), I32(obj + OBJ_BOTTOM), 1) >> 8) & 0x10) << 8;
                    if (U8(obj + OBJ_FACING) & 0x80)
                        left = I32(obj + OBJ_LEFT) - 8;
                    else
                        left = I32(obj + OBJ_RIGHT) + 8;
                    int32_t ground = map_attr_at(left, I32(obj + OBJ_BOTTOM) - 1, 1) & 0x80;
                    U16(LAND_HIT) |= (uint8_t)ground;
                    if (U8(LAND_HIT_HIGH) & 0x10 && !(U8(LAND_HIT) & 0x80)) {
                        if (U8(obj + OBJ_FACING) & 0x80)
                            n3 = -8;
                        else
                            n3 = 8;
                        I32(PUSH_X) = n3;
                        I32(obj + OBJ_SPEED_X) = n3;
                        ASM(0x035F87 /* layer_render */, obj, 1, 0);
                        I32(obj + OBJ_X) += I32(PUSH_X);
                        U16(obj + OBJ_STEPS) = 0;
                        object_set_frame(obj, EFFECT_FRAMES + (I32(HOPPER_SET) + 6) * FRAME_SIZE);
                        U8(obj + OBJ_STATE) |= 2;
                        goto L1;
                    }
                    if (U8(obj + OBJ_FACING) & 0x80)
                        n4 = -4;
                    else
                        n4 = 4;
                    I32(PUSH_X) = n4;
                    I32(PUSH_Y) = -10;
                    ASM(0x035F87 /* layer_render */, obj, 1, 1);
                    I32(obj + OBJ_X) += I32(PUSH_X);
                    I32(obj + OBJ_Y) += I32(PUSH_Y);
                    object_set_frame(obj, EFFECT_FRAMES + (I32(HOPPER_SET) + 2) * FRAME_SIZE);
                    U8(obj + OBJ_STATE) |= 1;
                    goto L1;
                }
                default:
                    goto L1;
                }
            }
            object_set_frame(obj, EFFECT_FRAMES + hopper_set2 * FRAME_SIZE);
            I32(obj + OBJ_ANIM_STEP)++;
L1:;
            object_hurt_player(obj);
        }
    } else if ((uint16_t)spawn_in_view(obj) != 0) {
        int32_t type = I32(obj + OBJ_TYPE);
        I32(PALETTE_TYPE) = type;
        palette_set_band(U16(TYPE_BANDS + type * 4), U16(TYPE_BANDS + 2 + type * 4));
        object_reset(obj, obj, 52, EFFECT_FRAMES + I32(HOPPER_SET) * FRAME_SIZE, 2);
        U8(obj + OBJ_FLAGS) |= 0x8A;
        U16(obj + OBJ_STATE) = 0;
        U16(obj + OBJ_WEAPON) = 3;
        U16(obj + OBJ_DAMAGE) = 2;
        I32(obj + OBJ_SPEED_X) = 0;
        I32(obj + OBJ_SPEED_Y) = 0;
        I32(obj + OBJ_ANIM_STEP) = 0;
    }
}

void wall_cannon_down(uint32_t obj, uint32_t b)
{
    I32(obj + OBJ_Y) += b;
    object_set_frame(obj, U32(obj + OBJ_FRAME));
    int32_t bottom = I32(obj + OBJ_BOTTOM);
    if (bottom > I32(obj + OBJ_CHECK_BOTTOM))
        I32(obj + OBJ_Y) = I32(obj + OBJ_CHECK_BOTTOM) - (bottom - I32(obj + OBJ_Y));
}

void wall_cannon_up(uint32_t obj, uint32_t b)
{
    I32(obj + OBJ_Y) -= b;
    object_set_frame(obj, U32(obj + OBJ_FRAME));
    int32_t top = I32(obj + OBJ_TOP);
    if (top < I32(obj + OBJ_CHECK_TOP))
        I32(obj + OBJ_Y) = I32(obj + OBJ_CHECK_TOP) + (I32(obj + OBJ_Y) - top);
}

/* a cannon that slides on a wall */
void enemy_3A_wall_cannon(uint32_t obj)
{
    int32_t n2 = 0, n4 = 0, n5 = 0;

    if ((uint16_t)object_despawn_off(obj, obj) != 0)
        U8(obj + OBJ_FLAGS) |= 0x40;
    else if (U8(obj + OBJ_FLAGS) & 0x80) {
        if (I16(obj + OBJ_HITS) <= 0) {
            object_spawn(obj, 0);
            drop_random_item(obj);
            U16(obj + OBJ_FLAGS) = 64;
        } else {
            e_anim_run(WALL_CANNON_SCRIPT, obj);
            int32_t n = I32(PLAYER + OBJ_Y) - I32(obj + OBJ_Y);
            U8(obj + OBJ_STATE) ^= 2;
            if (U16(ANIM_CMD) != 3 && U16(ANIM_CMD) != 4 && U8(obj + OBJ_STATE) & 2) {
                if (n >= 0) {
                    if (n <= 1)
                        n2 = n;
                    else
                        n2 = 1;
                    wall_cannon_down(obj, n2);
                } else {
                    int32_t n3 = -n;
                    if (n3 > 1)
                        n3 = 1;
                    wall_cannon_up(obj, n3);
                }
            }
            if (I32(SHOOTING) && !(U8(obj + OBJ_STATE) & 1)) {
                if (n >= 0)
                    n4 = n;
                else
                    n4 = -n;
                if (n4 <= 30) {
                    if (n >= 0) {
                        anim_goto(WALL_CANNON_SCRIPT, obj, 0x8002);
                        I32(obj + OBJ_Y) -= 3;
                    } else {
                        anim_goto(WALL_CANNON_SCRIPT, obj, 0x8003);
                        I32(obj + OBJ_Y) += 3;
                    }
                }
            }
            int32_t anim_cmd = U16(ANIM_CMD) - 1;
            if ((uint16_t)anim_cmd <= 3) {
                switch ((uint16_t)anim_cmd) {
                case 0:
                    if (n < 0)
                        n = -n;
                    if (n > 2)
                        goto L1;
                    anim_goto(WALL_CANNON_SCRIPT, obj, 0x8001);
                    U16(obj + OBJ_STEPS) = 5;
                    goto L1;
                case 1:
                    U8(obj + OBJ_STATE) |= 1;
                    U16(obj + OBJ_STEPS)--;
                    if (I16(obj + OBJ_STEPS) > 0)
                        goto L1;
                    anim_goto(WALL_CANNON_SCRIPT, obj, 0x8000);
                    if (U8(obj + OBJ_FACING))
                        n5 = -4;
                    else
                        n5 = 4;
                    I32(obj + OBJ_AIM_X) = n5;
                    object_spawn(obj, 41);
                    I32(obj + OBJ_AIM_X) = 0;
                    U8(obj + OBJ_STATE) &= ~1;
                    goto L1;
                case 2:
                    wall_cannon_up(obj, 3);
                    break;
                case 3:
                    wall_cannon_down(obj, 3);
                    break;
                }
                object_set_frame(obj, U32(obj + OBJ_FRAME));
            }
L1:;
            object_hurt_player(obj);
        }
    } else if ((uint16_t)spawn_in_view(obj) != 0) {
        int32_t type = I32(obj + OBJ_TYPE);
        I32(PALETTE_TYPE) = type;
        palette_set_band(U16(TYPE_BANDS + type * 4), U16(TYPE_BANDS + 2 + type * 4));
        object_reset(obj, obj, 58, EFFECT_FRAMES + I32(WALCANON_SET) * FRAME_SIZE, 3);
        U8(obj + OBJ_FLAGS) |= 0x8A;
        U16(obj + OBJ_STATE) = 0;
        U16(obj + OBJ_WEAPON) = 3;
        U16(obj + OBJ_DAMAGE) = 1;
    }
}

/* a capsule: Dr. Light talks and gives an upgrade */
void enemy_31_light_capsule(uint32_t obj)
{
    uint32_t part1 = obj + OBJ_SIZE;
    uint32_t part2 = obj + 2 * OBJ_SIZE;
    uint32_t part3 = obj + 3 * OBJ_SIZE;
    uint32_t part4 = obj + 4 * OBJ_SIZE;
    int32_t gone = 0, n = 0, n2 = 0, n3 = 0, lite_set = 0, lite_set2 = 0, n4 = 0, lite_set3 = 0;
    int32_t lite_set4 = 0, lite_set5 = 0, lite_set6 = 0, seen = 0;

    if (I32(PLAYER) != 20) {
        if (I32(STAGE) != 5 && I32(STAGE) != 8)
            gone = object_despawn_off(obj, obj);
        else
            gone = object_despawn_off_x(obj, obj);
        if ((uint16_t)gone != 0) {
            U8(obj + OBJ_FLAGS) |= 0x40;
            return;
        }
    }
    if (U8(obj + OBJ_FLAGS) & 0x80) {
        object_save_box(obj);
        object_save_box(part1);
        object_save_box(part3);
        e_anim_run(LIGHT_CAPSULE_SCRIPT, obj);
        int32_t anim_cmd = U16(ANIM_CMD) - 1;
        if ((uint16_t)anim_cmd <= 13) {
            switch ((uint16_t)anim_cmd) {
            case 0:
                if (!(U8(part3 + OBJ_FLAGS2) & 2))
                    goto L1;
                U16(part3 + OBJ_FLAGS) &= ~0x201;
                I32(obj + OBJ_ANIM_STEP)++;
                U16(obj + OBJ_TIMER) = 0;
                I32(PLAYER) = 12;
                I32(PLAYER + OBJ_ANIM_STEP) = 0;
                U8(PLAYER + OBJ_FACING) = U8(obj + OBJ_FACING);
                I32(PLAYER + OBJ_SPEED_X) = 0;
                I32(PLAYER + OBJ_SPEED_Y) = 2;
                U16(CAMERA_FREE) = 0;
                U16(CAMERA_SLIDING) = 1;
                I32(CAMERA_TARGET_X) = I32(obj + OBJ_CHECK_LEFT);
                U16(CAMERA_FREE_Y) = 0;
                U16(CAMERA_SLIDING_Y) = 1;
                I32(CAMERA_TARGET_Y) = I32(obj + OBJ_CHECK_TOP);
                n = 3;
                goto L2;
            case 1:
                if (!U16(CAMERA_SLIDING) && !U16(CAMERA_SLIDING_Y))
                    I32(obj + OBJ_ANIM_STEP)++;
                U16(part3 + OBJ_TIMER) = 0;
                goto L1;
            case 2:
                if (I16(part3 + OBJ_TIMER) < 8) {
                    object_set_frame(part3, EFFECT_FRAMES + ((I16(part3 + OBJ_TIMER) >> 1) + I32(LITE_SET) + 19) * FRAME_SIZE);
                    goto L3;
                }
                if (I16(part3 + OBJ_TIMER) >= 28) {
                    U8(part4 + OBJ_FLAGS) &= ~8;
                    U8(part3 + OBJ_FLAGS) |= 8;
                    if (I32(STAGE) != 3) {
                        n2 = EFFECT_FRAMES;
                        n3 = I32(LITE_SET) * FRAME_SIZE + 0x2C0;
                    } else {
                        n2 = I32(LITE_SET) * FRAME_SIZE + 0x4D0;
                        n3 = EFFECT_FRAMES;
                    }
                    object_set_frame(part3, n3 + n2);
                    goto L4;
                }
                if (U8(part3 + OBJ_TIMER) & 2) {
                    if (I16(part3 + OBJ_TIMER) > 11) {
                        U8(part3 + OBJ_FLAGS) |= 8;
                        if (I32(STAGE) != 3)
                            lite_set = I32(LITE_SET) + 5;
                        else
                            lite_set = I32(LITE_SET) + 11;
                        object_set_frame(part3, EFFECT_FRAMES + (((I16(part3 + OBJ_TIMER) - 12) >> 2) + lite_set) * FRAME_SIZE);
                    }
                    U8(part4 + OBJ_FLAGS) |= 8;
                    if (I32(STAGE) != 3)
                        lite_set2 = I32(LITE_SET) + 10;
                    else
                        lite_set2 = I32(LITE_SET) + 16;
                    object_set_frame(part4, EFFECT_FRAMES + lite_set2 * FRAME_SIZE);
                } else {
                    U8(part3 + OBJ_FLAGS) &= ~8;
                    U8(part4 + OBJ_FLAGS) &= ~8;
                }
                if ((uint8_t)(U16(part3 + OBJ_TIMER) & 3) != 3)
                    goto L3;
                I32(part4 + OBJ_Y) -= 8;
                goto L3;
            case 3: {
                switch (I32(STAGE)) {
                case 2:
                    n4 = 3;
                    break;
                case 3:
                    n4 = 4;
                    break;
                case 4:
                    n4 = 5;
                    break;
                case 5:
                    n4 = 6;
                    break;
                default:
                    n4 = 7;
                    break;
                }
                uint32_t said = ASM(0x015248 /* dialog_run */, n4, U16(ANIM_FRAME));
                if ((said >> 8) & 0x40) {
                    int32_t n5 = said & 0x3FFF;
                    if (n5) {
                        U8(part3 + OBJ_FLAGS) |= 8;
                        if (I32(STAGE) != 3)
                            lite_set3 = I32(LITE_SET) + 5;
                        else
                            lite_set3 = I32(LITE_SET) + 11;
                        object_set_frame(part3, EFFECT_FRAMES + (n5 + lite_set3 + 2) * FRAME_SIZE);
                    } else
                        U8(part3 + OBJ_FLAGS) &= ~8;
                }
                if (!((said >> 8) & 0x80))
                    goto L1;
                U16(part3 + OBJ_TIMER) = 0;
                goto L4;
            }
            case 4:
                if (I16(part3 + OBJ_TIMER) >= 16) {
                    if (I16(part3 + OBJ_TIMER) >= 20) {
                        U8(part4 + OBJ_FLAGS) &= ~8;
                        U16(part3 + OBJ_FLAGS) &= ~0x208;
                        object_set_frame(part3, EFFECT_FRAMES + (I32(LITE_SET) + 22) * FRAME_SIZE);
                        object_save_box(part3);
                        U8(part3 + OBJ_FLAGS) |= 1;
                        I32(PLAYER) = 3;
                        I32(PLAYER + OBJ_ANIM_STEP) = 0;
                        U16(CAMERA_FREE) = 1;
                        U16(CAMERA_FREE_Y) = 1;
                        I32(obj + OBJ_ANIM_STEP)++;
                        n = 0;
                        goto L2;
                    }
                    if (!(U8(part3 + OBJ_TIMER) & 3))
                        I32(part4 + OBJ_Y) += 8;
                    U8(part3 + OBJ_FLAGS) &= ~8;
                    if (U8(part3 + OBJ_TIMER) & 2) {
                        U8(part4 + OBJ_FLAGS) |= 8;
                        I32(part4 + OBJ_X) = I32(obj + OBJ_BOXES + 0x18);
                        I32(part4 + OBJ_Y) = I32(obj + OBJ_BOXES + 0x1C);
                        if (I32(STAGE) != 3)
                            lite_set4 = I32(LITE_SET) + 10;
                        else
                            lite_set4 = I32(LITE_SET) + 16;
                        object_set_frame(part4, EFFECT_FRAMES + lite_set4 * FRAME_SIZE);
                        goto L3;
                    }
                } else {
                    if (!(U8(part3 + OBJ_TIMER) & 3))
                        I32(part4 + OBJ_Y) += 8;
                    if (U8(part3 + OBJ_TIMER) & 2) {
                        U8(part3 + OBJ_FLAGS) |= 8;
                        if (I32(STAGE) != 3)
                            lite_set5 = I32(LITE_SET) + 5;
                        else
                            lite_set5 = I32(LITE_SET) + 11;
                        object_set_frame(part3, EFFECT_FRAMES + (((15 - I16(part3 + OBJ_TIMER)) >> 2) + lite_set5) * FRAME_SIZE);
                        U8(part4 + OBJ_FLAGS) |= 8;
                        if (I32(STAGE) != 3)
                            lite_set6 = I32(LITE_SET) + 10;
                        else
                            lite_set6 = I32(LITE_SET) + 16;
                        object_set_frame(part4, EFFECT_FRAMES + lite_set6 * FRAME_SIZE);
                        goto L3;
                    }
                    U8(part3 + OBJ_FLAGS) &= ~8;
                }
                U8(part4 + OBJ_FLAGS) &= ~8;
                goto L3;
            case 5:
                if (!(U8(part3 + OBJ_FLAGS2) & 2))
                    goto L1;
                U16(part3 + OBJ_FLAGS) &= ~0x201;
                I32(obj + OBJ_ANIM_STEP)++;
                U16(obj + OBJ_TIMER) = 3;
                U16(obj + OBJ_STEPS) = 0;
                U16(obj + OBJ_GIVE) = 0;
                I32(obj + 0xF) = 0;
                I32(PLAYER) = 12;
                I32(PLAYER + OBJ_ANIM_STEP) = 0;
                U8(PLAYER + OBJ_FACING) = U8(obj + OBJ_FACING);
                I32(PLAYER + OBJ_SPEED_X) = 0;
                I32(PLAYER + OBJ_SPEED_Y) = 2;
                I32(PLAYER + OBJ_X) = I32(obj + OBJ_X);
                object_set_frame(PLAYER, I32(PLAYER + OBJ_FRAME));
                goto L5;
            case 6:
                if (!(U8(PLAYER + OBJ_FLAGS2) & 4))
                    goto L1;
                I32(obj + OBJ_ANIM_STEP)++;
                switch (I32(STAGE)) {
                case 2:
                    U8(UPGRADES) |= 2;
                    break;
                case 3:
                    U8(UPGRADES) |= 0x10;
                    break;
                case 4:
                    U8(UPGRADES) |= 8;
                    break;
                case 5:
                    U8(UPGRADES) |= 1;
                    break;
                case 8:
                    U8(UPGRADES) |= 4;
                    break;
                }
                e_x_frames_load((uint8_t)(U16(UPGRADES) & 0xF));
                I32(WEAPON) = 0;
                ASM(0x033276 /* weapon_load */, 0);
                ASM0(0x0334EA /* win_sound_load */);
                palette_set_band(I32(WEAPON_BANDS + I32(WEAPON) * 4), 8);
                palette_set_band(I32(WEAPON_BANDS + I32(WEAPON) * 4) + 2, 10);
                e_sound_play(63);
                goto L6;
            case 7:
                if (I16(obj + OBJ_STEPS) >= 32) {
                    U16(obj + OBJ_STEPS) = 0;
                    int32_t give = U16(obj + OBJ_GIVE);
                    U16(obj + OBJ_GIVE)++;
                    if ((uint16_t)give > 4) {
                        int32_t type = I32(obj + OBJ_TYPE);
                        palette_set_band(U16(TYPE_BANDS + type * 4) + 3, U16(TYPE_BANDS + 2 + type * 4));
                        palette_set_band(I32(WEAPON_BANDS + I32(WEAPON) * 4), 8);
                        I32(obj + OBJ_ANIM_STEP)++;
                        goto L7;
                    }
                    switch ((uint16_t)give) {
                    case 0:
                        goto L8;
                    case 1: case 2:
                        goto L7;
                    case 3:
                        goto L9;
                    case 4:
                        goto L10;
                    }
                } else {
                    if (U16(obj + OBJ_GIVE) == 2 && U16(obj + OBJ_STEPS) == 24) {
                        I32(SPAWNER + OBJ_X) = I32(part1 + OBJ_X);
                        I32(SPAWNER + OBJ_Y) = I32(part1 + OBJ_Y) - 72;
                        U8(SPAWNER + OBJ_FACING) = U8(part1 + OBJ_FACING);
                        object_spawn(SPAWNER, 81);
                    }
                    if (U16(obj + OBJ_GIVE) == 3 && !(U8(obj + OBJ_STEPS) & 0xF)) {
                        I32(SPAWNER + OBJ_X) = I32(part1 + OBJ_X);
                        I32(SPAWNER + OBJ_Y) = I32(part1 + OBJ_Y);
                        U8(SPAWNER + OBJ_FACING) = U8(part1 + OBJ_FACING);
                        object_spawn(SPAWNER, 36);
                    }
                    if (I16(obj + OBJ_STEPS) & I16(obj + OBJ_TIMER))
                        goto L11;
                    int32_t type2 = I32(obj + OBJ_TYPE);
                    palette_set_band(U16(TYPE_BANDS + type2 * 4) + I32(VENT_FRAMES + (I32(obj + 0xF) & 3) * 4) + 3, U16(TYPE_BANDS + 2 + type2 * 4));
                    palette_set_band(U16(TYPE_BANDS + I32(obj + OBJ_TYPE) * 4) + I32(VENT_FRAMES + (I32(obj + 0xF) & 3) * 4), 8);
                    I32(obj + 0xF)++;
                    I32(SPAWNER + OBJ_Y) = I32(part1 + OBJ_BOXES + 0x14);
                    U8(SPAWNER + OBJ_FACING) = U8(part1 + OBJ_FACING);
                    int32_t random = ASM0(0x072981 /* rand */) & 3;
                    switch (random) {
                    case 0:
                        goto L12;
                    case 1:
                        goto L13;
                    case 2:
                        goto L14;
                    case 3:
                        break;
                    default:
                        goto L11;
                    }
                }
                break;
            case 8:
                U16(obj + OBJ_STATE) = 0;
                goto L1;
            case 9:
                U8(SCRIPT_KEYS) = 0;
                U8(SCRIPT_KEYS2) = 0;
                I32(PLAYER) = 3;
                I32(PLAYER + OBJ_ANIM_STEP) = 0;
                goto L1;
            case 10:
                if (I32(STAGE) != 2 && I32(STAGE) != 4 && I32(STAGE) != 5 && I32(STAGE) != 3 && I32(STAGE) == 8) {
                    I32(SHAKE_TIME) = 24;
                    e_sound_play(0x72);
                }
                U16(obj + OBJ_TIMER) = 0;
                goto L4;
            case 11:
                I32(obj + OBJ_SPEED_Y) = 0;
                if (I32(obj + OBJ_CHECK_BOTTOM) + 1 < I32(obj + OBJ_BOTTOM)) {
                    U16(obj + OBJ_TIMER)++;
                    if (I16(obj + OBJ_TIMER) > 24) {
                        I32(obj + OBJ_SPEED_Y) = -2;
                        int32_t random2 = ASM0(0x072981 /* rand */) & 0x1F;
                        I32(SPAWNER + OBJ_X) = random2 + I32(obj + OBJ_X) - 16;
                        I32(SPAWNER + OBJ_Y) = I32(obj + OBJ_CHECK_BOTTOM);
                        I32(SPAWNER + OBJ_AIM_X) = 0;
                        I32(SPAWNER + OBJ_AIM_Y) = 0;
                        U8(SPAWNER + OBJ_FACING) = 0;
                        object_spawn(SPAWNER, 4);
                    }
                } else {
                    I32(obj + OBJ_BOTTOM) = I32(obj + OBJ_CHECK_BOTTOM) + 1;
                    I32(obj + OBJ_ANIM_STEP)++;
                }
                I32(obj + OBJ_Y) += I32(obj + OBJ_SPEED_Y);
                goto L1;
            case 12: {
                switch (U16(obj + OBJ_TIMER)) {
                case 8:
                    object_spawn(SPAWNER, 80);
                    break;
                case 24:
                    object_set_frame(PLAYER, X_FRAME_80);
                    break;
                case 40:
                    object_spawn(SPAWNER, 82);
                    break;
                default:
                    goto L15;
                }
L15:;
                U16(obj + OBJ_TIMER)++;
                if (I16(obj + OBJ_TIMER) <= 80)
                    goto L1;
                U8(SCRIPT_KEYS) = 0;
                U8(SCRIPT_KEYS2) = 0;
                I32(PLAYER) = 20;
                I32(PLAYER + OBJ_ANIM_STEP) = 0;
                U16(obj + OBJ_TIMER) = 0;
                int32_t weapon = I32(WEAPON);
                I32(obj + OBJ_ANIM_STEP)++;
                ASM(0x03330D /* weapon_sounds_load */, weapon);
                goto L6;
            }
            case 13: {
                U8(SCRIPT_KEYS) = 0;
                U8(SCRIPT_KEYS2) = 0;
                int32_t stage = I32(STAGE);
                switch (stage) {
                case 0: case 1:
                    goto L16;
                case 2:
                    U8(SCRIPT_KEYS) = 1;
                    if (I16(obj + OBJ_TIMER) > 39 && U8(PLAYER + 0x81) & 0x40)
                        goto L16;
                    if (I16(obj + OBJ_TIMER) <= 38)
                        goto L17;
                    U8(SCRIPT_KEYS2) = 16;
                    goto L17;
                case 3:
                    if (I16(obj + OBJ_TIMER) >= 10) {
                        if (I16(obj + OBJ_TIMER) >= 11) {
                            if (I16(obj + OBJ_TIMER) <= 28)
                                goto L17;
                            goto L16;
                        }
                        U8(KEYS2_HELD) |= 8;
                        goto L17;
                    }
                    break;
                case 4:
                    if (I16(obj + OBJ_TIMER) < 32) {
                        U8(SCRIPT_KEYS) = 1;
                        goto L17;
                    }
                    if (I16(obj + OBJ_TIMER) >= 33) {
                        if (I32(CHARGE_LEVEL) >= 3)
                            goto L16;
                        U8(SCRIPT_KEYS) = 32;
                        goto L17;
                    }
                    U8(SCRIPT_KEYS) = 0xA0;
                    goto L17;
                case 5:
                    if (I16(obj + OBJ_TIMER) >= 20) {
                        if (I16(obj + OBJ_TIMER) >= 21) {
                            if (U8(PLAYER + 0x81) & 0x20)
                                goto L16;
                            U8(SCRIPT_KEYS) = 16;
                            goto L17;
                        }
                        U8(SCRIPT_KEYS) = 80;
                        goto L17;
                    }
                    break;
                case 8:
                    if (I16(obj + OBJ_TIMER) >= 20)
                        goto L16;
                    break;
                default:
                    goto L16;
                }
                U8(SCRIPT_KEYS) = 2;
                goto L17;
L16:;
                I32(obj + OBJ_ANIM_STEP)++;
L17:;
                U16(obj + OBJ_TIMER)++;
                goto L1;
            }
            case 14:
                goto L12;
            case 15:
                goto L13;
            case 16:
                goto L14;
            case 17:
                break;
            case 18:
                goto L8;
            case 19: case 20:
                goto L7;
            case 21:
                goto L9;
            case 22:
                goto L10;
            }
            int32_t n6 = I32(part1 + OBJ_BOXES + 0x28);
            goto L18;
L14:;
            n6 = I32(part1 + OBJ_BOXES + 0x20);
            goto L18;
L13:;
            n6 = I32(part1 + OBJ_BOXES + 0x18);
            goto L18;
L12:;
            n6 = I32(part1 + OBJ_BOXES + 0x10);
L18:;
            I32(SPAWNER + OBJ_X) = n6;
            object_spawn(SPAWNER, 35);
L11:;
            U16(obj + OBJ_STEPS)++;
            goto L1;
L10:;
            U16(obj + OBJ_TIMER) = 3;
            goto L1;
L9:;
            U16(obj + OBJ_TIMER) = 1;
            object_spawn(SPAWNER, 79);
            goto L5;
L8:;
            U16(obj + OBJ_TIMER) = 1;
            goto L1;
L7:;
            U16(obj + OBJ_TIMER) = 0;
            goto L1;
L6:;
            goto L1;
L3:;
            U16(part3 + OBJ_TIMER)++;
            goto L1;
L4:;
            I32(obj + OBJ_ANIM_STEP)++;
            goto L1;
L2:;
            e_music_play(n, 0);
L5:;
        }
L1:;
        capsule_draw(obj);
    } else if ((I32(STAGE) != 2 || !(U8(UPGRADES) & 2)) && (I32(STAGE) != 4 || !(U8(UPGRADES) & 8)) && (I32(STAGE) != 5 || !(U8(UPGRADES) & 1)) && (I32(STAGE) != 8 || !(U8(UPGRADES) & 4))) {
        if (I32(STAGE) == 3) {
            if (U16(UPGRADES) != 15 || I32(LIVES) < 10 || I32(PLAYER_ENERGY_MAX) < 32 || I16(PLAYER_ENERGY) < 32)
                return;
            int32_t stages_done = I32(STAGES_DONE);
            for (int32_t n7 = 4; n7 < 36; n7 += 4) {
                if (!(I32(BIT_MASKS + n7) & stages_done) || I32(WEAPON_ENERGY + n7) < 28)
                    return;
            }
        }
        if (I32(STAGE) != 8) {
            if (I32(STAGE) != 5)
                seen = spawn_in_view(obj);
            else
                seen = spawn_in_view_x(obj, 0);
        } else if (U8(obj + OBJ_STATE) & 0x20)
            seen = 1;
        else
            seen = 0;
        if ((uint16_t)seen != 0) {
            int32_t type3 = I32(obj + OBJ_TYPE);
            I32(PALETTE_TYPE) = type3;
            palette_set_band(U16(TYPE_BANDS + type3 * 4) + 3, U16(TYPE_BANDS + 2 + type3 * 4));
            object_reset(obj, obj, 49, EFFECT_FRAMES + (I32(LITE_SET) + 17) * FRAME_SIZE, 0);
            U8(obj + OBJ_FLAGS2) = 0;
            U8(obj + OBJ_FLAGS) &= 0x40;
            U8(obj + OBJ_FLAGS) |= 0x89;
            I32(obj + OBJ_SPEED_X) = 0;
            I32(obj + OBJ_SPEED_Y) = 0;
            U16(obj + OBJ_WEAPON) = 5;
            U16(part1 + OBJ_FLAGS) = 0;
            U8(part1 + OBJ_FLAGS) |= 0x89;
            I32(part1 + OBJ_TYPE) = 49;
            U8(part1 + OBJ_FACING) = U8(obj + OBJ_FACING);
            I32(part1 + OBJ_SPEED_X) = 0;
            I32(part1 + OBJ_SPEED_Y) = 0;
            U16(part2 + OBJ_FLAGS) = 0;
            U8(part2 + OBJ_FLAGS) |= 0x88;
            U8(part2 + OBJ_FACING) = U8(obj + OBJ_FACING);
            U16(part2 + OBJ_TIMER) = 0;
            U16(part3 + OBJ_FLAGS) = 0;
            U8(part3 + OBJ_FLAGS) |= 0x89;
            I32(part3 + OBJ_TYPE) = 49;
            U8(part3 + OBJ_FACING) = U8(obj + OBJ_FACING);
            U32(part3 + OBJ_FRAME) = EFFECT_FRAMES + (I32(LITE_SET) + 19) * FRAME_SIZE;
            I32(part3 + OBJ_SPEED_X) = 0;
            I32(part3 + OBJ_SPEED_Y) = 0;
            U8(part4 + OBJ_FACING) = U8(obj + OBJ_FACING);
            capsule_draw(obj);
            I32(obj + OBJ_ANIM_STEP) = 0;
        }
    }
}
