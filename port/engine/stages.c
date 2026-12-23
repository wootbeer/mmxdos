/* Made by tools/port_c.py from match/stages.c, which has the comments: not to be edited. */
#include "engine.h"

uint32_t e_stage_intro_maps(void)
{
    uint16_t i = 0;
    e_load_stage_blocks(0x806F6, 0, 0x80, 0x245A10);
    e_load_stage_map(0x80701, 0, 0x80);
    e_load_stage_blocks(0x8070C, 1, 1, 0x245710);
    e_load_stage_map(0x80717, 1, 0);
    I32(0x2B2188) = I32(0x137702);
    I32(0x2B2190) = I32(0x137706);
    ({ int32_t t1 = (int32_t)CALL(0x34A0F /* scs_objects */, 0x29F266, 0x82E8E, 0x83082); I32(0x29F00C) = t1; });
    if (I32(0x29F00C) >= 350) {
        CALL0(0x2C944 /* too_many_sprites */);
    } else {
        if (I32(0x29F00C) > I32(0x82A8C)) {
            I32(0x82A8C) = I32(0x29F00C);
        }
    }
    CALL(0x11E89 /* copy_layer */, 2, 1);
    e_load_stage_map(0x80722, 2, 0);
    I16(0x82AE4) = 1;
    for (i = 0; i < (uint16_t)(8); i++) {
        CALL(0x12BB4 /* palette_set_band */, (i + 32), (int32_t)(i), 2);
    }
    I32(0x137702) = I32(0x2B2188);
    I32(0x137706) = I32(0x2B2190);
    return 0;
}

uint32_t e_stage_octopus_maps(void)
{
    uint16_t i = 0;
    e_load_stage_blocks(0x808BC, 0, 0x80, 0x245A10);
    e_load_stage_map(0x808C7, 0, 0x80);
    e_load_stage_blocks(0x808D2, 1, 1, 0x245710);
    e_load_stage_map(0x808DD, 1, 0);
    I32(0x2B2188) = I32(0x137702);
    I32(0x2B2190) = I32(0x137706);
    ({ int32_t t1 = (int32_t)CALL(0x34A0F /* scs_objects */, 0x29F266, 0x82E8E, 0x83082); I32(0x29F00C) = t1; });
    if (I32(0x29F00C) >= 350) {
        CALL0(0x2C944 /* too_many_sprites */);
    } else {
        if (I32(0x29F00C) > I32(0x82A8C)) {
            I32(0x82A8C) = I32(0x29F00C);
        }
    }
    CALL(0x11E89 /* copy_layer */, 2, 1);
    e_load_stage_map(0x808E8, 2, 0);
    I16(0x82AE4) = 1;
    I32((U32(0x1D98D4)) + 0x1C) = 0x1c00;
    for (i = 0; i < (uint16_t)(8); i++) {
        CALL(0x12BB4 /* palette_set_band */, (i + 32), (int32_t)(i), 2);
    }
    I32(0x137702) = I32(0x2B2188);
    I32(0x137706) = I32(0x2B2190);
    return 0;
}

uint32_t e_stage_penguin_maps(void)
{
    uint16_t i = 0;
    e_load_stage_blocks(0x809FE, 0, 0x80, 0x245A10);
    e_load_stage_map(0x80A09, 0, 0x80);
    e_load_stage_blocks(0x80A14, 1, 1, 0x245710);
    e_load_stage_map(0x80A1F, 1, 0);
    I32(0x2B2188) = I32(0x137702);
    I32(0x2B2190) = I32(0x137706);
    ({ int32_t t1 = (int32_t)CALL(0x34A0F /* scs_objects */, 0x29F266, 0x82E8E, 0x83082); I32(0x29F00C) = t1; });
    if (I32(0x29F00C) >= 350) {
        CALL0(0x2C944 /* too_many_sprites */);
    } else {
        if (I32(0x29F00C) > I32(0x82A8C)) {
            I32(0x82A8C) = I32(0x29F00C);
        }
    }
    CALL(0x11E89 /* copy_layer */, 2, 1);
    e_load_stage_map(0x80A2A, 2, 0);
    I16(0x82AE4) = 1;
    I32((U32(0x1D98D4)) + 0x1C) = 0x1d00;
    for (i = 0; i < (uint16_t)(8); i++) {
        CALL(0x12BB4 /* palette_set_band */, (i + 32), (int32_t)(i), 2);
    }
    I32(0x137702) = I32(0x2B2188);
    I32(0x137706) = I32(0x2B2190);
    return 0;
}

