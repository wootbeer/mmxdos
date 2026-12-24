/* Made by tools/port_c.py from match/stages.c, which has the comments: not to be edited. */
#include "waits.h"

struct stage_intro_sprites {
    uint16_t i;
};
const uint32_t z_stage_intro_sprites = FRAME(stage_intro_sprites, 0x0);
void w_stage_intro_sprites(uint32_t base)
{
    struct stage_intro_sprites *v = (struct stage_intro_sprites *)(M + base);

    switch (PLACE(stage_intro_sprites)) {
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
    case 12: goto s12;
    case 13: goto s13;
    case 14: goto s14;
    case 15: goto s15;
    case 16: goto s16;
    case 17: goto s17;
    case 18: goto s18;
    case 19: goto s19;
    case 20: goto s20;
    case 21: goto s21;
    case 22: goto s22;
    case 23: goto s23;
    case 24: goto s24;
    case 25: goto s25;
    case 26: goto s26;
    case 27: goto s27;
    case 28: goto s28;
    case 29: goto s29;
    case 30: goto s30;
    case 31: goto s31;
    case 32: goto s32;
    case 33: goto s33;
    case 34: goto s34;
    case 35: goto s35;
    case 36: goto s36;
    case 37: goto s37;
    case 38: goto s38;
    }
    STEP0(1, 0x18EAA /* music_stop */);
    STEP(2, 0x18C14 /* music_load */, 0x8072D, 0, 0x295F18, 0x5400);
    U32(0x29EFF0) = RESULT;
    STEP(3, 0x18C14 /* music_load */, 0x80739, 3, U32(0x29EFF0), ((int32_t)(0x29B318 - U32(0x29EFF0))));
    U32(0x29EFF0) = RESULT;
    STEP(4, 0x18C14 /* music_load */, 0x80746, 7, U32(0x29EFF0), ((int32_t)(0x29B318 - U32(0x29EFF0))));
    U32(0x29EFF0) = RESULT;
    STEP(5, 0x18C14 /* music_load */, 0x80752, 5, U32(0x29EFF0), ((int32_t)(0x29B318 - U32(0x29EFF0))));
    U32(0x29EFF0) = RESULT;
    STEP(6, 0x18C14 /* music_load */, 0x8075B, 6, U32(0x29EFF0), ((int32_t)(0x29B318 - U32(0x29EFF0))));
    U32(0x29EFF0) = RESULT;
    for (v->i = 0x30; v->i < (uint16_t)(0x90); v->i++) {
        U32(0x283EB0 + (uint32_t)(v->i) * 0x8) = 0;
        I32((0x283EB0 + (uint32_t)(v->i) * 0x8) + 0x4) = 0;
    }
    ;
    STEP(7, 0x188BD /* sound_load */, 0x80767, 0x30, U32(0x29EFD0), ((int32_t)(0x283EB0 - U32(0x29EFD0))));
    U32(0x29EFF0) = RESULT;
    STEP(8, 0x188BD /* sound_load */, 0x80771, 0x31, U32(0x29EFF0), ((int32_t)(0x283EB0 - U32(0x29EFF0))));
    U32(0x29EFF0) = RESULT;
    STEP(9, 0x188BD /* sound_load */, 0x8077B, 0x32, U32(0x29EFF0), ((int32_t)(0x283EB0 - U32(0x29EFF0))));
    U32(0x29EFF0) = RESULT;
    STEP(10, 0x188BD /* sound_load */, 0x80785, 0x33, U32(0x29EFF0), ((int32_t)(0x283EB0 - U32(0x29EFF0))));
    U32(0x29EFF0) = RESULT;
    STEP(11, 0x188BD /* sound_load */, 0x8078F, 0x34, U32(0x29EFF0), ((int32_t)(0x283EB0 - U32(0x29EFF0))));
    U32(0x29EFF0) = RESULT;
    STEP(12, 0x188BD /* sound_load */, 0x80799, 0x35, U32(0x29EFF0), ((int32_t)(0x283EB0 - U32(0x29EFF0))));
    U32(0x29EFF0) = RESULT;
    if (((int32_t)(U32(0x29EFF0) - 0x2486B0)) > I32(0x82A6C)) {
        I32(0x82A6C) = ((int32_t)(U32(0x29EFF0) - 0x2486B0));
    }
    I32(0x2B218C) = 0;
    STEP(13, 0x2C96C /* slot_alloc */, 36, 0x29F198);
    STEP(14, 0x2C96C /* slot_alloc */, 12, 0x29F14C);
    STEP(15, 0x2C96C /* slot_alloc */, 8, 0x29F15C);
    STEP(16, 0x2C96C /* slot_alloc */, 12, 0x29F164);
    STEP(17, 0x2C96C /* slot_alloc */, 32, 0x29F140);
    STEP(18, 0x2C96C /* slot_alloc */, 18, 0x29F134);
    STEP(19, 0x2C96C /* slot_alloc */, 25, 0x29F188);
    STEP(20, 0x2C96C /* slot_alloc */, 5, 0x29F128);
    STEP(21, 0x2C96C /* slot_alloc */, 5, 0x29F180);
    STEP(22, 0x2C96C /* slot_alloc */, 7, 0x29F178);
    STEP(23, 0x2C96C /* slot_alloc */, 14, 0x29F168);
    STEP(24, 0x2C96C /* slot_alloc */, 12, 0x29F16C);
    STEP(25, 0x2C96C /* slot_alloc */, 2, 0x29F170);
    STEP(26, 0x11D3A /* load_sprite_file */, 0x807A3, (0x28A1C8 + (uint32_t)(I32(0x29F198)) * 0x58), 0x15DBE8, 0x3DF00, 0x245260);
    U32(0x29EFF0) = RESULT;
    STEP(27, 0x11D3A /* load_sprite_file */, 0x807AE, (0x28A1C8 + (uint32_t)(I32(0x29F14C)) * 0x58), U32(0x29EFF0), ((int32_t)(0x19BAE8 - U32(0x29EFF0))), 0x2451A0);
    U32(0x29EFF0) = RESULT;
    STEP(28, 0x11D3A /* load_sprite_file */, 0x807B9, (0x28A1C8 + (uint32_t)(I32(0x29F15C)) * 0x58), U32(0x29EFF0), ((int32_t)(0x19BAE8 - U32(0x29EFF0))), 0x2451D0);
    U32(0x29EFF0) = RESULT;
    STEP(29, 0x11D3A /* load_sprite_file */, 0x807C1, (0x28A1C8 + (uint32_t)(I32(0x29F164)) * 0x58), U32(0x29EFF0), ((int32_t)(0x19BAE8 - U32(0x29EFF0))), 0x245200);
    U32(0x29EFF0) = RESULT;
    STEP(30, 0x11D3A /* load_sprite_file */, 0x807CC, (0x28A1C8 + (uint32_t)(I32(0x29F140)) * 0x58), U32(0x29EFF0), ((int32_t)(0x19BAE8 - U32(0x29EFF0))), 0x245230);
    U32(0x29EFF0) = RESULT;
    STEP(31, 0x11D3A /* load_sprite_file */, 0x807D6, (0x28A1C8 + (uint32_t)(I32(0x29F134)) * 0x58), U32(0x29EFF0), ((int32_t)(0x19BAE8 - U32(0x29EFF0))), 0x245290);
    U32(0x29EFF0) = RESULT;
    STEP(32, 0x11D3A /* load_sprite_file */, 0x807E0, (0x28A1C8 + (uint32_t)(I32(0x29F188)) * 0x58), U32(0x29EFF0), ((int32_t)(0x19BAE8 - U32(0x29EFF0))), 0x2452C0);
    U32(0x29EFF0) = RESULT;
    STEP(33, 0x11D3A /* load_sprite_file */, 0x807EC, (0x28A1C8 + (uint32_t)(I32(0x29F128)) * 0x58), U32(0x29EFF0), ((int32_t)(0x19BAE8 - U32(0x29EFF0))), 0x2452F0);
    U32(0x29EFF0) = RESULT;
    STEP(34, 0x11D3A /* load_sprite_file */, 0x807F9, (0x28A1C8 + (uint32_t)(I32(0x29F180)) * 0x58), U32(0x29EFF0), ((int32_t)(0x19BAE8 - U32(0x29EFF0))), 0x245320);
    U32(0x29EFF0) = RESULT;
    STEP(35, 0x11D3A /* load_sprite_file */, 0x80806, (0x28A1C8 + (uint32_t)(I32(0x29F178)) * 0x58), U32(0x29EFF0), ((int32_t)(0x19BAE8 - U32(0x29EFF0))), 0x245350);
    U32(0x29EFF0) = RESULT;
    STEP(36, 0x11D3A /* load_sprite_file */, 0x80813, (0x28A1C8 + (uint32_t)(I32(0x29F16C)) * 0x58), U32(0x29EFF0), ((int32_t)(0x19BAE8 - U32(0x29EFF0))), 0x245380);
    U32(0x29EFF0) = RESULT;
    STEP(37, 0x11D3A /* load_sprite_file */, 0x80820, (0x28A1C8 + (uint32_t)(I32(0x29F170)) * 0x58), U32(0x29EFF0), ((int32_t)(0x19BAE8 - U32(0x29EFF0))), 0x245380);
    U32(0x29EFF0) = RESULT;
    STEP(38, 0x11D3A /* load_sprite_file */, 0x8082D, (0x28A1C8 + (uint32_t)(I32(0x29F168)) * 0x58), U32(0x29EFF0), ((int32_t)(0x19BAE8 - U32(0x29EFF0))), 0x2453B0);
    U32(0x29EFF0) = RESULT;
    if (((int32_t)(U32(0x29EFF0) - 0x15DBE8)) > I32(0x82A9C)) {
        I32(0x82A9C) = ((int32_t)(U32(0x29EFF0) - 0x15DBE8));
    }
    GIVE((int32_t)(0x19BAE8 - U32(0x29EFF0)));
    GIVE(0);
}

struct stage_intro_boss {
    uint16_t i;
};
const uint32_t z_stage_intro_boss = FRAME(stage_intro_boss, 0x0);
void w_stage_intro_boss(uint32_t base)
{
    struct stage_intro_boss *v = (struct stage_intro_boss *)(M + base);

    switch (PLACE(stage_intro_boss)) {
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
    case 12: goto s12;
    case 13: goto s13;
    case 14: goto s14;
    case 15: goto s15;
    case 16: goto s16;
    case 17: goto s17;
    case 18: goto s18;
    case 19: goto s19;
    }
    for (v->i = 0x30; v->i < (uint16_t)(0x90); v->i++) {
        U32(0x283EB0 + (uint32_t)(v->i) * 0x8) = 0;
        I32((0x283EB0 + (uint32_t)(v->i) * 0x8) + 0x4) = 0;
    }
    ;
    STEP(1, 0x188BD /* sound_load */, 0x8083A, 0x36, U32(0x29EFD0), ((int32_t)(0x283EB0 - U32(0x29EFD0))));
    U32(0x29EFF0) = RESULT;
    STEP(2, 0x188BD /* sound_load */, 0x80844, 0x37, U32(0x29EFF0), ((int32_t)(0x283EB0 - U32(0x29EFF0))));
    U32(0x29EFF0) = RESULT;
    STEP(3, 0x188BD /* sound_load */, 0x8084E, 0x38, U32(0x29EFF0), ((int32_t)(0x283EB0 - U32(0x29EFF0))));
    U32(0x29EFF0) = RESULT;
    STEP(4, 0x188BD /* sound_load */, 0x80858, 0x39, U32(0x29EFF0), ((int32_t)(0x283EB0 - U32(0x29EFF0))));
    U32(0x29EFF0) = RESULT;
    STEP(5, 0x188BD /* sound_load */, 0x80862, 0x3A, U32(0x29EFF0), ((int32_t)(0x283EB0 - U32(0x29EFF0))));
    U32(0x29EFF0) = RESULT;
    STEP(6, 0x188BD /* sound_load */, 0x8086C, 0x3B, U32(0x29EFF0), ((int32_t)(0x283EB0 - U32(0x29EFF0))));
    U32(0x29EFF0) = RESULT;
    STEP(7, 0x188BD /* sound_load */, 0x80876, 0x3C, U32(0x29EFF0), ((int32_t)(0x283EB0 - U32(0x29EFF0))));
    U32(0x29EFF0) = RESULT;
    if (((int32_t)(U32(0x29EFF0) - 0x2486B0)) > I32(0x82A6C)) {
        I32(0x82A6C) = ((int32_t)(U32(0x29EFF0) - 0x2486B0));
    }
    I32(0x2B218C) = 0;
    STEP(8, 0x2C96C /* slot_alloc */, 36, 0x29F198);
    STEP(9, 0x2C96C /* slot_alloc */, 22, 0x29F174);
    STEP(10, 0x2C96C /* slot_alloc */, 21, 0x29F160);
    STEP(11, 0x2C96C /* slot_alloc */, 37, 0x29F158);
    STEP(12, 0x2C96C /* slot_alloc */, 2, 0x29F154);
    STEP(13, 0x2C96C /* slot_alloc */, 13, 0x29F130);
    STEP(14, 0x11D3A /* load_sprite_file */, 0x807A3, (0x28A1C8 + (uint32_t)(I32(0x29F198)) * 0x58), 0x15DBE8, 0x3DF00, 0x245260);
    U32(0x29EFF0) = RESULT;
    STEP(15, 0x11D3A /* load_sprite_file */, 0x80880, (0x28A1C8 + (uint32_t)(I32(0x29F174)) * 0x58), U32(0x29EFF0), ((int32_t)(0x19BAE8 - U32(0x29EFF0))), 0x245380);
    U32(0x29EFF0) = RESULT;
    STEP(16, 0x11D3A /* load_sprite_file */, 0x8088D, (0x28A1C8 + (uint32_t)(I32(0x29F160)) * 0x58), U32(0x29EFF0), ((int32_t)(0x19BAE8 - U32(0x29EFF0))), 0x245380);
    U32(0x29EFF0) = RESULT;
    STEP(17, 0x11D3A /* load_sprite_file */, 0x8089A, (0x28A1C8 + (uint32_t)(I32(0x29F158)) * 0x58), U32(0x29EFF0), ((int32_t)(0x19BAE8 - U32(0x29EFF0))), 0x2453B0);
    U32(0x29EFF0) = RESULT;
    STEP(18, 0x11D3A /* load_sprite_file */, 0x808A3, (0x28A1C8 + (uint32_t)(I32(0x29F154)) * 0x58), U32(0x29EFF0), ((int32_t)(0x19BAE8 - U32(0x29EFF0))), 0x245470);
    U32(0x29EFF0) = RESULT;
    STEP(19, 0x11D3A /* load_sprite_file */, 0x808AF, (0x28A1C8 + (uint32_t)(I32(0x29F130)) * 0x58), U32(0x29EFF0), ((int32_t)(0x19BAE8 - U32(0x29EFF0))), 0x246610);
    U32(0x29EFF0) = RESULT;
    if (((int32_t)(U32(0x29EFF0) - 0x15DBE8)) > I32(0x82A9C)) {
        I32(0x82A9C) = ((int32_t)(U32(0x29EFF0) - 0x15DBE8));
    }
    GIVE((int32_t)(0x19BAE8 - U32(0x29EFF0)));
    GIVE(0);
}

struct stage_octopus_sprites {
    uint16_t i;
};
const uint32_t z_stage_octopus_sprites = FRAME(stage_octopus_sprites, 0x0);
void w_stage_octopus_sprites(uint32_t base)
{
    struct stage_octopus_sprites *v = (struct stage_octopus_sprites *)(M + base);

    switch (PLACE(stage_octopus_sprites)) {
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
    case 12: goto s12;
    case 13: goto s13;
    case 14: goto s14;
    case 15: goto s15;
    case 16: goto s16;
    case 17: goto s17;
    case 18: goto s18;
    case 19: goto s19;
    case 20: goto s20;
    case 21: goto s21;
    case 22: goto s22;
    case 23: goto s23;
    case 24: goto s24;
    case 25: goto s25;
    case 26: goto s26;
    case 27: goto s27;
    case 28: goto s28;
    case 29: goto s29;
    case 30: goto s30;
    case 31: goto s31;
    case 32: goto s32;
    case 33: goto s33;
    case 34: goto s34;
    case 35: goto s35;
    case 36: goto s36;
    case 37: goto s37;
    }
    STEP0(1, 0x18EAA /* music_stop */);
    STEP(2, 0x18C14 /* music_load */, 0x808F3, 0, 0x295F18, 0x5400);
    U32(0x29EFF0) = RESULT;
    STEP(3, 0x18C14 /* music_load */, 0x80739, 1, U32(0x29EFF0), ((int32_t)(0x29B318 - U32(0x29EFF0))));
    U32(0x29EFF0) = RESULT;
    STEP(4, 0x18C14 /* music_load */, 0x808FD, 2, U32(0x29EFF0), ((int32_t)(0x29B318 - U32(0x29EFF0))));
    U32(0x29EFF0) = RESULT;
    STEP(5, 0x18C14 /* music_load */, 0x80909, 4, U32(0x29EFF0), ((int32_t)(0x29B318 - U32(0x29EFF0))));
    U32(0x29EFF0) = RESULT;
    for (v->i = 0x30; v->i < (uint16_t)(0x90); v->i++) {
        U32(0x283EB0 + (uint32_t)(v->i) * 0x8) = 0;
        I32((0x283EB0 + (uint32_t)(v->i) * 0x8) + 0x4) = 0;
    }
    ;
    STEP(6, 0x188BD /* sound_load */, 0x80913, 0x3D, U32(0x29EFD0), ((int32_t)(0x283EB0 - U32(0x29EFD0))));
    U32(0x29EFF0) = RESULT;
    STEP(7, 0x188BD /* sound_load */, 0x80767, 0x41, U32(0x29EFF0), ((int32_t)(0x283EB0 - U32(0x29EFF0))));
    U32(0x29EFF0) = RESULT;
    STEP(8, 0x188BD /* sound_load */, 0x805F7, 0x42, U32(0x29EFF0), ((int32_t)(0x283EB0 - U32(0x29EFF0))));
    U32(0x29EFF0) = RESULT;
    STEP(9, 0x188BD /* sound_load */, 0x80927, 0x43, U32(0x29EFF0), ((int32_t)(0x283EB0 - U32(0x29EFF0))));
    U32(0x29EFF0) = RESULT;
    STEP(10, 0x188BD /* sound_load */, 0x80931, 0x44, U32(0x29EFF0), ((int32_t)(0x283EB0 - U32(0x29EFF0))));
    U32(0x29EFF0) = RESULT;
    STEP(11, 0x188BD /* sound_load */, 0x8093B, 0x45, U32(0x29EFF0), ((int32_t)(0x283EB0 - U32(0x29EFF0))));
    U32(0x29EFF0) = RESULT;
    STEP(12, 0x188BD /* sound_load */, 0x8078F, 0x46, U32(0x29EFF0), ((int32_t)(0x283EB0 - U32(0x29EFF0))));
    U32(0x29EFF0) = RESULT;
    STEP(13, 0x188BD /* sound_load */, 0x80945, 0x47, U32(0x29EFF0), ((int32_t)(0x283EB0 - U32(0x29EFF0))));
    U32(0x29EFF0) = RESULT;
    STEP(14, 0x188BD /* sound_load */, 0x8094F, 0x48, U32(0x29EFF0), ((int32_t)(0x283EB0 - U32(0x29EFF0))));
    U32(0x29EFF0) = RESULT;
    STEP(15, 0x188BD /* sound_load */, 0x80959, 0x49, U32(0x29EFF0), ((int32_t)(0x283EB0 - U32(0x29EFF0))));
    U32(0x29EFF0) = RESULT;
    if (((int32_t)(U32(0x29EFF0) - 0x2486B0)) > I32(0x82A6C)) {
        I32(0x82A6C) = ((int32_t)(U32(0x29EFF0) - 0x2486B0));
    }
    I32(0x2B218C) = 0;
    STEP(16, 0x2C96C /* slot_alloc */, 8, 0x29F148);
    STEP(17, 0x2C96C /* slot_alloc */, 11, 0x29F184);
    STEP(18, 0x2C96C /* slot_alloc */, 21, 0x29F17C);
    STEP(19, 0x2C96C /* slot_alloc */, 15, 0x29F034);
    STEP(20, 0x2C96C /* slot_alloc */, 14, 0x29F12C);
    STEP(21, 0x2C96C /* slot_alloc */, 4, 0x29F124);
    STEP(22, 0x2C96C /* slot_alloc */, 13, 0x29F054);
    STEP(23, 0x2C96C /* slot_alloc */, 7, 0x29F08C);
    STEP(24, 0x2C96C /* slot_alloc */, 6, 0x29F138);
    STEP(25, 0x2C96C /* slot_alloc */, 46, 0x29F13C);
    STEP(26, 0x2C96C /* slot_alloc */, 17, 0x29F150);
    STEP(27, 0x11D3A /* load_sprite_file */, 0x80963, (0x28A1C8 + (uint32_t)(I32(0x29F148)) * 0x58), 0x15DBE8, 0x3DF00, 0x245260);
    U32(0x29EFF0) = RESULT;
    STEP(28, 0x11D3A /* load_sprite_file */, 0x80970, (0x28A1C8 + (uint32_t)(I32(0x29F184)) * 0x58), U32(0x29EFF0), ((int32_t)(0x19BAE8 - U32(0x29EFF0))), 0x2451A0);
    U32(0x29EFF0) = RESULT;
    STEP(29, 0x11D3A /* load_sprite_file */, 0x8097D, (0x28A1C8 + (uint32_t)(I32(0x29F17C)) * 0x58), U32(0x29EFF0), ((int32_t)(0x19BAE8 - U32(0x29EFF0))), 0x2451D0);
    U32(0x29EFF0) = RESULT;
    STEP(30, 0x11D3A /* load_sprite_file */, 0x80988, (0x28A1C8 + (uint32_t)(I32(0x29F034)) * 0x58), U32(0x29EFF0), ((int32_t)(0x19BAE8 - U32(0x29EFF0))), 0x245200);
    U32(0x29EFF0) = RESULT;
    STEP(31, 0x11D3A /* load_sprite_file */, 0x80995, (0x28A1C8 + (uint32_t)(I32(0x29F12C)) * 0x58), U32(0x29EFF0), ((int32_t)(0x19BAE8 - U32(0x29EFF0))), 0x245230);
    U32(0x29EFF0) = RESULT;
    STEP(32, 0x11D3A /* load_sprite_file */, 0x8099D, (0x28A1C8 + (uint32_t)(I32(0x29F124)) * 0x58), U32(0x29EFF0), ((int32_t)(0x19BAE8 - U32(0x29EFF0))), 0x245290);
    U32(0x29EFF0) = RESULT;
    STEP(33, 0x11D3A /* load_sprite_file */, 0x809A7, (0x28A1C8 + (uint32_t)(I32(0x29F054)) * 0x58), U32(0x29EFF0), ((int32_t)(0x19BAE8 - U32(0x29EFF0))), 0x2452C0);
    U32(0x29EFF0) = RESULT;
    STEP(34, 0x11D3A /* load_sprite_file */, 0x809B2, (0x28A1C8 + (uint32_t)(I32(0x29F08C)) * 0x58), U32(0x29EFF0), ((int32_t)(0x19BAE8 - U32(0x29EFF0))), 0x2452F0);
    U32(0x29EFF0) = RESULT;
    STEP(35, 0x11D3A /* load_sprite_file */, 0x809BE, (0x28A1C8 + (uint32_t)(I32(0x29F138)) * 0x58), U32(0x29EFF0), ((int32_t)(0x19BAE8 - U32(0x29EFF0))), 0x245320);
    U32(0x29EFF0) = RESULT;
    STEP(36, 0x11D3A /* load_sprite_file */, 0x809C8, (0x28A1C8 + (uint32_t)(I32(0x29F13C)) * 0x58), U32(0x29EFF0), ((int32_t)(0x19BAE8 - U32(0x29EFF0))), 0x245350);
    U32(0x29EFF0) = RESULT;
    STEP(37, 0x11D3A /* load_sprite_file */, 0x809D3, (0x28A1C8 + (uint32_t)(I32(0x29F150)) * 0x58), U32(0x29EFF0), ((int32_t)(0x19BAE8 - U32(0x29EFF0))), 0x2453B0);
    U32(0x29EFF0) = RESULT;
    if (((int32_t)(U32(0x29EFF0) - 0x15DBE8)) > I32(0x82A9C)) {
        I32(0x82A9C) = ((int32_t)(U32(0x29EFF0) - 0x15DBE8));
    }
    GIVE((int32_t)(0x19BAE8 - U32(0x29EFF0)));
    GIVE(0);
}

