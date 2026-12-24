/* Made by tools/port_c.py from match/xstates.c, which has the comments: not to be edited. */
#include "waits.h"

struct player_talk {
    int32_t hit;
};
const uint32_t z_player_talk = FRAME(player_talk, 0x0);
void w_player_talk(uint32_t base)
{
    struct player_talk *v = (struct player_talk *)(M + base);

    switch (PLACE(player_talk)) {
    case 1: goto s1;
    case 2: goto s2;
    case 3: goto s3;
    case 4: goto s4;
    case 5: goto s5;
    case 6: goto s6;
    case 7: goto s7;
    case 8: goto s8;
    case 9: goto s9;
    }
    I32(0x29F258) = 6;
    I32(0x29F230) = (-16);
    I32(0x29F25C) = 3;
    I32(0x29F234) = (-3);
    I32(0x29F240) = 0;
    I32(0x29F244) = 0;
    STEP(1, 0x15C04 /* anim_run */, 0x906F2, 0x2AFE67);
    switch (U16(0x2AF792)) {
    case 3:
        STEP(2, 0x35F87 /* layer_render */, 0x2AFE67, 1, 3);
        v->hit = (int32_t)RESULT;
        I32(0x2AFE8C) += I32(0x29F240);
        I32(0x2AFE98) += I32(0x29F244);
        U8(0x2AFEE6) = 0;
        STEP(3, 0x121E9 /* object_set_frame */, 0x2AFE67, U32(0x29F1B0));
        if (v->hit & 4) {
            STEP(4, 0x15DD1 /* anim_goto */, 0x906F2, 0x2AFE67, 0x8001);
            STEP(5, 0x189C6 /* sound_play */, 0x17);
        }
        break;
    case 1:
        STEP(6, 0x121E9 /* object_set_frame */, 0x2AFE67, 0x292138);
        break;
    case 2:
        break;
    case 4:
        STEP(7, 0x15248 /* dialog_run */, (int32_t)(I16(0x2AF796)), (uint32_t)((uint16_t)(I16(0x2AF798))));
        v->hit = (int32_t)RESULT;
        if (v->hit & 0x4000) {
            STEP(8, 0x121E9 /* object_set_frame */, 0x2AFE67, (0x290718 + (uint32_t)(((v->hit & 0x3FFF) + 76)) * 0x58));
        }
        if (v->hit & 0x8000) {
            I32(0x2AFF18)++;
        }
        break;
    case 5:
        U16(0x2AFE80) |= 2;
        break;
    }
    STEP(9, 0x1BB10 /* sprite_single */, I32(0x29F214), I32(0x29F204), 0x2AFE67, U32(0x2AFE84));
    GIVE(0);
}

struct player_win {
    int32_t none;
};
const uint32_t z_player_win = FRAME(player_win, 0x0);
void w_player_win(uint32_t base)
{
    struct player_win *v = (struct player_win *)(M + base);

    switch (PLACE(player_win)) {
    case 1: goto s1;
    case 2: goto s2;
    case 3: goto s3;
    case 4: goto s4;
    case 5: goto s5;
    case 6: goto s6;
    case 7: goto s7;
    case 8: goto s8;
    case 9: goto s9;
    case 10: goto s10;
    case 11: goto s11;
    }
    if (I32(0x2AFE67) == 14) {
        I32(0x2AFE67) = 15;
        I32(0x2AFF18) = 0;
        I16(0x82AD0) = 0;
        STEP0(1, 0x334EA /* win_sound_load */);
        STEP(2, 0x18D32 /* music_play */, 4, 1);
    }
    STEP(3, 0x15C04 /* anim_run */, 0x90A90, 0x2AFE67);
    switch (U16(0x2AF792)) {
    case 1:
        if (I32(0x2AFEE7) & 0x1F) {
            U8(0x2AFFE7) = 0;
            U8(0x2AFFE5) = 0;
            STEP0(4, 0x1AE0F /* player_update */);
        } else {
            if ((I32(0x29F214) + 152) > I32(0x2AFE8C)) {
                U8(0x2AFFE7) = 1;
                U8(0x2AFFE5) = 0;
                STEP0(5, 0x1AE0F /* player_update */);
            } else {
                if ((I32(0x29F214) + 168) < I32(0x2AFE8C)) {
                    U8(0x2AFFE7) = 2;
                    U8(0x2AFFE5) = 0;
                    STEP0(6, 0x1AE0F /* player_update */);
                } else {
                    I16(0x2AFEE4) = 0;
                    I32(0x2AFF18)++;
                }
            }
        }
        break;
    case 16:
        STEP0(7, 0x18EE0 /* music_ended */);
        if ((int16_t)RESULT) {
            STEP(8, 0x121E9 /* object_set_frame */, 0x2AFE67, 0x292298);
            I16(0x2AFEE4)++;
            if (I16(0x2AFEE4) > (int16_t)(40)) {
                I32(0x2AFF18)++;
                STEP(9, 0x189C6 /* sound_play */, 0x1D);
            } else {
                if (I16(0x2AFEE4) == (int16_t)(4)) {
                    STEP(10, 0x230B0 /* object_spawn */, 0x2AF92E, 0x52);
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
        if ((I32(0x29F1F4) > 0) && (I32(0x29F1F4) < 9)) {
            I32(0x29F1B8) |= 0x20;
        }
        break;
    }
    if (I32(0x29F010) <= 0) {
        STEP(11, 0x1BB10 /* sprite_single */, I32(0x29F214), I32(0x29F204), 0x2AFE67, U32(0x2AFE84));
    }
    GIVE(0);
}