uint32_t e_stage_armadillo_maps(void)
{
    uint16_t i = 0;
    e_load_stage_blocks(0x80B16, 0, 0x80, 0x245A10);
    e_load_stage_map(0x80B21, 0, 0x80);
    e_load_stage_blocks(0x80B2D, 1, 1, 0x245710);
    e_load_stage_map(0x80B38, 1, 0);
    I32(0x2B2188) = I32(0x137702);
    I32(0x2B2190) = I32(0x137706);
    ({ int32_t t1 = (int32_t)CALL(0x34A0F /* scs_objects */, 0x29F266, 0x82E8E, 0x83082); I32(0x29F00C) = t1; });
    if (I32(0x29F00C) >= 350) {
        CALL0(0x2C944 /* too_many_sprites */);
    } else {
        if (I32(0x29F00C) > I32(0x82A8C)) {
            I32(0x82A8C) = I32(0x29F00C);
        }
    }
    CALL(0x11E89 /* copy_layer */, 2, 1);
    e_load_stage_map(0x80B44, 2, 0);
    I16(0x82AE4) = 1;
    I32((U32(0x1D98D4)) + 0x1C) = 0x3100;
    for (i = 0; i < (uint16_t)(8); i++) {
        CALL(0x12BB4 /* palette_set_band */, (i + 32), (int32_t)(i), 2);
    }
    I32(0x137702) = I32(0x2B2188);
    I32(0x137706) = I32(0x2B2190);
    return 0;
}

uint32_t e_stage_mammoth_maps(void)
{
    uint16_t i = 0;
    e_load_stage_blocks(0x80BF3, 0, 0x80, 0x245A10);
    e_load_stage_map(0x80BFE, 0, 0x80);
    e_load_stage_blocks(0x80C09, 1, 1, 0x245710);
    e_load_stage_map(0x80C14, 1, 0);
    I32(0x2B2188) = I32(0x137702);
    I32(0x2B2190) = I32(0x137706);
    ({ int32_t t1 = (int32_t)CALL(0x34A0F /* scs_objects */, 0x29F266, 0x82E8E, 0x83082); I32(0x29F00C) = t1; });
    if (I32(0x29F00C) >= 350) {
        CALL0(0x2C944 /* too_many_sprites */);
    } else {
        if (I32(0x29F00C) > I32(0x82A8C)) {
            I32(0x82A8C) = I32(0x29F00C);
        }
    }
    CALL(0x11E89 /* copy_layer */, 2, 1);
    e_load_stage_map(0x80C1F, 2, 0);
    I16(0x82AE4) = 1;
    I32((U32(0x1D98D4)) + 0x1C) = 0x1d00;
    for (i = 0; i < (uint16_t)(8); i++) {
        CALL(0x12BB4 /* palette_set_band */, (i + 32), (int32_t)(i), 2);
    }
    I32(0x137702) = I32(0x2B2188);
    I32(0x137706) = I32(0x2B2190);
    if (I32(0x29F1C8) & 4) {
        CALL(0x22A56 /* map_copy_area */, 0, 0x300, 0x10, 0x10, 0, 0x200, 1);
    }
    return 0;
}

uint32_t e_stage_eagle_maps(void)
{
    uint16_t i = 0;
    e_load_stage_blocks(0x80CDA, 0, 0x80, 0x245A10);
    e_load_stage_map(0x80CE5, 0, 0x80);
    e_load_stage_blocks(0x80CF0, 1, 1, 0x245710);
    e_load_stage_map(0x80CFB, 1, 0);
    I32(0x2B2188) = I32(0x137702);
    I32(0x2B2190) = I32(0x137706);
    ({ int32_t t1 = (int32_t)CALL(0x34A0F /* scs_objects */, 0x29F266, 0x82E8E, 0x83082); I32(0x29F00C) = t1; });
    if (I32(0x29F00C) >= 350) {
        CALL0(0x2C944 /* too_many_sprites */);
    } else {
        if (I32(0x29F00C) > I32(0x82A8C)) {
            I32(0x82A8C) = I32(0x29F00C);
        }
    }
    CALL(0x11E89 /* copy_layer */, 2, 1);
    e_load_stage_map(0x80D06, 2, 0);
    I16(0x82AE4) = 1;
    I32((U32(0x1D98D4)) + 0x1C) = 0x1900;
    for (i = 0; i < (uint16_t)(8); i++) {
        CALL(0x12BB4 /* palette_set_band */, (i + 32), (int32_t)(i), 2);
    }
    I32(0x137702) = I32(0x2B2188);
    I32(0x137706) = I32(0x2B2190);
    return 0;
}