struct stage_octopus_boss {
    uint16_t i;
};
const uint32_t z_stage_octopus_boss = FRAME(stage_octopus_boss, 0x0);
void w_stage_octopus_boss(uint32_t base)
{
    struct stage_octopus_boss *v = (struct stage_octopus_boss *)(M + base);

    switch (PLACE(stage_octopus_boss)) {
    case 1: goto s1;
    case 2: goto s2;
    case 3: goto s3;
    case 4: goto s4;
    case 5: goto s5;
    case 6: goto s6;
    case 7: goto s7;
    }
    for (v->i = 0x30; v->i < (uint16_t)(0x90); v->i++) {
        U32(0x283EB0 + (uint32_t)(v->i) * 0x8) = 0;
        I32((0x283EB0 + (uint32_t)(v->i) * 0x8) + 0x4) = 0;
    }
    ;
    STEP(1, 0x188BD /* sound_load */, 0x809DD, 0x3E, U32(0x29EFD0), ((int32_t)(0x283EB0 - U32(0x29EFD0))));
    U32(0x29EFF0) = RESULT;
    STEP(2, 0x188BD /* sound_load */, 0x80767, 0x4A, U32(0x29EFF0), ((int32_t)(0x283EB0 - U32(0x29EFF0))));
    U32(0x29EFF0) = RESULT;
    STEP(3, 0x188BD /* sound_load */, 0x809E7, 0x4B, U32(0x29EFF0), ((int32_t)(0x283EB0 - U32(0x29EFF0))));
    U32(0x29EFF0) = RESULT;
    if (((int32_t)(U32(0x29EFF0) - 0x2486B0)) > I32(0x82A6C)) {
        I32(0x82A6C) = ((int32_t)(U32(0x29EFF0) - 0x2486B0));
    }
    I32(0x2B218C) = 0;
    STEP(4, 0x2C96C /* slot_alloc */, 8, 0x29F148);
    STEP(5, 0x2C96C /* slot_alloc */, 99, 0x29F144);
    STEP(6, 0x11D3A /* load_sprite_file */, 0x80963, (0x28A1C8 + (uint32_t)(I32(0x29F148)) * 0x58), 0x15DBE8, 0x3DF00, 0x245260);
    U32(0x29EFF0) = RESULT;
    STEP(7, 0x11D3A /* load_sprite_file */, 0x803C9, (0x28A1C8 + (uint32_t)(I32(0x29F144)) * 0x58), U32(0x29EFF0), ((int32_t)(0x19BAE8 - U32(0x29EFF0))), 0x245290);
    U32(0x29EFF0) = RESULT;
    if (((int32_t)(U32(0x29EFF0) - 0x15DBE8)) > I32(0x82A9C)) {
        I32(0x82A9C) = ((int32_t)(U32(0x29EFF0) - 0x15DBE8));
    }
    GIVE((int32_t)(0x19BAE8 - U32(0x29EFF0)));
    GIVE(0);
}

struct stage_penguin_sprites {
    uint16_t i;
};
const uint32_t z_stage_penguin_sprites = FRAME(stage_penguin_sprites, 0x0);
void w_stage_penguin_sprites(uint32_t base)
{
    struct stage_penguin_sprites *v = (struct stage_penguin_sprites *)(M + base);

    switch (PLACE(stage_penguin_sprites)) {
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
    case 12: goto s12;
    case 13: goto s13;
    case 14: goto s14;
    case 15: goto s15;
    case 16: goto s16;
    case 17: goto s17;
    case 18: goto s18;
    case 19: goto s19;
    case 20: goto s20;
    case 21: goto s21;
    case 22: goto s22;
    case 23: goto s23;
    case 24: goto s24;
    case 25: goto s25;
    case 26: goto s26;
    case 27: goto s27;
    case 28: goto s28;
    case 29: goto s29;
    case 30: goto s30;
    case 31: goto s31;
    case 32: goto s32;
    case 33: goto s33;
    case 34: goto s34;
    case 35: goto s35;
    case 36: goto s36;
    case 37: goto s37;
    case 38: goto s38;
    case 39: goto s39;
    case 40: goto s40;
    case 41: goto s41;
    case 42: goto s42;
    }
    STEP0(1, 0x18EAA /* music_stop */);
    STEP(2, 0x18C14 /* music_load */, 0x80A35, 0, 0x295F18, 0x5400);
    U32(0x29EFF0) = RESULT;
    STEP(3, 0x18C14 /* music_load */, 0x80739, 1, U32(0x29EFF0), ((int32_t)(0x29B318 - U32(0x29EFF0))));
    U32(0x29EFF0) = RESULT;
    STEP(4, 0x18C14 /* music_load */, 0x808FD, 2, U32(0x29EFF0), ((int32_t)(0x29B318 - U32(0x29EFF0))));
    U32(0x29EFF0) = RESULT;
    STEP(5, 0x18C14 /* music_load */, 0x80A3E, 3, U32(0x29EFF0), ((int32_t)(0x29B318 - U32(0x29EFF0))));
    U32(0x29EFF0) = RESULT;
    STEP(6, 0x18C14 /* music_load */, 0x80909, 4, U32(0x29EFF0), ((int32_t)(0x29B318 - U32(0x29EFF0))));
    U32(0x29EFF0) = RESULT;
    for (v->i = 0x30; v->i < (uint16_t)(0x90); v->i++) {
        U32(0x283EB0 + (uint32_t)(v->i) * 0x8) = 0;
        I32((0x283EB0 + (uint32_t)(v->i) * 0x8) + 0x4) = 0;
    }
    ;
    STEP(7, 0x188BD /* sound_load */, 0x80913, 0x3D, U32(0x29EFD0), ((int32_t)(0x283EB0 - U32(0x29EFD0))));
    U32(0x29EFF0) = RESULT;
    STEP(8, 0x188BD /* sound_load */, 0x80A47, 0x4C, U32(0x29EFF0), ((int32_t)(0x283EB0 - U32(0x29EFF0))));
    U32(0x29EFF0) = RESULT;
    STEP(9, 0x188BD /* sound_load */, 0x80A51, 0x4D, U32(0x29EFF0), ((int32_t)(0x283EB0 - U32(0x29EFF0))));
    U32(0x29EFF0) = RESULT;
    STEP(10, 0x188BD /* sound_load */, 0x80A5B, 0x4E, U32(0x29EFF0), ((int32_t)(0x283EB0 - U32(0x29EFF0))));
    U32(0x29EFF0) = RESULT;
    STEP(11, 0x188BD /* sound_load */, 0x80A65, 0x3F, U32(0x29EFF0), ((int32_t)(0x283EB0 - U32(0x29EFF0))));
    U32(0x29EFF0) = RESULT;
    STEP(12, 0x188BD /* sound_load */, 0x80385, 0x40, U32(0x29EFF0), ((int32_t)(0x283EB0 - U32(0x29EFF0))));
    U32(0x29EFF0) = RESULT;
    if (((int32_t)(U32(0x29EFF0) - 0x2486B0)) > I32(0x82A6C)) {
        I32(0x82A6C) = ((int32_t)(U32(0x29EFF0) - 0x2486B0));
    }
    I32(0x2B218C) = 0;
    STEP(13, 0x2C96C /* slot_alloc */, 8, 0x29F148);
    STEP(14, 0x2C96C /* slot_alloc */, 12, 0x29F14C);
    STEP(15, 0x2C96C /* slot_alloc */, 8, 0x29F15C);
    STEP(16, 0x2C96C /* slot_alloc */, 12, 0x29F164);
    STEP(17, 0x2C96C /* slot_alloc */, 14, 0x29F118);
    STEP(18, 0x2C96C /* slot_alloc */, 4, 0x29F124);
    STEP(19, 0x2C96C /* slot_alloc */, 12, 0x29F110);
    STEP(20, 0x2C96C /* slot_alloc */, 21, 0x29F068);
    STEP(21, 0x2C96C /* slot_alloc */, 9, 0x29F114);
    STEP(22, 0x2C96C /* slot_alloc */, 36, 0x29F0E0);
    STEP(23, 0x2C96C /* slot_alloc */, 33, 0x29F10C);
    STEP(24, 0x2C96C /* slot_alloc */, 25, 0x29F11C);
    STEP(25, 0x2C96C /* slot_alloc */, 16, 0x29F0EC);
    STEP(26, 0x2C96C /* slot_alloc */, 16, 0x29F0E8);
    STEP(27, 0x2C96C /* slot_alloc */, 9, 0x29F100);
    STEP(28, 0x11D3A /* load_sprite_file */, 0x80963, (0x28A1C8 + (uint32_t)(I32(0x29F148)) * 0x58), 0x15DBE8, 0x3DF00, 0x245260);
    U32(0x29EFF0) = RESULT;
    STEP(29, 0x11D3A /* load_sprite_file */, 0x807AE, (0x28A1C8 + (uint32_t)(I32(0x29F14C)) * 0x58), U32(0x29EFF0), ((int32_t)(0x19BAE8 - U32(0x29EFF0))), 0x2451A0);
    U32(0x29EFF0) = RESULT;
    STEP(30, 0x11D3A /* load_sprite_file */, 0x807B9, (0x28A1C8 + (uint32_t)(I32(0x29F15C)) * 0x58), U32(0x29EFF0), ((int32_t)(0x19BAE8 - U32(0x29EFF0))), 0x2451D0);
    U32(0x29EFF0) = RESULT;
    STEP(31, 0x11D3A /* load_sprite_file */, 0x807C1, (0x28A1C8 + (uint32_t)(I32(0x29F164)) * 0x58), U32(0x29EFF0), ((int32_t)(0x19BAE8 - U32(0x29EFF0))), 0x245200);
    U32(0x29EFF0) = RESULT;
    STEP(32, 0x11D3A /* load_sprite_file */, 0x80A79, (0x28A1C8 + (uint32_t)(I32(0x29F118)) * 0x58), U32(0x29EFF0), ((int32_t)(0x19BAE8 - U32(0x29EFF0))), 0x245230);
    U32(0x29EFF0) = RESULT;
    STEP(33, 0x11D3A /* load_sprite_file */, 0x8099D, (0x28A1C8 + (uint32_t)(I32(0x29F124)) * 0x58), U32(0x29EFF0), ((int32_t)(0x19BAE8 - U32(0x29EFF0))), 0x245290);
    U32(0x29EFF0) = RESULT;
    STEP(34, 0x11D3A /* load_sprite_file */, 0x80A84, (0x28A1C8 + (uint32_t)(I32(0x29F110)) * 0x58), U32(0x29EFF0), ((int32_t)(0x19BAE8 - U32(0x29EFF0))), 0x2452C0);
    U32(0x29EFF0) = RESULT;
    STEP(35, 0x11D3A /* load_sprite_file */, 0x80A90, (0x28A1C8 + (uint32_t)(I32(0x29F068)) * 0x58), U32(0x29EFF0), ((int32_t)(0x19BAE8 - U32(0x29EFF0))), 0x2452F0);
    U32(0x29EFF0) = RESULT;
    STEP(36, 0x11D3A /* load_sprite_file */, 0x80A99, (0x28A1C8 + (uint32_t)(I32(0x29F114)) * 0x58), U32(0x29EFF0), ((int32_t)(0x19BAE8 - U32(0x29EFF0))), 0x245320);
    U32(0x29EFF0) = RESULT;
    STEP(37, 0x11D3A /* load_sprite_file */, 0x80AA4, (0x28A1C8 + (uint32_t)(I32(0x29F0E0)) * 0x58), U32(0x29EFF0), ((int32_t)(0x19BAE8 - U32(0x29EFF0))), 0x245350);
    U32(0x29EFF0) = RESULT;
    STEP(38, 0x11D3A /* load_sprite_file */, 0x80AB0, (0x28A1C8 + (uint32_t)(I32(0x29F10C)) * 0x58), U32(0x29EFF0), ((int32_t)(0x19BAE8 - U32(0x29EFF0))), 0x245350);
    U32(0x29EFF0) = RESULT;
    STEP(39, 0x11D3A /* load_sprite_file */, 0x80AB9, (0x28A1C8 + (uint32_t)(I32(0x29F11C)) * 0x58), U32(0x29EFF0), ((int32_t)(0x19BAE8 - U32(0x29EFF0))), 0x245470);
    U32(0x29EFF0) = RESULT;
    STEP(40, 0x11D3A /* load_sprite_file */, 0x80AC5, (0x28A1C8 + (uint32_t)(I32(0x29F0EC)) * 0x58), U32(0x29EFF0), ((int32_t)(0x19BAE8 - U32(0x29EFF0))), 0x2454A0);
    U32(0x29EFF0) = RESULT;
    STEP(41, 0x11D3A /* load_sprite_file */, 0x80AD2, (0x28A1C8 + (uint32_t)(I32(0x29F0E8)) * 0x58), U32(0x29EFF0), ((int32_t)(0x19BAE8 - U32(0x29EFF0))), 0x2454D0);
    U32(0x29EFF0) = RESULT;
    STEP(42, 0x11D3A /* load_sprite_file */, 0x80ADF, (0x28A1C8 + (uint32_t)(I32(0x29F100)) * 0x58), U32(0x29EFF0), ((int32_t)(0x19BAE8 - U32(0x29EFF0))), 0x245500);
    U32(0x29EFF0) = RESULT;
    if (((int32_t)(U32(0x29EFF0) - 0x15DBE8)) > I32(0x82A9C)) {
        I32(0x82A9C) = ((int32_t)(U32(0x29EFF0) - 0x15DBE8));
    }
    GIVE((int32_t)(0x19BAE8 - U32(0x29EFF0)));
    GIVE(0);
}

struct stage_penguin_boss {
    uint16_t i;
};
const uint32_t z_stage_penguin_boss = FRAME(stage_penguin_boss, 0x0);
void w_stage_penguin_boss(uint32_t base)
{
    struct stage_penguin_boss *v = (struct stage_penguin_boss *)(M + base);

    switch (PLACE(stage_penguin_boss)) {
    case 1: goto s1;
    case 2: goto s2;
    case 3: goto s3;
    case 4: goto s4;
    case 5: goto s5;
    case 6: goto s6;
    case 7: goto s7;
    case 8: goto s8;
    }
    for (v->i = 0x30; v->i < (uint16_t)(0x90); v->i++) {
        U32(0x283EB0 + (uint32_t)(v->i) * 0x8) = 0;
        I32((0x283EB0 + (uint32_t)(v->i) * 0x8) + 0x4) = 0;
    }
    ;
    STEP(1, 0x188BD /* sound_load */, 0x809DD, 0x3E, U32(0x29EFD0), ((int32_t)(0x283EB0 - U32(0x29EFD0))));
    U32(0x29EFF0) = RESULT;
    STEP(2, 0x188BD /* sound_load */, 0x80AEB, 0x4F, U32(0x29EFF0), ((int32_t)(0x283EB0 - U32(0x29EFF0))));
    U32(0x29EFF0) = RESULT;
    STEP(3, 0x188BD /* sound_load */, 0x80AF5, 0x50, U32(0x29EFF0), ((int32_t)(0x283EB0 - U32(0x29EFF0))));
    U32(0x29EFF0) = RESULT;
    STEP(4, 0x188BD /* sound_load */, 0x80AFF, 0x51, U32(0x29EFF0), ((int32_t)(0x283EB0 - U32(0x29EFF0))));
    U32(0x29EFF0) = RESULT;
    if (((int32_t)(U32(0x29EFF0) - 0x2486B0)) > I32(0x82A6C)) {
        I32(0x82A6C) = ((int32_t)(U32(0x29EFF0) - 0x2486B0));
    }
    I32(0x2B218C) = 0;
    STEP(5, 0x2C96C /* slot_alloc */, 8, 0x29F148);
    STEP(6, 0x2C96C /* slot_alloc */, 30, 0x29F0F4);
    STEP(7, 0x11D3A /* load_sprite_file */, 0x80963, (0x28A1C8 + (uint32_t)(I32(0x29F148)) * 0x58), 0x15DBE8, 0x3DF00, 0x245260);
    U32(0x29EFF0) = RESULT;
    STEP(8, 0x11D3A /* load_sprite_file */, 0x803D6, (0x28A1C8 + (uint32_t)(I32(0x29F0F4)) * 0x58), U32(0x29EFF0), ((int32_t)(0x19BAE8 - U32(0x29EFF0))), 0x2451A0);
    U32(0x29EFF0) = RESULT;
    if (((int32_t)(U32(0x29EFF0) - 0x15DBE8)) > I32(0x82A9C)) {
        I32(0x82A9C) = ((int32_t)(U32(0x29EFF0) - 0x15DBE8));
    }
    GIVE((int32_t)(0x19BAE8 - U32(0x29EFF0)));
    GIVE(0);
}

struct stage_armadillo_sprites {
    uint16_t i;
};
const uint32_t z_stage_armadillo_sprites = FRAME(stage_armadillo_sprites, 0x0);
void w_stage_armadillo_sprites(uint32_t base)
{
    struct stage_armadillo_sprites *v = (struct stage_armadillo_sprites *)(M + base);

    switch (PLACE(stage_armadillo_sprites)) {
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
    case 12: goto s12;
    case 13: goto s13;
    case 14: goto s14;
    case 15: goto s15;
    case 16: goto s16;
    case 17: goto s17;
    case 18: goto s18;
    case 19: goto s19;
    case 20: goto s20;
    case 21: goto s21;
    case 22: goto s22;
    case 23: goto s23;
    case 24: goto s24;
    case 25: goto s25;
    case 26: goto s26;
    case 27: goto s27;
    case 28: goto s28;
    case 29: goto s29;
    case 30: goto s30;
    case 31: goto s31;
    case 32: goto s32;
    case 33: goto s33;
    case 34: goto s34;
    case 35: goto s35;
    case 36: goto s36;
    case 37: goto s37;
    case 38: goto s38;
    case 39: goto s39;
    case 40: goto s40;
    case 41: goto s41;
    case 42: goto s42;
    }
    STEP0(1, 0x18EAA /* music_stop */);
    STEP(2, 0x18C14 /* music_load */, 0x80B50, 0, 0x295F18, 0x5400);
    U32(0x29EFF0) = RESULT;
    STEP(3, 0x18C14 /* music_load */, 0x80739, 1, U32(0x29EFF0), ((int32_t)(0x29B318 - U32(0x29EFF0))));
    U32(0x29EFF0) = RESULT;
    STEP(4, 0x18C14 /* music_load */, 0x808FD, 2, U32(0x29EFF0), ((int32_t)(0x29B318 - U32(0x29EFF0))));
    U32(0x29EFF0) = RESULT;
    STEP(5, 0x18C14 /* music_load */, 0x80A3E, 3, U32(0x29EFF0), ((int32_t)(0x29B318 - U32(0x29EFF0))));
    U32(0x29EFF0) = RESULT;
    STEP(6, 0x18C14 /* music_load */, 0x80909, 4, U32(0x29EFF0), ((int32_t)(0x29B318 - U32(0x29EFF0))));
    U32(0x29EFF0) = RESULT;
    for (v->i = 0x30; v->i < (uint16_t)(0x90); v->i++) {
        U32(0x283EB0 + (uint32_t)(v->i) * 0x8) = 0;
        I32((0x283EB0 + (uint32_t)(v->i) * 0x8) + 0x4) = 0;
    }
    ;
    STEP(7, 0x188BD /* sound_load */, 0x80913, 0x3D, U32(0x29EFD0), ((int32_t)(0x283EB0 - U32(0x29EFD0))));
    U32(0x29EFF0) = RESULT;
    STEP(8, 0x188BD /* sound_load */, 0x80B59, 0x52, U32(0x29EFF0), ((int32_t)(0x283EB0 - U32(0x29EFF0))));
    U32(0x29EFF0) = RESULT;
    STEP(9, 0x188BD /* sound_load */, 0x80B63, 0x53, U32(0x29EFF0), ((int32_t)(0x283EB0 - U32(0x29EFF0))));
    U32(0x29EFF0) = RESULT;
    STEP(10, 0x188BD /* sound_load */, 0x80B6D, 0x54, U32(0x29EFF0), ((int32_t)(0x283EB0 - U32(0x29EFF0))));
    U32(0x29EFF0) = RESULT;
    STEP(11, 0x188BD /* sound_load */, 0x80A65, 0x3F, U32(0x29EFF0), ((int32_t)(0x283EB0 - U32(0x29EFF0))));
    U32(0x29EFF0) = RESULT;
    STEP(12, 0x188BD /* sound_load */, 0x80385, 0x40, U32(0x29EFF0), ((int32_t)(0x283EB0 - U32(0x29EFF0))));
    U32(0x29EFF0) = RESULT;
    if (((int32_t)(U32(0x29EFF0) - 0x2486B0)) > I32(0x82A6C)) {
        I32(0x82A6C) = ((int32_t)(U32(0x29EFF0) - 0x2486B0));
    }
    I32(0x2B218C) = 0;
    STEP(13, 0x2C96C /* slot_alloc */, 8, 0x29F148);
    STEP(14, 0x2C96C /* slot_alloc */, 12, 0x29F14C);
    STEP(15, 0x2C96C /* slot_alloc */, 2, 0x29F120);
    STEP(16, 0x2C96C /* slot_alloc */, 8, 0x29F080);
    STEP(17, 0x2C96C /* slot_alloc */, 5, 0x29F0E4);
    STEP(18, 0x2C96C /* slot_alloc */, 4, 0x29F124);
    STEP(19, 0x2C96C /* slot_alloc */, 12, 0x29F110);
    STEP(20, 0x2C96C /* slot_alloc */, 21, 0x29F068);
    STEP(21, 0x2C96C /* slot_alloc */, 7, 0x29F0CC);
    STEP(22, 0x2C96C /* slot_alloc */, 36, 0x29F0E0);
    STEP(23, 0x2C96C /* slot_alloc */, 33, 0x29F10C);
    STEP(24, 0x2C96C /* slot_alloc */, 13, 0x29F0DC);
    STEP(25, 0x2C96C /* slot_alloc */, 10, 0x29F0C4);
    STEP(26, 0x2C96C /* slot_alloc */, 9, 0x29F108);
    STEP(27, 0x2C96C /* slot_alloc */, 24, 0x29F0D0);
    STEP(28, 0x11D3A /* load_sprite_file */, 0x80963, (0x28A1C8 + (uint32_t)(I32(0x29F148)) * 0x58), 0x15DBE8, 0x3DF00, 0x245260);
    U32(0x29EFF0) = RESULT;
    STEP(29, 0x11D3A /* load_sprite_file */, 0x807AE, (0x28A1C8 + (uint32_t)(I32(0x29F14C)) * 0x58), U32(0x29EFF0), ((int32_t)(0x19BAE8 - U32(0x29EFF0))), 0x2451A0);
    U32(0x29EFF0) = RESULT;
    STEP(30, 0x11D3A /* load_sprite_file */, 0x80B77, (0x28A1C8 + (uint32_t)(I32(0x29F120)) * 0x58), U32(0x29EFF0), ((int32_t)(0x19BAE8 - U32(0x29EFF0))), 0x2451D0);
    U32(0x29EFF0) = RESULT;
    STEP(31, 0x11D3A /* load_sprite_file */, 0x80B81, (0x28A1C8 + (uint32_t)(I32(0x29F080)) * 0x58), U32(0x29EFF0), ((int32_t)(0x19BAE8 - U32(0x29EFF0))), 0x245200);
    U32(0x29EFF0) = RESULT;
    STEP(32, 0x11D3A /* load_sprite_file */, 0x80B8C, (0x28A1C8 + (uint32_t)(I32(0x29F0E4)) * 0x58), U32(0x29EFF0), ((int32_t)(0x19BAE8 - U32(0x29EFF0))), 0x245230);
    U32(0x29EFF0) = RESULT;
    STEP(33, 0x11D3A /* load_sprite_file */, 0x8099D, (0x28A1C8 + (uint32_t)(I32(0x29F124)) * 0x58), U32(0x29EFF0), ((int32_t)(0x19BAE8 - U32(0x29EFF0))), 0x245290);
    U32(0x29EFF0) = RESULT;
    STEP(34, 0x11D3A /* load_sprite_file */, 0x80A84, (0x28A1C8 + (uint32_t)(I32(0x29F110)) * 0x58), U32(0x29EFF0), ((int32_t)(0x19BAE8 - U32(0x29EFF0))), 0x2452C0);
    U32(0x29EFF0) = RESULT;
    STEP(35, 0x11D3A /* load_sprite_file */, 0x80A90, (0x28A1C8 + (uint32_t)(I32(0x29F068)) * 0x58), U32(0x29EFF0), ((int32_t)(0x19BAE8 - U32(0x29EFF0))), 0x2452F0);
    U32(0x29EFF0) = RESULT;
    STEP(36, 0x11D3A /* load_sprite_file */, 0x80B98, (0x28A1C8 + (uint32_t)(I32(0x29F0CC)) * 0x58), U32(0x29EFF0), ((int32_t)(0x19BAE8 - U32(0x29EFF0))), 0x245320);
    U32(0x29EFF0) = RESULT;
    STEP(37, 0x11D3A /* load_sprite_file */, 0x80AA4, (0x28A1C8 + (uint32_t)(I32(0x29F0E0)) * 0x58), U32(0x29EFF0), ((int32_t)(0x19BAE8 - U32(0x29EFF0))), 0x245350);
    U32(0x29EFF0) = RESULT;
    STEP(38, 0x11D3A /* load_sprite_file */, 0x80AB0, (0x28A1C8 + (uint32_t)(I32(0x29F10C)) * 0x58), U32(0x29EFF0), ((int32_t)(0x19BAE8 - U32(0x29EFF0))), 0x245350);
    U32(0x29EFF0) = RESULT;
    STEP(39, 0x11D3A /* load_sprite_file */, 0x80BA2, (0x28A1C8 + (uint32_t)(I32(0x29F0DC)) * 0x58), U32(0x29EFF0), ((int32_t)(0x19BAE8 - U32(0x29EFF0))), 0x245470);
    U32(0x29EFF0) = RESULT;
    STEP(40, 0x11D3A /* load_sprite_file */, 0x80BAE, (0x28A1C8 + (uint32_t)(I32(0x29F0C4)) * 0x58), U32(0x29EFF0), ((int32_t)(0x19BAE8 - U32(0x29EFF0))), 0x2454A0);
    U32(0x29EFF0) = RESULT;
    STEP(41, 0x11D3A /* load_sprite_file */, 0x80BBB, (0x28A1C8 + (uint32_t)(I32(0x29F108)) * 0x58), U32(0x29EFF0), ((int32_t)(0x19BAE8 - U32(0x29EFF0))), 0x245560);
    U32(0x29EFF0) = RESULT;
    STEP(42, 0x11D3A /* load_sprite_file */, 0x80BC6, (0x28A1C8 + (uint32_t)(I32(0x29F0D0)) * 0x58), U32(0x29EFF0), ((int32_t)(0x19BAE8 - U32(0x29EFF0))), 0x245590);
    U32(0x29EFF0) = RESULT;
    if (((int32_t)(U32(0x29EFF0) - 0x15DBE8)) > I32(0x82A9C)) {
        I32(0x82A9C) = ((int32_t)(U32(0x29EFF0) - 0x15DBE8));
    }
    GIVE((int32_t)(0x19BAE8 - U32(0x29EFF0)));
    GIVE(0);
}

