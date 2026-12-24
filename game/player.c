/* X's own objects. */
#include "mmx.h"


static uint32_t list(uint32_t (*fn)(uint32_t, uint32_t, uint32_t, uint32_t), uint32_t obj)
{
    return fn(U32(CAMERA_X), U32(CAMERA_Y), obj, U32(obj + OBJ_FRAME));
}

/* A shot from X's buster. It starts at the buster, with X's facing, and flies 20 pixels a
   frame, tested against the enemies every 2 (object_take_shots: < 0 deflected, > 0 a hit,
   > 1 a hit that spawns type 8). Deflected (flag 0x20), it flies back and up; hitting (flag
   0x10), it shows a 6-frame burst. Gone when its sprite list is full. */
void buster_shot_update(uint32_t obj)
{
    uint8_t flags = U8(obj + OBJ_FLAGS);
    if (!(flags & ON_SCREEN)) {
        U8(obj + OBJ_FLAGS) |= ON_SCREEN | IN_USE;
        U32(obj + OBJ_X) = U32(BUSTER_X);
        U32(obj + OBJ_Y) = U32(BUSTER_Y);
        U8(obj + OBJ_FACING) = U8(PLAYER + OBJ_FACING);
        object_set_frame(obj, 0x288528);
        list(sprite_list_2, obj);
        ASM(SOUND_PLAY, 1);
        return;
    }
    if (!(flags & 0x30)) {
        for (int i = 0; i < 10; i++) {
            I32(obj + OBJ_X) += (U8(obj + OBJ_FACING) & 0x80) ? -2 : 2;
            object_set_frame(obj, U32(obj + OBJ_FRAME));
            int16_t hit = (int16_t)ASM(OBJECT_TAKE_SHOTS, obj, 0);
            if (hit < 0) {
                U8(obj + OBJ_FLAGS) |= 0x20;
                U8(obj + OBJ_FACING) ^= 0x80;
                break;
            }
            if (hit > 0) {
                U8(obj + OBJ_FLAGS) |= 0x10;
                U16(obj + OBJ_STEPS) = 0;
                if (hit > 1)
                    object_spawn(obj, 8);
                break;
            }
        }
    } else if (flags & 0x10) {
        if (I16(obj + OBJ_STEPS) >= 6) {
            U16(obj + OBJ_FLAGS) = 0;
            return;
        }
        object_set_frame(obj, 0x288370 + ((I16(obj + OBJ_STEPS) >> 1) + 6) * FRAME_SIZE);
        U16(obj + OBJ_STEPS)++;
        list(sprite_list_3, obj);
        return;
    } else {
        I32(obj + OBJ_X) += (U8(obj + OBJ_FACING) & 0x80) ? -0x14 : 0x14;
        I32(obj + OBJ_Y) -= 0xA;
        object_set_frame(obj, U32(obj + OBJ_FRAME));
    }
    if (!(list(sprite_list_2, obj) & 0xFFFF))
        U16(obj + OBJ_FLAGS) = 0;
}

/* X hurt: a 0x40-frame timer (HURT_TIME). On the first frame he stops, loses his dash and
   shooting state, takes the hurt frame and plays sound 0x19; from 0x30 he's knocked back away
   from where he faces (PUSH_X); from 0x3E he holds the hurt frame, from 0x30 the knocked one
   (flashing, every other frame), and the last frame clears his hurt status bit. The frames
   are the armor's with the armor upgrade (bit 4). */
void player_hurt(void)
{
    int16_t t = I16(HURT_TIME);
    int armor = U8(UPGRADES) & 4;
    if (t == 0) {
        I32(PLAYER_SPEED_LIMIT) = -3;
        I32(PLAYER_SPEED_LIMIT + 4) = 3;
        U8(PLAYER + 0x81) = 0;
        U8(PLAYER + 0x80) &= 0xC0;
        if (MENDS)
            U16(0x2B0380) = 0;      /* else the next ladder he takes, he lets go of */
        U32(0x29F1A0) = 0;
        U16(0x2B037C) = 0;
        U16(HURT_TIME) = 0x40;
        object_set_frame(PLAYER, armor ? 0x291ED0 : 0x291FD8);
        ASM(SOUND_PLAY, 0x19);
        return;
    }
    if (t <= 1) {
        U8(PLAYER_STATUS) &= ~0x20;
        return;
    }
    if (t >= 0x30) {
        U32(PLAYER + 0x82) = 0;
        I32(PUSH_X) = (U8(PLAYER + OBJ_FACING) & 0x80) ? 1 : -1;
    }
    int odd = U8(FRAME_PARITY) & 1;
    if (t >= 0x3E)
        object_set_frame(PLAYER, armor ? 0x291ED0 : 0x291FD8);
    else if (t >= 0x30)
        object_set_frame(PLAYER, armor ? (odd ? 0x291F28 : 0x291F80)
                                       : (odd ? 0x292030 : 0x292088));
    else if (odd)
        U32(SPRITE_SINGLE_SET) = 0;
}