uint32_t e_stage_kuwanger_maps(void)
{
    uint16_t i = 0;
    e_load_stage_blocks(0x80DA4, 0, 0x80, 0x245A10);
    e_load_stage_map(0x80DAF, 0, 0x80);
    e_load_stage_blocks(0x80DBA, 1, 1, 0x245710);
    e_load_stage_map(0x80DC5, 1, 0);
    I32(0x2B2188) = I32(0x137702);
    I32(0x2B2190) = I32(0x137706);
    ({ int32_t t1 = (int32_t)CALL(0x34A0F /* scs_objects */, 0x29F266, 0x82E8E, 0x83082); I32(0x29F00C) = t1; });
    if (I32(0x29F00C) >= 350) {
        CALL0(0x2C944 /* too_many_sprites */);
    } else {
        if (I32(0x29F00C) > I32(0x82A8C)) {
            I32(0x82A8C) = I32(0x29F00C);
        }
    }
    CALL(0x11E89 /* copy_layer */, 2, 1);
    e_load_stage_map(0x80DD0, 2, 0);
    I16(0x82AE4) = 1;
    for (i = 0; i < (uint16_t)(8); i++) {
        CALL(0x12BB4 /* palette_set_band */, (i + 32), (int32_t)(i), 2);
    }
    I32(0x137702) = I32(0x2B2188);
    I32(0x137706) = I32(0x2B2190);
    return 0;
}

uint32_t e_stage_mandrill_maps(void)
{
    uint16_t i = 0;
    e_load_stage_blocks(0x80EA1, 0, 0x80, 0x245A10);
    e_load_stage_map(0x80EAC, 0, 0x80);
    e_load_stage_blocks(0x80EB7, 1, 1, 0x245710);
    e_load_stage_map(0x80EC2, 1, 0);
    I32(0x2B2188) = I32(0x137702);
    I32(0x2B2190) = I32(0x137706);
    ({ int32_t t1 = (int32_t)CALL(0x34A0F /* scs_objects */, 0x29F266, 0x82E8E, 0x83082); I32(0x29F00C) = t1; });
    if (I32(0x29F00C) >= 350) {
        CALL0(0x2C944 /* too_many_sprites */);
    } else {
        if (I32(0x29F00C) > I32(0x82A8C)) {
            I32(0x82A8C) = I32(0x29F00C);
        }
    }
    CALL(0x11E89 /* copy_layer */, 2, 1);
    e_load_stage_map(0x80ECD, 2, 0);
    I16(0x82AE4) = 1;
    I32((U32(0x1D98D4)) + 0x1C) = 0x1c40;
    for (i = 0; i < (uint16_t)(8); i++) {
        CALL(0x12BB4 /* palette_set_band */, (i + 32), (int32_t)(i), 2);
    }
    if (I32(0x29F1C8) & 0x20) {
        CALL(0x22A56 /* map_copy_area */, 0, 0x200, 0x10, 0x10, 0, 0x100, 1);
    }
    I32(0x137702) = I32(0x2B2188);
    I32(0x137706) = I32(0x2B2190);
    return 0;
}