struct stage_armadillo_boss {
    uint16_t i;
};
const uint32_t z_stage_armadillo_boss = FRAME(stage_armadillo_boss, 0x0);
void w_stage_armadillo_boss(uint32_t base)
{
    struct stage_armadillo_boss *v = (struct stage_armadillo_boss *)(M + base);

    switch (PLACE(stage_armadillo_boss)) {
    case 1: goto s1;
    case 2: goto s2;
    case 3: goto s3;
    case 4: goto s4;
    case 5: goto s5;
    case 6: goto s6;
    case 7: goto s7;
    case 8: goto s8;
    }
    for (v->i = 0x30; v->i < (uint16_t)(0x90); v->i++) {
        U32(0x283EB0 + (uint32_t)(v->i) * 0x8) = 0;
        I32((0x283EB0 + (uint32_t)(v->i) * 0x8) + 0x4) = 0;
    }
    ;
    STEP(1, 0x188BD /* sound_load */, 0x809DD, 0x3E, U32(0x29EFD0), ((int32_t)(0x283EB0 - U32(0x29EFD0))));
    U32(0x29EFF0) = RESULT;
    STEP(2, 0x188BD /* sound_load */, 0x80A47, 0x55, U32(0x29EFF0), ((int32_t)(0x283EB0 - U32(0x29EFF0))));
    U32(0x29EFF0) = RESULT;
    STEP(3, 0x188BD /* sound_load */, 0x80BD2, 0x56, U32(0x29EFF0), ((int32_t)(0x283EB0 - U32(0x29EFF0))));
    U32(0x29EFF0) = RESULT;
    STEP(4, 0x188BD /* sound_load */, 0x80BDC, 0x57, U32(0x29EFF0), ((int32_t)(0x283EB0 - U32(0x29EFF0))));
    U32(0x29EFF0) = RESULT;
    if (((int32_t)(U32(0x29EFF0) - 0x2486B0)) > I32(0x82A6C)) {
        I32(0x82A6C) = ((int32_t)(U32(0x29EFF0) - 0x2486B0));
    }
    I32(0x2B218C) = 0;
    STEP(5, 0x2C96C /* slot_alloc */, 8, 0x29F148);
    STEP(6, 0x2C96C /* slot_alloc */, 36, 0x29F0F8);
    STEP(7, 0x11D3A /* load_sprite_file */, 0x80963, (0x28A1C8 + (uint32_t)(I32(0x29F148)) * 0x58), 0x15DBE8, 0x3DF00, 0x245260);
    U32(0x29EFF0) = RESULT;
    STEP(8, 0x11D3A /* load_sprite_file */, 0x803E3, (0x28A1C8 + (uint32_t)(I32(0x29F0F8)) * 0x58), U32(0x29EFF0), ((int32_t)(0x19BAE8 - U32(0x29EFF0))), 0x245290);
    U32(0x29EFF0) = RESULT;
    if (((int32_t)(U32(0x29EFF0) - 0x15DBE8)) > I32(0x82A9C)) {
        I32(0x82A9C) = ((int32_t)(U32(0x29EFF0) - 0x15DBE8));
    }
    GIVE((int32_t)(0x19BAE8 - U32(0x29EFF0)));
    GIVE(0);
}

struct stage_mammoth_sprites {
    uint16_t i;
};
const uint32_t z_stage_mammoth_sprites = FRAME(stage_mammoth_sprites, 0x0);
void w_stage_mammoth_sprites(uint32_t base)
{
    struct stage_mammoth_sprites *v = (struct stage_mammoth_sprites *)(M + base);

    switch (PLACE(stage_mammoth_sprites)) {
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
    case 12: goto s12;
    case 13: goto s13;
    case 14: goto s14;
    case 15: goto s15;
    case 16: goto s16;
    case 17: goto s17;
    case 18: goto s18;
    case 19: goto s19;
    case 20: goto s20;
    case 21: goto s21;
    case 22: goto s22;
    case 23: goto s23;
    case 24: goto s24;
    case 25: goto s25;
    case 26: goto s26;
    case 27: goto s27;
    case 28: goto s28;
    case 29: goto s29;
    case 30: goto s30;
    case 31: goto s31;
    case 32: goto s32;
    case 33: goto s33;
    case 34: goto s34;
    case 35: goto s35;
    case 36: goto s36;
    case 37: goto s37;
    case 38: goto s38;
    case 39: goto s39;
    case 40: goto s40;
    case 41: goto s41;
    case 42: goto s42;
    }
    STEP0(1, 0x18EAA /* music_stop */);
    STEP(2, 0x18C14 /* music_load */, 0x80C2A, 0, 0x295F18, 0x5400);
    U32(0x29EFF0) = RESULT;
    STEP(3, 0x18C14 /* music_load */, 0x80739, 1, U32(0x29EFF0), ((int32_t)(0x29B318 - U32(0x29EFF0))));
    U32(0x29EFF0) = RESULT;
    STEP(4, 0x18C14 /* music_load */, 0x808FD, 2, U32(0x29EFF0), ((int32_t)(0x29B318 - U32(0x29EFF0))));
    U32(0x29EFF0) = RESULT;
    STEP(5, 0x18C14 /* music_load */, 0x80A3E, 3, U32(0x29EFF0), ((int32_t)(0x29B318 - U32(0x29EFF0))));
    U32(0x29EFF0) = RESULT;
    STEP(6, 0x18C14 /* music_load */, 0x80909, 4, U32(0x29EFF0), ((int32_t)(0x29B318 - U32(0x29EFF0))));
    U32(0x29EFF0) = RESULT;
    for (v->i = 0x30; v->i < (uint16_t)(0x90); v->i++) {
        U32(0x283EB0 + (uint32_t)(v->i) * 0x8) = 0;
        I32((0x283EB0 + (uint32_t)(v->i) * 0x8) + 0x4) = 0;
    }
    ;
    STEP(7, 0x188BD /* sound_load */, 0x80913, 0x3D, U32(0x29EFD0), ((int32_t)(0x283EB0 - U32(0x29EFD0))));
    U32(0x29EFF0) = RESULT;
    STEP(8, 0x188BD /* sound_load */, 0x80C36, 0x58, U32(0x29EFF0), ((int32_t)(0x283EB0 - U32(0x29EFF0))));
    U32(0x29EFF0) = RESULT;
    STEP(9, 0x188BD /* sound_load */, 0x80C40, 0x59, U32(0x29EFF0), ((int32_t)(0x283EB0 - U32(0x29EFF0))));
    U32(0x29EFF0) = RESULT;
    STEP(10, 0x188BD /* sound_load */, 0x80C4A, 0x5A, U32(0x29EFF0), ((int32_t)(0x283EB0 - U32(0x29EFF0))));
    U32(0x29EFF0) = RESULT;
    STEP(11, 0x188BD /* sound_load */, 0x80C54, 0x5B, U32(0x29EFF0), ((int32_t)(0x283EB0 - U32(0x29EFF0))));
    U32(0x29EFF0) = RESULT;
    STEP(12, 0x188BD /* sound_load */, 0x80C5E, 0x5C, U32(0x29EFF0), ((int32_t)(0x283EB0 - U32(0x29EFF0))));
    U32(0x29EFF0) = RESULT;
    STEP(13, 0x188BD /* sound_load */, 0x80A65, 0x3F, U32(0x29EFF0), ((int32_t)(0x283EB0 - U32(0x29EFF0))));
    U32(0x29EFF0) = RESULT;
    STEP(14, 0x188BD /* sound_load */, 0x80385, 0x40, U32(0x29EFF0), ((int32_t)(0x283EB0 - U32(0x29EFF0))));
    U32(0x29EFF0) = RESULT;
    if (((int32_t)(U32(0x29EFF0) - 0x2486B0)) > I32(0x82A6C)) {
        I32(0x82A6C) = ((int32_t)(U32(0x29EFF0) - 0x2486B0));
    }
    I32(0x2B218C) = 0;
    STEP(15, 0x2C96C /* slot_alloc */, 8, 0x29F148);
    STEP(16, 0x2C96C /* slot_alloc */, 16, 0x29F104);
    STEP(17, 0x2C96C /* slot_alloc */, 2, 0x29F120);
    STEP(18, 0x2C96C /* slot_alloc */, 8, 0x29F080);
    STEP(19, 0x2C96C /* slot_alloc */, 13, 0x29F0F0);
    STEP(20, 0x2C96C /* slot_alloc */, 4, 0x29F124);
    STEP(21, 0x2C96C /* slot_alloc */, 7, 0x29F0FC);
    STEP(22, 0x2C96C /* slot_alloc */, 7, 0x29F08C);
    STEP(23, 0x2C96C /* slot_alloc */, 9, 0x29F0BC);
    STEP(24, 0x2C96C /* slot_alloc */, 36, 0x29F0E0);
    STEP(25, 0x2C96C /* slot_alloc */, 33, 0x29F10C);
    STEP(26, 0x2C96C /* slot_alloc */, 13, 0x29F0DC);
    STEP(27, 0x2C96C /* slot_alloc */, 10, 0x29F0C4);
    STEP(28, 0x2C96C /* slot_alloc */, 21, 0x29F0D8);
    STEP(29, 0x11D3A /* load_sprite_file */, 0x80963, (0x28A1C8 + (uint32_t)(I32(0x29F148)) * 0x58), 0x15DBE8, 0x3DF00, 0x245260);
    U32(0x29EFF0) = RESULT;
    STEP(30, 0x11D3A /* load_sprite_file */, 0x80C68, (0x28A1C8 + (uint32_t)(I32(0x29F104)) * 0x58), U32(0x29EFF0), ((int32_t)(0x19BAE8 - U32(0x29EFF0))), 0x2451A0);
    U32(0x29EFF0) = RESULT;
    STEP(31, 0x11D3A /* load_sprite_file */, 0x80B77, (0x28A1C8 + (uint32_t)(I32(0x29F120)) * 0x58), U32(0x29EFF0), ((int32_t)(0x19BAE8 - U32(0x29EFF0))), 0x2451D0);
    U32(0x29EFF0) = RESULT;
    STEP(32, 0x11D3A /* load_sprite_file */, 0x80B81, (0x28A1C8 + (uint32_t)(I32(0x29F080)) * 0x58), U32(0x29EFF0), ((int32_t)(0x19BAE8 - U32(0x29EFF0))), 0x245200);
    U32(0x29EFF0) = RESULT;
    STEP(33, 0x11D3A /* load_sprite_file */, 0x80C75, (0x28A1C8 + (uint32_t)(I32(0x29F0F0)) * 0x58), U32(0x29EFF0), ((int32_t)(0x19BAE8 - U32(0x29EFF0))), 0x245230);
    U32(0x29EFF0) = RESULT;
    STEP(34, 0x11D3A /* load_sprite_file */, 0x8099D, (0x28A1C8 + (uint32_t)(I32(0x29F124)) * 0x58), U32(0x29EFF0), ((int32_t)(0x19BAE8 - U32(0x29EFF0))), 0x245290);
    U32(0x29EFF0) = RESULT;
    STEP(35, 0x11D3A /* load_sprite_file */, 0x80C7F, (0x28A1C8 + (uint32_t)(I32(0x29F0FC)) * 0x58), U32(0x29EFF0), ((int32_t)(0x19BAE8 - U32(0x29EFF0))), 0x2452C0);
    U32(0x29EFF0) = RESULT;
    STEP(36, 0x11D3A /* load_sprite_file */, 0x809B2, (0x28A1C8 + (uint32_t)(I32(0x29F08C)) * 0x58), U32(0x29EFF0), ((int32_t)(0x19BAE8 - U32(0x29EFF0))), 0x2452F0);
    U32(0x29EFF0) = RESULT;
    STEP(37, 0x11D3A /* load_sprite_file */, 0x80C8B, (0x28A1C8 + (uint32_t)(I32(0x29F0BC)) * 0x58), U32(0x29EFF0), ((int32_t)(0x19BAE8 - U32(0x29EFF0))), 0x245320);
    U32(0x29EFF0) = RESULT;
    STEP(38, 0x11D3A /* load_sprite_file */, 0x80AA4, (0x28A1C8 + (uint32_t)(I32(0x29F0E0)) * 0x58), U32(0x29EFF0), ((int32_t)(0x19BAE8 - U32(0x29EFF0))), 0x245350);
    U32(0x29EFF0) = RESULT;
    STEP(39, 0x11D3A /* load_sprite_file */, 0x80AB0, (0x28A1C8 + (uint32_t)(I32(0x29F10C)) * 0x58), U32(0x29EFF0), ((int32_t)(0x19BAE8 - U32(0x29EFF0))), 0x245350);
    U32(0x29EFF0) = RESULT;
    STEP(40, 0x11D3A /* load_sprite_file */, 0x80BA2, (0x28A1C8 + (uint32_t)(I32(0x29F0DC)) * 0x58), U32(0x29EFF0), ((int32_t)(0x19BAE8 - U32(0x29EFF0))), 0x245470);
    U32(0x29EFF0) = RESULT;
    STEP(41, 0x11D3A /* load_sprite_file */, 0x80BAE, (0x28A1C8 + (uint32_t)(I32(0x29F0C4)) * 0x58), U32(0x29EFF0), ((int32_t)(0x19BAE8 - U32(0x29EFF0))), 0x2454A0);
    U32(0x29EFF0) = RESULT;
    STEP(42, 0x11D3A /* load_sprite_file */, 0x80C98, (0x28A1C8 + (uint32_t)(I32(0x29F0D8)) * 0x58), U32(0x29EFF0), ((int32_t)(0x19BAE8 - U32(0x29EFF0))), 0x245560);
    U32(0x29EFF0) = RESULT;
    if (((int32_t)(U32(0x29EFF0) - 0x15DBE8)) > I32(0x82A9C)) {
        I32(0x82A9C) = ((int32_t)(U32(0x29EFF0) - 0x15DBE8));
    }
    GIVE((int32_t)(0x19BAE8 - U32(0x29EFF0)));
    GIVE(0);
}

