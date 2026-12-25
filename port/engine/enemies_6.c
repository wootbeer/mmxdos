/* Made by tools/port_asm.py from the machine code of MMXRUN.EXE (06027A-06FFAC): not to be edited. */
#include "enemies.h"

/* its five parts */
void tombot_draw(uint32_t obj)
{
    uint32_t part1 = obj + OBJ_SIZE;
    uint32_t part2 = obj + 2 * OBJ_SIZE;
    uint32_t part3 = obj + 3 * OBJ_SIZE;
    uint32_t part4 = obj + 4 * OBJ_SIZE;

    object_set_frame(part1, U32(part1 + OBJ_FRAME));
    I32(obj + OBJ_X) = I32(part1 + OBJ_X);
    I32(obj + OBJ_Y) = I32(part1 + OBJ_Y);
    U8(obj + OBJ_FACING) = U8(part1 + OBJ_FACING);
    object_set_frame(obj, U32(obj + OBJ_FRAME));
    I32(part2 + OBJ_X) = I32(part1 + OBJ_X);
    I32(part2 + OBJ_Y) = I32(part1 + OBJ_Y);
    U8(part2 + OBJ_FACING) = U8(part1 + OBJ_FACING);
    object_set_frame(part2, U32(part2 + OBJ_FRAME));
    object_set_frame(part3, EFFECT_FRAMES + (I32(DRGNFLY_SET) + 3) * FRAME_SIZE);
    I32(part4 + OBJ_X) = I32(part3 + OBJ_X);
    I32(part4 + OBJ_Y) = I32(part3 + OBJ_Y);
    U8(part4 + OBJ_FACING) = U8(part3 + OBJ_FACING);
    object_set_frame(part4, EFFECT_FRAMES + (I32(DRGNFLY_SET) + (I16(part1 + OBJ_TIMER) >> 2) % 3 + 4) * FRAME_SIZE);
}

/* throws a piece: speed x, y, frame */
void crag_man_piece(uint32_t a, uint32_t b, uint32_t c)
{
    I32(SPAWNER + OBJ_FRAME) = c;
    I32(SPAWNER + OBJ_AIM_X) = a;
    I32(SPAWNER + OBJ_AIM_Y) = b;
    object_spawn(SPAWNER, 40);
}

/* a stone man: falls as a rock, then stands up */
void enemy_35_crag_man(uint32_t obj)
{
    int32_t n2 = 0, rockman_set = 0, n4 = 0, n5 = 0, n6 = 0;

    if ((uint16_t)object_despawn_off(obj, obj) != 0)
        U8(obj + OBJ_FLAGS) |= 0x40;
    else if (U8(obj + OBJ_FLAGS) & 0x80) {
        if (I16(obj + OBJ_HITS) <= 0) {
            object_spawn(obj, 0);
            drop_random_item(obj);
            I32(SPAWNER + OBJ_X) = I32(obj + OBJ_X);
            I32(SPAWNER + OBJ_Y) = I32(obj + OBJ_Y);
            U8(SPAWNER + OBJ_FACING) = 0;
            crag_man_piece(-5, -6, EFFECT_FRAMES + (I32(ROCKMAN_SET) + 11) * FRAME_SIZE);
            crag_man_piece(-4, -7, EFFECT_FRAMES + (I32(ROCKMAN_SET) + 12) * FRAME_SIZE);
            crag_man_piece(-1, -6, EFFECT_FRAMES + (I32(ROCKMAN_SET) + 13) * FRAME_SIZE);
            crag_man_piece(2, -6, EFFECT_FRAMES + (I32(ROCKMAN_SET) + 14) * FRAME_SIZE);
            crag_man_piece(4, -4, EFFECT_FRAMES + (I32(ROCKMAN_SET) + 15) * FRAME_SIZE);
            crag_man_piece(6, -5, EFFECT_FRAMES + (I32(ROCKMAN_SET) + 16) * FRAME_SIZE);
            object_spawn(obj, 0);
            U8(SPAWNER + OBJ_FACING) = U8(obj + OBJ_FACING);
            int32_t n = EFFECT_FRAMES + (I32(ROCKMAN_SET) + 19) * FRAME_SIZE;
            if (U8(obj + OBJ_FACING) & 0x80) {
                crag_man_piece(-4, -10, n);
                n2 = 2;
            } else {
                crag_man_piece(4, -10, n);
                n2 = -2;
            }
            crag_man_piece(n2, -8, EFFECT_FRAMES + (I32(ROCKMAN_SET) + 20) * FRAME_SIZE);
            U8(obj + OBJ_FLAGS) &= ~0x8A;
        } else {
            if (I32(obj + OBJ_X) <= I32(PLAYER + OBJ_X))
                U8(obj + OBJ_FACING) = 0;
            else
                U8(obj + OBJ_FACING) = 0x80;
            e_anim_run(CRAG_MAN_SCRIPT, obj);
            int32_t anim_cmd = U16(ANIM_CMD) - 1;
            if ((uint16_t)anim_cmd <= 3) {
                switch ((uint16_t)anim_cmd) {
                case 0: {
                    U16(LAND_HIT) = ASM(0x035F87 /* layer_render */, obj, 1, 1);
                    I32(obj + OBJ_Y) += I32(PUSH_Y);
                    if (U8(obj + OBJ_STATE) & 1)
                        rockman_set = I32(ROCKMAN_SET) * FRAME_SIZE + 88;
                    else
                        rockman_set = I32(ROCKMAN_SET) * FRAME_SIZE;
                    object_set_frame(obj, EFFECT_FRAMES + rockman_set);
                    if (!(U8(LAND_HIT) & 4))
                        goto L1;
                    if (!(U8(obj + OBJ_STATE) & 1)) {
                        I32(obj + OBJ_ANIM_STEP)++;
                        goto L1;
                    }
                    U8(obj + OBJ_STATE) |= 1;
                    I32(obj + OBJ_SPEED_Y) = -4;
                    I32(SPAWNER + OBJ_X) = I32(obj + OBJ_X);
                    I32(SPAWNER + OBJ_Y) = I32(obj + OBJ_Y);
                    U8(SPAWNER + OBJ_FACING) = 0;
                    crag_man_piece(-5, -6, EFFECT_FRAMES + (I32(ROCKMAN_SET) + 11) * FRAME_SIZE);
                    crag_man_piece(-4, -7, EFFECT_FRAMES + (I32(ROCKMAN_SET) + 12) * FRAME_SIZE);
                    crag_man_piece(-1, -6, EFFECT_FRAMES + (I32(ROCKMAN_SET) + 13) * FRAME_SIZE);
                    crag_man_piece(2, -6, EFFECT_FRAMES + (I32(ROCKMAN_SET) + 14) * FRAME_SIZE);
                    crag_man_piece(4, -4, EFFECT_FRAMES + (I32(ROCKMAN_SET) + 15) * FRAME_SIZE);
                    crag_man_piece(6, -5, EFFECT_FRAMES + (I32(ROCKMAN_SET) + 16) * FRAME_SIZE);
                    U8(SPAWNER + OBJ_FACING) = U8(obj + OBJ_FACING);
                    I32(SPAWNER + OBJ_Y) = I32(obj + OBJ_BOTTOM) - 12;
                    int32_t n3 = EFFECT_FRAMES + (I32(ROCKMAN_SET) + 21) * FRAME_SIZE;
                    if (U8(obj + OBJ_FACING) & 0x80) {
                        I32(SPAWNER + OBJ_X) = I32(obj + OBJ_LEFT) + 12;
                        n4 = -4;
                    } else {
                        I32(SPAWNER + OBJ_X) = I32(obj + OBJ_RIGHT) - 12;
                        n4 = 4;
                    }
                    crag_man_piece(n4, -8, n3);
                    goto L1;
                }
                case 1:
                    U8(obj + OBJ_STATE) |= 2;
                    U16(obj + OBJ_WEAPON) = 3;
                    goto L1;
                case 2:
                    I32(obj + OBJ_AIM_X) = I32(obj + OBJ_X);
                    I32(obj + OBJ_AIM_Y) = I32(obj + OBJ_TOP) - 0x9E;
                    n5 = obj;
                    n6 = 38;
                    break;
                case 3:
                    I32(SPAWNER + OBJ_X) = I32(obj + OBJ_BOXES + 0x10);
                    I32(SPAWNER + OBJ_Y) = I32(obj + OBJ_BOXES + 0x14);
                    U8(SPAWNER + OBJ_FACING) = U8(obj + OBJ_FACING);
                    n5 = SPAWNER;
                    n6 = 39;
                    break;
                }
                object_spawn(n5, n6);
            }
L1:;
            if (U8(obj + OBJ_STATE) & 2) {
                U16(LAND_HIT) = ASM(0x035F87 /* layer_render */, obj, 1, 1);
                I32(obj + OBJ_Y) += I32(PUSH_Y);
            }
            object_set_frame(obj, U32(obj + OBJ_FRAME));
            object_hurt_player(obj);
        }
    } else if ((uint16_t)spawn_in_view(obj) != 0) {
        int32_t type = I32(obj + OBJ_TYPE);
        I32(PALETTE_TYPE) = type;
        palette_set_band(U16(TYPE_BANDS + type * 4), U16(TYPE_BANDS + 2 + type * 4));
        U8(obj + OBJ_SPAWN_X) &= 0xF0;
        object_reset(obj, obj, 53, EFFECT_FRAMES + I32(ROCKMAN_SET) * FRAME_SIZE, 8);
        U8(obj + OBJ_FLAGS) |= 0x8A;
        U16(obj + OBJ_STATE) = 0;
        U16(obj + OBJ_WEAPON) = 0;
        U16(obj + OBJ_DAMAGE) = 2;
        I32(obj + OBJ_SPEED_X) = 0;
        I32(obj + OBJ_SPEED_Y) = 0;
    }
}

/* its seed, from an offset */
void planty_throw(uint32_t obj, uint32_t b, uint32_t c, uint32_t d)
{
    I32(obj + OBJ_X) += b;
    I32(obj + OBJ_Y) += c;
    I32(obj + OBJ_AIM_Y) = d;
    object_spawn(obj, 37);
    I32(obj + OBJ_X) -= b;
    I32(obj + OBJ_Y) -= c;
}

/* a plant that throws its seed */
#define FRAME 0x18
void enemy_36_planty(uint32_t obj)
{
    uint32_t part1 = obj + OBJ_SIZE;
    uint32_t at = LOCALS(FRAME);
    memset(M + at, 0, FRAME);
    int32_t frame = 0;

    int32_t n = part1;
    int32_t n2 = 0;
    for (;;) {
        I32(at + n2) = n;
        if (n2 + 4 == 24)
            break;
        n += OBJ_SIZE;
        n2 += 4;
    }
    if ((uint16_t)object_despawn_off(obj, 0) != 0) {
        U8(obj + OBJ_FLAGS2) = 0;
        U8(obj + OBJ_FLAGS) &= 0x40;
        U16(obj + OBJ_STATE) = 0;
    } else if (U8(obj + OBJ_FLAGS) & 0x80) {
        if (I16(obj + OBJ_HITS) <= 0) {
            object_spawn(obj, 0);
            drop_random_item(obj);
            for (int32_t n3 = 0; n3 != 24; n3 += 4) {
                uint32_t part_ = U32(at + n3);
                U8(part_ + OBJ_STATE) &= ~1;
            }
            U8(obj + OBJ_FLAGS) &= ~0x8A;
        } else {
            e_anim_run(PLANTY_SCRIPT, obj);
            object_set_frame(obj, U32(obj + OBJ_FRAME));
            int32_t anim_cmd = U16(ANIM_CMD) - 1;
            if ((uint16_t)anim_cmd <= 6) {
                switch ((uint16_t)anim_cmd) {
                case 0: {
                    int32_t n4 = 0;
                    int32_t i = 0;
                    while (n4 < 24 && U8(I32(at + n4) + OBJ_FLAGS) & 0x40) {
                        n4 += 4;
                        i++;
                    }
                    int32_t player_x = I32(PLAYER + OBJ_X);
                    if (player_x >= I32(obj + OBJ_CHECK_LEFT) && player_x <= I32(obj + OBJ_CHECK_RIGHT) && i < 6)
                        I32(obj + OBJ_ANIM_STEP)++;
                    frame = EFFECT_FRAMES + I32(PLANTY_SET) * FRAME_SIZE;
                    break;
                }
                case 1:
                    I32(obj + OBJ_Y) -= 7;
                    object_set_frame(obj, U32(obj + OBJ_FRAME));
                    planty_throw(obj, -8, -1, -7);
                    planty_throw(obj, 7, -4, -5);
                    planty_throw(obj, 11, 1, -8);
                    e_sound_play(98);
                    goto L1;
                case 2:
                    I32(obj + OBJ_Y) += 7;
                    frame = I32(obj + OBJ_FRAME);
                    break;
                case 3: {
                    object_face_player(obj);
                    object_set_frame(obj, U32(obj + OBJ_FRAME));
                    int32_t n5 = 0;
                    int32_t j = 0;
                    while (n5 < 24 && U8(I32(at + n5) + OBJ_FLAGS) & 0x40) {
                        n5 += 4;
                        j++;
                    }
                    if (j >= 6)
                        goto L1;
                    I32(I32(at + j * 4) + OBJ_SPAWN_X) = I32(obj + OBJ_X);
                    I32(I32(at + j * 4) + OBJ_SPAWN_Y) = I32(obj + OBJ_Y);
                    U8(I32(at + j * 4) + OBJ_SPAWN_FACING) = U8(obj + OBJ_FACING);
                    I32(I32(at + j * 4)) = 55;
                    uint32_t part_n2 = U32(at + j * 4);
                    U8(part_n2 + OBJ_FLAGS) |= 0x40;
                    uint32_t part_n3 = U32(at + j * 4);
                    U8(part_n3 + OBJ_STATE) |= 1;
                    goto L1;
                }
                case 4: {
                    I32(obj + OBJ_Y) -= 7;
                    object_set_frame(obj, U32(obj + OBJ_FRAME));
                    int32_t n6 = 0;
                    for (;;) {
                        uint32_t part_n4 = U32(at + n6);
                        U8(part_n4 + OBJ_STATE) &= ~1;
                        if (n6 + 4 == 24)
                            goto L1;
                        n6 += 4;
                    }
                    break;
                }
                case 5: {
                    int32_t n7 = 0;
                    int32_t k = 0;
                    while (n7 < 24 && U8(I32(at + n7) + OBJ_FLAGS) & 0x40) {
                        n7 += 4;
                        k++;
                    }
                    int32_t player_x2 = I32(PLAYER + OBJ_X);
                    if (player_x2 >= I32(obj + OBJ_CHECK_LEFT) && player_x2 <= I32(obj + OBJ_CHECK_RIGHT) && k < 6)
                        goto L1;
                    planty_throw(obj, -8, -1, -7);
                    planty_throw(obj, 7, -4, -5);
                    planty_throw(obj, 11, 1, -8);
                    anim_goto(PLANTY_SCRIPT, obj, 0x8000);
                    goto L1;
                }
                case 6:
                    U8(obj + OBJ_FLAGS) |= 2;
                    goto L1;
                }
                object_set_frame(obj, frame);
            }
L1:;
            if (U8(obj + OBJ_FLAGS) & 2)
                object_hurt_player(obj);
        }
    } else if ((uint16_t)spawn_in_view(obj) != 0) {
        int32_t type = I32(obj + OBJ_TYPE);
        I32(PALETTE_TYPE) = type;
        palette_set_band(U16(TYPE_BANDS + type * 4), U16(TYPE_BANDS + 2 + type * 4));
        object_reset(obj, obj, 54, EFFECT_FRAMES + I32(PLANTY_SET) * FRAME_SIZE, 2);
        U8(obj + OBJ_FLAGS) |= 0x88;
        U16(obj + OBJ_WEAPON) = 3;
        U16(obj + OBJ_DAMAGE) = 3;
    }
    FREE(FRAME);
}
#undef FRAME

/* the Planty's seed: thrown, then along the ground */
void enemy_37_planty_seed(uint32_t obj)
{
    int32_t n = 0, n2 = 0, hurt = 0, n3 = 0;

    int32_t gone = object_despawn_off(obj, 0);
    if ((uint16_t)gone == 0) {
        if (!(U8(obj + OBJ_FLAGS) & 0x80)) {
            object_reset(obj, obj, 55, EFFECT_FRAMES + (I32(PLANTY_SET) + 5) * FRAME_SIZE, 1);
            U8(obj + OBJ_FLAGS) |= 0x8A;
            U8(obj + OBJ_STATE) |= 2;
            U16(obj + OBJ_WEAPON) = 1;
            I32(obj + OBJ_SPEED_X) = 0;
            I32(obj + OBJ_SPEED_Y) = -8;
            U16(obj + OBJ_DAMAGE) = 1;
            U16(obj + OBJ_STEPS) = 0;
            return;
        }
        if (I16(obj + OBJ_HITS) > 0) {
            if (U8(obj + OBJ_STATE) & 1) {
                U16(obj + OBJ_STEPS)++;
                if (I16(obj + OBJ_STEPS) > 1) {
                    U8(obj + OBJ_FACING) ^= 0x80;
                    U16(obj + OBJ_STEPS) = gone;
                }
                n = EFFECT_FRAMES + (I32(PLANTY_SET) + 5) * FRAME_SIZE;
            } else {
                if (U8(obj + OBJ_STATE) & 2) {
                    if (U8(obj + OBJ_SPAWN_FACING) & 0x80)
                        n2 = -3;
                    else
                        n2 = 3;
                    I32(PUSH_X) = n2;
                    I32(obj + OBJ_SPEED_X) = 0;
                    U16(LAND_HIT) = ASM(0x035F87 /* layer_render */, obj, 1, 1);
                    I32(obj + OBJ_X) += I32(PUSH_X);
                    I32(obj + OBJ_Y) += I32(PUSH_Y);
                    object_set_frame(obj, EFFECT_FRAMES + (I32(PLANTY_SET) + 5) * FRAME_SIZE);
                    if (!(U8(LAND_HIT) & 4)) {
                        object_hurt_player(obj);
                        return;
                    }
                    object_face_player(obj);
                    U8(obj + OBJ_STATE) &= ~2;
                    object_hurt_player(obj);
                    return;
                }
                I32(PUSH_Y) = 1;
                if (U8(obj + OBJ_FACING) & 0x80)
                    n3 = -1;
                else
                    n3 = 1;
                I32(PUSH_X) = n3;
                I32(obj + OBJ_SPEED_X) = 0;
                int32_t hit = ASM(0x035F87 /* layer_render */, obj, 1, 1);
                U16(LAND_HIT) = hit;
                I32(obj + OBJ_X) += I32(PUSH_X);
                I32(obj + OBJ_Y) += I32(PUSH_Y);
                if (hit & 0x18)
                    U8(obj + OBJ_FACING) ^= 0x80;
                if (!(U8(LAND_HIT) & 4))
                    U8(obj + OBJ_STATE) |= 2;
                U16(obj + OBJ_STEPS)++;
                n = EFFECT_FRAMES + (I32(PLANTY_SET) + ((I16(obj + OBJ_STEPS) >> 1) & 1) + 6) * FRAME_SIZE;
            }
            object_set_frame(obj, n);
            object_hurt_player(obj);
            return;
        }
        object_spawn(obj, 0);
        drop_random_item(obj);
    }
    U16(obj + OBJ_FLAGS) = 0;
    U16(obj + OBJ_STATE) = 0;
}

/* a flying platform with a Turn Cannon on it */
void enemy_54_lift_cannon(uint32_t obj)
{
    uint32_t part1 = obj + OBJ_SIZE;

    if (U8(obj + OBJ_FLAGS) & 0x80) {
        if ((I32(STAGE) == 6 && (uint16_t)spawn_in_view(obj) != 0) || (I32(STAGE) == 9 && (uint16_t)spawn_in_view_x(obj, 0) != 0) || (I32(STAGE) == 10 && (uint16_t)spawn_in_view(obj) != 0)) {
            int32_t type = I32(obj + OBJ_TYPE);
            I32(PALETTE_TYPE) = type;
            palette_set_band(U16(TYPE_BANDS + type * 4), U16(TYPE_BANDS + 2 + type * 4));
        }
        object_save_box(obj);
        e_anim_run(LIFT_CANNON_SCRIPT, obj);
        if (I16(obj + OBJ_STEPS) <= 0 && !(U8(part1 + OBJ_STATE) & 4)) {
            U8(part1 + OBJ_STATE) &= ~1;
            if (U8(obj + OBJ_STATE) & 1) {
                I32(obj + OBJ_SPEED_X) = -2;
                object_set_frame(obj, U32(obj + OBJ_FRAME));
                if (I32(obj + OBJ_LEFT) >= I32(obj + OBJ_CHECK_LEFT))
                    goto L1;
            } else {
                I32(obj + OBJ_SPEED_X) = 2;
                object_set_frame(obj, U32(obj + OBJ_FRAME));
                if (I32(obj + OBJ_RIGHT) <= I32(obj + OBJ_CHECK_RIGHT))
                    goto L1;
            }
            U8(obj + OBJ_STATE) ^= 1;
            U16(obj + OBJ_STEPS) = 10;
        } else {
            I32(obj + OBJ_SPEED_X) = 0;
            U16(obj + OBJ_STEPS)--;
        }
L1:;
        int32_t speed_x = I32(obj + OBJ_SPEED_X);
        I32(obj + OBJ_LAST_SPEED_X) = speed_x;
        I32(obj + OBJ_X) += speed_x;
    } else if (I32(STAGE) == 9 || (uint16_t)spawn_in_view(obj) != 0) {
        int32_t type2 = I32(obj + OBJ_TYPE);
        I32(PALETTE_TYPE) = type2;
        palette_set_band(U16(TYPE_BANDS + type2 * 4), U16(TYPE_BANDS + 2 + type2 * 4));
        object_reset(obj, obj, 84, EFFECT_FRAMES + I32(CANPLAT_SET) * FRAME_SIZE, 0);
        U8(obj + OBJ_FLAGS) |= 0x89;
        U16(obj + OBJ_STATE) = 0;
        U8(obj + OBJ_FACING) = 0;
        if (!(U8(obj + OBJ_SPAWN_FACING) & 0x80)) {
            I32(part1 + OBJ_TYPE) = 30;
            U16(part1 + OBJ_FLAGS) = 64;
            U16(part1 + OBJ_STATE) = 2;
            I32(part1 + OBJ_X) = I32(obj + OBJ_X);
            I32(part1 + OBJ_Y) = I32(obj + OBJ_Y);
            U8(part1 + OBJ_FACING) = 0;
            object_set_frame(part1, EFFECT_FRAMES + I32(TCANNON_SET) * FRAME_SIZE);
            int32_t x_ = I32(obj + OBJ_X);
            I32(part1 + OBJ_X) = x_;
            I32(part1 + OBJ_SPAWN_X) = x_;
            int32_t n = I32(obj + OBJ_TOP) - (I32(part1 + OBJ_BOTTOM) - I32(part1 + OBJ_Y));
            I32(part1 + OBJ_Y) = n;
            I32(part1 + OBJ_SPAWN_Y) = n;
            object_set_frame(part1, U32(part1 + OBJ_FRAME));
        }
    }
    object_set_frame(obj, U32(obj + OBJ_FRAME));
    if (U8(part1 + OBJ_FLAGS) & 0x80) {
        I32(part1 + OBJ_X) = I32(obj + OBJ_X);
        I32(part1 + OBJ_Y) = I32(obj + OBJ_TOP) - (I32(part1 + OBJ_BOTTOM) - I32(part1 + OBJ_Y));
        object_set_frame(part1, U32(part1 + OBJ_FRAME));
    }
}

/* a longer energy bar */
void enemy_55_heart_tank(uint32_t obj)
{
    if ((uint16_t)object_despawn_off(obj, obj) != 0) {
        U16(obj + OBJ_FLAGS) = 0;
        U8(obj + OBJ_FLAGS) |= 0x40;
    } else if (U8(obj + OBJ_FLAGS) & 0x80) {
        if (U16(obj + OBJ_TIMER)) {
            U16(obj + OBJ_TIMER)--;
            if (I16(obj + OBJ_TIMER) < 2) {
                I32(PLAYER_ENERGY_MAX)++;
                if (I16(PLAYER_ENERGY) < I32(PLAYER_ENERGY_MAX))
                    U16(PLAYER_ENERGY)++;
                e_sound_play(30);
            }
            if (!U16(obj + OBJ_TIMER))
                U16(obj + OBJ_FLAGS) = 0;
        } else {
            object_set_frame(obj, EFFECT_FRAMES + ((I16(obj + OBJ_STEPS) >> 2) + I32(HEART_SET)) * FRAME_SIZE);
            U16(obj + OBJ_STEPS)++;
            U8(obj + OBJ_STEPS + 1) = 0;
            U8(obj + OBJ_STEPS) &= 0xF;
            if ((uint16_t)hitbox_collide(PLAYER, obj) != 0) {
                I32(HEARTS_GOT) |= I32(BIT_MASKS + I32(STAGE) * 4);
                U16(obj + OBJ_TIMER) = 32;
                U8(obj + OBJ_FLAGS) &= ~8;
                e_sound_play(34);
            } else if (I32(WEAPON) == 7) {
                for (int32_t n = 0; n < 0x23D; n += OBJ_SIZE) {
                    if (U8(PLAYER_SHOT_FLAGS + n) & 0x80 && (uint16_t)hitbox_collide(PLAYER_SHOTS + n, obj) != 0) {
                        I32(obj + OBJ_X) = I32(PLAYER_SHOTS + OBJ_X + n);
                        I32(obj + OBJ_Y) = I32(PLAYER_SHOTS + OBJ_Y + n);
                        object_set_frame(obj, U32(obj + OBJ_FRAME));
                        return;
                    }
                }
            }
        }
    } else if (!(I32(BIT_MASKS + I32(STAGE) * 4) & I32(HEARTS_GOT)) && (uint16_t)spawn_in_view(obj) != 0) {
        int32_t type = I32(obj + OBJ_TYPE);
        I32(PALETTE_TYPE) = type;
        palette_set_band(U16(TYPE_BANDS + type * 4), U16(TYPE_BANDS + 2 + type * 4));
        object_reset(obj, obj, 85, EFFECT_FRAMES + I32(HEART_SET) * FRAME_SIZE, 0);
        U8(obj + OBJ_FLAGS) |= 0x88;
        U8(obj + OBJ_Y) &= 0xF0;
        U16(obj + OBJ_TIMER) = 0;
        U16(obj + OBJ_STEPS) = 0;
    }
}

/* leaves flying up where X lands */
void enemy_56_leaves(uint32_t obj)
{
    if (U8(obj + OBJ_FLAGS) & 0x80) {
        int32_t i = 0;
        do {
            int32_t x_ = I32(obj + OBJ_X);
            I32(SPAWNER + OBJ_X) = x_ + (int32_t)ASM0(0x072981 /* rand */) % 49 - 24;
            int32_t random = ASM0(0x072981 /* rand */);
            I32(SPAWNER + OBJ_Y) = random % 25 + I32(obj + OBJ_Y);
            U8(SPAWNER + OBJ_FACING) &= ~0x80;
            object_spawn(SPAWNER, 62);
            U16(obj + OBJ_STEPS)++;
            i++;
        } while (i < 3);
        if (I16(obj + OBJ_STEPS) >= 12) {
            U16(obj + OBJ_STEPS) = 0;
            U8(obj + OBJ_FLAGS) &= ~0x40;
        }
    } else if (I32(PLAYER + OBJ_Y) >= I32(obj + OBJ_SPAWN_Y) && I32(PLAYER) == 3) {
        int32_t type = I32(obj + OBJ_TYPE);
        I32(PALETTE_TYPE) = type;
        palette_set_band(U16(TYPE_BANDS + type * 4), U16(TYPE_BANDS + 2 + type * 4));
        object_reset(obj, obj, 86, EFFECT_FRAMES + I32(LEAVES_SET) * FRAME_SIZE, 0);
        U8(obj + OBJ_FLAGS) |= 0x80;
        U16(obj + OBJ_STEPS) = 0;
    }
}

/* rolls around pipes */
void enemy_57_rolling_gabyoall(uint32_t obj)
{
    int32_t n2 = 0, n3 = 0;

    if ((uint16_t)object_despawn_off(obj, obj) != 0)
        U8(obj + OBJ_FLAGS) |= 0x40;
    else if (U8(obj + OBJ_FLAGS) & 0x80) {
        I32(obj + OBJ_X) += I32(obj + OBJ_SPEED_X);
        if (I32(obj + OBJ_X) >= I32(obj + OBJ_CHECK_RIGHT)) {
            I32(obj + OBJ_X) = I32(obj + OBJ_CHECK_RIGHT);
            I32(obj + OBJ_SPEED_X) = -I32(obj + OBJ_SPEED_X);
            U16(obj + OBJ_TIMER) = 0;
        }
        if (I32(obj + OBJ_X) <= I32(obj + OBJ_CHECK_LEFT)) {
            I32(obj + OBJ_X) = I32(obj + OBJ_CHECK_LEFT);
            I32(obj + OBJ_SPEED_X) = -I32(obj + OBJ_SPEED_X);
            U16(obj + OBJ_TIMER) = 0;
        }
        if (!((int32_t)ASM0(0x072981 /* rand */) % 30) && I16(obj + OBJ_TIMER) >= 5) {
            I32(obj + OBJ_SPEED_X) = -I32(obj + OBJ_SPEED_X);
            U16(obj + OBJ_TIMER) = 0;
        }
        int32_t n = I32(PLAYER + OBJ_X) - I32(obj + OBJ_X);
        if (n < 0)
            n = -n;
        if (n >= 0xA0 && !((int32_t)ASM0(0x072981 /* rand */) % 3) && ((I32(PLAYER + OBJ_X) > I32(obj + OBJ_X) && I32(obj + OBJ_SPEED_X) < 0) || (I32(PLAYER + OBJ_X) < I32(obj + OBJ_X) && I32(obj + OBJ_SPEED_X) > 0))) {
            I32(obj + OBJ_SPEED_X) = -I32(obj + OBJ_SPEED_X);
            U16(obj + OBJ_TIMER) = 0;
        }
        if (U8(obj + OBJ_STATE) & 1) {
            int32_t steps = U16(obj + OBJ_STEPS);
            U16(obj + OBJ_STEPS) = steps - 1;
            if ((uint16_t)(steps - 1) == 0) {
                U8(obj + OBJ_STATE) &= ~1;
                if (U8(obj + OBJ_STATE) & 2)
                    n2 = 12;
                else
                    n2 = 0;
                U16(obj + OBJ_STEPS) = n2;
            }
        } else {
            int32_t steps2 = I16(obj + OBJ_STEPS) / 3;
            if (steps2 % 8 <= 3 && steps2 % 8 >= 1)
                U8(obj + OBJ_FLAGS2) |= 0x80;
            else
                U8(obj + OBJ_FLAGS2) &= ~0x80;
            if ((uint32_t)(steps2 % 8) <= 1)
                n3 = I32(PIPERLR_SET) + steps2 % 8;
            else {
                if (steps2 % 8 == 2) {
                    U8(obj + OBJ_FLAGS) &= ~8;
                    goto L1;
                }
                U8(obj + OBJ_FLAGS) |= 8;
                n3 = steps2 % 8 + I32(PIPERLR_SET) - 1;
            }
            U32(obj + OBJ_FRAME) = EFFECT_FRAMES + n3 * FRAME_SIZE;
L1:;
            U16(obj + OBJ_STEPS)++;
            U16(obj + OBJ_STEPS) = I16(obj + OBJ_STEPS) % 24;
            if ((!(steps2 % 8) || steps2 % 8 == 4) && !((int32_t)ASM0(0x072981 /* rand */) % 5)) {
                if (steps2 % 8 != 4)
                    U8(obj + OBJ_STATE) &= ~2;
                else
                    U8(obj + OBJ_STATE) |= 2;
                U8(obj + OBJ_STATE) |= 1;
                U16(obj + OBJ_STEPS) = 30;
            }
            U16(obj + OBJ_TIMER)++;
        }
        object_set_frame(obj, U32(obj + OBJ_FRAME));
        object_hurt_player(obj);
    } else if ((uint16_t)spawn_in_view(obj) != 0) {
        int32_t type = I32(obj + OBJ_TYPE);
        I32(PALETTE_TYPE) = type;
        palette_set_band(U16(TYPE_BANDS + type * 4), U16(TYPE_BANDS + 2 + type * 4));
        object_reset(obj, obj, 87, EFFECT_FRAMES + I32(PIPERLR_SET) * FRAME_SIZE, 1);
        U8(obj + OBJ_FLAGS) |= 0x8A;
        U16(obj + OBJ_WEAPON) = 0;
        U8(obj + OBJ_Y) &= 0xF0;
        U16(obj + OBJ_STEPS) = 0;
        U16(obj + OBJ_DAMAGE) = 3;
        I32(obj + OBJ_SPEED_X) = 2;
        I32(obj + OBJ_Y) -= 8;
        U8(obj + OBJ_STATE) &= ~1;
    }
}

/* a gate that blows open, once it's told to */
void enemy_58_blown_gate(uint32_t obj)
{
    int32_t n = 0;

    if (U8(obj + OBJ_FLAGS) & 0x80) {
        if (I16(obj + OBJ_TIMER) <= 0) {
            I32(SPAWNER + OBJ_X) = I32(obj + OBJ_SPAWN_X);
            int32_t steps = U16(obj + OBJ_STEPS) & 8;
            I32(SPAWNER + OBJ_Y) = I32(obj + OBJ_SPAWN_Y) + ((int16_t)(uint8_t)steps + (int16_t)(uint8_t)steps) - 8;
            U8(SPAWNER + OBJ_FACING) = 0;
            if (U8(obj + OBJ_STEPS) & 7) {
                if ((uint8_t)(U16(obj + OBJ_STEPS) & 7) != 4)
                    goto L1;
                n = 0;
            } else {
                map_copy_area(I32(obj + OBJ_CHECK_LEFT), I32(obj + OBJ_CHECK_TOP), 1, (I16(obj + OBJ_STEPS) >> 3) + 1, I32(obj + OBJ_SPAWN_X) - 8, I32(obj + OBJ_SPAWN_Y) - 16, 1);
                n = 8;
            }
            object_spawn(SPAWNER, n);
L1:;
            U16(obj + OBJ_STEPS)++;
            if (I16(obj + OBJ_STEPS) > 20)
                U16(obj + OBJ_FLAGS) = 0;
        } else
            U16(obj + OBJ_TIMER)--;
    } else if (U8(obj + OBJ_FLAGS) & 0x10) {
        U8(obj + OBJ_FLAGS) |= 0x80;
        U16(obj + OBJ_TIMER) = 96;
        U16(obj + OBJ_STEPS) = 0;
    }
}

/* an explosion at x, y */
void cruiziler_burst(uint32_t a, uint32_t b)
{
    I32(SPAWNER + OBJ_X) = a;
    I32(SPAWNER + OBJ_Y) = b;
    U8(SPAWNER + OBJ_FACING) &= ~0x80;
    object_spawn(SPAWNER, 0);
}

/* a submarine, stage 1's first mid-boss */
#define FRAME 0x3C
void enemy_59_cruiziler(uint32_t obj)
{
    uint32_t part1 = obj + OBJ_SIZE;
    uint32_t part2 = obj + 2 * OBJ_SIZE;
    uint32_t part3 = obj + 3 * OBJ_SIZE;
    uint32_t part4 = obj + 4 * OBJ_SIZE;
    uint32_t part5 = obj + 5 * OBJ_SIZE;
    uint32_t part6 = obj + 6 * OBJ_SIZE;
    uint32_t part7 = obj + 7 * OBJ_SIZE;
    uint32_t part10 = obj + 10 * OBJ_SIZE;
    uint32_t part13 = obj + 13 * OBJ_SIZE;
    uint32_t at = LOCALS(FRAME);
    memset(M + at, 0, FRAME);
    int32_t whale_set = 0, n = 0, left = 0, top = 0;

    I32(at + 0x24) = part3;
    I32(at + 0x34) = part4;
    I32(at + 0x30) = part5;
    I32(at + 0x2C) = part6;
    I32(at + 0x28) = part7;
    I32(PROBE_W) = 3;
    I32(PUSH_Y) = 0;
    I32(PUSH_X) = 0;
    I32(at) = part10;
    I32(at + 0x4) = part13;
    if ((uint16_t)object_despawn_off_x(obj, 0) != 0)
        U16(CRUIZILER_AWAY) = 1;
    if (U16(CRUIZILER_AWAY) && U8(obj + OBJ_FLAGS) & 0x80 && (uint16_t)spawn_in_view_x(obj, 1) != 0) {
        int32_t type = I32(obj + OBJ_TYPE);
        I32(PALETTE_TYPE) = type;
        palette_set_band(U16(TYPE_BANDS + type * 4), U16(TYPE_BANDS + 2 + type * 4));
        int32_t palette_type = I32(PALETTE_TYPE);
        palette_set_band(U16(TYPE_BANDS + palette_type * 4) + 1, U16(TYPE_BANDS + 2 + palette_type * 4) + 1);
        U16(CRUIZILER_AWAY) = 0;
    }
    if (U8(obj + OBJ_FLAGS) & 0x80) {
        uint32_t part_ = U32(at + 0x34);
        if (I16(part_ + OBJ_HITS) > 0) {
            U16(part_ + OBJ_STEPS)++;
            if (U8(part_ + OBJ_STEPS) & 8)
                whale_set = I32(WHALE_SET) + 5;
            else
                whale_set = I32(WHALE_SET) + 6;
            U32(I32(at + 0x34) + OBJ_FRAME) = EFFECT_FRAMES + whale_set * FRAME_SIZE;
            uint32_t part_n2 = U32(at + 0x30);
            U32(part_n2 + OBJ_FRAME) = EFFECT_FRAMES + (I32(WHALE_SET) + I32(CRUIZILER_FIN_FRAMES + (I16(I32(at + 0x30) + OBJ_STEPS) >> 2) * 4) + 7) * FRAME_SIZE;
            U32(I32(at + 0x2C) + OBJ_FRAME) = EFFECT_FRAMES + (I32(CRUIZILER_FIN_FRAMES + (I16(part_n2 + OBJ_STEPS) >> 2) * 4) + I32(WHALE_SET) + 10) * FRAME_SIZE;
            uint32_t part_n3 = U32(at + 0x30);
            U16(part_n3 + OBJ_STEPS)++;
            if (I16(part_n3 + OBJ_STEPS) > 15)
                U16(part_n3 + OBJ_STEPS) = 0;
            int32_t steps = U16(obj + OBJ_STEPS);
            I32(at + 0x1C) = (int16_t)steps;
            I32(at + 0x38) = 3;
            if ((int16_t)steps % I32(at + 0x38))
                n = 0;
            else {
                I32(at + 0x38) = 3;
                int32_t n2 = I32(at + 0x38);
                I32(at + 0x38) = 6;
                int32_t n3 = I32(at + 0x38);
                int32_t n4 = I32(at + 0x1C) / n2;
                switch (n4 % n3) {
                case 0: case 2: case 3: case 4:
                    n = 1;
                    break;
                default:
                    n = 0;
                    break;
                }
            }
            if (I16(obj + OBJ_STEPS) >= 18)
                n = -n;
            I32(obj + OBJ_Y) += n;
            U16(obj + OBJ_STEPS)++;
            U16(obj + OBJ_STEPS) = I16(obj + OBJ_STEPS) % 36;
            goto L1;
        }
        if (!(U8(obj + OBJ_STATE) & 2)) {
            if (!(U8(obj + OBJ_STATE) & 1)) {
                U8(obj + OBJ_STATE) |= 1;
                U16(obj + OBJ_STEPS) = 0;
                U16(obj + OBJ_TIMER) = 0;
                U16(I32(at + 0x28) + OBJ_FLAGS) = 0;
                U16(I32(at + 0x30) + OBJ_FLAGS) = 0;
                U16(I32(at + 0x2C) + OBJ_FLAGS) = 0;
                e_sound_play(66);
            }
            switch (U16(obj + OBJ_STEPS)) {
            case 0:
                left = I32(obj + OBJ_LEFT);
                top = I32(obj + OBJ_TOP);
                goto L2;
            case 3:
                left = I32(obj + OBJ_LEFT) + 30;
                break;
            case 6:
                left = I32(obj + OBJ_LEFT) + 60;
                break;
            default: {
                if (U8(obj + OBJ_STEPS) & 7)
                    goto L3;
                I32(at + 0x14) = I32(obj + OBJ_LEFT);
                I32(at + 0xC) = I32(obj + OBJ_RIGHT) - I32(at + 0x14) + 1;
                I32(at + 0x10) = I32(obj + OBJ_TOP);
                I32(at + 0x8) = I32(part2 + OBJ_BOTTOM) - I32(at + 0x10) + 1;
                int32_t random = ASM0(0x072981 /* rand */);
                top = random % I32(at + 0x8) + I32(at + 0x10);
                int32_t random2 = ASM0(0x072981 /* rand */);
                left = random2 % I32(at + 0xC) + I32(at + 0x14);
                goto L2;
            }
            }
            top = I32(obj + OBJ_TOP);
L2:;
            cruiziler_burst(left, top);
L3:;
            if (U16(obj + OBJ_STEPS) == 15) {
                uint32_t part_n4 = U32(at + 0x24);
                U32(part_n4 + OBJ_FRAME) = EFFECT_FRAMES + (I32(WHALE_SET) + 4) * FRAME_SIZE;
                U8(part_n4 + OBJ_FLAGS) |= 9;
                I32(I32(at + 0x24)) = I32(obj + OBJ_TYPE);
                U8(part1 + OBJ_FLAGS) &= ~1;
                U16(I32(at + 0x34) + OBJ_FLAGS) = 0;
            }
            if (U16(obj + OBJ_STEPS) == 45) {
                U16(I32(at) + OBJ_HITS) = 0;
                U16(I32(at + 0x4) + OBJ_HITS) = 0;
            }
            int32_t hit = ASM(0x035F87 /* layer_render */, part2, 1, 1);
            I32(part2 + OBJ_Y) += I32(PUSH_Y);
            I32(obj + OBJ_Y) = I32(part2 + OBJ_Y);
            U16(obj + OBJ_STEPS)++;
            if (!(hit & 4))
                goto L1;
            U8(obj + OBJ_STATE) |= 2;
            U16(obj + OBJ_STEPS) = 0;
            goto L1;
        }
        if (U8(obj + OBJ_STATE) & 4) {
            if (U8(obj + OBJ_STATE) & 8) {
                if (U8(obj + OBJ_STATE) & 0x10) {
                    ASM(0x035F87 /* layer_render */, part2, 1, 1);
                    I32(part2 + OBJ_Y) += I32(PUSH_Y);
                    I32(obj + OBJ_Y) = I32(part2 + OBJ_Y);
                    goto L1;
                }
                int32_t hit3 = ASM(0x035F87 /* layer_render */, part2, 1, 1);
                I32(part2 + OBJ_Y) += I32(PUSH_Y);
                I32(obj + OBJ_Y) = I32(part2 + OBJ_Y);
                if (!(hit3 & 4))
                    goto L1;
                I32(part2 + OBJ_SPEED_Y) = -4;
                U8(obj + OBJ_STATE) |= 0x10;
                U32(part2 + OBJ_FRAME) = EFFECT_FRAMES + (I32(WHALE_SET) + 3) * FRAME_SIZE;
                I32(SHAKE) = 8;
                e_sound_play(71);
                goto L1;
            }
            I32(PROBE_W) = 5;
            I32(at + 0x18) = (uint16_t)ASM(0x035F87 /* layer_render */, part2, 1, 1);
            I32(part2 + OBJ_Y) += I32(PUSH_Y);
            I32(obj + OBJ_Y) = I32(part2 + OBJ_Y);
            if (U8(PLAYER + OBJ_FLAGS2) & 4) {
                I32(PUSH_X) = 0;
                I32(PUSH_Y) = 0;
                ASM(0x035F87 /* layer_render */, PLAYER, 1, 1);
                I32(PLAYER + OBJ_Y) += I32(PUSH_Y);
                object_set_frame(PLAYER, I32(PLAYER + OBJ_FRAME));
            }
            if (U8(at + 0x18) & 4) {
                I32(part2 + OBJ_SPEED_Y) = -8;
                U8(obj + OBJ_STATE) |= 8;
                I32(SHAKE) = 12;
                e_sound_play(71);
            }
            U16(obj + OBJ_STEPS)++;
            int32_t steps2 = U8(obj + OBJ_STEPS);
            if (steps2 & 3)
                goto L1;
        } else {
            U16(obj + OBJ_STEPS)++;
            if (U8(obj + OBJ_STEPS) & 1)
                I32(obj + OBJ_Y)--;
            else
                I32(obj + OBJ_Y) += 2;
            if ((uint16_t)map_get_block(0x1500, I32(obj + OBJ_Y) + 16, 1) != 0xFB) {
                I32(at + 0x20) = 0x1500;
                do {
                    map_set_block(I32(at + 0x20), I32(obj + OBJ_Y) + 16, 1, 0xFB);
                    I32(at + 0x20) += 16;
                } while (I32(at + 0x20) != 0x15E0);
                if ((uint16_t)map_get_block(0x1500, I32(obj + OBJ_Y) + 32, 1) == 0xFB)
                    U8(obj + OBJ_STATE) |= 4;
                I32(SHAKE) = 8;
                e_sound_play(70);
            }
            int32_t steps3 = U8(obj + OBJ_STEPS);
            if (steps3 & 7)
                goto L1;
        }
        I32(at + 0x14) = I32(obj + OBJ_LEFT);
        I32(at + 0xC) = I32(obj + OBJ_RIGHT) - I32(at + 0x14) + 1;
        I32(at + 0x10) = I32(obj + OBJ_TOP);
        I32(at + 0x8) = I32(part2 + OBJ_BOTTOM) - I32(at + 0x10) + 1;
        int32_t random3 = ASM0(0x072981 /* rand */);
        int32_t n5 = random3 % I32(at + 0x8) + I32(at + 0x10);
        int32_t random4 = ASM0(0x072981 /* rand */);
        cruiziler_burst(random4 % I32(at + 0xC) + I32(at + 0x14), n5);
    } else {
        if ((uint16_t)spawn_in_view_x(obj, 1) == 0)
            goto L1;
        int32_t type2 = I32(obj + OBJ_TYPE);
        I32(PALETTE_TYPE) = type2;
        palette_set_band(U16(TYPE_BANDS + type2 * 4), U16(TYPE_BANDS + 2 + type2 * 4));
        int32_t palette_type2 = I32(PALETTE_TYPE);
        palette_set_band(U16(TYPE_BANDS + palette_type2 * 4) + 1, U16(TYPE_BANDS + 2 + palette_type2 * 4) + 1);
        object_reset(obj, obj, 89, EFFECT_FRAMES + I32(WHALE_SET) * FRAME_SIZE, 0);
        I32(obj + OBJ_TYPE) = I32(obj + OBJ_TYPE);
        U8(obj + OBJ_FLAGS) |= 0x89;
        U16(obj + OBJ_STATE) = 0;
        U16(obj + OBJ_TIMER) = 40;
        U8(part1 + OBJ_FLAGS) |= 9;
        I32(part1 + OBJ_TYPE) = I32(obj + OBJ_TYPE);
        U16(part1 + OBJ_STEPS) = 10;
        U16(part1 + OBJ_TIMER) = 8;
        object_set_frame(part1, EFFECT_FRAMES + (I32(WHALE_SET) + 1) * FRAME_SIZE);
        uint32_t part_n5 = U32(at + 0x28);
        U16(part_n5 + OBJ_FLAGS) |= 0x4008;
        U32(I32(at + 0x28) + OBJ_FRAME) = EFFECT_FRAMES + (I32(WHALE_SET) + 13) * FRAME_SIZE;
        U8(part2 + OBJ_FLAGS) |= 8;
        object_set_frame(part2, EFFECT_FRAMES + (I32(WHALE_SET) + 2) * FRAME_SIZE);
        uint32_t part_n6 = U32(at + 0x30);
        U8(part_n6 + OBJ_FLAGS) |= 8;
        U16(part_n6 + OBJ_STEPS) = 0;
        object_set_frame(I32(at + 0x30), EFFECT_FRAMES + (I32(WHALE_SET) + 7) * FRAME_SIZE);
        uint32_t part_n7 = U32(at + 0x2C);
        U8(part_n7 + OBJ_FLAGS) |= 8;
        U16(part_n7 + OBJ_STEPS) = 0;
        object_set_frame(I32(at + 0x2C), EFFECT_FRAMES + (I32(WHALE_SET) + 10) * FRAME_SIZE);
        uint32_t part_n8 = U32(at + 0x34);
        U8(part_n8 + OBJ_FLAGS) |= 0xB;
        uint32_t part_n9 = U32(at + 0x34);
        I32(part_n9 + OBJ_TYPE) = I32(obj + OBJ_TYPE);
        U16(part_n9 + OBJ_STEPS) = 0;
        U16(part_n9 + OBJ_WEAPON) = 8;
        U16(part_n9 + OBJ_HITS) = 32;
        object_set_frame(part_n9, EFFECT_FRAMES + (I32(WHALE_SET) + 5) * FRAME_SIZE);
    }
L1:;
    object_save_box(obj);
    object_save_box(part1);
    object_save_box(I32(at + 0x24));
    object_save_box(I32(at + 0x34));
    object_set_frame(obj, U32(obj + OBJ_FRAME));
    uint32_t part_n10 = U32(at + 0x24);
    I32(part_n10 + OBJ_X) = I32(obj + OBJ_X);
    I32(part_n10 + OBJ_Y) = I32(obj + OBJ_Y);
    object_set_frame(part_n10, U32(part_n10 + OBJ_FRAME));
    I32(part1 + OBJ_X) = I32(obj + OBJ_X);
    I32(part1 + OBJ_Y) = I32(obj + OBJ_Y);
    object_set_frame(part1, U32(part1 + OBJ_FRAME));
    uint32_t part_n11 = U32(at + 0x28);
    I32(part_n11 + OBJ_X) = I32(part1 + OBJ_X);
    I32(part_n11 + OBJ_Y) = I32(part1 + OBJ_Y);
    object_set_frame(part_n11, U32(part_n11 + OBJ_FRAME));
    I32(part2 + OBJ_X) = I32(obj + OBJ_X);
    I32(part2 + OBJ_Y) = I32(obj + OBJ_Y);
    object_set_frame(part2, U32(part2 + OBJ_FRAME));
    uint32_t part_n12 = U32(at + 0x30);
    I32(part_n12 + OBJ_X) = I32(part2 + OBJ_BOXES + 0x10);
    I32(part_n12 + OBJ_Y) = I32(part2 + OBJ_BOXES + 0x14);
    object_set_frame(part_n12, U32(part_n12 + OBJ_FRAME));
    uint32_t part_n13 = U32(at + 0x2C);
    I32(part_n13 + OBJ_X) = I32(part2 + OBJ_BOXES + 0x10);
    I32(part_n13 + OBJ_Y) = I32(part2 + OBJ_BOXES + 0x14);
    object_set_frame(part_n13, U32(part_n13 + OBJ_FRAME));
    uint32_t part_n14 = U32(at + 0x34);
    I32(part_n14 + OBJ_X) = I32(obj + OBJ_X);
    I32(part_n14 + OBJ_Y) = I32(obj + OBJ_Y);
    object_set_frame(part_n14, U32(part_n14 + OBJ_FRAME));
    if (I16(I32(at + 0x34) + OBJ_HITS) > 0) {
        if (I16(part1 + OBJ_STEPS) <= 0) {
            if (!(ASM0(0x072981 /* rand */) & 7)) {
                int32_t n6 = (int32_t)ASM0(0x072981 /* rand */) % 3 << 4;
                I32(SPAWNER + OBJ_X) = I32(part1 + OBJ_BOXES + 0x10) + n6;
                I32(SPAWNER + OBJ_Y) = I32(part1 + OBJ_BOXES + 0x14);
                U8(SPAWNER + OBJ_FACING) = 0;
                I32(SPAWNER + OBJ_AIM_X) = -((ASM0(0x072981 /* rand */) & 7) + 1);
                I32(SPAWNER + OBJ_AIM_Y) = -12;
                object_spawn(SPAWNER, 66);
            }
            U16(part1 + OBJ_STEPS) = 10;
        }
        U16(part1 + OBJ_STEPS)--;
        if (I16(part1 + OBJ_TIMER) <= 0) {
            if (!(ASM0(0x072981 /* rand */) & 7)) {
                int32_t random5 = ASM0(0x072981 /* rand */) & 0x1F;
                I32(SPAWNER + OBJ_X) = random5 + I32(I32(at + 0x28) + 0x49);
                I32(SPAWNER + OBJ_Y) = I32(I32(at + 0x28) + 0x4D);
                U8(SPAWNER + OBJ_FACING) = 0;
                I32(SPAWNER + OBJ_AIM_X) = 0;
                I32(SPAWNER + OBJ_AIM_Y) = 0;
                object_spawn(SPAWNER, 66);
            }
            U16(part1 + OBJ_TIMER) = 7;
        }
        U16(part1 + OBJ_TIMER)--;
        if (I16(obj + OBJ_TIMER) <= 0) {
            if (!(ASM0(0x072981 /* rand */) & 1) && (!(U8(I32(at) + OBJ_FLAGS) & 8) || !(U8(I32(at + 0x4) + OBJ_FLAGS) & 8))) {
                int32_t n7 = U8(I32(at) + OBJ_FLAGS);
                I32(I32(at + (n7 & 8) * 4)) = 34;
                U16(I32(at + (n7 & 8) * 4) + OBJ_FLAGS) = 64;
                I32(I32(at + (n7 & 8) * 4) + OBJ_SPAWN_X) = I32(I32(at + 0x34) + 0x49);
                I32(I32(at + (n7 & 8) * 4) + OBJ_SPAWN_Y) = I32(I32(at + 0x34) + 0x4D);
                U8(I32(at + (n7 & 8) * 4) + OBJ_SPAWN_FACING) = 0;
                I32(I32(at + (n7 & 8) * 4) + OBJ_CHECK_TOP) = I32(obj + OBJ_CHECK_TOP);
                I32(I32(at + (n7 & 8) * 4) + OBJ_CHECK_BOTTOM) = I32(obj + OBJ_CHECK_BOTTOM);
                I32(I32(at + (n7 & 8) * 4) + OBJ_CHECK_LEFT) = I32(obj + OBJ_CHECK_LEFT);
                I32(I32(at + (n7 & 8) * 4) + OBJ_CHECK_RIGHT) = I32(obj + OBJ_CHECK_RIGHT);
            }
            U16(obj + OBJ_TIMER) = 25;
        }
        U16(obj + OBJ_TIMER)--;
    }
    uint32_t part_n15 = U32(at + 0x34);
    if (U8(part_n15 + OBJ_FLAGS) & 0x20)
        e_object_flash(part_n15);
    FREE(FRAME);
}
#undef FRAME

/* fills the trail its body follows */
void utuboros_trail_start(uint32_t obj)
{
    int32_t n = I32(obj + OBJ_X) - I32(obj + OBJ_SPEED_X);
    int32_t n2 = 0xDC;
    int32_t n3 = I32(obj + OBJ_Y) - I32(obj + OBJ_SPEED_Y);
    int32_t i = 55;
    for (;;) {
        I32(UTUBOROS_TRAIL_X + n2) = n;
        I32(UTUBOROS_TRAIL_Y + n2) = n3;
        U8(UTUBOROS_TRAIL_FACING + i) = U8(obj + OBJ_FACING);
        U8(UTUBOROS_TRAIL_DIR + i) = U8(obj + OBJ_DIR_X);
        if (i - 1 < 0)
            break;
        n -= I32(obj + OBJ_SPEED_X);
        n2 -= 4;
        n3 -= I32(obj + OBJ_SPEED_Y);
        i--;
    }
}

/* a sea serpent X can stand on; its body follows where its head was */
#define FRAME 0x34
void enemy_5A_utuboros(uint32_t obj)
{
    uint32_t part7 = obj + 7 * OBJ_SIZE;
    uint32_t at = LOCALS(FRAME);
    memset(M + at, 0, FRAME);
    int32_t n5 = 0, check_right = 0, n6 = 0, eel_set = 0, eel_set2 = 0, eel_set3 = 0;

    int32_t n = obj;
    int32_t n2 = 0;
    for (;;) {
        I32(at + n2) = n + 0xBF;
        if (n2 + 4 == 24)
            break;
        n += OBJ_SIZE;
        n2 += 4;
    }
    if (U8(part7 + OBJ_FLAGS) & 0x80) {
        if (I16(part7 + OBJ_HITS) + I16(obj + OBJ_HITS) <= 72) {
            if (I16(part7 + OBJ_TIMER) <= 0) {
                I32(at + 0x28) = 0;
                if (U8(part7 + OBJ_FLAGS) & 8) {
                    I32(PUSH_X) = 0;
                    I32(PUSH_Y) = 0;
                    I32(PROBE_W) = 3;
                    I32(at + 0x28) = 1;
                    U16(at + 0x30) = ASM(0x035F87 /* layer_render */, part7, 1, 1);
                    I32(part7 + OBJ_Y) += I32(PUSH_Y);
                    int32_t n3 = EFFECT_FRAMES + I32(EEL_SET) * FRAME_SIZE;
                    U32(part7 + OBJ_FRAME) = n3;
                    object_set_frame(part7, n3);
                    if (U8(at + 0x30) & 4) {
                        U8(part7 + OBJ_FLAGS) &= ~8;
                        drop_random_item(part7);
                        object_spawn(part7, 0);
                        I32(SHAKE) = 4;
                    }
                }
                I32(at + 0x2C) = 0;
                do {
                    uint32_t part_ = U32(at + I32(at + 0x2C));
                    U8(part_ + OBJ_FLAGS) &= ~1;
                    uint32_t part_n2 = U32(at + I32(at + 0x2C));
                    if (U8(part_n2 + OBJ_FLAGS) & 8) {
                        I32(PUSH_X) = 0;
                        I32(PUSH_Y) = 0;
                        I32(PROBE_W) = 2;
                        I32(at + 0x28)++;
                        U16(at + 0x30) = ASM(0x035F87 /* layer_render */, part_n2, 1, 3);
                        uint32_t part_n3 = U32(at + I32(at + 0x2C));
                        I32(part_n3 + OBJ_X) += I32(PUSH_X);
                        uint32_t part_n4 = U32(at + I32(at + 0x2C));
                        I32(part_n4 + OBJ_Y) += I32(PUSH_Y);
                        U32(I32(at + I32(at + 0x2C)) + OBJ_FRAME) = EFFECT_FRAMES + (I32(EEL_SET) + 5) * FRAME_SIZE;
                        uint32_t part_n5 = U32(at + I32(at + 0x2C));
                        object_set_frame(part_n5, U32(part_n5 + OBJ_FRAME));
                        if (U8(at + 0x30) & 4) {
                            uint32_t part_n6 = U32(at + I32(at + 0x2C));
                            U8(part_n6 + OBJ_FLAGS) &= ~8;
                            drop_random_item(I32(at + I32(at + 0x2C)));
                            object_spawn(I32(at + I32(at + 0x2C)), 0);
                            I32(SHAKE) = 4;
                        }
                    }
                    I32(at + 0x2C) += 4;
                } while (I32(at + 0x2C) != 24);
                if (U8(obj + OBJ_FLAGS) & 8) {
                    I32(PUSH_X) = 0;
                    I32(PUSH_Y) = 0;
                    I32(PROBE_W) = 3;
                    I32(at + 0x28)++;
                    int32_t hit = ASM(0x035F87 /* layer_render */, part7, 1, 1);
                    I32(obj + OBJ_Y) += I32(PUSH_Y);
                    int32_t n4 = EFFECT_FRAMES + (I32(EEL_SET) + 13) * FRAME_SIZE;
                    U32(obj + OBJ_FRAME) = n4;
                    object_set_frame(obj, n4);
                    if (hit & 4) {
                        U8(obj + OBJ_FLAGS) &= ~8;
                        drop_random_item(obj);
                        object_spawn(obj, 0);
                        I32(SHAKE) = 4;
                    }
                }
                if (!I32(at + 0x28)) {
                    int32_t stage_scroll = I32(STAGE_SCROLL);
                    I32(stage_scroll + 0x18) = I32(UTUBOROS_OLD_LEFT);
                    I32(stage_scroll + 0x1C) = I32(UTUBOROS_OLD_RIGHT);
                    int32_t i = 0;
                    uint32_t part_n7 = obj;
                    while (i < I32(TYPE_SLOTS + I32(obj + OBJ_TYPE) * 4)) {
                        U16(part_n7 + OBJ_FLAGS) = 0;
                        U16(part_n7 + OBJ_STATE) = 0;
                        i++;
                        part_n7 += OBJ_SIZE;
                    }
                }
            } else {
                if (U16(part7 + OBJ_TIMER) != 16) {
                    if (U16(part7 + OBJ_TIMER) != 2) {
                        if (U8(part7 + OBJ_TIMER) & 1) {
                            U16(part7 + OBJ_TIMER)--;
                            { FREE(FRAME); return; }
                        }
                        n5 = I32(at + (7 - (I16(part7 + OBJ_TIMER) >> 1)) * 4);
                    } else
                        n5 = part7;
                } else
                    n5 = obj;
                object_spawn(n5, 0);
                U16(part7 + OBJ_TIMER)--;
            }
        } else {
            if ((U8(part7 + OBJ_FLAGS) & 0x20 || U8(obj + OBJ_FLAGS) & 0x20) && !I32(UTUBOROS_FLASH)) {
                I32(UTUBOROS_FLASH) = 8;
                e_sound_play(73);
            } else if (I32(UTUBOROS_FLASH))
                I32(UTUBOROS_FLASH)--;
            if (U8(part7 + OBJ_STATE + 1) & 0x80 && !U16(CAMERA_SLIDING)) {
                U8(part7 + OBJ_STATE + 1) &= ~0x80;
                int32_t stage_scroll2 = I32(STAGE_SCROLL);
                I32(stage_scroll2 + 0x18) = I32(obj + OBJ_CHECK_LEFT) - 80;
                I32(stage_scroll2 + 0x1C) = I32(obj + OBJ_CHECK_RIGHT) + 81;
                U16(CAMERA_FREE) = 1;
            }
            I32(at + 0x18) = I32(PLAYER + OBJ_Y) - I32(part7 + OBJ_Y);
            if (U8(part7 + OBJ_STATE + 1) & 2) {
                if (U8(FRAME_COUNT) & 1) {
                    int32_t random = ASM0(0x072981 /* rand */) & 0x1F;
                    I32(SPAWNER + OBJ_X) = random + I32(UTUBOROS_BURST_X) - 16;
                    int32_t random2 = ASM0(0x072981 /* rand */) & 0x1F;
                    I32(SPAWNER + OBJ_Y) = random2 + I32(UTUBOROS_BURST_Y) - 16;
                    U8(SPAWNER + OBJ_FACING) = 0;
                    I32(SPAWNER + OBJ_AIM_X) = 0;
                    I32(SPAWNER + OBJ_AIM_Y) = 0;
                    object_spawn(SPAWNER, 4);
                }
                if (I32(obj + OBJ_CHECK_BOTTOM) + 23 < I32(obj + OBJ_Y)) {
                    U8(part7 + OBJ_STATE + 1) &= ~6;
                    U8(part7 + OBJ_STATE + 1) |= 4;
                    U16(part7 + OBJ_STEPS) = 0x64;
                }
            } else if (U8(part7 + OBJ_STATE + 1) & 4) {
                U16(part7 + OBJ_STEPS)--;
                int32_t steps = U16(part7 + OBJ_STEPS);
                if ((uint16_t)steps != 32) {
                    if ((int16_t)steps < 32 && U8(FRAME_COUNT) & 1) {
                        int32_t random3 = ASM0(0x072981 /* rand */) & 0x1F;
                        I32(SPAWNER + OBJ_X) = random3 + I32(UTUBOROS_BURST_X) - 16;
                        int32_t random4 = ASM0(0x072981 /* rand */) & 0x1F;
                        I32(SPAWNER + OBJ_Y) = random4 + I32(UTUBOROS_BURST_Y) - 16;
                        U8(SPAWNER + OBJ_FACING) = 0;
                        I32(SPAWNER + OBJ_AIM_X) = 0;
                        I32(SPAWNER + OBJ_AIM_Y) = 0;
                        object_spawn(SPAWNER, 4);
                    }
                } else {
                    if ((I32(obj + OBJ_CHECK_RIGHT) + I32(obj + OBJ_CHECK_LEFT)) >> 1 <= I32(PLAYER + OBJ_X)) {
                        U8(part7 + OBJ_DIR_X) = 14;
                        U8(part7 + OBJ_FACING) = 0x80;
                        check_right = I32(obj + OBJ_CHECK_RIGHT) - 32;
                    } else {
                        U8(part7 + OBJ_DIR_X) = 2;
                        U8(part7 + OBJ_FACING) = 0;
                        check_right = I32(obj + OBJ_CHECK_LEFT) + 32;
                    }
                    I32(part7 + OBJ_X) = check_right;
                    I32(part7 + OBJ_Y) = I32(obj + OBJ_CHECK_BOTTOM) + 24;
                    I32(part7 + OBJ_SPEED_X) = I32(UTUBOROS_MOVES_X + I8(part7 + OBJ_DIR_X) * 8);
                    I32(part7 + OBJ_SPEED_Y) = I32(UTUBOROS_MOVES_Y + I8(part7 + OBJ_DIR_X) * 8);
                    object_set_frame(part7, EFFECT_FRAMES + I32(EEL_SET) * FRAME_SIZE);
                    utuboros_trail_start(part7);
                    I32(UTUBOROS_FLASH) = 0;
                    I32(UTUBOROS_BURST_X) = I32(part7 + OBJ_X);
                    I32(UTUBOROS_BURST_Y) = I32(part7 + OBJ_Y);
                }
                if (I16(part7 + OBJ_STEPS) <= 0)
                    U16(part7 + OBJ_STATE) = 0x800;
            } else if (U8(part7 + OBJ_STATE) & 1) {
                U16(part7 + OBJ_STEPS)++;
                if (!(U8(part7 + OBJ_STEPS) & 1)) {
                    U8(part7 + OBJ_DIR_X)--;
                    U8(part7 + OBJ_DIR_X) &= ~0xE0;
                }
                if ((U8(part7 + OBJ_DIR_X) == 2 && I32(at + 0x18) < -32) || (U8(part7 + OBJ_DIR_X) == 1 && I32(at + 0x18) < 0) || (U8(part7 + OBJ_DIR_X) == 31 && I32(at + 0x18) < 32) || U8(part7 + OBJ_DIR_X) == 30)
                    U8(part7 + OBJ_STATE) &= ~1;
            } else if (U8(part7 + OBJ_STATE) & 2) {
                U16(part7 + OBJ_STEPS)++;
                if (!(U8(part7 + OBJ_STEPS) & 1)) {
                    U8(part7 + OBJ_DIR_X)++;
                    U8(part7 + OBJ_DIR_X) &= ~0xE0;
                }
                if ((U8(part7 + OBJ_DIR_X) == 30 && I32(at + 0x18) > 32) || (U8(part7 + OBJ_DIR_X) == 31 && I32(at + 0x18) > 0) || (U8(part7 + OBJ_DIR_X) == 1 && I32(at + 0x18) > -32) || U8(part7 + OBJ_DIR_X) == 2)
                    U8(part7 + OBJ_STATE) &= ~2;
            } else if (U8(part7 + OBJ_STATE) & 4) {
                U16(part7 + OBJ_STEPS)++;
                if (!(U8(part7 + OBJ_STEPS) & 1)) {
                    U8(part7 + OBJ_DIR_X)++;
                    U8(part7 + OBJ_DIR_X) &= ~0xE0;
                }
                if ((U8(part7 + OBJ_DIR_X) == 14 && I32(at + 0x18) < -32) || (U8(part7 + OBJ_DIR_X) == 15 && I32(at + 0x18) < 0) || (U8(part7 + OBJ_DIR_X) == 17 && I32(at + 0x18) < 32) || U8(part7 + OBJ_DIR_X) == 18)
                    U8(part7 + OBJ_STATE) &= ~4;
            } else if (U8(part7 + OBJ_STATE) & 8) {
                U16(part7 + OBJ_STEPS)++;
                if (!(U8(part7 + OBJ_STEPS) & 1)) {
                    U8(part7 + OBJ_DIR_X)--;
                    U8(part7 + OBJ_DIR_X) &= ~0xE0;
                }
                if ((U8(part7 + OBJ_DIR_X) == 18 && I32(at + 0x18) > 32) || (U8(part7 + OBJ_DIR_X) == 17 && I32(at + 0x18) > 0) || (U8(part7 + OBJ_DIR_X) == 15 && I32(at + 0x18) > -32) || U8(part7 + OBJ_DIR_X) == 14)
                    U8(part7 + OBJ_STATE) &= ~8;
            } else if (U8(part7 + OBJ_STATE) & 0x20) {
                U16(part7 + OBJ_STEPS)++;
                if (!(U8(part7 + OBJ_STEPS) & 1)) {
                    U8(part7 + OBJ_DIR_X)++;
                    U8(part7 + OBJ_DIR_X) &= ~0xE0;
                }
                if ((U8(part7 + OBJ_DIR_X) == 17 && I32(at + 0x18) < 32) || U8(part7 + OBJ_DIR_X) == 18)
                    U8(part7 + OBJ_STATE) &= ~0x20;
            } else if (U8(part7 + OBJ_STATE) & 0x10) {
                U16(part7 + OBJ_STEPS)++;
                if (!(U8(part7 + OBJ_STEPS) & 1)) {
                    U8(part7 + OBJ_DIR_X)--;
                    U8(part7 + OBJ_DIR_X) &= ~0xE0;
                }
                if ((U8(part7 + OBJ_DIR_X) == 31 && I32(at + 0x18) < 32) || U8(part7 + OBJ_DIR_X) == 30)
                    U8(part7 + OBJ_STATE) &= ~0x10;
            } else if (U8(part7 + OBJ_STATE) & 0x80) {
                U16(part7 + OBJ_STEPS)++;
                if (!(U8(part7 + OBJ_STEPS) & 1)) {
                    U8(part7 + OBJ_DIR_X)--;
                    U8(part7 + OBJ_DIR_X) &= ~0xE0;
                }
                if ((U8(part7 + OBJ_DIR_X) == 15 && I32(at + 0x18) > -32) || U8(part7 + OBJ_DIR_X) == 14)
                    U8(part7 + OBJ_STATE) &= ~0x80;
            } else if (U8(part7 + OBJ_STATE) & 0x40) {
                U16(part7 + OBJ_STEPS)++;
                if (!(U8(part7 + OBJ_STEPS) & 1)) {
                    U8(part7 + OBJ_DIR_X)++;
                    U8(part7 + OBJ_DIR_X) &= ~0xE0;
                }
                if ((U8(part7 + OBJ_DIR_X) == 1 && I32(at + 0x18) > -32) || U8(part7 + OBJ_DIR_X) == 2)
                    U8(part7 + OBJ_STATE) &= ~0x40;
            } else {
                if (I32(obj + OBJ_CHECK_TOP) < 0x200 && !(U8(part7 + OBJ_STATE + 1) & 8) && map_attr_at(I32(part7 + OBJ_X), I32(part7 + OBJ_Y) + 24, 1) & 0x20F1) {
                    U8(part7 + OBJ_STATE + 1) |= 2;
                    U8(part7 + OBJ_DIR_X) = 24;
                    I32(UTUBOROS_BURST_X) = I32(part7 + OBJ_X);
                    I32(UTUBOROS_BURST_Y) = I32(obj + OBJ_CHECK_BOTTOM) + 24;
                } else {
                    if (I32(part7 + OBJ_LEFT) <= I32(obj + OBJ_CHECK_LEFT) && I32(part7 + OBJ_SPEED_X) < 0) {
                        if (I32(obj + OBJ_CHECK_TOP) + 48 <= I32(part7 + OBJ_BOTTOM) && (I32(obj + OBJ_CHECK_BOTTOM) - 48 < I32(part7 + OBJ_BOTTOM) || I32(at + 0x18) < 0))
                            U8(part7 + OBJ_STATE) |= 1;
                        else
                            U8(part7 + OBJ_STATE) |= 2;
                    } else if (I32(part7 + OBJ_RIGHT) >= I32(obj + OBJ_CHECK_RIGHT) && I32(part7 + OBJ_SPEED_X) > 0) {
                        if (I32(obj + OBJ_CHECK_TOP) + 48 <= I32(part7 + OBJ_BOTTOM) && (I32(obj + OBJ_CHECK_BOTTOM) - 48 < I32(part7 + OBJ_BOTTOM) || I32(at + 0x18) < 0))
                            U8(part7 + OBJ_STATE) |= 4;
                        else
                            U8(part7 + OBJ_STATE) |= 8;
                    } else if (I32(part7 + OBJ_TOP) <= I32(obj + OBJ_CHECK_TOP) && I32(part7 + OBJ_SPEED_Y) < 0) {
                        if (I32(part7 + OBJ_SPEED_X) >= 0)
                            U8(part7 + OBJ_STATE) |= 0x10;
                        else
                            U8(part7 + OBJ_STATE) |= 0x20;
                    } else {
                        if (I32(part7 + OBJ_Y) < I32(obj + OBJ_CHECK_BOTTOM) || I32(part7 + OBJ_SPEED_Y) <= 0)
                            goto L1;
                        if (I32(part7 + OBJ_SPEED_X) >= 0)
                            U8(part7 + OBJ_STATE) |= 0x40;
                        else
                            U8(part7 + OBJ_STATE) |= 0x80;
                    }
                    U8(part7 + OBJ_STATE + 1) &= ~8;
                }
L1:;
                if (U8(part7 + OBJ_STATE + 1) & 8 && U8(FRAME_COUNT) & 1) {
                    int32_t random5 = ASM0(0x072981 /* rand */) & 0x1F;
                    I32(SPAWNER + OBJ_X) = random5 + I32(UTUBOROS_BURST_X) - 16;
                    int32_t random6 = ASM0(0x072981 /* rand */) & 0x1F;
                    I32(SPAWNER + OBJ_Y) = random6 + I32(UTUBOROS_BURST_Y) - 16;
                    U8(SPAWNER + OBJ_FACING) = 0;
                    I32(SPAWNER + OBJ_AIM_X) = 0;
                    I32(SPAWNER + OBJ_AIM_Y) = 0;
                    object_spawn(SPAWNER, 4);
                }
            }
            if (!(U8(part7 + OBJ_STATE + 1) & 4)) {
                I32(part7 + OBJ_SPEED_X) = I32(UTUBOROS_MOVES_X + I8(part7 + OBJ_DIR_X) * 8);
                I32(part7 + OBJ_SPEED_Y) = I32(UTUBOROS_MOVES_Y + I8(part7 + OBJ_DIR_X) * 8);
                if (I32(part7 + OBJ_SPEED_X) >= 0)
                    n6 = 0;
                else
                    n6 = 0x80;
                U8(part7 + OBJ_FACING) = n6;
                I32(part7 + OBJ_X) += I32(part7 + OBJ_SPEED_X);
                I32(part7 + OBJ_Y) += I32(part7 + OBJ_SPEED_Y);
                int32_t n7 = 0xDC;
                int32_t j = 55;
                for (;;) {
                    I32(UTUBOROS_TRAIL_X + n7) = I32(UTUBOROS_TAIL_Y + n7);
                    I32(UTUBOROS_TRAIL_Y + n7) = I32(OCTOPUS_BACK_ARM_KEPT + 2 + n7);
                    U8(UTUBOROS_TRAIL_FACING + j) = U8(UTUBOROS_TAIL_DIR + j);
                    U8(UTUBOROS_TRAIL_DIR + j) = U8(UTUBOROS_TAIL_X + 3 + j);
                    if (j - 1 <= 0)
                        break;
                    n7 -= 4;
                    j--;
                }
                I32(UTUBOROS_TRAIL_X) = I32(part7 + OBJ_X);
                I32(UTUBOROS_TRAIL_Y) = I32(part7 + OBJ_Y);
                U8(UTUBOROS_TRAIL_FACING) = U8(part7 + OBJ_FACING);
                U8(UTUBOROS_TRAIL_DIR) = U8(part7 + OBJ_DIR_X);
            }
            int32_t dir_x = U8(part7 + OBJ_DIR_X);
            switch ((uint8_t)dir_x) {
            case 0: case 1: case 2: case 14: case 15: case 16: case 17: case 18:
                goto L2;
            case 3: case 4:
                goto L3;
            case 5: case 6: case 26: case 27:
                break;
            case 7: case 8: case 9: case 23: case 24: case 25:
                eel_set = I32(EEL_SET) + 4;
                goto L4;
            case 10: case 11:
                break;
            case 12: case 13: case 19: case 20: case 28: case 29:
                goto L3;
            case 21: case 22:
                break;
            default:
                goto L2;
            }
            eel_set = I32(EEL_SET) + 3;
            goto L4;
L3:;
            eel_set = I32(EEL_SET) + 2;
            goto L4;
L2:;
            if (!I32(UTUBOROS_FLASH)) {
                eel_set = I32(EEL_SET) * FRAME_SIZE;
                goto L5;
            }
            eel_set = I32(EEL_SET) + 1;
L4:;
            eel_set = eel_set * FRAME_SIZE;
L5:;
            U32(part7 + OBJ_FRAME) = EFFECT_FRAMES + eel_set;
            object_set_frame(part7, U32(part7 + OBJ_FRAME));
            if (I32(obj + OBJ_CHECK_BOTTOM) + 23 >= I32(part7 + OBJ_Y)) {
                if (!(U8(part7 + OBJ_FLAGS) & 8) && U8(part7 + OBJ_STATE + 1) & 8) {
                    e_sound_play(72);
                    I32(SHAKE) = 4;
                }
                U8(part7 + OBJ_FLAGS) |= 8;
            } else {
                if (U8(part7 + OBJ_FLAGS) & 8) {
                    e_sound_play(72);
                    I32(SHAKE) = 4;
                }
                U8(part7 + OBJ_FLAGS) &= ~8;
            }
            I32(at + 0x20) = 0;
            I32(at + 0x24) = 0xBC;
            I32(at + 0x1C) = 0;
            do {
                object_save_box(I32(at + I32(at + 0x1C)));
                int32_t n8 = 47 - (I32(at + 0x20) << 3);
                uint32_t part_n8 = U32(at + I32(at + 0x1C));
                I32(part_n8 + OBJ_SPEED_X) = I32(UTUBOROS_TRAIL_X + I32(at + 0x24)) - I32(part_n8 + OBJ_X);
                uint32_t part_n9 = U32(at + I32(at + 0x1C));
                I32(part_n9 + OBJ_SPEED_Y) = I32(UTUBOROS_TRAIL_Y + I32(at + 0x24)) - I32(part_n9 + OBJ_Y);
                I32(I32(at + I32(at + 0x1C)) + OBJ_X) = I32(UTUBOROS_TRAIL_X + I32(at + 0x24));
                I32(I32(at + I32(at + 0x1C)) + OBJ_Y) = I32(UTUBOROS_TRAIL_Y + I32(at + 0x24));
                U8(I32(at + I32(at + 0x1C)) + OBJ_FACING) = U8(UTUBOROS_TRAIL_FACING + n8);
                U8(I32(at + I32(at + 0x1C)) + OBJ_DIR_X) = U8(UTUBOROS_TRAIL_DIR + n8);
                int32_t n9 = U8(I32(at + I32(at + 0x1C)) + OBJ_DIR_X);
                switch ((uint8_t)n9) {
                case 0: case 1: case 2: case 14: case 15: case 16: case 17: case 18:
                    goto L6;
                case 3: case 4:
                    goto L7;
                case 5: case 6: case 26: case 27:
                    break;
                case 7: case 8: case 9: case 23: case 24: case 25:
                    eel_set2 = I32(EEL_SET) + 8;
                    goto L8;
                case 10: case 11:
                    break;
                case 12: case 13: case 19: case 20: case 28: case 29:
                    goto L7;
                case 21: case 22:
                    break;
                default:
                    goto L6;
                }
                eel_set2 = I32(EEL_SET) + 7;
                goto L8;
L7:;
                eel_set2 = I32(EEL_SET) + 6;
                goto L8;
L6:;
                eel_set2 = I32(EEL_SET) + 5;
L8:;
                U32(I32(at + I32(at + 0x1C)) + OBJ_FRAME) = EFFECT_FRAMES + eel_set2 * FRAME_SIZE;
                uint32_t part_n10 = U32(at + I32(at + 0x1C));
                object_set_frame(part_n10, U32(part_n10 + OBJ_FRAME));
                uint32_t part_n11 = U32(at + I32(at + 0x1C));
                if (I32(obj + OBJ_CHECK_BOTTOM) + 23 >= I32(part_n11 + OBJ_Y)) {
                    if (!(U8(part_n11 + OBJ_FLAGS) & 8) && U8(part7 + OBJ_STATE + 1) & 8) {
                        I32(part_n11 + OBJ_SPEED_X) = 0;
                        I32(I32(at + I32(at + 0x1C)) + OBJ_SPEED_Y) = 0;
                        e_sound_play(72);
                        I32(SHAKE) = 4;
                    }
                    uint32_t part_n12 = U32(at + I32(at + 0x1C));
                    U8(part_n12 + OBJ_FLAGS) |= 8;
                } else {
                    if (U8(part_n11 + OBJ_FLAGS) & 8) {
                        e_sound_play(72);
                        I32(SHAKE) = 4;
                    }
                    uint32_t part_n13 = U32(at + I32(at + 0x1C));
                    U8(part_n13 + OBJ_FLAGS) &= ~8;
                    I32(I32(at + I32(at + 0x1C)) + OBJ_SPEED_X) = 0;
                    I32(I32(at + I32(at + 0x1C)) + OBJ_SPEED_Y) = 0;
                }
                I32(at + 0x24) -= 32;
                I32(at + 0x1C) += 4;
                I32(at + 0x20)++;
            } while (I32(at + 0x20) < 6);
            I32(obj + OBJ_X) = I32(UTUBOROS_TAIL_X);
            I32(obj + OBJ_Y) = I32(UTUBOROS_TAIL_Y);
            U8(obj + OBJ_FACING) = U8(UTUBOROS_TAIL_FACING);
            int32_t utuboros_tail_dir = U8(UTUBOROS_TAIL_DIR);
            U8(obj + OBJ_DIR_X) = utuboros_tail_dir;
            switch ((uint8_t)utuboros_tail_dir) {
            case 0: case 1: case 2:
                goto L9;
            case 3: case 4: case 19: case 20:
                goto L10;
            case 5: case 6:
                goto L11;
            case 7: case 8: case 9: case 25:
                goto L12;
            case 10: case 11: case 21: case 22: case 26: case 27:
                goto L11;
            case 12: case 13: case 14: case 15: case 16: case 17: case 18:
                if ((uint8_t)utuboros_tail_dir <= 13)
                    goto L10;
                break;
            case 23:
                goto L12;
            case 24:
                if (!(U8(part7 + OBJ_STATE + 1) & 2))
                    goto L12;
                eel_set3 = I32(EEL_SET) + 13;
                goto L13;
            default:
                if ((uint8_t)utuboros_tail_dir <= 29)
                    goto L10;
                break;
            }
            goto L9;
L12:;
            eel_set3 = I32(EEL_SET) + 12;
            goto L13;
L11:;
            eel_set3 = I32(EEL_SET) + 11;
            goto L13;
L10:;
            eel_set3 = I32(EEL_SET) + 10;
            goto L13;
L9:;
            eel_set3 = I32(EEL_SET) + 9;
L13:;
            U32(obj + OBJ_FRAME) = EFFECT_FRAMES + eel_set3 * FRAME_SIZE;
            object_set_frame(obj, U32(obj + OBJ_FRAME));
            if (I32(obj + OBJ_CHECK_BOTTOM) + 23 >= I32(obj + OBJ_Y)) {
                if (!(U8(obj + OBJ_FLAGS) & 8) && U8(part7 + OBJ_STATE + 1) & 8) {
                    e_sound_play(72);
                    I32(SHAKE) = 4;
                }
                U8(obj + OBJ_FLAGS) |= 8;
            } else {
                if (U8(obj + OBJ_FLAGS) & 8) {
                    e_sound_play(72);
                    I32(SHAKE) = 4;
                }
                U8(obj + OBJ_FLAGS) &= ~8;
            }
            if (U8(part7 + OBJ_FLAGS) & 8)
                object_hurt_player(part7);
            if (U8(obj + OBJ_FLAGS) & 8)
                object_hurt_player(obj);
        }
    } else if (I32(PLAYER + OBJ_X) >= I32(obj + OBJ_CHECK_LEFT) && I32(PLAYER + OBJ_Y) >= I32(obj + OBJ_CHECK_TOP) && I32(PLAYER + OBJ_X) <= I32(obj + OBJ_CHECK_RIGHT) && I32(PLAYER + OBJ_Y) <= I32(obj + OBJ_CHECK_BOTTOM)) {
        int32_t type = I32(obj + OBJ_TYPE);
        I32(PALETTE_TYPE) = type;
        palette_set_band(U16(TYPE_BANDS + type * 4), U16(TYPE_BANDS + 2 + type * 4));
        object_reset(part7, obj, 90, EFFECT_FRAMES + I32(EEL_SET) * FRAME_SIZE, 72);
        U8(part7 + OBJ_FLAGS) |= 0x82;
        U16(part7 + OBJ_STATE) = 0;
        U16(part7 + OBJ_WEAPON) = 6;
        U16(part7 + OBJ_HITS) = 72;
        U16(part7 + OBJ_DAMAGE) = 4;
        U8(part7 + OBJ_DIR_X) = 14;
        I32(part7 + OBJ_SPEED_X) = I32(UTUBOROS_MOVES_X + I8(part7 + OBJ_DIR_X) * 8);
        I32(part7 + OBJ_SPEED_Y) = I32(UTUBOROS_MOVES_Y + I8(part7 + OBJ_DIR_X) * 8);
        U8(part7 + OBJ_FACING) = 0x80;
        U16(part7 + OBJ_STEPS) = 0;
        U16(part7 + OBJ_TIMER) = 8;
        object_set_frame(part7, EFFECT_FRAMES + I32(EEL_SET) * FRAME_SIZE);
        I32(UTUBOROS_FLASH) = 0;
        utuboros_trail_start(part7);
        for (int32_t n10 = 0; n10 != 24; n10 += 4) {
            I32(I32(at + n10)) = I32(obj + OBJ_TYPE);
            uint32_t part_n14 = U32(at + n10);
            U8(part_n14 + OBJ_FLAGS) |= 3;
            U16(I32(at + n10) + OBJ_STATE) = 0;
            U16(I32(at + n10) + OBJ_WEAPON) = 0;
            U16(I32(at + n10) + OBJ_HITS) = 1;
        }
        U8(obj + OBJ_FLAGS) |= 2;
        U16(obj + OBJ_STATE) = 0;
        U16(obj + OBJ_WEAPON) = 6;
        U16(obj + OBJ_HITS) = 72;
        U16(obj + OBJ_DAMAGE) = 4;
        U8(part7 + OBJ_STATE + 1) |= 0x80;
        int32_t stage_scroll3 = I32(STAGE_SCROLL);
        I32(UTUBOROS_OLD_LEFT) = I32(stage_scroll3 + 0x18);
        I32(UTUBOROS_OLD_RIGHT) = I32(stage_scroll3 + 0x1C);
        U16(CAMERA_SLIDING) = 1;
        U16(CAMERA_FREE) = 0;
        I32(CAMERA_TARGET_X) = I32(obj + OBJ_CHECK_LEFT) - 80;
    }
    FREE(FRAME);
}
#undef FRAME

/* a big fish that sucks X in */
#define FRAME 0xA8
void enemy_5B_anglerge(uint32_t obj)
{
    uint32_t part1 = obj + OBJ_SIZE;
    uint32_t part2 = obj + 2 * OBJ_SIZE;
    uint32_t part3 = obj + 3 * OBJ_SIZE;
    uint32_t part4 = obj + 4 * OBJ_SIZE;
    uint32_t part5 = obj + 5 * OBJ_SIZE;
    uint32_t part17 = obj + 17 * OBJ_SIZE;
    uint32_t at = LOCALS(FRAME);
    memset(M + at, 0, FRAME);
    int32_t boxes = 0, n6 = 0, n11 = 0, boxes2 = 0, n16 = 0, n17 = 0, missub_set4 = 0, missub_set5 = 0;
    int32_t n25 = 0, n29 = 0;

    I32(at + 0x54) = part1;
    I32(at + 0x50) = part2;
    I32(at + 0x4C) = part3;
    I32(at + 0x3C) = part5;
    int32_t i = 0;
    int32_t n = 12;
    for (;;) {
        I32(at + 0x38) = I32(at + 0x3C);
        I32(at + 0x88) = n;
        int32_t n2 = i * 12;
        do {
            I32(at + n2) = I32(at + 0x38);
            I32(at + 0x38) += OBJ_SIZE;
            n2 += 4;
        } while (n2 != I32(at + 0x88));
        I32(at + 0x3C) += 0x23D;
        if (i + 1 >= 4)
            break;
        i++;
        n += 12;
    }
    if (U8(obj + OBJ_FLAGS) & 0x80) {
        if (!(U8(obj + OBJ_STATE) & 2) || !(U8(obj + OBJ_STATE) & 0x40)) {
            if (!(U8(obj + OBJ_STATE) & 0x40)) {
                I32(SHAKE) = 15;
                I32(obj + OBJ_Y) -= 2;
                uint32_t part_ = obj;
                do {
                    U8(part_ + OBJ_FLAGS2) |= 0x80;
                    part_ += OBJ_SIZE;
                } while (part_ != part17);
                if (I32(obj + OBJ_Y) <= I32(obj + OBJ_SPAWN_Y)) {
                    I32(obj + OBJ_Y) = I32(obj + OBJ_SPAWN_Y);
                    U8(obj + OBJ_STATE) |= 0x40;
                    U16(obj + OBJ_WEAPON) = 7;
                    U16(part4 + OBJ_WEAPON) = 7;
                    uint32_t part_n2 = obj;
                    do {
                        U8(part_n2 + OBJ_FLAGS2) &= ~0x80;
                        part_n2 += OBJ_SIZE;
                    } while (part_n2 != part17);
                    I32(at + 0xA0) = 0;
                    I32(at + 0x8C) = 12;
                    do {
                        int32_t n3 = I32(at + 0xA0);
                        U16(I32(at + n3 * 12) + OBJ_STEPS) = 0;
                        I32(I32(at + n3 * 12) + OBJ_Y) = I32(obj + OBJ_BOXES + 0x8);
                        U16(I32(at + n3 * 12) + OBJ_FLAGS) = 0;
                        U16(I32(at + n3 * 12) + OBJ_WEAPON) = 3;
                        U16(I32(at + n3 * 12) + OBJ_HITS) = 0;
                        if (I32(at + 0xA0) % 2)
                            boxes = I32(obj + OBJ_BOXES + 0x4);
                        else
                            boxes = I32(obj + OBJ_BOXES);
                        I32(I32(at + n3 * 12) + OBJ_X) = boxes;
                        int32_t n4 = I32(at + 0x8C);
                        int32_t n5 = I32(at + 0xA0) * 12;
                        do {
                            U16(I32(at + n5) + OBJ_DAMAGE) = 2;
                            n5 += 4;
                        } while (n5 != n4);
                        I32(at + 0x8C) += 12;
                        I32(at + 0xA0)++;
                    } while (I32(at + 0xA0) < 4);
                }
            }
            if (!(U8(obj + OBJ_STATE) & 2)) {
                if (I32(CAMERA_X) != I32(obj + OBJ_CHECK_LEFT)) {
                    U16(CAMERA_SLIDING) = 1;
                    U16(CAMERA_FREE) = 0;
                    I32(CAMERA_TARGET_X) = I32(obj + OBJ_CHECK_LEFT);
                } else {
                    U8(obj + OBJ_STATE) |= 2;
                    I32(I32(STAGE_SCROLL) + 0x18) = I32(obj + OBJ_CHECK_LEFT);
                    U8(obj + OBJ_STATE) |= 4;
                }
            }
            object_set_frame(obj, U32(obj + OBJ_FRAME));
            uint32_t part_n3 = U32(at + 0x54);
            I32(part_n3 + OBJ_X) = I32(obj + OBJ_BOXES + 0x10);
            I32(part_n3 + OBJ_Y) = I32(obj + OBJ_BOXES + 0x14);
            object_set_frame(part_n3, U32(part_n3 + OBJ_FRAME));
            uint32_t part_n4 = U32(at + 0x50);
            I32(part_n4 + OBJ_X) = I32(obj + OBJ_BOXES + 0x18);
            I32(part_n4 + OBJ_Y) = I32(obj + OBJ_BOXES + 0x1C);
            object_set_frame(part_n4, U32(part_n4 + OBJ_FRAME));
            uint32_t part_n5 = U32(at + 0x4C);
            I32(part_n5 + OBJ_X) = I32(obj + OBJ_BOXES + 0x20);
            I32(part_n5 + OBJ_Y) = I32(obj + OBJ_BOXES + 0x24);
            object_set_frame(part_n5, U32(part_n5 + OBJ_FRAME));
            I32(part4 + OBJ_X) = I32(I32(at + 0x4C) + 0x49);
            I32(part4 + OBJ_Y) = I32(I32(at + 0x4C) + 0x4D);
            object_set_frame(part4, U32(part4 + OBJ_FRAME));
            { FREE(FRAME); return; }
        }
        if (I16(obj + OBJ_HITS) > 0 && !(U8(obj + OBJ_STATE) & 4)) {
            if (!(U8(PLAYER_STATUS) & 0x20)) {
                int32_t player_y = I32(PLAYER + OBJ_Y);
                if (player_y >= I32(obj + OBJ_CHECK_TOP) && player_y <= I32(obj + OBJ_CHECK_BOTTOM) && I32(PLAYER + OBJ_X) < I32(I32(at + 0x50) + OBJ_X) && I16(obj + OBJ_TIMER) < 0x70) {
                    if (U8(obj + OBJ_STATE) & 0x80)
                        I32(PLAYER + OBJ_SPEED_X) -= 3;
                    else
                        I32(PLAYER + OBJ_SPEED_X) += 3;
                    U8(PLAYER_HIT_SIDE) |= 0x20;
                }
            }
            uint32_t part_n6 = U32(at + 0x50);
            if (I16(part_n6 + OBJ_TIMER) < 0x80 && !(U8(part_n6 + OBJ_TIMER) & 3)) {
                if (U8(obj + OBJ_STATE) & 0x80) {
                    I32(SPAWNER + OBJ_X) = I32(part_n6 + OBJ_X) - 16;
                    I32(SPAWNER + OBJ_Y) = I32(I32(at + 0x50) + OBJ_Y) - 8;
                    int32_t random = ASM0(0x072981 /* rand */) & 0x3F;
                    I32(SPAWNER + OBJ_AIM_X) = I32(obj + OBJ_CHECK_LEFT) + random;
                    int32_t random2 = ASM0(0x072981 /* rand */) & 0x3F;
                    n6 = I32(I32(at + 0x50) + OBJ_Y) + random2 - 32;
                } else {
                    int32_t random3 = ASM0(0x072981 /* rand */) & 0x3F;
                    I32(SPAWNER + OBJ_X) = I32(obj + OBJ_CHECK_LEFT) + random3;
                    int32_t random4 = ASM0(0x072981 /* rand */) & 0x3F;
                    I32(SPAWNER + OBJ_Y) = I32(I32(at + 0x50) + OBJ_Y) + random4 - 32;
                    I32(SPAWNER + OBJ_AIM_X) = I32(I32(at + 0x50) + OBJ_X) - 16;
                    n6 = I32(I32(at + 0x50) + OBJ_Y) - 8;
                }
                I32(SPAWNER + OBJ_AIM_Y) = n6;
                object_spawn(SPAWNER, 67);
                if (!(U8(I32(at + 0x50) + OBJ_TIMER) & 7))
                    e_sound_play(68);
            }
            int32_t n7 = I16(I32(at + 0x50) + OBJ_TIMER);
            U16(I32(at + 0x50) + OBJ_STEPS) = n7 % 12;
            uint32_t part_n7 = U32(at + 0x50);
            U32(part_n7 + OBJ_FRAME) = EFFECT_FRAMES + ((int16_t)(n7 % 12) / 3 + I32(MISSUB_SET) + 4) * FRAME_SIZE;
            U16(part_n7 + OBJ_TIMER)++;
            if (I16(part_n7 + OBJ_TIMER) >= 0x90)
                U8(obj + OBJ_STATE) |= 8;
        } else if (U8(obj + OBJ_STATE) & 4) {
            if (I16(obj + OBJ_STEPS) >= 10) {
                int32_t timer = U16(obj + OBJ_TIMER);
                if (!((int16_t)timer % 2)) {
                    int32_t n8 = (int16_t)timer;
                    I32(at + 0x5C) = n8 / 2;
                    I32(at + 0xA4) = 0;
                    I32(at + 0x68) = n8 / 2 & 1;
                    I32(at + 0x64) = I32(at + 0x5C) & 3;
                    I32(at + 0x6C) = (I32(at + 0x5C) - 10) / 2 + 1;
                    uint32_t part_n8 = 0;
                    for (;;) {
                        U16(ANIM_CMD) = 0;
                        I32(at + 0x90) = 0;
                        int32_t missub_set = I32(MISSUB_SET);
                        if (I32(at + 0x5C) >= 10) {
                            if (I32(at + 0x5C) >= 16) {
                                I32(at + 0x40) = part_n8;
                                I32(at + 0x44) = part_n8 + 12;
                                for (;;) {
                                    int32_t n9 = I32(at + 0x40);
                                    if (n9 == I32(at + 0x44))
                                        break;
                                    uint32_t part_n9 = U32(at + n9);
                                    U8(part_n9 + OBJ_FACING) &= ~0x80;
                                    I32(at + 0x40) += 4;
                                }
                                int32_t n10 = I32(at + 0xA4) >> 1;
                                I32(at + 0x98) = n10;
                                I32(at + 0x60) = n10;
                                if (U8(obj + OBJ_STATE) & 1) {
                                    if (U8(at + 0xA4) & 1)
                                        n11 = ANGLERGE_BACK_SCRIPT_1;
                                    else
                                        n11 = ANGLERGE_FRONT_SCRIPT_1;
                                } else if (U8(at + 0xA4) & 1)
                                    n11 = ANGLERGE_BACK_SCRIPT_2;
                                else
                                    n11 = ANGLERGE_FRONT_SCRIPT_2;
                                e_anim_run(n11, I32(part_n8 + at + OBJ_TYPE));
                                uint32_t part_n10 = U32(part_n8 + at + OBJ_TYPE);
                                if (I16(part_n10 + OBJ_HITS) <= 0 && U8(part_n10 + OBJ_FLAGS) & 8) {
                                    U16(ANIM_CMD) = 8;
                                    I32(SPAWNER + OBJ_X) = I32(part_n10 + OBJ_X);
                                    I32(SPAWNER + OBJ_Y) = I32(part_n10 + OBJ_Y);
                                    I32(SPAWNER + OBJ_FRAME) = U32(part_n10 + OBJ_FRAME);
                                    object_spawn(SPAWNER, 0);
                                }
                                if (I32(at + 0x5C) == 16) {
                                    int32_t n12 = I32(part_n8 + at + OBJ_TYPE);
                                    I32(n12 + 0x25) = I32(n12 + 0x59);
                                    int32_t n13 = I32(part_n8 + at + OBJ_TYPE);
                                    I32(n13 + 0x31) = I32(n13 + 0x5D);
                                    U32(I32(part_n8 + at + OBJ_TYPE) + OBJ_FRAME) = EFFECT_FRAMES + (I32(MISSUB_SET) + 29) * FRAME_SIZE;
                                    U32(I32(part_n8 + at + OBJ_SPAWN_X) + OBJ_FRAME) = EFFECT_FRAMES + (I32(at + 0x98) * 6 + I32(MISSUB_SET) + 17) * FRAME_SIZE;
                                    U32(I32(part_n8 + at + OBJ_SPAWN_Y) + OBJ_FRAME) = EFFECT_FRAMES + (I32(MISSUB_SET) + 26) * FRAME_SIZE;
                                }
                                int32_t anim_cmd = U16(ANIM_CMD) - 1;
                                if ((uint16_t)anim_cmd <= 7) {
                                    I32(at + 0x70) = I32(MISSUB_SET) + 15;
                                    I32(at + 0x74) = I32(MISSUB_SET) + 30;
                                    int32_t n14 = 1 - I32(at + 0x98);
                                    I32(at + 0x78) = I32(at + 0x98) * 6;
                                    I32(at + 0x34) = I32(at + 0x74) * FRAME_SIZE;
                                    int32_t n15 = I32(at + 0x34);
                                    switch ((uint16_t)anim_cmd) {
                                    case 0: {
                                        U32(I32(part_n8 + at + OBJ_TYPE) + OBJ_FRAME) = EFFECT_FRAMES + (I32(MISSUB_SET) + 29) * FRAME_SIZE;
                                        U32(I32(part_n8 + at + OBJ_SPAWN_X) + OBJ_FRAME) = EFFECT_FRAMES + (I32(MISSUB_SET) + I32(at + 0x78) + 17) * FRAME_SIZE;
                                        U32(I32(part_n8 + at + OBJ_SPAWN_Y) + OBJ_FRAME) = EFFECT_FRAMES + (I32(MISSUB_SET) + 26) * FRAME_SIZE;
                                        uint32_t part_n11 = U32(part_n8 + at + OBJ_TYPE);
                                        I32(part_n11 + OBJ_X) -= 11;
                                        goto L1;
                                    }
                                    case 1:
                                        U32(I32(part_n8 + at + OBJ_TYPE) + OBJ_FRAME) = EFFECT_FRAMES + n15;
                                        U32(I32(part_n8 + at + OBJ_SPAWN_X) + OBJ_FRAME) = EFFECT_FRAMES + (I32(at + 0x70) + I32(at + 0x78)) * FRAME_SIZE;
                                        U32(I32(part_n8 + at + OBJ_SPAWN_Y) + OBJ_FRAME) = EFFECT_FRAMES + (I32(MISSUB_SET) + 28) * FRAME_SIZE;
                                        if (I32(at + 0x98))
                                            goto L2;
                                        goto L3;
                                    case 2:
                                        U32(I32(part_n8 + at + OBJ_TYPE) + OBJ_FRAME) = EFFECT_FRAMES + n15;
                                        U32(I32(part_n8 + at + OBJ_SPAWN_X) + OBJ_FRAME) = EFFECT_FRAMES + (n14 * 6 + I32(at + 0x70)) * FRAME_SIZE;
                                        U32(I32(part_n8 + at + OBJ_SPAWN_Y) + OBJ_FRAME) = EFFECT_FRAMES + (I32(MISSUB_SET) + 24) * FRAME_SIZE;
                                        if (I32(at + 0x98))
                                            goto L3;
                                        goto L2;
                                    case 3:
                                        goto L4;
                                    case 4:
                                        I32(at + 0x60) = n14;
                                        goto L4;
                                    case 5:
                                        break;
                                    case 6:
                                        I32(at + 0x60) = n14;
                                        break;
                                    case 7:
                                        U16(I32(part_n8 + at + OBJ_TYPE) + OBJ_FLAGS) = 0;
                                        U8(I32(part_n8 + at + OBJ_TYPE) + OBJ_FACING) = 0;
                                        U32(I32(part_n8 + at + OBJ_TYPE) + OBJ_FRAME) = EFFECT_FRAMES + (I32(MISSUB_SET) + I32(at + 0x98) * 7 + 31) * FRAME_SIZE;
                                        U16(I32(part_n8 + at + OBJ_TYPE) + OBJ_HITS) = 0;
                                        U16(I32(part_n8 + at + OBJ_SPAWN_X) + OBJ_FLAGS) = 0;
                                        U8(I32(part_n8 + at + OBJ_SPAWN_X) + OBJ_FACING) = 0;
                                        U16(I32(part_n8 + at + OBJ_SPAWN_Y) + OBJ_FLAGS) = 0;
                                        U8(I32(part_n8 + at + OBJ_SPAWN_Y) + OBJ_FACING) = 0;
                                        if (U8(at + 0xA4) & 1)
                                            boxes2 = I32(obj + OBJ_BOXES + 0x4);
                                        else
                                            boxes2 = I32(obj + OBJ_BOXES);
                                        I32(I32(part_n8 + at + OBJ_TYPE) + OBJ_X) = boxes2 + 1;
                                        I32(I32(part_n8 + at + OBJ_TYPE) + OBJ_Y) = I32(obj + OBJ_BOXES + 0x8);
                                        goto L5;
                                    }
                                    I32(at + 0x90) = 1;
                                    uint32_t part_n12 = U32(part_n8 + at + OBJ_TYPE);
                                    int32_t steps = U16(part_n12 + OBJ_STEPS);
                                    I32(at + 0x58) = (int16_t)steps;
                                    U8(part_n12 + OBJ_FACING) |= 0x80;
                                    uint32_t part_n13 = U32(part_n8 + at + OBJ_SPAWN_Y);
                                    U8(part_n13 + OBJ_FACING) &= ~0x80;
                                    if ((uint32_t)(int16_t)steps < 1) {
                                        if ((int16_t)steps != 0)
                                            goto L6;
                                        uint32_t part_n14 = U32(part_n8 + at + OBJ_TYPE);
                                        object_set_frame(part_n14, U32(part_n14 + OBJ_FRAME));
                                        if (I32(at + 0x60)) {
                                            n16 = I32(part_n8 + at + OBJ_TYPE);
                                            n17 = I32(n16 + 0x55);
                                        } else {
                                            n16 = I32(part_n8 + at + OBJ_TYPE);
                                            n17 = I32(n16 + 0x4D);
                                        }
                                        I32(n16 + 0x31) = n17;
                                        U32(I32(part_n8 + at + OBJ_TYPE) + OBJ_FRAME) = EFFECT_FRAMES + ((1 - I32(at + 0x60)) * 7 + (I32(MISSUB_SET) + (2 - I32(at + 0x58))) + 35) * FRAME_SIZE;
                                        U32(I32(part_n8 + at + OBJ_SPAWN_X) + OBJ_FRAME) = EFFECT_FRAMES + (I32(at + 0x60) * 6 + I32(MISSUB_SET) + 16) * FRAME_SIZE;
                                        if (I32(at + 0x60))
                                            goto L7;
                                    } else {
                                        int32_t missub_set2 = I32(MISSUB_SET);
                                        I32(at + 0x30) = I32(MISSUB_SET) + 35;
                                        I32(at + 0x7C) = 1 - I32(at + 0x60);
                                        I32(at + 0x84) = I32(at + 0x30) + (2 - I32(at + 0x58));
                                        int32_t n18 = EFFECT_FRAMES + (missub_set2 + I32(at + 0x60) * 6 + 17) * FRAME_SIZE;
                                        int32_t n19 = EFFECT_FRAMES + (I32(at + 0x7C) * 7 + I32(at + 0x84)) * FRAME_SIZE;
                                        if (U32(at + 0x58) > 1) {
                                            if (I32(at + 0x58) != 2)
                                                goto L6;
                                            uint32_t part_n15 = U32(part_n8 + at + OBJ_TYPE);
                                            I32(part_n15 + OBJ_X) -= 22;
                                            U32(I32(part_n8 + at + OBJ_TYPE) + OBJ_FRAME) = n19;
                                            U32(I32(part_n8 + at + OBJ_SPAWN_X) + OBJ_FRAME) = n18;
                                            if (I32(at + 0x60))
                                                goto L8;
                                            goto L9;
                                        }
                                        U32(I32(part_n8 + at + OBJ_TYPE) + OBJ_FRAME) = n19;
                                        U32(I32(part_n8 + at + OBJ_SPAWN_X) + OBJ_FRAME) = n18;
                                        if (I32(at + 0x60))
                                            goto L7;
                                    }
                                    int32_t missub_set3 = I32(MISSUB_SET) + 28;
                                    goto L10;
L7:;
                                    missub_set3 = I32(MISSUB_SET) + 24;
                                    goto L10;
L4:;
                                    uint32_t part_n16 = U32(part_n8 + at + OBJ_TYPE);
                                    int32_t steps2 = U16(part_n16 + OBJ_STEPS);
                                    I32(at + 0x94) = (int16_t)steps2;
                                    U8(part_n16 + OBJ_FACING) &= ~0x80;
                                    uint32_t part_n17 = U32(part_n8 + at + OBJ_SPAWN_Y);
                                    U8(part_n17 + OBJ_FACING) &= ~0x80;
                                    I32(at + 0x48) = I32(at + 0x60) * 6;
                                    I32(at + 0x80) = I32(at + 0x60) * 7;
                                    if ((uint32_t)(int16_t)steps2 < 1) {
                                        if ((int16_t)steps2 != 0)
                                            goto L6;
                                        uint32_t part_n18 = U32(part_n8 + at + OBJ_TYPE);
                                        object_set_frame(part_n18, U32(part_n18 + OBJ_FRAME));
                                        int32_t n20 = I32(part_n8 + at + OBJ_TYPE);
                                        I32(n20 + 0x25) = I32(n20 + 0x49);
                                        U32(I32(part_n8 + at + OBJ_TYPE) + OBJ_FRAME) = EFFECT_FRAMES + (I32(MISSUB_SET) + I32(at + 0x94) + I32(at + 0x80) + 35) * FRAME_SIZE;
                                        U32(I32(part_n8 + at + OBJ_SPAWN_X) + OBJ_FRAME) = EFFECT_FRAMES + (I32(MISSUB_SET) + I32(at + 0x48) + 16) * FRAME_SIZE;
                                    } else {
                                        int32_t n21 = EFFECT_FRAMES + (I32(MISSUB_SET) + I32(at + 0x48) + 15) * FRAME_SIZE;
                                        int32_t n22 = EFFECT_FRAMES + (I32(MISSUB_SET) + I32(at + 0x94) + I32(at + 0x80) + 35) * FRAME_SIZE;
                                        if (U32(at + 0x94) > 1) {
                                            if (I32(at + 0x94) != 2)
                                                goto L6;
                                            U32(I32(part_n8 + at + OBJ_TYPE) + OBJ_FRAME) = n22;
                                            U32(I32(part_n8 + at + OBJ_TYPE) + OBJ_FRAME) = EFFECT_FRAMES + (I32(MISSUB_SET) + 30) * FRAME_SIZE;
                                            U32(I32(part_n8 + at + OBJ_SPAWN_X) + OBJ_FRAME) = n21;
                                            if (I32(at + 0x60)) {
                                                I32(at + 0x90) = 1;
                                                uint32_t part_n19 = U32(part_n8 + at + OBJ_TYPE);
                                                I32(part_n19 + OBJ_Y) += 22;
                                                goto L8;
                                            }
                                            uint32_t part_n20 = U32(part_n8 + at + OBJ_TYPE);
                                            I32(part_n20 + OBJ_Y) -= 22;
                                            goto L9;
                                        }
                                        U32(I32(part_n8 + at + OBJ_TYPE) + OBJ_FRAME) = n22;
                                        U32(I32(part_n8 + at + OBJ_SPAWN_X) + OBJ_FRAME) = n21;
                                    }
                                    missub_set3 = I32(MISSUB_SET) + 26;
                                    goto L10;
L9:;
                                    missub_set3 = I32(MISSUB_SET) + 27;
                                    goto L10;
L8:;
                                    missub_set3 = I32(MISSUB_SET) + 25;
L10:;
                                    U32(I32(part_n8 + at + OBJ_SPAWN_Y) + OBJ_FRAME) = EFFECT_FRAMES + missub_set3 * FRAME_SIZE;
L6:;
                                    uint32_t part_n21 = U32(part_n8 + at + OBJ_TYPE);
                                    U16(part_n21 + OBJ_STEPS)++;
                                    uint32_t part_n22 = U32(part_n8 + at + OBJ_TYPE);
                                    if (I16(part_n22 + OBJ_STEPS) < 3)
                                        goto L5;
                                    U16(part_n22 + OBJ_STEPS) = 0;
                                    uint32_t part_n23 = U32(part_n8 + at + OBJ_TYPE);
                                    I32(part_n23 + OBJ_ANIM_STEP)++;
                                    goto L5;
L3:;
                                    uint32_t part_n24 = U32(part_n8 + at + OBJ_TYPE);
                                    I32(part_n24 + OBJ_Y) -= 11;
                                    goto L1;
L2:;
                                    I32(at + 0x90) = 1;
                                    uint32_t part_n25 = U32(part_n8 + at + OBJ_TYPE);
                                    I32(part_n25 + OBJ_Y) += 11;
L1:;
                                    U16(I32(part_n8 + at + OBJ_TYPE) + OBJ_STEPS) = 0;
                                }
L5:;
                                uint32_t part_n26 = U32(part_n8 + at + OBJ_TYPE);
                                if (U8(part_n26 + OBJ_FLAGS) & 8) {
                                    object_hurt_player(part_n26);
                                    object_hurt_player(I32(part_n8 + at + OBJ_SPAWN_X));
                                    object_hurt_player(I32(part_n8 + at + OBJ_SPAWN_Y));
                                }
                            } else {
                                I32(at + 0x9C) = I32(at + 0x6C) + missub_set + 31;
                                int32_t n23 = I32(at + 0xA4);
                                U32(I32(part_n8 + at + OBJ_TYPE) + OBJ_FRAME) = EFFECT_FRAMES + (n23 / 2 * 7 + I32(at + 0x9C)) * FRAME_SIZE;
                                uint32_t part_n27 = U32(part_n8 + at + OBJ_SPAWN_X);
                                U8(part_n27 + OBJ_FLAGS) |= 8;
                                U32(I32(part_n8 + at + OBJ_SPAWN_X) + OBJ_FRAME) = EFFECT_FRAMES + (n23 / 2 * 6 + I32(MISSUB_SET) + 17) * FRAME_SIZE;
                                if (I32(at + 0x5C) == 15) {
                                    uint32_t part_n28 = U32(part_n8 + at + OBJ_TYPE);
                                    U8(part_n28 + OBJ_FLAGS) |= 2;
                                    uint32_t part_n29 = U32(part_n8 + at + OBJ_TYPE);
                                    U8(part_n29 + OBJ_FLAGS) &= ~0x20;
                                    U16(I32(part_n8 + at + OBJ_TYPE) + OBJ_WEAPON) = 3;
                                    U16(I32(part_n8 + at + OBJ_TYPE) + OBJ_HITS) = 2;
                                    uint32_t part_n30 = U32(part_n8 + at + OBJ_SPAWN_Y);
                                    U8(part_n30 + OBJ_FLAGS) |= 8;
                                    uint32_t part_n31 = U32(part_n8 + at + OBJ_SPAWN_Y);
                                    U8(part_n31 + OBJ_FACING) |= 0x80;
                                    if (n23 / 2)
                                        missub_set4 = I32(MISSUB_SET) + 25;
                                    else
                                        missub_set4 = I32(MISSUB_SET) + 27;
                                    U32(I32(part_n8 + at + OBJ_SPAWN_Y) + OBJ_FRAME) = EFFECT_FRAMES + missub_set4 * FRAME_SIZE;
                                }
                                I32(I32(part_n8 + at + OBJ_TYPE) + OBJ_ANIM_STEP) = 0;
                            }
                        } else {
                            uint32_t part_n32 = U32(part_n8 + at + OBJ_TYPE);
                            U8(part_n32 + OBJ_FLAGS) |= 8;
                            U32(I32(part_n8 + at + OBJ_TYPE) + OBJ_FRAME) = EFFECT_FRAMES + (missub_set + (I32(at + 0xA4) >> 1) * 7 + 31) * FRAME_SIZE;
                            if (U8(at + 0x5C) & 3) {
                                if (I32(at + 0x64) == 2) {
                                    uint32_t part_n33 = U32(part_n8 + at + OBJ_TYPE);
                                    I32(part_n33 + OBJ_X)--;
                                }
                            } else {
                                uint32_t part_n34 = U32(part_n8 + at + OBJ_TYPE);
                                I32(part_n34 + OBJ_X)++;
                            }
                            uint32_t part_n35 = U32(part_n8 + at + OBJ_SPAWN_X);
                            U8(part_n35 + OBJ_FLAGS) |= 8;
                            int32_t n24 = I32(at + 0xA4) >> 1;
                            if (I32(at + 0x5C) >= 7)
                                missub_set5 = I32(MISSUB_SET) + 14;
                            else
                                missub_set5 = I32(MISSUB_SET) + I32(at + 0x68) + 12;
                            U32(I32(part_n8 + at + OBJ_SPAWN_X) + OBJ_FRAME) = EFFECT_FRAMES + (n24 * 6 + missub_set5) * FRAME_SIZE;
                        }
                        uint32_t part_n36 = U32(part_n8 + at + OBJ_TYPE);
                        object_set_frame(part_n36, U32(part_n36 + OBJ_FRAME));
                        if (I32(at + 0x90)) {
                            I32(I32(part_n8 + at + OBJ_SPAWN_X) + OBJ_X) = I32(I32(part_n8 + at + OBJ_TYPE) + 0x51);
                            I32(I32(part_n8 + at + OBJ_SPAWN_X) + OBJ_Y) = I32(I32(part_n8 + at + OBJ_TYPE) + 0x55);
                            I32(I32(part_n8 + at + OBJ_SPAWN_Y) + OBJ_X) = I32(I32(part_n8 + at + OBJ_TYPE) + 0x49);
                            n25 = I32(I32(part_n8 + at + OBJ_TYPE) + 0x4D);
                        } else {
                            I32(I32(part_n8 + at + OBJ_SPAWN_X) + OBJ_X) = I32(I32(part_n8 + at + OBJ_TYPE) + 0x49);
                            I32(I32(part_n8 + at + OBJ_SPAWN_X) + OBJ_Y) = I32(I32(part_n8 + at + OBJ_TYPE) + 0x4D);
                            I32(I32(part_n8 + at + OBJ_SPAWN_Y) + OBJ_X) = I32(I32(part_n8 + at + OBJ_TYPE) + 0x51);
                            n25 = I32(I32(part_n8 + at + OBJ_TYPE) + 0x55);
                        }
                        I32(I32(part_n8 + at + OBJ_SPAWN_Y) + OBJ_Y) = n25;
                        uint32_t part_n37 = U32(part_n8 + at + OBJ_SPAWN_X);
                        object_set_frame(part_n37, U32(part_n37 + OBJ_FRAME));
                        uint32_t part_n38 = U32(part_n8 + at + OBJ_SPAWN_Y);
                        object_set_frame(part_n38, U32(part_n38 + OBJ_FRAME));
                        I32(at + 0xA4)++;
                        if (I32(at + 0xA4) >= 4)
                            break;
                        part_n8 += 12;
                    }
                }
                U16(obj + OBJ_TIMER)++;
                int32_t n26 = 0;
                int32_t n27 = 0;
                do {
                    if (U8(I32(at + n26) + OBJ_FLAGS) & 8)
                        n27 = 1;
                    n26 += 12;
                } while (n26 != 48);
                if (!n27) {
                    U8(obj + OBJ_STATE) |= 8;
                    U16(obj + OBJ_STEPS) = 0;
                    U16(obj + OBJ_TIMER) = 0;
                }
            } else {
                U16(obj + OBJ_STEPS)++;
                U16(obj + OBJ_TIMER) = 0;
                if (ASM0(0x072981 /* rand */) & 0x20)
                    U8(obj + OBJ_STATE) |= 1;
                else
                    U8(obj + OBJ_STATE) &= ~1;
            }
        }
    } else {
        if ((uint16_t)spawn_in_view_x(obj, 0) == 0)
            { FREE(FRAME); return; }
        int32_t type = I32(obj + OBJ_TYPE);
        I32(PALETTE_TYPE) = type;
        palette_set_band(U16(TYPE_BANDS + type * 4), U16(TYPE_BANDS + 2 + type * 4));
        int32_t palette_type = I32(PALETTE_TYPE);
        palette_set_band(U16(TYPE_BANDS + palette_type * 4) + 1, U16(TYPE_BANDS + 2 + palette_type * 4) + 1);
        object_reset(obj, obj, 91, EFFECT_FRAMES + I32(MISSUB_SET) * FRAME_SIZE, 64);
        I32(obj + OBJ_SPAWN_X) = I32(obj + OBJ_X);
        I32(obj + OBJ_SPAWN_Y) = I32(obj + OBJ_Y);
        I32(obj + OBJ_Y) += 64;
        object_set_frame(obj, U32(obj + OBJ_FRAME));
        U8(obj + OBJ_FLAGS) |= 0x8A;
        U16(obj + OBJ_WEAPON) = 5;
        U16(obj + OBJ_DAMAGE) = 4;
        uint32_t part_n39 = U32(at + 0x54);
        U8(part_n39 + OBJ_FLAGS) |= 8;
        U32(I32(at + 0x54) + OBJ_FRAME) = EFFECT_FRAMES + (I32(MISSUB_SET) + 1) * FRAME_SIZE;
        uint32_t part_n40 = U32(at + 0x54);
        I32(part_n40 + OBJ_X) = I32(obj + OBJ_BOXES + 0x10);
        I32(part_n40 + OBJ_Y) = I32(obj + OBJ_BOXES + 0x14);
        U16(part_n40 + OBJ_STEPS) = 0;
        uint32_t part_n41 = U32(at + 0x50);
        U8(part_n41 + OBJ_FLAGS) |= 8;
        U32(I32(at + 0x50) + OBJ_FRAME) = EFFECT_FRAMES + (I32(MISSUB_SET) + 4) * FRAME_SIZE;
        uint32_t part_n42 = U32(at + 0x4C);
        U8(part_n42 + OBJ_FLAGS) |= 8;
        uint32_t part_n43 = U32(at + 0x4C);
        U32(part_n43 + OBJ_FRAME) = EFFECT_FRAMES + (I32(MISSUB_SET) + 9) * FRAME_SIZE;
        U16(part_n43 + OBJ_STEPS) = 0;
        U8(part4 + OBJ_FLAGS) |= 0xA;
        U32(part4 + OBJ_FRAME) = EFFECT_FRAMES + (I32(MISSUB_SET) + 8) * FRAME_SIZE;
        U16(part4 + OBJ_WEAPON) = 5;
        U16(part4 + OBJ_HITS) = 6;
        U16(part4 + OBJ_DAMAGE) = 4;
        int32_t stage_scroll = I32(STAGE_SCROLL);
        I32(ANGLERGE_OLD_LEFT) = I32(stage_scroll + 0x18);
        I32(ANGLERGE_OLD_RIGHT) = I32(stage_scroll + 0x1C);
        I32(stage_scroll + 0x1C) = I32(obj + OBJ_CHECK_LEFT) + 0x140;
        e_sound_play(67);
    }
    if (I16(obj + OBJ_HITS) > 0)
        object_hurt_player(obj);
    else {
        if (!(U8(obj + OBJ_STATE) & 0x10)) {
            U8(part4 + OBJ_FLAGS) &= ~2;
            U16(part4 + OBJ_HITS) = 0;
            U8(obj + OBJ_STATE) |= 0x10;
            I32(obj + OBJ_AIM_X) = 0;
            e_sound_play(66);
        }
        if (U8(obj + OBJ_AIM_X) & 2)
            U8(obj + OBJ_FLAGS) &= ~8;
        else
            U8(obj + OBJ_FLAGS) |= 8;
        if (!(U8(obj + OBJ_AIM_X) & 3)) {
            int32_t x_ = I32(obj + OBJ_X);
            I32(at + 0x9C) = x_ + (ASM0(0x072981 /* rand */) & 0x3F) - 30;
            int32_t y = I32(obj + OBJ_Y);
            int32_t n28 = (ASM0(0x072981 /* rand */) & 0xF) + y - 10;
            I32(SPAWNER + OBJ_X) = I32(at + 0x9C);
            I32(SPAWNER + OBJ_Y) = n28;
            object_spawn(SPAWNER, 0);
        }
        if (I32(obj + OBJ_AIM_X) == 51 && U8(obj + OBJ_STATE) & 4 && !(U8(obj + OBJ_STATE) & 8))
            I32(obj + OBJ_AIM_X) = 47;
        I32(obj + OBJ_AIM_X)++;
        if (I32(obj + OBJ_AIM_X) != 52) {
            if (I32(obj + OBJ_AIM_X) != 56) {
                if (I32(obj + OBJ_AIM_X) != 60) {
                    if (I32(obj + OBJ_AIM_X) <= 63)
                        goto L11;
                    int32_t stage_scroll2 = I32(STAGE_SCROLL);
                    I32(stage_scroll2 + 0x18) = I32(ANGLERGE_OLD_LEFT);
                    I32(stage_scroll2 + 0x1C) = I32(ANGLERGE_OLD_RIGHT);
                    int32_t j = 0;
                    uint32_t part_n44 = obj;
                    while (j < I32(TYPE_SLOTS + I32(obj + OBJ_TYPE) * 4)) {
                        U16(part_n44 + OBJ_FLAGS) = 0;
                        U16(part_n44 + OBJ_STATE) = 0;
                        j++;
                        part_n44 += OBJ_SIZE;
                    }
                    U16(CAMERA_FREE) = 1;
                    { FREE(FRAME); return; }
                }
                n29 = obj;
            } else
                n29 = I32(at + 0x50);
        } else
            n29 = I32(at + 0x54);
        drop_random_item(n29);
    }
L11:;
    uint32_t part_n45 = U32(at + 0x54);
    U32(part_n45 + OBJ_FRAME) = EFFECT_FRAMES + (I32(ANGLERGE_PROPELLER_FRAMES + I16(I32(at + 0x54) + OBJ_STEPS) / 8 * 4) + I32(MISSUB_SET) + 1) * FRAME_SIZE;
    U16(part_n45 + OBJ_STEPS)++;
    U8(part_n45 + OBJ_STEPS + 1) = 0;
    U8(part_n45 + OBJ_STEPS) &= ~0xE0;
    uint32_t part_n46 = U32(at + 0x4C);
    U32(part_n46 + OBJ_FRAME) = EFFECT_FRAMES + (I16(I32(at + 0x4C) + OBJ_STEPS) / 11 + I32(MISSUB_SET) + 9) * FRAME_SIZE;
    U16(part_n46 + OBJ_STEPS)++;
    U16(I32(at + 0x4C) + OBJ_STEPS) = I16(part_n46 + OBJ_STEPS) % 33;
    if (I16(part4 + OBJ_HITS) <= 0 && (U8(part4 + OBJ_FLAGS) & 8 || U8(part4 + OBJ_STATE) & 0x20)) {
        if (!(U8(part4 + OBJ_STATE) & 0x10)) {
            U8(part4 + OBJ_STATE) |= 0x30;
            U16(part4 + OBJ_STEPS) = 0;
            object_spawn(I32(at + 0x4C), 0);
            I32(part4 + OBJ_AIM_X) = -4;
            I32(part4 + OBJ_AIM_Y) = -4;
            uint32_t part_n47 = U32(at + 0x4C);
            I32(part_n47 + OBJ_AIM_X) = -4;
            I32(part_n47 + OBJ_AIM_Y) = -4;
        }
        I32(part4 + OBJ_X) += I32(part4 + OBJ_AIM_X);
        I32(part4 + OBJ_Y) += I32(part4 + OBJ_AIM_Y);
        I32(part4 + OBJ_AIM_Y)++;
        uint32_t part_n48 = U32(at + 0x4C);
        I32(part_n48 + OBJ_X) += I32(I32(at + 0x4C) + OBJ_AIM_X);
        I32(part_n48 + OBJ_Y) += I32(part_n48 + OBJ_AIM_Y);
        I32(part_n48 + OBJ_AIM_Y)++;
        if (I16(part4 + OBJ_STEPS) / 2 % 2)
            U8(part4 + OBJ_FLAGS) |= 8;
        else
            U8(part4 + OBJ_FLAGS) &= ~8;
        U16(part4 + OBJ_STEPS)++;
        if (I16(part4 + OBJ_STEPS) >= 25) {
            U8(part4 + OBJ_STATE) &= ~0x20;
            U8(part4 + OBJ_FLAGS) &= ~0x28;
            uint32_t part_n49 = U32(at + 0x4C);
            U8(part_n49 + OBJ_FLAGS) &= ~0x28;
        }
    } else
        object_hurt_player(part4);
    object_set_frame(obj, U32(obj + OBJ_FRAME));
    uint32_t part_n50 = U32(at + 0x54);
    I32(part_n50 + OBJ_X) = I32(obj + OBJ_BOXES + 0x10);
    I32(part_n50 + OBJ_Y) = I32(obj + OBJ_BOXES + 0x14);
    object_set_frame(part_n50, U32(part_n50 + OBJ_FRAME));
    uint32_t part_n51 = U32(at + 0x50);
    I32(part_n51 + OBJ_X) = I32(obj + OBJ_BOXES + 0x18);
    I32(part_n51 + OBJ_Y) = I32(obj + OBJ_BOXES + 0x1C);
    object_set_frame(part_n51, U32(part_n51 + OBJ_FRAME));
    if (!(U8(part4 + OBJ_STATE) & 0x20)) {
        uint32_t part_n52 = U32(at + 0x4C);
        I32(part_n52 + OBJ_X) = I32(obj + OBJ_BOXES + 0x20);
        I32(part_n52 + OBJ_Y) = I32(obj + OBJ_BOXES + 0x24);
    }
    uint32_t part_n53 = U32(at + 0x4C);
    object_set_frame(part_n53, U32(part_n53 + OBJ_FRAME));
    I32(part4 + OBJ_X) = I32(I32(at + 0x4C) + 0x49);
    I32(part4 + OBJ_Y) = I32(I32(at + 0x4C) + 0x4D);
    object_set_frame(part4, U32(part4 + OBJ_FRAME));
    if (I16(obj + OBJ_HITS) > 0 && U8(obj + OBJ_STATE) & 8) {
        U8(obj + OBJ_STATE) &= ~8;
        if (U8(obj + OBJ_STATE) & 4 && ASM0(0x072981 /* rand */) & 3) {
            U8(obj + OBJ_STATE) &= ~4;
            if (!(ASM0(0x072981 /* rand */) & 0x80)) {
                U8(obj + OBJ_STATE) |= 0x80;
                goto L12;
            }
        } else
            U8(obj + OBJ_STATE) |= 4;
        U8(obj + OBJ_STATE) &= ~0x80;
L12:;
        U16(I32(at + 0x50) + OBJ_TIMER) = 0;
    }
    if (U8(obj + OBJ_FLAGS) & 0x20 && I16(obj + OBJ_HITS) > 0)
        e_object_flash(obj);
    FREE(FRAME);
}
#undef FRAME

/* whether the block at x, y is one it digs */
uint32_t rocky_can_dig(uint32_t a, uint32_t b)
{
    int32_t block = map_get_block(a, b, 1);
    if (((uint16_t)block < 0xC2 || (uint16_t)block > 0xC9) && ((uint16_t)block < 0x130 || (uint16_t)block > 0x135) && (uint16_t)block != 0x141 && (uint16_t)block != 0x142)
        return 0;
    return 1;
}

/* whether a block goes as it digs: those it digs, and a few more */
uint32_t rocky_digs_out(uint32_t a, uint32_t b)
{
    int32_t block = map_get_block(a, b, 1);
    if (((uint16_t)block >= 0xC2 && (uint16_t)block <= 0xC9) || ((uint16_t)block >= 0x130 && (uint16_t)block <= 0x139))
        return 1;
    switch ((uint16_t)block) {
    case 0x124: case 0x141: case 0x142: case 0x145:
        return 1;
    default:
        return 0;
    }
    return 0;
}

/* the block at x, y, dug, by what's around it */
void rocky_dig(uint32_t a, uint32_t b, uint32_t c)
{
    int32_t n = 0;

    int32_t got = rocky_can_dig(a - 16, b);
    int32_t got2 = rocky_can_dig(a + 16, b);
    int32_t got3 = rocky_can_dig(a, b - 16);
    int32_t got4 = rocky_can_dig(a, b + 16);
    if ((int32_t)b <= (int32_t)(((c - 3) & ~0xFF) | (uint8_t)((c - 3) & 0xF0))) {
        if (rocky_digs_out(a, b))
            return;
        if (got && got3)
            n = 0x256;
        else if (got2 && got3)
            n = 0x252;
        else if (got2 && got4)
            n = 0x25A;
        else if (got && got4)
            n = 0x259;
        else if (got)
            n = 0x257;
        else if (got2)
            n = 0x25B;
        else if (got3)
            n = 0x251;
        else
            n = 0;
        if (got4)
            n = -1;
        if (n < 0)
            return;
    } else {
        if ((uint16_t)map_get_block(a, b - 16, 1) != 0 || !rocky_can_dig(a, b))
            return;
        int32_t block = map_get_block(a - 16, b, 1);
        if ((uint16_t)block >= 0x13E && (uint16_t)block <= 0x140) {
            n = (uint16_t)block + 1;
            if (n == 0x141)
                n = 0x13E;
        } else
            n = 0x140;
    }
    map_set_block(a, b, 1, (uint16_t)n);
}

/* digs its tunnel as it goes, in the map; its spikes kill at once */
void enemy_5C_rocky(uint32_t obj)
{
    I32(PROBE_H) = 2;
    I32(PROBE_DY) = -2;
    if (U8(obj + OBJ_FLAGS) & 0x80) {
        if (U8(obj + OBJ_STATE) & 1) {
            if (!(U8(obj + OBJ_STATE) & 2) && I16(obj + OBJ_HITS) > 0) {
                int32_t boxes = I32(obj + OBJ_BOXES);
                for (int32_t n = (boxes & ~0xFFFF) | (uint16_t)(boxes & 0xFFF0); n <= I32(obj + OBJ_BOXES + 0x4); n += 16) {
                    int32_t n2 = I32(obj + OBJ_BOXES + 0x8);
                    for (int32_t n3 = (n2 & ~0xFFFF) | (uint16_t)(n2 & 0xFFF0); n3 <= I32(obj + OBJ_BOXES + 0xC); n3 += 16) {
                        if (rocky_can_dig(n, n3)) {
                            int32_t i = 0;
                            do {
                                I32(SPAWNER + OBJ_X) = (ASM0(0x072981 /* rand */) & 0xF) + n - 8;
                                I32(SPAWNER + OBJ_Y) = (ASM0(0x072981 /* rand */) & 0xF) + n3 - 8;
                                I32(SPAWNER + OBJ_AIM_X) = (ASM0(0x072981 /* rand */) & 7) - 3;
                                I32(SPAWNER + OBJ_AIM_Y) = (ASM0(0x072981 /* rand */) & 3) - 3;
                                I32(SPAWNER + OBJ_FRAME) = EFFECT_FRAMES + (I32(ROCKY_SET) + i + 4) * FRAME_SIZE;
                                object_spawn(SPAWNER, 40);
                                i++;
                            } while (i < 3);
                            if (!I32(SHAKE))
                                I32(SHAKE) = 15;
                        }
                        if (rocky_digs_out(n, n3))
                            map_set_block(n, n3, 1, 0);
                    }
                }
                object_set_frame(obj, U32(obj + OBJ_FRAME));
                int32_t boxes2 = I32(obj + OBJ_BOXES);
                int32_t n4 = I32(obj + OBJ_BOXES + 0x4);
                int32_t n5 = I32(obj + OBJ_BOXES + 0x8);
                int32_t n6 = I32(obj + OBJ_BOXES + 0xC);
                for (int32_t n7 = ((boxes2 - 16) & ~0xFFFF) | (uint16_t)((boxes2 - 16) & 0xFFF0); n7 <= (((n4 + 32) & ~0xFF) | (uint8_t)((n4 + 32) & 0xF0)); n7 += 16) {
                    for (int32_t n8 = ((n5 - 16) & ~0xFF) | (uint8_t)((n5 - 16) & 0xF0); n8 <= (((n6 + 32) & ~0xFF) | (uint8_t)((n6 + 32) & 0xF0)); n8 += 16) {
                        if (n7 >= I32(obj + OBJ_CHECK_LEFT) && n7 <= I32(obj + OBJ_CHECK_RIGHT) && n8 >= I32(obj + OBJ_CHECK_TOP) && n8 <= I32(obj + OBJ_CHECK_BOTTOM))
                            rocky_dig(n7, n8, I32(obj + OBJ_BOTTOM));
                    }
                }
                U16(obj + OBJ_STEPS)++;
                if (I16(obj + OBJ_STEPS) > 11)
                    U16(obj + OBJ_STEPS) = 0;
                I32(PUSH_X) = 2;
                U16(obj + OBJ_TIMER)++;
                uint32_t hit = ASM(0x035F87 /* layer_render */, obj, 1, 1);
                I32(obj + OBJ_X) += I32(PUSH_X);
                I32(obj + OBJ_Y) += I32(PUSH_Y);
                if ((hit >> 8) & 4) {
                    U16(obj + OBJ_STEPS) = 0;
                    U16(obj + OBJ_TIMER) = 0;
                    U8(obj + OBJ_STATE) |= 2;
                }
                object_set_frame(obj, EFFECT_FRAMES + (I32(ROCKY_SET) + I32(ROCKY_FRAMES + ((I16(obj + OBJ_STEPS) >> 1) << 2))) * FRAME_SIZE);
                if (U16(obj + OBJ_STEPS) == 6)
                    e_sound_play(84);
                I32(SPAWNER + OBJ_LEFT) = I32(obj + OBJ_BOXES);
                I32(SPAWNER + OBJ_RIGHT) = I32(obj + OBJ_BOXES + 0x4);
                I32(SPAWNER + OBJ_TOP) = I32(obj + OBJ_BOXES + 0x8);
                I32(SPAWNER + OBJ_BOTTOM) = I32(obj + OBJ_BOXES + 0xC);
                if ((uint16_t)hitbox_collide(SPAWNER, PLAYER) != 0)
                    U16(PLAYER_ENERGY) = 0;
                else
                    object_hurt_player(obj);
            } else {
                if (U8(obj + OBJ_STEPS) & 1) {
                    U8(obj + OBJ_FLAGS) ^= 8;
                    int32_t x_ = I32(obj + OBJ_X);
                    I32(SPAWNER + OBJ_X) = x_ + (int32_t)ASM0(0x072981 /* rand */) % 50 - 24;
                    int32_t y = I32(obj + OBJ_Y);
                    I32(SPAWNER + OBJ_Y) = y + (int32_t)ASM0(0x072981 /* rand */) % 40 - 20;
                    object_spawn(SPAWNER, 0);
                }
                U16(obj + OBJ_STEPS)++;
                if (I16(obj + OBJ_STEPS) >= 70)
                    U16(obj + OBJ_FLAGS) = 0;
            }
        } else if (I32(PLAYER + OBJ_Y) >= I32(obj + OBJ_TOP))
            U8(obj + OBJ_STATE) |= 1;
    } else if ((uint16_t)spawn_in_view(obj) != 0) {
        int32_t type = I32(obj + OBJ_TYPE);
        I32(PALETTE_TYPE) = type;
        palette_set_band(U16(TYPE_BANDS + type * 4), U16(TYPE_BANDS + 2 + type * 4));
        object_reset(obj, obj, 92, EFFECT_FRAMES + I32(ROCKY_SET) * FRAME_SIZE, 40);
        U8(obj + OBJ_FLAGS) |= 0x8A;
        U16(obj + OBJ_STEPS) = 1;
        U16(obj + OBJ_TIMER) = 0;
        I32(obj + OBJ_SPEED_X) = 0;
        I32(obj + OBJ_SPEED_Y) = 0;
        U16(obj + OBJ_WEAPON) = 9;
        U16(obj + OBJ_DAMAGE) = 2;
        object_set_frame(obj, U32(obj + OBJ_FRAME));
    }
    if (U8(obj + OBJ_FLAGS) & 0x20 && I16(obj + OBJ_HITS) > 0)
        e_object_flash(obj);
}

/* a whirlpool that lifts X */
void enemy_5E_whirlpool(uint32_t obj)
{
    uint32_t part1 = obj + OBJ_SIZE;
    uint32_t part2 = obj + 2 * OBJ_SIZE;
    uint32_t part3 = obj + 3 * OBJ_SIZE;

    if ((uint16_t)object_despawn_off_x(obj, obj) != 0)
        U8(obj + OBJ_FLAGS) |= 0x40;
    else if (U8(obj + OBJ_FLAGS) & 0x80) {
        if (U8(obj + OBJ_STATE) & 1) {
            object_set_frame(obj, EFFECT_FRAMES + ((I16(obj + OBJ_TIMER) >> 1) + I32(WHIRL_SET) + 3) * FRAME_SIZE);
            object_set_frame(part1, EFFECT_FRAMES + ((I16(obj + OBJ_TIMER) >> 1) + I32(WHIRL_SET) + 3) * FRAME_SIZE);
            object_set_frame(part2, EFFECT_FRAMES + ((I16(obj + OBJ_TIMER) >> 1) + I32(WHIRL_SET) + 3) * FRAME_SIZE);
            object_set_frame(part3, EFFECT_FRAMES + ((I16(obj + OBJ_TIMER) >> 1) + I32(WHIRL_SET) + 3) * FRAME_SIZE);
            U16(obj + OBJ_TIMER)++;
            if (I16(obj + OBJ_TIMER) > 5) {
                U16(obj + OBJ_TIMER) = 0;
                if (I32(CAMERA_Y) < I32(obj + OBJ_CHECK_BOTTOM))
                    e_sound_play(69);
            }
            int32_t player_x = I32(PLAYER + OBJ_X);
            if (player_x >= I32(obj + OBJ_CHECK_LEFT) && player_x <= I32(obj + OBJ_CHECK_RIGHT)) {
                int32_t player_y = I32(PLAYER + OBJ_Y);
                if (player_y >= I32(obj + OBJ_CHECK_TOP) && player_y <= I32(obj + OBJ_CHECK_BOTTOM)) {
                    U8(PLAYER_HIT_SIDE) |= 0x40;
                    if (!(U8(PLAYER + 0x80) & 0x1F)) {
                        I32(PLAYER + OBJ_SPEED_Y) = 0;
                        U16(PLAYER + OBJ_STEPS) = 0;
                        U16(PLAYER + 0x80) &= 0x8FC0;
                        U8(PLAYER + 0x80) |= 0x10;
                    }
                    if (I32(PLAYER + OBJ_SPEED_Y) > -3)
                        I32(PLAYER + OBJ_SPEED_Y)--;
                    I32(PLAYER + OBJ_SPEED_X) = 0;
                }
            }
            int32_t steps = U16(obj + OBJ_STEPS);
            U16(obj + OBJ_STEPS) = steps - 1;
            if ((uint16_t)(steps - 1) == 0) {
                U8(obj + OBJ_STATE) &= ~1;
                U8(obj + OBJ_FLAGS) &= ~8;
                U8(part1 + OBJ_FLAGS) &= ~8;
                U8(part2 + OBJ_FLAGS) &= ~8;
                U8(part3 + OBJ_FLAGS) &= ~8;
                I32(obj + OBJ_ANIM_STEP)++;
            }
        } else {
            e_anim_run(WHIRLPOOL_SCRIPT, obj);
            int32_t anim_cmd = U16(ANIM_CMD);
            switch ((uint16_t)anim_cmd) {
            case 0:
                break;
            case 1:
                U8(obj + OBJ_FLAGS) |= 8;
                break;
            case 2:
                U8(obj + OBJ_FLAGS) |= 8;
                U8(part1 + OBJ_FLAGS) |= 8;
                U8(part2 + OBJ_FLAGS) |= 8;
                U8(part3 + OBJ_FLAGS) |= 8;
                U8(obj + OBJ_STATE) |= 1;
                U16(obj + OBJ_TIMER) = 0;
                U16(obj + OBJ_STEPS) = 0x78;
                break;
            }
        }
    } else if ((uint16_t)spawn_in_view_x(obj, 1) != 0) {
        int32_t type = I32(obj + OBJ_TYPE);
        I32(PALETTE_TYPE) = type;
        palette_set_band(U16(TYPE_BANDS + type * 4), U16(TYPE_BANDS + 2 + type * 4));
        object_reset(obj, obj, 94, EFFECT_FRAMES + I32(WHIRL_SET) * FRAME_SIZE, 0);
        U8(obj + OBJ_FLAGS) |= 0x80;
        U16(obj + OBJ_STATE) = 0;
        I32(part1 + OBJ_X) = I32(obj + OBJ_X);
        I32(part1 + OBJ_Y) = I32(obj + OBJ_Y) - 64;
        I32(part2 + OBJ_X) = I32(obj + OBJ_X);
        I32(part2 + OBJ_Y) = I32(obj + OBJ_Y) - 0x80;
        I32(part3 + OBJ_X) = I32(obj + OBJ_X);
        I32(part3 + OBJ_Y) = I32(obj + OBJ_CHECK_TOP) + 56;
        I32(obj + OBJ_ANIM_STEP) = 0;
    }
}

/* throws a piece: speed x, y, frame */
void shelter_piece(uint32_t a, uint32_t b, uint32_t c)
{
    I32(SPAWNER + OBJ_FRAME) = c;
    I32(SPAWNER + OBJ_AIM_X) = a;
    I32(SPAWNER + OBJ_AIM_Y) = b;
    object_spawn(SPAWNER, 40);
}

/* an igloo; breaks into pieces */
void enemy_62_snow_shelter(uint32_t obj)
{
    uint32_t part1 = obj + OBJ_SIZE;
    uint32_t part6 = obj + 6 * OBJ_SIZE;
    uint32_t part11 = obj + 11 * OBJ_SIZE;
    uint32_t part_ = 0;

    if ((uint16_t)object_despawn_off(obj, 0) != 0) {
        U16(obj + OBJ_FLAGS) = 0;
        U16(obj + OBJ_STATE) = 0;
        U8(obj + OBJ_FLAGS) |= 0x40;
    } else if (U8(obj + OBJ_FLAGS) & 0x80) {
        if (I16(obj + OBJ_HITS) <= 0) {
            U8(SPAWNER + OBJ_FACING) = 0;
            I32(SPAWNER + OBJ_Y) = I32(obj + OBJ_Y);
            I32(SPAWNER + OBJ_X) = I32(obj + OBJ_X) - 32;
            shelter_piece(-4, -9, EFFECT_FRAMES + I32(SHELTER_SET) * FRAME_SIZE);
            I32(SPAWNER + OBJ_X) = I32(obj + OBJ_X) + 48;
            shelter_piece(4, -9, EFFECT_FRAMES + (I32(SHELTER_SET) + 1) * FRAME_SIZE);
            I32(SPAWNER + OBJ_X) = I32(obj + OBJ_X) + 8;
            shelter_piece(-3, -4, EFFECT_FRAMES + (I32(SHELTER_SET) + 2) * FRAME_SIZE);
            shelter_piece(1, -5, EFFECT_FRAMES + (I32(SHELTER_SET) + 2) * FRAME_SIZE);
            shelter_piece(-1, -10, EFFECT_FRAMES + (I32(SHELTER_SET) + 3) * FRAME_SIZE);
            shelter_piece(2, -6, EFFECT_FRAMES + (I32(SHELTER_SET) + 4) * FRAME_SIZE);
            shelter_piece(3, -6, EFFECT_FRAMES + (I32(SHELTER_SET) + 5) * FRAME_SIZE);
            shelter_piece(4, -6, EFFECT_FRAMES + (I32(SHELTER_SET) + 5) * FRAME_SIZE);
            shelter_piece(-3, -6, EFFECT_FRAMES + (I32(SHELTER_SET) + 6) * FRAME_SIZE);
            shelter_piece(-1, -4, EFFECT_FRAMES + (I32(SHELTER_SET) + 6) * FRAME_SIZE);
            shelter_piece(-4, -7, EFFECT_FRAMES + (I32(SHELTER_SET) + 7) * FRAME_SIZE);
            shelter_piece(4, -6, EFFECT_FRAMES + (I32(SHELTER_SET) + 7) * FRAME_SIZE);
            shelter_piece(3, -5, EFFECT_FRAMES + (I32(SHELTER_SET) + 7) * FRAME_SIZE);
            shelter_piece(-2, -7, EFFECT_FRAMES + (I32(SHELTER_SET) + 8) * FRAME_SIZE);
            shelter_piece(4, -5, EFFECT_FRAMES + (I32(SHELTER_SET) + 8) * FRAME_SIZE);
            shelter_piece(3, -4, EFFECT_FRAMES + (I32(SHELTER_SET) + 8) * FRAME_SIZE);
            I32(obj + OBJ_X) -= 8;
            object_spawn(obj, 0);
            I32(obj + OBJ_X) += 32;
            object_spawn(obj, 0);
            U16(obj + OBJ_FLAGS) = 0;
            U16(obj + OBJ_STATE) = 0;
            map_copy_area(0, 0, 6, 4, I32(obj + OBJ_SPAWN_X) - 32, I32(obj + OBJ_SPAWN_Y) - 64, 1);
            map_copy_area(0, 0, 6, 4, I32(obj + OBJ_SPAWN_X) - 32, I32(obj + OBJ_SPAWN_Y) - 64, 2);
        } else {
            switch (U16(obj + OBJ_TIMER)) {
            case 64: case 0x80: case 0xC0:
                if (U8(part1 + OBJ_FLAGS) & 0x40) {
                    if (U8(part6 + OBJ_FLAGS) & 0x40) {
                        if (U8(part11 + OBJ_FLAGS) & 0x40)
                            part_ = 0;
                        else
                            part_ = part11;
                    } else
                        part_ = part6;
                } else
                    part_ = part1;
                if (part_) {
                    I32(part_ + OBJ_TYPE) = 42;
                    U8(part_ + OBJ_FLAGS) |= 0x40;
                    U8(part_ + OBJ_STATE + 1) |= 0x80;
                    I32(part_ + OBJ_SPAWN_Y) = I32(obj + OBJ_Y);
                    if (I32(obj + OBJ_X) + 8 <= I32(PLAYER + OBJ_X)) {
                        I32(part_ + OBJ_SPAWN_X) = I32(obj + OBJ_RIGHT) - 8;
                        U8(part_ + OBJ_SPAWN_FACING) = 0;
                    } else {
                        I32(part_ + OBJ_SPAWN_X) = I32(obj + OBJ_LEFT) + 8;
                        U8(part_ + OBJ_SPAWN_FACING) = 0x80;
                    }
                    I32(part_ + OBJ_CHECK_LEFT) = I32(obj + OBJ_CHECK_LEFT);
                    I32(part_ + OBJ_CHECK_RIGHT) = I32(obj + OBJ_CHECK_RIGHT);
                    I32(part_ + OBJ_CHECK_TOP) = I32(obj + OBJ_CHECK_TOP);
                    I32(part_ + OBJ_CHECK_BOTTOM) = I32(obj + OBJ_CHECK_BOTTOM);
                }
                break;
            }
            U16(obj + OBJ_TIMER)++;
            U8(obj + OBJ_TIMER + 1) &= 1;
        }
    } else if ((uint16_t)spawn_in_view(obj) != 0) {
        int32_t type = I32(obj + OBJ_TYPE);
        I32(PALETTE_TYPE) = type;
        palette_set_band(U16(TYPE_BANDS + type * 4), U16(TYPE_BANDS + 2 + type * 4));
        U8(obj + OBJ_FLAGS) |= 0x82;
        int32_t spawn_x = I32(obj + OBJ_SPAWN_X);
        I32(obj + OBJ_X) = spawn_x;
        I32(obj + OBJ_LEFT) = spawn_x - 32;
        I32(obj + OBJ_RIGHT) = I32(obj + OBJ_SPAWN_X) + 48;
        I32(obj + OBJ_Y) = I32(obj + OBJ_SPAWN_Y) - 9;
        I32(obj + OBJ_TOP) = I32(obj + OBJ_SPAWN_Y) - 33;
        I32(obj + OBJ_BOTTOM) = I32(obj + OBJ_SPAWN_Y);
        U16(obj + OBJ_WEAPON) = 17;
        U16(obj + OBJ_HITS) = 16;
        U16(obj + OBJ_TIMER) = 0;
    }
}

/* stage 3's bat, hanging rolled up at first */
void enemy_63_boss_bat(uint32_t obj)
{
    if ((uint16_t)object_despawn_off(obj, obj) != 0)
        U8(obj + OBJ_FLAGS) |= 0x40;
    else if (U8(obj + OBJ_FLAGS) & 0x80) {
        if (I16(obj + OBJ_HITS) <= 0) {
            object_spawn(obj, 0);
            if ((int32_t)(ASM0(0x072981 /* rand */) & 0xFF) < 96)
                object_spawn(obj, 13);
            U8(obj + OBJ_FLAGS) &= ~0x8A;
            U16(obj + OBJ_STATE) = 0;
        } else {
            if (U8(obj + OBJ_STATE) & 1) {
                I32(obj + OBJ_X) += I32(obj + OBJ_AIM_X);
                I32(obj + OBJ_Y) += I32(obj + OBJ_AIM_Y);
                object_step(obj);
                if (!U16(obj + OBJ_TIMER))
                    object_aim_at(obj, I32(PLAYER + OBJ_X), I32(PLAYER + OBJ_Y) - 12, 2);
            } else if (U8(obj + OBJ_STATE) & 2) {
                I32(PUSH_X) = 0;
                I32(PUSH_Y) = -4;
                I32(PROBE_DX) = -16;
                I32(PROBE_W) = 6;
                if (ASM(0x035F87 /* layer_render */, obj, 1, 0) & 0x20) {
                    U8(obj + OBJ_STATE) &= ~2;
                    I32(obj + OBJ_Y) += 8;
                    I32(obj + OBJ_ANIM_STEP)++;
                }
                I32(obj + OBJ_X) += I32(PUSH_X);
                I32(obj + OBJ_Y) += I32(PUSH_Y);
                if (!(U8(obj + OBJ_FLAGS) & 8))
                    U8(obj + OBJ_FLAGS) &= ~0x8A;
            } else {
                e_anim_run(BOSS_BAT_SCRIPT, obj);
                int32_t anim_cmd = U16(ANIM_CMD);
                switch ((uint16_t)anim_cmd) {
                case 0:
                    break;
                case 1:
                    U8(obj + OBJ_STATE) |= 1;
                    object_aim_at(obj, I32(PLAYER + OBJ_X), I32(PLAYER + OBJ_Y) - 12, 2);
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
                object_set_frame(obj, EFFECT_FRAMES + (I32(BOSBAT_SET) + I32(BOSS_BAT_WINGS + (I16(obj + OBJ_TIMER) >> 1) * 4) + 4) * FRAME_SIZE);
                U16(obj + OBJ_TIMER)++;
                if (I16(obj + OBJ_TIMER) >= 24) {
                    U16(obj + OBJ_TIMER) = 0;
                    e_sound_play(83);
                }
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
            anim_goto(BOSS_BAT_SCRIPT, obj, 0x8001);
        }
    } else if ((uint16_t)spawn_in_view(obj) != 0) {
        int32_t type = I32(obj + OBJ_TYPE);
        I32(PALETTE_TYPE) = type;
        palette_set_band(U16(TYPE_BANDS + type * 4), U16(TYPE_BANDS + 2 + type * 4));
        object_reset(obj, obj, 99, EFFECT_FRAMES + I32(BOSBAT_SET) * FRAME_SIZE, 2);
        U16(obj + OBJ_STATE) = 0;
        U8(obj + OBJ_FLAGS2) = 0;
        U8(obj + OBJ_FLAGS) &= 0x40;
        U8(obj + OBJ_FLAGS) |= 0x8A;
        U16(obj + OBJ_WEAPON) = 1;
        U16(obj + OBJ_DAMAGE) = 1;
        int32_t bosbat_set = I32(BOSBAT_SET);
        I32(obj + OBJ_Y) += 8;
        object_set_frame(obj, EFFECT_FRAMES + bosbat_set * FRAME_SIZE);
        I32(obj + OBJ_ANIM_STEP) = 0;
    }
}

/* a tank for spare energy */
void enemy_64_sub_tank(uint32_t obj)
{
    if ((uint16_t)object_despawn_off(obj, obj) != 0) {
        U16(obj + OBJ_FLAGS) = 0;
        U8(obj + OBJ_FLAGS) |= 0x40;
    } else if (U8(obj + OBJ_FLAGS) & 0x80) {
        object_set_frame(obj, EFFECT_FRAMES + ((I16(obj + OBJ_STEPS) >> 2) + I32(ETANK_SET)) * FRAME_SIZE);
        U16(obj + OBJ_STEPS)++;
        U8(obj + OBJ_STEPS + 1) = 0;
        U8(obj + OBJ_STEPS) &= 7;
        if ((uint16_t)hitbox_collide(PLAYER, obj) != 0) {
            U16(obj + OBJ_FLAGS) = 0;
            I32(TANKS_GOT) |= I32(BIT_MASKS + I32(STAGE) * 4);
            I32(STORES + I32(STORES_COUNT) * 4) = 0;
            I32(STORES_COUNT)++;
            e_sound_play(34);
        } else if (I32(WEAPON) == 7) {
            for (int32_t n = 0; n < 0x23D; n += OBJ_SIZE) {
                if (U8(PLAYER_SHOT_FLAGS + n) & 0x80 && (uint16_t)hitbox_collide(PLAYER_SHOTS + n, obj) != 0) {
                    I32(obj + OBJ_X) = I32(PLAYER_SHOTS + OBJ_X + n);
                    I32(obj + OBJ_Y) = I32(PLAYER_SHOTS + OBJ_Y + n);
                    object_set_frame(obj, U32(obj + OBJ_FRAME));
                    return;
                }
            }
        }
    } else if (!(I32(BIT_MASKS + I32(STAGE) * 4) & I32(TANKS_GOT)) && (uint16_t)spawn_in_view(obj) != 0) {
        I32(PALETTE_TYPE) = I32(obj + OBJ_TYPE);
        object_reset(obj, obj, 0x64, EFFECT_FRAMES + I32(ETANK_SET) * FRAME_SIZE, 0);
        U8(obj + OBJ_FLAGS) |= 0x88;
        U16(obj + OBJ_STEPS) = 0;
    }
}

/* a wall that falls column by column, 32 hits */
void enemy_65_breaking_wall(uint32_t obj)
{
    if (U8(obj + OBJ_FLAGS) & 0x80) {
        if (I16(obj + OBJ_HITS) <= 0) {
            if (U8(obj + OBJ_FLAGS) & 2) {
                map_copy_area(I32(obj + OBJ_SPAWN_X) + 32, I32(obj + OBJ_TOP), 1, ((I32(obj + OBJ_CHECK_BOTTOM) - I32(obj + OBJ_CHECK_TOP)) >> 4) + 1, I32(obj + OBJ_SPAWN_X), I32(obj + OBJ_TOP), 1);
                U8(obj + OBJ_FLAGS) &= ~2;
            }
            if (I32(obj + OBJ_CHECK_LEFT) > I32(obj + OBJ_CHECK_RIGHT))
                U16(obj + OBJ_FLAGS) = 0;
            else {
                if (I16(obj + OBJ_STEPS) >= 2) {
                    int32_t n = I32(obj + OBJ_CHECK_BOTTOM) - I32(obj + OBJ_CHECK_TOP);
                    map_copy_area(I32(obj + OBJ_CHECK_LEFT), I32(obj + OBJ_CHECK_TOP), 1, (n >> 4) + 1, I32(obj + OBJ_SPAWN_X), I32(obj + OBJ_SPAWN_Y) - 1 - n, 2);
                    I32(obj + OBJ_SPAWN_X) += 16;
                    I32(obj + OBJ_CHECK_LEFT) += 16;
                } else {
                    int32_t random = ASM0(0x072981 /* rand */) & 7;
                    I32(SPAWNER + OBJ_X) = I32(obj + OBJ_SPAWN_X) + random - 4;
                    int32_t random2 = ASM0(0x072981 /* rand */) & 0x1F;
                    I32(SPAWNER + OBJ_Y) = random2 + I32(obj + OBJ_Y) - 16;
                    object_spawn(SPAWNER, 0);
                }
                U16(obj + OBJ_STEPS)++;
                if (I16(obj + OBJ_STEPS) > 2)
                    U16(obj + OBJ_STEPS) = 0;
            }
        }
    } else if ((uint16_t)spawn_in_view(obj) != 0) {
        I32(PALETTE_TYPE) = I32(obj + OBJ_TYPE);
        int32_t spawn_x = I32(obj + OBJ_SPAWN_X);
        I32(obj + OBJ_X) = spawn_x;
        int32_t n2 = spawn_x & 0xF0;
        I32(obj + OBJ_LEFT) = (spawn_x & ~0xFF) | (uint8_t)n2;
        I32(obj + OBJ_RIGHT) = ((spawn_x & ~0xFF) | (uint8_t)n2) + 15;
        int32_t spawn_y = I32(obj + OBJ_SPAWN_Y);
        I32(obj + OBJ_BOTTOM) = spawn_y;
        int32_t n3 = spawn_y + I32(obj + OBJ_CHECK_TOP) - 1 - I32(obj + OBJ_CHECK_BOTTOM);
        I32(obj + OBJ_TOP) = n3;
        I32(obj + OBJ_Y) = (n3 + I32(obj + OBJ_BOTTOM)) >> 1;
        U16(obj + OBJ_WEAPON) = 3;
        U16(obj + OBJ_HITS) = 32;
        U16(obj + OBJ_STEPS) = 0;
        U8(obj + OBJ_FLAGS) |= 0x82;
    }
}

/* a glass wall, one hit */
void enemy_66_glass_wall(uint32_t obj)
{
    if (U8(obj + OBJ_FLAGS) & 0x80) {
        if (I16(obj + OBJ_HITS) > 0) {
            if (!(map_attr_at(I32(obj + OBJ_X), I32(obj + OBJ_Y), 1) & 0x80))
                U16(obj + OBJ_FLAGS) = 0;
        } else {
            int32_t n = I32(obj + OBJ_CHECK_BOTTOM) - I32(obj + OBJ_CHECK_TOP);
            int32_t n2 = I32(obj + OBJ_SPAWN_Y) - 1 - n;
            int32_t n3 = n >> 4;
            map_copy_area(I32(obj + OBJ_CHECK_LEFT), I32(obj + OBJ_CHECK_TOP), 1, n3 + 1, I32(obj + OBJ_SPAWN_X), n2, 1);
            map_copy_area(I32(obj + OBJ_CHECK_LEFT), I32(obj + OBJ_CHECK_TOP), 1, n3 + 1, I32(obj + OBJ_SPAWN_X), n2, 2);
            I32(SPAWNER + OBJ_X) = I32(obj + OBJ_SPAWN_X);
            I32(SPAWNER + OBJ_Y) = n2;
            U8(SPAWNER + OBJ_FACING) = 0;
            object_spawn(SPAWNER, 86);
            U16(obj + OBJ_FLAGS) = 0;
            e_sound_play(39);
        }
    } else if ((uint16_t)spawn_in_view(obj) != 0) {
        I32(PALETTE_TYPE) = I32(obj + OBJ_TYPE);
        int32_t spawn_x = I32(obj + OBJ_SPAWN_X);
        I32(obj + OBJ_X) = spawn_x;
        int32_t n4 = spawn_x & 0xF0;
        I32(obj + OBJ_LEFT) = (spawn_x & ~0xFF) | (uint8_t)n4;
        I32(obj + OBJ_RIGHT) = ((spawn_x & ~0xFF) | (uint8_t)n4) + 15;
        int32_t spawn_y = I32(obj + OBJ_SPAWN_Y);
        I32(obj + OBJ_BOTTOM) = spawn_y;
        I32(obj + OBJ_Y) = spawn_y - 1;
        I32(obj + OBJ_TOP) = spawn_y + I32(obj + OBJ_CHECK_TOP) - 1 - I32(obj + OBJ_CHECK_BOTTOM);
        U16(obj + OBJ_WEAPON) = 1;
        U16(obj + OBJ_HITS) = 1;
        U16(obj + OBJ_STEPS) = 0;
        U8(obj + OBJ_FLAGS) |= 0x82;
    }
}

/* a flying platform that falls once X is on it */
void enemy_68_sinking_platform(uint32_t obj)
{
    uint32_t part1 = obj + OBJ_SIZE;
    uint32_t part2 = obj + 2 * OBJ_SIZE;
    int32_t n = 0, n2 = 0;

    if ((uint16_t)object_despawn_off(obj, obj) != 0)
        U8(obj + OBJ_FLAGS) |= 0x40;
    else if (U8(obj + OBJ_FLAGS) & 0x80) {
        if (U8(obj + OBJ_STATE) & 1) {
            object_save_box(obj);
            object_set_frame(obj, EFFECT_FRAMES + I32(PLATFRM1_SET) * FRAME_SIZE);
            if (I16(obj + OBJ_STEPS) >= 6) {
                I32(part1 + OBJ_X) = I32(obj + OBJ_BOXES + 0x18);
                n = I32(obj + OBJ_BOXES + 0x1C);
            } else {
                I32(part1 + OBJ_X) = I32(obj + OBJ_BOXES + 0x10);
                n = I32(obj + OBJ_BOXES + 0x14);
            }
            I32(part1 + OBJ_Y) = n;
            object_set_frame(part1, EFFECT_FRAMES + (I32(PLATFRM1_SET) + 1) * FRAME_SIZE);
            U8(part1 + OBJ_FLAGS) |= 8;
            object_spawn_at(part2, obj, 0, 0, EFFECT_FRAMES + (I32(PLATFRM1_SET) + (I16(obj + OBJ_STEPS) % 6 >> 1) + 2) * FRAME_SIZE);
            U8(part2 + OBJ_FLAGS) |= 8;
            U16(obj + OBJ_STEPS)++;
            if (I16(obj + OBJ_STEPS) > 11)
                U16(obj + OBJ_STEPS) = 0;
            if (U8(obj + OBJ_FLAGS2) & 8)
                U8(obj + OBJ_STATE) &= ~1;
        } else {
            object_save_box(obj);
            U16(obj + OBJ_TIMER)++;
            if (I16(obj + OBJ_TIMER) > 16) {
                I32(obj + OBJ_SPEED_Y)++;
                if (I32(obj + OBJ_SPEED_Y) > 8)
                    I32(obj + OBJ_SPEED_Y) = 8;
                I32(obj + OBJ_Y) += I32(obj + OBJ_SPEED_Y);
            }
            object_set_frame(obj, EFFECT_FRAMES + I32(PLATFRM1_SET) * FRAME_SIZE);
            if (I16(obj + OBJ_STEPS) >= 6) {
                I32(part1 + OBJ_X) = I32(obj + OBJ_BOXES + 0x18);
                n2 = I32(obj + OBJ_BOXES + 0x1C);
            } else {
                I32(part1 + OBJ_X) = I32(obj + OBJ_BOXES + 0x10);
                n2 = I32(obj + OBJ_BOXES + 0x14);
            }
            I32(part1 + OBJ_Y) = n2;
            object_set_frame(part1, EFFECT_FRAMES + (I32(PLATFRM1_SET) + 1) * FRAME_SIZE);
            U8(part1 + OBJ_FLAGS) |= 8;
            object_spawn_at(part2, obj, 0, 0, EFFECT_FRAMES + (2 - (I16(obj + OBJ_STEPS) % 6 >> 1) + I32(PLATFRM1_SET) + 2) * FRAME_SIZE);
            U8(part2 + OBJ_FLAGS) |= 8;
            U16(obj + OBJ_STEPS)++;
            if (I16(obj + OBJ_STEPS) > 11)
                U16(obj + OBJ_STEPS) = 0;
            if (I32(CAMERA_Y) + 0xC8 < I32(obj + OBJ_TOP)) {
                U16(obj + OBJ_FLAGS) = 0;
                U16(obj + OBJ_STATE) = 0;
                U16(part1 + OBJ_FLAGS) = 0;
                U16(part2 + OBJ_FLAGS) = 0;
            }
        }
    } else if ((uint16_t)spawn_in_view(obj) != 0) {
        int32_t type = I32(obj + OBJ_TYPE);
        I32(PALETTE_TYPE) = type;
        palette_set_band(U16(TYPE_BANDS + type * 4), U16(TYPE_BANDS + 2 + type * 4));
        object_reset(obj, obj, 0x68, EFFECT_FRAMES + I32(PLATFRM1_SET) * FRAME_SIZE, 0);
        U8(obj + OBJ_FLAGS) |= 0x89;
        U8(obj + OBJ_STATE) |= 1;
        U16(obj + OBJ_WEAPON) = 5;
        I32(obj + OBJ_SPEED_Y) = 0;
        U16(obj + OBJ_STEPS) = 0;
        U16(obj + OBJ_TIMER) = 0;
    }
}

/* a standing cannon (stage 5) */
void enemy_69_cannon(uint32_t obj)
{
    int32_t n2 = 0, n3 = 0;

    if (U8(GAME_FLAGS) & 4) {
        U16(obj + OBJ_FLAGS) = 0;
        U16(obj + OBJ_STATE) = 0;
    }
    if (U8(obj + OBJ_FLAGS) & 0x80) {
        if (I16(obj + OBJ_HITS) <= 0) {
            object_set_frame(obj, EFFECT_FRAMES + (I32(CANNON_SET) + 9) * FRAME_SIZE);
            if (!(U8(obj + OBJ_FLAGS) & 0x10)) {
                object_spawn(obj, 0);
                U8(obj + OBJ_FLAGS) |= 0x10;
                U16(obj + OBJ_STEPS) = 0;
                I32(SPAWNER + OBJ_X) = I32(obj + OBJ_BOXES + 0x10);
                I32(SPAWNER + OBJ_Y) = I32(obj + OBJ_BOXES + 0x14);
                I32(SPAWNER + OBJ_AIM_X) = (ASM0(0x072981 /* rand */) & 0xF) - 8;
                I32(SPAWNER + OBJ_AIM_Y) = (ASM0(0x072981 /* rand */) & 3) - 6;
                I32(SPAWNER + OBJ_FRAME) = EFFECT_FRAMES + (I32(CANNON_SET) + 10) * FRAME_SIZE;
                object_spawn(SPAWNER, 40);
                I32(SPAWNER + OBJ_AIM_X) = (ASM0(0x072981 /* rand */) & 0xF) - 8;
                I32(SPAWNER + OBJ_AIM_Y) = (ASM0(0x072981 /* rand */) & 3) - 6;
                I32(SPAWNER + OBJ_FRAME) = EFFECT_FRAMES + (I32(CANNON_SET) + 11) * FRAME_SIZE;
                object_spawn(SPAWNER, 40);
                I32(SPAWNER + OBJ_AIM_X) = (ASM0(0x072981 /* rand */) & 0xF) - 8;
                I32(SPAWNER + OBJ_AIM_Y) = (ASM0(0x072981 /* rand */) & 3) - 6;
                I32(SPAWNER + OBJ_FRAME) = EFFECT_FRAMES + (I32(CANNON_SET) + 12) * FRAME_SIZE;
                object_spawn(SPAWNER, 40);
            }
            if (I16(obj + OBJ_STEPS) < 0x80) {
                U16(obj + OBJ_STEPS)++;
                if (!(U8(obj + OBJ_STEPS) & 3)) {
                    I32(SPAWNER + OBJ_X) = I32(obj + OBJ_BOXES + 0x10);
                    I32(SPAWNER + OBJ_Y) = I32(obj + OBJ_BOXES + 0x14);
                    I32(SPAWNER + OBJ_AIM_X) = (ASM0(0x072981 /* rand */) & 6) - 4;
                    I32(SPAWNER + OBJ_AIM_Y) = 3;
                    object_spawn(SPAWNER, 4);
                }
            }
            U8(obj + OBJ_FLAGS) &= ~2;
        } else {
            e_anim_run(CANNON_SCRIPT, obj);
            int32_t anim_cmd = U16(ANIM_CMD);
            int32_t n = EFFECT_FRAMES + I32(CANNON_SET) * FRAME_SIZE;
            switch ((uint16_t)anim_cmd) {
            case 0:
                goto L1;
            case 1:
                U8(obj + OBJ_FACING) ^= 0x80;
                n2 = (I32(I32(FRAME_SET_PTR)) + I16(ANIM_PART)) * FRAME_SIZE;
                break;
            case 2:
                object_set_frame(obj, n);
                U16(obj + OBJ_STEPS) = 32;
                goto L1;
            case 3:
                object_set_frame(obj, n);
                if ((I32(PLAYER + OBJ_X) >= I32(obj + OBJ_X) || U8(obj + OBJ_FACING) & 0x80) && (I32(PLAYER + OBJ_X) < I32(obj + OBJ_X) || !(U8(obj + OBJ_FACING) & 0x80))) {
                    U16(obj + OBJ_STEPS)++;
                    if (I16(obj + OBJ_STEPS) <= 40)
                        goto L1;
                    I32(obj + OBJ_ANIM_STEP)++;
                    goto L1;
                }
                anim_goto(CANNON_SCRIPT, obj, 0x8002);
                goto L1;
            case 4:
                I32(SPAWNER + OBJ_X) = I32(obj + OBJ_BOXES + 0x10);
                I32(SPAWNER + OBJ_Y) = I32(obj + OBJ_BOXES + 0x14);
                U8(SPAWNER + OBJ_FACING) = U8(obj + OBJ_FACING);
                I32(SPAWNER + OBJ_AIM_X) = 0;
                I32(SPAWNER + OBJ_AIM_Y) = 0;
                object_spawn(SPAWNER, 4);
                if (U8(obj + OBJ_FACING) & 0x80)
                    n3 = -4;
                else
                    n3 = 4;
                I32(SPAWNER + OBJ_AIM_X) = n3;
                object_spawn(SPAWNER, 83);
                U16(obj + OBJ_STEPS) = 0;
                goto L1;
            case 0x7FFF:
                n2 = (I16(ANIM_PART) + I32(I32(FRAME_SET_PTR))) * FRAME_SIZE;
                break;
            default:
                goto L1;
            }
            object_set_frame(obj, EFFECT_FRAMES + n2);
L1:;
            object_hurt_player(obj);
        }
    } else if ((uint16_t)spawn_in_view(obj) != 0) {
        int32_t type = I32(obj + OBJ_TYPE);
        I32(PALETTE_TYPE) = type;
        palette_set_band(U16(TYPE_BANDS + type * 4), U16(TYPE_BANDS + 2 + type * 4));
        object_reset(obj, obj, I32(obj + OBJ_TYPE), EFFECT_FRAMES + I32(CANNON_SET) * FRAME_SIZE, 7);
        U8(obj + OBJ_FLAGS) |= 0x8A;
        U16(obj + OBJ_WEAPON) = 3;
        U16(obj + OBJ_DAMAGE) = 3;
    }
}

/* Storm Eagle's airship: carries X up to it, then breaks off the stage's map */
void enemy_6A_airship(uint32_t obj)
{
    uint32_t part1 = obj + OBJ_SIZE;
    int32_t n = 0, random7 = 0, random9 = 0;

    if (U8(obj + OBJ_FLAGS) & 0x80) {
        e_anim_run(AIRSHIP_SCRIPT, obj);
        int32_t anim_cmd = U16(ANIM_CMD) - 1;
        if ((uint16_t)anim_cmd <= 4) {
            switch ((uint16_t)anim_cmd) {
            case 0:
                if (U8(obj + OBJ_FLAGS2) & 8) {
                    U8(GAME_FLAGS) |= 6;
                    I32(RESTART_X) = 0x1688;
                    I32(RESTART_Y) = 0;
                    U16(CAMERA_FREE) = 0;
                    U16(CAMERA_FREE_Y) = 0;
                    I32(I32(STAGE_SCROLL) + 0x18) = 0x1600;
                    U16(CAMERA_SLIDING) = 1;
                    I32(CAMERA_TARGET_X) = I32(obj + OBJ_CHECK_LEFT);
                    U16(CAMERA_SLIDING_Y) = 1;
                    I32(CAMERA_TARGET_Y) = I32(obj + OBJ_CHECK_TOP);
                    I32(PLAYER) = 13;
                    U8(PLAYER + OBJ_FLAGS2) |= 0x80;
                    I32(PLAYER + OBJ_SPEED_X) = 0;
                    I32(PLAYER + OBJ_SPEED_Y) = 0;
                    I32(PLAYER + OBJ_ANIM_STEP) = 0;
                    U16(obj + OBJ_TIMER) = 0;
                    I32(obj + OBJ_ANIM_STEP)++;
                }
                object_save_box(obj);
                n = EFFECT_FRAMES + (I32(CARDOOR_SET) + 1) * FRAME_SIZE;
                break;
            case 1:
                if (I32(obj + OBJ_CHECK_BOTTOM) + 1 >= I32(obj + OBJ_BOTTOM)) {
                    if (!U16(CAMERA_SLIDING) && !U16(CAMERA_SLIDING_Y)) {
                        I32(SPRITES_LOADED) = ASM0(I32(STAGE_LOAD_BOSS + I32(STAGE) * 4));
                        U16(CAMERA_SLIDING_Y) = 1;
                        I32(CAMERA_TARGET_Y) = I32(obj + OBJ_CHECK_TOP) - 0x78;
                        I32(PLAYER + OBJ_Y) = I32(obj + OBJ_CHECK_TOP) + 48 - I32(I32(PLAYER + OBJ_FRAME) + 0xC);
                        I32(PLAYER + OBJ_X) = I32(obj + OBJ_CHECK_LEFT) + 96;
                        U16(obj + OBJ_FLAGS) &= ~0x8009;
                        I32(obj + OBJ_LEFT) = I32(obj + OBJ_CHECK_LEFT) + 0x98;
                        I32(obj + OBJ_RIGHT) = I32(obj + OBJ_CHECK_LEFT) + 0xA8;
                        I32(obj + OBJ_BOXES) = I32(obj + OBJ_CHECK_LEFT) + 0x498;
                        I32(obj + OBJ_BOXES + 0x4) = I32(obj + OBJ_CHECK_LEFT) + 0x4A8;
                        I32(obj + OBJ_ANIM_STEP)++;
                    }
                } else {
                    I32(obj + OBJ_Y) -= 2;
                    I32(PLAYER + OBJ_Y) -= 2;
                    object_save_box(obj);
                    object_set_frame(obj, EFFECT_FRAMES + (I32(CARDOOR_SET) + 1) * FRAME_SIZE);
                }
                obj = PLAYER;
                n = X_FRAMES;
                break;
            case 2:
                if (U16(CAMERA_SLIDING_Y))
                    return;
                I32(obj + OBJ_ANIM_STEP)++;
                return;
            case 3: {
                U16(obj + OBJ_STEPS)++;
                if (U8(obj + OBJ_STEPS) & 3) {
                    int32_t steps = U16(obj + OBJ_STEPS) & 3;
                    switch ((uint8_t)steps) {
                    case 1: {
                        int32_t random = ASM0(0x072981 /* rand */) & 7;
                        I32(SPAWNER + OBJ_X) = random + I32(obj + OBJ_LEFT) - 4;
                        I32(SPAWNER + OBJ_Y) = 0x80;
                        object_spawn(SPAWNER, 84);
                        int32_t random2 = ASM0(0x072981 /* rand */) & 7;
                        I32(SPAWNER + OBJ_X) = random2 + I32(obj + OBJ_RIGHT) - 4;
                        I32(SPAWNER + OBJ_Y) = 0x80;
                        object_spawn(SPAWNER, 84);
                        int32_t random3 = ASM0(0x072981 /* rand */) & 7;
                        I32(SPAWNER + OBJ_X) = random3 + I32(obj + OBJ_LEFT) - 4;
                        I32(SPAWNER + OBJ_Y) = 0xA0;
                        object_spawn(SPAWNER, 84);
                        int32_t random4 = ASM0(0x072981 /* rand */) & 7;
                        I32(SPAWNER + OBJ_X) = random4 + I32(obj + OBJ_RIGHT) - 4;
                        I32(SPAWNER + OBJ_Y) = 0xA0;
                        object_spawn(SPAWNER, 84);
                        int32_t random5 = ASM0(0x072981 /* rand */) & 7;
                        I32(SPAWNER + OBJ_X) = random5 + I32(obj + OBJ_LEFT) - 4;
                        I32(SPAWNER + OBJ_Y) = 0xC0;
                        object_spawn(SPAWNER, 84);
                        int32_t random6 = ASM0(0x072981 /* rand */) & 7;
                        I32(SPAWNER + OBJ_X) = random6 + I32(obj + OBJ_RIGHT) - 4;
                        I32(SPAWNER + OBJ_Y) = 0xC0;
                        object_spawn(SPAWNER, 84);
                        random7 = ASM0(0x072981 /* rand */) & 0xF;
                        random7 += I32(obj + OBJ_LEFT);
                        break;
                    }
                    case 2:
                        random7 = ASM0(0x072981 /* rand */) & 0xF;
                        random7 += I32(obj + OBJ_RIGHT);
                        break;
                    case 3: {
                        int32_t random8 = ASM0(0x072981 /* rand */) & 0xF;
                        I32(SPAWNER + OBJ_X) = random8 + I32(obj + OBJ_LEFT) - 8;
                        random9 = ASM0(0x072981 /* rand */) & 0x1F;
                        random9 += 0xA0;
                        goto L1;
                    }
                    default:
                        return;
                    }
                    I32(SPAWNER + OBJ_X) = random7 - 8;
                    random9 = ASM0(0x072981 /* rand */) & 0x1F;
                    random9 += 0x80;
L1:;
                    I32(SPAWNER + OBJ_Y) = random9;
                    object_spawn(SPAWNER, 0);
                    return;
                }
                map_copy_area(I32(obj + OBJ_BOXES), 0, 1, 20, I32(obj + OBJ_LEFT), 0, 1);
                map_copy_area(I32(obj + OBJ_BOXES + 0x4), 0, 1, 20, I32(obj + OBJ_RIGHT), 0, 1);
                int32_t random10 = ASM0(0x072981 /* rand */) & 7;
                I32(SPAWNER + OBJ_X) = random10 + I32(obj + OBJ_LEFT) - 4;
                I32(SPAWNER + OBJ_Y) = (ASM0(0x072981 /* rand */) & 0x1F) + 0x80;
                I32(SPAWNER + OBJ_AIM_X) = (ASM0(0x072981 /* rand */) & 0xF) - 8;
                I32(SPAWNER + OBJ_AIM_Y) = (ASM0(0x072981 /* rand */) & 3) - 6;
                int32_t random11 = ASM0(0x072981 /* rand */);
                I32(SPAWNER + OBJ_FRAME) = EFFECT_FRAMES + (random11 % 7 + I32(SHIPIECE_SET)) * FRAME_SIZE;
                object_spawn(SPAWNER, 40);
                int32_t random12 = ASM0(0x072981 /* rand */) & 7;
                I32(SPAWNER + OBJ_X) = random12 + I32(obj + OBJ_LEFT) - 4;
                I32(SPAWNER + OBJ_Y) = (ASM0(0x072981 /* rand */) & 0x1F) + 0xA0;
                I32(SPAWNER + OBJ_AIM_X) = (ASM0(0x072981 /* rand */) & 0xF) - 8;
                I32(SPAWNER + OBJ_AIM_Y) = (ASM0(0x072981 /* rand */) & 3) - 6;
                int32_t random13 = ASM0(0x072981 /* rand */);
                I32(SPAWNER + OBJ_FRAME) = EFFECT_FRAMES + (random13 % 7 + I32(SHIPIECE_SET)) * FRAME_SIZE;
                object_spawn(SPAWNER, 40);
                int32_t random14 = ASM0(0x072981 /* rand */) & 7;
                I32(SPAWNER + OBJ_X) = random14 + I32(obj + OBJ_RIGHT) - 4;
                I32(SPAWNER + OBJ_Y) = (ASM0(0x072981 /* rand */) & 0x1F) + 0x80;
                I32(SPAWNER + OBJ_AIM_X) = (ASM0(0x072981 /* rand */) & 0xF) - 8;
                I32(SPAWNER + OBJ_AIM_Y) = (ASM0(0x072981 /* rand */) & 3) - 6;
                int32_t random15 = ASM0(0x072981 /* rand */);
                I32(SPAWNER + OBJ_FRAME) = EFFECT_FRAMES + (random15 % 7 + I32(SHIPIECE_SET)) * FRAME_SIZE;
                object_spawn(SPAWNER, 40);
                int32_t random16 = ASM0(0x072981 /* rand */) & 7;
                I32(SPAWNER + OBJ_X) = random16 + I32(obj + OBJ_RIGHT) - 4;
                I32(SPAWNER + OBJ_Y) = (ASM0(0x072981 /* rand */) & 0x1F) + 0xA0;
                I32(SPAWNER + OBJ_AIM_X) = (ASM0(0x072981 /* rand */) & 0xF) - 8;
                I32(SPAWNER + OBJ_AIM_Y) = (ASM0(0x072981 /* rand */) & 3) - 6;
                int32_t random17 = ASM0(0x072981 /* rand */);
                I32(SPAWNER + OBJ_FRAME) = EFFECT_FRAMES + (I32(SHIPIECE_SET) + random17 % 7) * FRAME_SIZE;
                object_spawn(SPAWNER, 40);
                I32(obj + OBJ_LEFT) -= 16;
                I32(obj + OBJ_BOXES) -= 16;
                I32(obj + OBJ_RIGHT) += 16;
                I32(obj + OBJ_BOXES + 0x4) += 16;
                int32_t random18 = ASM0(0x072981 /* rand */) & 0xF;
                I32(SPAWNER + OBJ_X) = random18 + I32(obj + OBJ_RIGHT) - 8;
                I32(SPAWNER + OBJ_Y) = (ASM0(0x072981 /* rand */) & 0x1F) + 0xA0;
                object_spawn(SPAWNER, 0);
                if (I32(obj + OBJ_LEFT) < I32(PLAYER + OBJ_X))
                    U8(PLAYER + OBJ_FLAGS2) &= ~0x80;
                if (I16(obj + OBJ_STEPS) >> 2 <= 9)
                    return;
                map_copy_area(0x1A00, 0, 48, 20, 0x1600, 0, 1);
                U16(obj + OBJ_STEPS) = 0;
                I32(obj + OBJ_ANIM_STEP)++;
                return;
            }
            case 4:
                U16(obj + OBJ_STEPS)++;
                if (I16(obj + OBJ_STEPS) <= 32)
                    return;
                U16(obj + OBJ_FLAGS) = 0;
                U8(part1 + OBJ_STATE + 1) |= 0x80;
                return;
            }
            object_set_frame(obj, n);
        }
    } else if (!(U8(GAME_FLAGS) & 4) && (uint16_t)spawn_in_view(obj) != 0) {
        int32_t type = I32(obj + OBJ_TYPE);
        I32(PALETTE_TYPE) = type;
        palette_set_band(U16(TYPE_BANDS + type * 4), U16(TYPE_BANDS + 2 + type * 4));
        palette_set_band(U16(TYPE_BANDS + I32(PALETTE_TYPE) * 4) + 1, 11);
        object_reset(obj, obj, 0x6A, EFFECT_FRAMES + (I32(CARDOOR_SET) + 1) * FRAME_SIZE, 0);
        U16(obj + OBJ_FLAGS) |= 0x8089;
        U16(obj + OBJ_STATE) = 0;
        I32(obj + OBJ_SPEED_X) = 0;
        I32(obj + OBJ_SPEED_Y) = 0;
        U16(obj + OBJ_WEAPON) = 5;
        I32(obj + OBJ_ANIM_STEP) = 0;
    }
}

/* boss of stage 5 */
void enemy_6B_storm_eagle(uint32_t obj)
{
    uint32_t part1 = obj + OBJ_SIZE;
    uint32_t part2 = obj + 2 * OBJ_SIZE;
    uint32_t part3 = obj + 3 * OBJ_SIZE;
    int32_t n = 0, eaglboss_set = 0, check_left = 0, eaglboss_set2 = 0, n2 = 0, eaglboss_set3 = 0;
    int32_t eaglboss_set4 = 0, n3 = 0, n4 = 0;

    I32(PROBE_DY) = -32;
    I32(PROBE_H) = 32;
    if (U8(obj + OBJ_FLAGS) & 0x80) {
        if (I16(obj + OBJ_HITS) > 0) {
            I32(PUSH_X) = 0;
            I32(PUSH_Y) = 0;
            if (U8(obj + OBJ_STATE + 1) & 0x80) {
                e_anim_run(STORM_EAGLE_SCRIPT, obj);
                int32_t anim_cmd = U16(ANIM_CMD) - 1;
                if ((uint16_t)anim_cmd <= 11) {
                    switch ((uint16_t)anim_cmd) {
                    case 0:
                        U8(obj + OBJ_STATE + 1) &= ~0x80;
                        U8(obj + OBJ_STATE) |= 1;
                        break;
                    case 1:
                        U8(obj + OBJ_STATE + 1) &= ~0x80;
                        U8(obj + OBJ_STATE) |= 2;
                        break;
                    case 2:
                        I32(PLAYER) = 3;
                        U16(obj + OBJ_TIMER) = 0;
                        I32(obj + OBJ_AIM_Y) = 0;
                        U16(CAMERA_FREE) = 1;
                        e_music_play(2, 0);
                        goto L1;
                    case 3:
                        if (I16(obj + OBJ_TIMER) > 11) {
                            int32_t random = ASM0(0x072981 /* rand */) & 0xFF;
                            if (!(U8(obj + OBJ_STATE + 1) & 0x40)) {
                                if (I32(obj + OBJ_AIM_Y) == 1) {
                                    U16(obj + OBJ_TIMER) = 0;
                                    I32(obj + OBJ_AIM_Y)++;
                                    goto L2;
                                }
                                if (I32(obj + OBJ_AIM_Y) <= 2) {
                                    if (random < 56)
                                        goto L3;
                                    if (random < 0x70)
                                        goto L4;
                                    if (I32(obj + OBJ_AIM_Y) <= 0 || random >= 0xF0) {
                                        U16(obj + OBJ_TIMER) = 8;
                                        goto L2;
                                    }
                                }
                                n = 0x8005;
                                goto L5;
                            }
                            if (random < 40)
                                goto L3;
                            if (random >= 80) {
                                if (random < 0x90 && !(U8(obj + OBJ_STATE + 1) & 0x20)) {
                                    n = 0x8003;
                                    goto L5;
                                }
                                if (random >= 0xF0) {
                                    U16(obj + OBJ_TIMER) = 0;
                                    goto L2;
                                }
                                n = 0x8004;
                                goto L6;
                            }
L4:;
                            n = 0x8002;
                            goto L5;
L3:;
                            n = 0x8001;
L5:;
L6:;
                            anim_call(STORM_EAGLE_SCRIPT, obj, n);
                        }
L2:;
                        if (I16(obj + OBJ_TIMER) >= 12)
                            goto L1;
                        object_face_player(obj);
                        if (U8(obj + OBJ_STATE + 1) & 0x40) {
                            U16(obj + OBJ_STEPS)++;
                            if (I16(obj + OBJ_STEPS) > 11) {
                                U16(obj + OBJ_STEPS) = 0;
                                e_sound_play(97);
                            }
                            eaglboss_set = ((I16(obj + OBJ_STEPS) >> 2) + I32(EAGLBOSS_SET)) * FRAME_SIZE + 0x1B8;
                        } else
                            eaglboss_set = I32(EAGLBOSS_SET) * FRAME_SIZE;
                        object_set_frame(obj, EFFECT_FRAMES + eaglboss_set);
                        U16(obj + OBJ_TIMER)++;
                        goto L1;
                    case 4:
                        U16(obj + OBJ_STATE) &= ~0xA004;
                        U8(obj + OBJ_STATE) |= 4;
                        U16(obj + OBJ_STEPS) = 0;
                        I32(obj + OBJ_AIM_Y) = 0;
                        goto L1;
                    case 5:
                        U16(obj + OBJ_STATE) &= ~0x8008;
                        U8(obj + OBJ_STATE) |= 8;
                        goto L1;
                    case 6:
                        U16(obj + OBJ_STATE) &= ~0x8010;
                        U8(obj + OBJ_STATE) |= 0x10;
                        U16(obj + OBJ_STEPS) = 0;
                        U16(obj + OBJ_TIMER) = (uint8_t)(ASM0(0x072981 /* rand */) & 0x1F) + 64;
                        I32(obj + OBJ_AIM_Y)++;
                        if (I32(obj + OBJ_AIM_Y) <= 1)
                            goto L1;
                        U16(obj + OBJ_TIMER) = I16(obj + OBJ_TIMER) >> 1;
                        goto L1;
                    case 7:
                        U16(obj + OBJ_STATE) &= ~0x8020;
                        U8(obj + OBJ_STATE) |= 0x20;
                        U16(obj + OBJ_STEPS) = 0;
                        I32(obj + OBJ_AIM_Y)++;
                        goto L1;
                    case 8:
                        U16(obj + OBJ_STATE) &= ~0xA040;
                        U16(obj + OBJ_STATE) |= 0x2040;
                        break;
                    case 9:
                        U16(obj + OBJ_STATE) &= ~0xA080;
                        U8(obj + OBJ_STATE) |= 0x80;
                        U16(obj + OBJ_TIMER) = (uint8_t)(ASM0(0x072981 /* rand */) & 3) + 3;
                        goto L1;
                    case 10:
                        U8(obj + OBJ_STATE + 1) &= ~0x81;
                        U8(obj + OBJ_STATE + 1) |= 1;
                        if (ASM0(0x072981 /* rand */) & 1) {
                            I32(obj + OBJ_X) = I32(CAMERA_X) - view_left - 96;
                            U8(obj + OBJ_FACING) = 0;
                            I32(obj + OBJ_AIM_X) = 10;
                        } else {
                            I32(obj + OBJ_X) = I32(CAMERA_X) + view_right + 0x19F;
                            U8(obj + OBJ_FACING) = 0x80;
                            I32(obj + OBJ_AIM_X) = -10;
                        }
                        I32(obj + OBJ_Y) = I32(obj + OBJ_SPAWN_Y);
                        U16(obj + OBJ_STEPS) = 0;
                        e_sound_play(28);
                        goto L1;
                    case 11:
                        U8(obj + OBJ_STATE + 1) &= ~0x82;
                        U8(obj + OBJ_STATE + 1) |= 2;
                        if (ASM0(0x072981 /* rand */) & 1)
                            check_left = I32(obj + OBJ_CHECK_LEFT);
                        else
                            check_left = I32(obj + OBJ_CHECK_RIGHT);
                        I32(obj + OBJ_X) = check_left;
                        I32(obj + OBJ_Y) = I32(obj + OBJ_SPAWN_Y);
                        U16(obj + OBJ_STEPS) = 0;
                        goto L1;
                    }
                    U16(obj + OBJ_STEPS) = 0;
                }
            }
L1:;
            I32(PUSH_X) = 0;
            I32(PUSH_Y) = 0;
            if (U8(obj + OBJ_STATE) & 1) {
                I32(obj + OBJ_SPEED_X) = 0;
                I32(obj + OBJ_SPEED_Y) = 0;
                I32(PUSH_Y) = 2;
                U16(LAND_HIT) = ASM(0x035F87 /* layer_render */, obj, 1, 3);
                I32(obj + OBJ_X) += I32(PUSH_X);
                I32(obj + OBJ_Y) += I32(PUSH_Y);
                U16(obj + OBJ_STEPS)++;
                if (I16(obj + OBJ_STEPS) > 11) {
                    U16(obj + OBJ_STEPS) = 0;
                    e_sound_play(97);
                }
                object_set_frame(obj, EFFECT_FRAMES + ((I16(obj + OBJ_STEPS) >> 2) + I32(EAGLBOSS_SET) + 5) * FRAME_SIZE);
                if (!(U8(LAND_HIT) & 4))
                    goto L7;
                object_set_frame(obj, EFFECT_FRAMES + I32(EAGLBOSS_SET) * FRAME_SIZE);
                U16(obj + OBJ_STATE) &= ~0xC001;
            } else {
                if (U8(obj + OBJ_STATE) & 2) {
                    if (I16(obj + OBJ_STEPS) >= 4) {
                        if (I16(obj + OBJ_STEPS) >= 8) {
                            if (I16(obj + OBJ_STEPS) < 10) {
                                U32(obj + OBJ_FRAME) = EFFECT_FRAMES + (I32(EAGLBOSS_SET) + 14) * FRAME_SIZE;
                                goto L8;
                            }
                            if (I16(obj + OBJ_STEPS) >= 12)
                                goto L8;
                            eaglboss_set2 = I32(EAGLBOSS_SET) * FRAME_SIZE + 0x528;
                        } else
                            eaglboss_set2 = I32(EAGLBOSS_SET) * FRAME_SIZE + 0xB0;
                    } else
                        eaglboss_set2 = I32(EAGLBOSS_SET) * FRAME_SIZE;
                    U32(obj + OBJ_FRAME) = EFFECT_FRAMES + eaglboss_set2;
L8:;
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
                    } else
                        U16(obj + OBJ_HITS) = 1;
                    e_sound_play(30);
                    goto L7;
                }
                if (!(U8(obj + OBJ_STATE) & 8)) {
                    if (U8(obj + OBJ_STATE) & 0x10) {
                        object_face_player(obj);
                        U16(obj + OBJ_STEPS) += 2;
                        if (I16(obj + OBJ_STEPS) > 11) {
                            U16(obj + OBJ_STEPS) = 0;
                            e_sound_play(98);
                        }
                        object_set_frame(obj, EFFECT_FRAMES + ((I16(obj + OBJ_STEPS) >> 2) + I32(EAGLBOSS_SET) + 2) * FRAME_SIZE);
                        U16(obj + OBJ_TIMER)--;
                        if (I16(obj + OBJ_TIMER) > 0) {
                            if (U8(obj + OBJ_TIMER) & 1) {
                                I32(SPAWNER + OBJ_X) = (ASM0(0x072981 /* rand */) & 0x3F) * 6;
                                int32_t bottom = I32(obj + OBJ_BOTTOM);
                                I32(SPAWNER + OBJ_Y) = bottom + (ASM0(0x072981 /* rand */) & 7) - 12;
                                I32(SPAWNER + OBJ_AIM_X) = (ASM0(0x072981 /* rand */) & 3) + 2;
                                I32(SPAWNER + OBJ_AIM_Y) = 0;
                                if (U8(obj + OBJ_FACING) & 0x80) {
                                    I32(SPAWNER + OBJ_X) = I32(obj + OBJ_X) - I32(SPAWNER + OBJ_X) - 32;
                                    I32(SPAWNER + OBJ_AIM_X) = -I32(SPAWNER + OBJ_AIM_X);
                                } else
                                    I32(SPAWNER + OBJ_X) = I32(obj + OBJ_X) + I32(SPAWNER + OBJ_X) + 32;
                                object_spawn(SPAWNER, 4);
                            }
                            if (U8(obj + OBJ_FACING) & 0x80)
                                n2 = -3;
                            else
                                n2 = 3;
                            I32(PLAYER + OBJ_SPEED_X) += n2;
                            U8(PLAYER_HIT_SIDE) |= 0x20;
                            goto L7;
                        }
                        object_set_frame(obj, EFFECT_FRAMES + I32(EAGLBOSS_SET) * FRAME_SIZE);
                        U16(obj + OBJ_STATE) &= ~0xC010;
                    } else {
                        if (!(U8(obj + OBJ_STATE) & 0x20)) {
                            if (U8(obj + OBJ_STATE) & 4) {
                                I32(obj + OBJ_SPEED_X) = 0;
                                I32(obj + OBJ_SPEED_Y) = 0;
                                I32(obj + OBJ_Y) -= 2;
                                object_face_player(obj);
                                U16(obj + OBJ_STEPS)++;
                                if (I16(obj + OBJ_STEPS) > 11) {
                                    U16(obj + OBJ_STEPS) = 0;
                                    e_sound_play(97);
                                }
                                object_set_frame(obj, EFFECT_FRAMES + ((I16(obj + OBJ_STEPS) >> 2) + I32(EAGLBOSS_SET) + 5) * FRAME_SIZE);
                                if (I32(obj + OBJ_Y) > I32(obj + OBJ_CHECK_TOP))
                                    goto L7;
                                I32(obj + OBJ_Y) = I32(obj + OBJ_CHECK_TOP);
                                object_set_frame(obj, EFFECT_FRAMES + (I32(EAGLBOSS_SET) + (I16(obj + OBJ_STEPS) >> 2) + 5) * FRAME_SIZE);
                                U16(obj + OBJ_STATE) &= ~0xC004;
                                U8(obj + OBJ_STATE + 1) |= 0xC0;
                                goto L9;
                            }
                            if (!(U8(obj + OBJ_STATE) & 0x40)) {
                                if (!(U8(obj + OBJ_STATE) & 0x80)) {
                                    if (!(U8(obj + OBJ_STATE + 1) & 1)) {
                                        if (!(U8(obj + OBJ_STATE + 1) & 2))
                                            goto L7;
                                        I32(obj + OBJ_SPEED_X) = 0;
                                        I32(obj + OBJ_SPEED_Y) = 0;
                                        I32(obj + OBJ_Y) += 2;
                                        object_face_player(obj);
                                        U16(obj + OBJ_STEPS)++;
                                        if (I16(obj + OBJ_STEPS) > 11) {
                                            U16(obj + OBJ_STEPS) = 0;
                                            e_sound_play(97);
                                        }
                                        object_set_frame(obj, EFFECT_FRAMES + ((I16(obj + OBJ_STEPS) >> 2) + I32(EAGLBOSS_SET) + 5) * FRAME_SIZE);
                                        if (I32(obj + OBJ_Y) < I32(obj + OBJ_CHECK_TOP))
                                            goto L7;
                                        I32(obj + OBJ_Y) = I32(obj + OBJ_CHECK_TOP);
                                        object_set_frame(obj, EFFECT_FRAMES + ((I16(obj + OBJ_STEPS) >> 2) + I32(EAGLBOSS_SET) + 5) * FRAME_SIZE);
                                        U8(obj + OBJ_STATE + 1) &= ~0x82;
                                        U8(obj + OBJ_STATE + 1) |= 0x80;
                                        goto L9;
                                    }
                                    I32(obj + OBJ_SPEED_X) = 0;
                                    I32(obj + OBJ_SPEED_Y) = 0;
                                    I32(obj + OBJ_X) += I32(obj + OBJ_AIM_X);
                                    I32(obj + OBJ_Y) += 7;
                                    U16(obj + OBJ_STEPS)++;
                                    if (U8(obj + OBJ_STEPS) & 2)
                                        eaglboss_set3 = I32(EAGLBOSS_SET) + 12;
                                    else
                                        eaglboss_set3 = I32(EAGLBOSS_SET) + 13;
                                    object_set_frame(obj, EFFECT_FRAMES + eaglboss_set3 * FRAME_SIZE);
                                    if (I32(CAMERA_Y) + 0x148 > I32(obj + OBJ_Y))
                                        goto L7;
                                    U8(obj + OBJ_STATE + 1) &= ~0x81;
                                    U8(obj + OBJ_STATE + 1) |= 0x80;
                                    U16(obj + OBJ_TIMER)--;
                                    if (I16(obj + OBJ_TIMER) > 0)
                                        goto L7;
                                    I32(obj + OBJ_ANIM_STEP)++;
                                    goto L9;
                                }
                                I32(obj + OBJ_SPEED_X) = 0;
                                I32(obj + OBJ_SPEED_Y) = 0;
                                I32(obj + OBJ_Y) -= 2;
                                object_face_player(obj);
                                U16(obj + OBJ_STEPS)++;
                                if (I16(obj + OBJ_STEPS) > 11) {
                                    U16(obj + OBJ_STEPS) = 0;
                                    e_sound_play(97);
                                }
                                object_set_frame(obj, EFFECT_FRAMES + ((I16(obj + OBJ_STEPS) >> 2) + I32(EAGLBOSS_SET) + 5) * FRAME_SIZE);
                                if (I32(obj + OBJ_Y) > I32(obj + OBJ_SPAWN_Y))
                                    goto L7;
                                U16(obj + OBJ_STATE) &= ~0x8080;
                                goto L10;
                            }
                            U16(obj + OBJ_STEPS)++;
                            if (I16(obj + OBJ_STEPS) >= 4) {
                                if (I16(obj + OBJ_STEPS) >= 10) {
                                    if (I16(obj + OBJ_STEPS) >= 14) {
                                        if (I16(obj + OBJ_STEPS) >= 20) {
                                            U16(obj + OBJ_STATE) &= ~0x8040;
                                            goto L11;
                                        }
                                        object_set_frame(obj, EFFECT_FRAMES + (I32(EAGLBOSS_SET) + 11) * FRAME_SIZE);
                                        if (U16(obj + OBJ_STEPS) != 14)
                                            goto L7;
                                        I32(SPAWNER + OBJ_X) = I32(obj + OBJ_BOXES + 0x10);
                                        I32(SPAWNER + OBJ_Y) = I32(obj + OBJ_BOXES + 0x14);
                                        U8(SPAWNER + OBJ_FACING) = U8(obj + OBJ_FACING);
                                        object_spawn(SPAWNER, 87);
                                        goto L12;
                                    }
                                    eaglboss_set4 = I32(EAGLBOSS_SET) + 10;
                                } else
                                    eaglboss_set4 = I32(EAGLBOSS_SET) + 9;
                            } else
                                eaglboss_set4 = I32(EAGLBOSS_SET) + 8;
                            object_set_frame(obj, EFFECT_FRAMES + eaglboss_set4 * FRAME_SIZE);
L12:;
                            goto L7;
                        }
                        U16(obj + OBJ_STEPS)++;
                        if (I16(obj + OBJ_STEPS) >= 4) {
                            object_set_frame(obj, EFFECT_FRAMES + (I32(EAGLBOSS_SET) + 1) * FRAME_SIZE);
                            if (U16(obj + OBJ_STEPS) == 4) {
                                I32(part1 + OBJ_TYPE) = 0x6C;
                                U16(part1 + OBJ_FLAGS) = 64;
                                I32(part1 + OBJ_X) = I32(obj + OBJ_BOXES + 0x10);
                                I32(part1 + OBJ_Y) = I32(obj + OBJ_BOXES + 0x14);
                                U8(part1 + OBJ_FACING) = U8(obj + OBJ_FACING);
                            }
                            U16(obj + OBJ_STEPS) = 5;
                        } else {
                            object_face_player(obj);
                            object_set_frame(obj, EFFECT_FRAMES + I32(EAGLBOSS_SET) * FRAME_SIZE);
                        }
                        if (I16(obj + OBJ_STEPS) <= 4 || U8(part1 + OBJ_FLAGS) & 0x40)
                            goto L7;
                        object_set_frame(obj, EFFECT_FRAMES + I32(EAGLBOSS_SET) * FRAME_SIZE);
                        U16(obj + OBJ_STATE) &= ~0xC020;
                    }
L11:;
                    U8(obj + OBJ_STATE + 1) |= 0x80;
L9:;
                    U16(obj + OBJ_TIMER) = 0;
                    goto L7;
                }
                I32(obj + OBJ_SPEED_X) = 0;
                I32(obj + OBJ_SPEED_Y) = 0;
                I32(PUSH_Y) = 2;
                U16(LAND_HIT) = ASM(0x035F87 /* layer_render */, obj, 1, 3);
                I32(obj + OBJ_X) += I32(PUSH_X);
                I32(obj + OBJ_Y) += I32(PUSH_Y);
                object_face_player(obj);
                U16(obj + OBJ_STEPS)++;
                if (I16(obj + OBJ_STEPS) > 11) {
                    U16(obj + OBJ_STEPS) = 0;
                    e_sound_play(97);
                }
                object_set_frame(obj, EFFECT_FRAMES + ((I16(obj + OBJ_STEPS) >> 2) + I32(EAGLBOSS_SET) + 5) * FRAME_SIZE);
                if (!(U8(LAND_HIT) & 4))
                    goto L7;
                object_set_frame(obj, EFFECT_FRAMES + I32(EAGLBOSS_SET) * FRAME_SIZE);
                U16(obj + OBJ_STATE) &= ~0xC008;
            }
L10:;
            U8(obj + OBJ_STATE + 1) |= 0x80;
L7:;
            if (I16(obj + OBJ_HITS) <= 32)
                meter_draw(0x12C, 56, I16(obj + OBJ_HITS), 32, BOSS_BAR_FRAME);
            e_object_flash(obj);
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
            int32_t random2 = ASM0(0x072981 /* rand */) & 0x7F;
            I32(SPAWNER + OBJ_X) = I32(obj + OBJ_X) + random2 - 64;
            int32_t random3 = ASM0(0x072981 /* rand */) & 0x3F;
            I32(SPAWNER + OBJ_Y) = I32(obj + OBJ_Y) + random3 - 32;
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
                n3 = I32(obj + 0xF) - 64;
            } else
                n3 = 31 - I32(obj + 0xF);
            I32(LIGHT_NEXT) = (n3 >> 1) + 16;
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
        if (I32(STAGE) <= 8) {
            U8(STAGES_DONE) |= 0x20;
            I32(PLAYER) = 14;
            I32(PLAYER + OBJ_ANIM_STEP) = 0;
            return;
        }
        I32(I32(STAGE_SCROLL) + 0x1C) = I32(ROOM_RIGHT);
        U16(CAMERA_FREE) = 1;
        U16(CAMERA_FREE_Y) = 1;
        U8(STAGES_DONE_HIGH + 1) |= 1;
        U8(part2 + OBJ_FLAGS) |= 0x10;
        U8(GAME_FLAGS) |= 2;
        I32(RESTART_X) = I32(part3 + OBJ_SPAWN_X) - 8;
        I32(RESTART_Y) = I32(part3 + OBJ_SPAWN_Y);
        I32(SPRITES_LOADED) = ASM0(I32(STAGE_LOAD_BOSS + I32(STAGE) * 4));
        I32(PLAYER) = 3;
        I32(PLAYER + OBJ_ANIM_STEP) = 0;
        n4 = 0;
    } else {
        if (!(U8(obj + OBJ_STATE + 1) & 0x80))
            return;
        I32(PALETTE_TYPE) = I32(obj + OBJ_TYPE);
        palette_set_band(U16(TYPE_BANDS + I32(PALETTE_TYPE) * 4), U16(TYPE_BANDS + 2 + I32(PALETTE_TYPE) * 4));
        palette_set_band(U16(TYPE_BANDS + I32(PALETTE_TYPE) * 4) + 1, U16(TYPE_BANDS + 2 + I32(PALETTE_TYPE) * 4) + 1);
        object_reset(obj, obj, 0x6B, EFFECT_FRAMES + (I32(EAGLBOSS_SET) + 5) * FRAME_SIZE, 33);
        U8(obj + OBJ_FLAGS) |= 0x8A;
        U16(obj + OBJ_STATE) = 0;
        U8(obj + OBJ_STATE + 1) |= 0x80;
        U16(obj + OBJ_WEAPON) = 7;
        U16(obj + OBJ_DAMAGE) = 4;
        U16(CAMERA_FREE) = 0;
        U16(CAMERA_FREE_Y) = 0;
        I32(PLAYER) = 18;
        n4 = 1;
    }
    e_music_play(n4, 0);
}

/* the wind from Storm Eagle's wings: pushes X */
void enemy_6C_eagle_wind(uint32_t obj)
{
    int32_t n = 0, n2 = 0, n3 = 0, n4 = 0;

    if (!(U8(obj + OBJ_FLAGS) & 0x80)) {
        U8(obj + OBJ_FLAGS) |= 0xC8;
        U16(obj + OBJ_TIMER) = 0;
        U16(obj + OBJ_STEPS) = 0;
        e_sound_play(99);
    }
    if (U8(obj + OBJ_FLAGS) & 0x80 && ((I32(obj + OBJ_X) >= I32(CAMERA_X) - view_left && U8(obj + OBJ_FACING) & 0x80) || (I32(CAMERA_X) + view_right + 0x13F >= I32(obj + OBJ_X) && !(U8(obj + OBJ_FACING) & 0x80)))) {
        int32_t timer = I16(obj + OBJ_TIMER) >> 1;
        U16(obj + OBJ_TIMER)++;
        if (I16(obj + OBJ_TIMER) > 7)
            U16(obj + OBJ_TIMER) = 0;
        I32(SPAWNER + OBJ_X) = I32(obj + OBJ_X);
        I32(SPAWNER + OBJ_Y) = I32(obj + OBJ_Y);
        U8(SPAWNER + OBJ_FACING) = U8(obj + OBJ_FACING);
        object_set_frame(SPAWNER, EFFECT_FRAMES + (I32(EAGLBOSS_SET) + (timer + timer * 2) + 21) * FRAME_SIZE);
        if (!(U8(FRAME_PARITY) & 1))
            sprite_list_2(I32(CAMERA_X), I32(CAMERA_Y), SPAWNER, I32(SPAWNER + OBJ_FRAME));
        for (int32_t i = 0; i < I16(obj + OBJ_STEPS); i++) {
            object_set_frame(SPAWNER, EFFECT_FRAMES + (I32(EAGLBOSS_SET) + (timer + timer * 2) + 22) * FRAME_SIZE);
            if (!(U8(PLAYER_HIT_SIDE) & 0x20)) {
                int32_t player_x = I32(PLAYER + OBJ_X);
                if (player_x >= I32(SPAWNER + OBJ_LEFT) && player_x <= I32(SPAWNER + OBJ_RIGHT)) {
                    if (I32(PLAYER + OBJ_Y) < I32(SPAWNER + OBJ_TOP)) {
                        if (U8(obj + OBJ_FACING) & 0x80)
                            n = -1;
                        else
                            n = 1;
                    } else if (U8(obj + OBJ_FACING) & 0x80)
                        n = -3;
                    else
                        n = 3;
                    I32(PLAYER + OBJ_SPEED_X) += n;
                    U8(PLAYER_HIT_SIDE) |= 0x20;
                }
            }
            if (!(U8(FRAME_PARITY) & 1))
                sprite_list_2(I32(CAMERA_X), I32(CAMERA_Y), SPAWNER, I32(SPAWNER + OBJ_FRAME));
            if (U8(obj + OBJ_FACING) & 0x80)
                n2 = -16;
            else
                n2 = 16;
            I32(SPAWNER + OBJ_X) += n2;
        }
        if (U8(obj + OBJ_FACING) & 0x80)
            n3 = -16;
        else
            n3 = 16;
        I32(SPAWNER + OBJ_X) -= n3;
        object_set_frame(SPAWNER, EFFECT_FRAMES + (I32(EAGLBOSS_SET) + (timer + timer * 2) + 23) * FRAME_SIZE);
        if (!(U8(FRAME_PARITY) & 1))
            sprite_list_2(I32(CAMERA_X), I32(CAMERA_Y), SPAWNER, I32(SPAWNER + OBJ_FRAME));
        if (I16(obj + OBJ_STEPS) <= 10) {
            if (!(U8(obj + OBJ_TIMER) & 3))
                U16(obj + OBJ_STEPS)++;
        } else if (U8(obj + OBJ_FACING) & 0x80) {
            n4 = -10;
            I32(obj + OBJ_X) += n4;
        } else {
            n4 = 10;
            I32(obj + OBJ_X) += n4;
        }
    } else if (U8(obj + OBJ_FLAGS) & 0x80)
        U16(obj + OBJ_FLAGS) = 0;
}

/* brings the camera to Storm Eagle's arena, holding X */
void enemy_6E_eagle_arena(uint32_t obj)
{
    e_anim_run(EAGLE_ARENA_SCRIPT, obj);
    int32_t anim_cmd = U16(ANIM_CMD);
    switch ((uint16_t)anim_cmd) {
    case 0:
        break;
    case 1:
        if (U8(STAGES_DONE) & 0x20 && I32(STAGE) < 9) {
            if (I32(PLAYER + OBJ_X) > I32(obj + OBJ_CHECK_LEFT)) {
                U16(obj + OBJ_FLAGS) = 0;
                I32(PLAYER) = 9;
                I32(PLAYER + OBJ_ANIM_STEP) = 0;
            }
        } else if (!(U8(GAME_FLAGS) & 4) && I32(STAGE) <= 8)
            U16(obj + OBJ_FLAGS) = 0;
        else {
            if (I32(PLAYER + OBJ_X) >= I32(obj + OBJ_SPAWN_X) && I32(STAGE) < 9) {
                U16(CAMERA_FREE) = 0;
                U16(CAMERA_FREE_Y) = 0;
                U16(CAMERA_SLIDING) = 1;
                I32(CAMERA_TARGET_X) = I32(obj + OBJ_CHECK_RIGHT) + 1;
                U16(CAMERA_SLIDING_Y) = 1;
                I32(CAMERA_TARGET_Y) = I32(obj + OBJ_CHECK_TOP);
            } else {
                if (I32(PLAYER + OBJ_X) < I32(obj + OBJ_SPAWN_X) || I32(STAGE) <= 8 || U8(STAGES_DONE_HIGH + 1) & 1)
                    return;
                U16(CAMERA_FREE) = 0;
                U16(CAMERA_SLIDING) = 1;
                I32(CAMERA_TARGET_X) = I32(obj + OBJ_SPAWN_X) - 48;
                int32_t stage_scroll = I32(STAGE_SCROLL);
                I32(stage_scroll + 0x18) = I32(obj + OBJ_CHECK_LEFT);
                I32(stage_scroll + 0x1C) = I32(obj + OBJ_CHECK_RIGHT);
            }
            I32(PLAYER) = 18;
            I32(PLAYER + OBJ_ANIM_STEP) = 0;
            U16(X_POSED) = 0;
            I32(obj + OBJ_ANIM_STEP)++;
        }
        break;
    case 2:
        if (!U16(CAMERA_SLIDING) && !U16(CAMERA_SLIDING_Y))
            I32(obj + OBJ_ANIM_STEP)++;
        break;
    case 3:
        U16(obj + OBJ_FLAGS) = 0;
        U8(obj - 2 * OBJ_SIZE + OBJ_STATE + 1) |= 0x80;
        break;
    }
}

/* the boss door of stage 5 */
void enemy_6D_airship_door(uint32_t obj)
{
    uint32_t part1 = obj + OBJ_SIZE;
    int32_t n = 0, check_left = 0, got5 = 0;

    if (U8(obj + OBJ_FLAGS) & 0x80) {
        object_save_box(obj);
        e_anim_run(AIRSHIP_DOOR_SCRIPT, obj);
        int32_t anim_cmd = U16(ANIM_CMD) - 1;
        if ((uint16_t)anim_cmd <= 10) {
            switch ((uint16_t)anim_cmd) {
            case 0:
                if ((uint16_t)hitbox_collide(PLAYER, obj) != 0) {
                    U16(obj + OBJ_STEPS) = 0;
                    I32(obj + OBJ_ANIM_STEP)++;
                    I32(PLAYER) = 13;
                }
                break;
            case 1:
                U16(CAMERA_SLIDING) = 1;
                I32(CAMERA_TARGET_X) = I32(CAMERA_X);
                I32(PLAYER) = 19;
                U16(obj + OBJ_STEPS) = 0;
                break;
            case 2: {
                int32_t steps = U16(obj + OBJ_STEPS);
                U16(obj + OBJ_STEPS) = steps + 1;
                if ((int16_t)steps >= 54)
                    I32(obj + OBJ_ANIM_STEP)++;
                else {
                    if (U8(obj + OBJ_STEPS) & 3) {
                        if (U8(obj + OBJ_SPAWN_FACING) & 0x80)
                            n = -1;
                        else
                            n = 1;
                        I32(PLAYER + OBJ_X) += n;
                    }
                    object_set_frame(PLAYER, I32(PLAYER + OBJ_FRAME));
                    e_camera_update(0);
                    U16(CAMERA_SLIDING) = 1;
                    I32(CAMERA_TARGET_X) = I32(CAMERA_X);
                }
                break;
            }
            case 3: {
                for (int32_t i = 0; (uint16_t)i < I32(TYPE_SLOTS + I32(obj + OBJ_TYPE) * 4); i++) {
                    U16(obj + (uint16_t)i * OBJ_SIZE + OBJ_FLAGS) = 0;
                    U16(obj + (uint16_t)i * OBJ_SIZE + OBJ_STATE) = 0;
                }
                I32(PLAYER) = 3;
                break;
            }
            case 4:
                check_left = I32(obj + OBJ_CHECK_LEFT);
                map_copy_area(check_left, I32(obj + OBJ_CHECK_TOP), 1, 3, I32(obj + OBJ_SPAWN_X) - 8, I32(obj + OBJ_SPAWN_Y) - 16, 1);
                break;
            case 5:
                check_left = I32(obj + OBJ_CHECK_RIGHT);
                map_copy_area(check_left, I32(obj + OBJ_CHECK_TOP), 1, 3, I32(obj + OBJ_SPAWN_X) - 8, I32(obj + OBJ_SPAWN_Y) - 16, 1);
                break;
            case 6:
                U8(obj + OBJ_FLAGS) |= 8;
                break;
            case 7:
                U8(obj + OBJ_FLAGS) &= ~8;
                break;
            case 8:
                U8(part1 + OBJ_FLAGS) |= 8;
                break;
            case 9:
                U8(part1 + OBJ_FLAGS) &= ~8;
                break;
            case 10:
                e_sound_play(61);
                break;
            }
        }
    } else if (!(U8(GAME_FLAGS) & 4) && (uint16_t)spawn_in_view(obj) != 0) {
        int32_t type = I32(obj + OBJ_TYPE);
        I32(PALETTE_TYPE) = type;
        palette_set_band(U16(TYPE_BANDS + type * 4), U16(TYPE_BANDS + 2 + type * 4));
        object_reset(obj, obj, 0x6D, EFFECT_FRAMES + I32(BOSSDOOR_SET) * FRAME_SIZE, 0);
        U16(obj + OBJ_STEPS) = 0;
        I32(obj + OBJ_X) = I32(obj + OBJ_SPAWN_X) - 8;
        I32(obj + OBJ_Y) = I32(obj + OBJ_SPAWN_Y) - 16;
        U8(obj + OBJ_FACING) = 0;
        object_set_frame(obj, U32(obj + OBJ_FRAME));
        object_spawn_at(part1, obj, 0, 0, EFFECT_FRAMES + (I32(BOSSDOOR_SET) + 3) * FRAME_SIZE);
        U8(obj + OBJ_FLAGS) |= 0x88;
    }
}

/* a gate that shuts behind X */
void enemy_6F_closing_gate(uint32_t obj)
{
    if (U8(obj + OBJ_FLAGS) & 0x80) {
        if (!(U8(obj + OBJ_STEPS) & 3))
            map_copy_area(I32(obj + OBJ_CHECK_LEFT), I32(obj + OBJ_CHECK_BOTTOM) - 15, 1, (I16(obj + OBJ_STEPS) >> 2) + 1, I32(obj + OBJ_SPAWN_X) - 8, I32(obj + OBJ_SPAWN_Y) - 16, 1);
        U16(obj + OBJ_STEPS)++;
        if (I16(obj + OBJ_STEPS) > 8)
            U16(obj + OBJ_FLAGS) = 0;
    } else {
        int32_t player_x = I32(PLAYER + OBJ_X);
        if (player_x > I32(obj + OBJ_CHECK_RIGHT) && I32(obj + OBJ_CHECK_RIGHT) + 17 > player_x && I32(PLAYER + OBJ_Y) > I32(obj + OBJ_CHECK_TOP)) {
            U8(obj + OBJ_FLAGS) |= 0x80;
            U16(obj + OBJ_STEPS) = 0;
            e_sound_play(62);
        }
    }
}

/* its five parts */
void slimer_draw(uint32_t obj)
{
    uint32_t part1 = obj + OBJ_SIZE;
    uint32_t part2 = obj + 2 * OBJ_SIZE;
    uint32_t part3 = obj + 3 * OBJ_SIZE;
    uint32_t part4 = obj + 4 * OBJ_SIZE;

    object_set_frame(part4, EFFECT_FRAMES + (I16(part4 + OBJ_TIMER) + I32(SLIMER_SET) + 36) * FRAME_SIZE);
    I32(obj + OBJ_X) = I32(part4 + OBJ_BOXES + 0x10);
    I32(obj + OBJ_Y) = I32(part4 + OBJ_BOXES + 0x14);
    if (!(U8(obj + OBJ_STATE) & 2) || I32(part4 + OBJ_X) != I32(obj + OBJ_SPAWN_X))
        I32(obj + OBJ_Y) += I32(SLIMER_BOB + (((I32(FRAME_COUNT) >> 1) & 7) << 2));
    object_set_frame(obj, EFFECT_FRAMES + I32(SLIMER_SET) * FRAME_SIZE);
    if (I16(part1 + OBJ_STEPS) >= 12)
        U16(part1 + OBJ_TIMER) = 0;
    else
        U16(part1 + OBJ_TIMER) = U16(SLIMER_BLINK_FRAMES + (I16(part1 + OBJ_STEPS) >> 1) * 4);
    object_spawn_at(part1, obj, 0, 0, EFFECT_FRAMES + (I32(SLIMER_SET) + I16(part1 + OBJ_TIMER) + 1) * FRAME_SIZE);
    object_spawn_at(part2, obj, 0, 0, EFFECT_FRAMES + (I16(part2 + OBJ_TIMER) + I32(SLIMER_SET) + 5) * FRAME_SIZE);
    object_spawn_at(part3, obj, 0, 0, EFFECT_FRAMES + (I16(part3 + OBJ_TIMER) + I32(SLIMER_SET) + 5) * FRAME_SIZE);
    U8(part3 + OBJ_FACING) = 0x80;
}

/* stage 7's mid-boss */
void enemy_70_thunder_slimer(uint32_t obj)
{
    uint32_t part1 = obj + OBJ_SIZE;
    uint32_t part2 = obj + 2 * OBJ_SIZE;
    uint32_t part3 = obj + 3 * OBJ_SIZE;
    uint32_t part4 = obj + 4 * OBJ_SIZE;
    uint32_t part5 = obj + 5 * OBJ_SIZE;
    int32_t n = 0, n3 = 0, n5 = 0, n8 = 0, n9 = 0, n10 = 0, steps2 = 0;

    I32(PROBE_DY) = -32;
    I32(PROBE_H) = 32;
    if (U8(obj + OBJ_FLAGS) & 0x80) {
        if (I16(obj + OBJ_HITS) <= 0) {
            if (U8(obj + OBJ_FLAGS) & 0x10) {
                if (I32(obj + 0xF) >= 96) {
                    int32_t i = 0;
                    uint32_t part_ = obj;
                    while (i < I32(TYPE_SLOTS + I32(obj + OBJ_TYPE) * 4)) {
                        U16(part_ + OBJ_FLAGS) = 0;
                        U16(part_ + OBJ_STATE) = 0;
                        i++;
                        part_ += OBJ_SIZE;
                    }
                    I32(I32(STAGE_SCROLL) + 0x1C) = I32(ROOM_RIGHT);
                    U16(CAMERA_FREE) = 1;
                    U16(CAMERA_FREE_Y) = 1;
                    U8(part5 + OBJ_FLAGS) |= 0x10;
                } else {
                    if (U8(obj + 0xF) & 1) {
                        I32(SPAWNER + OBJ_X) = I32(obj + OBJ_BOXES + 0x18);
                        I32(SPAWNER + OBJ_Y) = I32(obj + OBJ_BOXES + 0x1C);
                        I32(SPAWNER + OBJ_AIM_X) = (ASM0(0x072981 /* rand */) & 3) - 4;
                    } else {
                        I32(SPAWNER + OBJ_X) = I32(obj + OBJ_BOXES + 0x20);
                        I32(SPAWNER + OBJ_Y) = I32(obj + OBJ_BOXES + 0x24);
                        I32(SPAWNER + OBJ_AIM_X) = 4 - (ASM0(0x072981 /* rand */) & 3);
                    }
                    I32(SPAWNER + OBJ_AIM_Y) = (ASM0(0x072981 /* rand */) & 3) - 4;
                    object_spawn(SPAWNER, 92);
                    if (U8(obj + 0xF) & 3)
                        I32(obj + 0xF)++;
                    else {
                        int32_t random = ASM0(0x072981 /* rand */) & 0x3F;
                        I32(SPAWNER + OBJ_X) = I32(obj + OBJ_X) + random - 32;
                        int32_t random2 = ASM0(0x072981 /* rand */) & 0x3F;
                        I32(SPAWNER + OBJ_Y) = I32(obj + OBJ_Y) + random2 - 32;
                        object_spawn(SPAWNER, 0);
                        I32(obj + 0xF)++;
                    }
                }
            } else {
                I32(obj + 0xF) = 0;
                U8(obj + OBJ_FLAGS) |= 0x10;
                e_sound_play(0x6D);
            }
        } else {
            if (U8(obj + OBJ_STATE + 1) & 0x80) {
                e_anim_run(THUNDER_SLIMER_SCRIPT, obj);
                int32_t anim_cmd = U16(ANIM_CMD) - 1;
                if ((uint16_t)anim_cmd <= 8) {
                    switch ((uint16_t)anim_cmd) {
                    case 0: {
                        int32_t random3 = ASM0(0x072981 /* rand */) & 0xFF;
                        I32(PALETTE_TYPE) = random3;
                        if (U8(obj + OBJ_STATE + 1) & 0x40) {
                            if (random3 >= 0x80 && (U8(STAGES_DONE) & 0x20 || random3 >= 0xA0))
                                n = 0x8004;
                            else
                                n = 0x8003;
                        } else if (random3 >= 80 && (U8(STAGES_DONE) & 0x20 || random3 >= 0x80)) {
                            if (I32(PALETTE_TYPE) >= 0xF0) {
                                I32(obj + OBJ_ANIM_STEP)++;
                                goto L1;
                            }
                            n = 0x8002;
                        } else
                            n = 0x8001;
                        anim_call(THUNDER_SLIMER_SCRIPT, obj, n);
                        goto L1;
                    }
                    case 1:
                        U16(obj + OBJ_STATE) &= ~0x8002;
                        U8(obj + OBJ_STATE) |= 2;
                        U16(obj + OBJ_STEPS) = 0;
                        goto L1;
                    case 2:
                        U16(obj + OBJ_STATE) &= ~0x8004;
                        U8(obj + OBJ_STATE) |= 4;
                        I32(obj + OBJ_AIM_X) = 0;
                        goto L1;
                    case 3: {
                        U16(obj + OBJ_STATE) &= ~0x8008;
                        U8(obj + OBJ_STATE) |= 8;
                        int32_t n2 = (I32(PLAYER + OBJ_X) - I32(part4 + OBJ_X)) >> 4;
                        I32(obj + OBJ_AIM_X) = n2;
                        if (n2 <= 8) {
                            if (n2 < -8)
                                I32(obj + OBJ_AIM_X) = -8;
                        } else
                            I32(obj + OBJ_AIM_X) = 8;
                        I32(part4 + OBJ_SPEED_Y) = 0;
                        goto L1;
                    }
                    case 4:
                        U16(obj + OBJ_STATE) &= ~0xC010;
                        U16(obj + OBJ_STATE) |= 0x4010;
                        break;
                    case 5:
                        U16(obj + OBJ_STATE) &= ~0x8020;
                        U8(obj + OBJ_STATE) |= 0x20;
                        U16(obj + OBJ_STEPS) = 0;
                        n3 = 0x6C;
                        goto L2;
                    case 6:
                        U16(obj + OBJ_STATE) &= ~0xC040;
                        U8(obj + OBJ_STATE) |= 0x40;
                        break;
                    case 7:
                        U16(obj + OBJ_STATE) &= ~0x8080;
                        U8(obj + OBJ_STATE) |= 0x80;
                        I32(obj + OBJ_AIM_X) = (I32(PLAYER + OBJ_X) - I32(obj + OBJ_X)) / 21;
                        I32(part4 + OBJ_SPEED_Y) = -10;
                        goto L1;
                    case 8:
                        U8(obj + OBJ_STATE + 1) &= ~0x81;
                        U8(obj + OBJ_STATE + 1) |= 1;
                        U16(part1 + OBJ_STEPS) = 64 - U16(ANIM_PART);
                        goto L1;
                    }
                    U16(obj + OBJ_STEPS) = 0;
                    n3 = 0x6B;
L2:;
                    e_sound_play(n3);
                }
            }
L1:;
            if (U8(obj + OBJ_FLAGS) & 0x20 && U16(obj + OBJ_GIVE)) {
                int32_t type = I32(obj + OBJ_TYPE);
                I32(PALETTE_TYPE) = type;
                int32_t n4 = type << 2;
                if (U8(obj + OBJ_GIVE) & 2)
                    n5 = U16(TYPE_BANDS + n4) + 2;
                else
                    n5 = U16(TYPE_BANDS + n4);
                palette_set_band(n5, U16(TYPE_BANDS + 2 + n4));
            }
            I32(PUSH_X) = 0;
            I32(PUSH_Y) = 0;
            if (U8(obj + OBJ_STATE + 1) & 1) {
                if (U16(part1 + OBJ_STEPS) == 11) {
                    U8(obj + OBJ_STATE + 1) &= ~0x81;
                    U8(obj + OBJ_STATE + 1) |= 0x80;
                }
            } else {
                if (!(U8(obj + OBJ_STATE) & 2)) {
                    if (U8(obj + OBJ_STATE) & 4) {
                        if (!I32(obj + OBJ_AIM_X)) {
                            if (I32(PLAYER + OBJ_X) >= I32(part4 + OBJ_X))
                                I32(obj + OBJ_AIM_X) = 1;
                            else
                                I32(obj + OBJ_AIM_X) = -1;
                            int32_t n6 = I32(PLAYER + OBJ_X) - I32(part4 + OBJ_X);
                            if (n6 < 0)
                                n6 = -n6;
                            if (n6 < 96) {
                                int32_t n7 = I32(PLAYER + OBJ_X) - I32(part4 + OBJ_X);
                                if (n7 < 0)
                                    n7 = -n7;
                                if (n7 < 64)
                                    U16(obj + OBJ_STEPS) = 28;
                                else
                                    U16(obj + OBJ_STEPS) = 40;
                            } else
                                U16(obj + OBJ_STEPS) = 52;
                        }
                        U16(obj + OBJ_STEPS)--;
                        int32_t steps = U16(obj + OBJ_STEPS);
                        if ((int16_t)steps > 15) {
                            I32(PUSH_Y) = 0;
                            I32(PUSH_X) = I32(obj + OBJ_AIM_X);
                            if (U8(FRAME_COUNT) & 1)
                                I32(PUSH_X) = I32(PUSH_X) << 1;
                            I32(part4 + OBJ_SPEED_X) = 0;
                            U16(LAND_HIT) = ASM(0x035F87 /* layer_render */, part4, 1, 0);
                            I32(part4 + OBJ_X) += I32(PUSH_X);
                            goto L3;
                        }
                        if ((uint16_t)steps != 15) {
                            if (U16(obj + OBJ_STEPS) == 7) {
                                I32(SPAWNER + OBJ_X) = I32(obj + OBJ_BOXES + 0x10);
                                I32(SPAWNER + OBJ_Y) = I32(obj + OBJ_BOXES + 0x14);
                                U8(SPAWNER + OBJ_FACING) = U8(obj + OBJ_FACING);
                                if (U8(STAGES_DONE) & 0x20)
                                    n8 = 91;
                                else {
                                    object_spawn(SPAWNER, 89);
                                    n8 = 90;
                                }
                                object_spawn(SPAWNER, n8);
                                goto L3;
                            }
                            if (U16(obj + OBJ_STEPS) != 3) {
                                if (I16(obj + OBJ_STEPS) > 0)
                                    goto L3;
                                if ((I32(obj + OBJ_AIM_X) >= 0 || I32(PLAYER + OBJ_X) <= I32(part4 + OBJ_X)) && (I32(obj + OBJ_AIM_X) <= 0 || I32(PLAYER + OBJ_X) >= I32(part4 + OBJ_X))) {
                                    I32(obj + OBJ_AIM_X) = 0;
                                    goto L3;
                                }
                                U16(obj + OBJ_STATE) &= ~0x8004;
                                U8(obj + OBJ_STATE + 1) |= 0x80;
                                goto L4;
                            }
                            int32_t type2 = I32(obj + OBJ_TYPE);
                            I32(PALETTE_TYPE) = type2;
                            n9 = U16(TYPE_BANDS + type2 * 4);
                            n10 = U16(TYPE_BANDS + 2 + type2 * 4);
                        } else {
                            if (U8(STAGES_DONE) & 0x20)
                                goto L3;
                            int32_t type3 = I32(obj + OBJ_TYPE);
                            I32(PALETTE_TYPE) = type3;
                            n9 = U16(TYPE_BANDS + type3 * 4) + 2;
                            n10 = U16(TYPE_BANDS + 2 + type3 * 4);
                        }
                        palette_set_band(n9, n10);
                        goto L3;
                    }
                    if (U8(obj + OBJ_STATE) & 0x88) {
                        I32(PUSH_Y) = 0;
                        I32(PUSH_X) = I32(obj + OBJ_AIM_X);
                        I32(part4 + OBJ_SPEED_X) = 0;
                        int32_t hit = ASM(0x035F87 /* layer_render */, part4, 1, 1);
                        U16(LAND_HIT) = hit;
                        I32(part4 + OBJ_X) += I32(PUSH_X);
                        I32(part4 + OBJ_Y) += I32(PUSH_Y);
                        if (!(hit & 4))
                            goto L3;
                        U16(obj + OBJ_STATE) &= ~0x8088;
                        goto L5;
                    }
                    if (!(U8(obj + OBJ_STATE) & 0x50)) {
                        if (!(U8(obj + OBJ_STATE) & 0x20))
                            goto L3;
                        I32(PUSH_Y) = -4;
                        I32(PUSH_X) = 0;
                        I32(part4 + OBJ_SPEED_Y) = 0;
                        I32(part4 + OBJ_SPEED_X) = 0;
                        int32_t hit2 = ASM(0x035F87 /* layer_render */, part4, 1, 0);
                        U16(LAND_HIT) = hit2;
                        I32(part4 + OBJ_Y) += I32(PUSH_Y);
                        if (!(hit2 & 0x20))
                            goto L3;
                        U16(obj + OBJ_STATE) &= ~0x8020;
                        goto L5;
                    }
                    U16(part4 + OBJ_TIMER) = U16(SLIMER_LAND_FRAMES + ((I16(obj + OBJ_STEPS) >> 1) & 3) * 4);
                    if (!(U8(obj + OBJ_STATE) & 0x40) && I16(obj + OBJ_STEPS) < 8) {
                        I32(PUSH_Y) = 4;
                        I32(PUSH_X) = 0;
                        I32(part4 + OBJ_SPEED_X) = 0;
                        U16(LAND_HIT) = ASM(0x035F87 /* layer_render */, part4, 1, 1);
                        I32(part4 + OBJ_X) += I32(PUSH_X);
                        I32(part4 + OBJ_Y) += I32(PUSH_Y);
                    }
                    U16(obj + OBJ_STEPS)++;
                    if (I16(obj + OBJ_STEPS) <= 31)
                        goto L3;
                    U16(obj + OBJ_STATE) &= ~0x8050;
                    U8(obj + OBJ_STATE + 1) |= 0x80;
                    U16(obj + OBJ_STEPS) = 0;
L4:;
                    U16(part1 + OBJ_STEPS) = 12;
                    goto L3;
                }
                U16(part1 + OBJ_STEPS) = 12;
                int32_t n11 = (U8(FRAME_COUNT) & 1) + 1;
                int32_t x_ = I32(part4 + OBJ_X);
                if (x_ != I32(obj + OBJ_SPAWN_X)) {
                    if (x_ >= I32(obj + OBJ_SPAWN_X)) {
                        I32(part4 + OBJ_X) -= n11;
                        if (I32(part4 + OBJ_X) > I32(obj + OBJ_SPAWN_X))
                            goto L3;
                    } else {
                        I32(part4 + OBJ_X) += n11;
                        if (I32(part4 + OBJ_X) < I32(obj + OBJ_SPAWN_X))
                            goto L3;
                    }
                    I32(part4 + OBJ_X) = I32(obj + OBJ_SPAWN_X);
                    goto L3;
                }
                if (I16(obj + OBJ_STEPS) >= 12) {
                    if (I16(obj + OBJ_STEPS) < 48) {
                        int32_t type4 = I32(obj + OBJ_TYPE);
                        I32(PALETTE_TYPE) = type4;
                        palette_set_band(U16(TYPE_BANDS + type4 * 4) + 2, U16(TYPE_BANDS + 2 + type4 * 4));
                        goto L6;
                    }
                    int32_t type5 = I32(obj + OBJ_TYPE);
                    I32(PALETTE_TYPE) = type5;
                    palette_set_band(U16(TYPE_BANDS + type5 * 4), U16(TYPE_BANDS + 2 + type5 * 4));
                    U16(part2 + OBJ_TIMER) = 5 - ((I16(obj + OBJ_STEPS) - 48) >> 1);
                    steps2 = 5 - ((I16(obj + OBJ_STEPS) - 48) >> 1);
                } else {
                    U16(part2 + OBJ_TIMER) = I16(obj + OBJ_STEPS) >> 1;
                    steps2 = I16(obj + OBJ_STEPS) >> 1;
                }
                U16(part3 + OBJ_TIMER) = steps2;
L6:;
                U16(obj + OBJ_STEPS)++;
                if (I16(obj + OBJ_STEPS) <= 59)
                    goto L3;
                U16(obj + OBJ_STATE) &= ~0x8002;
L5:;
                U8(obj + OBJ_STATE + 1) |= 0x80;
                U16(obj + OBJ_STEPS) = 0;
            }
L3:;
            U16(part1 + OBJ_STEPS)++;
            if (I16(part1 + OBJ_STEPS) > 63)
                U16(part1 + OBJ_STEPS) = 0;
            slimer_draw(obj);
            U16(obj + OBJ_TIMER)--;
            if (I16(obj + OBJ_TIMER) < 0) {
                if (U8(obj + OBJ_STATE) & 2 && I32(part4 + OBJ_X) == I32(obj + OBJ_SPAWN_X))
                    U16(obj + OBJ_TIMER) = 0;
                else {
                    I32(SPAWNER + OBJ_X) = I32(obj + OBJ_BOXES + 0x18);
                    I32(SPAWNER + OBJ_Y) = I32(obj + OBJ_BOXES + 0x1C);
                    I32(SPAWNER + OBJ_AIM_Y) = -4;
                    I32(SPAWNER + OBJ_AIM_X) = -4;
                    object_spawn(SPAWNER, 93);
                    I32(SPAWNER + OBJ_AIM_X) = -1;
                    object_spawn(SPAWNER, 93);
                    I32(SPAWNER + OBJ_X) = I32(obj + OBJ_BOXES + 0x20);
                    I32(SPAWNER + OBJ_Y) = I32(obj + OBJ_BOXES + 0x24);
                    I32(SPAWNER + OBJ_AIM_X) = 4;
                    object_spawn(SPAWNER, 93);
                    I32(SPAWNER + OBJ_AIM_X) = 1;
                    object_spawn(SPAWNER, 93);
                    U16(obj + OBJ_TIMER) = 0x80;
                }
            }
            object_hurt_player(obj);
        }
    } else {
        if (!(U8(obj + OBJ_FLAGS) & 8) && U8(obj - 2 * OBJ_SIZE + OBJ_FLAGS) & 0x80) {
            U8(obj + OBJ_SPAWN_X) &= 0xF0;
            I32(PALETTE_TYPE) = I32(obj + OBJ_TYPE);
            palette_set_band(U16(TYPE_BANDS + I32(PALETTE_TYPE) * 4), U16(TYPE_BANDS + 2 + I32(PALETTE_TYPE) * 4));
            palette_set_band(U16(TYPE_BANDS + I32(PALETTE_TYPE) * 4) + 1, U16(TYPE_BANDS + 2 + I32(PALETTE_TYPE) * 4) + 1);
            palette_set_band(U16(TYPE_BANDS + I32(PALETTE_TYPE) * 4) + 3, U16(TYPE_BANDS + 2 + I32(PALETTE_TYPE) * 4) + 3);
            object_reset(obj, obj, 0x70, EFFECT_FRAMES + I32(SLIMER_SET) * FRAME_SIZE, 48);
            object_spawn_at(part4, obj, 0, 0, EFFECT_FRAMES + (I32(SLIMER_SET) + 36) * FRAME_SIZE);
            U8(part4 + OBJ_FLAGS) |= 8;
            U16(part4 + OBJ_TIMER) = 0;
            I32(part4 + OBJ_SPEED_X) = 0;
            I32(part4 + OBJ_SPEED_Y) = 0;
            I32(PUSH_Y) = -1;
            I32(PUSH_X) = 0;
            ASM(0x035F87 /* layer_render */, part4, 1, 0);
            I32(part4 + OBJ_Y) += I32(PUSH_Y);
            U8(obj + OBJ_FLAGS) |= 8;
            U16(obj + OBJ_STATE) = 0;
            U8(obj + OBJ_STATE + 1) |= 0x80;
            U16(obj + OBJ_WEAPON) = 3;
            U16(obj + OBJ_DAMAGE) = 6;
            U16(obj + OBJ_TIMER) = 0;
            U8(part1 + OBJ_FLAGS) |= 8;
            U16(part1 + OBJ_TIMER) = 0;
            U8(part2 + OBJ_FLAGS) |= 8;
            U16(part2 + OBJ_TIMER) = 0;
            U8(part3 + OBJ_FLAGS) |= 8;
            U16(part3 + OBJ_TIMER) = 0;
            slimer_draw(obj);
        }
        int32_t player_x = I32(PLAYER + OBJ_X);
        if (player_x >= I32(obj + OBJ_CHECK_LEFT) && player_x <= I32(obj + OBJ_CHECK_RIGHT)) {
            int32_t player_y = I32(PLAYER + OBJ_Y);
            if (player_y >= I32(obj + OBJ_CHECK_TOP) && player_y <= I32(obj + OBJ_CHECK_BOTTOM)) {
                if ((I32(obj + OBJ_CHECK_LEFT) - 32 == I32(CAMERA_X) || U16(CAMERA_SLIDING)) && (I32(obj + OBJ_CHECK_TOP) - 16 == I32(CAMERA_Y) || U16(CAMERA_SLIDING_Y))) {
                    if (!U16(CAMERA_SLIDING) && !U16(CAMERA_SLIDING_Y)) {
                        U8(obj + OBJ_FLAGS) |= 0x82;
                        U16(CAMERA_FREE) = 0;
                        U16(CAMERA_FREE_Y) = 0;
                        int32_t stage_scroll = I32(STAGE_SCROLL);
                        I32(stage_scroll + 0x18) = I32(obj + OBJ_CHECK_LEFT) - 32;
                        I32(stage_scroll + 0x1C) = I32(obj + OBJ_CHECK_LEFT) + 0x120;
                        I32(PLAYER) = 3;
                    }
                } else {
                    U16(CAMERA_FREE) = 0;
                    U16(CAMERA_FREE_Y) = 0;
                    U16(CAMERA_SLIDING) = 1;
                    I32(CAMERA_TARGET_X) = I32(obj + OBJ_CHECK_LEFT) - 32;
                    U16(CAMERA_SLIDING_Y) = 1;
                    I32(CAMERA_TARGET_Y) = I32(obj + OBJ_CHECK_TOP) - 16;
                    I32(PLAYER) = 13;
                }
            }
        }
    }
}

/* boss of stage 7 */
void enemy_71_spark_mandrill(uint32_t obj)
{
    uint32_t part1 = obj + OBJ_SIZE;
    uint32_t part2 = obj + 2 * OBJ_SIZE;
    uint32_t part3 = obj + 3 * OBJ_SIZE;
    int32_t sprkboss_set = 0, n = 0, n2 = 0, n3 = 0, n5 = 0, sprkboss_set2 = 0, sprkboss_set3 = 0;
    int32_t sprkboss_set4 = 0, n6 = 0, sprkboss_set5 = 0, n8 = 0, n9 = 0, n10 = 0, n11 = 0;
    int32_t sprkboss_set6 = 0, frame = 0, sprkboss_set7 = 0, sprkboss_set8 = 0;

    I32(PROBE_DY) = -32;
    I32(PROBE_H) = 32;
    if (U8(obj + OBJ_FLAGS) & 0x80) {
        if (I16(obj + OBJ_HITS) <= 0) {
            if (U8(obj + OBJ_FLAGS) & 0x10) {
                if (I16(obj + OBJ_STEPS) < 16) {
                    if (I16(obj + OBJ_STEPS) >= 2)
                        sprkboss_set = I32(SPRKBOSS_SET) + 13;
                    else
                        sprkboss_set = I32(SPRKBOSS_SET) + 12;
                    object_set_frame(obj, EFFECT_FRAMES + sprkboss_set * FRAME_SIZE);
                    U16(obj + OBJ_STEPS)++;
                    if (I16(obj + OBJ_STEPS) < 16)
                        goto L1;
                    int32_t type = I32(obj + OBJ_TYPE);
                    I32(PALETTE_TYPE) = type;
                    palette_set_band(-1, U16(TYPE_BANDS + 2 + type * 4));
                    palette_set_band(-1, U16(TYPE_BANDS + 2 + I32(PALETTE_TYPE) * 4) + 2);
                    goto L1;
                }
                if (I32(obj + 0xF) < 96) {
                    int32_t random = ASM0(0x072981 /* rand */) & 0x7F;
                    I32(SPAWNER + OBJ_X) = I32(obj + OBJ_X) + random - 64;
                    int32_t random2 = ASM0(0x072981 /* rand */) & 0x3F;
                    I32(SPAWNER + OBJ_Y) = I32(obj + OBJ_Y) + random2 - 32;
                    object_spawn(SPAWNER, 0);
                    if (I32(obj + 0xF) >= 32) {
                        if (I32(obj + 0xF) == 48) {
                            U8(obj + OBJ_FLAGS) &= ~8;
                            goto L2;
                        }
                        if (I32(obj + 0xF) < 64)
                            goto L2;
                        n = I32(obj + 0xF) - 64;
                    } else
                        n = 31 - I32(obj + 0xF);
                    I32(LIGHT_NEXT) = (n >> 1) + 16;
L2:;
                    I32(obj + 0xF)++;
                    goto L1;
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
                    U8(STAGES_DONE) |= 0x80;
                    I32(PLAYER) = 14;
                    I32(PLAYER + OBJ_ANIM_STEP) = 0;
                    goto L1;
                }
                I32(I32(STAGE_SCROLL) + 0x1C) = I32(ROOM_RIGHT);
                U16(CAMERA_FREE) = 1;
                U16(CAMERA_FREE_Y) = 1;
                U8(part3 + OBJ_FLAGS) |= 0x10;
                I32(SPRITES_LOADED) = ASM0(I32(STAGE_LOAD_BOSS + I32(STAGE) * 4));
                I32(PLAYER) = 3;
                I32(PLAYER + OBJ_ANIM_STEP) = 0;
                e_music_play(0, 0);
            } else {
                I32(obj + 0xF) = 0;
                U8(obj + OBJ_FLAGS) |= 0x10;
                U16(obj + OBJ_STEPS) = 0;
                U16(part1 + OBJ_FLAGS) = 0;
                U16(part2 + OBJ_FLAGS) = 0;
                I32(PLAYER) = 18;
                I32(PLAYER + OBJ_ANIM_STEP) = 0;
                U16(X_POSED) = 0;
                e_music_set_volume(0, 0x3E8);
            }
        } else {
            if (U8(obj + OBJ_STATE + 1) & 0x80) {
                e_anim_run(SPARK_MANDRILL_SCRIPT, obj);
                int32_t anim_cmd = U16(ANIM_CMD) - 1;
                if ((uint16_t)anim_cmd <= 14) {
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
                        U8(obj + OBJ_STATE + 1) &= ~0x80;
                        U8(obj + OBJ_STATE) |= 1;
                        goto L5;
                    case 2:
                        U8(obj + OBJ_STATE + 1) &= ~0x80;
                        U8(obj + OBJ_STATE) |= 2;
                        goto L5;
                    case 3:
                        I32(PLAYER) = 3;
                        n2 = 2;
                        goto L4;
                    case 4: {
                        U8(obj + OBJ_STATE + 1) |= 0x40;
                        if (I32(PLAYER + OBJ_X) <= I32(obj + OBJ_X)) {
                            U8(obj + OBJ_FACING) = 0x80;
                            n3 = I32(obj + OBJ_X) - I32(obj + OBJ_CHECK_LEFT);
                        } else {
                            U8(obj + OBJ_FACING) = 0;
                            n3 = I32(obj + OBJ_CHECK_RIGHT) - I32(obj + OBJ_X);
                        }
                        int32_t n4 = I32(PLAYER + OBJ_X) - I32(obj + OBJ_X);
                        if (n4 < 0)
                            n4 = -n4;
                        object_set_frame(obj, U32(obj + OBJ_FRAME));
                        int32_t random3 = ASM0(0x072981 /* rand */) & 0xFF;
                        I32(PALETTE_TYPE) = random3;
                        if (random3 >= 64 || n3 >= 40 || U8(PLAYER_STATUS) & 0x20) {
                            if (I32(PALETTE_TYPE) < 96) {
                                n5 = 0x8002;
                                goto L6;
                            }
                            if (I32(PALETTE_TYPE) < 0x80 && n4 > 80) {
                                n5 = 0x8004;
                                goto L6;
                            }
                            if (I32(PALETTE_TYPE) >= 0xA0 || n4 >= 40) {
                                if (I32(PALETTE_TYPE) < 0xC0 && n3 > 48 && !(U8(part1 + OBJ_FLAGS) & 0x80) && !(U8(part2 + OBJ_FLAGS) & 0x80)) {
                                    n5 = 0x8005;
                                    goto L6;
                                }
                                if (I32(PALETTE_TYPE) < 0xF0 && n3 > 48) {
                                    n5 = 0x8001;
                                    goto L6;
                                }
                                I32(obj + OBJ_ANIM_STEP)++;
                                goto L3;
                            }
                        }
                        n5 = 0x8003;
L6:;
                        anim_call(SPARK_MANDRILL_SCRIPT, obj, n5);
                        goto L3;
                    }
                    case 5:
                        U8(obj + OBJ_STATE + 1) |= 0x40;
                        goto L3;
                    case 6:
                        U8(obj + OBJ_STATE + 1) &= ~0x40;
                        goto L3;
                    case 7:
                        U16(obj + OBJ_STATE) &= ~0xC004;
                        U16(obj + OBJ_STATE) |= 0x4004;
                        I32(obj + OBJ_SPEED_Y) = -15;
                        goto L5;
                    case 8:
                        U16(obj + OBJ_STATE) &= ~0x8008;
                        U8(obj + OBJ_STATE) |= 8;
                        goto L5;
                    case 9:
                        U16(obj + OBJ_STATE) &= ~0x8010;
                        U8(obj + OBJ_STATE) |= 0x10;
                        I32(obj + OBJ_AIM_X) = 0;
                        I32(obj + OBJ_SPEED_Y) = 0;
                        sprkboss_set2 = I32(SPRKBOSS_SET) + 1;
                        break;
                    case 10:
                        U16(obj + OBJ_STATE) &= ~0xC010;
                        U16(obj + OBJ_STATE) |= 0x4010;
                        I32(obj + OBJ_AIM_X) = (I32(PLAYER + OBJ_X) - I32(obj + OBJ_X)) / 27;
                        I32(obj + OBJ_SPEED_Y) = -14;
                        sprkboss_set2 = I32(SPRKBOSS_SET) + 6;
                        break;
                    case 11:
                        U16(obj + OBJ_STATE) &= ~0xC020;
                        U8(obj + OBJ_STATE) |= 0x20;
                        goto L5;
                    case 12:
                        U16(obj + OBJ_STATE) &= ~0x8040;
                        U8(obj + OBJ_STATE) |= 0x40;
                        sprkboss_set2 = I32(SPRKBOSS_SET) + 11;
                        break;
                    case 13:
                        U16(obj + OBJ_STATE) &= ~0xC080;
                        U8(obj + OBJ_STATE) |= 0x80;
                        goto L5;
                    case 14:
                        U8(obj + OBJ_STATE + 1) &= ~0x81;
                        U8(obj + OBJ_STATE + 1) |= 1;
                        goto L5;
                    }
                    object_set_frame(obj, EFFECT_FRAMES + sprkboss_set2 * FRAME_SIZE);
                    goto L7;
L5:;
                    U16(obj + OBJ_STEPS) = 0;
                    goto L3;
L4:;
                    e_music_play(n2, 0);
L7:;
                }
            }
L3:;
            if (U8(obj + OBJ_FLAGS) & 0x20 && I32(WEAPON) == 8 && U8(obj + OBJ_STATE + 1) & 0x40 && !(U8(obj + OBJ_STATE + 1) & 4) && U16(obj + OBJ_GIVE) == 23) {
                if (U8(obj + OBJ_STATE) & 0xC)
                    sprkboss_set3 = I32(SPRKBOSS_SET) + 1;
                else
                    sprkboss_set3 = I32(SPRKBOSS_SET) + 2;
                object_set_frame(obj, EFFECT_FRAMES + sprkboss_set3 * FRAME_SIZE);
                U16(obj + OBJ_STATE) = 0;
                U8(obj + OBJ_STATE + 1) |= 4;
                I32(obj + OBJ_SPEED_X) = 0;
                I32(obj + OBJ_SPEED_Y) = 0;
                U16(obj + OBJ_STEPS) = 0;
                int32_t type2 = I32(obj + OBJ_TYPE);
                I32(PALETTE_TYPE) = type2;
                palette_set_band(U16(TYPE_BANDS + type2 * 4) + 1, U16(TYPE_BANDS + 2 + type2 * 4));
            }
            I32(PROBE_W) = 16;
            I32(PUSH_X) = 0;
            I32(PUSH_Y) = 0;
            if (!(U8(obj + OBJ_STATE) & 1)) {
                if (!(U8(obj + OBJ_STATE) & 2)) {
                    if (!(U8(obj + OBJ_STATE + 1) & 4)) {
                        if (!(U8(obj + OBJ_STATE) & 4)) {
                            if (!(U8(obj + OBJ_STATE) & 8)) {
                                if (U8(obj + OBJ_STATE) & 0x10) {
                                    I32(PUSH_X) = I32(obj + OBJ_AIM_X);
                                    I32(obj + OBJ_SPEED_X) = 0;
                                    U16(LAND_HIT) = ASM(0x035F87 /* layer_render */, obj, 1, 1);
                                    I32(obj + OBJ_X) += I32(PUSH_X);
                                    I32(obj + OBJ_Y) += I32(PUSH_Y);
                                    object_set_frame(obj, U32(obj + OBJ_FRAME));
                                    if (!(U8(LAND_HIT) & 4))
                                        goto L8;
                                    U8(obj + OBJ_STATE + 1) |= 0x80;
                                    U8(obj + OBJ_STATE) &= ~0x10;
                                    U16(obj + OBJ_STEPS) = 0;
                                    goto L9;
                                }
                                if (U8(obj + OBJ_STATE) & 0x20) {
                                    U16(obj + OBJ_STEPS)++;
                                    int32_t steps = U16(obj + OBJ_STEPS);
                                    if ((int16_t)steps >= 3) {
                                        if ((uint16_t)steps == 3) {
                                            object_set_frame(obj, EFFECT_FRAMES + (I32(SPRKBOSS_SET) + 8) * FRAME_SIZE);
                                            if ((!(U8(obj + OBJ_FACING) & 0x80) || I32(obj + OBJ_LEFT) >= I32(obj + OBJ_CHECK_LEFT)) && (U8(obj + OBJ_FACING) & 0x80 || I32(obj + OBJ_RIGHT) <= I32(obj + OBJ_CHECK_RIGHT)))
                                                goto L8;
                                            U8(obj + OBJ_STATE + 1) |= 8;
                                            I32(SHAKE) = 24;
                                            goto L10;
                                        }
                                        if (I16(obj + OBJ_STEPS) < 6) {
                                            sprkboss_set4 = I32(SPRKBOSS_SET) + 8;
                                            goto L11;
                                        }
                                        if (I16(obj + OBJ_STEPS) >= 8) {
                                            U8(obj + OBJ_STATE + 1) |= 0x80;
                                            U8(obj + OBJ_STATE) &= ~0x20;
                                            U16(obj + OBJ_STEPS) = 0;
                                            sprkboss_set4 = I32(SPRKBOSS_SET) + 2;
                                            goto L11;
                                        }
                                    }
                                    sprkboss_set4 = I32(SPRKBOSS_SET) + 7;
                                    goto L11;
                                }
                                if (!(U8(obj + OBJ_STATE) & 0x40)) {
                                    if (!(U8(obj + OBJ_STATE) & 0x80)) {
                                        if (!(U8(obj + OBJ_STATE + 1) & 1))
                                            goto L8;
                                        n6 = EFFECT_FRAMES + (I32(SPRKBOSS_SET) + 2) * FRAME_SIZE;
                                        if (I16(obj + OBJ_STEPS) >= 2) {
                                            int32_t n7 = EFFECT_FRAMES + (I32(SPRKBOSS_SET) + 3) * FRAME_SIZE;
                                            if (I16(obj + OBJ_STEPS) >= 4) {
                                                if (I16(obj + OBJ_STEPS) < 6) {
                                                    n6 = EFFECT_FRAMES + (I32(SPRKBOSS_SET) + 4) * FRAME_SIZE;
                                                    goto L12;
                                                }
                                                if (I16(obj + OBJ_STEPS) >= 8) {
                                                    U8(obj + OBJ_STATE + 1) |= 0x80;
                                                    U8(obj + OBJ_STATE + 1) &= ~1;
                                                    goto L13;
                                                }
                                            }
                                            n6 = n7;
                                            goto L14;
                                        }
L12:;
                                        goto L14;
                                    }
                                    U16(obj + OBJ_STEPS)++;
                                    if (I16(obj + OBJ_STEPS) < 4) {
                                        sprkboss_set5 = I32(SPRKBOSS_SET) + 9;
                                        goto L15;
                                    }
                                    if (I16(obj + OBJ_STEPS) >= 12) {
                                        U8(obj + OBJ_STATE + 1) |= 0x80;
                                        U8(obj + OBJ_STATE) &= ~0x80;
                                        U16(obj + OBJ_STEPS) = 0;
                                        goto L8;
                                    }
                                    object_set_frame(obj, EFFECT_FRAMES + (I32(SPRKBOSS_SET) + 10) * FRAME_SIZE);
                                    if (U16(obj + OBJ_STEPS) != 4)
                                        goto L8;
                                    U8(part1 + OBJ_FLAGS) |= 0x88;
                                    I32(part1 + OBJ_X) = I32(obj + OBJ_BOXES + 0x10);
                                    I32(part1 + OBJ_Y) = I32(obj + OBJ_BOXES + 0x14);
                                    I32(part1 + OBJ_AIM_X) = -10;
                                    I32(part1 + OBJ_AIM_Y) = 0;
                                    U16(part1 + OBJ_STEPS) = 0;
                                    U8(part2 + OBJ_FLAGS) |= 0x88;
                                    I32(part2 + OBJ_X) = I32(obj + OBJ_BOXES + 0x10);
                                    I32(part2 + OBJ_Y) = I32(obj + OBJ_BOXES + 0x14);
                                    I32(part2 + OBJ_AIM_X) = 10;
                                    I32(part2 + OBJ_AIM_Y) = 0;
                                    U16(part2 + OBJ_STEPS) = 0;
                                    e_sound_play(49);
                                    I32(SHAKE) = 4;
                                    goto L8;
                                }
                                if (U8(obj + OBJ_FACING) & 0x80)
                                    n8 = -12;
                                else
                                    n8 = 12;
                                I32(PUSH_X) = n8;
                                I32(obj + OBJ_SPEED_X) = 0;
                                U16(LAND_HIT) = ASM(0x035F87 /* layer_render */, obj, 1, 1);
                                I32(obj + OBJ_X) += I32(PUSH_X);
                                object_set_frame(obj, EFFECT_FRAMES + (I32(SPRKBOSS_SET) + 11) * FRAME_SIZE);
                                if (!(U8(LAND_HIT) & 0x18))
                                    goto L8;
                                U16(obj + OBJ_STATE) &= ~0x8840;
                                U8(obj + OBJ_STATE + 1) |= 0x88;
                                U16(obj + OBJ_STEPS) = 0;
                                I32(SHAKE) = 16;
                                object_set_frame(obj, EFFECT_FRAMES + (I32(SPRKBOSS_SET) + 2) * FRAME_SIZE);
L10:;
                                n9 = 0x70;
                                goto L16;
                            }
                            U16(obj + OBJ_STEPS)++;
                            if (I16(obj + OBJ_STEPS) < 4)
                                goto L17;
                            if (I16(obj + OBJ_STEPS) < 8) {
                                sprkboss_set4 = I32(SPRKBOSS_SET) + 16;
                                goto L11;
                            }
                            if (I16(obj + OBJ_STEPS) < 12) {
                                sprkboss_set4 = I32(SPRKBOSS_SET) + 15;
                                goto L11;
                            }
                            if (I16(obj + OBJ_STEPS) >= 16) {
                                if (I16(obj + OBJ_STEPS) >= 20) {
                                    if (I16(obj + OBJ_STEPS) >= 24) {
                                        if (I16(obj + OBJ_STEPS) >= 28) {
                                            if (U8(obj + OBJ_FACING) & 0x80)
                                                n10 = -48;
                                            else
                                                n10 = 48;
                                            I32(obj + OBJ_X) += n10;
                                            object_set_frame(obj, EFFECT_FRAMES + (I32(SPRKBOSS_SET) + 14) * FRAME_SIZE);
                                            U16(obj + OBJ_STEPS) = 12;
                                            goto L18;
                                        }
                                        n11 = I32(SPRKBOSS_SET) * FRAME_SIZE + 0x5D8;
                                        sprkboss_set6 = EFFECT_FRAMES;
                                        goto L19;
                                    }
                                    sprkboss_set6 = I32(SPRKBOSS_SET) + 16;
                                } else
                                    sprkboss_set6 = I32(SPRKBOSS_SET) + 15;
                            } else
                                sprkboss_set6 = I32(SPRKBOSS_SET) + 14;
                            n11 = EFFECT_FRAMES;
                            sprkboss_set6 = sprkboss_set6 * FRAME_SIZE;
L19:;
                            object_set_frame(obj, sprkboss_set6 + n11);
L18:;
                            object_set_frame(obj, U32(obj + OBJ_FRAME));
                            if ((!(U8(obj + OBJ_FACING) & 0x80) || (I32(obj + OBJ_LEFT) >= I32(PLAYER + OBJ_X) && I32(obj + OBJ_CHECK_LEFT) + 32 < I32(obj + OBJ_X))) && (U8(obj + OBJ_FACING) & 0x80 || (I32(obj + OBJ_RIGHT) <= I32(PLAYER + OBJ_X) && I32(obj + OBJ_CHECK_RIGHT) - 32 > I32(obj + OBJ_X))))
                                goto L8;
                            U8(obj + OBJ_STATE + 1) |= 0x80;
                            U8(obj + OBJ_STATE) &= ~8;
                            int32_t check_left = I32(obj + OBJ_CHECK_LEFT);
                            if (check_left + 32 > I32(obj + OBJ_X))
                                I32(obj + OBJ_X) = check_left + 32;
                            int32_t check_right = I32(obj + OBJ_CHECK_RIGHT);
                            if (check_right - 32 < I32(obj + OBJ_X))
                                I32(obj + OBJ_X) = check_right - 32;
                            sprkboss_set5 = I32(SPRKBOSS_SET) + 1;
                            goto L15;
                        }
                        if (I16(obj + OBJ_STEPS) >= 2) {
                            I32(obj + OBJ_SPEED_X) = 0;
                            U16(LAND_HIT) = ASM(0x035F87 /* layer_render */, obj, 1, 1);
                            I32(obj + OBJ_Y) += I32(PUSH_Y);
                            if (!(U8(LAND_HIT) & 0x20)) {
                                sprkboss_set4 = I32(SPRKBOSS_SET) + 6;
                                goto L11;
                            }
                            U8(obj + OBJ_STATE + 1) |= 0x80;
                            U8(obj + OBJ_STATE) &= ~4;
                            U16(obj + OBJ_STEPS) = 0;
                            object_set_frame(obj, EFFECT_FRAMES + (I32(SPRKBOSS_SET) + 1) * FRAME_SIZE);
                            goto L20;
                        }
                        n6 = EFFECT_FRAMES + (I32(SPRKBOSS_SET) + 5) * FRAME_SIZE;
L13:;
L14:;
                        object_set_frame(obj, n6);
                        U16(obj + OBJ_STEPS)++;
                        goto L8;
                    }
                    U16(obj + OBJ_GIVE) = 2;
                    I32(obj + OBJ_SPEED_X) = 0;
                    U16(LAND_HIT) = ASM(0x035F87 /* layer_render */, obj, 1, 1);
                    I32(obj + OBJ_Y) += I32(PUSH_Y);
                    U16(obj + OBJ_STEPS)++;
                    if (I16(obj + OBJ_STEPS) < 48) {
                        if (!(U8(LAND_HIT) & 4)) {
                            frame = I32(obj + OBJ_FRAME);
                            goto L21;
                        }
                        object_set_frame(obj, EFFECT_FRAMES + (I32(SPRKBOSS_SET) + 2) * FRAME_SIZE);
                        if (I32(PUSH_Y) <= 0)
                            goto L8;
                        goto L9;
                    }
                    if (I16(obj + OBJ_STEPS) >= 64) {
                        U8(obj + OBJ_STATE + 1) &= ~0xC4;
                        U8(obj + OBJ_STATE + 1) |= 0xC0;
                        anim_goto(SPARK_MANDRILL_SCRIPT, obj, 0x8007);
                        U16(obj + OBJ_GIVE) = 1;
                        goto L8;
                    }
                    if (U16(obj + OBJ_STEPS) == 48) {
                        I32(PALETTE_TYPE) = I32(obj + OBJ_TYPE);
                        palette_set_band(U16(TYPE_BANDS + I32(PALETTE_TYPE) * 4), U16(TYPE_BANDS + 2 + I32(PALETTE_TYPE) * 4));
                        int32_t j = 0;
                        do {
                            int32_t random4 = ASM0(0x072981 /* rand */) & 0xF;
                            I32(SPAWNER + OBJ_X) = random4 + I32(obj + OBJ_X) - 8;
                            int32_t random5 = ASM0(0x072981 /* rand */) & 0xF;
                            I32(SPAWNER + OBJ_Y) = random5 + I32(obj + OBJ_Y) - 8;
                            I32(SPAWNER + OBJ_AIM_X) = (ASM0(0x072981 /* rand */) & 0xF) - 8;
                            I32(SPAWNER + OBJ_AIM_Y) = (ASM0(0x072981 /* rand */) & 3) - 3;
                            int32_t random6 = ASM0(0x072981 /* rand */) & 1;
                            I32(SPAWNER + OBJ_FRAME) = EFFECT_FRAMES + (I32(SPRKBOSS_SET) + random6 + 20) * FRAME_SIZE;
                            object_spawn(SPAWNER, 40);
                            j++;
                        } while (j < 6);
                        e_sound_play(0x6F);
                    }
                    sprkboss_set5 = I32(SPRKBOSS_SET) + 5;
L15:;
                    frame = EFFECT_FRAMES + sprkboss_set5 * FRAME_SIZE;
                    goto L22;
                }
                if (I16(obj + OBJ_STEPS) >= 4) {
                    if (I16(obj + OBJ_STEPS) >= 6) {
                        if (I16(obj + OBJ_STEPS) < 8) {
                            sprkboss_set7 = I32(SPRKBOSS_SET) + 4;
                            goto L23;
                        }
                        if (I16(obj + OBJ_STEPS) >= 10) {
                            if (I16(obj + OBJ_STEPS) < 14)
                                goto L24;
                            if (I16(obj + OBJ_STEPS) < 16) {
                                sprkboss_set8 = I32(SPRKBOSS_SET) + 7;
                                goto L25;
                            }
                            if (I16(obj + OBJ_STEPS) < 20) {
                                sprkboss_set8 = I32(SPRKBOSS_SET) + 8;
                                goto L25;
                            }
                            if (I16(obj + OBJ_STEPS) >= 22) {
                                if (I16(obj + OBJ_STEPS) < 24)
                                    goto L24;
                                if (I16(obj + OBJ_STEPS) >= 26) {
                                    if (I16(obj + OBJ_STEPS) < 30) {
                                        sprkboss_set7 = I32(SPRKBOSS_SET) + 8;
                                        goto L23;
                                    }
                                    if (I16(obj + OBJ_STEPS) >= 32) {
                                        if (I16(obj + OBJ_STEPS) < 34)
                                            goto L24;
                                        sprkboss_set8 = EFFECT_FRAMES;
                                        sprkboss_set7 = I32(SPRKBOSS_SET) * FRAME_SIZE + 0x1B8;
                                        goto L26;
                                    }
                                }
                            }
                            sprkboss_set7 = I32(SPRKBOSS_SET) + 7;
                            goto L23;
                        }
                    }
                    sprkboss_set8 = I32(SPRKBOSS_SET) + 3;
L25:;
                    sprkboss_set8 = sprkboss_set8 * FRAME_SIZE;
                    sprkboss_set7 = EFFECT_FRAMES;
                    goto L26;
                }
L24:;
                sprkboss_set7 = I32(SPRKBOSS_SET) + 2;
L23:;
                sprkboss_set8 = EFFECT_FRAMES;
                sprkboss_set7 = sprkboss_set7 * FRAME_SIZE;
L26:;
                object_set_frame(obj, sprkboss_set7 + sprkboss_set8);
                U16(obj + OBJ_STEPS)++;
                if (I16(obj + OBJ_STEPS) > 63) {
                    U8(obj + OBJ_STATE + 1) |= 0x80;
                    U8(obj + OBJ_STATE) &= ~2;
                }
                int32_t hits = U16(obj + OBJ_HITS);
                if ((int16_t)hits <= 32) {
                    if ((int16_t)hits >= 32)
                        goto L8;
                    U16(obj + OBJ_HITS)++;
                    n9 = 30;
                } else {
                    U16(obj + OBJ_HITS) = 1;
                    n9 = 30;
                }
L16:;
                e_sound_play(n9);
                goto L8;
            }
            U16(obj + OBJ_STEPS)++;
            if (I16(obj + OBJ_STEPS) < 16) {
                I32(LIGHT_NEXT) = 15 - I16(obj + OBJ_STEPS);
                goto L8;
            }
            if (I16(obj + OBJ_STEPS) < 48) {
                if (!(U8(obj + OBJ_STEPS) & 2)) {
                    U8(obj + OBJ_FLAGS) |= 8;
                    goto L8;
                }
                U8(obj + OBJ_FLAGS) &= ~8;
                goto L8;
            }
            if (I16(obj + OBJ_STEPS) >= 64) {
                I32(LIGHT_NEXT) = 15;
                I32(obj + OBJ_SPEED_X) = 0;
                U16(LAND_HIT) = ASM(0x035F87 /* layer_render */, obj, 1, 3);
                I32(obj + OBJ_X) += I32(PUSH_X);
                I32(obj + OBJ_Y) += I32(PUSH_Y);
                object_set_frame(obj, EFFECT_FRAMES + (I32(SPRKBOSS_SET) + 1) * FRAME_SIZE);
                if (!(U8(LAND_HIT) & 4))
                    goto L8;
                U8(obj + OBJ_STATE) &= ~1;
                U8(obj + OBJ_STATE + 1) |= 0x80;
                goto L9;
            }
            I32(LIGHT_NEXT) = I16(obj + OBJ_STEPS) - 48;
            U8(obj + OBJ_FLAGS) |= 0xA;
L17:;
            sprkboss_set4 = I32(SPRKBOSS_SET) + 1;
            goto L11;
L9:;
            e_sound_play(95);
L20:;
            I32(SHAKE) = 8;
            goto L8;
L11:;
            frame = EFFECT_FRAMES + sprkboss_set4 * FRAME_SIZE;
L22:;
L21:;
            object_set_frame(obj, frame);
L8:;
            if (I16(obj + OBJ_HITS) <= 32)
                meter_draw(0x12C, 56, I16(obj + OBJ_HITS), 32, BOSS_BAR_FRAME);
            if (!(U8(obj + OBJ_STATE + 1) & 4))
                e_object_flash(obj);
            object_hurt_player(obj);
        }
    } else {
        int32_t player_x = I32(PLAYER + OBJ_X);
        if (player_x >= I32(obj + OBJ_CHECK_LEFT) && player_x <= I32(obj + OBJ_CHECK_RIGHT)) {
            int32_t player_y = I32(PLAYER + OBJ_Y);
            if (player_y >= I32(obj + OBJ_CHECK_TOP) && player_y <= I32(obj + OBJ_CHECK_BOTTOM) && !U16(CAMERA_SLIDING)) {
                if (U8(STAGES_DONE) & 0x80 && I32(STAGE) <= 8) {
                    if (I32(PLAYER) == 3) {
                        U16(obj + OBJ_FLAGS) = 0;
                        I32(PLAYER) = 9;
                        I32(PLAYER + OBJ_ANIM_STEP) = 0;
                        return;
                    }
                } else {
                    int32_t type3 = I32(obj + OBJ_TYPE);
                    I32(PALETTE_TYPE) = type3;
                    palette_set_band(U16(TYPE_BANDS + type3 * 4), U16(TYPE_BANDS + 2 + type3 * 4));
                    int32_t palette_type = I32(PALETTE_TYPE);
                    palette_set_band(U16(TYPE_BANDS + palette_type * 4) + 2, U16(TYPE_BANDS + 2 + palette_type * 4) + 2);
                    object_reset(obj, obj, 0x71, EFFECT_FRAMES + I32(SPRKBOSS_SET) * FRAME_SIZE, 33);
                    U8(obj + OBJ_FLAGS) |= 0x80;
                    U16(obj + OBJ_STATE) = 0;
                    U8(obj + OBJ_STATE + 1) |= 0x80;
                    U16(obj + OBJ_WEAPON) = 10;
                    U16(obj + OBJ_DAMAGE) = 6;
                    U16(part1 + OBJ_DAMAGE) = 4;
                    U16(part2 + OBJ_DAMAGE) = 4;
                    U16(CAMERA_FREE) = 0;
                    U16(CAMERA_FREE_Y) = 0;
                }
            }
        }
    }
L1:;
    if (U8(obj + OBJ_STATE + 1) & 8) {
        if (!(U8(obj + OBJ_STATE + 1) & 0x10) && !I32(SHAKE))
            U8(obj + OBJ_STATE + 1) &= ~8;
        else {
            if (!(U8(obj + OBJ_STATE + 1) & 0x10) || !(U8(PLAYER_STATUS) & 0x20)) {
                if (I32(PLAYER) != 18 && !(U8(PLAYER_STATUS) & 0x20) && I32(SHAKE) && (!(U8(PLAYER + 0x80) & 0x1F) || U8(PLAYER + 0x81) & 1)) {
                    U8(obj + OBJ_STATE + 1) |= 0x10;
                    U8(obj + OBJ_STATE + 1) &= ~0x20;
                    I32(PLAYER) = 18;
                    I32(PLAYER + OBJ_SPEED_X) = 0;
                    I32(PLAYER + OBJ_SPEED_Y) = -6;
                    I32(PLAYER + OBJ_Y) -= 12;
                    object_set_frame(PLAYER, X_FRAME_75);
                    U16(X_POSED) = 1;
                    goto L27;
                }
                if (!(U8(obj + OBJ_STATE + 1) & 0x10))
                    goto L27;
                I32(PUSH_Y) = I32(PLAYER + OBJ_SPEED_Y);
                I32(PUSH_X) = 0;
                int32_t hit = ASM(0x035F87 /* layer_render */, PLAYER, 1, 0);
                U16(LAND_HIT) = hit;
                if (!(hit & 4))
                    goto L27;
                if (!(U8(obj + OBJ_STATE + 1) & 0x20)) {
                    I32(PLAYER + OBJ_SPEED_Y) = -4;
                    U8(obj + OBJ_STATE + 1) |= 0x20;
                    goto L27;
                }
            }
            U8(obj + OBJ_STATE + 1) &= ~0x38;
            I32(PLAYER) = 3;
            I32(PLAYER + OBJ_FRAME) = X_FRAMES;
            I32(PLAYER + OBJ_SPEED_X) = 0;
            I32(PLAYER + OBJ_SPEED_Y) = 0;
            U16(X_POSED) = 0;
        }
L27:;
        object_set_frame(PLAYER, I32(PLAYER + OBJ_FRAME));
    }
    if (U8(part1 + OBJ_FLAGS) & 0x80) {
        I32(part1 + OBJ_X) += I32(part1 + OBJ_AIM_X);
        I32(part1 + OBJ_Y) += I32(part1 + OBJ_AIM_Y);
        if (I32(part1 + OBJ_AIM_X) < 0) {
            int32_t check_left2 = I32(obj + OBJ_CHECK_LEFT);
            if (check_left2 + 8 >= I32(part1 + OBJ_X)) {
                I32(part1 + OBJ_X) = check_left2 + 8;
                I32(part1 + OBJ_AIM_X) = 0;
                I32(part1 + OBJ_AIM_Y) = -10;
                goto L28;
            }
        }
        if (!I32(part1 + OBJ_AIM_X) && I32(part1 + OBJ_Y) <= I32(obj + OBJ_CHECK_TOP)) {
            I32(part1 + OBJ_Y) = I32(obj + OBJ_CHECK_TOP);
            I32(part1 + OBJ_AIM_X) = 10;
            I32(part1 + OBJ_AIM_Y) = 0;
        } else if (I32(part1 + OBJ_AIM_X) > 0 && I32(part1 + OBJ_X) >= I32(obj + OBJ_CHECK_RIGHT))
            U16(part1 + OBJ_FLAGS) = 0;
L28:;
        U16(part1 + OBJ_STEPS)++;
        object_set_frame(part1, EFFECT_FRAMES + (((I16(part1 + OBJ_STEPS) >> 1) & 1) + I32(SPRKBOSS_SET) + 18) * FRAME_SIZE);
        object_hurt_player(part1);
    }
    if (U8(part2 + OBJ_FLAGS) & 0x80) {
        I32(part2 + OBJ_X) += I32(part2 + OBJ_AIM_X);
        I32(part2 + OBJ_Y) += I32(part2 + OBJ_AIM_Y);
        if (I32(part2 + OBJ_AIM_X) > 0) {
            int32_t check_right2 = I32(obj + OBJ_CHECK_RIGHT);
            if (check_right2 - 8 <= I32(part2 + OBJ_X)) {
                I32(part2 + OBJ_X) = check_right2 - 8;
                I32(part2 + OBJ_AIM_X) = 0;
                I32(part2 + OBJ_AIM_Y) = -10;
                goto L29;
            }
        }
        if (!I32(part2 + OBJ_AIM_X) && I32(part2 + OBJ_Y) <= I32(obj + OBJ_CHECK_TOP)) {
            I32(part2 + OBJ_Y) = I32(obj + OBJ_CHECK_TOP);
            I32(part2 + OBJ_AIM_X) = -10;
            I32(part2 + OBJ_AIM_Y) = 0;
        } else if (I32(part2 + OBJ_AIM_X) < 0 && I32(part2 + OBJ_X) <= I32(obj + OBJ_CHECK_LEFT))
            U16(part2 + OBJ_FLAGS) = 0;
L29:;
        U16(part2 + OBJ_STEPS)++;
        object_set_frame(part2, EFFECT_FRAMES + (((I16(part2 + OBJ_STEPS) >> 1) & 1) + I32(SPRKBOSS_SET) + 18) * FRAME_SIZE);
        object_hurt_player(part2);
    }
}

/* a rock from the ceiling; what isn't broken becomes the map's */
#define FRAME 0x34
void enemy_72_falling_rocks(uint32_t obj)
{
    uint32_t at = LOCALS(FRAME);
    memset(M + at, 0, FRAME);
    int32_t n7 = 0, expblock_set = 0;
    uint32_t part_n3 = 0;

    int32_t n = obj;
    int32_t n2 = 0;
    for (;;) {
        I32(at + n2) = n;
        if (n2 + 4 == 32)
            break;
        n += OBJ_SIZE;
        n2 += 4;
    }
    I32(PROBE_DX) = -16;
    I32(PROBE_W) = 16;
    if (U8(GAME_FLAGS) & 0x10) {
        int32_t i = 0;
        uint32_t part_ = obj;
        while (i < I32(TYPE_SLOTS + I32(obj + OBJ_TYPE) * 4)) {
            U16(part_ + OBJ_FLAGS) = 0;
            U16(part_ + OBJ_STATE) = 0;
            i++;
            part_ += OBJ_SIZE;
        }
    } else {
        I32(at + 0x20) = 0;
        int32_t n3 = 0;
        for (;;) {
            uint32_t part_n2 = U32(at + n3);
            if (U8(part_n2 + OBJ_FLAGS) & 8 && I16(part_n2 + OBJ_HITS) <= 0) {
                e_rubble_throw(I32(part_n2 + OBJ_X), I32(part_n2 + OBJ_Y));
                part_n3 = U32(at + n3);
            } else {
                uint32_t part_n4 = U32(at + n3);
                if (U8(part_n4 + OBJ_FLAGS) & 8 && U8(part_n4 + OBJ_STATE) & 1) {
                    object_set_frame(part_n4, EFFECT_FRAMES + ((I16(part_n4 + OBJ_STEPS) >> 1) + I32(EXPBLOCK_SET) + 4) * FRAME_SIZE);
                    uint32_t part_n5 = U32(at + n3);
                    U16(part_n5 + OBJ_STEPS)++;
                    if (I16(part_n5 + OBJ_STEPS) <= 5)
                        goto L1;
                    uint32_t part_n6 = U32(at + n3);
                    U8(part_n6 + OBJ_STATE) &= ~1;
                    U16(I32(at + n3) + OBJ_STEPS) = 0;
                    goto L1;
                }
                uint32_t part_n7 = U32(at + n3);
                if (!(U8(part_n7 + OBJ_FLAGS) & 8)) {
                    if (!(!I32(at + 0x20) & !(U8(FRAME_COUNT) & 3)))
                        goto L1;
                    int32_t n4 = I32(obj + OBJ_CHECK_RIGHT) - I32(obj + OBJ_CHECK_LEFT);
                    int32_t random = ASM0(0x072981 /* rand */);
                    int32_t n5 = ((random % n4 & ~0xFFFF) | (uint16_t)(random % n4 & 0xFFF0)) + I32(obj + OBJ_CHECK_LEFT);
                    if (n5 + 8 >= I32(CAMERA_X) - view_left && n5 + 8 <= I32(CAMERA_X) + view_right + 0x13F && !(map_attr_at(n5 + 8, I32(obj + OBJ_CHECK_TOP), 1) & 0x81)) {
                        I32(at + 0x30) = I32(obj + OBJ_CHECK_TOP);
                        for (;;) {
                            int32_t n6 = I32(at + 0x30);
                            if (n6 <= I32(obj + OBJ_SPAWN_Y) || map_attr_at(n5 + 8, n6, 1) & 0x82)
                                break;
                            I32(at + 0x30) -= 16;
                        }
                        I32(I32(at + n3)) = I32(obj + OBJ_TYPE);
                        uint32_t part_n8 = U32(at + n3);
                        U8(part_n8 + OBJ_FLAGS) |= 0xA;
                        uint32_t part_n9 = U32(at + n3);
                        U8(part_n9 + OBJ_STATE) &= ~2;
                        uint32_t part_n10 = U32(at + n3);
                        U8(part_n10 + OBJ_STATE) |= 1;
                        U16(I32(at + n3) + OBJ_WEAPON) = 1;
                        U16(I32(at + n3) + OBJ_HITS) = 1;
                        U16(I32(at + n3) + OBJ_DAMAGE) = 1;
                        I32(I32(at + n3) + OBJ_X) = n5 + 8;
                        I32(I32(at + n3) + OBJ_Y) = I32(at + 0x30) + 16;
                        U8(I32(at + n3) + OBJ_FACING) = 0;
                        I32(I32(at + n3) + OBJ_SPEED_X) = 0;
                        I32(I32(at + n3) + OBJ_SPEED_Y) = 6;
                        object_set_frame(I32(at + n3), EFFECT_FRAMES + (I32(EXPBLOCK_SET) + 4) * FRAME_SIZE);
                        U16(I32(at + n3) + OBJ_STEPS) = 0;
                        I32(SHAKE) = 16;
                        e_sound_play(0x71);
                    }
                    I32(at + 0x20) = 1;
                    goto L1;
                }
                U16(LAND_HIT) = ASM(0x035F87 /* layer_render */, part_n7, 1, 1);
                uint32_t part_n11 = U32(at + n3);
                I32(part_n11 + OBJ_Y) += I32(PUSH_Y);
                uint32_t part_n12 = U32(at + n3);
                if (I32(part_n12 + OBJ_SPEED_Y) >= 4) {
                    if (I32(part_n12 + OBJ_SPEED_Y) < 7) {
                        n7 = EFFECT_FRAMES + (I32(EXPBLOCK_SET) + 7) * FRAME_SIZE;
                        goto L2;
                    }
                    if (I32(part_n12 + OBJ_SPEED_Y) >= 10) {
                        n7 = EFFECT_FRAMES + (I32(EXPBLOCK_SET) + 9) * FRAME_SIZE;
                        goto L2;
                    }
                    expblock_set = I32(EXPBLOCK_SET) + 8;
                } else
                    expblock_set = I32(EXPBLOCK_SET) + 6;
                n7 = EFFECT_FRAMES + expblock_set * FRAME_SIZE;
L2:;
                object_set_frame(part_n12, n7);
                if (U8(LAND_HIT) & 4) {
                    uint32_t part_n13 = U32(at + n3);
                    if (U8(part_n13 + OBJ_STATE) & 2) {
                        U8(part_n13 + OBJ_FLAGS) &= ~0xA;
                        U16(I32(at + n3) + OBJ_STATE) = 0;
                        I32(at + 0x2C) = (uint16_t)map_get_block(I32(obj + OBJ_SPAWN_X), I32(obj + OBJ_SPAWN_Y) - 8, 1);
                        uint32_t part_n14 = U32(at + n3);
                        map_set_block(I32(part_n14 + OBJ_X), I32(part_n14 + OBJ_Y), 1, U16(at + 0x2C));
                    } else {
                        U8(part_n13 + OBJ_STATE) |= 2;
                        I32(I32(at + n3) + OBJ_SPEED_Y) = -4;
                    }
                }
                part_n3 = U32(at + n3);
                if (I32(CAMERA_Y) + 0xC8 >= I32(part_n3 + OBJ_TOP))
                    goto L1;
            }
            U8(part_n3 + OBJ_FLAGS) &= ~0xA;
            U16(I32(at + n3) + OBJ_STATE) = 0;
L1:;
            if (U8(I32(at + n3) + OBJ_FLAGS) & 8) {
                I32(at + 0x2C) = 0;
                I32(at + 0x24) = 0;
                I32(at + 0x28) = n3;
                int32_t n8 = 0;
                while (I32(at + 0x24) < I32(ENEMY_COUNT)) {
                    if (U8(ENEMIES + OBJ_FLAGS + n8) & 2 && I32(ENEMIES + n8) != I32(obj + OBJ_TYPE) && (uint16_t)hitbox_collide(ENEMIES + n8, I32(at + I32(at + 0x28))) != 0) {
                        I32(at + 0x2C) = 1;
                        break;
                    }
                    I32(at + 0x24)++;
                    n8 += OBJ_SIZE;
                }
                if (I32(at + 0x2C) || (uint16_t)hitbox_collide(PLAYER, I32(at + n3)) != 0) {
                    if (!(U8(UPGRADES) & 1))
                        object_hurt_player(I32(at + n3));
                    uint32_t part_n15 = U32(at + n3);
                    e_rubble_throw(I32(part_n15 + OBJ_X), I32(part_n15 + OBJ_Y));
                    uint32_t part_n16 = U32(at + n3);
                    U8(part_n16 + OBJ_FLAGS) &= ~0xA;
                    U16(I32(at + n3) + OBJ_STATE) = 0;
                }
            }
            if (n3 + 4 == 32)
                { FREE(FRAME); return; }
            n3 += 4;
        }
    }
    FREE(FRAME);
}
#undef FRAME

/* the doors in Sigma's stages; some wait for the boss */
void enemy_73_sigma_door(uint32_t obj)
{
    uint32_t part1 = obj + OBJ_SIZE;
    int32_t n3 = 0, check_left = 0, got5 = 0;

    if (U8(obj + OBJ_FLAGS) & 0x80) {
        e_anim_run(SIGMA_DOOR_SCRIPT, obj);
        int32_t anim_cmd = U16(ANIM_CMD) - 1;
        if ((uint16_t)anim_cmd <= 13) {
            switch ((uint16_t)anim_cmd) {
            case 0:
                if ((uint16_t)hitbox_collide(PLAYER, obj) != 0) {
                    U16(CAMERA_FREE) = 0;
                    U16(obj + OBJ_STEPS) = 0;
                    I32(obj + OBJ_ANIM_STEP)++;
                    I32(PLAYER) = 13;
                    U8(GAME_FLAGS) |= 8;
                } else {
                    int32_t n = U8(obj + OBJ_STATE + 1);
                    if (n & 0x20)
                        I32(obj + OBJ_ANIM_STEP)++;
                }
                break;
            case 1:
                if (U8(obj + OBJ_STATE + 1) & 0x20) {
                    U8(obj + OBJ_STATE + 1) &= ~0x60;
                    U8(obj + OBJ_STATE + 1) |= 0x40;
                } else
                    I32(I32(STAGE_SCROLL) + 0x18) = I32(obj + OBJ_SPAWN_X) + 8;
                break;
            case 2:
                if (!(U8(obj + OBJ_STATE + 1) & 0x20))
                    I32(I32(STAGE_SCROLL) + 0x1C) = I32(obj + OBJ_SPAWN_X) + 0x148;
                break;
            case 3:
                if (!(U8(obj + OBJ_STATE + 1) & 0x20)) {
                    U16(CAMERA_SLIDING) = 1;
                    I32(CAMERA_TARGET_X) = I32(obj + OBJ_SPAWN_X) + 8;
                    I32(PLAYER) = 19;
                }
                break;
            case 4:
                if (U16(CAMERA_SLIDING) && !(U8(obj + OBJ_STATE + 1) & 0x20)) {
                    U16(obj + OBJ_STEPS)++;
                    if (U8(obj + OBJ_STEPS) & 3) {
                        I32(PLAYER + OBJ_X)++;
                        object_set_frame(PLAYER, I32(PLAYER + OBJ_FRAME));
                    }
                } else
                    I32(obj + OBJ_ANIM_STEP)++;
                break;
            case 5:
                if (U8(obj + OBJ_STATE + 1) & 0x40) {
                    int32_t n2 = U8(obj + OBJ_STATE + 1);
                    if (n2 & 0x80)
                        I32(obj + OBJ_ANIM_STEP)++;
                } else {
                    I32(obj + OBJ_X) += 16;
                    object_set_frame(obj, U32(obj + OBJ_FRAME));
                    I32(part1 + OBJ_X) += 16;
                    object_set_frame(part1, U32(part1 + OBJ_FRAME));
                    if (U8(GAME_FLAGS) & 4)
                        n3 = 62;
                    else
                        n3 = 61;
                    e_sound_play(n3);
                    I32(obj + OBJ_ANIM_STEP)++;
                }
                break;
            case 6:
                if (U8(obj + OBJ_STATE + 1) & 0x80) {
                    U16(obj + OBJ_FLAGS) = 0;
                    U8(obj + OBJ_FLAGS) |= 0x48;
                    U16(obj + OBJ_STATE) = 0;
                    U8(obj + OBJ_STATE + 1) |= 0x40;
                } else {
                    for (int32_t i = 0; (uint16_t)i < I32(TYPE_SLOTS + I32(obj + OBJ_TYPE) * 4); i++) {
                        U16(obj + (uint16_t)i * OBJ_SIZE + OBJ_FLAGS) = 0;
                        U16(obj + (uint16_t)i * OBJ_SIZE + OBJ_STATE) = 0;
                    }
                    if (U8(obj + OBJ_SPAWN_FACING) & 0x80) {
                        I32(I32(STAGE_SCROLL) + 0x1C) = I32(ROOM_RIGHT);
                        U16(CAMERA_FREE) = 1;
                    }
                    I32(PLAYER) = 3;
                    I32(GAME_FLAGS) &= 0xFFF7;
                }
                break;
            case 7:
                check_left = I32(obj + OBJ_CHECK_LEFT);
                map_copy_area(check_left, I32(obj + OBJ_CHECK_TOP), 2, 3, I32(obj + OBJ_SPAWN_X) - 8, I32(obj + OBJ_SPAWN_Y) - 16, 1);
                break;
            case 8:
                check_left = I32(obj + OBJ_CHECK_RIGHT) + 1;
                map_copy_area(check_left, I32(obj + OBJ_CHECK_TOP), 2, 3, I32(obj + OBJ_SPAWN_X) - 8, I32(obj + OBJ_SPAWN_Y) - 16, 1);
                break;
            case 9:
                U8(obj + OBJ_FLAGS) |= 8;
                break;
            case 10:
                U8(obj + OBJ_FLAGS) &= ~8;
                break;
            case 11:
                U8(part1 + OBJ_FLAGS) |= 8;
                break;
            case 12:
                U8(part1 + OBJ_FLAGS) &= ~8;
                break;
            case 13:
                e_sound_play(61);
                break;
            }
        }
    } else if ((I32(CAMERA_X) - view_left - 32 <= I32(obj + OBJ_SPAWN_X) && I32(CAMERA_X) + view_right + 0x15F >= I32(obj + OBJ_SPAWN_X) && I32(CAMERA_Y) - 32 <= I32(obj + OBJ_SPAWN_Y) && I32(CAMERA_Y) + 0xE7 >= I32(obj + OBJ_SPAWN_Y)) || U8(obj + OBJ_STATE + 1) & 0x40) {
        int32_t type = I32(obj + OBJ_TYPE);
        I32(PALETTE_TYPE) = type;
        palette_set_band(U16(TYPE_BANDS + type * 4), U16(TYPE_BANDS + 2 + type * 4));
        object_reset(obj, obj, 0x73, EFFECT_FRAMES + I32(BOSSDOOR_SET) * FRAME_SIZE, 0);
        U16(obj + OBJ_STEPS) = 0;
        I32(obj + OBJ_X) = I32(obj + OBJ_SPAWN_X) - 8;
        I32(obj + OBJ_Y) = I32(obj + OBJ_SPAWN_Y) - 16;
        U8(obj + OBJ_FACING) = 0;
        object_set_frame(obj, U32(obj + OBJ_FRAME));
        object_spawn_at(part1, obj, 0, 0, EFFECT_FRAMES + (I32(BOSSDOOR_SET) + 3) * FRAME_SIZE);
        U8(obj + OBJ_FLAGS) |= 0x88;
        U16(obj + OBJ_STATE) = 0;
    }
}

/* the first talk with Zero in Sigma's fortress */
void enemy_74_zero_leaves(uint32_t obj)
{
    uint32_t part1 = obj + OBJ_SIZE;
    uint32_t part2 = obj + 2 * OBJ_SIZE;
    int32_t zero_set = 0, new2 = 0;

    if (U8(part1 + OBJ_FLAGS) & 0x80) {
        if (U8(part1 + OBJ_STATE) & 2) {
            I32(part1 + OBJ_X) += 8;
            object_set_frame(part1, EFFECT_FRAMES + (I32(ZERO_SET) + 13) * FRAME_SIZE);
            if (I32(CAMERA_X) + view_right + 0x170 >= I32(part1 + OBJ_X)) {
                U16(part1 + OBJ_STEPS)++;
                int32_t n = EFFECT_FRAMES + (I32(ZERO_SET) + 29) * FRAME_SIZE;
                if (U8(part1 + OBJ_STEPS) & 2) {
                    U8(part2 + OBJ_FLAGS) &= ~8;
                    object_spawn_at(part2, part1, 0, 0, n);
                    U8(obj + OBJ_FLAGS) |= 8;
                    zero_set = I32(ZERO_SET) + 27;
                    object_spawn_at(obj, part1, 0, 0, EFFECT_FRAMES + zero_set * FRAME_SIZE);
                } else {
                    U8(part2 + OBJ_FLAGS) |= 8;
                    object_spawn_at(part2, part1, 0, 0, n);
                    U8(obj + OBJ_FLAGS) |= 8;
                    zero_set = I32(ZERO_SET) + 28;
                    object_spawn_at(obj, part1, 0, 0, EFFECT_FRAMES + zero_set * FRAME_SIZE);
                }
            } else {
                U16(obj + OBJ_FLAGS) = 0;
                U8(part1 + OBJ_FLAGS) &= ~8;
                U8(part1 + OBJ_STATE) &= ~2;
                U8(obj + OBJ_FLAGS) &= ~8;
                U8(part2 + OBJ_FLAGS) &= ~8;
                U8(STAGES_DONE_HIGH) |= 0x20;
                I32(PLAYER) = 3;
            }
        } else {
            e_anim_run(ZERO_LEAVES_SCRIPT, obj);
            int32_t anim_cmd = U16(ANIM_CMD);
            switch ((uint16_t)anim_cmd) {
            case 0:
                break;
            case 1:
                I32(PUSH_Y) = 16;
                U16(LAND_HIT) = ASM(0x035F87 /* layer_render */, part1, 1, 0);
                I32(part1 + OBJ_Y) += I32(PUSH_Y);
                object_set_frame(part1, EFFECT_FRAMES + I32(ZERO_SET) * FRAME_SIZE);
                if (I32(PLAYER) == 3)
                    I32(PLAYER) = 18;
                if (U8(LAND_HIT) & 4) {
                    object_set_frame(part1, EFFECT_FRAMES + ((I16(part1 + OBJ_STEPS) >> 1) + I32(ZERO_SET)) * FRAME_SIZE);
                    if (I16(part1 + OBJ_STEPS) < 7)
                        U16(part1 + OBJ_STEPS)++;
                    if (U16(part1 + OBJ_STEPS) == 7 && I32(PLAYER) == 18) {
                        I32(obj + OBJ_ANIM_STEP)++;
                        object_set_frame(part1, EFFECT_FRAMES + (I32(ZERO_SET) + 4) * FRAME_SIZE);
                    }
                }
                break;
            case 2: {
                uint32_t said = ASM(0x015248 /* dialog_run */, I16(ANIM_PART), U16(ANIM_FRAME));
                if ((said >> 8) & 0x40)
                    object_set_frame(part1, EFFECT_FRAMES + ((said & 0x3FFF) + I32(ZERO_SET) + 4) * FRAME_SIZE);
                if ((said >> 8) & 0x80) {
                    U16(part1 + OBJ_STEPS) = 0;
                    I32(obj + OBJ_ANIM_STEP)++;
                }
                break;
            }
            case 3:
                U8(part1 + OBJ_STATE) |= 2;
                U8(part1 + OBJ_FACING) = 0;
                e_sound_play(24);
                break;
            }
        }
    } else if (I32(PLAYER) == 2 && !(U8(STAGES_DONE_HIGH) & 0x20)) {
        int32_t type = I32(obj + OBJ_TYPE);
        I32(PALETTE_TYPE) = type;
        palette_set_band(U16(TYPE_BANDS + type * 4), U16(TYPE_BANDS + 2 + type * 4));
        object_reset(part1, obj, 0x74, EFFECT_FRAMES + I32(ZERO_SET) * FRAME_SIZE, 0);
        U8(part1 + OBJ_FLAGS) |= 0x88;
        U16(part1 + OBJ_STATE) = 0;
    }
}

/* Vile talks and runs off, Zero goes after him */
void enemy_75_vile_runs(uint32_t obj)
{
    uint32_t part1 = obj + OBJ_SIZE;
    uint32_t part2 = obj + 2 * OBJ_SIZE;
    uint32_t part3 = obj + 3 * OBJ_SIZE;
    uint32_t part4 = obj + 4 * OBJ_SIZE;
    uint32_t part5 = obj + 5 * OBJ_SIZE;
    int32_t n = 0, new2 = 0, n2 = 0, n3 = 0;

    if (U8(part1 + OBJ_FLAGS) & 0x80) {
        if (U8(part1 + OBJ_STATE) & 1) {
            I32(part1 + OBJ_X) += 8;
            object_set_frame(part1, EFFECT_FRAMES + (I32(VILE_SET) + (I16(part1 + OBJ_STEPS) >> 2) + 1) * FRAME_SIZE);
            if (I16(part1 + OBJ_STEPS) < 4)
                U16(part1 + OBJ_STEPS)++;
            if (I32(CAMERA_X) + view_right + 0x170 < I32(part1 + OBJ_X)) {
                U8(part1 + OBJ_STATE) &= ~1;
                U8(part1 + OBJ_FLAGS) &= ~8;
            }
        } else if (U8(part1 + OBJ_STATE) & 2) {
            I32(part3 + OBJ_X) += 8;
            object_set_frame(part3, EFFECT_FRAMES + (I32(ZERO_SET) + 13) * FRAME_SIZE);
            if (I32(CAMERA_X) + view_right + 0x170 >= I32(part3 + OBJ_X)) {
                U16(part3 + OBJ_STEPS)++;
                if (U8(part3 + OBJ_STEPS) & 2) {
                    U8(part4 + OBJ_FLAGS) &= ~8;
                    object_spawn_at(part4, part3, 0, 0, EFFECT_FRAMES + (I32(ZERO_SET) + 29) * FRAME_SIZE);
                    U8(part2 + OBJ_FLAGS) |= 8;
                    n = EFFECT_FRAMES + (I32(ZERO_SET) + 27) * FRAME_SIZE;
                    object_spawn_at(part2, part3, 0, 0, n);
                } else {
                    U8(part4 + OBJ_FLAGS) |= 8;
                    object_spawn_at(part4, part3, 0, 0, EFFECT_FRAMES + (I32(ZERO_SET) + 29) * FRAME_SIZE);
                    U8(part2 + OBJ_FLAGS) |= 8;
                    n = EFFECT_FRAMES + (I32(ZERO_SET) + 28) * FRAME_SIZE;
                    object_spawn_at(part2, part3, 0, 0, n);
                }
            } else {
                U8(part1 + OBJ_STATE) &= ~2;
                U8(part3 + OBJ_FLAGS) &= ~8;
                U8(part2 + OBJ_FLAGS) &= ~8;
                U8(part4 + OBJ_FLAGS) &= ~8;
                I32(PLAYER) = 3;
            }
        } else if (U8(part1 + OBJ_STATE) & 4) {
            U16(part1 + OBJ_STEPS)++;
            if (U16(part1 + OBJ_STEPS) != 10) {
                if (U16(part1 + OBJ_STEPS) != 40) {
                    if (U16(part1 + OBJ_STEPS) != 50) {
                        if (U16(part1 + OBJ_STEPS) != 70) {
                            if (U16(part1 + OBJ_STEPS) == 90) {
                                e_sound_play(37);
                                I32(PLAYER) = 3;
                                return;
                            }
                            if (U16(part1 + OBJ_STEPS) != 0x6E) {
                                if (U16(part1 + OBJ_STEPS) == 0x78) {
                                    n2 = 58;
                                    goto L1;
                                }
                                if (U16(part1 + OBJ_STEPS) != 0x82) {
                                    if (I16(part1 + OBJ_STEPS) <= 0x8C)
                                        return;
                                    e_sound_play(14);
                                    U16(obj + OBJ_FLAGS) = 0;
                                    return;
                                }
                            }
                            n2 = 57;
                        } else
                            n2 = 59;
                    } else
                        n2 = 37;
                } else
                    n2 = 2;
            } else
                n2 = 20;
L1:;
            e_sound_play(n2);
        } else {
            e_anim_run(VILE_RUNS_SCRIPT, obj);
            int32_t anim_cmd = U16(ANIM_CMD) - 1;
            if ((uint16_t)anim_cmd <= 8) {
                switch ((uint16_t)anim_cmd) {
                case 0:
                    I32(PUSH_Y) = 6;
                    U16(LAND_HIT) = ASM(0x035F87 /* layer_render */, part1, 1, 0);
                    I32(part1 + OBJ_Y) += I32(PUSH_Y);
                    object_set_frame(part1, EFFECT_FRAMES + (I32(VILE_SET) + 3) * FRAME_SIZE);
                    object_spawn_at(obj, part1, 0, 0, EFFECT_FRAMES + (I32(VILE_SET) + 9) * FRAME_SIZE);
                    U16(part1 + OBJ_STEPS)++;
                    if (U8(part1 + OBJ_STEPS) & 2)
                        U8(obj + OBJ_FLAGS) |= 8;
                    else
                        U8(obj + OBJ_FLAGS) &= ~8;
                    if (I32(PLAYER) == 3)
                        I32(PLAYER) = 18;
                    if (!(U8(LAND_HIT) & 4))
                        return;
                    U8(obj + OBJ_FLAGS) &= ~8;
                    object_set_frame(part1, EFFECT_FRAMES + I32(VILE_SET) * FRAME_SIZE);
                    I32(obj + OBJ_ANIM_STEP)++;
                    return;
                case 1:
                    if (U16(part3 + OBJ_STEPS)) {
                        e_sound_play(28);
                        U16(part3 + OBJ_STEPS)++;
                    }
                    I32(PUSH_Y) = 16;
                    U16(LAND_HIT) = ASM(0x035F87 /* layer_render */, part3, 1, 0);
                    I32(part3 + OBJ_Y) += I32(PUSH_Y);
                    U8(part3 + OBJ_FLAGS) |= 8;
                    object_set_frame(part3, EFFECT_FRAMES + I32(ZERO_SET) * FRAME_SIZE);
                    if (!(U8(LAND_HIT) & 4))
                        return;
                    object_set_frame(part3, EFFECT_FRAMES + ((I16(part3 + OBJ_STEPS) >> 1) + I32(ZERO_SET)) * FRAME_SIZE);
                    U16(part3 + OBJ_STEPS)++;
                    if (I16(part3 + OBJ_STEPS) <= 7)
                        return;
                    I32(obj + OBJ_ANIM_STEP)++;
                    obj += 0x23D;
                    n3 = EFFECT_FRAMES + (I32(ZERO_SET) + 4) * FRAME_SIZE;
                    break;
                case 2: {
                    uint32_t said = ASM(0x015248 /* dialog_run */, I16(ANIM_PART), U16(ANIM_FRAME));
                    if ((said >> 8) & 0x40)
                        object_set_frame(part3, EFFECT_FRAMES + ((said & 0x3FFF) + I32(ZERO_SET) + 4) * FRAME_SIZE);
                    if (!((said >> 8) & 0x80))
                        return;
                    U16(part3 + OBJ_STEPS) = 0;
                    I32(obj + OBJ_ANIM_STEP)++;
                    return;
                }
                case 3:
                    U8(part5 + OBJ_STATE + 1) |= 0x20;
                    return;
                case 4:
                    if (U8(part5 + OBJ_STATE + 1) & 0x20)
                        return;
                    I32(obj + OBJ_ANIM_STEP)++;
                    return;
                case 5:
                    U8(part1 + OBJ_STATE) |= 1;
                    U8(part1 + OBJ_FACING) = 0;
                    U16(part1 + OBJ_STEPS) = 0;
                    obj += OBJ_SIZE;
                    n3 = EFFECT_FRAMES + (I32(VILE_SET) + 1) * FRAME_SIZE;
                    break;
                case 6:
                    U8(part1 + OBJ_STATE) |= 2;
                    U8(part3 + OBJ_FACING) = 0;
                    return;
                case 7:
                    U8(part5 + OBJ_STATE + 1) |= 0x80;
                    return;
                case 8:
                    if (I32(PLAYER) != 3 || I32(PLAYER + OBJ_X) <= I32(obj + OBJ_CHECK_RIGHT))
                        return;
                    U8(part1 + OBJ_STATE) |= 4;
                    U16(part1 + OBJ_STEPS) = 0;
                    I32(PLAYER) = 18;
                    e_music_set_volume(0, 0x1F4);
                    return;
                }
                object_set_frame(obj, n3);
            }
        }
    } else if (!(U8(STAGES_DONE_HIGH) & 0x40)) {
        int32_t player_x = I32(PLAYER + OBJ_X);
        if (player_x >= I32(obj + OBJ_CHECK_LEFT) && player_x <= I32(obj + OBJ_CHECK_RIGHT)) {
            int32_t player_y = I32(PLAYER + OBJ_Y);
            if (player_y >= I32(obj + OBJ_CHECK_TOP) && player_y <= I32(obj + OBJ_CHECK_BOTTOM) && I32(PLAYER) == 3 && !(U8(PLAYER + 0x81) & 0xE)) {
                I32(PALETTE_TYPE) = I32(obj + OBJ_TYPE);
                palette_set_band(U16(TYPE_BANDS + I32(PALETTE_TYPE) * 4), U16(TYPE_BANDS + 2 + I32(PALETTE_TYPE) * 4));
                palette_set_band(U16(TYPE_BANDS + I32(PALETTE_TYPE) * 4) + 1, U16(TYPE_BANDS + 2 + I32(PALETTE_TYPE) * 4) - 1);
                U8(part1 + OBJ_FLAGS) |= 0x88;
                U16(part1 + OBJ_STATE) = 0;
                U16(part1 + OBJ_STEPS) = 0;
                I32(part1 + OBJ_X) = I32(obj + OBJ_SPAWN_X) - 48;
                I32(part1 + OBJ_Y) = I32(obj + OBJ_CHECK_TOP);
                U8(part1 + OBJ_FACING) = 0x80;
                object_set_frame(part1, EFFECT_FRAMES + (I32(VILE_SET) + 3) * FRAME_SIZE);
                U8(obj + OBJ_FLAGS) &= ~8;
                U16(part3 + OBJ_FLAGS) = 0;
                I32(part3 + OBJ_SPEED_X) = 0;
                I32(part3 + OBJ_SPEED_Y) = 0;
                U16(part3 + OBJ_STEPS) = 0;
                I32(part3 + OBJ_X) = I32(obj + OBJ_SPAWN_X) - 0x80;
                I32(part3 + OBJ_Y) = I32(obj + OBJ_CHECK_TOP);
                U8(part3 + OBJ_FACING) = 0;
                object_set_frame(part3, EFFECT_FRAMES + I32(ZERO_SET) * FRAME_SIZE);
                U16(part2 + OBJ_FLAGS) = 0;
                U16(part4 + OBJ_FLAGS) = 0;
                U8(PLAYER + OBJ_FACING) = 0;
            }
        }
    }
}

/* the charging sound, on and on */
void vile_sound_next(uint32_t a)
{
    if (U16(SOUND_EFFECTS_ON) && I32(VILE_SAMPLE) < 8)
        e_sound_replay(a, 21, 0x6A64B);
    else
        I32(VILE_SAMPLE) = 8;
}

/* throws a piece: speed x, y, frame */
void vile_piece(uint32_t a, uint32_t b, uint32_t c)
{
    I32(SPAWNER + OBJ_FRAME) = c;
    I32(SPAWNER + OBJ_AIM_X) = a;
    I32(SPAWNER + OBJ_AIM_Y) = b;
    object_spawn(SPAWNER, 40);
}

/* the field that held X flies off in pieces */
void vile_field_bursts(uint32_t a, uint32_t b)
{
    I32(SPAWNER + OBJ_FRAME) = EFFECT_FRAMES + (I32(VILE_SET) + 12) * FRAME_SIZE;
    I32(SPAWNER + OBJ_X) = I32(PLAYER + OBJ_X);
    I32(SPAWNER + OBJ_Y) = I32(PLAYER + OBJ_Y);
    I32(SPAWNER + OBJ_AIM_X) = a;
    I32(SPAWNER + OBJ_AIM_Y) = b;
    object_spawn(SPAWNER, 94);
}

/* the fight with Vile: first in his ride armor, then on foot */
void enemy_76_vile(uint32_t obj)
{
    uint32_t part1 = obj + OBJ_SIZE;
    uint32_t part2 = obj + 2 * OBJ_SIZE;
    uint32_t part3 = obj + 3 * OBJ_SIZE;
    uint32_t part4 = obj + 4 * OBJ_SIZE;
    uint32_t part5 = obj + 5 * OBJ_SIZE;
    uint32_t part6 = obj + 6 * OBJ_SIZE;
    uint32_t part7 = obj + 7 * OBJ_SIZE;
    int32_t n2 = 0, right = 0, n3 = 0, aim_x = 0, n4 = 0, aim_x2 = 0, n5 = 0, n6 = 0, zero_set = 0;
    int32_t player_distance = 0, n8 = 0, n9 = 0, n12 = 0, zero_set2 = 0, zero_set3 = 0, player_distance2 = 0;
    int32_t n13 = 0, n15 = 0, n16 = 0, player_x = 0, n18 = 0, player_x2 = 0, n19 = 0, n21 = 0;
    int32_t vile_set = 0, n22 = 0, right2 = 0, y = 0, n23 = 0, n25 = 0, vile_set2 = 0, vile_set3 = 0;
    uint32_t palette_type3 = 0, part_ = 0;

    I32(PUSH_X) = 0;
    I32(PUSH_Y) = 0;
    if (!(U8(part3 + OBJ_FLAGS) & 0x80) && !(U8(part1 + OBJ_FLAGS) & 0x80)) {
        if (!(U8(STAGES_DONE_HIGH) & 0x80) && I32(obj + OBJ_CHECK_LEFT) + 24 <= I32(PLAYER + OBJ_X) && I32(PLAYER + OBJ_X) <= I32(obj + OBJ_CHECK_RIGHT)) {
            int32_t player_y = I32(PLAYER + OBJ_Y);
            if (player_y >= I32(obj + OBJ_CHECK_TOP) && player_y <= I32(obj + OBJ_CHECK_BOTTOM)) {
                int32_t type = I32(obj + OBJ_TYPE);
                I32(PALETTE_TYPE) = type;
                palette_set_band(U16(TYPE_BANDS + type * 4), U16(TYPE_BANDS + 2 + type * 4));
                int32_t palette_type = I32(PALETTE_TYPE);
                palette_set_band(U16(TYPE_BANDS + palette_type * 4) + 1, U16(TYPE_BANDS + 2 + palette_type * 4) - 1);
                int32_t palette_type2 = I32(PALETTE_TYPE);
                palette_set_band(U16(TYPE_BANDS + palette_type2 * 4) - 1, U16(TYPE_BANDS + 2 + palette_type2 * 4) + 2);
                if (U8(STAGES_DONE_HIGH) & 0x40) {
                    U8(part3 + OBJ_FLAGS) &= ~0x80;
                    U8(part3 + OBJ_STATE) &= ~0x20;
                    object_reset(part1, obj, 0x76, EFFECT_FRAMES + I32(VILE_SET) * FRAME_SIZE, 33);
                    U8(part1 + OBJ_FLAGS) |= 0x8A;
                    U16(part1 + OBJ_STATE) = 0;
                    U16(part1 + OBJ_STATE) |= 0x8001;
                    U16(part1 + OBJ_WEAPON) = 3;
                    U16(part1 + OBJ_DAMAGE) = 8;
                    U8(part1 + OBJ_FACING) = 0x80;
                    goto L1;
                }
                U16(part3 + OBJ_FLAGS) = 0;
                U8(part3 + OBJ_FLAGS) |= 0x88;
                U16(part3 + OBJ_STATE) = 0;
                U8(part3 + OBJ_STATE) |= 0x20;
                I32(part3 + OBJ_AIM_X) = 0;
                object_reset(part3, obj, I32(obj + OBJ_TYPE), EFFECT_FRAMES + (I32(RB_BSS01_SET) + 3) * FRAME_SIZE, 0);
                U8(part5 + OBJ_FLAGS) |= 0x8A;
                U16(part5 + OBJ_WEAPON) = 3;
                U16(part5 + OBJ_DAMAGE) = 6;
                object_reset(part5, obj, I32(obj + OBJ_TYPE), EFFECT_FRAMES + I32(RB_BSS01_SET) * FRAME_SIZE, 64);
                I32(part4 + OBJ_TYPE) = I32(obj + OBJ_TYPE);
                U8(part4 + OBJ_FLAGS) |= 0x8A;
                U16(part4 + OBJ_WEAPON) = 3;
                object_reset(part4, obj, I32(obj + OBJ_TYPE), EFFECT_FRAMES + (I32(RB_BSS01_SET) + 10) * FRAME_SIZE, 64);
                U16(part6 + OBJ_FLAGS) |= 0x4088;
                U16(part6 + OBJ_DAMAGE) = 6;
                object_reset(part6, obj, I32(obj + OBJ_TYPE), EFFECT_FRAMES + (I32(RB_BSS01_SET) + 15) * FRAME_SIZE, 0);
                vile_seat2(part3);
                U8(part1 + OBJ_FLAGS) |= 8;
                U32(part1 + OBJ_FRAME) = EFFECT_FRAMES + (I32(ZERO_SET) + 37) * FRAME_SIZE;
                I32(part1 + OBJ_X) = I32(obj + OBJ_SPAWN_X) + 64;
                I32(part1 + OBJ_Y) = I32(obj + OBJ_SPAWN_Y) - I32(U32(part1 + OBJ_FRAME) + 0xC);
                U8(part1 + OBJ_FACING) = 0x80;
                object_set_frame(part1, U32(part1 + OBJ_FRAME));
                U8(part2 + OBJ_FLAGS) |= 8;
                I32(part2 + OBJ_X) = I32(part1 + OBJ_BOXES + 0x4);
                I32(part2 + OBJ_Y) = I32(part1 + OBJ_Y);
                U8(part2 + OBJ_FACING) = 0;
                object_set_frame(part2, EFFECT_FRAMES + (I32(ZERO_SET) + 38) * FRAME_SIZE);
                U16(part2 + OBJ_STEPS) = 0;
                U8(obj + OBJ_FLAGS) |= 8;
                U32(obj + OBJ_FRAME) = EFFECT_FRAMES + (I32(ZERO_SET) + 7) * FRAME_SIZE;
                I32(obj + OBJ_X) = I32(part1 + OBJ_X);
                I32(obj + OBJ_Y) = I32(part1 + OBJ_TOP) - I32(U32(obj + OBJ_FRAME) + 0xC);
                U8(obj + OBJ_FACING) = 0x80;
                object_set_frame(obj, U32(obj + OBJ_FRAME));
                goto L1;
            }
        }
        if (U8(STAGES_DONE_HIGH) & 0x80 && I32(STAGE_PART) <= 1 && I32(obj + OBJ_CHECK_LEFT) + 24 <= I32(PLAYER + OBJ_X) && I32(PLAYER + OBJ_X) <= I32(obj + OBJ_CHECK_RIGHT)) {
            int32_t player_y2 = I32(PLAYER + OBJ_Y);
            if (player_y2 >= I32(obj + OBJ_CHECK_TOP) && player_y2 <= I32(obj + OBJ_CHECK_BOTTOM)) {
                I32(STAGE_PART) = 1;
                I32(SPRITES_LOADED) = ASM0(I32(STAGE_LOAD_BOSS + I32(STAGE) * 4));
            }
        }
L1:;
        U16(VILE_CHARGING) = 0;
    } else {
        if (U8(part3 + OBJ_STATE) & 0x20) {
            object_save_box(part3);
            object_save_box(part4);
            object_save_box(part5);
            object_save_box(part6);
            if (U8(part3 + OBJ_STATE) & 0x40) {
                if (!(U8(part3 + OBJ_STATE) & 6)) {
                    U8(part3 + OBJ_STATE) |= 2;
                    I32(part3 + OBJ_AIM_Y) = -8;
                    U16(part3 + OBJ_TIMER) = 5;
                }
                int32_t timer = U16(part3 + OBJ_TIMER);
                U16(part3 + OBJ_TIMER) = timer - 1;
                if ((uint16_t)timer == 0) {
                    U8(part3 + OBJ_STATE) &= ~0x40;
                    U8(part7 + OBJ_FLAGS) &= ~8;
                }
            }
            if (U8(part3 + 0x80) & 0x40) {
                int32_t steps = U16(part3 + OBJ_STEPS);
                I32(PALETTE_TYPE) = (int16_t)steps + (int16_t)steps * 2;
                int32_t n = ((int16_t)steps + (int16_t)steps * 2) << 2;
                U16(part3 + OBJ_STEPS) = steps + 1;
                if (I32(VILE_PUNCH + n) < 0) {
                    U8(part3 + 0x80) &= ~0x40;
                    U16(part3 + OBJ_STEPS) = 0;
                } else {
                    object_set_frame(part3, EFFECT_FRAMES + (I32(RB_BSS01_SET) + I32(VILE_PUNCH + n)) * FRAME_SIZE);
                    object_set_frame(part5, EFFECT_FRAMES + (I32(RB_BSS01_SET) + I32(VILE_PUNCH_BODY + I32(PALETTE_TYPE) * 4)) * FRAME_SIZE);
                    object_set_frame(part6, EFFECT_FRAMES + (I32(RB_BSS01_SET) + I32(VILE_PUNCH_ARM + I32(PALETTE_TYPE) * 4)) * FRAME_SIZE);
                }
                object_hurt_player(part6);
            }
            if (!(U8(part3 + 0x81) & 1)) {
                if (!(U8(part3 + OBJ_STATE + 1) & 2)) {
                    if (U8(part3 + OBJ_STATE + 1) & 4) {
                        if (U8(part3 + OBJ_FACING) & 0x80)
                            n2 = -8;
                        else
                            n2 = 8;
                        I32(PUSH_X) = n2;
                        I32(PUSH_Y) = 0;
                        U16(LAND_HIT) = ASM(0x035F87 /* layer_render */, part4, 1, 0);
                        I32(part4 + OBJ_X) += I32(PUSH_X);
                        object_set_frame(part4, U32(part4 + OBJ_FRAME));
                        vile_seat2(part3);
                        if (!(U8(part3 + OBJ_TIMER) & 3)) {
                            if (U8(part5 + OBJ_FACING) & 0x80)
                                right = I32(part5 + OBJ_RIGHT);
                            else
                                right = I32(part5 + OBJ_LEFT);
                            I32(SPAWNER + OBJ_X) = right;
                            I32(SPAWNER + OBJ_Y) = I32(part5 + OBJ_BOTTOM);
                            U8(SPAWNER + OBJ_FACING) = U8(part5 + OBJ_FACING);
                            I32(SPAWNER + OBJ_AIM_X) = 0;
                            I32(SPAWNER + OBJ_AIM_Y) = 0;
                            object_spawn(SPAWNER, 4);
                        }
                        int32_t timer2 = U16(part3 + OBJ_TIMER);
                        U16(part3 + OBJ_TIMER) = timer2 - 1;
                        if ((uint16_t)timer2 != 0 && !(U8(LAND_HIT) & 0x18)) {
                            palette_type3 = part1;
                            goto L2;
                        }
                        U8(part3 + OBJ_STATE + 1) &= ~0xC;
                        U8(part3 + OBJ_STATE + 1) |= 8;
                        U16(part3 + OBJ_TIMER) = 0;
                        palette_type3 = part1;
                        goto L2;
                    }
                    if (U8(part3 + OBJ_STATE + 1) & 8) {
                        int32_t steps2 = U16(part4 + OBJ_STEPS);
                        I32(PALETTE_TYPE) = (int16_t)steps2;
                        U16(part4 + OBJ_STEPS)++;
                        if (I32(VILE_RISE + (int16_t)steps2 * 4) < 0) {
                            U8(part3 + OBJ_STATE + 1) &= ~8;
                            goto L3;
                        }
                        n3 = I32(RB_BSS01_SET) + I32(VILE_RISE + (int16_t)steps2 * 4);
                    } else {
                        if (U8(part3 + OBJ_STATE) & 2) {
                            if (U8(part3 + OBJ_FACING) & 0x80)
                                aim_x = -I32(part3 + OBJ_AIM_X);
                            else
                                aim_x = I32(part3 + OBJ_AIM_X);
                            I32(PUSH_X) = aim_x;
                            I32(PUSH_Y) = I32(part3 + OBJ_AIM_Y);
                            ASM(0x035F87 /* layer_render */, part4, 1, 3);
                            I32(part4 + OBJ_X) += I32(PUSH_X);
                            I32(part4 + OBJ_Y) += I32(PUSH_Y);
                            object_set_frame(part4, EFFECT_FRAMES + (I32(RB_BSS01_SET) + 9) * FRAME_SIZE);
                            vile_seat2(part3);
                            U8(part3 + OBJ_FLAGS2) &= ~4;
                            U8(part3 + OBJ_STATE) &= ~6;
                            U8(part3 + OBJ_STATE) |= 4;
                            n4 = 56;
                            palette_type3 = part1;
                            goto L4;
                        }
                        if (U8(part3 + OBJ_STATE) & 4) {
                            if (U8(part3 + OBJ_FACING) & 0x80)
                                aim_x2 = -I32(part3 + OBJ_AIM_X);
                            else
                                aim_x2 = I32(part3 + OBJ_AIM_X);
                            I32(PUSH_X) = aim_x2;
                            U16(LAND_HIT) = ASM(0x035F87 /* layer_render */, part4, 1, 3);
                            I32(part4 + OBJ_X) += I32(PUSH_X);
                            I32(part4 + OBJ_Y) += I32(PUSH_Y);
                            object_set_frame(part4, EFFECT_FRAMES + (I32(RB_BSS01_SET) + 9) * FRAME_SIZE);
                            vile_seat2(part3);
                            if (!(U8(LAND_HIT) & 4) && !(U8(part3 + OBJ_FLAGS2) & 4)) {
                                palette_type3 = part1;
                                goto L2;
                            }
                            I32(part7 + OBJ_X) = I32(part5 + OBJ_BOXES + 0x10);
                            I32(part7 + OBJ_Y) = I32(part5 + OBJ_BOXES + 0x14);
                            U8(part7 + OBJ_FACING) = U8(part5 + OBJ_FACING);
                            object_spawn(part7, 14);
                            I32(part7 + OBJ_X) = I32(part5 + OBJ_BOXES + 0x18);
                            I32(part7 + OBJ_Y) = I32(part5 + OBJ_BOXES + 0x1C);
                            U8(part7 + OBJ_FACING) = U8(part5 + OBJ_FACING);
                            object_spawn(part7, 14);
                            U8(part3 + OBJ_STATE) &= ~0xC;
                            U8(part3 + OBJ_STATE) |= 8;
                            U16(part4 + OBJ_STEPS) = 0;
                            n4 = 58;
                            palette_type3 = part1;
                            goto L4;
                        }
                        if (!(U8(part3 + OBJ_STATE) & 8)) {
                            if (U8(part3 + OBJ_STATE) & 0x10) {
                                I32(PALETTE_TYPE) = I16(part4 + OBJ_STEPS) >> 1;
                                if (I16(part4 + OBJ_STEPS) > 13)
                                    U16(part4 + OBJ_STEPS) = 0;
                                if (U8(part3 + OBJ_FACING) & 0x80)
                                    n5 = -2;
                                else
                                    n5 = 2;
                                I32(part4 + OBJ_X) += n5;
                                palette_type3 = U32(PALETTE_TYPE);
                                object_set_frame(part4, EFFECT_FRAMES + (I32(RB_BSS02_SET) + I32(VILE_WALK + palette_type3 * 4)) * FRAME_SIZE);
                                vile_seat2(part3);
                                if (U16(part4 + OBJ_STEPS)) {
                                    if (U16(part4 + OBJ_STEPS) != 6)
                                        goto L5;
                                    n6 = 58;
                                } else
                                    n6 = 57;
                                e_sound_play(n6);
L5:;
                                U16(part4 + OBJ_STEPS)++;
                                int32_t timer3 = U16(part3 + OBJ_TIMER);
                                U16(part3 + OBJ_TIMER) = timer3 - 1;
                                if ((uint16_t)timer3 != 0)
                                    goto L2;
                                object_set_frame(part4, EFFECT_FRAMES + (I32(RB_BSS01_SET) + 10) * FRAME_SIZE);
                                vile_seat2(part3);
                                U8(part3 + OBJ_STATE) &= ~0x10;
                                goto L6;
                            }
                            if (U8(part3 + OBJ_STATE) & 0x80) {
                                int32_t steps3 = I16(part3 + OBJ_STEPS) >> 2;
                                I32(PALETTE_TYPE) = steps3 + steps3 * 2;
                                U16(part3 + OBJ_STEPS)++;
                                if (I32(VILE_PUNCH + (steps3 + steps3 * 2) * 4) < 0) {
                                    U8(part3 + OBJ_STATE) &= ~0x80;
                                    U16(part3 + OBJ_STEPS) = 0;
                                    palette_type3 = part1;
                                } else {
                                    object_set_frame(part3, EFFECT_FRAMES + (I32(RB_BSS01_SET) + I32(VILE_PUNCH + (steps3 + steps3 * 2) * 4)) * FRAME_SIZE);
                                    palette_type3 = EFFECT_FRAMES + (I32(RB_BSS01_SET) + I32(VILE_PUNCH_BODY + I32(PALETTE_TYPE) * 4)) * FRAME_SIZE;
                                    object_set_frame(part5, palette_type3);
                                    object_set_frame(part6, EFFECT_FRAMES + (I32(RB_BSS01_SET) + I32(VILE_PUNCH_ARM + I32(PALETTE_TYPE) * 4)) * FRAME_SIZE);
                                }
                                if ((uint16_t)object_hurt_player(part6) == 0)
                                    goto L2;
                                n4 = 60;
                                goto L4;
                            }
                            if (U8(part3 + OBJ_STATE + 1) & 1) {
                                U8(part4 + OBJ_FACING) ^= 0x80;
                                object_set_frame(part4, EFFECT_FRAMES + (I32(RB_BSS01_SET) + 10) * FRAME_SIZE);
                                vile_seat2(part3);
                                U8(part3 + OBJ_STATE + 1) &= ~1;
                                palette_type3 = part1;
                                goto L2;
                            }
                            if (!(U8(part3 + OBJ_STATE + 1) & 0x10)) {
                                if (U8(part3 + OBJ_STATE + 1) & 0x20) {
                                    if (U8(part7 + OBJ_STATE) & 1) {
                                        palette_type3 = part1;
                                        goto L2;
                                    }
                                    U8(part3 + OBJ_STATE + 1) &= ~0x20;
                                    palette_type3 = part1;
                                    goto L2;
                                }
                                if (!(U8(part3 + 0x80) & 0x20)) {
                                    e_anim_run(VILE_SCRIPT, obj);
                                    int32_t anim_cmd = U16(ANIM_CMD) - 1;
                                    if ((uint16_t)anim_cmd > 18) {
                                        palette_type3 = part1;
                                        goto L2;
                                    }
                                    part_ = EFFECT_FRAMES + I32(VILE_SET) * FRAME_SIZE;
                                    switch ((uint16_t)anim_cmd) {
                                    case 0:
                                        U16(CAMERA_FREE) = 0;
                                        U16(CAMERA_SLIDING) = 1;
                                        I32(CAMERA_TARGET_X) = I32(obj + OBJ_CHECK_LEFT);
                                        I32(PLAYER) = 18;
                                        palette_type3 = part1;
                                        goto L2;
                                    case 1: {
                                        if (U16(CAMERA_SLIDING)) {
                                            palette_type3 = part1;
                                            goto L2;
                                        }
                                        int32_t stage_scroll = I32(STAGE_SCROLL);
                                        int32_t camera_x = I32(CAMERA_X);
                                        I32(stage_scroll + 0x18) = camera_x;
                                        I32(stage_scroll + 0x1C) = camera_x + 0x140;
                                        palette_type3 = part1;
                                        goto L7;
                                    }
                                    case 2: {
                                        uint32_t said = ASM(0x015248 /* dialog_run */, I16(ANIM_PART), U16(ANIM_FRAME));
                                        if (!((said >> 8) & 0x80)) {
                                            palette_type3 = part1;
                                            goto L2;
                                        }
                                        palette_type3 = part1;
                                        goto L8;
                                    }
                                    case 3:
                                        palette_type3 = ASM(0x015248 /* dialog_run */, I16(ANIM_PART), U16(ANIM_FRAME));
                                        if ((palette_type3 >> 8) & 0x40) {
                                            if ((palette_type3 & 0x3FFF) != 1)
                                                zero_set = I32(ZERO_SET) + 7;
                                            else
                                                zero_set = I32(ZERO_SET) + 8;
                                            object_set_frame(obj, EFFECT_FRAMES + zero_set * FRAME_SIZE);
                                        }
                                        if (!((palette_type3 >> 8) & 0x80))
                                            goto L2;
                                        goto L8;
                                    case 4:
                                        U16(part3 + OBJ_TIMER) = 20;
                                        U8(part3 + OBJ_STATE + 1) |= 4;
                                        U8(part3 + 0x80) |= 0x20;
                                        e_music_play(2, 0);
                                        e_sound_play(59);
                                        I32(PLAYER) = 3;
                                        palette_type3 = part1;
                                        goto L2;
                                    case 5: {
                                        if (U8(part3 + OBJ_STATE + 1) & 0xE) {
                                            palette_type3 = part1;
                                            goto L2;
                                        }
                                        int32_t n7 = I32(PLAYER + OBJ_X) + 64 - I32(part5 + OBJ_X);
                                        I32(PLAYER_DISTANCE) = n7;
                                        if ((n7 >= 0 && U8(part3 + OBJ_FACING) & 0x80) || (I32(PLAYER_DISTANCE) < 0 && !(U8(part3 + OBJ_FACING) & 0x80)))
                                            goto L9;
                                        U8(part3 + OBJ_STATE) |= 0x10;
                                        if (I32(PLAYER_DISTANCE) >= 0)
                                            player_distance = I32(PLAYER_DISTANCE);
                                        else
                                            player_distance = -I32(PLAYER_DISTANCE);
                                        U16(part3 + OBJ_TIMER) = player_distance / 2;
                                        I32(obj + OBJ_ANIM_STEP)++;
                                        e_music_set_volume(0, 0x1F4);
                                        palette_type3 = part1;
                                        goto L10;
                                    }
                                    case 6:
                                        if (I32(PLAYER + OBJ_X) < I32(part3 + OBJ_X) && !(U8(part3 + OBJ_FACING) & 0x80))
                                            goto L9;
                                        if (I32(PLAYER + OBJ_X) <= I32(part3 + OBJ_X)) {
                                            palette_type3 = part1;
                                            goto L7;
                                        }
                                        if (U8(part3 + OBJ_FACING) & 0x80)
                                            goto L9;
                                        palette_type3 = part1;
                                        goto L7;
                                    case 7:
                                        object_set_frame(part3, EFFECT_FRAMES + (I32(RB_BSS01_SET) + I32(VILE_HOLD + I16(ANIM_PART) * 4)) * FRAME_SIZE);
                                        palette_type3 = I32(RB_BSS01_SET) + I32(VILE_HOLD_BODY + I16(ANIM_PART) * 4);
                                        object_set_frame(part5, EFFECT_FRAMES + palette_type3 * FRAME_SIZE);
                                        n8 = part6;
                                        n9 = EFFECT_FRAMES + (I32(RB_BSS01_SET) + I32(VILE_HOLD_ARM + I16(ANIM_PART) * 4)) * FRAME_SIZE;
                                        goto L11;
                                    case 8:
                                        U8(part3 + OBJ_STATE) |= 1;
                                        palette_type3 = I32(RB_BSS01_SET) + I32(VILE_HOLD + I16(ANIM_PART) * 4);
                                        object_set_frame(part3, EFFECT_FRAMES + palette_type3 * FRAME_SIZE);
                                        object_set_frame(part5, EFFECT_FRAMES + (I32(RB_BSS01_SET) + I32(VILE_HOLD_BODY + I16(ANIM_PART) * 4)) * FRAME_SIZE);
                                        object_set_frame(part6, EFFECT_FRAMES + (I32(RB_BSS01_SET) + I32(VILE_HOLD_ARM + I16(ANIM_PART) * 4)) * FRAME_SIZE);
                                        I32(PLAYER) = 6;
                                        palette_type3 = palette_type3 * FRAME_SIZE;
                                        goto L2;
                                    case 9: {
                                        int32_t n10 = I32(CAMERA_X) + 88 - I32(part5 + OBJ_X);
                                        I32(PLAYER_DISTANCE) = n10;
                                        if (n10 < 0)
                                            goto L12;
                                        goto L13;
                                    }
                                    case 10:
                                        U8(part3 + OBJ_STATE) &= ~1;
                                        I32(PLAYER) = 7;
                                        U8(PLAYER + OBJ_FACING) = 0;
                                        I32(PLAYER + OBJ_ANIM_STEP) = 0;
                                        palette_type3 = part1;
                                        goto L2;
                                    case 11: {
                                        int32_t n11 = I32(obj + OBJ_SPAWN_X) - I32(part5 + OBJ_X);
                                        I32(PLAYER_DISTANCE) = n11;
                                        if (n11 < 0)
                                            goto L12;
                                        goto L13;
                                    }
                                    case 12:
                                        U8(part3 + 0x81) |= 1;
                                        goto L14;
                                    case 13:
                                        object_set_frame(obj, EFFECT_FRAMES + (I32(ZERO_SET) + 14) * FRAME_SIZE);
                                        U16(obj + OBJ_STEPS) = 0;
                                        n12 = 5;
                                        goto L15;
                                    case 14:
                                        if (U16(obj + OBJ_STEPS)) {
                                            I32(obj + OBJ_X) += I32(obj + OBJ_SPEED_X);
                                            I32(obj + OBJ_Y) += I32(obj + OBJ_SPEED_Y);
                                            I32(obj + OBJ_SPEED_Y)++;
                                            if (I32(obj + OBJ_SPEED_Y) >= 0)
                                                zero_set2 = I32(ZERO_SET) + 16;
                                            else
                                                zero_set2 = I32(ZERO_SET) + 15;
                                            object_set_frame(obj, EFFECT_FRAMES + zero_set2 * FRAME_SIZE);
                                        } else {
                                            U8(part1 + OBJ_FLAGS) &= ~8;
                                            U8(part2 + OBJ_FLAGS) &= ~8;
                                            U8(SPAWNER + OBJ_FACING) = 0x80;
                                            I32(SPAWNER + OBJ_Y) = I32(part1 + OBJ_Y) - 24;
                                            I32(SPAWNER + OBJ_X) = I32(part1 + OBJ_X) - 28;
                                            vile_piece(-3, -4, EFFECT_FRAMES + (I32(ZERO_SET) + 42) * FRAME_SIZE);
                                            I32(SPAWNER + OBJ_X) = I32(part1 + OBJ_X) - 20;
                                            vile_piece(-4, -2, EFFECT_FRAMES + (I32(ZERO_SET) + 45) * FRAME_SIZE);
                                            I32(SPAWNER + OBJ_X) = I32(part1 + OBJ_X) - 8;
                                            vile_piece(-2, -3, EFFECT_FRAMES + (I32(ZERO_SET) + 44) * FRAME_SIZE);
                                            I32(SPAWNER + OBJ_Y) = I32(part1 + OBJ_Y) - 18;
                                            I32(SPAWNER + OBJ_X) = I32(part1 + OBJ_X) - 16;
                                            vile_piece(-2, -1, EFFECT_FRAMES + (I32(ZERO_SET) + 45) * FRAME_SIZE);
                                            I32(SPAWNER + OBJ_X) = I32(part1 + OBJ_X) + 20;
                                            vile_piece(2, -2, EFFECT_FRAMES + (I32(ZERO_SET) + 43) * FRAME_SIZE);
                                            I32(SPAWNER + OBJ_Y) = I32(part1 + OBJ_Y) + 32;
                                            I32(SPAWNER + OBJ_X) = I32(part1 + OBJ_X) - 28;
                                            vile_piece(-4, -2, EFFECT_FRAMES + (I32(ZERO_SET) + 41) * FRAME_SIZE);
                                            I32(SPAWNER + OBJ_X) = I32(part1 + OBJ_X) + 8;
                                            vile_piece(2, -3, EFFECT_FRAMES + (I32(ZERO_SET) + 43) * FRAME_SIZE);
                                            I32(SPAWNER + OBJ_X) = I32(part1 + OBJ_X) + 12;
                                            vile_piece(3, -4, EFFECT_FRAMES + (I32(ZERO_SET) + 43) * FRAME_SIZE);
                                            object_set_frame(obj, EFFECT_FRAMES + (I32(ZERO_SET) + 14) * FRAME_SIZE);
                                            I32(obj + OBJ_SPEED_Y) = -8;
                                            I32(obj + OBJ_SPEED_X) = -2;
                                            e_sound_play(39);
                                        }
                                        U16(obj + OBJ_STEPS)++;
                                        if (I16(obj + OBJ_STEPS) <= 14) {
                                            palette_type3 = part1;
                                            goto L2;
                                        }
                                        I32(obj + OBJ_X) = I32(part6 + OBJ_BOXES + 0x10);
                                        I32(obj + OBJ_Y) = I32(part6 + OBJ_BOXES + 0x14);
                                        object_set_frame(obj, EFFECT_FRAMES + (I32(ZERO_SET) + 17) * FRAME_SIZE);
                                        palette_type3 = part1;
                                        goto L7;
                                    case 15:
                                        palette_type3 = ASM(0x015248 /* dialog_run */, I16(ANIM_PART), U16(ANIM_FRAME));
                                        if ((palette_type3 >> 8) & 0x40) {
                                            if ((palette_type3 & 0x3FFF) != 1)
                                                zero_set3 = I32(ZERO_SET) + 17;
                                            else
                                                zero_set3 = I32(ZERO_SET) + 18;
                                            object_set_frame(obj, EFFECT_FRAMES + zero_set3 * FRAME_SIZE);
                                        }
                                        if (!((palette_type3 >> 8) & 0x80))
                                            goto L2;
                                        object_set_frame(obj, EFFECT_FRAMES + (I32(ZERO_SET) + 17) * FRAME_SIZE);
                                        I32(obj + OBJ_SPEED_X) = 8;
                                        I32(obj + OBJ_SPEED_Y) = -5;
                                        U16(obj + OBJ_STEPS) = 0;
                                        U8(part1 + OBJ_FLAGS) |= 8;
                                        I32(part1 + OBJ_X) = I32(obj + OBJ_X);
                                        I32(part1 + OBJ_Y) = I32(obj + OBJ_Y);
                                        U8(part1 + OBJ_FACING) = U8(obj + OBJ_FACING);
                                        object_set_frame(part1, EFFECT_FRAMES + (I32(ZERO_SET) + 30) * FRAME_SIZE);
                                        e_music_set_volume(0, 0x3E8);
                                        U16(VILE_CHARGING) = 1;
                                        goto L7;
                                    case 16:
                                        U16(obj + OBJ_STEPS)++;
                                        if (I16(obj + OBJ_STEPS) < 0xA0) {
                                            object_set_frame(part1, EFFECT_FRAMES + (I32(ZERO_SET) + I16(obj + OBJ_STEPS) % 3 + 30) * FRAME_SIZE);
                                            if (I16(obj + OBJ_STEPS) <= 80) {
                                                palette_type3 = 3;
                                                goto L2;
                                            }
                                            int32_t random = ASM0(0x072981 /* rand */) & 0x3F;
                                            I32(SPAWNER + OBJ_X) = random + I32(obj + OBJ_X) - 32;
                                            int32_t random2 = ASM0(0x072981 /* rand */) & 0x3F;
                                            I32(SPAWNER + OBJ_Y) = random2 + I32(obj + OBJ_Y) - 32;
                                            object_spawn(SPAWNER, 0);
                                            palette_type3 = 3;
                                            goto L10;
                                        }
                                        if (I16(obj + OBJ_STEPS) < 0xC0) {
                                            if (U16(obj + OBJ_STEPS) == 0xA0)
                                                U16(VILE_CHARGING) = 0;
                                            if (U16(obj + OBJ_STEPS) == 0xA8)
                                                e_sound_play(0x73);
                                            I32(LIGHT_NEXT) = ((0xBF - I16(obj + OBJ_STEPS)) >> 1) + 32;
                                            I32(obj + OBJ_X) += I32(obj + OBJ_SPEED_X);
                                            int32_t speed_y = I32(obj + OBJ_SPEED_Y);
                                            I32(obj + OBJ_SPEED_Y) = speed_y + 1;
                                            I32(obj + OBJ_Y) += speed_y;
                                            n8 = obj;
                                            n9 = EFFECT_FRAMES + (I32(ZERO_SET) + 19) * FRAME_SIZE;
                                            palette_type3 = obj;
                                            goto L11;
                                        }
                                        if (I16(obj + OBJ_STEPS) >= 0xD0) {
                                            if (I16(obj + OBJ_STEPS) >= 0xF0) {
                                                I32(LIGHT_NEXT) = 15;
                                                palette_type3 = part1;
                                                goto L7;
                                            }
                                            I32(LIGHT_NEXT) = ((I16(obj + OBJ_STEPS) - 0xD0) >> 1) + 32;
                                            if (U16(obj + OBJ_STEPS) != 0xE0) {
                                                palette_type3 = part1;
                                                goto L2;
                                            }
                                            n12 = 1;
                                            goto L15;
                                        }
                                        U8(obj + OBJ_FLAGS) &= ~8;
                                        U16(obj + OBJ_STATE) = 0;
                                        U8(part1 + OBJ_FLAGS) &= ~8;
                                        U8(part3 + OBJ_FLAGS) &= ~8;
                                        U16(part3 + OBJ_STATE) = 0;
                                        U8(part3 + OBJ_STATE) |= 0x20;
                                        U8(part4 + OBJ_FLAGS) &= ~0xA;
                                        U16(part4 + OBJ_STATE) = 0;
                                        U8(part5 + OBJ_FLAGS) &= ~0xA;
                                        U16(part5 + OBJ_STATE) = 0;
                                        U8(part6 + OBJ_FLAGS) &= ~8;
                                        U8(part7 + OBJ_FLAGS) &= ~8;
                                        U8(part1 + OBJ_FLAGS) |= 8;
                                        object_place(part1, obj, part_);
                                        break;
                                    case 17:
                                        if (I32(PLAYER) == 18) {
                                            if (I16(PLAYER_ENERGY) >= I32(PLAYER_ENERGY_MAX)) {
                                                U16(X_POSED) = 0;
                                                palette_type3 = part1;
                                                goto L7;
                                            }
                                            U16(PLAYER_ENERGY)++;
                                            n4 = 30;
                                            palette_type3 = part1;
                                            goto L4;
                                        }
                                        I32(PLAYER) = 18;
                                        I32(PLAYER + OBJ_ANIM_STEP) = 0;
                                        U8(PLAYER_STATUS) &= ~0x20;
                                        U16(HURT_TIME) = 0;
                                        U16(X_POSED) = 1;
                                        object_set_frame(PLAYER, X_FRAME_80);
                                        U8(PLAYER_HIT_SIDE) |= 1;
                                        vile_field_bursts(0, -10);
                                        vile_field_bursts(-7, -7);
                                        vile_field_bursts(7, -7);
                                        vile_field_bursts(-10, 0);
                                        vile_field_bursts(10, 0);
                                        vile_field_bursts(-7, 7);
                                        vile_field_bursts(7, 7);
                                        vile_field_bursts(0, 10);
                                        palette_type3 = part1;
                                        goto L10;
                                    case 18:
                                        U8(part3 + OBJ_FLAGS) &= ~0x80;
                                        U8(part3 + OBJ_STATE) &= ~0x20;
                                        object_reset(part1, obj, 0x76, part_, 33);
                                        U8(part1 + OBJ_FLAGS) |= 0x8A;
                                        U16(part1 + OBJ_STATE) = 0;
                                        U16(part1 + OBJ_STATE) |= 0x8001;
                                        U16(part1 + OBJ_WEAPON) = 3;
                                        U16(part1 + OBJ_DAMAGE) = 8;
                                        U8(part1 + OBJ_FACING) = 0x80;
                                        U8(STAGES_DONE_HIGH) |= 0x40;
                                        anim_goto(VILE_SCRIPT2, obj, 0x8000);
                                        break;
                                    case 19:
                                        goto L16;
                                    case 20:
                                        goto L17;
                                    case 21:
                                        goto L18;
                                    case 22:
                                        goto L19;
                                    case 23:
                                        goto L20;
                                    case 24:
                                        palette_type3 = part1;
                                        goto L21;
                                    case 25:
                                        palette_type3 = part1;
                                        goto L22;
                                    case 26:
                                        palette_type3 = part1;
                                        goto L23;
                                    case 27:
                                        palette_type3 = part1;
                                        goto L24;
                                    case 28:
                                        palette_type3 = part1;
                                        goto L25;
                                    case 29:
                                        palette_type3 = part1;
                                        goto L26;
                                    case 30:
                                        palette_type3 = part1;
                                        goto L27;
                                    case 31:
                                        palette_type3 = part1;
                                        goto L28;
                                    case 32:
                                        palette_type3 = part1;
                                        goto L29;
                                    case 33:
                                        palette_type3 = part1;
                                        goto L30;
                                    }
                                    palette_type3 = part1;
                                    goto L2;
L15:;
                                    e_music_play(n12, 0);
                                    palette_type3 = part1;
                                    goto L10;
L13:;
                                    if (U8(part3 + OBJ_FACING) & 0x80)
                                        goto L9;
L12:;
                                    if (I32(PLAYER_DISTANCE) < 0 && !(U8(part3 + OBJ_FACING) & 0x80))
                                        goto L9;
                                    U8(part3 + OBJ_STATE) |= 0x10;
                                    if (I32(PLAYER_DISTANCE) >= 0)
                                        player_distance2 = I32(PLAYER_DISTANCE);
                                    else
                                        player_distance2 = -I32(PLAYER_DISTANCE);
                                    U16(part3 + OBJ_TIMER) = player_distance2 / 2;
                                    palette_type3 = part1;
                                    goto L7;
L8:;
L7:;
                                    I32(obj + OBJ_ANIM_STEP)++;
                                    goto L2;
                                }
                                if (I32(PLAYER + OBJ_X) - I32(part5 + OBJ_X) >= 0)
                                    n13 = I32(PLAYER + OBJ_X) - I32(part5 + OBJ_X);
                                else
                                    n13 = -(I32(PLAYER + OBJ_X) - I32(part5 + OBJ_X));
                                I32(PLAYER_DISTANCE) = n13;
                                if ((I32(PLAYER + OBJ_X) >= I32(part3 + OBJ_X) || U8(part3 + OBJ_FACING) & 0x80) && (I32(PLAYER + OBJ_X) <= I32(part3 + OBJ_X) || !(U8(part3 + OBJ_FACING) & 0x80))) {
                                    if (U8(part3 + OBJ_STATE + 1) & 0x80) {
                                        U8(part3 + 0x80) &= ~0x20;
                                        palette_type3 = part1;
                                        goto L2;
                                    }
                                    if (U8(part3 + OBJ_STATE + 1) & 0xE) {
                                        palette_type3 = part1;
                                        goto L2;
                                    }
                                    int32_t random3 = ASM0(0x072981 /* rand */);
                                    switch (random3 % 6) {
                                    case 0:
                                        U8(part3 + OBJ_STATE) |= 0x10;
                                        U16(part3 + OBJ_TIMER) = 7;
                                        palette_type3 = 6;
                                        goto L2;
                                    case 1:
                                        U8(part3 + OBJ_STATE + 1) |= 2;
                                        U16(part3 + OBJ_TIMER) = I32(PLAYER_DISTANCE) / 8;
                                        palette_type3 = 6;
                                        goto L2;
                                    case 2:
                                        U8(part3 + OBJ_STATE) |= 0x40;
                                        I32(part3 + OBJ_AIM_X) = I32(PLAYER_DISTANCE) / 9;
                                        palette_type3 = 9;
                                        goto L2;
                                    default:
                                        if (I32(PLAYER_DISTANCE) <= 32 && I16(PLAYER_ENERGY) > 4)
                                            U8(part3 + OBJ_STATE) |= 0x80;
                                        if (I16(PLAYER_ENERGY) > 4) {
                                            palette_type3 = 6;
                                            goto L2;
                                        }
                                        if (!((int32_t)ASM0(0x072981 /* rand */) % 2) && !(U8(part7 + OBJ_STATE) & 1) && !(U8(part3 + OBJ_STATE + 1) & 0x80)) {
                                            U8(part3 + OBJ_STATE + 1) |= 0x10;
                                            palette_type3 = 2;
                                            goto L2;
                                        }
                                        palette_type3 = 2;
                                        goto L2;
                                    }
                                }
L9:;
                                U8(part3 + OBJ_STATE + 1) |= 1;
                                palette_type3 = part1;
                                goto L2;
                            }
                            if (!(U8(part7 + OBJ_STATE) & 1)) {
                                object_spawn_at(part7, part5, 0, 0, EFFECT_FRAMES + (I32(RB_BSS01_SET) + 19) * FRAME_SIZE);
                                U16(part7 + OBJ_FLAGS) |= 0x2008;
                                U8(part7 + OBJ_STATE) |= 1;
                                U16(part7 + OBJ_STEPS) = 0;
                                U16(part3 + OBJ_STEPS) = 0;
                            }
                            int32_t steps4 = U16(part3 + OBJ_STEPS);
                            I32(PALETTE_TYPE) = (int16_t)steps4;
                            int32_t n14 = (int16_t)steps4 << 2;
                            U16(part3 + OBJ_STEPS) = steps4 + 1;
                            if (I32(VILE_FIRE + n14) >= 0) {
                                n9 = EFFECT_FRAMES + (I32(RB_BSS01_SET) + I32(VILE_FIRE + n14)) * FRAME_SIZE;
                                n8 = part3;
                                palette_type3 = n9;
                                goto L11;
                            }
                            U8(part3 + OBJ_STATE + 1) &= ~0x30;
                            U8(part3 + OBJ_STATE + 1) |= 0x20;
L14:;
                            U16(part3 + OBJ_STEPS) = 0;
                            palette_type3 = part1;
                            goto L2;
L11:;
                            object_set_frame(n8, n9);
L10:;
                            goto L2;
                        }
                        int32_t steps5 = U16(part4 + OBJ_STEPS);
                        I32(PALETTE_TYPE) = (int16_t)steps5;
                        U16(part4 + OBJ_STEPS)++;
                        if (I32(VILE_LAND + (int16_t)steps5 * 4) < 0) {
                            U8(part3 + OBJ_STATE) &= ~8;
                            goto L3;
                        }
                        n3 = I32(RB_BSS01_SET) + I32(VILE_LAND + (int16_t)steps5 * 4);
                    }
                    n3 = n3 * FRAME_SIZE;
                    n15 = EFFECT_FRAMES;
                    goto L31;
L3:;
                    U16(part4 + OBJ_STEPS) = 0;
                    palette_type3 = part1;
                    goto L2;
                }
                int32_t steps6 = U16(part4 + OBJ_STEPS);
                I32(PALETTE_TYPE) = (int16_t)steps6;
                U16(part4 + OBJ_STEPS)++;
                if (I32(VILE_CROUCH + (int16_t)steps6 * 4) < 0) {
                    U8(part3 + OBJ_STATE + 1) &= ~6;
                    U8(part3 + OBJ_STATE + 1) |= 4;
                    U16(part4 + OBJ_STEPS) = 0;
                    n4 = 59;
                    palette_type3 = part1;
                    goto L4;
                }
                n3 = EFFECT_FRAMES;
                n15 = (I32(RB_BSS01_SET) + I32(VILE_CROUCH + (int16_t)steps6 * 4)) * FRAME_SIZE;
L31:;
                object_set_frame(part4, n15 + n3);
                vile_seat2(part3);
                palette_type3 = part1;
                goto L32;
L4:;
                e_sound_play(n4);
L32:;
                goto L2;
            }
            int32_t steps7 = I16(part4 + OBJ_STEPS) >> 1;
            I32(PALETTE_TYPE) = steps7 % 6;
            if (steps7 % 6 >= 3)
                n16 = (I32(RB_BSS01_SET) + I32(VILE_BOB_UP + steps7 % 6 * 4)) * FRAME_SIZE;
            else
                n16 = (I32(RB_BSS01_SET) + I32(VILE_CROUCH + steps7 % 6 * 4)) * FRAME_SIZE;
            object_set_frame(part4, EFFECT_FRAMES + n16);
            vile_seat2(part3);
            U16(part4 + OBJ_STEPS)++;
            if (I16(part4 + OBJ_STEPS) <= 47) {
                palette_type3 = 6;
                goto L2;
            }
            U8(part3 + 0x81) &= ~1;
            palette_type3 = 6;
L6:;
            U16(part4 + OBJ_STEPS) = 0;
L2:;
            if (!(U8(part2 + OBJ_FLAGS) & 8))
                goto L33;
            int32_t steps8 = U16(part2 + OBJ_STEPS) + 1;
            U16(part2 + OBJ_STEPS) = steps8;
            if ((uint16_t)(steps8 - 1) > 4)
                goto L34;
            switch ((uint16_t)(steps8 - 1)) {
            case 0:
                part_ = part2;
                goto L16;
            case 1:
                part_ = part2;
                goto L17;
            case 2:
                part_ = part2;
                goto L18;
            case 3:
                part_ = part2;
                goto L19;
            case 4:
                part_ = part2;
                break;
            case 5:
                goto L21;
            case 6:
                goto L22;
            case 7:
                goto L23;
            case 8:
                goto L24;
            case 9:
                goto L25;
            case 10:
                goto L26;
            case 11:
                goto L27;
            case 12:
                goto L28;
            case 13:
                goto L29;
            case 14:
                goto L30;
            }
L20:;
            I32(part_ + OBJ_X) = I32(part1 + OBJ_BOXES + 0x4);
            U16(part_ + OBJ_STEPS) = 0;
            goto L34;
L19:;
            int32_t n17 = I32(part1 + OBJ_BOXES + 0x28);
            goto L35;
L18:;
            n17 = I32(part1 + OBJ_BOXES + 0x20);
            goto L35;
L17:;
            n17 = I32(part1 + OBJ_BOXES + 0x18);
            goto L35;
L16:;
            n17 = I32(part1 + OBJ_BOXES + 0x10);
L35:;
            I32(part_ + OBJ_X) = n17;
L34:;
            int32_t random4 = ASM0(0x072981 /* rand */);
            object_set_frame(part2, EFFECT_FRAMES + (I32(ZERO_SET) + random4 % 3 + 38) * FRAME_SIZE);
L33:;
            if (U8(part3 + OBJ_STATE) & 0x40) {
                I32(part7 + OBJ_X) = I32(part5 + OBJ_BOXES + 0x20);
                I32(part7 + OBJ_Y) = I32(part5 + OBJ_BOXES + 0x24);
                U8(part7 + OBJ_FACING) = U8(part5 + OBJ_FACING);
                object_set_frame(part7, EFFECT_FRAMES + (I32(RB_BSS02_SET) + 15) * FRAME_SIZE);
                U8(part7 + OBJ_FLAGS) |= 8;
            }
            if (U8(part3 + OBJ_STATE) & 1) {
                I32(PLAYER + OBJ_X) = I32(part6 + OBJ_BOXES + 0x10);
                I32(PLAYER + OBJ_Y) = I32(part6 + OBJ_BOXES + 0x14);
                U8(PLAYER + OBJ_FACING) = U8(part6 + OBJ_FACING);
            }
            U16(part5 + OBJ_HITS) = 64;
            U16(part4 + OBJ_HITS) = 64;
            object_hurt_player(part5);
            if (I16(PLAYER_ENERGY) <= 0)
                U16(PLAYER_ENERGY) = 1;
            if (U8(part7 + OBJ_STATE) & 1 && (uint16_t)vile_catch_shot(part7) != 0)
                U8(part3 + OBJ_STATE + 1) |= 0x80;
            if (U8(part5 + OBJ_FLAGS) & 0x20)
                obj += 0x3BB;
            else {
                if (!(U8(part4 + OBJ_FLAGS) & 0x20))
                    goto L36;
                obj += 0x2FC;
            }
            e_object_flash(obj);
            goto L37;
        }
        if (!(U8(part1 + OBJ_STATE) & 1) || I16(part1 + OBJ_HITS) <= 0) {
            if (U8(part1 + OBJ_STATE) & 1 && !(U8(part1 + OBJ_FLAGS) & 0x10)) {
                I32(part1 + 0xF) = 0;
                U8(part1 + OBJ_FLAGS) |= 0x10;
                object_set_frame(part1, EFFECT_FRAMES + (I32(VILE_SET) + 15) * FRAME_SIZE);
                U8(obj + OBJ_FLAGS) &= ~8;
                if (I32(PLAYER) != 3) {
                    U8(PLAYER_HIT_SIDE) |= 1;
                    I32(PLAYER) = 3;
                    I32(PLAYER + OBJ_ANIM_STEP) = 0;
                }
                e_music_set_volume(0, 0x1F4);
                goto L36;
            }
            if (U8(part1 + OBJ_STATE) & 1 && I32(part1 + 0xF) < 0x80) {
                if (U8(part1 + 0xF) & 3) {
                    if ((I32(part1 + 0xF) & 3) == 2)
                        I32(part1 + OBJ_Y)++;
                } else
                    I32(part1 + OBJ_Y)--;
                object_set_frame(part1, EFFECT_FRAMES + (I32(VILE_SET) + (I32(part1 + 0xF) >> 1) % 3 + 15) * FRAME_SIZE);
                if (I32(part1 + 0xF) <= 0x6F) {
                    if (I32(part1 + 0xF) <= 79) {
                        if (I32(part1 + 0xF) > 31) {
                            int32_t random5 = ASM0(0x072981 /* rand */) & 0x3F;
                            I32(SPAWNER + OBJ_X) = I32(part1 + OBJ_X) + random5 - 32;
                            int32_t random6 = ASM0(0x072981 /* rand */) & 0x3F;
                            I32(SPAWNER + OBJ_Y) = I32(part1 + OBJ_Y) + random6 - 32;
                            object_spawn(SPAWNER, 0);
                        }
                    } else {
                        I32(LIGHT_NEXT) = ((0x6F - I32(part1 + 0xF)) >> 1) + 32;
                        if (I32(part1 + 0xF) == 88)
                            e_sound_play(0x73);
                    }
                } else
                    U8(part1 + OBJ_FLAGS) &= ~8;
            } else {
                if (!(U8(part1 + OBJ_STATE) & 1) || I32(part1 + 0xF) >= 0xA0) {
                    if (!(U8(part1 + OBJ_STATE) & 1))
                        goto L36;
                    I32(LIGHT_NEXT) = 15;
                    int32_t i = 0;
                    uint32_t part_n2 = obj;
                    while (i < I32(TYPE_SLOTS + I32(obj + OBJ_TYPE) * 4)) {
                        U16(part_n2 + OBJ_FLAGS) = 0;
                        U16(part_n2 + OBJ_STATE) = 0;
                        i++;
                        part_n2 += OBJ_SIZE;
                    }
                    I32(I32(STAGE_SCROLL) + 0x1C) = I32(ROOM_RIGHT);
                    U16(CAMERA_FREE) = 1;
                    U16(CAMERA_FREE_Y) = 1;
                    I32(SPRITES_LOADED) = ASM0(I32(STAGE_LOAD_BOSS + I32(STAGE) * 4));
                    goto L36;
                }
                I32(LIGHT_NEXT) = ((I32(part1 + 0xF) - 0x80) >> 1) + 32;
            }
            I32(part1 + 0xF)++;
            goto L36;
        }
        if (!(U8(part1 + OBJ_STATE + 1) & 0x80)) {
            palette_type3 = part1;
            goto L38;
        }
        e_anim_run(VILE_SCRIPT2, obj);
        int32_t anim_cmd2 = U16(ANIM_CMD) - 1;
        if ((uint16_t)anim_cmd2 > 9) {
            palette_type3 = part1;
            goto L38;
        }
        switch ((uint16_t)anim_cmd2) {
        case 0:
            palette_type3 = part1;
            goto L21;
        case 1:
            palette_type3 = part1;
            goto L22;
        case 2:
            palette_type3 = part1;
            goto L23;
        case 3:
            palette_type3 = part1;
            goto L24;
        case 4:
            palette_type3 = part1;
            goto L25;
        case 5:
            palette_type3 = part1;
            goto L26;
        case 6:
            palette_type3 = part1;
            goto L27;
        case 7:
            palette_type3 = part1;
            goto L28;
        case 8:
            palette_type3 = part1;
            goto L29;
        case 9:
            palette_type3 = part1;
            break;
        }
L30:;
        U16(palette_type3 + OBJ_STATE) &= ~0x8040;
        U8(palette_type3 + OBJ_STATE) |= 0x40;
        goto L39;
L29:;
        U16(palette_type3 + OBJ_STATE) &= ~0x8020;
        U8(palette_type3 + OBJ_STATE) |= 0x20;
        if (U8(palette_type3 + OBJ_FACING) & 0x80)
            player_x = I32(PLAYER + OBJ_X) - 64;
        else
            player_x = I32(PLAYER + OBJ_X) + 64;
        I32(palette_type3 + OBJ_SPEED_X) = (player_x - I32(palette_type3 + OBJ_X)) / 27;
        I32(palette_type3 + OBJ_SPEED_Y) = -14;
        U16(palette_type3 + OBJ_STEPS) = 0;
        U16(palette_type3 + OBJ_TIMER) = 0;
        goto L38;
L28:;
        U16(palette_type3 + OBJ_STATE) &= ~0xC010;
        U16(palette_type3 + OBJ_STATE) |= 0x4010;
        U16(palette_type3 + OBJ_STEPS) = 0;
        U16(obj + OBJ_TIMER) = 0;
        goto L38;
L27:;
        U16(palette_type3 + OBJ_STATE) &= ~0x8008;
        U8(palette_type3 + OBJ_STATE) |= 8;
        if (U8(palette_type3 + OBJ_FACING) & 0x80) {
            n18 = I32(PLAYER + OBJ_X) - 64 - I32(palette_type3 + OBJ_X);
            if (n18 / 10 >= 0)
                n18 = n18 / 10;
            else
                n18 = -(n18 / 10);
        } else {
            n18 = I32(PLAYER + OBJ_X) + 64 - I32(palette_type3 + OBJ_X);
            if (n18 / 10 >= 0)
                n18 = n18 / 10;
            else
                n18 = -(n18 / 10);
        }
        U16(palette_type3 + OBJ_TIMER) = n18;
        if (I16(palette_type3 + OBJ_TIMER) >= 6)
            goto L39;
        U16(palette_type3 + OBJ_TIMER) = 6;
        goto L39;
L26:;
        U16(palette_type3 + OBJ_STATE) &= ~0x8004;
        U8(palette_type3 + OBJ_STATE) |= 4;
        if (U8(palette_type3 + OBJ_FACING) & 0x80)
            player_x2 = I32(PLAYER + OBJ_X) - 64;
        else
            player_x2 = I32(PLAYER + OBJ_X) + 64;
        I32(palette_type3 + OBJ_SPEED_X) = (player_x2 - I32(palette_type3 + OBJ_X)) / 27;
        I32(palette_type3 + OBJ_SPEED_Y) = -14;
        goto L39;
L25:;
        object_face_player(palette_type3);
        int32_t random7 = ASM0(0x072981 /* rand */) & 0xFF;
        if (I32(PLAYER) != 22 || !(U8(palette_type3 + OBJ_STATE + 1) & 0x40)) {
            if (random7 < 0x70) {
                n19 = 0x8002;
                goto L40;
            }
            if (random7 < 0xC0) {
                n19 = 0x8003;
                goto L40;
            }
            if (random7 < 0xE0 && I32(PLAYER) != 22 && !(U8(palette_type3 + OBJ_STATE + 1) & 0x40)) {
                n19 = 0x8004;
                goto L40;
            }
        }
        n19 = 0x8005;
L40:;
        anim_call(VILE_SCRIPT2, obj, n19);
        goto L38;
L24:;
        I32(PLAYER) = 3;
        int32_t n20 = 2;
        goto L41;
L23:;
        U16(palette_type3 + OBJ_STATE) &= ~0x8002;
        U8(palette_type3 + OBJ_STATE) |= 2;
L39:;
        U16(palette_type3 + OBJ_STEPS) = 0;
        goto L38;
L22:;
        if (U16(CAMERA_SLIDING))
            goto L38;
        int32_t stage_scroll2 = I32(STAGE_SCROLL);
        int32_t camera_x2 = I32(CAMERA_X);
        I32(stage_scroll2 + 0x18) = camera_x2;
        I32(stage_scroll2 + 0x1C) = camera_x2 + 0x140;
        I32(obj + OBJ_ANIM_STEP)++;
        goto L38;
L21:;
        U16(CAMERA_FREE) = 0;
        U16(CAMERA_SLIDING) = 1;
        I32(CAMERA_TARGET_X) = I32(obj + OBJ_CHECK_LEFT);
        I32(PLAYER) = 18;
        n20 = 1;
L41:;
        e_music_play(n20, 0);
L38:;
        I32(PROBE_DY) = -12;
        I32(PROBE_H) = 12;
        I32(PROBE_DX) = -16;
        I32(PROBE_W) = 16;
        I32(PUSH_X) = 0;
        I32(PUSH_Y) = 0;
        if (U8(palette_type3 + OBJ_STATE) & 2) {
            U16(palette_type3 + OBJ_STEPS)++;
            if (I16(palette_type3 + OBJ_STEPS) > 47) {
                U8(palette_type3 + OBJ_STATE) &= ~2;
                U8(palette_type3 + OBJ_STATE + 1) |= 0x80;
                I32(PLAYER) = 3;
            }
            if (I16(palette_type3 + OBJ_HITS) > 32 && I16(palette_type3 + OBJ_STEPS) > 7)
                U16(palette_type3 + OBJ_HITS) = 1;
            else {
                if (I16(palette_type3 + OBJ_HITS) >= 32)
                    goto L42;
                U16(palette_type3 + OBJ_HITS)++;
            }
            e_sound_play(30);
        } else {
            if (U8(palette_type3 + OBJ_STATE) & 4) {
                U16(LAND_HIT) = ASM(0x035F87 /* layer_render */, palette_type3, 1, 1);
                I32(palette_type3 + OBJ_X) += I32(PUSH_X);
                I32(palette_type3 + OBJ_Y) += I32(PUSH_Y);
                if (U8(LAND_HIT) & 4) {
                    U8(obj + OBJ_FLAGS) &= ~8;
                    I32(palette_type3 + OBJ_SPEED_X) = 0;
                    U16(palette_type3 + OBJ_STEPS)++;
                    if (I16(palette_type3 + OBJ_STEPS) < 3) {
                        n21 = I32(VILE_SET) * FRAME_SIZE + 0x160;
                        vile_set = EFFECT_FRAMES;
                        goto L43;
                    }
                    if (I16(palette_type3 + OBJ_STEPS) >= 5) {
                        U8(palette_type3 + OBJ_STATE + 1) |= 0x80;
                        U8(palette_type3 + OBJ_STATE) &= ~4;
                        vile_set = I32(VILE_SET) * FRAME_SIZE;
                        goto L44;
                    }
                    vile_set = I32(VILE_SET) + 1;
                } else {
                    if (I32(palette_type3 + OBJ_SPEED_Y) > -7) {
                        object_set_frame(palette_type3, EFFECT_FRAMES + (I32(VILE_SET) + 3) * FRAME_SIZE);
                        goto L45;
                    }
                    vile_set = I32(VILE_SET) + 4;
                }
                vile_set = vile_set * FRAME_SIZE;
L44:;
                n21 = EFFECT_FRAMES;
L43:;
                vile_set += n21;
                goto L46;
            }
            if (U8(palette_type3 + OBJ_STATE) & 8) {
                if (U8(palette_type3 + OBJ_FACING) & 0x80)
                    n22 = -8;
                else
                    n22 = 8;
                I32(palette_type3 + OBJ_X) += n22;
                U16(palette_type3 + OBJ_TIMER)--;
                if (I16(palette_type3 + OBJ_TIMER) > 0) {
                    U16(palette_type3 + OBJ_STEPS)++;
                    if (I16(palette_type3 + OBJ_STEPS) < 3)
                        goto L47;
                    object_set_frame(palette_type3, EFFECT_FRAMES + (I32(VILE_SET) + 2) * FRAME_SIZE);
                    if (U8(palette_type3 + OBJ_STEPS) & 1) {
                        if (U8(palette_type3 + OBJ_FACING) & 0x80)
                            right2 = I32(palette_type3 + OBJ_RIGHT);
                        else
                            right2 = I32(palette_type3 + OBJ_LEFT);
                        I32(SPAWNER + OBJ_X) = right2;
                        I32(SPAWNER + OBJ_Y) = I32(palette_type3 + OBJ_BOTTOM);
                        U8(SPAWNER + OBJ_FACING) = U8(palette_type3 + OBJ_FACING);
                        I32(SPAWNER + OBJ_AIM_X) = 0;
                        I32(SPAWNER + OBJ_AIM_Y) = -1;
                        object_spawn(SPAWNER, 4);
                    }
                    if (I16(palette_type3 + OBJ_STEPS) <= 6)
                        goto L42;
                    if (U8(FRAME_PARITY) & 2)
                        U8(obj + OBJ_FLAGS) &= ~8;
                    else
                        U8(obj + OBJ_FLAGS) |= 8;
                    I32(obj + OBJ_X) = I32(palette_type3 + OBJ_X);
                    y = I32(palette_type3 + OBJ_Y) + 10;
                    goto L48;
                }
                U8(palette_type3 + OBJ_STATE + 1) |= 0x80;
                U8(palette_type3 + OBJ_STATE) &= ~8;
                U8(obj + OBJ_FLAGS) &= ~8;
            } else {
                if (!(U8(palette_type3 + OBJ_STATE) & 0x20)) {
                    if (!(U8(palette_type3 + OBJ_STATE) & 0x10)) {
                        if (!(U8(palette_type3 + OBJ_STATE) & 0x40))
                            goto L42;
                        object_face_player(palette_type3);
                        object_set_frame(palette_type3, EFFECT_FRAMES + I32(VILE_SET) * FRAME_SIZE);
                        U16(palette_type3 + OBJ_STEPS)++;
                        if (I16(palette_type3 + OBJ_STEPS) <= 8)
                            goto L42;
                        U8(palette_type3 + OBJ_STATE + 1) |= 0x80;
                        U8(palette_type3 + OBJ_STATE) &= ~0x40;
                        goto L42;
                    }
                    U16(palette_type3 + OBJ_STEPS)++;
                    if (I16(palette_type3 + OBJ_STEPS) < 3)
                        goto L47;
                    if (U16(palette_type3 + OBJ_STEPS) != 4) {
                        if (U16(palette_type3 + OBJ_STEPS) == 5) {
                            if (U8(palette_type3 + OBJ_FACING) & 0x80)
                                n23 = -10;
                            else
                                n23 = 10;
                            I32(SPAWNER + OBJ_AIM_X) = n23;
                            I32(SPAWNER + OBJ_X) = I32(palette_type3 + OBJ_BOXES + 0x10);
                            I32(SPAWNER + OBJ_Y) = I32(palette_type3 + OBJ_BOXES + 0x14);
                            U8(SPAWNER + OBJ_FACING) = U8(palette_type3 + OBJ_FACING);
                            object_spawn(SPAWNER, 95);
                            goto L49;
                        }
                        if (U16(palette_type3 + OBJ_STEPS) != 6) {
                            if (I16(palette_type3 + OBJ_STEPS) <= 7)
                                goto L42;
                            U8(palette_type3 + OBJ_STATE + 1) |= 0x80;
                            U8(palette_type3 + OBJ_STATE) &= ~0x10;
                            goto L50;
                        }
                        if (!(U8(palette_type3 + OBJ_FACING) & 0x80))
                            goto L51;
                    } else if (U8(palette_type3 + OBJ_FACING) & 0x80)
                        goto L51;
                    int32_t n24 = -1;
                    goto L52;
L51:;
                    n24 = 1;
L52:;
                    I32(palette_type3 + OBJ_X) += n24;
                    goto L47;
                }
                if (!I32(palette_type3 + OBJ_SPEED_Y) && I16(palette_type3 + OBJ_TIMER) < 12) {
                    if (I16(palette_type3 + OBJ_TIMER) >= 6) {
                        if (I16(palette_type3 + OBJ_TIMER) >= 8) {
                            if (I16(palette_type3 + OBJ_TIMER) >= 10) {
                                n25 = EFFECT_FRAMES + (I32(VILE_SET) + 8) * FRAME_SIZE;
                                goto L53;
                            }
                            vile_set2 = I32(VILE_SET) + 5;
                        } else
                            vile_set2 = I32(VILE_SET) + 6;
                        n25 = EFFECT_FRAMES + vile_set2 * FRAME_SIZE;
                    } else
                        n25 = EFFECT_FRAMES + (I32(VILE_SET) + 7) * FRAME_SIZE;
L53:;
                    object_set_frame(palette_type3, n25);
                    if (!U16(palette_type3 + OBJ_TIMER) || U16(palette_type3 + OBJ_TIMER) == 4) {
                        I32(SPAWNER + OBJ_X) = I32(palette_type3 + OBJ_BOXES + 0x10);
                        I32(SPAWNER + OBJ_Y) = I32(palette_type3 + OBJ_BOXES + 0x14);
                        U8(SPAWNER + OBJ_FACING) = U8(palette_type3 + OBJ_FACING);
                        I32(SPAWNER + OBJ_AIM_X) = 0;
                        I32(SPAWNER + OBJ_AIM_Y) = 0;
                        object_spawn(SPAWNER, 4);
                        if (U16(palette_type3 + OBJ_TIMER) == 4)
                            I32(SPAWNER + OBJ_AIM_X) = 3;
                        object_spawn(SPAWNER, 96);
                    }
                    if (U8(palette_type3 + OBJ_TIMER) & 2)
                        I32(palette_type3 + OBJ_X) += 2;
                    else
                        I32(palette_type3 + OBJ_X) -= 2;
                    if (U8(FRAME_PARITY) & 2)
                        U8(obj + OBJ_FLAGS) &= ~8;
                    else
                        U8(obj + OBJ_FLAGS) |= 8;
                    I32(obj + OBJ_X) = I32(palette_type3 + OBJ_X);
                    I32(obj + OBJ_Y) = I32(palette_type3 + OBJ_Y);
                    U8(obj + OBJ_FACING) = U8(palette_type3 + OBJ_FACING);
                    object_set_frame(obj, EFFECT_FRAMES + (I32(VILE_SET) + 9) * FRAME_SIZE);
                    U16(palette_type3 + OBJ_TIMER)++;
                    goto L42;
                }
                int32_t hit2 = ASM(0x035F87 /* layer_render */, palette_type3, 1, 1);
                U16(LAND_HIT) = hit2;
                I32(palette_type3 + OBJ_X) += I32(PUSH_X);
                I32(palette_type3 + OBJ_Y) += I32(PUSH_Y);
                vile_set = EFFECT_FRAMES + (I32(VILE_SET) + 4) * FRAME_SIZE;
                if (!(hit2 & 4)) {
                    if (I32(palette_type3 + OBJ_SPEED_Y) <= 0) {
                        if (I32(palette_type3 + OBJ_SPEED_Y) <= -3) {
                            if (I32(palette_type3 + OBJ_SPEED_Y) <= -6) {
                                if (I32(palette_type3 + OBJ_SPEED_Y) <= -9)
                                    goto L54;
                                vile_set3 = I32(VILE_SET) + 5;
                            } else
                                vile_set3 = I32(VILE_SET) + 6;
                        } else
                            vile_set3 = I32(VILE_SET) + 7;
                    } else
                        vile_set3 = I32(VILE_SET) + 8;
                    vile_set = EFFECT_FRAMES + vile_set3 * FRAME_SIZE;
L54:;
                    object_set_frame(palette_type3, vile_set);
                    if (I32(palette_type3 + OBJ_SPEED_Y) <= -7)
                        goto L42;
                    goto L45;
                }
                U8(obj + OBJ_FLAGS) &= ~8;
                I32(palette_type3 + OBJ_SPEED_X) = 0;
                U16(palette_type3 + OBJ_STEPS)++;
                if (I16(palette_type3 + OBJ_STEPS) < 3)
                    goto L55;
                if (I16(palette_type3 + OBJ_STEPS) < 5)
                    goto L47;
                U8(palette_type3 + OBJ_STATE + 1) |= 0x80;
                U8(palette_type3 + OBJ_STATE) &= ~0x20;
            }
L50:;
            vile_set = I32(VILE_SET) * FRAME_SIZE;
            goto L56;
L47:;
            vile_set = I32(VILE_SET) * FRAME_SIZE + 88;
L56:;
            vile_set += EFFECT_FRAMES;
            goto L46;
L45:;
            if (U8(FRAME_PARITY) & 2)
                U8(obj + OBJ_FLAGS) &= ~8;
            else
                U8(obj + OBJ_FLAGS) |= 8;
            I32(obj + OBJ_X) = I32(palette_type3 + OBJ_X);
            y = I32(palette_type3 + OBJ_Y);
L48:;
            I32(obj + OBJ_Y) = y;
            U8(obj + OBJ_FACING) = U8(palette_type3 + OBJ_FACING);
            int32_t n26 = obj;
            vile_set = EFFECT_FRAMES + (I32(VILE_SET) + 9) * FRAME_SIZE;
            goto L57;
L46:;
L55:;
            n26 = palette_type3;
L57:;
            object_set_frame(n26, vile_set);
L49:;
        }
L42:;
        if (U8(palette_type3 + OBJ_STATE + 1) & 0x40) {
            U16(obj + OBJ_TIMER)++;
            if (I16(obj + OBJ_TIMER) > 63) {
                U8(palette_type3 + OBJ_STATE + 1) &= ~0x40;
                U16(obj + OBJ_TIMER) = 0;
            }
        }
        if (I16(palette_type3 + OBJ_HITS) <= 32)
            meter_draw(0x12C, 56, I16(palette_type3 + OBJ_HITS), 32, BOSS_BAR_FRAME);
        e_object_flash(palette_type3);
        object_hurt_player(palette_type3);
L37:;
    }
L36:;
    if (U16(VILE_CHARGING) && I32(VILE_SAMPLE) >= 8)
        I32(VILE_SAMPLE) = e_sound_play_then(20, 0x6A64B);
    else if (!U16(VILE_CHARGING) && I32(VILE_SAMPLE) < 8)
        I32(VILE_SAMPLE) = 8;
}

/* as vile_seat, in the fight */
void vile_seat2(uint32_t obj)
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

/* the last talk with Zero */
void enemy_77_zero_dies(uint32_t obj)
{
    int32_t n = 0, zero_set = 0;

    if (U8(obj + OBJ_FLAGS) & 0x80) {
        e_anim_run(ZERO_DIES_SCRIPT, obj);
        int32_t anim_cmd = U16(ANIM_CMD);
        switch ((uint16_t)anim_cmd) {
        case 0:
            return;
        case 1: {
            int32_t player_x = I32(PLAYER + OBJ_X);
            if (player_x >= I32(obj + OBJ_CHECK_LEFT) && player_x <= I32(obj + OBJ_CHECK_RIGHT)) {
                int32_t player_y = I32(PLAYER + OBJ_Y);
                if (player_y >= I32(obj + OBJ_CHECK_TOP) && player_y <= I32(obj + OBJ_CHECK_BOTTOM)) {
                    I32(PLAYER) = 18;
                    U8(PLAYER + OBJ_FACING) = 0;
                    e_music_play(6, 0);
                    I32(obj + OBJ_ANIM_STEP)++;
                }
            }
            U16(obj + OBJ_STEPS)++;
            n = EFFECT_FRAMES + (((I16(obj + OBJ_STEPS) >> 1) & 1) + I32(ZERO_SET) + 19) * FRAME_SIZE;
            break;
        }
        case 2: {
            if (!U16(X_POSED) && !(U8(PLAYER + 0x80) & 0x1F)) {
                object_set_frame(PLAYER, X_FRAME_76);
                U16(X_POSED) = 1;
            }
            uint32_t said = ASM(0x015248 /* dialog_run */, I16(ANIM_PART), U16(ANIM_FRAME));
            if ((said >> 8) & 0x40) {
                int32_t n2 = said & 0x3FFF;
                I32(ZERO_TALK_FRAME) = n2 + n2;
            }
            U16(obj + OBJ_STEPS)++;
            object_set_frame(obj, EFFECT_FRAMES + (((I16(obj + OBJ_STEPS) >> 1) & 1) + I32(ZERO_TALK_FRAME) + I32(ZERO_SET) + 19) * FRAME_SIZE);
            if (!((said >> 8) & 0x80))
                return;
            U16(obj + OBJ_STEPS) = 0;
            I32(obj + OBJ_ANIM_STEP)++;
            return;
        }
        case 3:
            U16(obj + OBJ_STEPS)++;
            if (I16(obj + OBJ_STEPS) >= 24) {
                if (I16(obj + OBJ_STEPS) >= 48) {
                    if (I16(obj + OBJ_STEPS) >= 50) {
                        if (I16(obj + OBJ_STEPS) >= 52) {
                            if (I16(obj + OBJ_STEPS) >= 54) {
                                if (I16(obj + OBJ_STEPS) < 64) {
                                    U8(obj + OBJ_FLAGS) &= ~8;
                                    return;
                                }
                                U16(obj + OBJ_FLAGS) = 0;
                                U16(obj + OBJ_STATE) = 0;
                                I32(PLAYER) = 3;
                                U16(X_POSED) = 0;
                                U8(STAGES_DONE_HIGH) |= 0x80;
                                e_music_play(0, 0);
                                goto L1;
                            }
                            zero_set = I32(ZERO_SET) + 26;
                        } else
                            zero_set = I32(ZERO_SET) + 25;
                    } else
                        zero_set = I32(ZERO_SET) + 24;
                } else
                    zero_set = I32(ZERO_SET) + 23;
            } else
                zero_set = I32(ZERO_SET) + 19;
            n = EFFECT_FRAMES + zero_set * FRAME_SIZE;
            break;
        default:
            return;
        }
        object_set_frame(obj, n);
L1:;
    } else if (!(U8(STAGES_DONE_HIGH) & 0x80)) {
        int32_t type = I32(obj + OBJ_TYPE);
        I32(PALETTE_TYPE) = type;
        palette_set_band(U16(TYPE_BANDS + type * 4), U16(TYPE_BANDS + 2 + type * 4));
        object_reset(obj, obj, 0x77, EFFECT_FRAMES + (I32(ZERO_SET) + 19) * FRAME_SIZE, 0);
        U8(obj + OBJ_FLAGS) |= 0x88;
        U16(obj + OBJ_STATE) = 0;
        U16(obj + OBJ_STEPS) = 0;
        I32(ZERO_TALK_FRAME) = 0;
    }
}

/* boss of Sigma 1 */
#define FRAME 0x20
void enemy_78_bospider(uint32_t obj)
{
    uint32_t part1 = obj + OBJ_SIZE;
    uint32_t at = LOCALS(FRAME);
    memset(M + at, 0, FRAME);
    int32_t n4 = 0, bosspdr_set2 = 0, n5 = 0, bosspdr_set3 = 0, bosspdr_set4 = 0;
    uint32_t part_n3 = 0;

    int32_t n = part1;
    int32_t n2 = 0;
    for (;;) {
        I32(at + n2) = n;
        if (n2 + 4 == 32)
            break;
        n += OBJ_SIZE;
        n2 += 4;
    }
    if (U8(obj + OBJ_FLAGS) & 0x80) {
        if (I16(obj + OBJ_HITS) <= 0) {
            if (U8(obj + OBJ_FLAGS) & 0x10) {
                if (I32(obj + 0xF) >= 96) {
                    if (I32(obj + 0xF) >= 0x80) {
                        I32(LIGHT_NEXT) = 15;
                        int32_t i = 0;
                        uint32_t part_ = obj;
                        while (i < I32(TYPE_SLOTS + I32(obj + OBJ_TYPE) * 4)) {
                            U16(part_ + OBJ_FLAGS) = 0;
                            U16(part_ + OBJ_STATE) = 0;
                            i++;
                            part_ += OBJ_SIZE;
                        }
                        U8(STAGES_DONE_HIGH) |= 2;
                        I32(PLAYER) = 14;
                        I32(PLAYER + OBJ_ANIM_STEP) = 0;
                        { FREE(FRAME); return; }
                    }
                    I32(LIGHT_NEXT) = ((I32(obj + 0xF) - 96) >> 1) + 32;
                } else if (I32(obj + 0xF) <= 79) {
                    if (I32(obj + 0xF) <= 47) {
                        int32_t random = ASM0(0x072981 /* rand */) & 0x7F;
                        I32(SPAWNER + OBJ_X) = I32(obj + OBJ_X) + random - 64;
                        int32_t random2 = ASM0(0x072981 /* rand */) & 0x3F;
                        I32(SPAWNER + OBJ_Y) = I32(obj + OBJ_Y) + random2 - 32;
                        object_spawn(SPAWNER, 0);
                    } else {
                        I32(LIGHT_NEXT) = ((79 - I32(obj + 0xF)) >> 1) + 32;
                        if (I32(obj + 0xF) == 56)
                            e_sound_play(0x73);
                    }
                } else
                    U8(obj + OBJ_FLAGS) &= ~8;
                I32(obj + 0xF)++;
            } else {
                I32(obj + 0xF) = 0;
                U8(obj + OBJ_FLAGS) |= 0x10;
                for (int32_t n3 = 0; n3 != 32; n3 += 4)
                    U16(I32(at + n3) + OBJ_FLAGS) = 0;
                e_music_set_volume(0, 0x3E8);
            }
        } else {
            if (U8(obj + OBJ_STATE + 1) & 0x80) {
                e_anim_run(BOSPIDER_SCRIPT, obj);
                int32_t anim_cmd = U16(ANIM_CMD) - 1;
                if ((uint16_t)anim_cmd <= 8) {
                    switch ((uint16_t)anim_cmd) {
                    case 0:
                        if (I32(PLAYER) != 3)
                            goto L1;
                        I32(PLAYER) = 13;
                        I32(obj + OBJ_ANIM_STEP)++;
                        n4 = 1;
                        goto L2;
                    case 1:
                        U16(obj + OBJ_STATE) &= ~0x8001;
                        U8(obj + OBJ_STATE) |= 1;
                        break;
                    case 2:
                        I32(PLAYER) = 3;
                        n4 = 7;
                        goto L2;
                    case 3:
                        U16(obj + OBJ_STATE) &= ~0x8002;
                        U8(obj + OBJ_STATE) |= 2;
                        U16(obj + OBJ_STEPS) = 0;
                        I32(obj + OBJ_Y) = I32(obj + OBJ_SPAWN_Y) - 48;
                        object_set_frame(obj, EFFECT_FRAMES + I32(BOSSPDR_SET) * FRAME_SIZE);
                        goto L3;
                    case 4:
                        if (I16(obj + OBJ_TIMER) > 0xFF && !(ASM0(0x072981 /* rand */) & 7)) {
                            anim_goto(BOSPIDER_SCRIPT, obj, 0x8000);
                            goto L1;
                        }
                        goto L1;
                    case 5:
                        U16(obj + OBJ_STATE) &= ~0x8004;
                        U8(obj + OBJ_STATE) |= 4;
                        U16(obj + OBJ_STEPS) = 0;
                        U16(obj + OBJ_TIMER) = 0;
                        goto L1;
                    case 6:
                        U16(obj + OBJ_STATE) &= ~0x8008;
                        U8(obj + OBJ_STATE) |= 8;
                        break;
                    case 7:
                        U16(obj + OBJ_STATE) &= ~0x8010;
                        U8(obj + OBJ_STATE) |= 0x10;
                        break;
                    case 8:
                        U16(obj + OBJ_STATE) &= ~0x8020;
                        U8(obj + OBJ_STATE) |= 0x20;
                        break;
                    }
                    U16(obj + OBJ_STEPS) = 0;
                    goto L1;
L2:;
                    e_music_play(n4, 0);
L3:;
                }
            }
L1:;
            I32(PROBE_DY) = -12;
            I32(PROBE_H) = 12;
            I32(PUSH_X) = 0;
            I32(PUSH_Y) = 0;
            if (U8(obj + OBJ_STATE) & 1) {
                U16(obj + OBJ_STEPS)++;
                if (I16(obj + OBJ_STEPS) > 63) {
                    U8(obj + OBJ_STATE) &= ~1;
                    U8(obj + OBJ_STATE + 1) |= 0x80;
                    U16(obj + OBJ_WEAPON) = 0;
                    I32(PLAYER) = 3;
                }
                if (I16(obj + OBJ_HITS) > 32 && I16(obj + OBJ_STEPS) > 7)
                    U16(obj + OBJ_HITS) = 1;
                else {
                    if (I16(obj + OBJ_HITS) >= 32)
                        goto L4;
                    U16(obj + OBJ_HITS)++;
                }
                e_sound_play(30);
            } else {
                if (!(U8(obj + OBJ_STATE) & 2)) {
                    if (U8(obj + OBJ_STATE) & 4) {
                        if (I16(obj + OBJ_STEPS) < 12) {
                            if (!U16(obj + OBJ_STEPS)) {
                                I32(SPAWNER + OBJ_FRAME) = EFFECT_FRAMES + (I32(BOSSPDR_SET) + 8) * FRAME_SIZE;
                                I32(SPAWNER + OBJ_X) = I32(obj + OBJ_X);
                                I32(SPAWNER + OBJ_Y) = I32(obj + OBJ_Y);
                                U8(SPAWNER + OBJ_FACING) = 0;
                                I32(SPAWNER + OBJ_AIM_Y) = 3;
                                I32(SPAWNER + OBJ_AIM_X) = -2;
                                object_spawn(SPAWNER, 98);
                                I32(SPAWNER + OBJ_AIM_X) = 2;
                                object_spawn(SPAWNER, 98);
                                I32(SPAWNER + OBJ_AIM_Y) = -3;
                                I32(SPAWNER + OBJ_AIM_X) = -7;
                                object_spawn(SPAWNER, 98);
                                I32(SPAWNER + OBJ_AIM_X) = 7;
                                object_spawn(SPAWNER, 98);
                            }
                            int32_t bosspdr_set = I32(BOSSPDR_SET);
                            I32(obj + OBJ_Y) -= 4;
                            object_set_frame(obj, EFFECT_FRAMES + bosspdr_set * FRAME_SIZE);
                            U16(obj + OBJ_STEPS)++;
                            goto L4;
                        }
                        U8(obj + OBJ_FLAGS) &= ~8;
                        U8(obj + OBJ_STATE) &= ~4;
                    } else if (U8(obj + OBJ_STATE) & 8) {
                        U16(obj + OBJ_STEPS)++;
                        if (I16(obj + OBJ_STEPS) < 24) {
                            bosspdr_set2 = EFFECT_FRAMES;
                            n5 = (((I16(obj + OBJ_STEPS) >> 1) & 3) + I32(BOSSPDR_SET)) * FRAME_SIZE;
                            goto L5;
                        }
                        if (I16(obj + OBJ_STEPS) >= 40) {
                            if (I16(obj + OBJ_STEPS) <= 63)
                                goto L4;
                            U16(obj + OBJ_STATE) &= ~0x8008;
                            goto L6;
                        }
                        object_set_frame(obj, EFFECT_FRAMES + I32(BOSSPDR_SET) * FRAME_SIZE);
                        if (U16(obj + OBJ_STEPS) == 24) {
                            for (int32_t n6 = 0; n6 != 32; n6 += 4) {
                                uint32_t part_n2 = U32(at + n6);
                                U8(part_n2 + OBJ_FLAGS) |= 8;
                                int32_t n7 = (int32_t)ASM0(0x072981 /* rand */) % 3 << 6;
                                I32(I32(at + n6) + OBJ_X) = I32(obj + OBJ_SPAWN_X) - n7;
                            }
                        }
                        int32_t n8 = 0;
                        for (;;) {
                            object_set_frame(I32(at + n8), EFFECT_FRAMES + (I32(BOSSPDR_SET) + ((I16(obj + OBJ_STEPS) - 24) >> 1) + 15) * FRAME_SIZE);
                            if (n8 + 4 == 32)
                                goto L4;
                            n8 += 4;
                        }
                    } else {
                        if (U8(obj + OBJ_STATE) & 0x10) {
                            if (U8(obj + OBJ_STATE + 1) & 0x40) {
                                if (U16(obj + OBJ_TIMER) != 8) {
                                    if (I16(obj + OBJ_TIMER) > 15)
                                        U8(obj + OBJ_STATE + 1) &= ~0x40;
                                } else {
                                    I32(SPAWNER + OBJ_FRAME) = EFFECT_FRAMES + (I32(BOSSPDR_SET) + 8) * FRAME_SIZE;
                                    I32(SPAWNER + OBJ_X) = I32(obj + OBJ_X);
                                    I32(SPAWNER + OBJ_Y) = I32(obj + OBJ_Y);
                                    U8(SPAWNER + OBJ_FACING) = 0;
                                    I32(SPAWNER + OBJ_AIM_Y) = 3;
                                    I32(SPAWNER + OBJ_AIM_X) = -2;
                                    object_spawn(SPAWNER, 98);
                                    I32(SPAWNER + OBJ_AIM_X) = 2;
                                    object_spawn(SPAWNER, 98);
                                    I32(SPAWNER + OBJ_AIM_Y) = -3;
                                    I32(SPAWNER + OBJ_AIM_X) = -7;
                                    object_spawn(SPAWNER, 98);
                                    I32(SPAWNER + OBJ_AIM_X) = 7;
                                    object_spawn(SPAWNER, 98);
                                }
                            } else if (U8(obj + OBJ_STATE + 1) & 0x10) {
                                I32(obj + OBJ_X) -= 8;
                                I32(obj + 0xF)--;
                                if (I32(obj + 0xF) <= 0)
                                    U8(obj + OBJ_STATE + 1) &= ~0x10;
                            } else {
                                if (!(U8(obj + OBJ_STATE + 1) & 0x20)) {
                                    I32(PUSH_X) = 0;
                                    I32(PUSH_Y) = 8;
                                    U16(LAND_HIT) = ASM(0x035F87 /* layer_render */, obj, 1, 0);
                                    I32(obj + OBJ_Y) += I32(PUSH_Y);
                                    int32_t n9 = 0;
                                    for (;;) {
                                        if (n9 >= 32)
                                            goto L7;
                                        part_n3 = U32(at + n9);
                                        int32_t x_ = I32(obj + OBJ_X);
                                        if (x_ >= I32(part_n3 + OBJ_LEFT) && x_ <= I32(part_n3 + OBJ_RIGHT)) {
                                            int32_t y = I32(obj + OBJ_Y);
                                            if (y >= I32(part_n3 + OBJ_TOP) && y < I32(part_n3 + OBJ_BOTTOM))
                                                break;
                                        }
                                        n9 += 4;
                                    }
                                    if (I32(part_n3 + OBJ_X) - 32 <= I32(obj + OBJ_X))
                                        U8(obj + OBJ_STATE + 1) |= 0x10;
                                    else
                                        U8(obj + OBJ_STATE + 1) |= 0x20;
                                    I32(obj + 0xF) = 8;
                                    goto L7;
                                }
                                I32(obj + OBJ_X) += 8;
                                I32(obj + 0xF)--;
                                if (I32(obj + 0xF) <= 0)
                                    U8(obj + OBJ_STATE + 1) &= ~0x20;
                            }
                            U16(LAND_HIT) = 0;
L7:;
                            if (U8(obj + OBJ_STATE + 1) & 0x40)
                                bosspdr_set3 = I32(BOSSPDR_SET) * FRAME_SIZE;
                            else
                                bosspdr_set3 = (((I16(obj + OBJ_STEPS) >> 1) & 3) + I32(BOSSPDR_SET)) * FRAME_SIZE;
                            object_set_frame(obj, EFFECT_FRAMES + bosspdr_set3);
                            if (!(U8(obj + OBJ_STATE + 1) & 0x40) && !(U8(LAND_HIT) & 4) && I16(obj + OBJ_TIMER) > 0xFF && !(ASM0(0x072981 /* rand */) & 0x3F)) {
                                U8(obj + OBJ_STATE + 1) |= 0x40;
                                U16(obj + OBJ_TIMER) = 0;
                            }
                            if (!(U8(LAND_HIT) & 4))
                                goto L4;
                            U16(obj + OBJ_STATE) &= ~0x8010;
                            U8(obj + OBJ_STATE + 1) |= 0x80;
                            U16(obj + OBJ_WEAPON) = 10;
                            n5 = EFFECT_FRAMES + (I32(BOSSPDR_SET) + 7) * FRAME_SIZE;
                            goto L8;
                        }
                        if (!(U8(obj + OBJ_STATE) & 0x20))
                            goto L4;
                        U16(obj + OBJ_STEPS)++;
                        if (I16(obj + OBJ_STEPS) >= 4) {
                            if (I16(obj + OBJ_STEPS) >= 8) {
                                if (I16(obj + OBJ_STEPS) >= 12) {
                                    U16(obj + OBJ_WEAPON) = 0;
                                    I32(obj + OBJ_Y) -= 6;
                                    U16(obj + OBJ_STEPS)++;
                                    object_set_frame(obj, EFFECT_FRAMES + (((I16(obj + OBJ_STEPS) >> 1) & 3) + I32(BOSSPDR_SET)) * FRAME_SIZE);
                                    if (I16(obj + OBJ_STEPS) >= 28) {
                                        int32_t n10 = 0;
                                        for (;;) {
                                            uint32_t part_n4 = U32(at + n10);
                                            U8(part_n4 + OBJ_FLAGS) &= ~8;
                                            if (n10 + 4 == 32)
                                                goto L9;
                                            n10 += 4;
                                        }
                                    } else {
                                        int32_t n11 = 0;
                                        for (;;) {
                                            object_set_frame(I32(at + n11), EFFECT_FRAMES + (((27 - I16(obj + OBJ_STEPS)) >> 1) + I32(BOSSPDR_SET) + 15) * FRAME_SIZE);
                                            if (n11 + 4 == 32)
                                                goto L9;
                                            n11 += 4;
                                        }
                                    }
                                } else
                                    bosspdr_set4 = I32(BOSSPDR_SET) + 4;
                            } else
                                bosspdr_set4 = I32(BOSSPDR_SET) + 5;
                        } else
                            bosspdr_set4 = I32(BOSSPDR_SET) + 6;
                        object_set_frame(obj, EFFECT_FRAMES + bosspdr_set4 * FRAME_SIZE);
L9:;
                        if (I32(obj + OBJ_SPAWN_Y) - 48 <= I32(obj + OBJ_Y))
                            goto L4;
                        U8(obj + OBJ_FLAGS) &= ~8;
                        U16(obj + OBJ_STATE) &= ~0x8020;
                    }
                    U8(obj + OBJ_STATE + 1) |= 0x80;
                    int32_t n12 = (ASM0(0x072981 /* rand */) & 3) << 6;
                    I32(obj + OBJ_X) = I32(obj + OBJ_SPAWN_X) - n12;
                    goto L4;
                }
                U16(obj + OBJ_STEPS)++;
                if (I16(obj + OBJ_STEPS) > 35) {
                    U8(obj + OBJ_STATE) &= ~2;
                    goto L6;
                }
                if (I16(obj + OBJ_STEPS) <= 23)
                    goto L4;
                U8(obj + OBJ_FLAGS) |= 8;
                bosspdr_set2 = I32(BOSSPDR_SET);
                I32(obj + OBJ_Y) += 4;
                bosspdr_set2 = bosspdr_set2 * FRAME_SIZE;
                n5 = EFFECT_FRAMES;
L5:;
                n5 += bosspdr_set2;
                goto L8;
L6:;
                U8(obj + OBJ_STATE + 1) |= 0x80;
                goto L4;
L8:;
                object_set_frame(obj, n5);
            }
L4:;
            U16(obj + OBJ_TIMER)++;
            if (I16(obj + OBJ_HITS) <= 32)
                meter_draw(0x12C, 56, I16(obj + OBJ_HITS), 32, BOSS_BAR_FRAME);
            e_object_flash(obj);
            object_hurt_player(obj);
        }
    } else if (I32(PLAYER + OBJ_X) > I32(obj + OBJ_CHECK_LEFT) && !U16(CAMERA_SLIDING)) {
        I32(PALETTE_TYPE) = I32(obj + OBJ_TYPE);
        palette_set_band(U16(TYPE_BANDS + I32(PALETTE_TYPE) * 4), U16(TYPE_BANDS + 2 + I32(PALETTE_TYPE) * 4));
        palette_set_band(U16(TYPE_BANDS + I32(PALETTE_TYPE) * 4) + 1, U16(TYPE_BANDS + 2 + I32(PALETTE_TYPE) * 4) + 1);
        object_reset(obj, obj, 0x78, EFFECT_FRAMES + I32(BOSSPDR_SET) * FRAME_SIZE, 33);
        U8(obj + OBJ_FLAGS) |= 0x82;
        U16(obj + OBJ_STATE) = 0;
        U8(obj + OBJ_STATE + 1) |= 0x80;
        U16(obj + OBJ_WEAPON) = 10;
        U16(obj + OBJ_DAMAGE) = 8;
        U16(obj + OBJ_STEPS) = 0;
        U16(obj + OBJ_TIMER) = 0;
        U8(obj + OBJ_FACING) = 0;
        int32_t n13 = 0;
        int32_t n14 = 0;
        for (;;) {
            U16(I32(at + n13) + OBJ_FLAGS) = 0;
            uint32_t part_n5 = U32(at + n13);
            U8(part_n5 + OBJ_FLAGS2) |= 0x80;
            U16(I32(at + n13) + OBJ_STATE) = 0;
            U8(I32(at + n13) + OBJ_FACING) = 0;
            I32(I32(at + n13) + OBJ_Y) = I32(obj + OBJ_CHECK_TOP) + n14;
            if (n13 + 4 == 32)
                break;
            n13 += 4;
            n14 += 16;
        }
        U16(CAMERA_FREE) = 0;
        U16(CAMERA_FREE_Y) = 0;
    }
    FREE(FRAME);
}
#undef FRAME

/* the part's colours, white while it's hit */
void rangda_flash(uint32_t obj)
{
    if (U8(obj + OBJ_FLAGS) & 0x20 && U16(obj + OBJ_GIVE)) {
        if (U8(obj + OBJ_GIVE) & 2) {
            int32_t n = U16(TYPE_BANDS + 2 + I32(obj + OBJ_TYPE) * 4) << 4;
            int32_t n2 = n;
            do {
                palette_set_color(n2, 63, 63, 63);
                n2++;
            } while (n2 != n + 16);
        } else {
            int32_t type = I32(obj + OBJ_TYPE);
            I32(PALETTE_TYPE) = type;
            palette_set_band(U16(TYPE_BANDS + type * 4) + I32(RANGDA_COLORS), U16(TYPE_BANDS + 2 + type * 4));
        }
    }
}

/* eight pieces */
void rangda_pieces(void)
{
    U8(SPAWNER + OBJ_FACING) = 0;
    int32_t i = 0;
    do {
        int32_t random = ASM0(0x072981 /* rand */) & 3;
        I32(SPAWNER + OBJ_FRAME) = EFFECT_FRAMES + (I32(EYEBOSS_SET) + random + 12) * FRAME_SIZE;
        I32(SPAWNER + OBJ_AIM_X) = (ASM0(0x072981 /* rand */) & 0xC) - 6;
        I32(SPAWNER + OBJ_AIM_Y) = (ASM0(0x072981 /* rand */) & 7) - 5;
        object_spawn(SPAWNER, 40);
        i++;
    } while (i < 8);
    e_sound_play(37);
}

/* boss of Sigma 2 */
#define FRAME 0x1C
void enemy_79_rangda_bangda(uint32_t obj)
{
    uint32_t part1 = obj + OBJ_SIZE;
    uint32_t part3 = obj + 3 * OBJ_SIZE;
    uint32_t at = LOCALS(FRAME);
    memset(M + at, 0, FRAME);
    int32_t n5 = 0, random3 = 0, n6 = 0, n7 = 0, n8 = 0, anim_arg_4 = 0, eyeboss_set = 0, eyeboss_set2 = 0;
    int32_t n10 = 0, n11 = 0, eyeboss_set3 = 0, n13 = 0;
    uint32_t part_n17 = 0, part_n24 = 0;

    int32_t n = part1;
    int32_t n2 = 0;
    for (;;) {
        I32(at + n2 + 0x10) = n;
        if (n2 + 4 == 8)
            break;
        n += OBJ_SIZE;
        n2 += 4;
    }
    int32_t n3 = part3;
    int32_t n4 = 0;
    for (;;) {
        I32(at + n4) = n3;
        if (n4 + 4 == 16)
            break;
        n3 += OBJ_SIZE;
        n4 += 4;
    }
    if (U8(obj + OBJ_FLAGS) & 0x80) {
        if (I16(obj + OBJ_HITS) <= 0 && I16(I32(at + 0x10) + OBJ_HITS) <= 0 && I16(I32(at + 0x14) + OBJ_HITS) <= 0) {
            if (U8(obj + OBJ_FLAGS) & 0x10) {
                if (I32(obj + 0xF) >= 96) {
                    if (I32(obj + 0xF) >= 0x80) {
                        I32(LIGHT_NEXT) = 15;
                        U16(obj + OBJ_FLAGS) = 0;
                        U8(STAGES_DONE_HIGH) |= 4;
                        I32(PLAYER) = 14;
                        I32(PLAYER + OBJ_ANIM_STEP) = 0;
                        { FREE(FRAME); return; }
                    }
                    I32(LIGHT_NEXT) = ((I32(obj + 0xF) - 96) >> 1) + 32;
                } else if (I32(obj + 0xF) < 80 && I32(obj + 0xF) > 47) {
                    I32(LIGHT_NEXT) = ((79 - I32(obj + 0xF)) >> 1) + 32;
                    if (I32(obj + 0xF) == 56)
                        e_sound_play(0x73);
                } else if (I32(obj + 0xF) < 48) {
                    int32_t random = ASM0(0x072981 /* rand */) & 0x7F;
                    I32(SPAWNER + OBJ_X) = I32(obj + OBJ_SPAWN_X) + random - 64;
                    int32_t random2 = ASM0(0x072981 /* rand */) & 0x4F9;
                    I32(SPAWNER + OBJ_Y) = I32(obj + OBJ_SPAWN_Y) + random2 - 64;
                    object_spawn(SPAWNER, 0);
                }
                I32(obj + 0xF)++;
            } else {
                I32(obj + 0xF) = 0;
                U8(obj + OBJ_FLAGS) |= 0x10;
                U8(obj + OBJ_FLAGS) &= ~8;
                uint32_t part_ = U32(at + 0x10);
                U8(part_ + OBJ_FLAGS) &= ~8;
                uint32_t part_n2 = U32(at + 0x14);
                U8(part_n2 + OBJ_FLAGS) &= ~8;
                int32_t check_left = I32(obj + OBJ_CHECK_LEFT);
                map_copy_area(check_left + 96, I32(obj + OBJ_CHECK_BOTTOM) + 96, 6, 1, check_left + 96, I32(obj + OBJ_CHECK_BOTTOM) + 32, 1);
                I32(PLAYER) = 18;
                I32(PLAYER + OBJ_ANIM_STEP) = 0;
                U16(X_POSED) = 0;
                e_music_set_volume(0, 0x3E8);
            }
        } else {
            if (I16(obj + OBJ_HITS) <= 0 && U8(obj + OBJ_FLAGS) & 0x20 && !(U8(obj + OBJ_STATE + 1) & 0x40)) {
                U8(obj + OBJ_FLAGS) &= ~0x2A;
                U8(obj + OBJ_STATE + 1) |= 0x40;
                U16(obj + OBJ_GIVE) = 0;
                int32_t type = I32(obj + OBJ_TYPE);
                I32(PALETTE_TYPE) = type;
                palette_set_band(U16(TYPE_BANDS + type * 4) + I32(RANGDA_COLORS), U16(TYPE_BANDS + 2 + type * 4));
                I32(SPAWNER + OBJ_X) = I32(obj + OBJ_X);
                I32(SPAWNER + OBJ_Y) = I32(obj + OBJ_Y);
                rangda_pieces();
                U8(obj + OBJ_STATE) = 0;
                U8(obj + OBJ_STATE + 1) &= 0x40;
                U8(obj + OBJ_STATE + 1) |= 0x80;
                anim_goto(RANGDA_BANGDA_SCRIPT, obj, 0x8007);
            }
            uint32_t part_n3 = U32(at + 0x10);
            if (I16(part_n3 + OBJ_HITS) <= 0 && U8(part_n3 + OBJ_FLAGS) & 0x20 && !(U8(part_n3 + OBJ_FLAGS) & 0x10)) {
                U8(part_n3 + OBJ_FLAGS) &= 0xC5;
                uint32_t part_n4 = U32(at + 0x10);
                U8(part_n4 + OBJ_FLAGS) |= 0x10;
                U16(I32(at + 0x10) + OBJ_GIVE) = 0;
                int32_t type2 = I32(obj + OBJ_TYPE);
                I32(PALETTE_TYPE) = type2;
                palette_set_band(U16(TYPE_BANDS + type2 * 4) + I32(RANGDA_COLORS), U16(TYPE_BANDS + 2 + type2 * 4));
                I32(SPAWNER + OBJ_X) = I32(I32(at + 0x10) + OBJ_X);
                I32(SPAWNER + OBJ_Y) = I32(I32(at + 0x10) + OBJ_Y);
                rangda_pieces();
                U8(obj + OBJ_STATE) = 0;
                U8(obj + OBJ_STATE + 1) &= 0x40;
                U8(obj + OBJ_STATE + 1) |= 0x80;
                anim_goto(RANGDA_BANGDA_SCRIPT, obj, 0x8000);
            }
            uint32_t part_n5 = U32(at + 0x14);
            if (I16(part_n5 + OBJ_HITS) <= 0 && U8(part_n5 + OBJ_FLAGS) & 0x20 && !(U8(part_n5 + OBJ_FLAGS) & 0x10)) {
                U8(part_n5 + OBJ_FLAGS) &= 0xC5;
                uint32_t part_n6 = U32(at + 0x14);
                U8(part_n6 + OBJ_FLAGS) |= 0x10;
                U16(I32(at + 0x14) + OBJ_GIVE) = 0;
                int32_t type3 = I32(obj + OBJ_TYPE);
                I32(PALETTE_TYPE) = type3;
                palette_set_band(U16(TYPE_BANDS + type3 * 4) + I32(RANGDA_COLORS), U16(TYPE_BANDS + 2 + type3 * 4));
                I32(SPAWNER + OBJ_X) = I32(I32(at + 0x14) + OBJ_X);
                I32(SPAWNER + OBJ_Y) = I32(I32(at + 0x14) + OBJ_Y);
                rangda_pieces();
                U8(obj + OBJ_STATE) = 0;
                U8(obj + OBJ_STATE + 1) &= 0x40;
                U8(obj + OBJ_STATE + 1) |= 0x80;
                anim_goto(RANGDA_BANGDA_SCRIPT, obj, 0x8000);
            }
            if (U8(obj + OBJ_STATE + 1) & 0x80) {
                e_anim_run(RANGDA_BANGDA_SCRIPT, obj);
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
                        n5 = 1;
                        goto L2;
                    case 1:
                        U16(obj + OBJ_STATE) &= ~0x8001;
                        U8(obj + OBJ_STATE) |= 1;
                        goto L3;
                    case 2:
                        U16(obj + OBJ_STATE) &= ~0x8002;
                        U8(obj + OBJ_STATE) |= 2;
                        goto L3;
                    case 3:
                        I32(PLAYER) = 3;
                        n5 = 7;
                        goto L2;
                    case 4:
                        if (I16(I32(at + 0x10) + OBJ_HITS) <= 0 && I16(I32(at + 0x14) + OBJ_HITS) <= 0)
                            random3 = 0xA0;
                        else if (I16(obj + OBJ_HITS) > 0)
                            random3 = ASM0(0x072981 /* rand */) & 0xFF;
                        else {
                            random3 = ASM0(0x072981 /* rand */);
                            random3 = random3 % 0xA0;
                        }
                        if (random3 >= 32) {
                            if (random3 >= 80) {
                                if (random3 >= 0x70) {
                                    if (random3 >= 0xA0)
                                        n6 = 0x8005;
                                    else
                                        n6 = 0x8004;
                                } else
                                    n6 = 0x8003;
                            } else
                                n6 = 0x8002;
                        } else
                            n6 = 0x8001;
                        anim_call(RANGDA_BANGDA_SCRIPT, obj, n6);
                        goto L4;
                    case 5: {
                        U16(obj + OBJ_STATE) &= ~0x8004;
                        U8(obj + OBJ_STATE) |= 4;
                        U16(obj + OBJ_STEPS) = 0;
                        if (I16(I32(at + 0x14) + OBJ_HITS) > 0) {
                            if (I16(I32(at + 0x10) + OBJ_HITS) > 0)
                                U16(obj + OBJ_TIMER) = (uint8_t)(ASM0(0x072981 /* rand */) & 1);
                            else
                                U16(obj + OBJ_TIMER) = 1;
                        } else
                            U16(obj + OBJ_TIMER) = 0;
                        object_set_frame(I32(at + I16(obj + OBJ_TIMER) * 4 + 0x10), EFFECT_FRAMES + (I32(EYEBOSS_SET) + 1) * FRAME_SIZE);
                        int32_t type4 = I32(obj + OBJ_TYPE);
                        I32(PALETTE_TYPE) = type4;
                        palette_set_band(U16(TYPE_BANDS + type4 * 4) + I16(ANIM_PART) + 3, U16(TYPE_BANDS + 2 + type4 * 4));
                        I32(RANGDA_COLORS) = I16(ANIM_PART) + 3;
                        goto L1;
                    }
                    case 6: {
                        U16(obj + OBJ_STATE) &= ~0x8008;
                        U8(obj + OBJ_STATE) |= 8;
                        U16(obj + OBJ_STEPS) = 0;
                        uint32_t part_n7 = U32(at + I16(obj + OBJ_TIMER) * 4 + 0x10);
                        U8(part_n7 + OBJ_FLAGS) &= ~2;
                        n7 = I32(at + I16(obj + OBJ_TIMER) * 4 + 0x10);
                        n8 = EFFECT_FRAMES + (I32(EYEBOSS_SET) + 1) * FRAME_SIZE;
                        goto L5;
                    }
                    case 7: {
                        U16(obj + OBJ_STATE) &= ~0x8010;
                        U8(obj + OBJ_STATE) |= 0x10;
                        int32_t anim_dx = U16(ANIM_DX);
                        int32_t random4 = ASM0(0x072981 /* rand */);
                        int32_t n9 = (I16(ANIM_PART) & random4) - I16(ANIM_FRAME) + I32(PLAYER + OBJ_Y);
                        int32_t random5 = ASM0(0x072981 /* rand */);
                        object_aim_at(I32(at + I16(obj + OBJ_TIMER) * 4 + 0x10), (I16(ANIM_PART) & random5) - I16(ANIM_FRAME) + I32(PLAYER + OBJ_X), n9, (int16_t)anim_dx);
                        uint32_t part_n8 = U32(at + I16(obj + OBJ_TIMER) * 4 + 0x10);
                        U16(part_n8 + OBJ_TIMER) = U16(part_n8 + OBJ_STEPS);
                        anim_arg_4 = I16(ANIM_ARG_4);
                        break;
                    }
                    case 8: {
                        U16(obj + OBJ_STATE) &= ~0x8020;
                        U8(obj + OBJ_STATE) |= 0x20;
                        U16(obj + OBJ_STEPS) = 0;
                        int32_t dir = object_aim_dir(I32(at + I16(obj + OBJ_TIMER) * 4 + 0x10), I32(PLAYER + OBJ_X), I32(PLAYER + OBJ_Y));
                        I32(at + 0x18) = (int16_t)dir - 2;
                        if (U16(ANIM_PART) != 1) {
                            if (U16(ANIM_PART) != 2) {
                                dir--;
                                goto L6;
                            }
                            dir = ASM0(0x072981 /* rand */) & 1;
                        } else {
                            dir = ASM0(0x072981 /* rand */);
                            dir = dir % 3;
                        }
                        dir += I32(at + 0x18);
L6:;
                        U16(I32(at + I16(obj + OBJ_TIMER) * 4 + 0x10) + OBJ_STEPS) = dir & 0xF;
                        U16(I32(at + I16(obj + OBJ_TIMER) * 4 + 0x10) + OBJ_TIMER) = U16(ANIM_PART);
                        anim_arg_4 = I16(ANIM_FRAME);
                        break;
                    }
                    case 9:
                        U16(obj + OBJ_STATE) &= ~0x8040;
                        U8(obj + OBJ_STATE) |= 0x40;
                        U16(obj + OBJ_STEPS) = 0;
                        n7 = obj;
                        n8 = EFFECT_FRAMES + (I32(EYEBOSS_SET) + 4) * FRAME_SIZE;
                        goto L5;
                    case 10: {
                        U16(obj + OBJ_STATE) &= ~0x8080;
                        U8(obj + OBJ_STATE) |= 0x80;
                        U16(obj + OBJ_STEPS) = 0;
                        U8(obj + OBJ_FLAGS) &= ~2;
                        int32_t spawn_x = I32(obj + OBJ_SPAWN_X);
                        I32(obj + OBJ_X) = (spawn_x & ~0xFF) | (uint8_t)(spawn_x & 0xF0);
                        goto L1;
                    }
                    case 11:
                        U8(obj + OBJ_STATE + 1) &= ~0x81;
                        U8(obj + OBJ_STATE + 1) |= 1;
                        if (ASM0(0x072981 /* rand */) & 1)
                            I32(obj + OBJ_AIM_X) = 4;
                        else
                            I32(obj + OBJ_AIM_X) = -4;
                        I32(obj + OBJ_AIM_Y) = -4;
                        goto L3;
                    case 12: {
                        U8(obj + OBJ_STATE + 1) &= ~0x82;
                        U8(obj + OBJ_STATE + 1) |= 2;
                        U16(obj + OBJ_STEPS) = 0;
                        uint32_t part_n9 = U32(at);
                        U8(part_n9 + OBJ_FLAGS) |= 9;
                        uint32_t part_n10 = U32(at + 0x4);
                        U8(part_n10 + OBJ_FLAGS) |= 9;
                        uint32_t part_n11 = U32(at + 0x8);
                        U8(part_n11 + OBJ_FLAGS) |= 9;
                        uint32_t part_n12 = U32(at + 0xC);
                        U8(part_n12 + OBJ_FLAGS) |= 9;
                        goto L1;
                    }
                    case 13:
                        if (I16(I32(at + 0x10) + OBJ_HITS) <= 0 && I16(I32(at + 0x14) + OBJ_HITS) <= 0) {
                            anim_goto(RANGDA_BANGDA_SCRIPT, obj, 0x8006);
                            goto L4;
                        }
                        U8(obj + OBJ_STATE + 1) &= ~0x84;
                        U8(obj + OBJ_STATE + 1) |= 4;
                        goto L3;
                    }
                    I32(I32(at + I16(obj + OBJ_TIMER) * 4 + 0x10) + 0xF) = anim_arg_4;
                    goto L1;
L5:;
                    object_set_frame(n7, n8);
                    goto L7;
L4:;
                    goto L1;
L3:;
                    U16(obj + OBJ_STEPS) = 0;
                    goto L1;
L2:;
                    e_music_play(n5, 0);
L7:;
                }
            }
L1:;
            I32(PROBE_DY) = -12;
            I32(PROBE_H) = 12;
            I32(PUSH_X) = 0;
            I32(PUSH_Y) = 0;
            if (!(U8(obj + OBJ_STATE) & 1)) {
                if (U8(obj + OBJ_STATE) & 2) {
                    U16(obj + OBJ_STEPS)++;
                    if (I16(obj + OBJ_STEPS) > 63) {
                        U8(obj + OBJ_STATE) &= ~2;
                        U8(obj + OBJ_STATE + 1) |= 0x80;
                        I32(PLAYER) = 3;
                        U8(obj + OBJ_STATE + 1) &= ~0x40;
                        uint32_t part_n13 = U32(at + 0x10);
                        U8(part_n13 + OBJ_FLAGS) &= ~0x10;
                        uint32_t part_n14 = U32(at + 0x14);
                        U8(part_n14 + OBJ_FLAGS) &= ~0x10;
                    }
                    if (I16(obj + OBJ_HITS) > 32 && I16(obj + OBJ_STEPS) > 7)
                        U16(obj + OBJ_HITS) = 1;
                    else if (I16(obj + OBJ_HITS) >= 12) {
                        uint32_t part_n15 = U32(at + 0x10);
                        if (I16(part_n15 + OBJ_HITS) >= 10) {
                            part_n15 = U32(at + 0x14);
                            if (I16(part_n15 + OBJ_HITS) >= 10)
                                goto L8;
                        }
                        U16(part_n15 + OBJ_HITS)++;
                    } else
                        U16(obj + OBJ_HITS)++;
                    e_sound_play(30);
                    goto L8;
                }
                if (U8(obj + OBJ_STATE) & 4) {
                    U16(obj + OBJ_STEPS)++;
                    if (I16(obj + OBJ_STEPS) >= 8) {
                        if (I16(obj + OBJ_STEPS) >= 16) {
                            U8(obj + OBJ_STATE) &= ~4;
                            U8(obj + OBJ_STATE + 1) |= 0x80;
                            uint32_t part_n16 = U32(at + I16(obj + OBJ_TIMER) * 4 + 0x10);
                            U8(part_n16 + OBJ_FLAGS) |= 2;
                            goto L8;
                        }
                        eyeboss_set = I32(EYEBOSS_SET) + 2;
                    } else
                        eyeboss_set = I32(EYEBOSS_SET) + 1;
                    eyeboss_set2 = EFFECT_FRAMES;
                    eyeboss_set = eyeboss_set * FRAME_SIZE;
                } else if (U8(obj + OBJ_STATE) & 8) {
                    U16(obj + OBJ_STEPS)++;
                    if (I16(obj + OBJ_STEPS) >= 8) {
                        if (I16(obj + OBJ_STEPS) >= 16) {
                            U8(obj + OBJ_STATE) &= ~8;
                            U8(obj + OBJ_STATE + 1) |= 0x80;
                            U16(I32(at + I16(obj + OBJ_TIMER) * 4 + 0x10) + OBJ_GIVE) = 0;
                            I32(PALETTE_TYPE) = I32(obj + OBJ_TYPE);
                            n10 = U16(TYPE_BANDS + I32(PALETTE_TYPE) * 4) + I32(RANGDA_COLORS);
                            goto L9;
                        }
                        eyeboss_set2 = I32(EYEBOSS_SET) * FRAME_SIZE;
                    } else
                        eyeboss_set2 = I32(EYEBOSS_SET) * FRAME_SIZE + 88;
                    eyeboss_set = EFFECT_FRAMES;
                } else {
                    if (U8(obj + OBJ_STATE) & 0x10) {
                        if (I16(I32(at + I16(obj + OBJ_TIMER) * 4 + 0x10) + OBJ_STEPS) <= 0) {
                            if (I32(I32(at + I16(obj + OBJ_TIMER) * 4 + 0x10) + 0xF) <= 0) {
                                if (I16(I32(at + I16(obj + OBJ_TIMER) * 4 + 0x10) + OBJ_TIMER) <= 0) {
                                    U8(obj + OBJ_STATE) &= ~0x10;
                                    U8(obj + OBJ_STATE + 1) |= 0x80;
                                    if (U16(obj + OBJ_TIMER)) {
                                        int32_t spawn_x2 = I32(obj + OBJ_SPAWN_X);
                                        n11 = ((spawn_x2 & ~0xFF) | (uint8_t)(spawn_x2 & 0xF0)) + 60;
                                        part_n17 = U32(at + 0x14);
                                    } else {
                                        int32_t spawn_x3 = I32(obj + OBJ_SPAWN_X);
                                        n11 = ((spawn_x3 & ~0xFF) | (uint8_t)(spawn_x3 & 0xF0)) - 60;
                                        part_n17 = U32(at + 0x10);
                                    }
                                    I32(part_n17 + OBJ_X) = n11;
                                    I32(I32(at + I16(obj + OBJ_TIMER) * 4 + 0x10) + OBJ_Y) = I32(obj + OBJ_SPAWN_Y) - 44;
                                } else {
                                    uint32_t part_n18 = U32(at + I16(obj + OBJ_TIMER) * 4 + 0x10);
                                    I32(part_n18 + OBJ_X) -= I32(I32(at + I16(obj + OBJ_TIMER) * 4 + 0x10) + OBJ_AIM_X);
                                    uint32_t part_n19 = U32(at + I16(obj + OBJ_TIMER) * 4 + 0x10);
                                    I32(part_n19 + OBJ_Y) -= I32(I32(at + I16(obj + OBJ_TIMER) * 4 + 0x10) + OBJ_AIM_Y);
                                    uint32_t part_n20 = U32(at + I16(obj + OBJ_TIMER) * 4 + 0x10);
                                    U16(part_n20 + OBJ_TIMER)--;
                                }
                            } else {
                                int32_t n12 = I32(at + I16(obj + OBJ_TIMER) * 4 + 0x10);
                                I32(n12 + 0xF)--;
                            }
                        } else {
                            uint32_t part_n21 = U32(at + I16(obj + OBJ_TIMER) * 4 + 0x10);
                            I32(part_n21 + OBJ_X) += I32(I32(at + I16(obj + OBJ_TIMER) * 4 + 0x10) + OBJ_AIM_X);
                            uint32_t part_n22 = U32(at + I16(obj + OBJ_TIMER) * 4 + 0x10);
                            I32(part_n22 + OBJ_Y) += I32(I32(at + I16(obj + OBJ_TIMER) * 4 + 0x10) + OBJ_AIM_Y);
                            uint32_t part_n23 = U32(at + I16(obj + OBJ_TIMER) * 4 + 0x10);
                            U16(part_n23 + OBJ_STEPS)--;
                        }
                        part_n24 = U32(at + I16(obj + OBJ_TIMER) * 4 + 0x10);
                        eyeboss_set = I32(part_n24 + OBJ_FRAME);
                        goto L10;
                    }
                    if (!(U8(obj + OBJ_STATE) & 0x20)) {
                        if (U8(obj + OBJ_STATE) & 0x40) {
                            U16(obj + OBJ_STEPS)++;
                            if (I16(obj + OBJ_STEPS) >= 6) {
                                if (I16(obj + OBJ_STEPS) >= 12) {
                                    if (I16(obj + OBJ_STEPS) >= 18) {
                                        if (I16(obj + OBJ_STEPS) < 20)
                                            goto L11;
                                        if (I16(obj + OBJ_STEPS) >= 26) {
                                            if (I16(obj + OBJ_STEPS) < 28) {
                                                U8(obj + OBJ_FLAGS) |= 2;
                                                eyeboss_set3 = I32(EYEBOSS_SET) + 7;
                                                goto L12;
                                            }
                                            if (I16(obj + OBJ_STEPS) < 30) {
                                                eyeboss_set3 = I32(EYEBOSS_SET) + 8;
                                                goto L12;
                                            }
                                            U8(obj + OBJ_STATE) &= ~0x40;
                                            U8(obj + OBJ_STATE + 1) |= 0x80;
                                        } else
                                            I32(obj + OBJ_Y) += 2;
                                    }
                                    eyeboss_set3 = I32(EYEBOSS_SET) + 6;
                                    goto L12;
                                }
L11:;
                                eyeboss_set3 = I32(EYEBOSS_SET) + 5;
L12:;
                                n13 = EFFECT_FRAMES;
                                eyeboss_set3 = eyeboss_set3 * FRAME_SIZE;
                            } else {
                                n13 = I32(EYEBOSS_SET) * FRAME_SIZE + 0x160;
                                eyeboss_set3 = EFFECT_FRAMES;
                            }
                            eyeboss_set3 += n13;
                        } else {
                            eyeboss_set3 = EFFECT_FRAMES + (I32(EYEBOSS_SET) + 6) * FRAME_SIZE;
                            if (!(U8(obj + OBJ_STATE) & 0x80)) {
                                if (!(U8(obj + OBJ_STATE + 1) & 1)) {
                                    int32_t n14 = EFFECT_FRAMES + (I32(EYEBOSS_SET) + 16) * FRAME_SIZE;
                                    if (!(U8(obj + OBJ_STATE + 1) & 2)) {
                                        if (!(U8(obj + OBJ_STATE + 1) & 4))
                                            goto L8;
                                        uint32_t part_n25 = U32(at);
                                        I32(part_n25 + OBJ_X) -= 2;
                                        object_set_frame(I32(at), n14);
                                        uint32_t part_n26 = U32(at + 0x4);
                                        I32(part_n26 + OBJ_X) -= 2;
                                        object_set_frame(I32(at + 0x4), EFFECT_FRAMES + (I32(EYEBOSS_SET) + 16) * FRAME_SIZE);
                                        uint32_t part_n27 = U32(at + 0x8);
                                        I32(part_n27 + OBJ_X) += 2;
                                        object_set_frame(I32(at + 0x8), EFFECT_FRAMES + (I32(EYEBOSS_SET) + 16) * FRAME_SIZE);
                                        uint32_t part_n28 = U32(at + 0xC);
                                        I32(part_n28 + OBJ_X) += 2;
                                        object_set_frame(I32(at + 0xC), EFFECT_FRAMES + (I32(EYEBOSS_SET) + 16) * FRAME_SIZE);
                                        U16(obj + OBJ_STEPS)++;
                                        if (I16(obj + OBJ_STEPS) < 48)
                                            goto L8;
                                        U8(obj + OBJ_STATE + 1) &= ~0x84;
                                        U8(obj + OBJ_STATE + 1) |= 0x80;
                                        uint32_t part_n29 = U32(at);
                                        U8(part_n29 + OBJ_FLAGS) &= ~9;
                                        uint32_t part_n30 = U32(at + 0x4);
                                        U8(part_n30 + OBJ_FLAGS) &= ~9;
                                        uint32_t part_n31 = U32(at + 0x8);
                                        U8(part_n31 + OBJ_FLAGS) &= ~9;
                                        uint32_t part_n32 = U32(at + 0xC);
                                        U8(part_n32 + OBJ_FLAGS) &= ~9;
                                        goto L8;
                                    }
                                    uint32_t part_n33 = U32(at);
                                    I32(part_n33 + OBJ_X) += 2;
                                    object_set_frame(I32(at), n14);
                                    uint32_t part_n34 = U32(at + 0x4);
                                    I32(part_n34 + OBJ_X) += 2;
                                    object_set_frame(I32(at + 0x4), EFFECT_FRAMES + (I32(EYEBOSS_SET) + 16) * FRAME_SIZE);
                                    uint32_t part_n35 = U32(at + 0x8);
                                    I32(part_n35 + OBJ_X) -= 2;
                                    object_set_frame(I32(at + 0x8), EFFECT_FRAMES + (I32(EYEBOSS_SET) + 16) * FRAME_SIZE);
                                    uint32_t part_n36 = U32(at + 0xC);
                                    I32(part_n36 + OBJ_X) -= 2;
                                    object_set_frame(I32(at + 0xC), EFFECT_FRAMES + (I32(EYEBOSS_SET) + 16) * FRAME_SIZE);
                                    U16(obj + OBJ_STEPS)++;
                                    if (I16(obj + OBJ_STEPS) < 48)
                                        goto L8;
                                    U8(obj + OBJ_STATE + 1) &= ~0x82;
                                    goto L13;
                                }
                                I32(obj + OBJ_X) += I32(obj + OBJ_AIM_X);
                                I32(obj + OBJ_Y) += I32(obj + OBJ_AIM_Y);
                                object_set_frame(obj, eyeboss_set3);
                                if ((I32(obj + OBJ_AIM_X) < 0 && I32(obj + OBJ_LEFT) <= I32(I32(at) + OBJ_RIGHT)) || (I32(obj + OBJ_AIM_X) > 0 && I32(obj + OBJ_RIGHT) >= I32(I32(at + 0x8) + OBJ_LEFT))) {
                                    I32(obj + OBJ_AIM_X) = -I32(obj + OBJ_AIM_X);
                                    U16(obj + OBJ_STEPS)++;
                                }
                                if ((I32(obj + OBJ_AIM_Y) < 0 && I32(obj + OBJ_TOP) <= I32(obj + OBJ_CHECK_TOP)) || (I32(obj + OBJ_AIM_Y) > 0 && I32(obj + OBJ_CHECK_BOTTOM) + 8 <= I32(obj + OBJ_BOTTOM))) {
                                    I32(obj + OBJ_AIM_Y) = -I32(obj + OBJ_AIM_Y);
                                    U16(obj + OBJ_STEPS)++;
                                }
                                int32_t spawn_x4 = I32(obj + OBJ_SPAWN_X);
                                int32_t n15 = spawn_x4 & 0xF0;
                                if ((uint32_t)(((spawn_x4 & ~0xFF) | (uint8_t)n15) - 3) >= U32(obj + OBJ_X) || (uint32_t)(((spawn_x4 & ~0xFF) | (uint8_t)n15) + 3) <= U32(obj + OBJ_X) || I16(obj + OBJ_STEPS) <= 5)
                                    goto L8;
                                U8(obj + OBJ_STATE + 1) &= ~0x81;
                                U8(obj + OBJ_STATE + 1) |= 0x80;
                                int32_t spawn_x5 = I32(obj + OBJ_SPAWN_X);
                                I32(obj + OBJ_X) = (spawn_x5 & ~0xFF) | (uint8_t)(spawn_x5 & 0xF0);
                                goto L8;
                            }
                            int32_t y = I32(obj + OBJ_Y);
                            int32_t spawn_y = I32(obj + OBJ_SPAWN_Y);
                            if (y >= spawn_y) {
                                if (y <= spawn_y) {
                                    U16(obj + OBJ_STEPS)++;
                                    if (I16(obj + OBJ_STEPS) >= 6) {
                                        eyeboss_set3 = EFFECT_FRAMES + (I32(EYEBOSS_SET) + 4) * FRAME_SIZE;
                                        if (I16(obj + OBJ_STEPS) >= 12) {
                                            eyeboss_set = EFFECT_FRAMES + (I32(EYEBOSS_SET) + 3) * FRAME_SIZE;
                                            if (I16(obj + OBJ_STEPS) >= 18) {
                                                if (I16(obj + OBJ_STEPS) < 20)
                                                    goto L14;
                                                U16(obj + OBJ_STATE) &= ~0x8080;
                                                U8(obj + OBJ_STATE + 1) |= 0x80;
                                            }
                                            goto L15;
                                        }
                                    } else
                                        eyeboss_set3 = EFFECT_FRAMES + (I32(EYEBOSS_SET) + 5) * FRAME_SIZE;
                                } else
                                    I32(obj + OBJ_Y)--;
                            } else
                                I32(obj + OBJ_Y)++;
                        }
L14:;
                        eyeboss_set = eyeboss_set3;
L15:;
                        part_n24 = obj;
                        goto L10;
                    }
                    U16(obj + OBJ_STEPS)++;
                    if (U16(obj + OBJ_STEPS) != 4) {
                        if (I16(obj + OBJ_STEPS) < I32(I32(at + I16(obj + OBJ_TIMER) * 4 + 0x10) + 0xF))
                            goto L8;
                        U8(obj + OBJ_STATE) &= ~0x20;
                        goto L13;
                    }
                    I32(SPAWNER + OBJ_X) = I32(I32(at + I16(obj + OBJ_TIMER) * 4 + 0x10) + OBJ_X);
                    I32(SPAWNER + OBJ_Y) = I32(I32(at + I16(obj + OBJ_TIMER) * 4 + 0x10) + OBJ_Y);
                    int32_t i = 0;
                    for (;;) {
                        uint32_t part_n37 = U32(at + I16(obj + OBJ_TIMER) * 4 + 0x10);
                        if (i >= I16(part_n37 + OBJ_TIMER))
                            goto L8;
                        int32_t steps = U16(part_n37 + OBJ_STEPS);
                        int32_t n16 = I32(AIM_DIRECTIONS + (int16_t)steps * 8);
                        I32(SPAWNER + OBJ_AIM_X) = n16 + n16 * 4;
                        int32_t n17 = I32(AIM_DIRECTIONS_Y + (int16_t)steps * 8);
                        I32(SPAWNER + OBJ_AIM_Y) = n17 + n17 * 4;
                        object_spawn(SPAWNER, 99);
                        uint32_t part_n38 = U32(at + I16(obj + OBJ_TIMER) * 4 + 0x10);
                        U16(part_n38 + OBJ_STEPS) = (uint8_t)((U16(part_n38 + OBJ_STEPS) + 1) & 0xF);
                        i++;
                    }
                }
                part_n24 = U32(at + I16(obj + OBJ_TIMER) * 4 + 0x10);
                eyeboss_set += eyeboss_set2;
L10:;
                object_set_frame(part_n24, eyeboss_set);
                goto L8;
            }
            I32(PALETTE_TYPE) = I32(obj + OBJ_TYPE);
            U16(obj + OBJ_STEPS)++;
            if (I16(obj + OBJ_STEPS) >= 4) {
                if (I16(obj + OBJ_STEPS) >= 8) {
                    if (I16(obj + OBJ_STEPS) >= 12) {
                        if (I16(obj + OBJ_STEPS) >= 16) {
                            U8(obj + OBJ_STATE) &= ~1;
                            goto L13;
                        }
                        palette_set_band(60, 3);
                        palette_set_band(U16(TYPE_BANDS + I32(PALETTE_TYPE) * 4) + 5, U16(TYPE_BANDS + 2 + I32(PALETTE_TYPE) * 4));
                        I32(RANGDA_COLORS) = 5;
                        goto L8;
                    }
                    palette_set_band(59, 3);
                    n10 = U16(TYPE_BANDS + I32(PALETTE_TYPE) * 4) + 2;
                } else {
                    palette_set_band(58, 3);
                    n10 = U16(TYPE_BANDS + I32(PALETTE_TYPE) * 4) + 1;
                }
            } else {
                palette_set_band(57, 3);
                n10 = U16(TYPE_BANDS + I32(PALETTE_TYPE) * 4);
            }
L9:;
            palette_set_band(n10, U16(TYPE_BANDS + 2 + I32(PALETTE_TYPE) * 4));
            goto L8;
L13:;
            U8(obj + OBJ_STATE + 1) |= 0x80;
L8:;
            if (I16(obj + OBJ_HITS) < 0)
                U16(obj + OBJ_HITS) = 0;
            uint32_t part_n39 = U32(at + 0x10);
            if (I16(part_n39 + OBJ_HITS) < 0)
                U16(part_n39 + OBJ_HITS) = 0;
            uint32_t part_n40 = U32(at + 0x14);
            if (I16(part_n40 + OBJ_HITS) < 0)
                U16(part_n40 + OBJ_HITS) = 0;
            int32_t n18 = I16(I32(at + 0x14) + OBJ_HITS) + (I16(obj + OBJ_HITS) + I16(I32(at + 0x10) + OBJ_HITS));
            if (n18 <= 32)
                meter_draw(0x12C, 56, n18, 32, BOSS_BAR_FRAME);
            rangda_flash(obj);
            rangda_flash(I32(at + 0x10));
            rangda_flash(I32(at + 0x14));
            object_hurt_player(obj);
            uint32_t part_n41 = U32(at + 0x10);
            if (U8(part_n41 + OBJ_FLAGS) & 2)
                object_hurt_player(part_n41);
            uint32_t part_n42 = U32(at + 0x14);
            if (U8(part_n42 + OBJ_FLAGS) & 2)
                object_hurt_player(part_n42);
        }
    } else if (I32(PLAYER + OBJ_X) > I32(obj + OBJ_CHECK_LEFT) && !U16(CAMERA_SLIDING)) {
        int32_t type5 = I32(obj + OBJ_TYPE);
        I32(PALETTE_TYPE) = type5;
        palette_set_band(-1, U16(TYPE_BANDS + 2 + type5 * 4));
        int32_t palette_type = I32(PALETTE_TYPE);
        palette_set_band(U16(TYPE_BANDS + palette_type * 4) + 6, U16(TYPE_BANDS + 2 + palette_type * 4) + 1);
        object_reset(obj, obj, 0x79, EFFECT_FRAMES + I32(EYEBOSS_SET) * FRAME_SIZE, 33);
        U8(obj + OBJ_FLAGS) |= 0x88;
        U16(obj + OBJ_STATE) = 0;
        U8(obj + OBJ_STATE + 1) |= 0xC0;
        U16(obj + OBJ_WEAPON) = 7;
        U16(obj + OBJ_DAMAGE) = 6;
        int32_t spawn_x6 = I32(obj + OBJ_SPAWN_X);
        I32(obj + OBJ_X) = (spawn_x6 & ~0xFF) | (uint8_t)(spawn_x6 & 0xF0);
        I32(obj + OBJ_Y) = I32(obj + OBJ_SPAWN_Y);
        U8(obj + OBJ_FACING) = 0;
        object_set_frame(obj, EFFECT_FRAMES + (I32(EYEBOSS_SET) + 3) * FRAME_SIZE);
        I32(I32(at + 0x10)) = 0x79;
        uint32_t part_n43 = U32(at + 0x10);
        U8(part_n43 + OBJ_FLAGS) |= 0x88;
        U16(I32(at + 0x10) + OBJ_STATE) = 0;
        U16(I32(at + 0x10) + OBJ_WEAPON) = 7;
        U16(I32(at + 0x10) + OBJ_HITS) = 0;
        U16(I32(at + 0x10) + OBJ_DAMAGE) = 6;
        U16(I32(at + 0x10) + OBJ_GIVE) = 0;
        uint32_t part_n44 = U32(at + 0x10);
        U8(part_n44 + OBJ_FLAGS) |= 0x10;
        int32_t spawn_x7 = I32(obj + OBJ_SPAWN_X);
        I32(I32(at + 0x10) + OBJ_X) = ((spawn_x7 & ~0xFF) | (uint8_t)(spawn_x7 & 0xF0)) - 60;
        I32(I32(at + 0x10) + OBJ_Y) = I32(obj + OBJ_SPAWN_Y) - 44;
        U8(I32(at + 0x10) + OBJ_FACING) = 0;
        object_set_frame(I32(at + 0x10), EFFECT_FRAMES + I32(EYEBOSS_SET) * FRAME_SIZE);
        I32(I32(at + 0x14)) = 0x79;
        uint32_t part_n45 = U32(at + 0x14);
        U8(part_n45 + OBJ_FLAGS) |= 0x88;
        U16(I32(at + 0x14) + OBJ_STATE) = 0;
        U16(I32(at + 0x14) + OBJ_WEAPON) = 7;
        U16(I32(at + 0x14) + OBJ_HITS) = 0;
        U16(I32(at + 0x14) + OBJ_GIVE) = 0;
        U16(I32(at + 0x14) + OBJ_DAMAGE) = 6;
        uint32_t part_n46 = U32(at + 0x14);
        U8(part_n46 + OBJ_FLAGS) |= 0x10;
        int32_t spawn_x8 = I32(obj + OBJ_SPAWN_X);
        I32(I32(at + 0x14) + OBJ_X) = ((spawn_x8 & ~0xFF) | (uint8_t)(spawn_x8 & 0xF0)) + 60;
        I32(I32(at + 0x14) + OBJ_Y) = I32(obj + OBJ_SPAWN_Y) - 44;
        U8(I32(at + 0x14) + OBJ_FACING) = 0;
        object_set_frame(I32(at + 0x14), EFFECT_FRAMES + I32(EYEBOSS_SET) * FRAME_SIZE);
        I32(I32(at)) = 0x79;
        U16(I32(at) + OBJ_FLAGS) = 0;
        U16(I32(at) + OBJ_STATE) = 0;
        I32(I32(at) + OBJ_X) = I32(obj + OBJ_CHECK_LEFT) - 96;
        I32(I32(at) + OBJ_Y) = I32(obj + OBJ_CHECK_TOP);
        U8(I32(at) + OBJ_FACING) = 0;
        I32(I32(at) + OBJ_RIGHT) = I32(obj + OBJ_CHECK_LEFT) + 95;
        I32(I32(at + 0x4)) = 0x79;
        U16(I32(at + 0x4) + OBJ_FLAGS) = 0;
        U16(I32(at + 0x4) + OBJ_STATE) = 0;
        I32(I32(at + 0x4) + OBJ_X) = I32(obj + OBJ_CHECK_LEFT) - 96;
        I32(I32(at + 0x4) + OBJ_Y) = I32(obj + OBJ_CHECK_TOP) + 80;
        U8(I32(at + 0x4) + OBJ_FACING) = 0;
        I32(I32(at + 0x8)) = 0x79;
        U16(I32(at + 0x8) + OBJ_FLAGS) = 0;
        U16(I32(at + 0x8) + OBJ_STATE) = 0;
        I32(I32(at + 0x8) + OBJ_X) = I32(obj + OBJ_CHECK_RIGHT) + 96;
        I32(I32(at + 0x8) + OBJ_Y) = I32(obj + OBJ_CHECK_TOP);
        U8(I32(at + 0x8) + OBJ_FACING) = 0x80;
        I32(I32(at + 0x8) + OBJ_LEFT) = I32(obj + OBJ_CHECK_RIGHT) - 95;
        I32(I32(at + 0xC)) = 0x79;
        U16(I32(at + 0xC) + OBJ_FLAGS) = 0;
        U16(I32(at + 0xC) + OBJ_STATE) = 0;
        I32(I32(at + 0xC) + OBJ_X) = I32(obj + OBJ_CHECK_RIGHT) + 96;
        I32(I32(at + 0xC) + OBJ_Y) = I32(obj + OBJ_CHECK_TOP) + 80;
        U8(I32(at + 0xC) + OBJ_FACING) = 0x80;
        U16(CAMERA_FREE) = 0;
        U16(CAMERA_FREE_Y) = 0;
    }
    FREE(FRAME);
}
#undef FRAME

/* boss of Sigma 3 */
void enemy_7A_d_rex(uint32_t obj)
{
    uint32_t part1 = obj + OBJ_SIZE;
    uint32_t part2 = obj + 2 * OBJ_SIZE;
    uint32_t part3 = obj + 3 * OBJ_SIZE;
    int32_t random2 = 0, y = 0, n = 0, n2 = 0, drex_set2 = 0, n3 = 0, random4 = 0, n4 = 0;
    int32_t y2 = 0, palette_type = 0, n5 = 0, n6 = 0, drex_set4 = 0, n7 = 0, n8 = 0, check_left = 0;
    int32_t n12 = 0, aim_x = 0, n13 = 0;

    if (U8(obj + OBJ_FLAGS) & 0x80) {
        if (I16(obj + OBJ_HITS) <= 0) {
            if (U8(obj + OBJ_FLAGS) & 0x10) {
                if (I32(obj + 0xF) >= 96) {
                    if (I32(obj + 0xF) >= 0x80) {
                        I32(LIGHT_NEXT) = 15;
                        int32_t i = 0;
                        uint32_t part_ = obj;
                        while (i < I32(TYPE_SLOTS + I32(obj + OBJ_TYPE) * 4)) {
                            U16(part_ + OBJ_FLAGS) = 0;
                            U16(part_ + OBJ_STATE) = 0;
                            i++;
                            part_ += OBJ_SIZE;
                        }
                        U8(STAGES_DONE_HIGH) |= 8;
                        I32(PLAYER) = 14;
                        I32(PLAYER + OBJ_ANIM_STEP) = 0;
                    } else {
                        I32(LIGHT_NEXT) = ((I32(obj + 0xF) - 96) >> 1) + 32;
                        I32(obj + 0xF)++;
                    }
                } else {
                    if (I32(obj + 0xF) <= 79) {
                        if (I32(obj + 0xF) <= 47) {
                            if (U8(obj + 0xF) & 1) {
                                int32_t random = ASM0(0x072981 /* rand */) & 0x3F;
                                I32(SPAWNER + OBJ_X) = I32(obj + OBJ_X) + random - 32;
                                random2 = ASM0(0x072981 /* rand */) & 0x3F;
                                random2 -= 32;
                                y = I32(obj + OBJ_Y);
                            } else {
                                int32_t random3 = ASM0(0x072981 /* rand */) & 0x3F;
                                I32(SPAWNER + OBJ_X) = I32(part3 + OBJ_X) + random3 - 32;
                                random2 = ASM0(0x072981 /* rand */) & 0x3F;
                                random2 -= 32;
                                y = I32(part3 + OBJ_Y);
                            }
                            I32(SPAWNER + OBJ_Y) = y + random2;
                            object_spawn(SPAWNER, 0);
                        } else {
                            I32(LIGHT_NEXT) = ((79 - I32(obj + 0xF)) >> 1) + 32;
                            if (I32(obj + 0xF) == 56)
                                e_sound_play(0x73);
                        }
                    } else {
                        U8(obj + OBJ_FLAGS) &= ~8;
                        U8(part3 + OBJ_FLAGS) &= ~8;
                    }
                    I32(obj + 0xF)++;
                }
            } else {
                I32(obj + 0xF) = 0;
                U8(obj + OBJ_FLAGS) |= 0x10;
                U8(part1 + OBJ_FLAGS) &= ~8;
                U8(part2 + OBJ_FLAGS) &= ~8;
                I32(SHAKE_TIME) = 0;
                e_music_set_volume(0, 0x3E8);
            }
        } else {
            if (U8(obj + OBJ_STATE + 1) & 0x80) {
                e_anim_run(D_REX_SCRIPT, obj);
                int32_t anim_cmd = U16(ANIM_CMD) - 1;
                if ((uint16_t)anim_cmd <= 15) {
                    switch ((uint16_t)anim_cmd) {
                    case 0:
                        if (I32(PLAYER) != 3)
                            goto L1;
                        I32(PLAYER) = 13;
                        I32(obj + OBJ_ANIM_STEP)++;
                        n = 1;
                        goto L2;
                    case 1:
                        U8(obj + OBJ_STATE + 1) &= ~0x80;
                        U8(obj + OBJ_STATE) |= 2;
                        goto L3;
                    case 2:
                        U8(obj + OBJ_STATE + 1) &= ~0x80;
                        U8(obj + OBJ_STATE) |= 1;
                        goto L3;
                    case 3:
                        I32(PLAYER) = 3;
                        U8(part3 + OBJ_STATE) |= 9;
                        U16(part3 + OBJ_STEPS) = 0;
                        n = 7;
                        goto L2;
                    case 4:
                        U8(obj + OBJ_STATE + 1) &= ~0x80;
                        U8(obj + OBJ_STATE) |= 4;
                        goto L3;
                    case 5:
                        U8(obj + OBJ_STATE + 1) &= ~0x80;
                        U8(obj + OBJ_STATE) |= 8;
                        U16(obj + OBJ_STEPS) = 0;
                        U8(part3 + OBJ_STATE) &= ~0xA;
                        U8(part3 + OBJ_STATE) |= 2;
                        U16(part3 + OBJ_STEPS) = 0;
                        goto L1;
                    case 6:
                        U8(obj + OBJ_STATE + 1) &= ~0x80;
                        U8(obj + OBJ_STATE) |= 0x10;
                        goto L3;
                    case 7:
                        U8(obj + OBJ_STATE + 1) &= ~0x80;
                        U8(obj + OBJ_STATE) |= 0x20;
                        U16(obj + OBJ_STEPS) = 0;
                        if (I32(CAMERA_X) + 0xA0 <= I32(obj + OBJ_X)) {
                            n2 = -2;
                            goto L4;
                        }
                        n2 = 2;
                        goto L4;
                    case 8:
                        U8(obj + OBJ_STATE + 1) &= ~0x80;
                        U8(obj + OBJ_STATE) |= 0x40;
                        U16(obj + OBJ_STEPS) = 0;
                        if (I32(CAMERA_X) + 0xA0 <= I32(obj + OBJ_X)) {
                            n2 = -3;
                            goto L4;
                        }
                        n2 = 2;
                        goto L4;
                    case 9:
                        U16(obj + OBJ_STATE) &= ~0x8080;
                        U8(obj + OBJ_STATE) |= 0x80;
                        goto L3;
                    case 10:
                        if (I32(obj + OBJ_X) < I32(obj + OBJ_SPAWN_X)) {
                            U16(obj + OBJ_STATE) &= ~0x8020;
                            U8(obj + OBJ_STATE) |= 0x20;
                            U16(obj + OBJ_STEPS) = 0;
                            I32(obj + OBJ_AIM_X) = 2;
                            if (I16(obj + OBJ_HITS) < 16)
                                I32(obj + OBJ_AIM_X) = 4;
                        }
                        U8(part3 + OBJ_STATE) &= ~0xE;
                        U8(part3 + OBJ_STATE) |= 8;
                        if (I16(obj + OBJ_HITS) >= 16)
                            goto L5;
                        break;
                    case 11:
                        if (I32(part3 + OBJ_X) != I32(obj + OBJ_X))
                            goto L1;
                        U8(obj + OBJ_STATE + 1) &= ~0x81;
                        U8(obj + OBJ_STATE + 1) |= 1;
                        U16(obj + OBJ_STEPS) = 0;
                        I32(obj + OBJ_ANIM_STEP)++;
                        goto L1;
                    case 12:
                        U8(obj + OBJ_STATE + 1) &= ~0x82;
                        U8(obj + OBJ_STATE + 1) |= 2;
                        U16(obj + OBJ_STEPS) = 0;
                        U8(part1 + OBJ_FLAGS) |= 8;
                        I32(part1 + OBJ_X) = I32(obj + OBJ_BOXES + 0x28);
                        I32(part1 + OBJ_Y) = I32(obj + OBJ_BOXES + 0x2C);
                        U8(part1 + OBJ_FACING) = 0;
                        object_set_frame(part1, EFFECT_FRAMES + (I32(DREX_SET) + 4) * FRAME_SIZE);
                        I32(part2 + OBJ_X) = I32(obj + OBJ_BOXES + 0x28);
                        I32(part2 + OBJ_Y) = I32(obj + OBJ_BOXES + 0x2C);
                        U8(part2 + OBJ_FACING) = 0;
                        goto L1;
                    case 13:
                        U8(obj + OBJ_STATE + 1) &= ~0x84;
                        U8(obj + OBJ_STATE + 1) |= 4;
                        U16(obj + OBJ_STEPS) = 0;
                        U16(part2 + OBJ_TIMER) = 0;
                        object_aim_at(part1, I32(PLAYER + OBJ_X), I32(PLAYER + OBJ_Y), 14);
                        e_sound_play(49);
                        goto L1;
                    case 14:
                        U8(obj + OBJ_STATE + 1) &= ~0x88;
                        U8(obj + OBJ_STATE + 1) |= 8;
                        U16(obj + OBJ_STEPS) = 0;
                        I32(obj + OBJ_AIM_X) = 2;
                        if (I16(obj + OBJ_HITS) < 16)
                            I32(obj + OBJ_AIM_X) = 4;
                        U8(part3 + OBJ_STATE) &= ~0xE;
                        U8(part3 + OBJ_STATE) |= 8;
                        if (I16(obj + OBJ_HITS) >= 16)
                            goto L5;
                        break;
                    case 15:
                        U8(obj + OBJ_STATE + 1) &= ~0x90;
                        U8(obj + OBJ_STATE + 1) |= 0x10;
                        U16(obj + OBJ_STEPS) = 0;
                        U16(obj + OBJ_TIMER) = 0;
                        U16(obj + OBJ_DAMAGE) = 10;
                        I32(obj + OBJ_SPEED_Y) = 0;
                        goto L1;
                    }
                    I32(part3 + OBJ_AIM_X) = 4;
                    goto L1;
L5:;
                    I32(part3 + OBJ_AIM_X) = 2;
                    goto L1;
L4:;
                    I32(obj + OBJ_AIM_X) = n2;
                    if (I16(obj + OBJ_HITS) >= 16)
                        goto L1;
                    I32(obj + OBJ_AIM_X) = n2 + n2;
                    goto L1;
L3:;
                    U16(obj + OBJ_STEPS) = 0;
                    goto L1;
L2:;
                    e_music_play(n, 0);
                }
            }
L1:;
            int32_t frame_count = I32(FRAME_COUNT) & 0x7F;
            int32_t drex_set = I32(DREX_SET);
            if (frame_count >= 4) {
                if (frame_count >= 8) {
                    if (frame_count < 12)
                        goto L6;
                    drex_set2 = I32(DREX_SET) * FRAME_SIZE;
                } else
                    drex_set2 = I32(DREX_SET) * FRAME_SIZE + 0xB0;
                U32(obj + OBJ_FRAME) = EFFECT_FRAMES + drex_set2;
                goto L7;
            }
L6:;
            U32(obj + OBJ_FRAME) = EFFECT_FRAMES + (drex_set + 1) * FRAME_SIZE;
L7:;
            I32(PROBE_DY) = -12;
            I32(PROBE_H) = 12;
            I32(PROBE_DX) = -16;
            I32(PROBE_W) = 16;
            I32(PUSH_X) = 0;
            I32(PUSH_Y) = 0;
            if (!(U8(obj + OBJ_STATE) & 2)) {
                if (U8(obj + OBJ_STATE) & 1) {
                    U16(obj + OBJ_STEPS)++;
                    if (I16(obj + OBJ_STEPS) > 63) {
                        U8(obj + OBJ_STATE) &= ~1;
                        U8(obj + OBJ_STATE + 1) |= 0x80;
                        I32(PLAYER) = 3;
                    }
                    if (I16(obj + OBJ_HITS) > 32 && I16(obj + OBJ_STEPS) > 7) {
                        U16(obj + OBJ_HITS) = 1;
                        n3 = 30;
                        goto L8;
                    }
                    if (I16(obj + OBJ_HITS) >= 32)
                        goto L9;
                    U16(obj + OBJ_HITS)++;
                    n3 = 30;
                    goto L8;
                }
                if (!(U8(obj + OBJ_STATE) & 4)) {
                    if (!(U8(obj + OBJ_STATE) & 0xC)) {
                        if (U8(obj + OBJ_STATE) & 0x10) {
                            U16(obj + OBJ_STEPS)++;
                            if (I16(obj + OBJ_STEPS) <= 15)
                                goto L9;
                            U8(obj + OBJ_STATE) &= ~0x10;
                            U8(obj + OBJ_STATE + 1) |= 0x80;
                            if (I16(part2 + OBJ_TIMER) >= 0x80)
                                random4 = ASM0(0x072981 /* rand */) & 0xFF;
                            else {
                                random4 = ASM0(0x072981 /* rand */);
                                random4 = random4 % 0xA0;
                            }
                            if (random4 >= 72) {
                                if (random4 >= 0xA0)
                                    n4 = 0x8005;
                                else
                                    n4 = 0x8004;
                            } else
                                n4 = 0x8003;
                        } else {
                            if (!(U8(obj + OBJ_STATE) & 0x20)) {
                                if (U8(obj + OBJ_STATE) & 0x40) {
                                    I32(obj + OBJ_X) += I32(obj + OBJ_AIM_X);
                                    I32(obj + OBJ_Y)++;
                                    object_set_frame(obj, U32(obj + OBJ_FRAME));
                                    if (I32(obj + OBJ_CHECK_BOTTOM) - 56 > I32(obj + OBJ_Y) && I32(obj + OBJ_CHECK_LEFT) + 48 < I32(obj + OBJ_X) && I32(obj + OBJ_X) < I32(obj + OBJ_SPAWN_X))
                                        goto L9;
                                    U16(obj + OBJ_STATE) &= ~0x8040;
                                    goto L10;
                                }
                                if (U8(obj + OBJ_STATE) & 0x80) {
                                    I32(obj + OBJ_X) -= I32(obj + OBJ_AIM_X);
                                    I32(obj + OBJ_Y)--;
                                    object_set_frame(obj, U32(obj + OBJ_FRAME));
                                    if (I32(obj + OBJ_CHECK_TOP) + 40 < I32(obj + OBJ_Y))
                                        goto L9;
                                    U16(obj + OBJ_STATE) &= ~0x8080;
                                    goto L11;
                                }
                                if (U8(obj + OBJ_STATE + 1) & 1) {
                                    I32(obj + OBJ_Y)++;
                                    object_set_frame(obj, U32(obj + OBJ_FRAME));
                                    if (I32(part3 + OBJ_Y) - 64 > I32(obj + OBJ_Y))
                                        goto L9;
                                    U8(obj + OBJ_STATE + 1) &= ~0x81;
                                    U8(obj + OBJ_STATE + 1) |= 0x80;
                                    U16(obj + OBJ_STEPS) = 0;
                                    y2 = I32(part3 + OBJ_Y) - 64;
                                    goto L12;
                                }
                                if (U8(obj + OBJ_STATE + 1) & 2) {
                                    int32_t type = I32(obj + OBJ_TYPE);
                                    I32(PALETTE_TYPE) = type;
                                    if (I16(obj + OBJ_STEPS) >= 24 && I16(obj + OBJ_STEPS) < 64) {
                                        palette_type = type << 2;
                                        if (!(U8(obj + OBJ_STEPS) & 2)) {
                                            palette_set_band(U16(TYPE_BANDS + palette_type), U16(TYPE_BANDS + 2 + palette_type));
                                            int32_t palette_type2 = I32(PALETTE_TYPE);
                                            n5 = U16(TYPE_BANDS + palette_type2 * 4) + 1;
                                            n6 = U16(TYPE_BANDS + 2 + palette_type2 * 4) + 1;
                                            goto L13;
                                        }
                                    } else {
                                        palette_type = I32(PALETTE_TYPE) << 2;
                                        if (U8(obj + OBJ_STEPS) & 6) {
                                            palette_set_band(U16(TYPE_BANDS + palette_type), U16(TYPE_BANDS + 2 + palette_type));
                                            int32_t palette_type3 = I32(PALETTE_TYPE);
                                            n5 = U16(TYPE_BANDS + palette_type3 * 4) + 1;
                                            n6 = U16(TYPE_BANDS + 2 + palette_type3 * 4) + 1;
                                            goto L13;
                                        }
                                    }
                                    palette_set_band(U16(TYPE_BANDS + palette_type) + 2, U16(TYPE_BANDS + 2 + palette_type));
                                    int32_t palette_type4 = I32(PALETTE_TYPE);
                                    n5 = U16(TYPE_BANDS + palette_type4 * 4) + 3;
                                    n6 = U16(TYPE_BANDS + 2 + palette_type4 * 4) + 1;
L13:;
                                    palette_set_band(n5, n6);
                                    U16(obj + OBJ_STEPS)++;
                                    if (I16(obj + OBJ_STEPS) >= 16) {
                                        int32_t drex_set3 = I32(DREX_SET);
                                        if (I16(obj + OBJ_STEPS) >= 32) {
                                            if (I16(obj + OBJ_STEPS) >= 48) {
                                                if (I16(obj + OBJ_STEPS) >= 64) {
                                                    if (I16(obj + OBJ_STEPS) >= 80) {
                                                        U8(obj + OBJ_STATE + 1) &= ~0x82;
                                                        U8(obj + OBJ_STATE + 1) |= 0x80;
                                                        U16(obj + OBJ_STEPS) = 0;
                                                        int32_t palette_type5 = I32(PALETTE_TYPE);
                                                        palette_set_band(U16(TYPE_BANDS + palette_type5 * 4), U16(TYPE_BANDS + 2 + palette_type5 * 4));
                                                        int32_t palette_type6 = I32(PALETTE_TYPE);
                                                        palette_set_band(U16(TYPE_BANDS + palette_type6 * 4) + 1, U16(TYPE_BANDS + 2 + palette_type6 * 4) + 1);
                                                        goto L14;
                                                    }
                                                    if (U8(obj + OBJ_STEPS) & 2)
                                                        U8(part2 + OBJ_FLAGS) |= 8;
                                                    else
                                                        U8(part2 + OBJ_FLAGS) &= ~8;
                                                    object_set_frame(part2, EFFECT_FRAMES + (I32(DREX_SET) + 16) * FRAME_SIZE);
                                                    drex_set4 = I32(DREX_SET) + 12;
                                                    n7 = ((I16(obj + OBJ_STEPS) >> 2) & 1) + 2;
                                                    goto L15;
                                                }
                                                if (U8(obj + OBJ_STEPS) & 2)
                                                    U8(part2 + OBJ_FLAGS) |= 8;
                                                else
                                                    U8(part2 + OBJ_FLAGS) &= ~8;
                                                object_set_frame(part2, EFFECT_FRAMES + (I32(DREX_SET) + 15) * FRAME_SIZE);
                                                drex_set4 = I32(DREX_SET) + 12;
                                                n7 = (I16(obj + OBJ_STEPS) >> 2) & 1;
                                                goto L15;
                                            }
                                            n8 = ((I16(obj + OBJ_STEPS) >> 1) & 1) + 2;
                                        } else {
                                            U8(part2 + OBJ_FLAGS) |= 8;
                                            n8 = (I16(obj + OBJ_STEPS) >> 1) & 1;
                                        }
                                        object_set_frame(part2, EFFECT_FRAMES + (drex_set3 + n8 + 8) * FRAME_SIZE);
                                        drex_set4 = I32(DREX_SET) + 6;
                                        n7 = (I16(obj + OBJ_STEPS) >> 1) & 1;
                                    } else {
                                        drex_set4 = I32(DREX_SET) + 4;
                                        n7 = (I16(obj + OBJ_STEPS) >> 1) & 1;
                                    }
L15:;
                                    object_set_frame(part1, EFFECT_FRAMES + (n7 + drex_set4) * FRAME_SIZE);
                                } else {
                                    if (!(U8(obj + OBJ_STATE + 1) & 4)) {
                                        if (!(U8(obj + OBJ_STATE + 1) & 8)) {
                                            if (!(U8(obj + OBJ_STATE + 1) & 0x10))
                                                goto L9;
                                            I32(obj + OBJ_SPEED_Y)++;
                                            if (I32(obj + OBJ_SPEED_Y) > 16)
                                                I32(obj + OBJ_SPEED_Y) = 16;
                                            I32(obj + OBJ_Y) += I32(obj + OBJ_SPEED_Y);
                                            object_set_frame(obj, U32(obj + OBJ_FRAME));
                                            if (I32(obj + OBJ_SPEED_Y) <= 0 || I32(obj + OBJ_BOTTOM) < I32(part3 + OBJ_TOP))
                                                goto L9;
                                            U16(obj + OBJ_TIMER)++;
                                            if (I16(obj + OBJ_TIMER) <= 2) {
                                                if (U16(obj + OBJ_TIMER) == 1)
                                                    goto L16;
                                                I32(obj + OBJ_SPEED_Y) = -4;
                                                e_sound_play(0x74);
                                                goto L17;
                                            }
                                            U8(obj + OBJ_STATE + 1) &= ~0x90;
                                            U8(obj + OBJ_STATE + 1) |= 0x80;
                                            U16(obj + OBJ_STEPS) = 0;
                                            U16(obj + OBJ_TIMER) = 0;
                                            U16(obj + OBJ_DAMAGE) = 4;
                                            I32(obj + OBJ_SPEED_Y) = 0;
                                            goto L18;
                                        }
                                        if (I32(part3 + OBJ_X) - I32(obj + OBJ_AIM_X) > I32(obj + OBJ_X)) {
                                            I32(obj + OBJ_X) += I32(obj + OBJ_AIM_X);
                                            goto L19;
                                        }
                                        if (I32(part3 + OBJ_X) + I32(obj + OBJ_AIM_X) >= I32(obj + OBJ_X)) {
                                            U8(obj + OBJ_STATE + 1) &= ~0x88;
                                            U8(obj + OBJ_STATE + 1) |= 0x80;
                                            U16(obj + OBJ_STEPS) = 0;
                                            I32(obj + OBJ_X) = I32(part3 + OBJ_X);
                                            goto L19;
                                        }
                                        I32(obj + OBJ_X) -= I32(obj + OBJ_AIM_X);
                                        goto L19;
                                    }
                                    I32(part1 + OBJ_X) += I32(part1 + OBJ_AIM_X);
                                    I32(part1 + OBJ_Y) += I32(part1 + OBJ_AIM_Y);
                                    object_step(part1);
                                    I32(part2 + OBJ_X) = I32(part1 + OBJ_X);
                                    I32(part2 + OBJ_Y) = I32(part1 + OBJ_Y);
                                    U16(obj + OBJ_STEPS)++;
                                    if (U8(obj + OBJ_STEPS) & 2)
                                        U8(part2 + OBJ_FLAGS) |= 8;
                                    else
                                        U8(part2 + OBJ_FLAGS) &= ~8;
                                    object_set_frame(part2, EFFECT_FRAMES + (I32(DREX_SET) + 16) * FRAME_SIZE);
                                    object_set_frame(part1, EFFECT_FRAMES + (((I16(obj + OBJ_STEPS) >> 2) & 1) + I32(DREX_SET) + 14) * FRAME_SIZE);
                                    if (I32(CAMERA_X) - view_left - 48 > I32(part1 + OBJ_X) || I32(CAMERA_X) + view_right + 0x170 < I32(part1 + OBJ_X)) {
                                        U8(obj + OBJ_STATE + 1) &= ~0x84;
                                        U8(obj + OBJ_STATE + 1) |= 0x80;
                                        U16(obj + OBJ_STEPS) = 0;
                                        U8(part1 + OBJ_FLAGS) &= ~8;
                                        U8(part2 + OBJ_FLAGS) &= ~8;
                                    }
                                }
L14:;
                                object_hurt_player(part1);
                                goto L17;
                            }
                            I32(obj + OBJ_X) += I32(obj + OBJ_AIM_X);
                            object_set_frame(obj, U32(obj + OBJ_FRAME));
                            if (I32(obj + OBJ_AIM_X) < 0 && I32(obj + OBJ_CHECK_LEFT) + 80 >= I32(obj + OBJ_X)) {
                                U8(obj + OBJ_STATE) &= ~0x20;
                                U8(obj + OBJ_STATE + 1) |= 0x80;
                                U16(obj + OBJ_STEPS) = 0;
                                check_left = I32(obj + OBJ_CHECK_LEFT) + 80;
                            } else {
                                if (I32(obj + OBJ_AIM_X) <= 0 || I32(obj + OBJ_X) < I32(obj + OBJ_SPAWN_X))
                                    goto L20;
                                U16(obj + OBJ_STATE) &= ~0x8020;
                                U8(obj + OBJ_STATE + 1) |= 0x80;
                                U16(obj + OBJ_STEPS) = 0;
                                check_left = I32(obj + OBJ_SPAWN_X);
                            }
                            I32(obj + OBJ_X) = check_left;
L20:;
                            int32_t n9 = I32(obj + OBJ_X) - I32(part3 + OBJ_X);
                            if (n9 < 0)
                                n9 = -n9;
                            if (n9 > 32)
                                goto L9;
                            int32_t n10 = I32(obj + OBJ_X) - I32(PLAYER + OBJ_X);
                            if (n10 < 0)
                                n10 = -n10;
                            if (n10 > 32) {
                                int32_t n11 = I32(part3 + OBJ_X) - I32(PLAYER + OBJ_X);
                                if (n11 < 0)
                                    n11 = -n11;
                                if (n11 > 32)
                                    goto L9;
                            }
                            U16(obj + OBJ_STATE) &= ~0x8020;
                            U8(obj + OBJ_STATE + 1) |= 0x80;
                            U16(obj + OBJ_STEPS) = 0;
                            n4 = 0x8006;
                        }
                        anim_goto(D_REX_SCRIPT, obj, n4);
                        goto L9;
                    }
                    if (I32(obj + OBJ_CHECK_TOP) + 42 < I32(obj + OBJ_Y)) {
                        I32(obj + OBJ_Y) -= 2;
                        goto L19;
                    }
                    U8(obj + OBJ_STATE) &= ~8;
L11:;
                    U8(obj + OBJ_STATE + 1) |= 0x80;
                    U16(obj + OBJ_STEPS) = 0;
                    y2 = I32(obj + OBJ_CHECK_TOP) + 40;
L12:;
                    I32(obj + OBJ_Y) = y2;
                    goto L19;
                }
                U16(obj + OBJ_STEPS)++;
                if (U16(obj + OBJ_STEPS) == 1) {
                    I32(obj + OBJ_Y)--;
                    object_set_frame(obj, U32(obj + OBJ_FRAME));
                    I32(SPAWNER + OBJ_X) = I32(obj + OBJ_BOXES + 0x10);
                    I32(SPAWNER + OBJ_Y) = I32(obj + OBJ_BOXES + 0x14);
                    U8(SPAWNER + OBJ_FACING) = 0;
                    object_spawn(SPAWNER, 0x66);
                    I32(SPAWNER + OBJ_X) = I32(obj + OBJ_BOXES + 0x18);
                    I32(SPAWNER + OBJ_Y) = I32(obj + OBJ_BOXES + 0x1C);
                    object_spawn(SPAWNER, 0x66);
                    I32(SPAWNER + OBJ_X) = I32(obj + OBJ_BOXES + 0x20);
                    I32(SPAWNER + OBJ_Y) = I32(obj + OBJ_BOXES + 0x24);
                    object_spawn(SPAWNER, 0x67);
                    goto L21;
                }
                if (I16(obj + OBJ_STEPS) < 4) {
                    I32(obj + OBJ_Y)++;
                    goto L19;
                }
                U8(obj + OBJ_STATE) &= ~4;
L10:;
                U8(obj + OBJ_STATE + 1) |= 0x80;
                U16(obj + OBJ_STEPS) = 0;
                goto L9;
            }
            I32(part3 + OBJ_SPEED_X) = 0;
            if (I32(part3 + OBJ_Y) >= I32(obj + OBJ_CHECK_TOP))
                U16(LAND_HIT) = ASM(0x035F87 /* layer_render */, part3, 1, 3);
            else {
                I32(part3 + OBJ_SPEED_Y)++;
                if (I32(part3 + OBJ_SPEED_Y) > I32(PROBE_W))
                    I32(part3 + OBJ_SPEED_Y) = I32(PROBE_W);
                I32(PUSH_Y) = I32(part3 + OBJ_SPEED_Y);
                U16(LAND_HIT) = 0;
            }
            I32(part3 + OBJ_Y) += I32(PUSH_Y);
            object_set_frame(part3, EFFECT_FRAMES + (I32(DREX_SET) + 3) * FRAME_SIZE);
            if (U8(LAND_HIT) & 4) {
                U16(part3 + OBJ_TIMER)++;
                if (U16(part3 + OBJ_TIMER) != 1) {
                    if (U16(part3 + OBJ_TIMER) != 2)
                        U16(part3 + OBJ_TIMER) = 2;
                    else
                        I32(part3 + OBJ_SPEED_Y) = -2;
                } else
                    I32(part3 + OBJ_SPEED_Y) = -6;
            }
            U16(obj + OBJ_STEPS)++;
            if (I16(obj + OBJ_STEPS) <= 11)
                goto L9;
            I32(obj + OBJ_SPEED_Y)++;
            if (I32(obj + OBJ_SPEED_Y) > I32(PROBE_W))
                I32(obj + OBJ_SPEED_Y) = I32(PROBE_W);
            I32(obj + OBJ_Y) += I32(obj + OBJ_SPEED_Y);
            object_set_frame(obj, U32(obj + OBJ_FRAME));
            if (I32(obj + OBJ_SPEED_Y) <= 0 || I32(obj + OBJ_BOTTOM) < I32(part3 + OBJ_TOP))
                goto L9;
            U16(obj + OBJ_TIMER)++;
            if (I16(obj + OBJ_TIMER) <= 2) {
                if (U16(obj + OBJ_TIMER) != 1) {
                    I32(obj + OBJ_SPEED_Y) = -4;
                    goto L22;
                }
                goto L16;
            }
            U16(obj + OBJ_STATE) &= ~0x8002;
            U8(obj + OBJ_STATE + 1) |= 0x80;
            U16(obj + OBJ_STEPS) = 0;
            U16(obj + OBJ_TIMER) = 0;
            I32(obj + OBJ_SPEED_Y) = 0;
            U16(part3 + OBJ_TIMER) = 0;
L18:;
            I32(obj + OBJ_Y) += I32(part3 + OBJ_TOP) - I32(obj + OBJ_BOTTOM);
L19:;
            object_set_frame(obj, U32(obj + OBJ_FRAME));
L21:;
            goto L9;
L16:;
            I32(obj + OBJ_SPEED_Y) = -7;
L22:;
            n3 = 0x74;
L8:;
            e_sound_play(n3);
L17:;
L9:;
            object_save_box(part3);
            if (U8(part3 + OBJ_STATE) & 1) {
                if (U8(part3 + OBJ_STATE) & 2) {
                    U16(part3 + OBJ_STEPS)++;
                    if (I16(part3 + OBJ_STEPS) > 31) {
                        U8(part3 + OBJ_STATE) &= ~6;
                        U8(part3 + OBJ_STATE) |= 4;
                        U16(part3 + OBJ_STEPS) = 0;
                        if (I32(CAMERA_X) + 0xA0 <= I32(part3 + OBJ_X))
                            n12 = -2;
                        else
                            n12 = 2;
                        I32(part3 + OBJ_AIM_X) = n12;
                        if (I16(obj + OBJ_HITS) < 16)
                            I32(part3 + OBJ_AIM_X) = n12 + n12;
                    }
                } else if (U8(part3 + OBJ_STATE) & 4) {
                    I32(PUSH_Y) = 0;
                    I32(PUSH_X) = I32(part3 + OBJ_AIM_X);
                    I32(part3 + OBJ_SPEED_X) = 0;
                    U16(LAND_HIT) = ASM(0x035F87 /* layer_render */, part3, 1, 1);
                    I32(part3 + OBJ_X) += I32(PUSH_X);
                    object_set_frame(part3, EFFECT_FRAMES + (I32(DREX_SET) + 3) * FRAME_SIZE);
                    if (U8(LAND_HIT) & 0x18) {
                        U16(part3 + OBJ_STATE) &= ~0x1006;
                        U16(part3 + OBJ_STATE) |= 0x1002;
                        U16(part3 + OBJ_STEPS) = 0;
                        I32(SHAKE_TIME) = 35;
                        e_sound_play(86);
                    }
                } else if (U8(part3 + OBJ_STATE) & 8) {
                    if (I32(obj + OBJ_X) - I32(part3 + OBJ_AIM_X) <= I32(part3 + OBJ_X)) {
                        if (I32(obj + OBJ_X) + I32(part3 + OBJ_AIM_X) >= I32(part3 + OBJ_X))
                            aim_x = I32(obj + OBJ_X) - I32(part3 + OBJ_X);
                        else
                            aim_x = -I32(part3 + OBJ_AIM_X);
                    } else
                        aim_x = I32(part3 + OBJ_AIM_X);
                    I32(part3 + OBJ_SPEED_X) = aim_x;
                    I32(part3 + OBJ_X) += I32(part3 + OBJ_SPEED_X);
                    object_set_frame(part3, EFFECT_FRAMES + (I32(DREX_SET) + 3) * FRAME_SIZE);
                }
            }
            I32(part3 + OBJ_LAST_SPEED_X) = I32(part3 + OBJ_SPEED_X);
            U16(part2 + OBJ_TIMER)++;
            if (I16(obj + OBJ_HITS) <= 32)
                meter_draw(0x12C, 56, I16(obj + OBJ_HITS), 32, BOSS_BAR_FRAME);
            e_object_flash(obj);
            object_hurt_player(obj);
            if (I32(PLAYER + OBJ_BOTTOM) > I32(part3 + OBJ_TOP))
                object_hurt_player(part3);
        }
    } else if (I32(PLAYER + OBJ_X) > I32(obj + OBJ_CHECK_LEFT) && !U16(CAMERA_SLIDING)) {
        I32(PALETTE_TYPE) = I32(obj + OBJ_TYPE);
        palette_set_band(U16(TYPE_BANDS + I32(PALETTE_TYPE) * 4), U16(TYPE_BANDS + 2 + I32(PALETTE_TYPE) * 4));
        palette_set_band(U16(TYPE_BANDS + I32(PALETTE_TYPE) * 4) + 1, U16(TYPE_BANDS + 2 + I32(PALETTE_TYPE) * 4) + 1);
        palette_set_band(U16(TYPE_BANDS + I32(PALETTE_TYPE) * 4) + 2, U16(TYPE_BANDS + 2 + I32(PALETTE_TYPE) * 4) + 2);
        object_reset(obj, obj, 0x7A, EFFECT_FRAMES + I32(DREX_SET) * FRAME_SIZE, 33);
        U8(obj + OBJ_FLAGS) |= 0x8A;
        U8(obj + OBJ_FLAGS2) |= 0x40;
        U16(obj + OBJ_STATE) = 0;
        U8(obj + OBJ_STATE + 1) |= 0x80;
        U16(obj + OBJ_WEAPON) = 6;
        U16(obj + OBJ_DAMAGE) = 4;
        U8(obj + OBJ_FACING) = 0;
        I32(obj + OBJ_SPEED_X) = 0;
        I32(obj + OBJ_SPEED_Y) = 0;
        U16(obj + OBJ_STEPS) = 0;
        U16(obj + OBJ_TIMER) = 0;
        object_reset(part3, obj, 0x7A, EFFECT_FRAMES + (I32(DREX_SET) + 3) * FRAME_SIZE, 1);
        U8(part3 + OBJ_FLAGS) |= 0x8B;
        U16(part3 + OBJ_STATE) = 0;
        U16(part3 + OBJ_WEAPON) = 0;
        U16(part3 + OBJ_DAMAGE) = 6;
        U8(part3 + OBJ_FACING) = 0;
        I32(part3 + OBJ_SPEED_X) = 0;
        I32(part3 + OBJ_SPEED_Y) = 0;
        U16(part3 + OBJ_STEPS) = 0;
        U16(part3 + OBJ_TIMER) = 0;
        U16(part1 + OBJ_DAMAGE) = 8;
        U16(part2 + OBJ_TIMER) = 0x80;
        U16(CAMERA_FREE) = 0;
        U16(CAMERA_FREE_Y) = 0;
    }
    if (U8(part3 + OBJ_STATE + 1) & 0x10) {
        if (I32(SHAKE_TIME)) {
            if (U8(part3 + OBJ_STATE + 1) & 0x20) {
                I32(PUSH_Y) = I32(PLAYER + OBJ_SPEED_Y);
                if (!(U8(part3 + OBJ_STATE + 1) & 0x40)) {
                    if (U8(PLAYER + OBJ_FACING) & 0x80)
                        n13 = 1;
                    else
                        n13 = -1;
                    I32(PUSH_X) = n13;
                }
                int32_t hit = ASM(0x035F87 /* layer_render */, PLAYER, 1, 0);
                U16(LAND_HIT) = hit;
                I32(PLAYER + OBJ_X) += I32(PUSH_X);
                if (hit & 4 && !(U8(part3 + OBJ_STATE + 1) & 0x40)) {
                    I32(PLAYER + OBJ_SPEED_Y) = -4;
                    U8(part3 + OBJ_STATE + 1) |= 0x40;
                }
                object_set_frame(PLAYER, I32(PLAYER + OBJ_FRAME));
            } else if (I32(PLAYER) != 18 && !(U8(PLAYER_STATUS) & 0x20) && (!(U8(PLAYER + 0x80) & 0x1F) || U8(PLAYER + 0x81) & 1) && I32(SHAKE_TIME) > 18) {
                U8(part3 + OBJ_STATE + 1) |= 0x20;
                U8(part3 + OBJ_STATE + 1) &= ~0x40;
                I32(PLAYER) = 18;
                I32(PLAYER + OBJ_SPEED_X) = 0;
                I32(PLAYER + OBJ_SPEED_Y) = -6;
                I32(PLAYER + OBJ_Y) -= 12;
                object_set_frame(PLAYER, X_FRAME_75);
                U16(X_POSED) = 1;
            }
        } else {
            if (U8(part3 + OBJ_STATE + 1) & 0x20) {
                U8(part3 + OBJ_STATE + 1) &= ~0x60;
                I32(PLAYER) = 3;
                I32(PLAYER + OBJ_FRAME) = X_FRAMES;
                I32(PLAYER + OBJ_SPEED_X) = 0;
                I32(PLAYER + OBJ_SPEED_Y) = 0;
                U16(X_POSED) = 0;
            }
            U8(part3 + OBJ_STATE + 1) &= ~0x10;
        }
        object_set_frame(PLAYER, I32(PLAYER + OBJ_FRAME));
    }
}

/* goes up and down in the last shaft */
void enemy_7B_shaft_worm(uint32_t obj)
{
    uint32_t part1 = obj + OBJ_SIZE;
    int32_t n = 0;

    if ((uint16_t)object_despawn_off(part1, 0) != 0) {
        U16(part1 + OBJ_FLAGS) = 0;
        U16(part1 + OBJ_STATE) = 0;
    }
    if (U8(obj + OBJ_FLAGS) & 0x80) {
        if (U8(part1 + OBJ_FLAGS) & 0x80) {
            if (I16(part1 + OBJ_HITS) <= 0) {
                I32(part1 + OBJ_X) = I32(part1 + OBJ_BOXES + 0x10);
                I32(part1 + OBJ_Y) = I32(part1 + OBJ_BOXES + 0x14);
                object_spawn(part1, 0);
                e_drop_item(part1);
                U16(part1 + OBJ_FLAGS) = 0;
            } else {
                e_anim_run(WORM_SCRIPT, part1);
                int32_t anim_cmd = U16(ANIM_CMD);
                switch ((uint16_t)anim_cmd) {
                case 0:
                    goto L1;
                case 1:
                    I32(part1 + OBJ_Y)++;
                    object_set_frame(part1, U32(part1 + OBJ_FRAME));
                    if (I32(part1 + OBJ_BOTTOM) < I32(obj + OBJ_CHECK_BOTTOM))
                        goto L1;
                    n = 0x8001;
                    break;
                case 2:
                    I32(part1 + OBJ_Y)--;
                    object_set_frame(part1, U32(part1 + OBJ_FRAME));
                    if (I32(part1 + OBJ_TOP) > I32(obj + OBJ_CHECK_TOP))
                        goto L1;
                    n = 0x8000;
                    break;
                default:
                    goto L1;
                }
                anim_goto(WORM_SCRIPT, part1, n);
L1:;
                object_set_frame(part1, U32(part1 + OBJ_FRAME));
                object_hurt_player(part1);
            }
        } else if ((int32_t)(ASM0(0x072981 /* rand */) & 0xFF) < 8) {
            object_reset(part1, obj, 51, EFFECT_FRAMES + (I32(WORM_SET) + 1) * FRAME_SIZE, 1);
            I32(part1 + OBJ_X) = I32(obj + OBJ_X);
            I32(part1 + OBJ_Y) = I32(obj + OBJ_Y);
            U8(part1 + OBJ_FACING) = U8(obj + OBJ_FACING);
            object_set_frame(part1, EFFECT_FRAMES + (I32(WORM_SET) + 1) * FRAME_SIZE);
            U8(part1 + OBJ_FLAGS) |= 0x8A;
            U16(part1 + OBJ_WEAPON) = 1;
            U16(part1 + OBJ_DAMAGE) = 1;
            I32(part1 + OBJ_SPEED_X) = 0;
            I32(part1 + OBJ_SPEED_Y) = 0;
            I32(part1 + OBJ_ANIM_STEP) = 0;
        }
    } else {
        int32_t type = I32(obj + OBJ_TYPE);
        I32(PALETTE_TYPE) = type;
        palette_set_band(U16(TYPE_BANDS + type * 4), U16(TYPE_BANDS + 2 + type * 4));
        object_reset(obj, obj, 0x7B, EFFECT_FRAMES + I32(WORM_SET) * FRAME_SIZE, 0);
        U8(obj + OBJ_FLAGS) |= 0x88;
        U16(obj + OBJ_DAMAGE) = 0;
    }
}

/* the part's colours, white while it's hit */
void sigma_flash(uint32_t obj, uint32_t b, uint32_t c)
{
    if (U8(obj + OBJ_FLAGS) & 0x20 && U16(obj + OBJ_GIVE)) {
        if (U8(obj + OBJ_GIVE) & 2) {
            int32_t n = c << 4;
            int32_t n2 = n;
            do {
                palette_set_color(n2, 63, 63, 63);
                n2++;
            } while (n2 != n + 16);
        } else {
            int32_t type = I32(obj + OBJ_TYPE);
            I32(PALETTE_TYPE) = type;
            palette_set_band(U16(TYPE_BANDS + type * 4) + b, c);
        }
    }
}