uint32_t e_stage_chameleon_maps(void)
{
    uint16_t i = 0;
    e_load_stage_blocks(0x80F46, 0, 0x80, 0x245A10);
    e_load_stage_map(0x80F51, 0, 0x80);
    e_load_stage_blocks(0x80F5C, 1, 1, 0x245710);
    e_load_stage_map(0x80F67, 1, 0);
    I32(0x2B2188) = I32(0x137702);
    I32(0x2B2190) = I32(0x137706);
    I32((U32(0x1D98D4)) + 0x1C) = 0x1e00;
    ({ int32_t t1 = (int32_t)CALL(0x34A0F /* scs_objects */, 0x29F266, 0x82E8E, 0x83082); I32(0x29F00C) = t1; });
    if (I32(0x29F00C) >= 350) {
        CALL0(0x2C944 /* too_many_sprites */);
    } else {
        if (I32(0x29F00C) > I32(0x82A8C)) {
            I32(0x82A8C) = I32(0x29F00C);
        }
    }
    CALL(0x11E89 /* copy_layer */, 2, 1);
    e_load_stage_map(0x80F72, 2, 0);
    I16(0x82AE4) = 1;
    for (i = 0; i < (uint16_t)(8); i++) {
        CALL(0x12BB4 /* palette_set_band */, (i + 32), (int32_t)(i), 2);
    }
    if (I32(0x29F1C8) & 2) {
        CALL(0x22A56 /* map_copy_area */, 0x110, 0x200, 8, 3, 0x110, 0x1b0, 1);
        CALL(0x22A56 /* map_copy_area */, 0x110, 0x200, 8, 3, 0x110, 0x1b0, 2);
        CALL(0x22A56 /* map_copy_area */, 0x250, 0x200, 0xc, 3, 0x250, 0x1a0, 1);
        CALL(0x22A56 /* map_copy_area */, 0x250, 0x200, 0xc, 3, 0x250, 0x1a0, 2);
        CALL(0x22A56 /* map_copy_area */, 0x350, 0x200, 0xa, 3, 0x410, 0x1a0, 1);
        CALL(0x22A56 /* map_copy_area */, 0x350, 0x200, 0xa, 3, 0x410, 0x1a0, 2);
        CALL(0x22A56 /* map_copy_area */, 0x800, 0x230, 0x30, 0xd, 0x400, 0x230, 1);
        CALL(0x22A56 /* map_copy_area */, 0x800, 0x230, 0x38, 0xd, 0x400, 0x230, 2);
    }
    I32(0x137702) = I32(0x2B2188);
    I32(0x137706) = I32(0x2B2190);
    return 0;
}

uint32_t e_stage_sigma1_maps(void)
{
    uint16_t i = 0;
    e_load_stage_blocks(0x80FE4, 0, 0x80, 0x245A10);
    e_load_stage_map(0x80FEF, 0, 0x80);
    e_load_stage_blocks(0x80FFA, 1, 1, 0x245710);
    e_load_stage_map(0x81005, 1, 0);
    I32(0x2B2188) = I32(0x137702);
    I32(0x2B2190) = I32(0x137706);
    I32((U32(0x1D98D4)) + 0x1C) = 0x1540;
    ({ int32_t t1 = (int32_t)CALL(0x34A0F /* scs_objects */, 0x29F266, 0x82E8E, 0x83082); I32(0x29F00C) = t1; });
    if (I32(0x29F00C) >= 350) {
        CALL0(0x2C944 /* too_many_sprites */);
    } else {
        if (I32(0x29F00C) > I32(0x82A8C)) {
            I32(0x82A8C) = I32(0x29F00C);
        }
    }
    CALL(0x11E89 /* copy_layer */, 2, 1);
    e_load_stage_map(0x81010, 2, 0);
    I16(0x82AE4) = 1;
    for (i = 0; i < (uint16_t)(8); i++) {
        CALL(0x12BB4 /* palette_set_band */, (i + 32), (int32_t)(i), 2);
    }
    I32(0x137702) = I32(0x2B2188);
    I32(0x137706) = I32(0x2B2190);
    return 0;
}

uint32_t e_stage_sigma2_maps(void)
{
    uint16_t i = 0;
    e_load_stage_blocks(0x81043, 0, 0x80, 0x245A10);
    e_load_stage_map(0x8104E, 0, 0x80);
    e_load_stage_blocks(0x81059, 1, 1, 0x245710);
    e_load_stage_map(0x81064, 1, 0);
    I32(0x2B2188) = I32(0x137702);
    I32(0x2B2190) = I32(0x137706);
    I32((U32(0x1D98D4)) + 0x1C) = 0x1340;
    ({ int32_t t1 = (int32_t)CALL(0x34A0F /* scs_objects */, 0x29F266, 0x82E8E, 0x83082); I32(0x29F00C) = t1; });
    if (I32(0x29F00C) >= 350) {
        CALL0(0x2C944 /* too_many_sprites */);
    } else {
        if (I32(0x29F00C) > I32(0x82A8C)) {
            I32(0x82A8C) = I32(0x29F00C);
        }
    }
    CALL(0x11E89 /* copy_layer */, 2, 1);
    e_load_stage_map(0x8106F, 2, 0);
    I16(0x82AE4) = 1;
    for (i = 0; i < (uint16_t)(8); i++) {
        CALL(0x12BB4 /* palette_set_band */, (i + 32), (int32_t)(i), 2);
    }
    I32(0x137702) = I32(0x2B2188);
    I32(0x137706) = I32(0x2B2190);
    return 0;
}