struct stage_mammoth_boss {
    uint16_t i;
};
const uint32_t z_stage_mammoth_boss = FRAME(stage_mammoth_boss, 0x0);
void w_stage_mammoth_boss(uint32_t base)
{
    struct stage_mammoth_boss *v = (struct stage_mammoth_boss *)(M + base);

    switch (PLACE(stage_mammoth_boss)) {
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
    for (v->i = 0x30; v->i < (uint16_t)(0x90); v->i++) {
        U32(0x283EB0 + (uint32_t)(v->i) * 0x8) = 0;
        I32((0x283EB0 + (uint32_t)(v->i) * 0x8) + 0x4) = 0;
    }
    ;
    STEP(1, 0x188BD /* sound_load */, 0x809DD, 0x3E, U32(0x29EFD0), ((int32_t)(0x283EB0 - U32(0x29EFD0))));
    U32(0x29EFF0) = RESULT;
    STEP(2, 0x188BD /* sound_load */, 0x80CA5, 0x5D, U32(0x29EFF0), ((int32_t)(0x283EB0 - U32(0x29EFF0))));
    U32(0x29EFF0) = RESULT;
    STEP(3, 0x188BD /* sound_load */, 0x80CAF, 0x5E, U32(0x29EFF0), ((int32_t)(0x283EB0 - U32(0x29EFF0))));
    U32(0x29EFF0) = RESULT;
    STEP(4, 0x188BD /* sound_load */, 0x80CB9, 0x5F, U32(0x29EFF0), ((int32_t)(0x283EB0 - U32(0x29EFF0))));
    U32(0x29EFF0) = RESULT;
    STEP(5, 0x188BD /* sound_load */, 0x80CC3, 0x60, U32(0x29EFF0), ((int32_t)(0x283EB0 - U32(0x29EFF0))));
    U32(0x29EFF0) = RESULT;
    if (((int32_t)(U32(0x29EFF0) - 0x2486B0)) > I32(0x82A6C)) {
        I32(0x82A6C) = ((int32_t)(U32(0x29EFF0) - 0x2486B0));
    }
    I32(0x2B218C) = 0;
    STEP(6, 0x2C96C /* slot_alloc */, 8, 0x29F148);
    STEP(7, 0x2C96C /* slot_alloc */, 46, 0x29F0D4);
    STEP(8, 0x11D3A /* load_sprite_file */, 0x80963, (0x28A1C8 + (uint32_t)(I32(0x29F148)) * 0x58), 0x15DBE8, 0x3DF00, 0x245260);
    U32(0x29EFF0) = RESULT;
    STEP(9, 0x11D3A /* load_sprite_file */, 0x803F0, (0x28A1C8 + (uint32_t)(I32(0x29F0D4)) * 0x58), U32(0x29EFF0), ((int32_t)(0x19BAE8 - U32(0x29EFF0))), 0x2451D0);
    U32(0x29EFF0) = RESULT;
    if (((int32_t)(U32(0x29EFF0) - 0x15DBE8)) > I32(0x82A9C)) {
        I32(0x82A9C) = ((int32_t)(U32(0x29EFF0) - 0x15DBE8));
    }
    GIVE((int32_t)(0x19BAE8 - U32(0x29EFF0)));
    GIVE(0);
}

struct stage_eagle_sprites {
    uint16_t i;
};
const uint32_t z_stage_eagle_sprites = FRAME(stage_eagle_sprites, 0x0);
void w_stage_eagle_sprites(uint32_t base)
{
    struct stage_eagle_sprites *v = (struct stage_eagle_sprites *)(M + base);

    switch (PLACE(stage_eagle_sprites)) {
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
    case 12: goto s12;
    case 13: goto s13;
    case 14: goto s14;
    case 15: goto s15;
    case 16: goto s16;
    case 17: goto s17;
    case 18: goto s18;
    case 19: goto s19;
    case 20: goto s20;
    case 21: goto s21;
    case 22: goto s22;
    case 23: goto s23;
    case 24: goto s24;
    case 25: goto s25;
    case 26: goto s26;
    case 27: goto s27;
    case 28: goto s28;
    case 29: goto s29;
    case 30: goto s30;
    case 31: goto s31;
    case 32: goto s32;
    case 33: goto s33;
    case 34: goto s34;
    case 35: goto s35;
    case 36: goto s36;
    case 37: goto s37;
    case 38: goto s38;
    case 39: goto s39;
    case 40: goto s40;
    case 41: goto s41;
    case 42: goto s42;
    case 43: goto s43;
    case 44: goto s44;
    case 45: goto s45;
    case 46: goto s46;
    case 47: goto s47;
    case 48: goto s48;
    case 49: goto s49;
    case 50: goto s50;
    case 51: goto s51;
    }
    STEP0(1, 0x18EAA /* music_stop */);
    STEP(2, 0x18C14 /* music_load */, 0x80D11, 0, 0x295F18, 0x5400);
    U32(0x29EFF0) = RESULT;
    STEP(3, 0x18C14 /* music_load */, 0x80739, 1, U32(0x29EFF0), ((int32_t)(0x29B318 - U32(0x29EFF0))));
    U32(0x29EFF0) = RESULT;
    STEP(4, 0x18C14 /* music_load */, 0x808FD, 2, U32(0x29EFF0), ((int32_t)(0x29B318 - U32(0x29EFF0))));
    U32(0x29EFF0) = RESULT;
    STEP(5, 0x18C14 /* music_load */, 0x80A3E, 3, U32(0x29EFF0), ((int32_t)(0x29B318 - U32(0x29EFF0))));
    U32(0x29EFF0) = RESULT;
    STEP(6, 0x18C14 /* music_load */, 0x80909, 4, U32(0x29EFF0), ((int32_t)(0x29B318 - U32(0x29EFF0))));
    U32(0x29EFF0) = RESULT;
    for (v->i = 0x30; v->i < (uint16_t)(0x90); v->i++) {
        U32(0x283EB0 + (uint32_t)(v->i) * 0x8) = 0;
        I32((0x283EB0 + (uint32_t)(v->i) * 0x8) + 0x4) = 0;
    }
    ;
    STEP(7, 0x188BD /* sound_load */, 0x80913, 0x3D, U32(0x29EFD0), ((int32_t)(0x283EB0 - U32(0x29EFD0))));
    U32(0x29EFF0) = RESULT;
    STEP(8, 0x188BD /* sound_load */, 0x80767, 0x30, U32(0x29EFF0), ((int32_t)(0x283EB0 - U32(0x29EFF0))));
    U32(0x29EFF0) = RESULT;
    STEP(9, 0x188BD /* sound_load */, 0x80771, 0x31, U32(0x29EFF0), ((int32_t)(0x283EB0 - U32(0x29EFF0))));
    U32(0x29EFF0) = RESULT;
    STEP(10, 0x188BD /* sound_load */, 0x80A65, 0x3F, U32(0x29EFF0), ((int32_t)(0x283EB0 - U32(0x29EFF0))));
    U32(0x29EFF0) = RESULT;
    STEP(11, 0x188BD /* sound_load */, 0x80385, 0x40, U32(0x29EFF0), ((int32_t)(0x283EB0 - U32(0x29EFF0))));
    U32(0x29EFF0) = RESULT;
    if (((int32_t)(U32(0x29EFF0) - 0x2486B0)) > I32(0x82A6C)) {
        I32(0x82A6C) = ((int32_t)(U32(0x29EFF0) - 0x2486B0));
    }
    I32(0x2B218C) = 0;
    STEP(12, 0x2C96C /* slot_alloc */, 8, 0x29F148);
    STEP(13, 0x2C96C /* slot_alloc */, 11, 0x29F088);
    STEP(14, 0x2C96C /* slot_alloc */, 2, 0x29F074);
    STEP(15, 0x2C96C /* slot_alloc */, 2, 0x29F120);
    STEP(16, 0x2C96C /* slot_alloc */, 8, 0x29F080);
    STEP(17, 0x2C96C /* slot_alloc */, 32, 0x29F140);
    STEP(18, 0x2C96C /* slot_alloc */, 4, 0x29F124);
    STEP(19, 0x2C96C /* slot_alloc */, 25, 0x29F188);
    STEP(20, 0x2C96C /* slot_alloc */, 7, 0x29F08C);
    STEP(21, 0x2C96C /* slot_alloc */, 9, 0x29F0BC);
    STEP(22, 0x2C96C /* slot_alloc */, 36, 0x29F0E0);
    STEP(23, 0x2C96C /* slot_alloc */, 33, 0x29F10C);
    STEP(24, 0x2C96C /* slot_alloc */, 10, 0x29F0C4);
    STEP(25, 0x2C96C /* slot_alloc */, 6, 0x29F094);
    STEP(26, 0x2C96C /* slot_alloc */, 10, 0x29F060);
    STEP(27, 0x2C96C /* slot_alloc */, 10, 0x29F0B4);
    STEP(28, 0x2C96C /* slot_alloc */, 2, 0x29F154);
    STEP(29, 0x2C96C /* slot_alloc */, 10, 0x29F09C);
    STEP(30, 0x2C96C /* slot_alloc */, 13, 0x29F078);
    STEP(31, 0x2C96C /* slot_alloc */, 20, 0x29F0A0);
    STEP(32, 0x11D3A /* load_sprite_file */, 0x80963, (0x28A1C8 + (uint32_t)(I32(0x29F148)) * 0x58), 0x15DBE8, 0x3DF00, 0x245260);
    U32(0x29EFF0) = RESULT;
    STEP(33, 0x11D3A /* load_sprite_file */, 0x80D19, (0x28A1C8 + (uint32_t)(I32(0x29F088)) * 0x58), U32(0x29EFF0), ((int32_t)(0x19BAE8 - U32(0x29EFF0))), 0x2451A0);
    U32(0x29EFF0) = RESULT;
    STEP(34, 0x11D3A /* load_sprite_file */, 0x80D25, (0x28A1C8 + (uint32_t)(I32(0x29F074)) * 0x58), U32(0x29EFF0), ((int32_t)(0x19BAE8 - U32(0x29EFF0))), 0x2451A0);
    U32(0x29EFF0) = RESULT;
    STEP(35, 0x11D3A /* load_sprite_file */, 0x80B77, (0x28A1C8 + (uint32_t)(I32(0x29F120)) * 0x58), U32(0x29EFF0), ((int32_t)(0x19BAE8 - U32(0x29EFF0))), 0x2451D0);
    U32(0x29EFF0) = RESULT;
    STEP(36, 0x11D3A /* load_sprite_file */, 0x80B81, (0x28A1C8 + (uint32_t)(I32(0x29F080)) * 0x58), U32(0x29EFF0), ((int32_t)(0x19BAE8 - U32(0x29EFF0))), 0x245200);
    U32(0x29EFF0) = RESULT;
    STEP(37, 0x11D3A /* load_sprite_file */, 0x807CC, (0x28A1C8 + (uint32_t)(I32(0x29F140)) * 0x58), U32(0x29EFF0), ((int32_t)(0x19BAE8 - U32(0x29EFF0))), 0x245230);
    U32(0x29EFF0) = RESULT;
    STEP(38, 0x11D3A /* load_sprite_file */, 0x8099D, (0x28A1C8 + (uint32_t)(I32(0x29F124)) * 0x58), U32(0x29EFF0), ((int32_t)(0x19BAE8 - U32(0x29EFF0))), 0x245290);
    U32(0x29EFF0) = RESULT;
    STEP(39, 0x11D3A /* load_sprite_file */, 0x807E0, (0x28A1C8 + (uint32_t)(I32(0x29F188)) * 0x58), U32(0x29EFF0), ((int32_t)(0x19BAE8 - U32(0x29EFF0))), 0x2452C0);
    U32(0x29EFF0) = RESULT;
    STEP(40, 0x11D3A /* load_sprite_file */, 0x809B2, (0x28A1C8 + (uint32_t)(I32(0x29F08C)) * 0x58), U32(0x29EFF0), ((int32_t)(0x19BAE8 - U32(0x29EFF0))), 0x2452F0);
    U32(0x29EFF0) = RESULT;
    STEP(41, 0x11D3A /* load_sprite_file */, 0x80C8B, (0x28A1C8 + (uint32_t)(I32(0x29F0BC)) * 0x58), U32(0x29EFF0), ((int32_t)(0x19BAE8 - U32(0x29EFF0))), 0x245320);
    U32(0x29EFF0) = RESULT;
    STEP(42, 0x11D3A /* load_sprite_file */, 0x80AA4, (0x28A1C8 + (uint32_t)(I32(0x29F0E0)) * 0x58), U32(0x29EFF0), ((int32_t)(0x19BAE8 - U32(0x29EFF0))), 0x245350);
    U32(0x29EFF0) = RESULT;
    STEP(43, 0x11D3A /* load_sprite_file */, 0x80AB0, (0x28A1C8 + (uint32_t)(I32(0x29F10C)) * 0x58), U32(0x29EFF0), ((int32_t)(0x19BAE8 - U32(0x29EFF0))), 0x245350);
    U32(0x29EFF0) = RESULT;
    STEP(44, 0x11D3A /* load_sprite_file */, 0x80BAE, (0x28A1C8 + (uint32_t)(I32(0x29F0C4)) * 0x58), U32(0x29EFF0), ((int32_t)(0x19BAE8 - U32(0x29EFF0))), 0x2454A0);
    U32(0x29EFF0) = RESULT;
    STEP(45, 0x11D3A /* load_sprite_file */, 0x80D32, (0x28A1C8 + (uint32_t)(I32(0x29F094)) * 0x58), U32(0x29EFF0), ((int32_t)(0x19BAE8 - U32(0x29EFF0))), 0x245560);
    U32(0x29EFF0) = RESULT;
    STEP(46, 0x11D3A /* load_sprite_file */, 0x80D3F, (0x28A1C8 + (uint32_t)(I32(0x29F060)) * 0x58), U32(0x29EFF0), ((int32_t)(0x19BAE8 - U32(0x29EFF0))), 0x245590);
    U32(0x29EFF0) = RESULT;
    STEP(47, 0x11D3A /* load_sprite_file */, 0x80D4C, (0x28A1C8 + (uint32_t)(I32(0x29F0B4)) * 0x58), U32(0x29EFF0), ((int32_t)(0x19BAE8 - U32(0x29EFF0))), 0x2455C0);
    U32(0x29EFF0) = RESULT;
    STEP(48, 0x11D3A /* load_sprite_file */, 0x808A3, (0x28A1C8 + (uint32_t)(I32(0x29F154)) * 0x58), U32(0x29EFF0), ((int32_t)(0x19BAE8 - U32(0x29EFF0))), 0x2455F0);
    U32(0x29EFF0) = RESULT;
    STEP(49, 0x11D3A /* load_sprite_file */, 0x80D57, (0x28A1C8 + (uint32_t)(I32(0x29F09C)) * 0x58), U32(0x29EFF0), ((int32_t)(0x19BAE8 - U32(0x29EFF0))), 0x245620);
    U32(0x29EFF0) = RESULT;
    STEP(50, 0x11D3A /* load_sprite_file */, 0x80D1A, (0x28A1C8 + (uint32_t)(I32(0x29F078)) * 0x58), U32(0x29EFF0), ((int32_t)(0x19BAE8 - U32(0x29EFF0))), 0x245650);
    U32(0x29EFF0) = RESULT;
    STEP(51, 0x11D3A /* load_sprite_file */, 0x80D6F, (0x28A1C8 + (uint32_t)(I32(0x29F0A0)) * 0x58), U32(0x29EFF0), ((int32_t)(0x19BAE8 - U32(0x29EFF0))), 0x246310);
    U32(0x29EFF0) = RESULT;
    if (((int32_t)(U32(0x29EFF0) - 0x15DBE8)) > I32(0x82A9C)) {
        I32(0x82A9C) = ((int32_t)(U32(0x29EFF0) - 0x15DBE8));
    }
    GIVE((int32_t)(0x19BAE8 - U32(0x29EFF0)));
    GIVE(0);
}

struct stage_eagle_boss {
    uint16_t i;
};
const uint32_t z_stage_eagle_boss = FRAME(stage_eagle_boss, 0x0);
void w_stage_eagle_boss(uint32_t base)
{
    struct stage_eagle_boss *v = (struct stage_eagle_boss *)(M + base);

    switch (PLACE(stage_eagle_boss)) {
    case 1: goto s1;
    case 2: goto s2;
    case 3: goto s3;
    case 4: goto s4;
    case 5: goto s5;
    case 6: goto s6;
    }
    for (v->i = 0x30; v->i < (uint16_t)(0x90); v->i++) {
        U32(0x283EB0 + (uint32_t)(v->i) * 0x8) = 0;
        I32((0x283EB0 + (uint32_t)(v->i) * 0x8) + 0x4) = 0;
    }
    ;
    STEP(1, 0x188BD /* sound_load */, 0x809DD, 0x3E, U32(0x29EFD0), ((int32_t)(0x283EB0 - U32(0x29EFD0))));
    U32(0x29EFF0) = RESULT;
    STEP(2, 0x188BD /* sound_load */, 0x80D79, 0x62, U32(0x29EFF0), ((int32_t)(0x283EB0 - U32(0x29EFF0))));
    U32(0x29EFF0) = RESULT;
    STEP(3, 0x188BD /* sound_load */, 0x80D83, 0x61, U32(0x29EFF0), ((int32_t)(0x283EB0 - U32(0x29EFF0))));
    U32(0x29EFF0) = RESULT;
    STEP(4, 0x188BD /* sound_load */, 0x80D8D, 0x63, U32(0x29EFF0), ((int32_t)(0x283EB0 - U32(0x29EFF0))));
    U32(0x29EFF0) = RESULT;
    if (((int32_t)(U32(0x29EFF0) - 0x2486B0)) > I32(0x82A6C)) {
        I32(0x82A6C) = ((int32_t)(U32(0x29EFF0) - 0x2486B0));
    }
    I32(0x2B218C) = 0;
    STEP(5, 0x2C96C /* slot_alloc */, 33, 0x29F064);
    STEP(6, 0x11D3A /* load_sprite_file */, 0x803FD, (0x28A1C8 + (uint32_t)(I32(0x29F064)) * 0x58), 0x15DBE8, 0x3DF00, 0x2451D0);
    U32(0x29EFF0) = RESULT;
    if (((int32_t)(U32(0x29EFF0) - 0x15DBE8)) > I32(0x82A9C)) {
        I32(0x82A9C) = ((int32_t)(U32(0x29EFF0) - 0x15DBE8));
    }
    GIVE((int32_t)(0x19BAE8 - U32(0x29EFF0)));
    GIVE(0);
}

struct stage_kuwanger_sprites {
    uint16_t i;
};
const uint32_t z_stage_kuwanger_sprites = FRAME(stage_kuwanger_sprites, 0x0);
void w_stage_kuwanger_sprites(uint32_t base)
{
    struct stage_kuwanger_sprites *v = (struct stage_kuwanger_sprites *)(M + base);

    switch (PLACE(stage_kuwanger_sprites)) {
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
    case 12: goto s12;
    case 13: goto s13;
    case 14: goto s14;
    case 15: goto s15;
    case 16: goto s16;
    case 17: goto s17;
    case 18: goto s18;
    case 19: goto s19;
    case 20: goto s20;
    case 21: goto s21;
    case 22: goto s22;
    case 23: goto s23;
    case 24: goto s24;
    case 25: goto s25;
    case 26: goto s26;
    case 27: goto s27;
    case 28: goto s28;
    case 29: goto s29;
    case 30: goto s30;
    case 31: goto s31;
    case 32: goto s32;
    case 33: goto s33;
    case 34: goto s34;
    case 35: goto s35;
    case 36: goto s36;
    case 37: goto s37;
    case 38: goto s38;
    case 39: goto s39;
    case 40: goto s40;
    case 41: goto s41;
    case 42: goto s42;
    }
    STEP0(1, 0x18EAA /* music_stop */);
    STEP(2, 0x18C14 /* music_load */, 0x80DDB, 0, 0x295F18, 0x5400);
    U32(0x29EFF0) = RESULT;
    STEP(3, 0x18C14 /* music_load */, 0x80739, 1, U32(0x29EFF0), ((int32_t)(0x29B318 - U32(0x29EFF0))));
    U32(0x29EFF0) = RESULT;
    STEP(4, 0x18C14 /* music_load */, 0x808FD, 2, U32(0x29EFF0), ((int32_t)(0x29B318 - U32(0x29EFF0))));
    U32(0x29EFF0) = RESULT;
    STEP(5, 0x18C14 /* music_load */, 0x80909, 4, U32(0x29EFF0), ((int32_t)(0x29B318 - U32(0x29EFF0))));
    U32(0x29EFF0) = RESULT;
    for (v->i = 0x30; v->i < (uint16_t)(0x90); v->i++) {
        U32(0x283EB0 + (uint32_t)(v->i) * 0x8) = 0;
        I32((0x283EB0 + (uint32_t)(v->i) * 0x8) + 0x4) = 0;
    }
    ;
    STEP(6, 0x188BD /* sound_load */, 0x80913, 0x3D, U32(0x29EFD0), ((int32_t)(0x283EB0 - U32(0x29EFD0))));
    U32(0x29EFF0) = RESULT;
    STEP(7, 0x188BD /* sound_load */, 0x80C4A, 0x5A, U32(0x29EFF0), ((int32_t)(0x283EB0 - U32(0x29EFF0))));
    U32(0x29EFF0) = RESULT;
    STEP(8, 0x188BD /* sound_load */, 0x80767, 0x41, U32(0x29EFF0), ((int32_t)(0x283EB0 - U32(0x29EFF0))));
    U32(0x29EFF0) = RESULT;
    STEP(9, 0x188BD /* sound_load */, 0x80DE5, 0x64, U32(0x29EFF0), ((int32_t)(0x283EB0 - U32(0x29EFF0))));
    U32(0x29EFF0) = RESULT;
    STEP(10, 0x188BD /* sound_load */, 0x80DEF, 0x65, U32(0x29EFF0), ((int32_t)(0x283EB0 - U32(0x29EFF0))));
    U32(0x29EFF0) = RESULT;
    STEP(11, 0x188BD /* sound_load */, 0x80DF9, 0x66, U32(0x29EFF0), ((int32_t)(0x283EB0 - U32(0x29EFF0))));
    U32(0x29EFF0) = RESULT;
    STEP(12, 0x188BD /* sound_load */, 0x80A47, 0x4C, U32(0x29EFF0), ((int32_t)(0x283EB0 - U32(0x29EFF0))));
    U32(0x29EFF0) = RESULT;
    if (((int32_t)(U32(0x29EFF0) - 0x2486B0)) > I32(0x82A6C)) {
        I32(0x82A6C) = ((int32_t)(U32(0x29EFF0) - 0x2486B0));
    }
    I32(0x2B218C) = 0;
    STEP(13, 0x2C96C /* slot_alloc */, 8, 0x29F148);
    STEP(14, 0x2C96C /* slot_alloc */, 11, 0x29F088);
    STEP(15, 0x2C96C /* slot_alloc */, 4, 0x29F07C);
    STEP(16, 0x2C96C /* slot_alloc */, 8, 0x29F15C);
    STEP(17, 0x2C96C /* slot_alloc */, 15, 0x29F034);
    STEP(18, 0x2C96C /* slot_alloc */, 15, 0x29F06C);
    STEP(19, 0x2C96C /* slot_alloc */, 4, 0x29F124);
    STEP(20, 0x2C96C /* slot_alloc */, 12, 0x29F0AC);
    STEP(21, 0x2C96C /* slot_alloc */, 4, 0x29F0A4);
    STEP(22, 0x2C96C /* slot_alloc */, 4, 0x29F0B0);
    STEP(23, 0x2C96C /* slot_alloc */, 5, 0x29F084);
    STEP(24, 0x2C96C /* slot_alloc */, 9, 0x29F0BC);
    STEP(25, 0x2C96C /* slot_alloc */, 3, 0x29F098);
    STEP(26, 0x2C96C /* slot_alloc */, 1, 0x29F0C0);
    STEP(27, 0x2C96C /* slot_alloc */, 7, 0x29F0A8);
    STEP(28, 0x11D3A /* load_sprite_file */, 0x80963, (0x28A1C8 + (uint32_t)(I32(0x29F148)) * 0x58), 0x15DBE8, 0x3DF00, 0x245260);
    U32(0x29EFF0) = RESULT;
    STEP(29, 0x11D3A /* load_sprite_file */, 0x80D19, (0x28A1C8 + (uint32_t)(I32(0x29F088)) * 0x58), U32(0x29EFF0), ((int32_t)(0x19BAE8 - U32(0x29EFF0))), 0x2451A0);
    U32(0x29EFF0) = RESULT;
    STEP(30, 0x11D3A /* load_sprite_file */, 0x80D26, (0x28A1C8 + (uint32_t)(I32(0x29F07C)) * 0x58), U32(0x29EFF0), ((int32_t)(0x19BAE8 - U32(0x29EFF0))), 0x2451A0);
    U32(0x29EFF0) = RESULT;
    STEP(31, 0x11D3A /* load_sprite_file */, 0x807B9, (0x28A1C8 + (uint32_t)(I32(0x29F15C)) * 0x58), U32(0x29EFF0), ((int32_t)(0x19BAE8 - U32(0x29EFF0))), 0x2451D0);
    U32(0x29EFF0) = RESULT;
    STEP(32, 0x11D3A /* load_sprite_file */, 0x80988, (0x28A1C8 + (uint32_t)(I32(0x29F034)) * 0x58), U32(0x29EFF0), ((int32_t)(0x19BAE8 - U32(0x29EFF0))), 0x245200);
    U32(0x29EFF0) = RESULT;
    STEP(33, 0x11D3A /* load_sprite_file */, 0x80E0F, (0x28A1C8 + (uint32_t)(I32(0x29F06C)) * 0x58), U32(0x29EFF0), ((int32_t)(0x19BAE8 - U32(0x29EFF0))), 0x245230);
    U32(0x29EFF0) = RESULT;
    STEP(34, 0x11D3A /* load_sprite_file */, 0x8099D, (0x28A1C8 + (uint32_t)(I32(0x29F124)) * 0x58), U32(0x29EFF0), ((int32_t)(0x19BAE8 - U32(0x29EFF0))), 0x245290);
    U32(0x29EFF0) = RESULT;
    STEP(35, 0x11D3A /* load_sprite_file */, 0x80E1C, (0x28A1C8 + (uint32_t)(I32(0x29F0AC)) * 0x58), U32(0x29EFF0), ((int32_t)(0x19BAE8 - U32(0x29EFF0))), 0x2452C0);
    U32(0x29EFF0) = RESULT;
    STEP(36, 0x11D3A /* load_sprite_file */, 0x80E28, (0x28A1C8 + (uint32_t)(I32(0x29F0A4)) * 0x58), U32(0x29EFF0), ((int32_t)(0x19BAE8 - U32(0x29EFF0))), 0x2452C0);
    U32(0x29EFF0) = RESULT;
    STEP(37, 0x11D3A /* load_sprite_file */, 0x80E33, (0x28A1C8 + (uint32_t)(I32(0x29F0B0)) * 0x58), U32(0x29EFF0), ((int32_t)(0x19BAE8 - U32(0x29EFF0))), 0x2452C0);
    U32(0x29EFF0) = RESULT;
    STEP(38, 0x11D3A /* load_sprite_file */, 0x80E3E, (0x28A1C8 + (uint32_t)(I32(0x29F084)) * 0x58), U32(0x29EFF0), ((int32_t)(0x19BAE8 - U32(0x29EFF0))), 0x2452F0);
    U32(0x29EFF0) = RESULT;
    STEP(39, 0x11D3A /* load_sprite_file */, 0x80C8B, (0x28A1C8 + (uint32_t)(I32(0x29F0BC)) * 0x58), U32(0x29EFF0), ((int32_t)(0x19BAE8 - U32(0x29EFF0))), 0x245320);
    U32(0x29EFF0) = RESULT;
    STEP(40, 0x11D3A /* load_sprite_file */, 0x80E49, (0x28A1C8 + (uint32_t)(I32(0x29F098)) * 0x58), U32(0x29EFF0), ((int32_t)(0x19BAE8 - U32(0x29EFF0))), 0x245350);
    U32(0x29EFF0) = RESULT;
    STEP(41, 0x11D3A /* load_sprite_file */, 0x80E54, (0x28A1C8 + (uint32_t)(I32(0x29F0C0)) * 0x58), U32(0x29EFF0), ((int32_t)(0x19BAE8 - U32(0x29EFF0))), 0x245380);
    U32(0x29EFF0) = RESULT;
    STEP(42, 0x11D3A /* load_sprite_file */, 0x80E61, (0x28A1C8 + (uint32_t)(I32(0x29F0A8)) * 0x58), U32(0x29EFF0), ((int32_t)(0x19BAE8 - U32(0x29EFF0))), 0x2453B0);
    U32(0x29EFF0) = RESULT;
    if (((int32_t)(U32(0x29EFF0) - 0x15DBE8)) > I32(0x82A9C)) {
        I32(0x82A9C) = ((int32_t)(U32(0x29EFF0) - 0x15DBE8));
    }
    GIVE((int32_t)(0x19BAE8 - U32(0x29EFF0)));
    GIVE(0);
}

struct stage_kuwanger_boss {
    uint16_t i;
};
const uint32_t z_stage_kuwanger_boss = FRAME(stage_kuwanger_boss, 0x0);
void w_stage_kuwanger_boss(uint32_t base)
{
    struct stage_kuwanger_boss *v = (struct stage_kuwanger_boss *)(M + base);

    switch (PLACE(stage_kuwanger_boss)) {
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
    for (v->i = 0x30; v->i < (uint16_t)(0x90); v->i++) {
        U32(0x283EB0 + (uint32_t)(v->i) * 0x8) = 0;
        I32((0x283EB0 + (uint32_t)(v->i) * 0x8) + 0x4) = 0;
    }
    ;
    STEP(1, 0x188BD /* sound_load */, 0x809DD, 0x3E, U32(0x29EFD0), ((int32_t)(0x283EB0 - U32(0x29EFD0))));
    U32(0x29EFF0) = RESULT;
    STEP(2, 0x188BD /* sound_load */, 0x80E6E, 0x67, U32(0x29EFF0), ((int32_t)(0x283EB0 - U32(0x29EFF0))));
    U32(0x29EFF0) = RESULT;
    STEP(3, 0x188BD /* sound_load */, 0x80E78, 0x68, U32(0x29EFF0), ((int32_t)(0x283EB0 - U32(0x29EFF0))));
    U32(0x29EFF0) = RESULT;
    STEP(4, 0x188BD /* sound_load */, 0x80E82, 0x69, U32(0x29EFF0), ((int32_t)(0x283EB0 - U32(0x29EFF0))));
    U32(0x29EFF0) = RESULT;
    STEP(5, 0x188BD /* sound_load */, 0x80E8C, 0x6A, U32(0x29EFF0), ((int32_t)(0x283EB0 - U32(0x29EFF0))));
    U32(0x29EFF0) = RESULT;
    if (((int32_t)(U32(0x29EFF0) - 0x2486B0)) > I32(0x82A6C)) {
        I32(0x82A6C) = ((int32_t)(U32(0x29EFF0) - 0x2486B0));
    }
    I32(0x2B218C) = 0;
    STEP(6, 0x2C96C /* slot_alloc */, 8, 0x29F148);
    STEP(7, 0x2C96C /* slot_alloc */, 41, 0x29F070);
    STEP(8, 0x11D3A /* load_sprite_file */, 0x80963, (0x28A1C8 + (uint32_t)(I32(0x29F148)) * 0x58), 0x15DBE8, 0x3DF00, 0x245260);
    U32(0x29EFF0) = RESULT;
    STEP(9, 0x11D3A /* load_sprite_file */, 0x8040A, (0x28A1C8 + (uint32_t)(I32(0x29F070)) * 0x58), U32(0x29EFF0), ((int32_t)(0x19BAE8 - U32(0x29EFF0))), 0x2451A0);
    U32(0x29EFF0) = RESULT;
    if (((int32_t)(U32(0x29EFF0) - 0x15DBE8)) > I32(0x82A9C)) {
        I32(0x82A9C) = ((int32_t)(U32(0x29EFF0) - 0x15DBE8));
    }
    GIVE((int32_t)(0x19BAE8 - U32(0x29EFF0)));
    GIVE(0);
}

struct stage_mandrill_sprites {
    uint16_t i;
};
const uint32_t z_stage_mandrill_sprites = FRAME(stage_mandrill_sprites, 0x0);
void w_stage_mandrill_sprites(uint32_t base)
{
    struct stage_mandrill_sprites *v = (struct stage_mandrill_sprites *)(M + base);

    switch (PLACE(stage_mandrill_sprites)) {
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
    case 12: goto s12;
    case 13: goto s13;
    case 14: goto s14;
    case 15: goto s15;
    case 16: goto s16;
    case 17: goto s17;
    case 18: goto s18;
    case 19: goto s19;
    case 20: goto s20;
    case 21: goto s21;
    case 22: goto s22;
    case 23: goto s23;
    case 24: goto s24;
    case 25: goto s25;
    case 26: goto s26;
    case 27: goto s27;
    case 28: goto s28;
    case 29: goto s29;
    case 30: goto s30;
    case 31: goto s31;
    case 32: goto s32;
    case 33: goto s33;
    case 34: goto s34;
    case 35: goto s35;
    case 36: goto s36;
    case 37: goto s37;
    }
    STEP0(1, 0x18EAA /* music_stop */);
    STEP(2, 0x18C14 /* music_load */, 0x80ED8, 0, 0x295F18, 0x5400);
    U32(0x29EFF0) = RESULT;
    STEP(3, 0x18C14 /* music_load */, 0x80739, 1, U32(0x29EFF0), ((int32_t)(0x29B318 - U32(0x29EFF0))));
    U32(0x29EFF0) = RESULT;
    STEP(4, 0x18C14 /* music_load */, 0x808FD, 2, U32(0x29EFF0), ((int32_t)(0x29B318 - U32(0x29EFF0))));
    U32(0x29EFF0) = RESULT;
    STEP(5, 0x18C14 /* music_load */, 0x80909, 4, U32(0x29EFF0), ((int32_t)(0x29B318 - U32(0x29EFF0))));
    U32(0x29EFF0) = RESULT;
    for (v->i = 0x30; v->i < (uint16_t)(0x90); v->i++) {
        U32(0x283EB0 + (uint32_t)(v->i) * 0x8) = 0;
        I32((0x283EB0 + (uint32_t)(v->i) * 0x8) + 0x4) = 0;
    }
    ;
    STEP(6, 0x188BD /* sound_load */, 0x80913, 0x3D, U32(0x29EFD0), ((int32_t)(0x283EB0 - U32(0x29EFD0))));
    U32(0x29EFF0) = RESULT;
    STEP(7, 0x188BD /* sound_load */, 0x80767, 0x30, U32(0x29EFF0), ((int32_t)(0x283EB0 - U32(0x29EFF0))));
    U32(0x29EFF0) = RESULT;
    STEP(8, 0x188BD /* sound_load */, 0x80771, 0x31, U32(0x29EFF0), ((int32_t)(0x283EB0 - U32(0x29EFF0))));
    U32(0x29EFF0) = RESULT;
    STEP(9, 0x188BD /* sound_load */, 0x80A47, 0x4C, U32(0x29EFF0), ((int32_t)(0x283EB0 - U32(0x29EFF0))));
    U32(0x29EFF0) = RESULT;
    STEP(10, 0x188BD /* sound_load */, 0x80EE2, 0x6B, U32(0x29EFF0), ((int32_t)(0x283EB0 - U32(0x29EFF0))));
    U32(0x29EFF0) = RESULT;
    STEP(11, 0x188BD /* sound_load */, 0x80EEC, 0x6C, U32(0x29EFF0), ((int32_t)(0x283EB0 - U32(0x29EFF0))));
    U32(0x29EFF0) = RESULT;
    STEP(12, 0x188BD /* sound_load */, 0x805F7, 0x6D, U32(0x29EFF0), ((int32_t)(0x283EB0 - U32(0x29EFF0))));
    U32(0x29EFF0) = RESULT;
    STEP(13, 0x188BD /* sound_load */, 0x80767, 0x41, U32(0x29EFF0), ((int32_t)(0x283EB0 - U32(0x29EFF0))));
    U32(0x29EFF0) = RESULT;
    if (((int32_t)(U32(0x29EFF0) - 0x2486B0)) > I32(0x82A6C)) {
        I32(0x82A6C) = ((int32_t)(U32(0x29EFF0) - 0x2486B0));
    }
    I32(0x2B218C) = 0;
    STEP(14, 0x2C96C /* slot_alloc */, 8, 0x29F148);
    STEP(15, 0x2C96C /* slot_alloc */, 11, 0x29F088);
    STEP(16, 0x2C96C /* slot_alloc */, 2, 0x29F120);
    STEP(17, 0x2C96C /* slot_alloc */, 15, 0x29F034);
    STEP(18, 0x2C96C /* slot_alloc */, 32, 0x29F140);
    STEP(19, 0x2C96C /* slot_alloc */, 4, 0x29F124);
    STEP(20, 0x2C96C /* slot_alloc */, 25, 0x29F188);
    STEP(21, 0x2C96C /* slot_alloc */, 21, 0x29F068);
    STEP(22, 0x2C96C /* slot_alloc */, 7, 0x29F0B8);
    STEP(23, 0x2C96C /* slot_alloc */, 3, 0x29F090);
    STEP(24, 0x2C96C /* slot_alloc */, 5, 0x29F01C);
    STEP(25, 0x2C96C /* slot_alloc */, 39, 0x29F044);
    STEP(26, 0x11D3A /* load_sprite_file */, 0x80963, (0x28A1C8 + (uint32_t)(I32(0x29F148)) * 0x58), 0x15DBE8, 0x3DF00, 0x245260);
    U32(0x29EFF0) = RESULT;
    STEP(27, 0x11D3A /* load_sprite_file */, 0x80D19, (0x28A1C8 + (uint32_t)(I32(0x29F088)) * 0x58), U32(0x29EFF0), ((int32_t)(0x19BAE8 - U32(0x29EFF0))), 0x2451A0);
    U32(0x29EFF0) = RESULT;
    STEP(28, 0x11D3A /* load_sprite_file */, 0x80B77, (0x28A1C8 + (uint32_t)(I32(0x29F120)) * 0x58), U32(0x29EFF0), ((int32_t)(0x19BAE8 - U32(0x29EFF0))), 0x2451D0);
    U32(0x29EFF0) = RESULT;
    STEP(29, 0x11D3A /* load_sprite_file */, 0x80988, (0x28A1C8 + (uint32_t)(I32(0x29F034)) * 0x58), U32(0x29EFF0), ((int32_t)(0x19BAE8 - U32(0x29EFF0))), 0x245200);
    U32(0x29EFF0) = RESULT;
    STEP(30, 0x11D3A /* load_sprite_file */, 0x807CC, (0x28A1C8 + (uint32_t)(I32(0x29F140)) * 0x58), U32(0x29EFF0), ((int32_t)(0x19BAE8 - U32(0x29EFF0))), 0x245230);
    U32(0x29EFF0) = RESULT;
    STEP(31, 0x11D3A /* load_sprite_file */, 0x8099D, (0x28A1C8 + (uint32_t)(I32(0x29F124)) * 0x58), U32(0x29EFF0), ((int32_t)(0x19BAE8 - U32(0x29EFF0))), 0x245290);
    U32(0x29EFF0) = RESULT;
    STEP(32, 0x11D3A /* load_sprite_file */, 0x807E0, (0x28A1C8 + (uint32_t)(I32(0x29F188)) * 0x58), U32(0x29EFF0), ((int32_t)(0x19BAE8 - U32(0x29EFF0))), 0x2452C0);
    U32(0x29EFF0) = RESULT;
    STEP(33, 0x11D3A /* load_sprite_file */, 0x80A90, (0x28A1C8 + (uint32_t)(I32(0x29F068)) * 0x58), U32(0x29EFF0), ((int32_t)(0x19BAE8 - U32(0x29EFF0))), 0x2452F0);
    U32(0x29EFF0) = RESULT;
    STEP(34, 0x11D3A /* load_sprite_file */, 0x80EF6, (0x28A1C8 + (uint32_t)(I32(0x29F0B8)) * 0x58), U32(0x29EFF0), ((int32_t)(0x19BAE8 - U32(0x29EFF0))), 0x245320);
    U32(0x29EFF0) = RESULT;
    STEP(35, 0x11D3A /* load_sprite_file */, 0x80F03, (0x28A1C8 + (uint32_t)(I32(0x29F090)) * 0x58), U32(0x29EFF0), ((int32_t)(0x19BAE8 - U32(0x29EFF0))), 0x245350);
    U32(0x29EFF0) = RESULT;
    STEP(36, 0x11D3A /* load_sprite_file */, 0x80F0D, (0x28A1C8 + (uint32_t)(I32(0x29F01C)) * 0x58), U32(0x29EFF0), ((int32_t)(0x19BAE8 - U32(0x29EFF0))), 0x245380);
    U32(0x29EFF0) = RESULT;
    STEP(37, 0x11D3A /* load_sprite_file */, 0x80F1A, (0x28A1C8 + (uint32_t)(I32(0x29F044)) * 0x58), U32(0x29EFF0), ((int32_t)(0x19BAE8 - U32(0x29EFF0))), 0x2453B0);
    U32(0x29EFF0) = RESULT;
    if (((int32_t)(U32(0x29EFF0) - 0x15DBE8)) > I32(0x82A9C)) {
        I32(0x82A9C) = ((int32_t)(U32(0x29EFF0) - 0x15DBE8));
    }
    GIVE((int32_t)(0x19BAE8 - U32(0x29EFF0)));
    GIVE(0);
}

struct stage_mandrill_boss {
    uint16_t i;
};
const uint32_t z_stage_mandrill_boss = FRAME(stage_mandrill_boss, 0x0);
void w_stage_mandrill_boss(uint32_t base)
{
    struct stage_mandrill_boss *v = (struct stage_mandrill_boss *)(M + base);

    switch (PLACE(stage_mandrill_boss)) {
    case 1: goto s1;
    case 2: goto s2;
    case 3: goto s3;
    case 4: goto s4;
    case 5: goto s5;
    case 6: goto s6;
    case 7: goto s7;
    case 8: goto s8;
    }
    for (v->i = 0x30; v->i < (uint16_t)(0x90); v->i++) {
        U32(0x283EB0 + (uint32_t)(v->i) * 0x8) = 0;
        I32((0x283EB0 + (uint32_t)(v->i) * 0x8) + 0x4) = 0;
    }
    ;
    STEP(1, 0x188BD /* sound_load */, 0x809DD, 0x3E, U32(0x29EFD0), ((int32_t)(0x283EB0 - U32(0x29EFD0))));
    U32(0x29EFF0) = RESULT;
    STEP(2, 0x188BD /* sound_load */, 0x80CB9, 0x5F, U32(0x29EFF0), ((int32_t)(0x283EB0 - U32(0x29EFF0))));
    U32(0x29EFF0) = RESULT;
    STEP(3, 0x188BD /* sound_load */, 0x80F25, 0x6F, U32(0x29EFF0), ((int32_t)(0x283EB0 - U32(0x29EFF0))));
    U32(0x29EFF0) = RESULT;
    STEP(4, 0x188BD /* sound_load */, 0x80F2F, 0x70, U32(0x29EFF0), ((int32_t)(0x283EB0 - U32(0x29EFF0))));
    U32(0x29EFF0) = RESULT;
    if (((int32_t)(U32(0x29EFF0) - 0x2486B0)) > I32(0x82A6C)) {
        I32(0x82A6C) = ((int32_t)(U32(0x29EFF0) - 0x2486B0));
    }
    I32(0x2B218C) = 0;
    STEP(5, 0x2C96C /* slot_alloc */, 8, 0x29F148);
    STEP(6, 0x2C96C /* slot_alloc */, 22, 0x29F028);
    STEP(7, 0x11D3A /* load_sprite_file */, 0x80963, (0x28A1C8 + (uint32_t)(I32(0x29F148)) * 0x58), 0x15DBE8, 0x3DF00, 0x245260);
    U32(0x29EFF0) = RESULT;
    STEP(8, 0x11D3A /* load_sprite_file */, 0x80415, (0x28A1C8 + (uint32_t)(I32(0x29F028)) * 0x58), U32(0x29EFF0), ((int32_t)(0x19BAE8 - U32(0x29EFF0))), 0x2451A0);
    U32(0x29EFF0) = RESULT;
    if (((int32_t)(U32(0x29EFF0) - 0x15DBE8)) > I32(0x82A9C)) {
        I32(0x82A9C) = ((int32_t)(U32(0x29EFF0) - 0x15DBE8));
    }
    GIVE((int32_t)(0x19BAE8 - U32(0x29EFF0)));
    GIVE(0);
}

struct stage_chameleon_sprites {
    uint16_t i;
};
const uint32_t z_stage_chameleon_sprites = FRAME(stage_chameleon_sprites, 0x0);
void w_stage_chameleon_sprites(uint32_t base)
{
    struct stage_chameleon_sprites *v = (struct stage_chameleon_sprites *)(M + base);

    switch (PLACE(stage_chameleon_sprites)) {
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
    case 12: goto s12;
    case 13: goto s13;
    case 14: goto s14;
    case 15: goto s15;
    case 16: goto s16;
    case 17: goto s17;
    case 18: goto s18;
    case 19: goto s19;
    case 20: goto s20;
    case 21: goto s21;
    case 22: goto s22;
    case 23: goto s23;
    case 24: goto s24;
    case 25: goto s25;
    case 26: goto s26;
    case 27: goto s27;
    case 28: goto s28;
    case 29: goto s29;
    case 30: goto s30;
    case 31: goto s31;
    case 32: goto s32;
    case 33: goto s33;
    case 34: goto s34;
    case 35: goto s35;
    case 36: goto s36;
    case 37: goto s37;
    case 38: goto s38;
    case 39: goto s39;
    case 40: goto s40;
    case 41: goto s41;
    case 42: goto s42;
    case 43: goto s43;
    }
    STEP0(1, 0x18EAA /* music_stop */);
    STEP(2, 0x18C14 /* music_load */, 0x80F7D, 0, 0x295F18, 0x5400);
    U32(0x29EFF0) = RESULT;
    STEP(3, 0x18C14 /* music_load */, 0x80739, 1, U32(0x29EFF0), ((int32_t)(0x29B318 - U32(0x29EFF0))));
    U32(0x29EFF0) = RESULT;
    STEP(4, 0x18C14 /* music_load */, 0x808FD, 2, U32(0x29EFF0), ((int32_t)(0x29B318 - U32(0x29EFF0))));
    U32(0x29EFF0) = RESULT;
    STEP(5, 0x18C14 /* music_load */, 0x80A3E, 3, U32(0x29EFF0), ((int32_t)(0x29B318 - U32(0x29EFF0))));
    U32(0x29EFF0) = RESULT;
    STEP(6, 0x18C14 /* music_load */, 0x80909, 4, U32(0x29EFF0), ((int32_t)(0x29B318 - U32(0x29EFF0))));
    U32(0x29EFF0) = RESULT;
    for (v->i = 0x30; v->i < (uint16_t)(0x90); v->i++) {
        U32(0x283EB0 + (uint32_t)(v->i) * 0x8) = 0;
        I32((0x283EB0 + (uint32_t)(v->i) * 0x8) + 0x4) = 0;
    }
    ;
    STEP(7, 0x188BD /* sound_load */, 0x80913, 0x3D, U32(0x29EFD0), ((int32_t)(0x283EB0 - U32(0x29EFD0))));
    U32(0x29EFF0) = RESULT;
    STEP(8, 0x188BD /* sound_load */, 0x80A51, 0x4D, U32(0x29EFF0), ((int32_t)(0x283EB0 - U32(0x29EFF0))));
    U32(0x29EFF0) = RESULT;
    STEP(9, 0x188BD /* sound_load */, 0x80D79, 0x62, U32(0x29EFF0), ((int32_t)(0x283EB0 - U32(0x29EFF0))));
    U32(0x29EFF0) = RESULT;
    STEP(10, 0x188BD /* sound_load */, 0x80F88, 0x71, U32(0x29EFF0), ((int32_t)(0x283EB0 - U32(0x29EFF0))));
    U32(0x29EFF0) = RESULT;
    STEP(11, 0x188BD /* sound_load */, 0x80945, 0x72, U32(0x29EFF0), ((int32_t)(0x283EB0 - U32(0x29EFF0))));
    U32(0x29EFF0) = RESULT;
    STEP(12, 0x188BD /* sound_load */, 0x80A65, 0x3F, U32(0x29EFF0), ((int32_t)(0x283EB0 - U32(0x29EFF0))));
    U32(0x29EFF0) = RESULT;
    STEP(13, 0x188BD /* sound_load */, 0x80385, 0x40, U32(0x29EFF0), ((int32_t)(0x283EB0 - U32(0x29EFF0))));
    U32(0x29EFF0) = RESULT;
    if (((int32_t)(U32(0x29EFF0) - 0x2486B0)) > I32(0x82A6C)) {
        I32(0x82A6C) = ((int32_t)(U32(0x29EFF0) - 0x2486B0));
    }
    I32(0x2B218C) = 0;
    STEP(14, 0x2C96C /* slot_alloc */, 8, 0x29F148);
    STEP(15, 0x2C96C /* slot_alloc */, 12, 0x29F050);
    STEP(16, 0x2C96C /* slot_alloc */, 8, 0x29F15C);
    STEP(17, 0x2C96C /* slot_alloc */, 22, 0x29F014);
    STEP(18, 0x2C96C /* slot_alloc */, 14, 0x29F118);
    STEP(19, 0x2C96C /* slot_alloc */, 4, 0x29F124);
    STEP(20, 0x2C96C /* slot_alloc */, 13, 0x29F054);
    STEP(21, 0x2C96C /* slot_alloc */, 14, 0x29F02C);
    STEP(22, 0x2C96C /* slot_alloc */, 9, 0x29F0BC);
    STEP(23, 0x2C96C /* slot_alloc */, 36, 0x29F0E0);
    STEP(24, 0x2C96C /* slot_alloc */, 33, 0x29F10C);
    STEP(25, 0x2C96C /* slot_alloc */, 3, 0x29F0C8);
    STEP(26, 0x2C96C /* slot_alloc */, 10, 0x29F0C4);
    STEP(27, 0x2C96C /* slot_alloc */, 20, 0x29F030);
    STEP(28, 0x2C96C /* slot_alloc */, 5, 0x29F038);
    STEP(29, 0x11D3A /* load_sprite_file */, 0x80963, (0x28A1C8 + (uint32_t)(I32(0x29F148)) * 0x58), 0x15DBE8, 0x3DF00, 0x245260);
    U32(0x29EFF0) = RESULT;
    STEP(30, 0x11D3A /* load_sprite_file */, 0x80F92, (0x28A1C8 + (uint32_t)(I32(0x29F050)) * 0x58), U32(0x29EFF0), ((int32_t)(0x19BAE8 - U32(0x29EFF0))), 0x2451A0);
    U32(0x29EFF0) = RESULT;
    STEP(31, 0x11D3A /* load_sprite_file */, 0x807B9, (0x28A1C8 + (uint32_t)(I32(0x29F15C)) * 0x58), U32(0x29EFF0), ((int32_t)(0x19BAE8 - U32(0x29EFF0))), 0x2451D0);
    U32(0x29EFF0) = RESULT;
    STEP(32, 0x11D3A /* load_sprite_file */, 0x80F9D, (0x28A1C8 + (uint32_t)(I32(0x29F014)) * 0x58), U32(0x29EFF0), ((int32_t)(0x19BAE8 - U32(0x29EFF0))), 0x245200);
    U32(0x29EFF0) = RESULT;
    STEP(33, 0x11D3A /* load_sprite_file */, 0x80A79, (0x28A1C8 + (uint32_t)(I32(0x29F118)) * 0x58), U32(0x29EFF0), ((int32_t)(0x19BAE8 - U32(0x29EFF0))), 0x245230);
    U32(0x29EFF0) = RESULT;
    STEP(34, 0x11D3A /* load_sprite_file */, 0x8099D, (0x28A1C8 + (uint32_t)(I32(0x29F124)) * 0x58), U32(0x29EFF0), ((int32_t)(0x19BAE8 - U32(0x29EFF0))), 0x245290);
    U32(0x29EFF0) = RESULT;
    STEP(35, 0x11D3A /* load_sprite_file */, 0x809A7, (0x28A1C8 + (uint32_t)(I32(0x29F054)) * 0x58), U32(0x29EFF0), ((int32_t)(0x19BAE8 - U32(0x29EFF0))), 0x2452C0);
    U32(0x29EFF0) = RESULT;
    STEP(36, 0x11D3A /* load_sprite_file */, 0x80FA9, (0x28A1C8 + (uint32_t)(I32(0x29F02C)) * 0x58), U32(0x29EFF0), ((int32_t)(0x19BAE8 - U32(0x29EFF0))), 0x2452F0);
    U32(0x29EFF0) = RESULT;
    STEP(37, 0x11D3A /* load_sprite_file */, 0x80C8B, (0x28A1C8 + (uint32_t)(I32(0x29F0BC)) * 0x58), U32(0x29EFF0), ((int32_t)(0x19BAE8 - U32(0x29EFF0))), 0x245320);
    U32(0x29EFF0) = RESULT;
    STEP(38, 0x11D3A /* load_sprite_file */, 0x80AA4, (0x28A1C8 + (uint32_t)(I32(0x29F0E0)) * 0x58), U32(0x29EFF0), ((int32_t)(0x19BAE8 - U32(0x29EFF0))), 0x245350);
    U32(0x29EFF0) = RESULT;
    STEP(39, 0x11D3A /* load_sprite_file */, 0x80AB0, (0x28A1C8 + (uint32_t)(I32(0x29F10C)) * 0x58), U32(0x29EFF0), ((int32_t)(0x19BAE8 - U32(0x29EFF0))), 0x245350);
    U32(0x29EFF0) = RESULT;
    STEP(40, 0x11D3A /* load_sprite_file */, 0x80FB4, (0x28A1C8 + (uint32_t)(I32(0x29F0C8)) * 0x58), U32(0x29EFF0), ((int32_t)(0x19BAE8 - U32(0x29EFF0))), 0x245470);
    U32(0x29EFF0) = RESULT;
    STEP(41, 0x11D3A /* load_sprite_file */, 0x80BAE, (0x28A1C8 + (uint32_t)(I32(0x29F0C4)) * 0x58), U32(0x29EFF0), ((int32_t)(0x19BAE8 - U32(0x29EFF0))), 0x2454A0);
    U32(0x29EFF0) = RESULT;
    STEP(42, 0x11D3A /* load_sprite_file */, 0x80FBF, (0x28A1C8 + (uint32_t)(I32(0x29F030)) * 0x58), U32(0x29EFF0), ((int32_t)(0x19BAE8 - U32(0x29EFF0))), 0x245560);
    U32(0x29EFF0) = RESULT;
    STEP(43, 0x11D3A /* load_sprite_file */, 0x80FCA, (0x28A1C8 + (uint32_t)(I32(0x29F038)) * 0x58), U32(0x29EFF0), ((int32_t)(0x19BAE8 - U32(0x29EFF0))), 0x245590);
    U32(0x29EFF0) = RESULT;
    if (((int32_t)(U32(0x29EFF0) - 0x15DBE8)) > I32(0x82A9C)) {
        I32(0x82A9C) = ((int32_t)(U32(0x29EFF0) - 0x15DBE8));
    }
    GIVE((int32_t)(0x19BAE8 - U32(0x29EFF0)));
    GIVE(0);
}

struct stage_chameleon_boss {
    uint16_t i;
};
const uint32_t z_stage_chameleon_boss = FRAME(stage_chameleon_boss, 0x0);
void w_stage_chameleon_boss(uint32_t base)
{
    struct stage_chameleon_boss *v = (struct stage_chameleon_boss *)(M + base);

    switch (PLACE(stage_chameleon_boss)) {
    case 1: goto s1;
    case 2: goto s2;
    case 3: goto s3;
    case 4: goto s4;
    case 5: goto s5;
    case 6: goto s6;
    }
    for (v->i = 0x30; v->i < (uint16_t)(0x90); v->i++) {
        U32(0x283EB0 + (uint32_t)(v->i) * 0x8) = 0;
        I32((0x283EB0 + (uint32_t)(v->i) * 0x8) + 0x4) = 0;
    }
    ;
    STEP(1, 0x188BD /* sound_load */, 0x809DD, 0x3E, U32(0x29EFD0), ((int32_t)(0x283EB0 - U32(0x29EFD0))));
    U32(0x29EFF0) = RESULT;
    STEP(2, 0x188BD /* sound_load */, 0x80D8D, 0x63, U32(0x29EFF0), ((int32_t)(0x283EB0 - U32(0x29EFF0))));
    U32(0x29EFF0) = RESULT;
    if (((int32_t)(U32(0x29EFF0) - 0x2486B0)) > I32(0x82A6C)) {
        I32(0x82A6C) = ((int32_t)(U32(0x29EFF0) - 0x2486B0));
    }
    I32(0x2B218C) = 0;
    STEP(3, 0x2C96C /* slot_alloc */, 8, 0x29F148);
    STEP(4, 0x2C96C /* slot_alloc */, 46, 0x29F020);
    STEP(5, 0x11D3A /* load_sprite_file */, 0x80963, (0x28A1C8 + (uint32_t)(I32(0x29F148)) * 0x58), 0x15DBE8, 0x3DF00, 0x245260);
    U32(0x29EFF0) = RESULT;
    STEP(6, 0x11D3A /* load_sprite_file */, 0x80422, (0x28A1C8 + (uint32_t)(I32(0x29F020)) * 0x58), U32(0x29EFF0), ((int32_t)(0x19BAE8 - U32(0x29EFF0))), 0x2451A0);
    U32(0x29EFF0) = RESULT;
    if (((int32_t)(U32(0x29EFF0) - 0x15DBE8)) > I32(0x82A9C)) {
        I32(0x82A9C) = ((int32_t)(U32(0x29EFF0) - 0x15DBE8));
    }
    GIVE((int32_t)(0x19BAE8 - U32(0x29EFF0)));
    GIVE(0);
}

struct stage_sigma1_sprites {
    int32_t none;
};
const uint32_t z_stage_sigma1_sprites = FRAME(stage_sigma1_sprites, 0x0);
void w_stage_sigma1_sprites(uint32_t base)
{
    struct stage_sigma1_sprites *v = (struct stage_sigma1_sprites *)(M + base);

    switch (PLACE(stage_sigma1_sprites)) {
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
    STEP0(1, 0x18EAA /* music_stop */);
    STEP(2, 0x18C14 /* music_load */, 0x8101B, 0, 0x295F18, 0x5400);
    U32(0x29EFF0) = RESULT;
    STEP(3, 0x18C14 /* music_load */, 0x80739, 1, U32(0x29EFF0), ((int32_t)(0x29B318 - U32(0x29EFF0))));
    U32(0x29EFF0) = RESULT;
    STEP(4, 0x18C14 /* music_load */, 0x808FD, 2, U32(0x29EFF0), ((int32_t)(0x29B318 - U32(0x29EFF0))));
    U32(0x29EFF0) = RESULT;
    STEP(5, 0x18C14 /* music_load */, 0x80752, 5, U32(0x29EFF0), ((int32_t)(0x29B318 - U32(0x29EFF0))));
    U32(0x29EFF0) = RESULT;
    STEP(6, 0x18C14 /* music_load */, 0x8075B, 6, U32(0x29EFF0), ((int32_t)(0x29B318 - U32(0x29EFF0))));
    U32(0x29EFF0) = RESULT;
    STEP(7, 0x18C14 /* music_load */, 0x80746, 7, U32(0x29EFF0), ((int32_t)(0x29B318 - U32(0x29EFF0))));
    U32(0x29EFF0) = RESULT;
    STEP(8, 0x18C14 /* music_load */, 0x80909, 4, U32(0x29EFF0), ((int32_t)(0x29B318 - U32(0x29EFF0))));
    U32(0x29EFF0) = RESULT;
    if (!(I32(0x29F1B8) & 6)) {
        I32(0x29EFE8) = 0;
    } else {
        if ((!(I32(0x29F1B8) & 4)) && (!(I32(0x29F1C8) & 0x8000))) {
            I32(0x29EFE8) = 0;
        } else {
            if (!(I32(0x29F1B8) & 4)) {
                I32(0x29EFE8) = 1;
            } else {
                I32(0x29EFE8) = 2;
            }
        }
    }
    STEP0(9, 0x30E4A /* stage_sigma1_part */);
    GIVE((int32_t)RESULT);
    GIVE(0);
}

struct stage_sigma1_part {
    uint16_t i;
};
const uint32_t z_stage_sigma1_part = FRAME(stage_sigma1_part, 0x0);
void w_stage_sigma1_part(uint32_t base)
{
    struct stage_sigma1_part *v = (struct stage_sigma1_part *)(M + base);

    switch (PLACE(stage_sigma1_part)) {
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
    case 12: goto s12;
    case 13: goto s13;
    case 14: goto s14;
    case 15: goto s15;
    case 16: goto s16;
    case 17: goto s17;
    case 18: goto s18;
    case 19: goto s19;
    case 20: goto s20;
    case 21: goto s21;
    case 22: goto s22;
    case 23: goto s23;
    case 24: goto s24;
    case 25: goto s25;
    case 26: goto s26;
    case 27: goto s27;
    case 28: goto s28;
    case 29: goto s29;
    case 30: goto s30;
    case 31: goto s31;
    case 32: goto s32;
    case 33: goto s33;
    case 34: goto s34;
    case 35: goto s35;
    case 36: goto s36;
    case 37: goto s37;
    case 38: goto s38;
    case 39: goto s39;
    case 40: goto s40;
    case 41: goto s41;
    case 42: goto s42;
    case 43: goto s43;
    case 44: goto s44;
    case 45: goto s45;
    case 46: goto s46;
    case 47: goto s47;
    case 48: goto s48;
    case 49: goto s49;
    case 50: goto s50;
    case 51: goto s51;
    case 52: goto s52;
    case 53: goto s53;
    case 54: goto s54;
    case 55: goto s55;
    case 56: goto s56;
    case 57: goto s57;
    case 58: goto s58;
    case 59: goto s59;
    case 60: goto s60;
    case 61: goto s61;
    case 62: goto s62;
    case 63: goto s63;
    case 64: goto s64;
    case 65: goto s65;
    case 66: goto s66;
    case 67: goto s67;
    case 68: goto s68;
    case 69: goto s69;
    case 70: goto s70;
    case 71: goto s71;
    case 72: goto s72;
    case 73: goto s73;
    case 74: goto s74;
    case 75: goto s75;
    case 76: goto s76;
    }
    for (v->i = 0x30; v->i < (uint16_t)(0x90); v->i++) {
        U32(0x283EB0 + (uint32_t)(v->i) * 0x8) = 0;
        I32((0x283EB0 + (uint32_t)(v->i) * 0x8) + 0x4) = 0;
    }
    ;
    I32(0x2B218C) = 0;
    switch (I32(0x29EFE8)) {
    case 0:
        STEP(1, 0x188BD /* sound_load */, 0x80913, 0x3D, U32(0x29EFD0), ((int32_t)(0x283EB0 - U32(0x29EFD0))));
        U32(0x29EFF0) = RESULT;
        STEP(2, 0x188BD /* sound_load */, 0x809DD, 0x3E, U32(0x29EFF0), ((int32_t)(0x283EB0 - U32(0x29EFF0))));
        U32(0x29EFF0) = RESULT;
        STEP(3, 0x188BD /* sound_load */, 0x80767, 0x41, U32(0x29EFF0), ((int32_t)(0x283EB0 - U32(0x29EFF0))));
        U32(0x29EFF0) = RESULT;
        STEP(4, 0x188BD /* sound_load */, 0x80771, 0x31, U32(0x29EFF0), ((int32_t)(0x283EB0 - U32(0x29EFF0))));
        U32(0x29EFF0) = RESULT;
        STEP(5, 0x188BD /* sound_load */, 0x80767, 0x30, U32(0x29EFF0), ((int32_t)(0x283EB0 - U32(0x29EFF0))));
        U32(0x29EFF0) = RESULT;
        STEP(6, 0x188BD /* sound_load */, 0x8084E, 0x38, U32(0x29EFF0), ((int32_t)(0x283EB0 - U32(0x29EFF0))));
        U32(0x29EFF0) = RESULT;
        STEP(7, 0x188BD /* sound_load */, 0x80858, 0x39, U32(0x29EFF0), ((int32_t)(0x283EB0 - U32(0x29EFF0))));
        U32(0x29EFF0) = RESULT;
        STEP(8, 0x188BD /* sound_load */, 0x80862, 0x3A, U32(0x29EFF0), ((int32_t)(0x283EB0 - U32(0x29EFF0))));
        U32(0x29EFF0) = RESULT;
        STEP(9, 0x188BD /* sound_load */, 0x8086C, 0x3B, U32(0x29EFF0), ((int32_t)(0x283EB0 - U32(0x29EFF0))));
        U32(0x29EFF0) = RESULT;
        STEP(10, 0x188BD /* sound_load */, 0x80876, 0x3C, U32(0x29EFF0), ((int32_t)(0x283EB0 - U32(0x29EFF0))));
        U32(0x29EFF0) = RESULT;
        STEP(11, 0x188BD /* sound_load */, 0x805F7, 0x73, U32(0x29EFF0), ((int32_t)(0x283EB0 - U32(0x29EFF0))));
        U32(0x29EFF0) = RESULT;
        if (((int32_t)(U32(0x29EFF0) - 0x2486B0)) > I32(0x82A6C)) {
            I32(0x82A6C) = ((int32_t)(U32(0x29EFF0) - 0x2486B0));
        }
        STEP(12, 0x2C96C /* slot_alloc */, 8, 0x29F148);
        STEP(13, 0x2C96C /* slot_alloc */, 11, 0x29F088);
        STEP(14, 0x2C96C /* slot_alloc */, 4, 0x29F07C);
        STEP(15, 0x2C96C /* slot_alloc */, 8, 0x29F15C);
        STEP(16, 0x2C96C /* slot_alloc */, 15, 0x29F034);
        STEP(17, 0x2C96C /* slot_alloc */, 32, 0x29F140);
        STEP(18, 0x2C96C /* slot_alloc */, 25, 0x29F188);
        STEP(19, 0x2C96C /* slot_alloc */, 22, 0x29F174);
        STEP(20, 0x2C96C /* slot_alloc */, 21, 0x29F160);
        STEP(21, 0x2C96C /* slot_alloc */, 18, 0x29F03C);
        STEP(22, 0x2C96C /* slot_alloc */, 49, 0x29F158);
        STEP(23, 0x2C96C /* slot_alloc */, 13, 0x29F130);
        STEP(24, 0x11D3A /* load_sprite_file */, 0x80963, (0x28A1C8 + (uint32_t)(I32(0x29F148)) * 0x58), 0x15DBE8, 0x3DF00, 0x245260);
        U32(0x29EFF0) = RESULT;
        STEP(25, 0x11D3A /* load_sprite_file */, 0x80D19, (0x28A1C8 + (uint32_t)(I32(0x29F088)) * 0x58), U32(0x29EFF0), ((int32_t)(0x19BAE8 - U32(0x29EFF0))), 0x2451A0);
        U32(0x29EFF0) = RESULT;
        STEP(26, 0x11D3A /* load_sprite_file */, 0x80D26, (0x28A1C8 + (uint32_t)(I32(0x29F07C)) * 0x58), U32(0x29EFF0), ((int32_t)(0x19BAE8 - U32(0x29EFF0))), 0x2451A0);
        U32(0x29EFF0) = RESULT;
        STEP(27, 0x11D3A /* load_sprite_file */, 0x807B9, (0x28A1C8 + (uint32_t)(I32(0x29F15C)) * 0x58), U32(0x29EFF0), ((int32_t)(0x19BAE8 - U32(0x29EFF0))), 0x2451D0);
        U32(0x29EFF0) = RESULT;
        STEP(28, 0x11D3A /* load_sprite_file */, 0x80988, (0x28A1C8 + (uint32_t)(I32(0x29F034)) * 0x58), U32(0x29EFF0), ((int32_t)(0x19BAE8 - U32(0x29EFF0))), 0x245200);
        U32(0x29EFF0) = RESULT;
        STEP(29, 0x11D3A /* load_sprite_file */, 0x807CC, (0x28A1C8 + (uint32_t)(I32(0x29F140)) * 0x58), U32(0x29EFF0), ((int32_t)(0x19BAE8 - U32(0x29EFF0))), 0x245230);
        U32(0x29EFF0) = RESULT;
        STEP(30, 0x11D3A /* load_sprite_file */, 0x807E0, (0x28A1C8 + (uint32_t)(I32(0x29F188)) * 0x58), U32(0x29EFF0), ((int32_t)(0x19BAE8 - U32(0x29EFF0))), 0x2452C0);
        U32(0x29EFF0) = RESULT;
        STEP(31, 0x11D3A /* load_sprite_file */, 0x80880, (0x28A1C8 + (uint32_t)(I32(0x29F174)) * 0x58), U32(0x29EFF0), ((int32_t)(0x19BAE8 - U32(0x29EFF0))), 0x245380);
        U32(0x29EFF0) = RESULT;
        STEP(32, 0x11D3A /* load_sprite_file */, 0x8088D, (0x28A1C8 + (uint32_t)(I32(0x29F160)) * 0x58), U32(0x29EFF0), ((int32_t)(0x19BAE8 - U32(0x29EFF0))), 0x245380);
        U32(0x29EFF0) = RESULT;
        STEP(33, 0x11D3A /* load_sprite_file */, 0x81025, (0x28A1C8 + (uint32_t)(I32(0x29F03C)) * 0x58), U32(0x29EFF0), ((int32_t)(0x19BAE8 - U32(0x29EFF0))), 0x245380);
        U32(0x29EFF0) = RESULT;
        STEP(34, 0x11D3A /* load_sprite_file */, 0x8089A, (0x28A1C8 + (uint32_t)(I32(0x29F158)) * 0x58), U32(0x29EFF0), ((int32_t)(0x19BAE8 - U32(0x29EFF0))), 0x2453B0);
        U32(0x29EFF0) = RESULT;
        STEP(35, 0x11D3A /* load_sprite_file */, 0x8102E, (0x28A1C8 + (uint32_t)((I32(0x29F158) + 37)) * 0x58), U32(0x29EFF0), ((int32_t)(0x19BAE8 - U32(0x29EFF0))), 0x245350);
        U32(0x29EFF0) = RESULT;
        STEP(36, 0x11D3A /* load_sprite_file */, 0x808AF, (0x28A1C8 + (uint32_t)(I32(0x29F130)) * 0x58), U32(0x29EFF0), ((int32_t)(0x19BAE8 - U32(0x29EFF0))), 0x246610);
        U32(0x29EFF0) = RESULT;
        break;
    case 1:
        STEP(37, 0x188BD /* sound_load */, 0x80913, 0x3D, U32(0x29EFD0), ((int32_t)(0x283EB0 - U32(0x29EFD0))));
        U32(0x29EFF0) = RESULT;
        STEP(38, 0x188BD /* sound_load */, 0x809DD, 0x3E, U32(0x29EFF0), ((int32_t)(0x283EB0 - U32(0x29EFF0))));
        U32(0x29EFF0) = RESULT;
        STEP(39, 0x188BD /* sound_load */, 0x80C4A, 0x5A, U32(0x29EFF0), ((int32_t)(0x283EB0 - U32(0x29EFF0))));
        U32(0x29EFF0) = RESULT;
        STEP(40, 0x188BD /* sound_load */, 0x80E6E, 0x67, U32(0x29EFF0), ((int32_t)(0x283EB0 - U32(0x29EFF0))));
        U32(0x29EFF0) = RESULT;
        STEP(41, 0x188BD /* sound_load */, 0x80E78, 0x68, U32(0x29EFF0), ((int32_t)(0x283EB0 - U32(0x29EFF0))));
        U32(0x29EFF0) = RESULT;
        STEP(42, 0x188BD /* sound_load */, 0x80E82, 0x69, U32(0x29EFF0), ((int32_t)(0x283EB0 - U32(0x29EFF0))));
        U32(0x29EFF0) = RESULT;
        STEP(43, 0x188BD /* sound_load */, 0x80E8C, 0x6A, U32(0x29EFF0), ((int32_t)(0x283EB0 - U32(0x29EFF0))));
        U32(0x29EFF0) = RESULT;
        if (((int32_t)(U32(0x29EFF0) - 0x2486B0)) > I32(0x82A6C)) {
            I32(0x82A6C) = ((int32_t)(U32(0x29EFF0) - 0x2486B0));
        }
        STEP(44, 0x2C96C /* slot_alloc */, 8, 0x29F148);
        STEP(45, 0x2C96C /* slot_alloc */, 15, 0x29F06C);
        STEP(46, 0x2C96C /* slot_alloc */, 12, 0x29F0AC);
        STEP(47, 0x2C96C /* slot_alloc */, 4, 0x29F0A4);
        STEP(48, 0x2C96C /* slot_alloc */, 4, 0x29F0B0);
        STEP(49, 0x2C96C /* slot_alloc */, 5, 0x29F084);
        STEP(50, 0x2C96C /* slot_alloc */, 9, 0x29F0BC);
        STEP(51, 0x2C96C /* slot_alloc */, 41, 0x29F070);
        STEP(52, 0x2C96C /* slot_alloc */, 37, 0x29F158);
        STEP(53, 0x2C96C /* slot_alloc */, 13, 0x29F130);
        STEP(54, 0x11D3A /* load_sprite_file */, 0x80963, (0x28A1C8 + (uint32_t)(I32(0x29F148)) * 0x58), 0x15DBE8, 0x3DF00, 0x245260);
        U32(0x29EFF0) = RESULT;
        STEP(55, 0x11D3A /* load_sprite_file */, 0x80E0F, (0x28A1C8 + (uint32_t)(I32(0x29F06C)) * 0x58), U32(0x29EFF0), ((int32_t)(0x19BAE8 - U32(0x29EFF0))), 0x245230);
        U32(0x29EFF0) = RESULT;
        STEP(56, 0x11D3A /* load_sprite_file */, 0x80E1C, (0x28A1C8 + (uint32_t)(I32(0x29F0AC)) * 0x58), U32(0x29EFF0), ((int32_t)(0x19BAE8 - U32(0x29EFF0))), 0x2452C0);
        U32(0x29EFF0) = RESULT;
        STEP(57, 0x11D3A /* load_sprite_file */, 0x80E28, (0x28A1C8 + (uint32_t)(I32(0x29F0A4)) * 0x58), U32(0x29EFF0), ((int32_t)(0x19BAE8 - U32(0x29EFF0))), 0x2452C0);
        U32(0x29EFF0) = RESULT;
        STEP(58, 0x11D3A /* load_sprite_file */, 0x80E33, (0x28A1C8 + (uint32_t)(I32(0x29F0B0)) * 0x58), U32(0x29EFF0), ((int32_t)(0x19BAE8 - U32(0x29EFF0))), 0x2452C0);
        U32(0x29EFF0) = RESULT;
        STEP(59, 0x11D3A /* load_sprite_file */, 0x80E3E, (0x28A1C8 + (uint32_t)(I32(0x29F084)) * 0x58), U32(0x29EFF0), ((int32_t)(0x19BAE8 - U32(0x29EFF0))), 0x2452F0);
        U32(0x29EFF0) = RESULT;
        STEP(60, 0x11D3A /* load_sprite_file */, 0x80C8B, (0x28A1C8 + (uint32_t)(I32(0x29F0BC)) * 0x58), U32(0x29EFF0), ((int32_t)(0x19BAE8 - U32(0x29EFF0))), 0x245320);
        U32(0x29EFF0) = RESULT;
        STEP(61, 0x11D3A /* load_sprite_file */, 0x8040A, (0x28A1C8 + (uint32_t)(I32(0x29F070)) * 0x58), U32(0x29EFF0), ((int32_t)(0x19BAE8 - U32(0x29EFF0))), 0x2451A0);
        U32(0x29EFF0) = RESULT;
        STEP(62, 0x11D3A /* load_sprite_file */, 0x8089A, (0x28A1C8 + (uint32_t)(I32(0x29F158)) * 0x58), U32(0x29EFF0), ((int32_t)(0x19BAE8 - U32(0x29EFF0))), 0x2453B0);
        U32(0x29EFF0) = RESULT;
        STEP(63, 0x11D3A /* load_sprite_file */, 0x808AF, (0x28A1C8 + (uint32_t)(I32(0x29F130)) * 0x58), U32(0x29EFF0), ((int32_t)(0x19BAE8 - U32(0x29EFF0))), 0x246610);
        U32(0x29EFF0) = RESULT;
        break;
    case 2:
        STEP(64, 0x188BD /* sound_load */, 0x80913, 0x3D, U32(0x29EFD0), ((int32_t)(0x283EB0 - U32(0x29EFD0))));
        U32(0x29EFF0) = RESULT;
        STEP(65, 0x188BD /* sound_load */, 0x809DD, 0x3E, U32(0x29EFF0), ((int32_t)(0x283EB0 - U32(0x29EFF0))));
        U32(0x29EFF0) = RESULT;
        STEP(66, 0x188BD /* sound_load */, 0x805F7, 0x73, U32(0x29EFF0), ((int32_t)(0x283EB0 - U32(0x29EFF0))));
        U32(0x29EFF0) = RESULT;
        if (((int32_t)(U32(0x29EFF0) - 0x2486B0)) > I32(0x82A6C)) {
            I32(0x82A6C) = ((int32_t)(U32(0x29EFF0) - 0x2486B0));
        }
        STEP(67, 0x2C96C /* slot_alloc */, 8, 0x29F148);
        STEP(68, 0x2C96C /* slot_alloc */, 12, 0x29F14C);
        STEP(69, 0x2C96C /* slot_alloc */, 8, 0x29F15C);
        STEP(70, 0x2C96C /* slot_alloc */, 8, 0x29F080);
        STEP(71, 0x2C96C /* slot_alloc */, 23, 0x29F040);
        STEP(72, 0x11D3A /* load_sprite_file */, 0x80963, (0x28A1C8 + (uint32_t)(I32(0x29F148)) * 0x58), 0x15DBE8, 0x3DF00, 0x245260);
        U32(0x29EFF0) = RESULT;
        STEP(73, 0x11D3A /* load_sprite_file */, 0x807AE, (0x28A1C8 + (uint32_t)(I32(0x29F14C)) * 0x58), U32(0x29EFF0), ((int32_t)(0x19BAE8 - U32(0x29EFF0))), 0x2451A0);
        U32(0x29EFF0) = RESULT;
        STEP(74, 0x11D3A /* load_sprite_file */, 0x807B9, (0x28A1C8 + (uint32_t)(I32(0x29F15C)) * 0x58), U32(0x29EFF0), ((int32_t)(0x19BAE8 - U32(0x29EFF0))), 0x2451D0);
        U32(0x29EFF0) = RESULT;
        STEP(75, 0x11D3A /* load_sprite_file */, 0x80B81, (0x28A1C8 + (uint32_t)(I32(0x29F080)) * 0x58), U32(0x29EFF0), ((int32_t)(0x19BAE8 - U32(0x29EFF0))), 0x245200);
        U32(0x29EFF0) = RESULT;
        STEP(76, 0x11D3A /* load_sprite_file */, 0x81037, (0x28A1C8 + (uint32_t)(I32(0x29F040)) * 0x58), U32(0x29EFF0), ((int32_t)(0x19BAE8 - U32(0x29EFF0))), 0x245290);
        U32(0x29EFF0) = RESULT;
        break;
    }
    I32(0x29EFE8)++;
    if (((int32_t)(U32(0x29EFF0) - 0x15DBE8)) > I32(0x82A9C)) {
        I32(0x82A9C) = ((int32_t)(U32(0x29EFF0) - 0x15DBE8));
    }
    GIVE((int32_t)(0x19BAE8 - U32(0x29EFF0)));
    GIVE(0);
}

struct stage_sigma2_sprites {
    int32_t part;
};
const uint32_t z_stage_sigma2_sprites = FRAME(stage_sigma2_sprites, 0x0);
void w_stage_sigma2_sprites(uint32_t base)
{
    struct stage_sigma2_sprites *v = (struct stage_sigma2_sprites *)(M + base);

    switch (PLACE(stage_sigma2_sprites)) {
    case 1: goto s1;
    case 2: goto s2;
    case 3: goto s3;
    case 4: goto s4;
    case 5: goto s5;
    case 6: goto s6;
    case 7: goto s7;
    }
    STEP0(1, 0x18EAA /* music_stop */);
    STEP(2, 0x18C14 /* music_load */, 0x8107A, 0, 0x295F18, 0x5400);
    U32(0x29EFF0) = RESULT;
    STEP(3, 0x18C14 /* music_load */, 0x80739, 1, U32(0x29EFF0), ((int32_t)(0x29B318 - U32(0x29EFF0))));
    U32(0x29EFF0) = RESULT;
    STEP(4, 0x18C14 /* music_load */, 0x808FD, 2, U32(0x29EFF0), ((int32_t)(0x29B318 - U32(0x29EFF0))));
    U32(0x29EFF0) = RESULT;
    STEP(5, 0x18C14 /* music_load */, 0x80746, 7, U32(0x29EFF0), ((int32_t)(0x29B318 - U32(0x29EFF0))));
    U32(0x29EFF0) = RESULT;
    STEP(6, 0x18C14 /* music_load */, 0x80909, 4, U32(0x29EFF0), ((int32_t)(0x29B318 - U32(0x29EFF0))));
    U32(0x29EFF0) = RESULT;
    v->part = I32(0x29EFE8);
    if (!(I32(0x29F1B8) & 6)) {
        I32(0x29EFE8) = 0;
    } else {
        if (!(I32(0x29F1B8) & 4)) {
            I32(0x29EFE8) = (v->part - 1);
        } else {
            I32(0x29EFE8) = 2;
        }
    }
    STEP0(7, 0x31955 /* stage_sigma2_part */);
    GIVE((int32_t)RESULT);
    GIVE(0);
}

struct stage_sigma2_part {
    uint16_t i;
};
const uint32_t z_stage_sigma2_part = FRAME(stage_sigma2_part, 0x0);
void w_stage_sigma2_part(uint32_t base)
{
    struct stage_sigma2_part *v = (struct stage_sigma2_part *)(M + base);

    switch (PLACE(stage_sigma2_part)) {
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
    case 12: goto s12;
    case 13: goto s13;
    case 14: goto s14;
    case 15: goto s15;
    case 16: goto s16;
    case 17: goto s17;
    case 18: goto s18;
    case 19: goto s19;
    case 20: goto s20;
    case 21: goto s21;
    case 22: goto s22;
    case 23: goto s23;
    case 24: goto s24;
    case 25: goto s25;
    case 26: goto s26;
    case 27: goto s27;
    case 28: goto s28;
    case 29: goto s29;
    case 30: goto s30;
    case 31: goto s31;
    case 32: goto s32;
    case 33: goto s33;
    case 34: goto s34;
    case 35: goto s35;
    case 36: goto s36;
    case 37: goto s37;
    case 38: goto s38;
    case 39: goto s39;
    case 40: goto s40;
    case 41: goto s41;
    case 42: goto s42;
    case 43: goto s43;
    case 44: goto s44;
    case 45: goto s45;
    case 46: goto s46;
    case 47: goto s47;
    }
    for (v->i = 0x30; v->i < (uint16_t)(0x90); v->i++) {
        U32(0x283EB0 + (uint32_t)(v->i) * 0x8) = 0;
        I32((0x283EB0 + (uint32_t)(v->i) * 0x8) + 0x4) = 0;
    }
    ;
    I32(0x2B218C) = 0;
    switch (I32(0x29EFE8)) {
    case 0:
        STEP(1, 0x188BD /* sound_load */, 0x80913, 0x3D, U32(0x29EFD0), ((int32_t)(0x283EB0 - U32(0x29EFD0))));
        U32(0x29EFF0) = RESULT;
        STEP(2, 0x188BD /* sound_load */, 0x809DD, 0x3E, U32(0x29EFF0), ((int32_t)(0x283EB0 - U32(0x29EFF0))));
        U32(0x29EFF0) = RESULT;
        STEP(3, 0x188BD /* sound_load */, 0x80AEB, 0x4F, U32(0x29EFF0), ((int32_t)(0x283EB0 - U32(0x29EFF0))));
        U32(0x29EFF0) = RESULT;
        STEP(4, 0x188BD /* sound_load */, 0x80AF5, 0x50, U32(0x29EFF0), ((int32_t)(0x283EB0 - U32(0x29EFF0))));
        U32(0x29EFF0) = RESULT;
        STEP(5, 0x188BD /* sound_load */, 0x80AFF, 0x51, U32(0x29EFF0), ((int32_t)(0x283EB0 - U32(0x29EFF0))));
        U32(0x29EFF0) = RESULT;
        if (((int32_t)(U32(0x29EFF0) - 0x2486B0)) > I32(0x82A6C)) {
            I32(0x82A6C) = ((int32_t)(U32(0x29EFF0) - 0x2486B0));
        }
        STEP(6, 0x2C96C /* slot_alloc */, 8, 0x29F148);
        STEP(7, 0x2C96C /* slot_alloc */, 12, 0x29F110);
        STEP(8, 0x2C96C /* slot_alloc */, 21, 0x29F068);
        STEP(9, 0x2C96C /* slot_alloc */, 6, 0x29F094);
        STEP(10, 0x2C96C /* slot_alloc */, 30, 0x29F0F4);
        STEP(11, 0x11D3A /* load_sprite_file */, 0x80963, (0x28A1C8 + (uint32_t)(I32(0x29F148)) * 0x58), 0x15DBE8, 0x3DF00, 0x245260);
        U32(0x29EFF0) = RESULT;
        STEP(12, 0x11D3A /* load_sprite_file */, 0x80A84, (0x28A1C8 + (uint32_t)(I32(0x29F110)) * 0x58), U32(0x29EFF0), ((int32_t)(0x19BAE8 - U32(0x29EFF0))), 0x2452C0);
        U32(0x29EFF0) = RESULT;
        STEP(13, 0x11D3A /* load_sprite_file */, 0x80A90, (0x28A1C8 + (uint32_t)(I32(0x29F068)) * 0x58), U32(0x29EFF0), ((int32_t)(0x19BAE8 - U32(0x29EFF0))), 0x2452F0);
        U32(0x29EFF0) = RESULT;
        STEP(14, 0x11D3A /* load_sprite_file */, 0x80D32, (0x28A1C8 + (uint32_t)(I32(0x29F094)) * 0x58), U32(0x29EFF0), ((int32_t)(0x19BAE8 - U32(0x29EFF0))), 0x245560);
        U32(0x29EFF0) = RESULT;
        STEP(15, 0x11D3A /* load_sprite_file */, 0x803D6, (0x28A1C8 + (uint32_t)(I32(0x29F0F4)) * 0x58), U32(0x29EFF0), ((int32_t)(0x19BAE8 - U32(0x29EFF0))), 0x2451A0);
        U32(0x29EFF0) = RESULT;
        break;
    case 1:
        STEP(16, 0x188BD /* sound_load */, 0x80913, 0x3D, U32(0x29EFD0), ((int32_t)(0x283EB0 - U32(0x29EFD0))));
        U32(0x29EFF0) = RESULT;
        STEP(17, 0x188BD /* sound_load */, 0x809DD, 0x3E, U32(0x29EFF0), ((int32_t)(0x283EB0 - U32(0x29EFF0))));
        U32(0x29EFF0) = RESULT;
        STEP(18, 0x188BD /* sound_load */, 0x80D79, 0x62, U32(0x29EFF0), ((int32_t)(0x283EB0 - U32(0x29EFF0))));
        U32(0x29EFF0) = RESULT;
        STEP(19, 0x188BD /* sound_load */, 0x80D83, 0x61, U32(0x29EFF0), ((int32_t)(0x283EB0 - U32(0x29EFF0))));
        U32(0x29EFF0) = RESULT;
        STEP(20, 0x188BD /* sound_load */, 0x80D8D, 0x63, U32(0x29EFF0), ((int32_t)(0x283EB0 - U32(0x29EFF0))));
        U32(0x29EFF0) = RESULT;
        if (((int32_t)(U32(0x29EFF0) - 0x2486B0)) > I32(0x82A6C)) {
            I32(0x82A6C) = ((int32_t)(U32(0x29EFF0) - 0x2486B0));
        }
        STEP(21, 0x2C96C /* slot_alloc */, 8, 0x29F148);
        STEP(22, 0x2C96C /* slot_alloc */, 11, 0x29F088);
        STEP(23, 0x2C96C /* slot_alloc */, 4, 0x29F07C);
        STEP(24, 0x2C96C /* slot_alloc */, 33, 0x29F064);
        STEP(25, 0x2C96C /* slot_alloc */, 15, 0x29F06C);
        STEP(26, 0x2C96C /* slot_alloc */, 5, 0x29F084);
        STEP(27, 0x2C96C /* slot_alloc */, 13, 0x29F0DC);
        STEP(28, 0x11D3A /* load_sprite_file */, 0x80963, (0x28A1C8 + (uint32_t)(I32(0x29F148)) * 0x58), 0x15DBE8, 0x3DF00, 0x245260);
        U32(0x29EFF0) = RESULT;
        STEP(29, 0x11D3A /* load_sprite_file */, 0x80D19, (0x28A1C8 + (uint32_t)(I32(0x29F088)) * 0x58), U32(0x29EFF0), ((int32_t)(0x19BAE8 - U32(0x29EFF0))), 0x2451A0);
        U32(0x29EFF0) = RESULT;
        STEP(30, 0x11D3A /* load_sprite_file */, 0x80D26, (0x28A1C8 + (uint32_t)(I32(0x29F07C)) * 0x58), U32(0x29EFF0), ((int32_t)(0x19BAE8 - U32(0x29EFF0))), 0x2451A0);
        U32(0x29EFF0) = RESULT;
        STEP(31, 0x11D3A /* load_sprite_file */, 0x803FD, (0x28A1C8 + (uint32_t)(I32(0x29F064)) * 0x58), U32(0x29EFF0), ((int32_t)(0x19BAE8 - U32(0x29EFF0))), 0x2451D0);
        U32(0x29EFF0) = RESULT;
        STEP(32, 0x11D3A /* load_sprite_file */, 0x80E0F, (0x28A1C8 + (uint32_t)(I32(0x29F06C)) * 0x58), U32(0x29EFF0), ((int32_t)(0x19BAE8 - U32(0x29EFF0))), 0x245230);
        U32(0x29EFF0) = RESULT;
        STEP(33, 0x11D3A /* load_sprite_file */, 0x80E3E, (0x28A1C8 + (uint32_t)(I32(0x29F084)) * 0x58), U32(0x29EFF0), ((int32_t)(0x19BAE8 - U32(0x29EFF0))), 0x2452F0);
        U32(0x29EFF0) = RESULT;
        STEP(34, 0x11D3A /* load_sprite_file */, 0x80BA2, (0x28A1C8 + (uint32_t)(I32(0x29F0DC)) * 0x58), U32(0x29EFF0), ((int32_t)(0x19BAE8 - U32(0x29EFF0))), 0x245470);
        U32(0x29EFF0) = RESULT;
        break;
    case 2:
        for (v->i = 0x30; v->i < (uint16_t)(0x90); v->i++) {
            U32(0x283EB0 + (uint32_t)(v->i) * 0x8) = 0;
            I32((0x283EB0 + (uint32_t)(v->i) * 0x8) + 0x4) = 0;
        }
        ;
        STEP(35, 0x188BD /* sound_load */, 0x80913, 0x3D, U32(0x29EFD0), ((int32_t)(0x283EB0 - U32(0x29EFD0))));
        U32(0x29EFF0) = RESULT;
        STEP(36, 0x188BD /* sound_load */, 0x809DD, 0x3E, U32(0x29EFF0), ((int32_t)(0x283EB0 - U32(0x29EFF0))));
        U32(0x29EFF0) = RESULT;
        STEP(37, 0x188BD /* sound_load */, 0x805F7, 0x73, U32(0x29EFF0), ((int32_t)(0x283EB0 - U32(0x29EFF0))));
        U32(0x29EFF0) = RESULT;
        if (((int32_t)(U32(0x29EFF0) - 0x2486B0)) > I32(0x82A6C)) {
            I32(0x82A6C) = ((int32_t)(U32(0x29EFF0) - 0x2486B0));
        }
        STEP(38, 0x2C96C /* slot_alloc */, 8, 0x29F148);
        STEP(39, 0x2C96C /* slot_alloc */, 12, 0x29F14C);
        STEP(40, 0x2C96C /* slot_alloc */, 12, 0x29F110);
        STEP(41, 0x2C96C /* slot_alloc */, 9, 0x29F0BC);
        STEP(42, 0x2C96C /* slot_alloc */, 17, 0x29F048);
        STEP(43, 0x11D3A /* load_sprite_file */, 0x80963, (0x28A1C8 + (uint32_t)(I32(0x29F148)) * 0x58), 0x15DBE8, 0x3DF00, 0x245260);
        U32(0x29EFF0) = RESULT;
        STEP(44, 0x11D3A /* load_sprite_file */, 0x807AE, (0x28A1C8 + (uint32_t)(I32(0x29F14C)) * 0x58), U32(0x29EFF0), ((int32_t)(0x19BAE8 - U32(0x29EFF0))), 0x2451A0);
        U32(0x29EFF0) = RESULT;
        STEP(45, 0x11D3A /* load_sprite_file */, 0x80A84, (0x28A1C8 + (uint32_t)(I32(0x29F110)) * 0x58), U32(0x29EFF0), ((int32_t)(0x19BAE8 - U32(0x29EFF0))), 0x2452C0);
        U32(0x29EFF0) = RESULT;
        STEP(46, 0x11D3A /* load_sprite_file */, 0x80C8B, (0x28A1C8 + (uint32_t)(I32(0x29F0BC)) * 0x58), U32(0x29EFF0), ((int32_t)(0x19BAE8 - U32(0x29EFF0))), 0x245320);
        U32(0x29EFF0) = RESULT;
        STEP(47, 0x11D3A /* load_sprite_file */, 0x81083, (0x28A1C8 + (uint32_t)(I32(0x29F048)) * 0x58), U32(0x29EFF0), ((int32_t)(0x19BAE8 - U32(0x29EFF0))), 0x245350);
        U32(0x29EFF0) = RESULT;
        break;
    }
    I32(0x29EFE8)++;
    if (((int32_t)(U32(0x29EFF0) - 0x15DBE8)) > I32(0x82A9C)) {
        I32(0x82A9C) = ((int32_t)(U32(0x29EFF0) - 0x15DBE8));
    }
    GIVE((int32_t)(0x19BAE8 - U32(0x29EFF0)));
    GIVE(0);
}

struct stage_sigma3_sprites {
    int32_t part;
};
const uint32_t z_stage_sigma3_sprites = FRAME(stage_sigma3_sprites, 0x0);
void w_stage_sigma3_sprites(uint32_t base)
{
    struct stage_sigma3_sprites *v = (struct stage_sigma3_sprites *)(M + base);

    switch (PLACE(stage_sigma3_sprites)) {
    case 1: goto s1;
    case 2: goto s2;
    case 3: goto s3;
    case 4: goto s4;
    case 5: goto s5;
    case 6: goto s6;
    case 7: goto s7;
    }
    STEP0(1, 0x18EAA /* music_stop */);
    STEP(2, 0x18C14 /* music_load */, 0x80749, 0, 0x295F18, 0x5400);
    U32(0x29EFF0) = RESULT;
    STEP(3, 0x18C14 /* music_load */, 0x80739, 1, U32(0x29EFF0), ((int32_t)(0x29B318 - U32(0x29EFF0))));
    U32(0x29EFF0) = RESULT;
    STEP(4, 0x18C14 /* music_load */, 0x808FD, 2, U32(0x29EFF0), ((int32_t)(0x29B318 - U32(0x29EFF0))));
    U32(0x29EFF0) = RESULT;
    STEP(5, 0x18C14 /* music_load */, 0x80746, 7, U32(0x29EFF0), ((int32_t)(0x29B318 - U32(0x29EFF0))));
    U32(0x29EFF0) = RESULT;
    STEP(6, 0x18C14 /* music_load */, 0x80909, 4, U32(0x29EFF0), ((int32_t)(0x29B318 - U32(0x29EFF0))));
    U32(0x29EFF0) = RESULT;
    v->part = I32(0x29EFE8);
    if (!(I32(0x29F1B8) & 6)) {
        I32(0x29EFE8) = 0;
    } else {
        if (!(I32(0x29F1B8) & 4)) {
            I32(0x29EFE8) = (v->part - 1);
        } else {
            I32(0x29EFE8) = 5;
        }
    }
    STEP0(7, 0x3214F /* stage_sigma3_part */);
    GIVE((int32_t)RESULT);
    GIVE(0);
}

struct stage_sigma3_part {
    uint16_t i;
};
const uint32_t z_stage_sigma3_part = FRAME(stage_sigma3_part, 0x0);
void w_stage_sigma3_part(uint32_t base)
{
    struct stage_sigma3_part *v = (struct stage_sigma3_part *)(M + base);

    switch (PLACE(stage_sigma3_part)) {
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
    case 12: goto s12;
    case 13: goto s13;
    case 14: goto s14;
    case 15: goto s15;
    case 16: goto s16;
    case 17: goto s17;
    case 18: goto s18;
    case 19: goto s19;
    case 20: goto s20;
    case 21: goto s21;
    case 22: goto s22;
    case 23: goto s23;
    case 24: goto s24;
    case 25: goto s25;
    case 26: goto s26;
    case 27: goto s27;
    case 28: goto s28;
    case 29: goto s29;
    case 30: goto s30;
    case 31: goto s31;
    case 32: goto s32;
    case 33: goto s33;
    case 34: goto s34;
    case 35: goto s35;
    case 36: goto s36;
    case 37: goto s37;
    case 38: goto s38;
    case 39: goto s39;
    case 40: goto s40;
    case 41: goto s41;
    case 42: goto s42;
    case 43: goto s43;
    case 44: goto s44;
    case 45: goto s45;
    case 46: goto s46;
    case 47: goto s47;
    case 48: goto s48;
    case 49: goto s49;
    case 50: goto s50;
    case 51: goto s51;
    case 52: goto s52;
    case 53: goto s53;
    case 54: goto s54;
    case 55: goto s55;
    case 56: goto s56;
    case 57: goto s57;
    case 58: goto s58;
    case 59: goto s59;
    case 60: goto s60;
    case 61: goto s61;
    case 62: goto s62;
    case 63: goto s63;
    case 64: goto s64;
    case 65: goto s65;
    case 66: goto s66;
    case 67: goto s67;
    case 68: goto s68;
    case 69: goto s69;
    case 70: goto s70;
    case 71: goto s71;
    case 72: goto s72;
    case 73: goto s73;
    case 74: goto s74;
    case 75: goto s75;
    case 76: goto s76;
    case 77: goto s77;
    case 78: goto s78;
    }
    for (v->i = 0x30; v->i < (uint16_t)(0x90); v->i++) {
        U32(0x283EB0 + (uint32_t)(v->i) * 0x8) = 0;
        I32((0x283EB0 + (uint32_t)(v->i) * 0x8) + 0x4) = 0;
    }
    ;
    I32(0x2B218C) = 0;
    switch (I32(0x29EFE8)) {
    case 0:
        STEP(1, 0x188BD /* sound_load */, 0x80913, 0x3D, U32(0x29EFD0), ((int32_t)(0x283EB0 - U32(0x29EFD0))));
        U32(0x29EFF0) = RESULT;
        STEP(2, 0x188BD /* sound_load */, 0x809DD, 0x3E, U32(0x29EFF0), ((int32_t)(0x283EB0 - U32(0x29EFF0))));
        U32(0x29EFF0) = RESULT;
        STEP(3, 0x188BD /* sound_load */, 0x80767, 0x41, U32(0x29EFF0), ((int32_t)(0x283EB0 - U32(0x29EFF0))));
        U32(0x29EFF0) = RESULT;
        STEP(4, 0x188BD /* sound_load */, 0x80A47, 0x55, U32(0x29EFF0), ((int32_t)(0x283EB0 - U32(0x29EFF0))));
        U32(0x29EFF0) = RESULT;
        STEP(5, 0x188BD /* sound_load */, 0x80BD2, 0x56, U32(0x29EFF0), ((int32_t)(0x283EB0 - U32(0x29EFF0))));
        U32(0x29EFF0) = RESULT;
        STEP(6, 0x188BD /* sound_load */, 0x80BDC, 0x57, U32(0x29EFF0), ((int32_t)(0x283EB0 - U32(0x29EFF0))));
        U32(0x29EFF0) = RESULT;
        if (((int32_t)(U32(0x29EFF0) - 0x2486B0)) > I32(0x82A6C)) {
            I32(0x82A6C) = ((int32_t)(U32(0x29EFF0) - 0x2486B0));
        }
        STEP(7, 0x2C96C /* slot_alloc */, 8, 0x29F148);
        STEP(8, 0x2C96C /* slot_alloc */, 11, 0x29F088);
        STEP(9, 0x2C96C /* slot_alloc */, 15, 0x29F034);
        STEP(10, 0x2C96C /* slot_alloc */, 36, 0x29F0F8);
        STEP(11, 0x11D3A /* load_sprite_file */, 0x80963, (0x28A1C8 + (uint32_t)(I32(0x29F148)) * 0x58), 0x15DBE8, 0x3DF00, 0x245260);
        U32(0x29EFF0) = RESULT;
        STEP(12, 0x11D3A /* load_sprite_file */, 0x80D19, (0x28A1C8 + (uint32_t)(I32(0x29F088)) * 0x58), U32(0x29EFF0), ((int32_t)(0x19BAE8 - U32(0x29EFF0))), 0x2451A0);
        U32(0x29EFF0) = RESULT;
        STEP(13, 0x11D3A /* load_sprite_file */, 0x80988, (0x28A1C8 + (uint32_t)(I32(0x29F034)) * 0x58), U32(0x29EFF0), ((int32_t)(0x19BAE8 - U32(0x29EFF0))), 0x245200);
        U32(0x29EFF0) = RESULT;
        STEP(14, 0x11D3A /* load_sprite_file */, 0x803E3, (0x28A1C8 + (uint32_t)(I32(0x29F0F8)) * 0x58), U32(0x29EFF0), ((int32_t)(0x19BAE8 - U32(0x29EFF0))), 0x245290);
        U32(0x29EFF0) = RESULT;
        break;
    case 1:
        STEP(15, 0x188BD /* sound_load */, 0x80913, 0x3D, U32(0x29EFD0), ((int32_t)(0x283EB0 - U32(0x29EFD0))));
        U32(0x29EFF0) = RESULT;
        STEP(16, 0x188BD /* sound_load */, 0x809DD, 0x3E, U32(0x29EFF0), ((int32_t)(0x283EB0 - U32(0x29EFF0))));
        U32(0x29EFF0) = RESULT;
        if (((int32_t)(U32(0x29EFF0) - 0x2486B0)) > I32(0x82A6C)) {
            I32(0x82A6C) = ((int32_t)(U32(0x29EFF0) - 0x2486B0));
        }
        STEP(17, 0x2C96C /* slot_alloc */, 8, 0x29F148);
        STEP(18, 0x2C96C /* slot_alloc */, 12, 0x29F110);
        STEP(19, 0x2C96C /* slot_alloc */, 13, 0x29F0DC);
        STEP(20, 0x2C96C /* slot_alloc */, 46, 0x29F020);
        STEP(21, 0x11D3A /* load_sprite_file */, 0x80963, (0x28A1C8 + (uint32_t)(I32(0x29F148)) * 0x58), 0x15DBE8, 0x3DF00, 0x245260);
        U32(0x29EFF0) = RESULT;
        STEP(22, 0x11D3A /* load_sprite_file */, 0x80A84, (0x28A1C8 + (uint32_t)(I32(0x29F110)) * 0x58), U32(0x29EFF0), ((int32_t)(0x19BAE8 - U32(0x29EFF0))), 0x2452C0);
        U32(0x29EFF0) = RESULT;
        STEP(23, 0x11D3A /* load_sprite_file */, 0x80BA2, (0x28A1C8 + (uint32_t)(I32(0x29F0DC)) * 0x58), U32(0x29EFF0), ((int32_t)(0x19BAE8 - U32(0x29EFF0))), 0x245470);
        U32(0x29EFF0) = RESULT;
        STEP(24, 0x11D3A /* load_sprite_file */, 0x80422, (0x28A1C8 + (uint32_t)(I32(0x29F020)) * 0x58), U32(0x29EFF0), ((int32_t)(0x19BAE8 - U32(0x29EFF0))), 0x2451A0);
        U32(0x29EFF0) = RESULT;
        break;
    case 2:
        STEP(25, 0x188BD /* sound_load */, 0x80913, 0x3D, U32(0x29EFD0), ((int32_t)(0x283EB0 - U32(0x29EFD0))));
        U32(0x29EFF0) = RESULT;
        STEP(26, 0x188BD /* sound_load */, 0x809DD, 0x3E, U32(0x29EFF0), ((int32_t)(0x283EB0 - U32(0x29EFF0))));
        U32(0x29EFF0) = RESULT;
        STEP(27, 0x188BD /* sound_load */, 0x80CB9, 0x5F, U32(0x29EFF0), ((int32_t)(0x283EB0 - U32(0x29EFF0))));
        U32(0x29EFF0) = RESULT;
        STEP(28, 0x188BD /* sound_load */, 0x80F25, 0x6F, U32(0x29EFF0), ((int32_t)(0x283EB0 - U32(0x29EFF0))));
        U32(0x29EFF0) = RESULT;
        STEP(29, 0x188BD /* sound_load */, 0x80F2F, 0x70, U32(0x29EFF0), ((int32_t)(0x283EB0 - U32(0x29EFF0))));
        U32(0x29EFF0) = RESULT;
        if (((int32_t)(U32(0x29EFF0) - 0x2486B0)) > I32(0x82A6C)) {
            I32(0x82A6C) = ((int32_t)(U32(0x29EFF0) - 0x2486B0));
        }
        STEP(30, 0x2C96C /* slot_alloc */, 8, 0x29F148);
        STEP(31, 0x2C96C /* slot_alloc */, 13, 0x29F0DC);
        STEP(32, 0x2C96C /* slot_alloc */, 7, 0x29F0B8);
        STEP(33, 0x2C96C /* slot_alloc */, 22, 0x29F028);
        STEP(34, 0x11D3A /* load_sprite_file */, 0x80963, (0x28A1C8 + (uint32_t)(I32(0x29F148)) * 0x58), 0x15DBE8, 0x3DF00, 0x245260);
        U32(0x29EFF0) = RESULT;
        STEP(35, 0x11D3A /* load_sprite_file */, 0x80EF6, (0x28A1C8 + (uint32_t)(I32(0x29F0B8)) * 0x58), U32(0x29EFF0), ((int32_t)(0x19BAE8 - U32(0x29EFF0))), 0x245320);
        U32(0x29EFF0) = RESULT;
        STEP(36, 0x11D3A /* load_sprite_file */, 0x80BA2, (0x28A1C8 + (uint32_t)(I32(0x29F0DC)) * 0x58), U32(0x29EFF0), ((int32_t)(0x19BAE8 - U32(0x29EFF0))), 0x245470);
        U32(0x29EFF0) = RESULT;
        STEP(37, 0x11D3A /* load_sprite_file */, 0x80415, (0x28A1C8 + (uint32_t)(I32(0x29F028)) * 0x58), U32(0x29EFF0), ((int32_t)(0x19BAE8 - U32(0x29EFF0))), 0x2451A0);
        U32(0x29EFF0) = RESULT;
        break;
    case 3:
        STEP(38, 0x188BD /* sound_load */, 0x80913, 0x3D, U32(0x29EFD0), ((int32_t)(0x283EB0 - U32(0x29EFD0))));
        U32(0x29EFF0) = RESULT;
        STEP(39, 0x188BD /* sound_load */, 0x809DD, 0x3E, U32(0x29EFF0), ((int32_t)(0x283EB0 - U32(0x29EFF0))));
        U32(0x29EFF0) = RESULT;
        STEP(40, 0x188BD /* sound_load */, 0x80767, 0x4A, U32(0x29EFF0), ((int32_t)(0x283EB0 - U32(0x29EFF0))));
        U32(0x29EFF0) = RESULT;
        STEP(41, 0x188BD /* sound_load */, 0x809E7, 0x4B, U32(0x29EFF0), ((int32_t)(0x283EB0 - U32(0x29EFF0))));
        U32(0x29EFF0) = RESULT;
        if (((int32_t)(U32(0x29EFF0) - 0x2486B0)) > I32(0x82A6C)) {
            I32(0x82A6C) = ((int32_t)(U32(0x29EFF0) - 0x2486B0));
        }
        STEP(42, 0x2C96C /* slot_alloc */, 8, 0x29F148);
        STEP(43, 0x2C96C /* slot_alloc */, 21, 0x29F17C);
        STEP(44, 0x2C96C /* slot_alloc */, 99, 0x29F144);
        STEP(45, 0x11D3A /* load_sprite_file */, 0x80963, (0x28A1C8 + (uint32_t)(I32(0x29F148)) * 0x58), 0x15DBE8, 0x3DF00, 0x245260);
        U32(0x29EFF0) = RESULT;
        STEP(46, 0x11D3A /* load_sprite_file */, 0x8097D, (0x28A1C8 + (uint32_t)(I32(0x29F17C)) * 0x58), U32(0x29EFF0), ((int32_t)(0x19BAE8 - U32(0x29EFF0))), 0x2451D0);
        U32(0x29EFF0) = RESULT;
        STEP(47, 0x11D3A /* load_sprite_file */, 0x803C9, (0x28A1C8 + (uint32_t)(I32(0x29F144)) * 0x58), U32(0x29EFF0), ((int32_t)(0x19BAE8 - U32(0x29EFF0))), 0x245290);
        U32(0x29EFF0) = RESULT;
        break;
    case 4:
        STEP(48, 0x188BD /* sound_load */, 0x80913, 0x3D, U32(0x29EFD0), ((int32_t)(0x283EB0 - U32(0x29EFD0))));
        U32(0x29EFF0) = RESULT;
        STEP(49, 0x188BD /* sound_load */, 0x809DD, 0x3E, U32(0x29EFF0), ((int32_t)(0x283EB0 - U32(0x29EFF0))));
        U32(0x29EFF0) = RESULT;
        STEP(50, 0x188BD /* sound_load */, 0x80C5E, 0x5C, U32(0x29EFF0), ((int32_t)(0x283EB0 - U32(0x29EFF0))));
        U32(0x29EFF0) = RESULT;
        STEP(51, 0x188BD /* sound_load */, 0x80CA5, 0x5D, U32(0x29EFF0), ((int32_t)(0x283EB0 - U32(0x29EFF0))));
        U32(0x29EFF0) = RESULT;
        STEP(52, 0x188BD /* sound_load */, 0x80CAF, 0x5E, U32(0x29EFF0), ((int32_t)(0x283EB0 - U32(0x29EFF0))));
        U32(0x29EFF0) = RESULT;
        STEP(53, 0x188BD /* sound_load */, 0x80CB9, 0x5F, U32(0x29EFF0), ((int32_t)(0x283EB0 - U32(0x29EFF0))));
        U32(0x29EFF0) = RESULT;
        STEP(54, 0x188BD /* sound_load */, 0x80CC3, 0x60, U32(0x29EFF0), ((int32_t)(0x283EB0 - U32(0x29EFF0))));
        U32(0x29EFF0) = RESULT;
        if (((int32_t)(U32(0x29EFF0) - 0x2486B0)) > I32(0x82A6C)) {
            I32(0x82A6C) = ((int32_t)(U32(0x29EFF0) - 0x2486B0));
        }
        STEP(55, 0x2C96C /* slot_alloc */, 8, 0x29F148);
        STEP(56, 0x2C96C /* slot_alloc */, 11, 0x29F088);
        STEP(57, 0x2C96C /* slot_alloc */, 46, 0x29F0D4);
        STEP(58, 0x2C96C /* slot_alloc */, 12, 0x29F0AC);
        STEP(59, 0x2C96C /* slot_alloc */, 4, 0x29F0A4);
        STEP(60, 0x2C96C /* slot_alloc */, 4, 0x29F0B0);
        STEP(61, 0x2C96C /* slot_alloc */, 5, 0x29F084);
        STEP(62, 0x11D3A /* load_sprite_file */, 0x80963, (0x28A1C8 + (uint32_t)(I32(0x29F148)) * 0x58), 0x15DBE8, 0x3DF00, 0x245260);
        U32(0x29EFF0) = RESULT;
        STEP(63, 0x11D3A /* load_sprite_file */, 0x80D19, (0x28A1C8 + (uint32_t)(I32(0x29F088)) * 0x58), U32(0x29EFF0), ((int32_t)(0x19BAE8 - U32(0x29EFF0))), 0x2451A0);
        U32(0x29EFF0) = RESULT;
        STEP(64, 0x11D3A /* load_sprite_file */, 0x803F0, (0x28A1C8 + (uint32_t)(I32(0x29F0D4)) * 0x58), U32(0x29EFF0), ((int32_t)(0x19BAE8 - U32(0x29EFF0))), 0x2451D0);
        U32(0x29EFF0) = RESULT;
        STEP(65, 0x11D3A /* load_sprite_file */, 0x80E1C, (0x28A1C8 + (uint32_t)(I32(0x29F0AC)) * 0x58), U32(0x29EFF0), ((int32_t)(0x19BAE8 - U32(0x29EFF0))), 0x2452C0);
        U32(0x29EFF0) = RESULT;
        STEP(66, 0x11D3A /* load_sprite_file */, 0x80E28, (0x28A1C8 + (uint32_t)(I32(0x29F0A4)) * 0x58), U32(0x29EFF0), ((int32_t)(0x19BAE8 - U32(0x29EFF0))), 0x2452C0);
        U32(0x29EFF0) = RESULT;
        STEP(67, 0x11D3A /* load_sprite_file */, 0x80E33, (0x28A1C8 + (uint32_t)(I32(0x29F0B0)) * 0x58), U32(0x29EFF0), ((int32_t)(0x19BAE8 - U32(0x29EFF0))), 0x2452C0);
        U32(0x29EFF0) = RESULT;
        STEP(68, 0x11D3A /* load_sprite_file */, 0x80E3E, (0x28A1C8 + (uint32_t)(I32(0x29F084)) * 0x58), U32(0x29EFF0), ((int32_t)(0x19BAE8 - U32(0x29EFF0))), 0x2452F0);
        U32(0x29EFF0) = RESULT;
        break;
    case 5:
        for (v->i = 0x30; v->i < (uint16_t)(0x90); v->i++) {
            U32(0x283EB0 + (uint32_t)(v->i) * 0x8) = 0;
            I32((0x283EB0 + (uint32_t)(v->i) * 0x8) + 0x4) = 0;
        }
        ;
        STEP(69, 0x188BD /* sound_load */, 0x80913, 0x3D, U32(0x29EFD0), ((int32_t)(0x283EB0 - U32(0x29EFD0))));
        U32(0x29EFF0) = RESULT;
        STEP(70, 0x188BD /* sound_load */, 0x809DD, 0x3E, U32(0x29EFF0), ((int32_t)(0x283EB0 - U32(0x29EFF0))));
        U32(0x29EFF0) = RESULT;
        STEP(71, 0x188BD /* sound_load */, 0x80771, 0x31, U32(0x29EFF0), ((int32_t)(0x283EB0 - U32(0x29EFF0))));
        U32(0x29EFF0) = RESULT;
        STEP(72, 0x188BD /* sound_load */, 0x80BD2, 0x56, U32(0x29EFF0), ((int32_t)(0x283EB0 - U32(0x29EFF0))));
        U32(0x29EFF0) = RESULT;
        STEP(73, 0x188BD /* sound_load */, 0x8038F, 0x74, U32(0x29EFF0), ((int32_t)(0x283EB0 - U32(0x29EFF0))));
        U32(0x29EFF0) = RESULT;
        STEP(74, 0x188BD /* sound_load */, 0x805F7, 0x73, U32(0x29EFF0), ((int32_t)(0x283EB0 - U32(0x29EFF0))));
        U32(0x29EFF0) = RESULT;
        if (((int32_t)(U32(0x29EFF0) - 0x2486B0)) > I32(0x82A6C)) {
            I32(0x82A6C) = ((int32_t)(U32(0x29EFF0) - 0x2486B0));
        }
        STEP(75, 0x2C96C /* slot_alloc */, 8, 0x29F148);
        STEP(76, 0x2C96C /* slot_alloc */, 25, 0x29F058);
        STEP(77, 0x11D3A /* load_sprite_file */, 0x80963, (0x28A1C8 + (uint32_t)(I32(0x29F148)) * 0x58), 0x15DBE8, 0x3DF00, 0x245260);
        U32(0x29EFF0) = RESULT;
        STEP(78, 0x11D3A /* load_sprite_file */, 0x810D9, (0x28A1C8 + (uint32_t)(I32(0x29F058)) * 0x58), U32(0x29EFF0), ((int32_t)(0x19BAE8 - U32(0x29EFF0))), 0x2451A0);
        U32(0x29EFF0) = RESULT;
        break;
    }
    I32(0x29EFE8)++;
    if (((int32_t)(U32(0x29EFF0) - 0x15DBE8)) > I32(0x82A9C)) {
        I32(0x82A9C) = ((int32_t)(U32(0x29EFF0) - 0x15DBE8));
    }
    GIVE((int32_t)(0x19BAE8 - U32(0x29EFF0)));
    GIVE(0);
}

struct stage_sigma4_sprites {
    uint16_t i;
};
const uint32_t z_stage_sigma4_sprites = FRAME(stage_sigma4_sprites, 0x0);
void w_stage_sigma4_sprites(uint32_t base)
{
    struct stage_sigma4_sprites *v = (struct stage_sigma4_sprites *)(M + base);

    switch (PLACE(stage_sigma4_sprites)) {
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
    case 12: goto s12;
    case 13: goto s13;
    case 14: goto s14;
    case 15: goto s15;
    case 16: goto s16;
    case 17: goto s17;
    case 18: goto s18;
    case 19: goto s19;
    case 20: goto s20;
    case 21: goto s21;
    case 22: goto s22;
    case 23: goto s23;
    case 24: goto s24;
    }
    STEP0(1, 0x18EAA /* music_stop */);
    STEP(2, 0x18C14 /* music_load */, 0x80647, 0, 0x295F18, 0x5400);
    U32(0x29EFF0) = RESULT;
    STEP(3, 0x18C14 /* music_load */, 0x80739, 1, U32(0x29EFF0), ((int32_t)(0x29B318 - U32(0x29EFF0))));
    U32(0x29EFF0) = RESULT;
    STEP(4, 0x18C14 /* music_load */, 0x81122, 3, U32(0x29EFF0), ((int32_t)(0x29B318 - U32(0x29EFF0))));
    U32(0x29EFF0) = RESULT;
    STEP(5, 0x18C14 /* music_load */, 0x808FD, 2, U32(0x29EFF0), ((int32_t)(0x29B318 - U32(0x29EFF0))));
    U32(0x29EFF0) = RESULT;
    STEP(6, 0x18C14 /* music_load */, 0x8112F, 7, U32(0x29EFF0), ((int32_t)(0x29B318 - U32(0x29EFF0))));
    U32(0x29EFF0) = RESULT;
    STEP(7, 0x18C14 /* music_load */, 0x8113C, 5, U32(0x29EFF0), ((int32_t)(0x29B318 - U32(0x29EFF0))));
    U32(0x29EFF0) = RESULT;
    STEP(8, 0x18C14 /* music_load */, 0x81145, 6, U32(0x29EFF0), ((int32_t)(0x29B318 - U32(0x29EFF0))));
    U32(0x29EFF0) = RESULT;
    for (v->i = 0x30; v->i < (uint16_t)(0x90); v->i++) {
        U32(0x283EB0 + (uint32_t)(v->i) * 0x8) = 0;
        I32((0x283EB0 + (uint32_t)(v->i) * 0x8) + 0x4) = 0;
    }
    ;
    STEP(9, 0x188BD /* sound_load */, 0x81152, 0x75, U32(0x29EFD0), ((int32_t)(0x283EB0 - U32(0x29EFD0))));
    U32(0x29EFF0) = RESULT;
    STEP(10, 0x188BD /* sound_load */, 0x8115C, 0x5E, U32(0x29EFF0), ((int32_t)(0x283EB0 - U32(0x29EFF0))));
    U32(0x29EFF0) = RESULT;
    STEP(11, 0x188BD /* sound_load */, 0x81166, 0x76, U32(0x29EFF0), ((int32_t)(0x283EB0 - U32(0x29EFF0))));
    U32(0x29EFF0) = RESULT;
    STEP(12, 0x188BD /* sound_load */, 0x80A47, 0x4C, U32(0x29EFF0), ((int32_t)(0x283EB0 - U32(0x29EFF0))));
    U32(0x29EFF0) = RESULT;
    STEP(13, 0x188BD /* sound_load */, 0x80BDC, 0x57, U32(0x29EFF0), ((int32_t)(0x283EB0 - U32(0x29EFF0))));
    U32(0x29EFF0) = RESULT;
    STEP(14, 0x188BD /* sound_load */, 0x805F7, 0x73, U32(0x29EFF0), ((int32_t)(0x283EB0 - U32(0x29EFF0))));
    U32(0x29EFF0) = RESULT;
    STEP(15, 0x188BD /* sound_load */, 0x80EEC, 0x6C, U32(0x29EFF0), ((int32_t)(0x283EB0 - U32(0x29EFF0))));
    U32(0x29EFF0) = RESULT;
    STEP(16, 0x188BD /* sound_load */, 0x80385, 0x40, U32(0x29EFF0), ((int32_t)(0x283EB0 - U32(0x29EFF0))));
    U32(0x29EFF0) = RESULT;
    if (((int32_t)(U32(0x29EFF0) - 0x2486B0)) > I32(0x82A6C)) {
        I32(0x82A6C) = ((int32_t)(U32(0x29EFF0) - 0x2486B0));
    }
    I32(0x2B218C) = 0;
    STEP(17, 0x2C96C /* slot_alloc */, 9, 0x29F024);
    STEP(18, 0x2C96C /* slot_alloc */, 35, 0x29F05C);
    STEP(19, 0x2C96C /* slot_alloc */, 19, 0x29F04C);
    STEP(20, 0x2C96C /* slot_alloc */, 48, 0x29F018);
    STEP(21, 0x11D3A /* load_sprite_file */, 0x81170, (0x28A1C8 + (uint32_t)(I32(0x29F024)) * 0x58), 0x15DBE8, 0x3DF00, 0x2451A0);
    U32(0x29EFF0) = RESULT;
    STEP(22, 0x11D3A /* load_sprite_file */, 0x81179, (0x28A1C8 + (uint32_t)(I32(0x29F05C)) * 0x58), U32(0x29EFF0), ((int32_t)(0x19BAE8 - U32(0x29EFF0))), 0x2451D0);
    U32(0x29EFF0) = RESULT;
    STEP(23, 0x11D3A /* load_sprite_file */, 0x81181, (0x28A1C8 + (uint32_t)(I32(0x29F04C)) * 0x58), U32(0x29EFF0), ((int32_t)(0x19BAE8 - U32(0x29EFF0))), 0x245230);
    U32(0x29EFF0) = RESULT;
    STEP(24, 0x11D3A /* load_sprite_file */, 0x8118B, (0x28A1C8 + (uint32_t)(I32(0x29F018)) * 0x58), U32(0x29EFF0), ((int32_t)(0x19BAE8 - U32(0x29EFF0))), 0x2452C0);
    U32(0x29EFF0) = RESULT;
    if (((int32_t)(U32(0x29EFF0) - 0x15DBE8)) > I32(0x82A9C)) {
        I32(0x82A9C) = ((int32_t)(U32(0x29EFF0) - 0x15DBE8));
    }
    GIVE((int32_t)(0x19BAE8 - U32(0x29EFF0)));
    GIVE(0);
}

struct load_common_assets {
    int32_t none;
};
const uint32_t z_load_common_assets = FRAME(load_common_assets, 0x0);
void w_load_common_assets(uint32_t base)
{
    struct load_common_assets *v = (struct load_common_assets *)(M + base);

    switch (PLACE(load_common_assets)) {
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
    case 12: goto s12;
    case 13: goto s13;
    case 14: goto s14;
    case 15: goto s15;
    case 16: goto s16;
    case 17: goto s17;
    case 18: goto s18;
    case 19: goto s19;
    case 20: goto s20;
    case 21: goto s21;
    case 22: goto s22;
    case 23: goto s23;
    case 24: goto s24;
    case 25: goto s25;
    case 26: goto s26;
    case 27: goto s27;
    }
    STEP(1, 0x11D3A /* load_sprite_file */, 0x81197, 0x292450, 0x19BAE8, 0x1F400, 0x245110);
    U32(0x29EFF0) = RESULT;
    STEP(2, 0x11D3A /* load_sprite_file */, 0x811A4, 0x288370, U32(0x29EFF0), ((int32_t)(0x1BAEE8 - U32(0x29EFF0))), 0x245110);
    U32(0x29EFF0) = RESULT;
    STEP(3, 0x11D3A /* load_sprite_file */, 0x811B0, 0x293E18, U32(0x29EFF0), ((int32_t)(0x1BAEE8 - U32(0x29EFF0))), 0x246670);
    U32(0x29EFF0) = RESULT;
    U32(0x29EFCC) = U32(0x29EFF0);
    STEP(4, 0x188BD /* sound_load */, 0x811B9, 1, 0x2486B0, 0x3B800);
    U32(0x29EFF0) = RESULT;
    STEP(5, 0x188BD /* sound_load */, 0x811C3, 0x02, U32(0x29EFF0), ((int32_t)(0x283EB0 - U32(0x29EFF0))));
    U32(0x29EFF0) = RESULT;
    STEP(6, 0x188BD /* sound_load */, 0x811CD, 0x14, U32(0x29EFF0), ((int32_t)(0x283EB0 - U32(0x29EFF0))));
    U32(0x29EFF0) = RESULT;
    STEP(7, 0x188BD /* sound_load */, 0x811D7, 0x15, U32(0x29EFF0), ((int32_t)(0x283EB0 - U32(0x29EFF0))));
    U32(0x29EFF0) = RESULT;
    STEP(8, 0x188BD /* sound_load */, 0x811E2, 0x29, U32(0x29EFF0), ((int32_t)(0x283EB0 - U32(0x29EFF0))));
    U32(0x29EFF0) = RESULT;
    STEP(9, 0x188BD /* sound_load */, 0x811EC, 0x16, U32(0x29EFF0), ((int32_t)(0x283EB0 - U32(0x29EFF0))));
    U32(0x29EFF0) = RESULT;
    STEP(10, 0x188BD /* sound_load */, 0x811F6, 0x17, U32(0x29EFF0), ((int32_t)(0x283EB0 - U32(0x29EFF0))));
    U32(0x29EFF0) = RESULT;
    STEP(11, 0x188BD /* sound_load */, 0x81200, 0x18, U32(0x29EFF0), ((int32_t)(0x283EB0 - U32(0x29EFF0))));
    U32(0x29EFF0) = RESULT;
    STEP(12, 0x188BD /* sound_load */, 0x8120A, 0x19, U32(0x29EFF0), ((int32_t)(0x283EB0 - U32(0x29EFF0))));
    U32(0x29EFF0) = RESULT;
    STEP(13, 0x188BD /* sound_load */, 0x81214, 0x1A, U32(0x29EFF0), ((int32_t)(0x283EB0 - U32(0x29EFF0))));
    U32(0x29EFF0) = RESULT;
    STEP(14, 0x188BD /* sound_load */, 0x8121E, 0x1B, U32(0x29EFF0), ((int32_t)(0x283EB0 - U32(0x29EFF0))));
    U32(0x29EFF0) = RESULT;
    STEP(15, 0x188BD /* sound_load */, 0x81228, 0x1C, U32(0x29EFF0), ((int32_t)(0x283EB0 - U32(0x29EFF0))));
    U32(0x29EFF0) = RESULT;
    STEP(16, 0x188BD /* sound_load */, 0x81232, 0x1D, U32(0x29EFF0), ((int32_t)(0x283EB0 - U32(0x29EFF0))));
    U32(0x29EFF0) = RESULT;
    STEP(17, 0x188BD /* sound_load */, 0x8123C, 0x1E, U32(0x29EFF0), ((int32_t)(0x283EB0 - U32(0x29EFF0))));
    U32(0x29EFF0) = RESULT;
    STEP(18, 0x188BD /* sound_load */, 0x81246, 0x1F, U32(0x29EFF0), ((int32_t)(0x283EB0 - U32(0x29EFF0))));
    U32(0x29EFF0) = RESULT;
    STEP(19, 0x188BD /* sound_load */, 0x81250, 0x20, U32(0x29EFF0), ((int32_t)(0x283EB0 - U32(0x29EFF0))));
    U32(0x29EFF0) = RESULT;
    STEP(20, 0x188BD /* sound_load */, 0x8125A, 0x21, U32(0x29EFF0), ((int32_t)(0x283EB0 - U32(0x29EFF0))));
    U32(0x29EFF0) = RESULT;
    STEP(21, 0x188BD /* sound_load */, 0x81264, 0x22, U32(0x29EFF0), ((int32_t)(0x283EB0 - U32(0x29EFF0))));
    U32(0x29EFF0) = RESULT;
    STEP(22, 0x188BD /* sound_load */, 0x8126E, 0x23, U32(0x29EFF0), ((int32_t)(0x283EB0 - U32(0x29EFF0))));
    U32(0x29EFF0) = RESULT;
    STEP(23, 0x188BD /* sound_load */, 0x81278, 0x24, U32(0x29EFF0), ((int32_t)(0x283EB0 - U32(0x29EFF0))));
    U32(0x29EFF0) = RESULT;
    STEP(24, 0x188BD /* sound_load */, 0x81282, 0x25, U32(0x29EFF0), ((int32_t)(0x283EB0 - U32(0x29EFF0))));
    U32(0x29EFF0) = RESULT;
    STEP(25, 0x188BD /* sound_load */, 0x8128C, 0x26, U32(0x29EFF0), ((int32_t)(0x283EB0 - U32(0x29EFF0))));
    U32(0x29EFF0) = RESULT;
    STEP(26, 0x188BD /* sound_load */, 0x81296, 0x27, U32(0x29EFF0), ((int32_t)(0x283EB0 - U32(0x29EFF0))));
    U32(0x29EFF0) = RESULT;
    STEP(27, 0x188BD /* sound_load */, 0x80F88, 0x28, U32(0x29EFF0), ((int32_t)(0x283EB0 - U32(0x29EFF0))));
    U32(0x29EFF0) = RESULT;
    U32(0x29EFD0) = U32(0x29EFF0);
    GIVE(0);
}

struct weapon_load {
    int32_t id;
};
const uint32_t z_weapon_load = FRAME(weapon_load, 0x0);
void w_weapon_load(uint32_t base)
{
    struct weapon_load *v = (struct weapon_load *)(M + base);

    switch (PLACE(weapon_load)) {
    case 1: goto s1;
    case 2: goto s2;
    }
    v->id = (int32_t)ARG(weapon_load, 0);
    if (((v->id >= 0) && (v->id < 9)) && U8(0x9279C + (uint32_t)(v->id) * 0x25)) {
        STEP(1, 0x11D3A /* load_sprite_file */, 0x9279C + (uint32_t)(v->id) * 0x25, 0x289868, U32(0x29EFCC), ((int32_t)(0x1BAEE8 - U32(0x29EFCC))), 0x245110 + (uint32_t)(I32((0x9279C + (uint32_t)(v->id) * 0x25) + 0x21)) * 0x30);
        U32(0x29EFF0) = RESULT;
        if (((int32_t)(U32(0x29EFF0) - 0x19BAE8)) > I32(0x82A98)) {
            I32(0x82A98) = ((int32_t)(U32(0x29EFF0) - 0x19BAE8));
        }
    }
    STEP(2, 0x3330D /* weapon_sounds_load */, v->id);
    GIVE(0);
}

struct weapon_sounds_load {
    int32_t id;
    int32_t i;
};
const uint32_t z_weapon_sounds_load = FRAME(weapon_sounds_load, 0x0);
void w_weapon_sounds_load(uint32_t base)
{
    struct weapon_sounds_load *v = (struct weapon_sounds_load *)(M + base);

    switch (PLACE(weapon_sounds_load)) {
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
    v->id = (int32_t)ARG(weapon_sounds_load, 0);
    for (v->i = 3; v->i < 19; v->i++) {
        U32(0x283EB0 + (uint32_t)(v->i) * 0x8) = 0;
        I32((0x283EB0 + (uint32_t)(v->i) * 0x8) + 0x4) = 0;
    }
    ;
    switch (v->id) {
    case 0:
        STEP(1, 0x188BD /* sound_load */, 0x812A0, 3, 0x284330, 0x4000);
        U32(0x29EFF0) = RESULT;
        STEP(2, 0x188BD /* sound_load */, 0x812AA, 4, U32(0x29EFF0), ((int32_t)(0x288330 - U32(0x29EFF0))));
        U32(0x29EFF0) = RESULT;
        break;
    case 1:
        STEP(3, 0x188BD /* sound_load */, 0x812B4, 5, 0x284330, 0x4000);
        U32(0x29EFF0) = RESULT;
        break;
    case 2:
        STEP(4, 0x188BD /* sound_load */, 0x812BE, 13, 0x284330, 0x4000);
        U32(0x29EFF0) = RESULT;
        break;
    case 3:
        STEP(5, 0x188BD /* sound_load */, 0x812C8, 6, 0x284330, 0x4000);
        U32(0x29EFF0) = RESULT;
        STEP(6, 0x188BD /* sound_load */, 0x812D2, 7, U32(0x29EFF0), ((int32_t)(0x288330 - U32(0x29EFF0))));
        U32(0x29EFF0) = RESULT;
        STEP(7, 0x188BD /* sound_load */, 0x812DC, 8, U32(0x29EFF0), ((int32_t)(0x288330 - U32(0x29EFF0))));
        U32(0x29EFF0) = RESULT;
        break;
    case 4:
        STEP(8, 0x188BD /* sound_load */, 0x812E6, 9, 0x284330, 0x4000);
        U32(0x29EFF0) = RESULT;
        break;
    case 5:
        STEP(9, 0x188BD /* sound_load */, 0x812F0, 10, 0x284330, 0x4000);
        U32(0x29EFF0) = RESULT;
        break;
    case 6:
        STEP(10, 0x188BD /* sound_load */, 0x812FA, 12, 0x284330, 0x4000);
        U32(0x29EFF0) = RESULT;
        break;
    case 7:
        STEP(11, 0x188BD /* sound_load */, 0x81304, 11, 0x284330, 0x4000);
        U32(0x29EFF0) = RESULT;
        break;
    case 8:
        U32(0x29EFF0) = 0x284330;
        break;
    }
    if (((int32_t)(U32(0x29EFF0) - 0x284330)) > I32(0x82A70)) {
        I32(0x82A70) = ((int32_t)(U32(0x29EFF0) - 0x284330));
    }
    GIVE(0);
}

struct talk_sounds_load {
    int32_t i;
};
const uint32_t z_talk_sounds_load = FRAME(talk_sounds_load, 0x0);
void w_talk_sounds_load(uint32_t base)
{
    struct talk_sounds_load *v = (struct talk_sounds_load *)(M + base);

    switch (PLACE(talk_sounds_load)) {
    case 1: goto s1;
    case 2: goto s2;
    }
    for (v->i = 3; v->i < 19; v->i++) {
        U32(0x283EB0 + (uint32_t)(v->i) * 0x8) = 0;
        I32((0x283EB0 + (uint32_t)(v->i) * 0x8) + 0x4) = 0;
    }
    ;
    STEP(1, 0x188BD /* sound_load */, 0x812D2, 14, 0x284330, 0x4000);
    U32(0x29EFF0) = RESULT;
    STEP(2, 0x188BD /* sound_load */, 0x802F5, 16, U32(0x29EFF0), ((int32_t)(0x288330 - U32(0x29EFF0))));
    U32(0x29EFF0) = RESULT;
    if (((int32_t)(U32(0x29EFF0) - 0x284330)) > I32(0x82A70)) {
        I32(0x82A70) = ((int32_t)(U32(0x29EFF0) - 0x284330));
    }
    GIVE(0);
}

struct win_sound_load {
    int32_t i;
};
const uint32_t z_win_sound_load = FRAME(win_sound_load, 0x0);
void w_win_sound_load(uint32_t base)
{
    struct win_sound_load *v = (struct win_sound_load *)(M + base);

    switch (PLACE(win_sound_load)) {
    case 1: goto s1;
    }
    for (v->i = 3; v->i < 19; v->i++) {
        U32(0x283EB0 + (uint32_t)(v->i) * 0x8) = 0;
        I32((0x283EB0 + (uint32_t)(v->i) * 0x8) + 0x4) = 0;
    }
    ;
    STEP(1, 0x188BD /* sound_load */, 0x802D7, 15, 0x284330, 0x4000);
    U32(0x29EFF0) = RESULT;
    if (((int32_t)(U32(0x29EFF0) - 0x284330)) > I32(0x82A70)) {
        I32(0x82A70) = ((int32_t)(U32(0x29EFF0) - 0x284330));
    }
    GIVE(0);
}

struct save_sounds_load {
    int32_t i;
};
const uint32_t z_save_sounds_load = FRAME(save_sounds_load, 0x0);
void w_save_sounds_load(uint32_t base)
{
    struct save_sounds_load *v = (struct save_sounds_load *)(M + base);

    switch (PLACE(save_sounds_load)) {
    case 1: goto s1;
    case 2: goto s2;
    case 3: goto s3;
    }
    for (v->i = 3; v->i < 19; v->i++) {
        U32(0x283EB0 + (uint32_t)(v->i) * 0x8) = 0;
        I32((0x283EB0 + (uint32_t)(v->i) * 0x8) + 0x4) = 0;
    }
    ;
    STEP(1, 0x188BD /* sound_load */, 0x802D7, 15, 0x284330, 0x4000);
    U32(0x29EFF0) = RESULT;
    STEP(2, 0x188BD /* sound_load */, 0x802E1, 17, U32(0x29EFF0), ((int32_t)(0x288330 - U32(0x29EFF0))));
    U32(0x29EFF0) = RESULT;
    STEP(3, 0x188BD /* sound_load */, 0x802FF, 19, U32(0x29EFF0), ((int32_t)(0x288330 - U32(0x29EFF0))));
    U32(0x29EFF0) = RESULT;
    if (((int32_t)(U32(0x29EFF0) - 0x284330)) > I32(0x82A70)) {
        I32(0x82A70) = ((int32_t)(U32(0x29EFF0) - 0x284330));
    }
    GIVE(0);
}

struct status_sounds_load {
    int32_t i;
};
const uint32_t z_status_sounds_load = FRAME(status_sounds_load, 0x0);
void w_status_sounds_load(uint32_t base)
{
    struct status_sounds_load *v = (struct status_sounds_load *)(M + base);

    switch (PLACE(status_sounds_load)) {
    case 1: goto s1;
    case 2: goto s2;
    case 3: goto s3;
    }
    for (v->i = 3; v->i < 19; v->i++) {
        U32(0x283EB0 + (uint32_t)(v->i) * 0x8) = 0;
        I32((0x283EB0 + (uint32_t)(v->i) * 0x8) + 0x4) = 0;
    }
    ;
    STEP(1, 0x188BD /* sound_load */, 0x802D7, 15, 0x284330, 0x4000);
    U32(0x29EFF0) = RESULT;
    STEP(2, 0x188BD /* sound_load */, 0x802E1, 17, U32(0x29EFF0), ((int32_t)(0x288330 - U32(0x29EFF0))));
    U32(0x29EFF0) = RESULT;
    STEP(3, 0x188BD /* sound_load */, 0x802EB, 18, U32(0x29EFF0), ((int32_t)(0x288330 - U32(0x29EFF0))));
    U32(0x29EFF0) = RESULT;
    if (((int32_t)(U32(0x29EFF0) - 0x284330)) > I32(0x82A70)) {
        I32(0x82A70) = ((int32_t)(U32(0x29EFF0) - 0x284330));
    }
    GIVE(0);
}