uint32_t e_stage_sigma3_maps(void)
{
    uint16_t i = 0;
    e_load_stage_blocks(0x8108F, 0, 0x80, 0x245A10);
    e_load_stage_map(0x8109A, 0, 0x80);
    e_load_stage_blocks(0x810A5, 1, 1, 0x245710);
    e_load_stage_map(0x810B0, 1, 0);
    I32(0x2B2188) = I32(0x137702);
    I32(0x2B2190) = I32(0x137706);
    I32((U32(0x1D98D4)) + 0x1C) = 0x1280;
    ({ int32_t t1 = (int32_t)CALL(0x34A0F /* scs_objects */, 0x29F266, 0x82E8E, 0x83082); I32(0x29F00C) = t1; });
    if (I32(0x29F00C) >= 350) {
        CALL0(0x2C944 /* too_many_sprites */);
    } else {
        if (I32(0x29F00C) > I32(0x82A8C)) {
            I32(0x82A8C) = I32(0x29F00C);
        }
    }
    CALL(0x11E89 /* copy_layer */, 2, 1);
    e_load_stage_map(0x810BB, 2, 0);
    I16(0x82AE4) = 1;
    for (i = 0; i < (uint16_t)(8); i++) {
        CALL(0x12BB4 /* palette_set_band */, (i + 32), (int32_t)(i), 2);
    }
    I32(0x137702) = I32(0x2B2188);
    I32(0x137706) = I32(0x2B2190);
    return 0;
}

uint32_t e_stage_sigma4_maps(void)
{
    uint16_t i = 0;
    e_load_stage_blocks(0x810E2, 0, 0x80, 0x245A10);
    e_load_stage_map(0x810ED, 0, 0x80);
    e_load_stage_blocks(0x810F8, 1, 1, 0x245710);
    e_load_stage_map(0x81103, 1, 0);
    I32(0x2B2188) = I32(0x137702);
    I32(0x2B2190) = I32(0x137706);
    I32((U32(0x1D98D4)) + 0x1C) = 0x140;
    ({ int32_t t1 = (int32_t)CALL(0x34A0F /* scs_objects */, 0x29F266, 0x82E8E, 0x83082); I32(0x29F00C) = t1; });
    if (I32(0x29F00C) >= 350) {
        CALL0(0x2C944 /* too_many_sprites */);
    } else {
        if (I32(0x29F00C) > I32(0x82A8C)) {
            I32(0x82A8C) = I32(0x29F00C);
        }
    }
    CALL(0x11E89 /* copy_layer */, 2, 1);
    e_load_stage_map(0x8110E, 2, 0);
    I16(0x82AE4) = 1;
    for (i = 0; i < (uint16_t)(8); i++) {
        CALL(0x12BB4 /* palette_set_band */, (i + 32), (int32_t)(i), 2);
    }
    I32(0x137702) = I32(0x2B2188);
    I32(0x137706) = I32(0x2B2190);
    return 0;
}

uint32_t e_stage_no_boss(void)
{
    I32(0x2B218C) = 0;
    return (uint32_t)((int32_t)(0x19BAE8 - U32(0x29EFF0)));
    return 0;
}

uint32_t e_x_frames_load(uint32_t p0)
{
    int32_t armour = (int32_t)p0;
    if ((armour >= 0) && (armour < 16)) {
        ({ uint32_t t1 = e_load_sprite_file(0x9258C + (uint32_t)(armour) * 0x21, 0x290718, 0x1BAEE8, 0x1D200, 0x245110); U32(0x29EFF0) = t1; });
        I32(0x82A94) = ((int32_t)(U32(0x29EFF0) - 0x1BAEE8));
    }
    return 0;
}
