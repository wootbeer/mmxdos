/* The enemies and their weapons: a routine per object type, run each frame. */
#include "mmx.h"

#define SHAKE           0x082AE6    /* the screen shakes this many frames */
#define ENEMY_SET       0x29F164    /* the stage's first enemy frame, in FRAME_SIZE units */
#define WALKER_SET      0x29F14C    /* enemy 0's */

/* The probe for the map collision (layer_render, still the original's): its size and
   offsets; and no push yet. */
static void set_probe(int32_t w, int32_t dx, int32_t h, int32_t dy)
{
    U32(PROBE_W) = w;
    U32(PROBE_DX) = dx;
    U32(PROBE_H) = h;
    U32(PROBE_DY) = dy;
    U32(PUSH_X) = 0;
    U32(PUSH_Y) = 0;
}

/* The map collision, and the push out of the walls it gives: the sides touched (4 the floor,
   8 and 0x10 the walls). */
static uint32_t fall(uint32_t obj)
{
    uint32_t hit = ASM(LAYER_RENDER, obj, 1, 3);
    I32(obj + OBJ_X) += I32(PUSH_X);
    I32(obj + OBJ_Y) += I32(PUSH_Y);
    return hit;
}

/* A bomb: it falls until it lands (state 2) or meets a wall (state 4, facing away from it),
   flashing, and goes off after 30 frames there (type 0x1F, an explosion, takes over). Gone
   when it falls past the bottom of the screen (state 8). */
void bomb_update(uint32_t obj)
{
    set_probe(6, -0x10, 0x10, -0x10);
    uint8_t state = U8(obj + OBJ_STATE);
    int32_t base = I32(ENEMY_SET) + 6;
    int32_t half = I16(obj + OBJ_STEPS) >> 1;
    if (!(state & 1)) {
        uint8_t hit = (uint8_t)fall(obj);
        if (hit & 0x1C) {
            U8(obj + OBJ_STATE) |= 1;
            if (hit & 4)
                U8(obj + OBJ_STATE) |= 2;
            else {
                U8(obj + OBJ_STATE) |= 4;
                U8(obj + OBJ_FACING) = (hit & 8) ? 0 : 0x80;
            }
        } else if (I32(CAMERA_Y) + 0xC8 < I32(obj + OBJ_Y))
            U8(obj + OBJ_STATE) |= 9;
    } else if (state & 2) {
        fall(obj);
        U32(obj + OBJ_FRAME) = EFFECT_FRAMES + (base + half + 2) * FRAME_SIZE;
        if (U8(obj + OBJ_STEPS) & 1)
            U16(obj + OBJ_TIMER)++;
    } else if (state & 4) {
        U32(obj + OBJ_FRAME) = EFFECT_FRAMES + (base + half + 4) * FRAME_SIZE;
        if (U8(obj + OBJ_STEPS) & 1)
            U16(obj + OBJ_TIMER)++;
    } else if (state & 8) {
        U16(obj + OBJ_STATE) = 0;
        U16(obj + OBJ_FLAGS) = 0;
    } else
        U32(obj + OBJ_FRAME) = EFFECT_FRAMES + (base + half) * FRAME_SIZE;
    if (I16(obj + OBJ_TIMER) >= 0x1E) {
        U16(obj + OBJ_STATE) = 0;
        U16(obj + OBJ_FLAGS) = 0;
        U32(obj + OBJ_AIM_X) = 1;
        object_spawn(obj, 0x1F);
    }
    U16(obj + OBJ_STEPS)++;
    if (I16(obj + OBJ_STEPS) > 3)
        U16(obj + OBJ_STEPS) = 0;
    object_set_frame(obj, U32(obj + OBJ_FRAME));
}

/* A group of parts run by an animation script (types 0x14 on: a script each, ANIM_SCRIPTS).
   It waits until its spot comes into view (and sets the stage's palette band for its type);
   then each frame anim_run (still the original's) steps the script, and the commands it leaves
   (ANIM_CMD, with ANIM_PART, ANIM_FRAME and ANIM_DX) move or change one part, until a command
   without the 0x8000 bit. */
void scripted_group_update(uint32_t obj)
{
    int32_t kind = (int32_t)U32(obj + OBJ_TYPE) - 0x14;
    if (!(U8(obj + OBJ_FLAGS) & ON_SCREEN)) {
        if (!(spawn_in_view(obj) & 0xFFFF))
            return;
        uint32_t type = U32(obj + OBJ_TYPE);
        U32(PALETTE_TYPE) = type;
        palette_set_band(U16(TYPE_BANDS + type * 4), U16(TYPE_BANDS + 2 + type * 4));
        U8(obj + OBJ_FLAGS) |= ON_SCREEN;
        U32(obj + OBJ_ANIM_STEP) = 0;
        return;
    }
    uint32_t script = ANIM_SCRIPTS + kind * ANIM_SCRIPT_SIZE;
    do {
        ASM(ANIM_RUN, script, obj);
        uint32_t part = obj + I16(ANIM_PART) * OBJ_SIZE;
        uint32_t frame = EFFECT_FRAMES + (I16(ANIM_FRAME) + I32(U32(FRAME_SET_PTR))) * FRAME_SIZE;
        switch ((uint16_t)((U16(ANIM_CMD) & 0x7FFF) - 1)) {
        case 0:
            I32(part + OBJ_X) -= I16(ANIM_DX);
            object_set_frame(part, frame);
            break;
        case 1:
            I32(part + OBJ_Y)--;
            object_set_frame(part, frame);
            break;
        case 2:
            I32(part + OBJ_Y)++;
            object_set_frame(part, frame);
            break;
        case 3:
            I32(part + OBJ_X) -= I16(ANIM_DX);
            I32(part + OBJ_Y)--;
            object_set_frame(part, frame);
            if (kind == 2) {
                U32(part + OBJ_AIM_X) = 2;
                U32(part + OBJ_AIM_Y) = (uint32_t)-6;
                object_spawn(part, 4);
            }
            break;
        case 4:
            I32(part + OBJ_X) -= I16(ANIM_DX);
            I32(part + OBJ_Y)++;
            object_set_frame(part, frame);
            break;
        case 5:
            U8(part + OBJ_FLAGS2) |= 0x40;
            break;
        case 6: {
            U8(part + OBJ_FLAGS) |= ON_SCREEN | 8;
            uint32_t step = U32(obj + OBJ_ANIM_STEP);
            object_reset(part, obj, U32(obj + OBJ_TYPE), frame, 0);
            U32(obj + OBJ_ANIM_STEP) = step;
            break;
        }
        case 7:
            object_despawn_off(part, obj);
            break;
        }
    } while (U8(ANIM_CMD + 1) & 0x80);
}

/* Enemy 4: a shot flying the way it faces, 9 pixels a frame, until it's off its area or hits
   X (1 unit). */
void enemy_04_shot(uint32_t obj)
{
    if (object_despawn_off(obj, 0) & 0xFFFF) {
        U8(obj + OBJ_FLAGS) &= 0x37;
        return;
    }
    if (!(U8(obj + OBJ_FLAGS) & ON_SCREEN)) {
        U8(obj + OBJ_FLAGS) |= ON_SCREEN | 8;
        U16(obj + OBJ_DAMAGE) = 1;
    } else {
        I32(obj + OBJ_X) += (U8(obj + OBJ_FACING) & 0x80) ? -9 : 9;
        object_set_frame(obj, stage_frames(0x29F198, 0x1D));
    }
    if (object_hurt_player(obj) & 0xFFFF)
        U16(obj + OBJ_FLAGS) = 0;
}

/* Enemy 0xA: a piece sliding down and left, 8 pixels each way a frame, as far as the map
   lets it; landing, it bursts (type 7) and is gone. It hurts X. */
void enemy_0A_falling_piece(uint32_t obj)
{
    I32(PUSH_X) = -8;
    I32(PUSH_Y) = 8;
    U32(obj + OBJ_SPEED_X) = 0;
    U32(obj + OBJ_SPEED_Y) = 0;
    uint16_t hit = (uint16_t)ASM(LAYER_RENDER, obj, 1, 0);
    I32(obj + OBJ_X) += I32(PUSH_X);
    I32(obj + OBJ_Y) += I32(PUSH_Y);
    object_set_frame(obj, stage_frames(EFFECT_SET, 0xE));
    if (hit & 4) {
        object_spawn(obj, 7);
        U8(obj + OBJ_FLAGS) &= 0xB7;
    }
    object_hurt_player(obj);
}

/* Enemy 9: a missile flying the way it faces, 5 pixels a frame. When X is within 0x30 across,
   it turns once towards him, up (state 1) or down (state 2): 2 pixels for two frames, then 5.
   A trail (type 6) every other frame. Gone off the screen's width. It hurts X. */
void enemy_09_missile(uint32_t obj)
{
    if (!(U8(obj + OBJ_STATE) & 3)) {
        int32_t dx = I32(obj + OBJ_X) - I32(PLAYER + OBJ_X);
        if (dx >= -0x30 && dx <= 0x30) {
            if (I32(PLAYER + OBJ_Y) > I32(obj + OBJ_Y))
                U8(obj + OBJ_STATE) |= 2;
            else if (I32(PLAYER + OBJ_Y) < I32(obj + OBJ_Y))
                U8(obj + OBJ_STATE) |= 1;
        }
    }
    I32(obj + OBJ_X) += (U8(obj + OBJ_FACING) & 0x80) ? -5 : 5;
    int32_t f = 5;
    int16_t t = I16(obj + OBJ_TIMER);
    if (U8(obj + OBJ_STATE) & 1) {
        if (t == 0 || t == 1) {
            I32(obj + OBJ_Y) -= 2;
            U16(obj + OBJ_TIMER)++;
            f = 6;
        } else {
            I32(obj + OBJ_Y) -= 5;
            f = 7;
        }
    } else if (U8(obj + OBJ_STATE) & 2) {
        if (t == 0 || t == 1) {
            I32(obj + OBJ_Y) += 2;
            U16(obj + OBJ_TIMER)++;
            f = 8;
        } else {
            I32(obj + OBJ_Y) += 5;
            f = 9;
        }
    }
    object_set_frame(obj, stage_frames(EFFECT_SET, f));
    if (U8(obj + OBJ_STEPS) & 1)
        object_spawn(obj, 6);
    U8(obj + OBJ_STEPS) ^= 1;
    object_hurt_player(obj);
    if (I32(obj + OBJ_X) < I32(CAMERA_X) - view_left || I32(CAMERA_X) + view_right + 0x140 < I32(obj + OBJ_X)) {
        U16(obj + OBJ_STATE) = 0;
        U8(obj + OBJ_FLAGS) &= 0xB7;
    }
}

/* An enemy's first frame in view: its palette band (TYPE_BANDS, by type). */
static void set_type_band(uint32_t obj)
{
    uint32_t type = U32(obj + OBJ_TYPE);
    palette_set_band(U16(TYPE_BANDS + type * 4), U16(TYPE_BANDS + 2 + type * 4));
}

/* Enemy 0: a walker. It walks the way it faces (3 pixels a frame, 2 in the air), turning (a
   hop, and 12 frames) at a ledge ahead (map attribute 0x80 past its edge). Down to its last
   hit, it staggers forward for 0x18 frames; with none left it explodes and may drop an item.
   It hurts X (2 units). Its energy: 3. */
void enemy_00_spiky(uint32_t obj)
{
    I32(PROBE_W) = 6;
    I32(PROBE_DX) = -0x10;
    I32(PROBE_H) = 3;
    I32(PROBE_DY) = -3;
    I32(PUSH_X) = 0;
    I32(PUSH_Y) = 0;
    if (object_despawn_off(obj, obj) & 0xFFFF) {
        U8(obj + OBJ_FLAGS) |= 0x40;
        return;
    }
    if (!(U8(obj + OBJ_FLAGS) & ON_SCREEN)) {
        if (!(spawn_in_view(obj) & 0xFFFF))
            return;
        set_type_band(obj);
        U16(obj + OBJ_STATE) = 0;
        U8(obj + OBJ_FLAGS) |= ON_SCREEN | 8 | 2;
        object_reset(obj, obj, 0, stage_frames(WALKER_SET, 0), 3);
        U16(obj + OBJ_WEAPON) = 3;
        U16(obj + OBJ_DAMAGE) = 2;
        U8(obj + OBJ_FACING) = I32(PLAYER + OBJ_X) > I32(obj + OBJ_X) ? 0 : 0x80;
        object_set_frame(obj, U32(obj + OBJ_FRAME));
        return;
    }
    int left = U8(obj + OBJ_FACING) & 0x80;
    int16_t hits = I16(obj + OBJ_HITS);
    if (hits > 1) {
        if (U8(obj + OBJ_STATE) & 1) {                  /* turning */
            object_set_frame(obj, stage_frames(WALKER_SET, 3 + (I16(obj + OBJ_TIMER) >> 2)));
            U16(obj + OBJ_TIMER)++;
            if (I16(obj + OBJ_TIMER) > 0xB) {
                U8(obj + OBJ_STATE) &= ~1;
                U8(obj + OBJ_FACING) ^= 0x80;
                U16(obj + OBJ_TIMER) = 0;
            }
        } else {
            U16(obj + OBJ_TIMER)++;
            if (I16(obj + OBJ_TIMER) > 5)
                U16(obj + OBJ_TIMER) = 0;
            object_set_frame(obj, stage_frames(WALKER_SET, I16(obj + OBJ_TIMER) >> 1));
            uint16_t ahead = (uint16_t)map_attr_at(I32(obj + OBJ_RIGHT) + 1, I32(obj + OBJ_Y), 1);
            uint16_t behind = (uint16_t)map_attr_at(I32(obj + OBJ_LEFT) - 1, I32(obj + OBJ_Y), 1);
            if ((!left && (ahead & 0x80)) || (left && (behind & 0x80))) {
                U8(obj + OBJ_STATE) |= 1;
                U16(obj + OBJ_TIMER) = 0;
                I32(PUSH_Y) = -5;
            } else if (U8(obj + OBJ_STATE) & 2)
                I32(PUSH_X) = left ? -2 : 2;
            else
                I32(PUSH_X) = left ? -3 : 3;
        }
    } else if (hits == 1 && !(U8(obj + OBJ_FLAGS) & 0x10)) {
        U8(obj + OBJ_FLAGS) |= 0x10;
        U16(obj + OBJ_STEPS) = 0;
    } else if (hits == 1) {                             /* staggering */
        I32(PUSH_X) = left ? -1 : 1;
        object_set_frame(obj, stage_frames(WALKER_SET, 6 + (I16(obj + OBJ_STEPS) >> 2)));
        U16(obj + OBJ_STEPS)++;
        if (I16(obj + OBJ_STEPS) > 0x17)
            U16(obj + OBJ_HITS) = 0;
    } else {
        object_spawn(obj, 0);
        drop_random_item(obj);
        U16(obj + OBJ_FLAGS) = 0;
        U8(obj + OBJ_FLAGS) |= 0x40;
        return;
    }
    if (!(U8(obj + OBJ_FLAGS) & ON_SCREEN))
        return;
    U32(obj + OBJ_SPEED_X) = 0;
    uint16_t hit = (uint16_t)ASM(LAYER_RENDER, obj, 1, 3);
    if (hit & 4)
        U8(obj + OBJ_STATE) &= ~2;
    else
        U8(obj + OBJ_STATE) |= 2;
    I32(obj + OBJ_X) += I32(PUSH_X);
    I32(obj + OBJ_Y) += I32(PUSH_Y);
    object_set_frame(obj, U32(obj + OBJ_FRAME));
    if ((hit >> 8) & 4)
        U16(obj + OBJ_HITS) = 0;
    object_hurt_player(obj);
}

#define PLAYER_DISTANCE 0x29EFDC    /* how far X is across from the last enemy that looked */
#define BLOCK_PARTS     14
#define SPAWNER         0x2AF92E    /* an object the enemies spawn others from */
#define RUBBLE_SPOT     0x2B261C    /* (word) which of RUBBLE_SPOTS the block lands on */
#define RUBBLE_SPOTS    0x13BCFC    /* 0x44 each: x, y of the rubble the map takes */
#define RUBBLE_BLOCKS   0x13BD68    /* the rubble's blocks (words) */
#define RUBBLE_PIECES   0x13BDB8    /* ten pieces thrown: dx, dy, frame (dwords) */

/* Enemy 0xB: a falling block, 14 parts. It falls (the map's collision) until it lands; then
   the map takes rubble where it lands (three rows of blocks and two more), the screen shakes,
   ten pieces fly (type 1), and for four frames it puffs smoke (type 4) at its two ends; then it's
   gone. */
void enemy_0B_falling_block(uint32_t obj)
{
    uint32_t last = obj + (BLOCK_PARTS - 1) * OBJ_SIZE;
    I32(PROBE_W) = 4;
    I32(PROBE_DX) = -0x10;
    I32(PROBE_H) = 3;
    I32(PROBE_DY) = -3;
    I32(PUSH_X) = 0;
    I32(PUSH_Y) = 0;
    if (U8(obj + OBJ_STATE) & 1) {                      /* landed */
        if (I16(obj + OBJ_STEPS)++ >= 4) {
            for (int i = 0; i < BLOCK_PARTS; i++) {
                U16(obj + i * OBJ_SIZE + OBJ_STATE) = 0;
                U16(obj + i * OBJ_SIZE + OBJ_FLAGS) = 0;
            }
            return;
        }
        I32(SPAWNER + OBJ_X) = (int32_t)ASM0(RAND) % 0x20 + I32(obj + OBJ_X);
        I32(SPAWNER + OBJ_Y) = I32(obj + OBJ_Y) + 0x30 + (int32_t)ASM0(RAND) % 5 - 2;
        I32(SPAWNER + OBJ_AIM_X) = 0;
        I32(SPAWNER + OBJ_AIM_Y) = 0;
        object_spawn(SPAWNER, 4);
        I32(SPAWNER + OBJ_X) = I32(last + OBJ_X) - (int32_t)ASM0(RAND) % 0x20;
        int32_t y = I32(last + OBJ_Y) + 0x30;
        I32(SPAWNER + OBJ_Y) = y + (int32_t)ASM0(RAND) % 5 - 2;
        I32(SPAWNER + OBJ_AIM_X) = 0;
        I32(SPAWNER + OBJ_AIM_Y) = 0;
        object_spawn(SPAWNER, 4);
        return;
    }
    for (int i = 0; i < BLOCK_PARTS; i++) {
        uint32_t p = obj + i * OBJ_SIZE;
        U32(p + OBJ_LAST_LEFT) = U32(p + OBJ_LEFT);
        U32(p + OBJ_LAST_TOP) = U32(p + OBJ_TOP);
        U32(p + OBJ_LAST_RIGHT) = U32(p + OBJ_RIGHT);
        U32(p + OBJ_LAST_BOTTOM) = U32(p + OBJ_BOTTOM);
        U32(p + OBJ_AIM_X) = 0;
    }
    uint16_t hit = (uint16_t)ASM(LAYER_RENDER, obj, 1, 3);
    for (int i = 0; i < BLOCK_PARTS; i++) {
        uint32_t p = obj + i * OBJ_SIZE;
        I32(p + OBJ_Y) += I32(PUSH_Y);
        object_set_frame(p, U32(p + OBJ_FRAME));
    }
    if (!(hit & 4))
        return;
    U8(obj + OBJ_STATE) |= 1;
    U16(obj + OBJ_STEPS) = 0;
    U32(SHAKE) = 0xF;
    uint32_t spot = RUBBLE_SPOTS + U16(RUBBLE_SPOT) * 0x44;
    int32_t bx = I32(spot), by = I32(spot + 4);
    uint32_t n = 0;
    for (int32_t x = bx; x < bx + 0xE0; x += 0x10)
        map_set_block(x, by, 1, U16(RUBBLE_BLOCKS + 2 * n++));
    for (int32_t x = bx; x < bx + 0xE0; x += 0x10)
        map_set_block(x, by + 0x10, 1, U16(RUBBLE_BLOCKS + 2 * n++));
    for (int32_t x = bx + 0x10; x < bx + 0xD0; x += 0x10)
        map_set_block(x, by + 0x20, 1, U16(RUBBLE_BLOCKS + 2 * n++));
    map_set_block(bx + 0x10, by + 0x30, 1, 0x258);
    map_set_block(bx + 0xC0, by + 0x30, 1, 0x236);
    for (int i = 0; i < BLOCK_PARTS; i++)
        U8(obj + i * OBJ_SIZE + OBJ_FLAGS) &= 0xF6;
    for (uint32_t e = RUBBLE_PIECES; e < RUBBLE_PIECES + 0x78; e += 0xC) {
        I32(SPAWNER + OBJ_X) = I32(obj + OBJ_X) + I32(e);
        I32(SPAWNER + OBJ_Y) = I32(obj + OBJ_Y) + I32(e + 4);
        U32(SPAWNER + OBJ_FRAME) = stage_frames(EFFECT_SET, 0x13 + I32(e + 8));
        I32(SPAWNER + OBJ_AIM_X) = (int32_t)ASM0(RAND) % 0x23 - 0x11;
        I32(SPAWNER + OBJ_AIM_Y) = -10;
        object_spawn(SPAWNER, 1);
    }
}

/* Enemy 0xF: a bomber, five objects: its anchor (also its propeller, drawn on it), its body,
   and three bombs (the next enemy type, the bomb). It flies on bobbing; X within 0x40 across,
   it opens (3 frames), drops its bombs one by one (each thrown 9 pixels a frame further,
   the next when the last has landed), closes, and flies on. Its energy: 4. It hurts X
   (2 units). */
void enemy_0F_bomb_been(uint32_t obj)
{
    uint32_t body = obj + OBJ_SIZE;
    uint32_t bombs = obj + 2 * OBJ_SIZE;
    if (object_despawn_off(body, obj) & 0xFFFF) {
        U8(obj + OBJ_FLAGS) |= 0x40;
        return;
    }
    if (!(U8(body + OBJ_FLAGS) & ON_SCREEN)) {
        if (!(spawn_in_view(obj) & 0xFFFF))
            return;
        U32(PALETTE_TYPE) = U32(obj + OBJ_TYPE);
        set_type_band(obj);
        U8(body + OBJ_FLAGS) |= ON_SCREEN | 8 | 2;
        U16(body + OBJ_WEAPON) = 1;
        U16(body + OBJ_HITS) = 4;
        U16(body + OBJ_DAMAGE) = 2;
        U16(body + OBJ_GIVE) = 0;
        U16(body + OBJ_STATE) = 0;
        U8(body + OBJ_STATE) |= 1;
        U8(body + OBJ_FACING) = I32(obj + OBJ_SPAWN_X) > I32(PLAYER + OBJ_X) ? 0x80 : 0;
        U32(body + OBJ_X) = U32(obj + OBJ_SPAWN_X);
        U32(body + OBJ_Y) = U32(obj + OBJ_SPAWN_Y);
        U16(body + OBJ_TIMER) = 0;
        U16(body + OBJ_STEPS) = 0;
        object_set_frame(body, stage_frames(ENEMY_SET, 0));
        U8(obj + OBJ_FLAGS) |= 8;
        U16(obj + OBJ_HITS) = 2;
        U16(obj + OBJ_GIVE) = 0;
        U16(obj + OBJ_STATE) = 0;
        U8(obj + OBJ_FACING) = U8(body + OBJ_FACING);
        U32(obj + OBJ_X) = U32(body + OBJ_SPAWN_X);      /* as the original: the body's spot */
        U32(obj + OBJ_Y) = U32(body + OBJ_SPAWN_Y);
        U16(obj + OBJ_TIMER) = 0;
        U16(obj + OBJ_STEPS) = 0;
        object_set_frame(obj, stage_frames(ENEMY_SET, 3));
        return;
    }
    if (I16(body + OBJ_HITS) <= 0) {
        object_spawn(body, 0);
        drop_random_item(body);
        U16(body + OBJ_STATE) = 0;
        U16(body + OBJ_FLAGS) = 0;
        U16(obj + OBJ_STATE) = 0;
        U16(obj + OBJ_FLAGS) = 0;
        return;
    }
    int32_t d = I32(obj + OBJ_X) - I32(PLAYER + OBJ_X);
    if (d < 0)
        d = -d;
    I32(PLAYER_DISTANCE) = d;
    uint8_t state = U8(body + OBJ_STATE);
    if (state & 2) {                                    /* opening */
        U32(body + OBJ_FRAME) = stage_frames(ENEMY_SET, I16(body + OBJ_TIMER) >> 1);
        U16(body + OBJ_TIMER)++;
        if (I16(body + OBJ_TIMER) > 5) {
            U8(body + OBJ_STATE) = (U8(body + OBJ_STATE) & 0xF5) | 8;
            U16(body + OBJ_TIMER) = 0;
        }
    } else if (state & 8) {                             /* dropping */
        int32_t c = I16(body + OBJ_TIMER);
        uint32_t b = bombs + c * OBJ_SIZE;
        if (!(U8(b + OBJ_FLAGS) & 0x40)) {
            U16(b + OBJ_STATE) = 0;
            U8(b + OBJ_FLAGS) |= 0x48;
            U32(b + OBJ_TYPE) = U32(obj + OBJ_TYPE) + 1;
            U32(b + OBJ_X) = U32(body + OBJ_X);
            U32(b + OBJ_Y) = U32(body + OBJ_Y);
            U8(b + OBJ_FACING) = U8(body + OBJ_FACING);
            int32_t v = (c + 1) * 9;
            I32(b + OBJ_SPEED_X) = (U8(body + OBJ_FACING) & 0x80) ? -v : v;
            I32(b + OBJ_SPEED_Y) = 0;
            U16(b + OBJ_TIMER) = 0;
            U16(b + OBJ_STEPS) = 0;
            object_set_frame(b, stage_frames(ENEMY_SET, 6));
        } else if (U8(b + OBJ_STATE) & 1)
            U16(body + OBJ_TIMER)++;
        if (I16(body + OBJ_TIMER) > 2) {
            U8(body + OBJ_STATE) = (U8(body + OBJ_STATE) & 0xF3) | 4;
            U16(body + OBJ_TIMER) = 0;
        }
    } else if (state & 4) {                             /* closing */
        U32(body + OBJ_FRAME) = stage_frames(ENEMY_SET, 2 - (I16(body + OBJ_TIMER) >> 1));
        U16(body + OBJ_TIMER)++;
        if (I16(body + OBJ_TIMER) > 5) {
            U8(body + OBJ_STATE) &= 0xFA;
            U16(body + OBJ_TIMER) = 0;
        }
    } else if ((state & 1) && d < 0x40) {
        U8(body + OBJ_STATE) |= 2;
        U32(body + OBJ_FRAME) = stage_frames(ENEMY_SET, 0);
        U16(body + OBJ_TIMER) = 0;
    } else {
        I32(body + OBJ_X) += (U8(body + OBJ_FACING) & 0x80) ? -1 : 1;
        U32(body + OBJ_FRAME) = stage_frames(ENEMY_SET, 0);
    }
    I32(body + OBJ_Y) += (U16(body + OBJ_STEPS)++ & 1) ? -1 : 1;
    object_set_frame(body, U32(body + OBJ_FRAME));
    U32(obj + OBJ_X) = U32(body + OBJ_X);
    U32(obj + OBJ_Y) = U32(body + OBJ_Y);
    object_set_frame(obj, stage_frames(ENEMY_SET, 3 + (I16(obj + OBJ_STEPS) >> 1)));
    U16(obj + OBJ_STEPS)++;
    if (I16(obj + OBJ_STEPS) > 5)
        U16(obj + OBJ_STEPS) = 0;
    object_hurt_player(body);
}

#define ROLLER_SET      0x29F140    /* enemy 0x12's frames */
#define ROLLER_SCRIPT   0x13CF22
#define OBJ_MOUNT_X     0x49        /* (a frame's box) where a rider sits */
#define OBJ_MOUNT_Y     0x4D
#define OBJ_EDGE        0x51        /* a box edge; how far it rolled in a frame */
#define OBJ_RANGE_RIGHT 0x69        /* where it may roll to */
#define OBJ_RANGE_LEFT  0x6D

/* Enemy 0x12 (and 0x11, the same without its rider): a roller ridden by a gunner (the next
   object, which is what's hit and what hurts). A script (anim_run) idles it until it says
   roll (6) or turn (7). Rolling, it turns its wheel, a push every eight frames, until a wall
   or its range's end, and if the ground goes it's gone. Turning takes 16 frames. */
/* Both gone (the roller's type left as the one to come back as: 0x11, on foot, when its state's
   high bit says it was; for the rider on foot, 0x12 unless it does). */
static void roller_gone(uint32_t obj, uint32_t other)
{
    uint32_t rider = obj + OBJ_SIZE;
    if (!(U8(obj + OBJ_STATE + 1) & 0x80) == (other == 0x12))
        U32(obj + OBJ_TYPE) = other;
    U16(obj + OBJ_FLAGS) = 0;
    U16(rider + OBJ_FLAGS) = 0;
    U16(rider + OBJ_STATE) = 0;
    if (!(U8(obj + OBJ_STATE + 1) & 0x40))
        U8(obj + OBJ_FLAGS) |= 0x40;
    U16(obj + OBJ_STATE) = 0;
}

/* The rider where the roller's frame seats him. */
static void roller_carry_frame(uint32_t obj, int32_t frame)
{
    uint32_t rider = obj + OBJ_SIZE;
    U32(rider + OBJ_X) = U32(obj + OBJ_MOUNT_X);
    U32(rider + OBJ_Y) = U32(obj + OBJ_MOUNT_Y);
    object_set_frame(rider, stage_frames(ROLLER_SET, frame));
}

static void roller_carry(uint32_t obj, int32_t frame)
{
    U8(obj + OBJ_SIZE + OBJ_FACING) = U8(obj + OBJ_FACING);
    roller_carry_frame(obj, frame);
}

void enemy_12_ball_de_voux(uint32_t obj)
{
    uint32_t rider = obj + OBJ_SIZE;
    I32(PROBE_DX) = -0x10;
    I32(PROBE_W) = 6;
    I32(PROBE_H) = 0x10;
    I32(PROBE_DY) = -0x10;
    I32(PUSH_X) = 0;
    I32(PUSH_Y) = 0;
    if (object_despawn_off(obj, 0) & 0xFFFF) {
        roller_gone(obj, 0x11);
        return;
    }
    if (!(U8(obj + OBJ_FLAGS) & ON_SCREEN)) {
        if (!(spawn_in_view(obj) & 0xFFFF))
            return;
        U32(PALETTE_TYPE) = U32(obj + OBJ_TYPE);
        set_type_band(obj);
        object_reset(obj, obj, 0x12, stage_frames(ROLLER_SET, 0x16), 0);
        U8(obj + OBJ_FLAGS) |= ON_SCREEN | 8;
        U8(obj + OBJ_STATE + 1) &= 0x7F;
        object_reset(rider, obj, 0x12, stage_frames(ROLLER_SET, 4), 4);
        U16(rider + OBJ_FLAGS) = 0;
        U8(rider + OBJ_FLAGS) |= ON_SCREEN | 8 | 2;
        U16(rider + OBJ_STATE) = 0;
        roller_carry(obj, 4);
        U16(rider + OBJ_WEAPON) = 1;
        U16(rider + OBJ_DAMAGE) = 1;
        return;
    }
    if (I16(rider + OBJ_HITS) <= 0) {
        object_spawn(rider, 0);
        drop_random_item(rider);
        roller_gone(obj, 0x11);
        return;
    }
    if (U8(obj + OBJ_STATE) & 0x20) {                   /* rolling */
        int16_t t = I16(obj + OBJ_STEPS);
        object_set_frame(obj, stage_frames(ROLLER_SET, 0x16 + (t >> 3)));
        if (t == 0 || t == 0x20)
            I32(PUSH_X) = (U8(obj + OBJ_FACING) & 0x80) ? -4 : 4;
        else if (!(t & 7))
            I32(PUSH_X) = I32(obj + OBJ_LAST_LEFT) - I32(obj + OBJ_EDGE);
        U32(obj + OBJ_SPEED_X) = 0;
        uint16_t hit = (uint16_t)ASM(LAYER_RENDER, obj, 1, 3);
        I32(obj + OBJ_X) += I32(PUSH_X);
        I32(obj + OBJ_Y) += I32(PUSH_Y);
        object_set_frame(obj, stage_frames(ROLLER_SET, 0x16 + (I16(obj + OBJ_STEPS) >> 3)));
        roller_carry(obj, 4);
        U16(obj + OBJ_STEPS)++;
        if (I16(obj + OBJ_STEPS) > 0x3F)
            U16(obj + OBJ_STEPS) = 0;
        U32(obj + OBJ_LAST_LEFT) = U32(obj + OBJ_EDGE);
        int left = U8(obj + OBJ_FACING) & 0x80;
        if (!(hit & 4)) {
            roller_gone(obj, 0x11);
        } else if ((hit & 0x18) ||
                   (I32(obj + OBJ_LEFT) < I32(obj + OBJ_RANGE_LEFT) && left) ||
                   (I32(obj + OBJ_RIGHT) > I32(obj + OBJ_RANGE_RIGHT) && !left)) {
            U8(obj + OBJ_STATE) &= ~0x20;
            U32(obj + OBJ_ANIM_STEP)++;
        }
    } else if (U8(obj + OBJ_STATE) & 0x40) {            /* turning */
        int16_t t = I16(obj + OBJ_STEPS);
        if (t < 4 || t > 0xB) {
            object_set_frame(obj, stage_frames(ROLLER_SET, 0x1E));
            roller_carry(obj, 4);
        } else {
            if (t == 8)
                U8(obj + OBJ_FACING) ^= 0x80;
            object_set_frame(obj, stage_frames(ROLLER_SET, 0x1F));
            roller_carry(obj, 7);
        }
        U16(obj + OBJ_STEPS)++;
        if (I16(obj + OBJ_STEPS) > 0xF) {
            U8(obj + OBJ_STATE) &= ~0x40;
            U32(obj + OBJ_ANIM_STEP)++;
        }
    } else {
        ASM(ANIM_RUN, ROLLER_SCRIPT, obj);
        uint16_t cmd = U16(ANIM_CMD);
        if (cmd == 6 || cmd == 7) {
            U8(obj + OBJ_STATE) |= cmd == 6 ? 0x20 : 0x40;
            U16(obj + OBJ_STEPS) = 0;
        }
    }
    object_hurt_player(rider);
}

#define CRUSHER_SET     0x29F134    /* enemy 6's frames */
#define CRACKS_LEFT     0x13D844    /* 12 pairs of words: a floor block, the block it cracks to */
#define CRACKS_RIGHT    0x13D874

/* The block a crack table turns this one into (the last match), or 0. */
static uint16_t crack_of(uint32_t table, uint16_t block)
{
    uint16_t to = 0;
    for (int i = 0; i < 12; i++)
        if (U16(table + 4 * i) == block)
            to = U16(table + 4 * i + 2);
    return to;
}

static int one_of(uint16_t v, uint16_t a, uint16_t b, uint16_t c, uint16_t d)
{
    return v == a || v == b || v == c || v == d;
}

/* The floor cracks under one side of it (x the side's edge, out 0x10 further out, step -1 the
   left side, 1 the right), and the block above that edge too. */
static void crack_side(uint32_t obj, int32_t x, int32_t out, uint32_t table, int step)
{
    int32_t under = I32(obj + OBJ_BOTTOM) + 1;
    uint16_t to = crack_of(table, (uint16_t)map_get_block(x, under, 1));
    uint16_t beyond = (uint16_t)map_get_block(out, under, 1);
    if (to) {
        int joins = step < 0
            ? one_of(to, 0x239, 0x23C, 0x23F, 0x242) && one_of(beyond, 0x23B, 0x23E, 0x241, 0x244)
            : one_of(to, 0x23B, 0x23E, 0x241, 0x244) && one_of(beyond, 0x239, 0x23C, 0x23F, 0x242);
        if (joins) {                                    /* the crack runs on into the next block */
            to -= step;
            map_set_block(out, under, 1, (uint16_t)(beyond + step));
        }
        map_set_block(x, under, 1, to);
    }
    uint16_t above = (uint16_t)map_get_block(x, I32(obj + OBJ_BOTTOM) - 0xF, 1);
    if (above >= 0x239 && above <= 0x23B)
        map_set_block(x, I32(obj + OBJ_BOTTOM) - 0xF, 1, (uint16_t)(above + 3));
    else if (above >= 0x242 && above <= 0x244)
        map_set_block(x, I32(obj + OBJ_BOTTOM) - 0xF, 1, (uint16_t)(above - 3));
}

/* Enemy 6: a crusher on a column of eight pieces (the eight objects before it), with a body
   (the next object) that takes the hits. It drops (its speed, or the map's fall) and on landing
   the screen shakes, the floor cracks under both its edges and four pieces fly (type 1); half
   the time it goes on falling. Beaten, it explodes, then the column goes a piece a frame (type
   5, rising), and it's gone. It hurts X. */
void enemy_06_crusher(uint32_t obj)
{
    uint32_t body = obj + OBJ_SIZE;
    I32(PROBE_W) = 6;
    I32(PROBE_DX) = -0x10;
    I32(PROBE_H) = 3;
    I32(PROBE_DY) = -3;
    I32(PUSH_X) = 0;
    I32(PUSH_Y) = 0;
    if (!(U8(body + OBJ_FLAGS) & ON_SCREEN) && (object_despawn_off(body, 0) & 0xFFFF)) {
        U16(obj + OBJ_STATE) = 0;
        U16(obj + OBJ_FLAGS) = 0;
        return;
    }
    uint32_t tmp = LOCALS(0xF8);             /* where the original's is: 0xE8 below its frame */
    uint32_t vy = U32(obj + OBJ_SPEED_Y);
    if (I16(obj + OBJ_HITS) > 0) {
        int flags = 3;
        if (U8(obj + OBJ_STATE) & 1) {
            I32(PUSH_Y) = (int32_t)vy;
            flags = 0;
        }
        uint16_t hit = (uint16_t)ASM(LAYER_RENDER, obj, 1, flags);
        I32(obj + OBJ_Y) += I32(PUSH_Y);
        object_set_frame(obj, stage_frames(CRUSHER_SET, 6));
        if (hit & 4) {
            ASM(SOUND_PLAY, 0x28);
            U32(obj + OBJ_SPEED_Y) = vy;
            U32(SHAKE) = 0xF;
            if ((int32_t)ASM0(RAND) % 2)
                U8(obj + OBJ_STATE) |= 1;
            crack_side(obj, I32(obj + OBJ_LEFT), I32(obj + OBJ_LEFT) - 0x10, CRACKS_LEFT, -1);
            crack_side(obj, I32(obj + OBJ_RIGHT), I32(obj + OBJ_RIGHT) + 0x10, CRACKS_RIGHT, 1);
            for (int i = 0; i < 4; i++) {
                I32(tmp + OBJ_X) = I32(obj + OBJ_X);
                I32(tmp + OBJ_Y) = I32(obj + OBJ_Y);
                U8(tmp + OBJ_FACING) = U8(obj + OBJ_FACING);
                U32(tmp + OBJ_FRAME) = stage_frames(CRUSHER_SET, 8 + (int32_t)ASM0(RAND) % 3);
                I32(tmp + OBJ_AIM_X) = (int32_t)ASM0(RAND) % 0x21 - 0x10;
                I32(tmp + OBJ_AIM_Y) = -8;
                object_spawn(tmp, 1);
            }
            if (I16(body + OBJ_HITS) <= 0)
                U8(obj + OBJ_FLAGS) &= 0xB7;
        }
        object_hurt_player(obj);
    } else if (U8(obj + OBJ_STATE) & 8) {
        U16(obj + OBJ_STATE) = 0;
        U16(obj + OBJ_FLAGS) = 0;
        U16(body + OBJ_HITS) = 0;
    } else if (U8(obj + OBJ_FLAGS) & 8) {
        object_spawn(obj, 0);
        U16(obj + OBJ_FLAGS) = 0;
        U32(obj + OBJ_LAST_TOP) = U32(obj + OBJ_Y);
        U8(obj + OBJ_FLAGS) |= 0xC0;
    } else {
        int k;
        for (k = 7; k >= 0; k--) {
            uint32_t piece = obj - (8 - k) * OBJ_SIZE;
            if (U8(piece + OBJ_FLAGS) & 8) {
                I32(tmp + OBJ_X) = I32(obj + OBJ_X);
                I32(tmp + OBJ_Y) = I32(obj + OBJ_LAST_TOP);
                object_spawn(tmp, 5);
                I32(obj + OBJ_LAST_TOP) -= 8;
                U16(piece + OBJ_FLAGS) = 0;
                break;
            }
        }
        if (k < 0)
            U8(obj + OBJ_STATE) |= 8;
    }
    FREE(0xF8);
}

#define SWOOPER_SET     0x29F15C    /* enemy 0xE's frames */

/* Enemy 0xE: a swooper, its wings (the anchor) on its body (the next object, hit and hurting).
   It aims at a spot beside X (0x18 out, a little above), fast (4) the first time, and dives
   (state 2) or, after, climbs at him (4); then it backs off (8), and rises (0x10), hovers
   flapping (1) and aims again. Touching X it rises and starts over. Out of its range (+0x69,
   +0x6D) it flies up and away. Its energy: 2. */
void enemy_0E_jamminger(uint32_t obj)
{
    uint32_t body = obj + OBJ_SIZE;
    if (object_despawn_off(body, obj) & 0xFFFF) {
        U8(obj + OBJ_FLAGS) |= 0x40;
        return;
    }
    if (!(U8(body + OBJ_FLAGS) & ON_SCREEN)) {
        if (!(spawn_in_view(obj) & 0xFFFF))
            return;
        U32(PALETTE_TYPE) = U32(obj + OBJ_TYPE);
        set_type_band(obj);
        U8(body + OBJ_FLAGS) |= ON_SCREEN | 8 | 2;
        U16(body + OBJ_WEAPON) = 3;
        U16(body + OBJ_HITS) = 2;
        U16(body + OBJ_DAMAGE) = 1;
        U16(body + OBJ_GIVE) = 0;
        U16(body + OBJ_STATE) = 0;
        U8(body + OBJ_STATE) |= 0x40;
        U8(body + OBJ_FACING) = U8(obj + OBJ_SPAWN_FACING);
        U32(body + OBJ_X) = U32(obj + OBJ_SPAWN_X);
        U32(body + OBJ_Y) = U32(obj + OBJ_SPAWN_Y);
        U16(body + OBJ_TIMER) = 0;
        U16(body + OBJ_STEPS) = 0;
        object_set_frame(body, stage_frames(SWOOPER_SET, 0));
        U8(obj + OBJ_FLAGS) |= 8;
        U16(obj + OBJ_HITS) = 2;
        U16(obj + OBJ_GIVE) = 0;
        U16(obj + OBJ_STATE) = 0;
        U8(obj + OBJ_FACING) = U8(obj + OBJ_SPAWN_FACING);
        U32(obj + OBJ_X) = U32(obj + OBJ_SPAWN_X);
        U32(obj + OBJ_Y) = U32(obj + OBJ_SPAWN_Y);
        U16(obj + OBJ_TIMER) = 0;
        U16(obj + OBJ_STEPS) = 0;
        object_set_frame(obj, stage_frames(SWOOPER_SET, 3));
        return;
    }
    if (I16(body + OBJ_HITS) <= 0) {
        object_spawn(body, 0);
        drop_random_item(body);
        U16(body + OBJ_FLAGS) = 0;
        U8(body + OBJ_FLAGS) |= 0x40;
        U16(obj + OBJ_FLAGS) = 0;
        return;
    }
    uint8_t st = U8(body + OBJ_STATE);
    int32_t frame = -1;                                 /* the body's frame, if it's set */
    int32_t away = I32(body + OBJ_AIM_X) > 0 ? -1 : 1;  /* back from where it went */
    if (st & 0x20) {                                    /* leaving */
        I32(body + OBJ_Y) -= 4;
        frame = 0;
    } else if (I32(body + OBJ_X) < I32(obj + OBJ_RANGE_LEFT) ||
               I32(body + OBJ_X) > I32(obj + OBJ_RANGE_RIGHT)) {
        U8(body + OBJ_STATE) |= 0x20;
    } else if (st & 2) {                                /* diving, wavering */
        I32(body + OBJ_X) += I32(body + OBJ_AIM_X);
        I32(body + OBJ_Y) += I32(body + OBJ_AIM_Y) + ((U8(body + OBJ_STEPS) & 1) ? -1 : 1);
        object_step(body);
        object_set_frame(body, stage_frames(SWOOPER_SET, 0));
        if (U16(body + OBJ_STEPS)-- == 0) {
            U16(body + OBJ_STEPS) = 0;
            U8(body + OBJ_STATE) = (U8(body + OBJ_STATE) & 0xB5) | 8;
        }
    } else if (st & 4) {                                /* climbing at him */
        I32(body + OBJ_X) += I32(body + OBJ_AIM_X);
        I32(body + OBJ_Y) += I32(body + OBJ_AIM_Y) + ((U8(body + OBJ_STEPS) & 1) ? 1 : -1);
        object_step(body);
        U16(body + OBJ_STEPS)++;
        frame = 0;
    } else if (st & 8) {                                /* backing off */
        I32(body + OBJ_X) += 2 * away;
        I32(body + OBJ_Y) -= 1;
        U16(body + OBJ_STEPS)++;
        object_set_frame(body, stage_frames(SWOOPER_SET, 0));
        if (I16(body + OBJ_STEPS) > 4) {
            U8(body + OBJ_STATE) &= 0xF7;
            U16(body + OBJ_TIMER) = 0x14;
        }
    } else if (st & 0x10) {                             /* rising */
        I32(body + OBJ_X) += away;
        I32(body + OBJ_Y) -= 4;
        U16(body + OBJ_STEPS)++;
        object_set_frame(body, stage_frames(SWOOPER_SET, 0));
        if (I16(body + OBJ_STEPS) > 8) {
            U8(body + OBJ_STATE) = (U8(body + OBJ_STATE) & 0xEE) | 1;
            U16(body + OBJ_STEPS) = 0;
        }
    } else if (st & 1) {                                /* hovering: a flap, 2 frames a pose */
        static const int8_t flap[8] = { 1, 2, 1, 0, 1, 2, 1, 0 };
        int32_t e = I16(body + OBJ_STEPS) >> 1;
        U16(body + OBJ_STEPS)++;
        if (e >= 0 && e < 8) {
            frame = flap[e];
        } else {
            U8(body + OBJ_STATE) &= 0xFE;
            U16(body + OBJ_TIMER) = 0x14;
            U16(body + OBJ_STEPS) = 0;
        }
    } else {                                            /* aiming */
        int fast = st & 0x40;
        int32_t tx = I32(PLAYER + OBJ_X) + ((U8(body + OBJ_FACING) & 0x80) ? 0x18 : -0x18);
        object_aim_at(body, tx, I32(PLAYER + OBJ_Y) - 8, fast ? 4 : 2);
        I32(body + OBJ_X) += I32(body + OBJ_AIM_X);
        I32(body + OBJ_Y) += I32(body + OBJ_AIM_Y);
        object_step(body);
        U16(body + OBJ_STATE) |= fast ? 2 : 4;
        frame = 0;
    }
    if (frame >= 0)
        object_set_frame(body, stage_frames(SWOOPER_SET, frame));
    if ((object_hurt_player(body) & 0xFFFF) && (U8(body + OBJ_STATE) & 0xE)) {
        U8(body + OBJ_STATE) = (U8(body + OBJ_STATE) & 0xA1) | 0x50;
        U16(body + OBJ_STEPS) = 0;
    }
    U32(obj + OBJ_X) = U32(body + OBJ_X);
    U32(obj + OBJ_Y) = U32(body + OBJ_Y);
    object_set_frame(obj, stage_frames(SWOOPER_SET, 3 + I16(obj + OBJ_STEPS)));
    U16(obj + OBJ_STEPS) += (U8(obj + OBJ_STATE) & 1) ? 1 : 2;
    if (I16(obj + OBJ_STEPS) > 4)
        U16(obj + OBJ_STEPS) -= 5;
}

/* An object made all zeroes (the original's helper is a memset). */
static void object_clear(uint32_t obj)
{
    for (int i = 0; i < OBJ_SIZE; i++)
        U8(obj + i) = 0;
}

#define OBJ_WRECK_TIME  0x0F        /* (dword, the car) frames since it was wrecked */

/* Enemy 2: a car, nine objects: a part (the first), another (+1), two wheels (+2, +3), the car
   (+4, hit and hurting), three more (+5 to +7) and the one its wreck is thrown from (+8). It
   drives on the way it faces, a pixel a frame (the map's push), and bounces (state 8); its
   parts ride along. Driven off, it's gone; wrecked (4 hits), it bursts into five pieces
   (type 2) and after 12 frames turns into the next type. It hurts X when he's no higher. */
void enemy_02_car(uint32_t obj)
{
    uint32_t a = obj + OBJ_SIZE, w1 = obj + 2 * OBJ_SIZE, w2 = obj + 3 * OBJ_SIZE;
    uint32_t car = obj + 4 * OBJ_SIZE, wreck = obj + 8 * OBJ_SIZE;
    I32(PROBE_W) = 6;
    I32(PROBE_DX) = -0x10;
    I32(PROBE_H) = 3;
    I32(PROBE_DY) = -3;
    I32(PUSH_X) = 0;
    I32(PUSH_Y) = 0;
    if (!(U8(obj + OBJ_STATE) & 4)) {
        if (object_despawn_off(car, obj) & 0xFFFF) {
            U8(obj + OBJ_FLAGS) |= 0x40;
            U32(obj + OBJ_TYPE) = 1;
            return;
        }
    } else if (object_despawn_off(car, obj) & 0xFFFF) {
        object_clear(car);
        for (int i = 0; i < 4; i++)
            object_clear(obj + i * OBJ_SIZE);
        object_clear(obj + 5 * OBJ_SIZE);
        object_clear(obj + 6 * OBJ_SIZE);
        object_clear(wreck);
        U8(obj + OBJ_STATE + 1) |= 0x80;
        return;
    }
    if (!(U8(car + OBJ_FLAGS) & ON_SCREEN)) {
        U8(car + OBJ_FLAGS) |= ON_SCREEN | 8 | 2 | 1;
        U32(car + OBJ_TYPE) = 2;
        U8(car + OBJ_STATE) &= 0xDF;
        U16(car + OBJ_HITS) = 4;
        U16(car + OBJ_TIMER) = 0;
        U16(car + OBJ_STEPS) = 0;
        return;
    }
    if (I16(car + OBJ_HITS) > 0) {
        I32(PUSH_X) = (U8(car + OBJ_FACING) & 0x80) ? -1 : 1;
        object_save_box(car);
        int32_t dy;
        if (U8(car + OBJ_STATE) & 8) {                  /* bouncing: its body sinks, then rises */
            if (I16(car + OBJ_STEPS) == 6) {
                I32(car + OBJ_Y) -= 2;
                U16(car + OBJ_STEPS)++;
            }
            object_set_frame(car, stage_frames(PIECE_SET, 3));
            I32(PUSH_Y) = 2;
            int16_t s = I16(car + OBJ_STEPS);
            if (s >= 0 && s <= 2) {
                dy = -2;
                U16(car + OBJ_STEPS)++;
            } else if (s >= 3 && s <= 5) {
                dy = -4;
                U16(car + OBJ_STEPS)++;
            } else
                dy = -2;
            I32(car + OBJ_BOTTOM) += dy;
        } else {
            if (I16(car + OBJ_STEPS))
                I32(car + OBJ_Y) -= 2;
            object_set_frame(car, stage_frames(PIECE_SET, 3));
            dy = 0;
            U16(car + OBJ_STEPS) = 0;
        }
        if (U8(car + OBJ_FLAGS) & 0x20) {
            U8(car + OBJ_STATE) &= 0xDF;
            int32_t vx = I32(car + OBJ_SPEED_X);
            if (!(U8(car + OBJ_STATE) & 7)) {
                if (vx < -1)
                    I32(car + OBJ_SPEED_X) = -1;
                else if (vx > 1)
                    I32(car + OBJ_SPEED_X) = 1;
            }
        }
        ASM(LAYER_RENDER, car, 1, 3);
        I32(car + OBJ_X) += I32(PUSH_X);
        I32(car + OBJ_Y) += I32(PUSH_Y);
        object_set_frame(car, U32(car + OBJ_FRAME));
        if (I32(PLAYER + OBJ_BOTTOM) >= I32(car + OBJ_BOTTOM))
            object_hurt_player(car);
        object_set_frame(car, stage_frames(PIECE_SET, 3));
        object_spawn_at(w1, car, 0, dy, stage_frames(PIECE_SET, 0xE + I16(w1 + OBJ_TIMER)));
        U8(w1 + OBJ_TIMER) ^= 1;
        object_spawn_at(w2, car, 0, dy, stage_frames(PIECE_SET, 0xC + I16(w2 + OBJ_TIMER)));
        U8(w2 + OBJ_TIMER) ^= 1;
        object_spawn_at(obj, car, 0, dy, stage_frames(PIECE_SET, 0x10));
        object_spawn_at(a, car, 0, dy, stage_frames(PIECE_SET, 0x11));
    } else if (!(U8(car + OBJ_STATE) & 0x20)) {         /* wrecked */
        object_set_frame(car, stage_frames(PIECE_SET, 4));
        object_spawn_at(w1, car, 0, 0, stage_frames(PIECE_SET, 0xE));
        object_spawn_at(w2, car, 0, 0, stage_frames(PIECE_SET, 0xC));
        object_spawn(car, 0);
        U8(car + OBJ_STATE) |= 0x20;
        U32(car + OBJ_WRECK_TIME) = 0;
        I32(wreck + OBJ_AIM_X) = 0;
        I32(wreck + OBJ_AIM_Y) = -10;
        object_spawn_at(wreck, car, 0, 0, stage_frames(PIECE_SET, 0x19));
        object_spawn(wreck, 2);
        I32(wreck + OBJ_AIM_X) = I32(car + OBJ_SPEED_X) + 2;
        I32(wreck + OBJ_AIM_Y) = 0;
        object_spawn_at(wreck, car, 0, 0, stage_frames(PIECE_SET, 0x1A));
        object_spawn(wreck, 2);
        for (int i = 0; i < 3; i++) {
            I32(wreck + OBJ_AIM_X) = (int32_t)ASM0(RAND) % 0x11 - 8;
            I32(wreck + OBJ_AIM_Y) = -10;
            object_spawn_at(wreck, car, 0, 0, stage_frames(PIECE_SET, 0x1F));
            object_spawn(wreck, 2);
        }
    } else {
        U32(car + OBJ_WRECK_TIME)++;
        if (I32(car + OBJ_WRECK_TIME) > 0xB) {
            U32(obj + OBJ_TYPE)++;
            U8(car + OBJ_FLAGS) &= 0x7C;
            U8(a + OBJ_FLAGS) &= 0xF7;
            U8(obj + OBJ_FLAGS) &= 0xF7;
            U8(w1 + OBJ_FLAGS) &= 0xF7;
            U8(w2 + OBJ_FLAGS) &= 0xF7;
        }
    }
}

#define RIDER_SCRIPT    0x13CEA4

/* Enemy 0x11: the roller's rider on foot (the next object; the first is the roller, here only
   a frame he climbs into). A script (anim_run) says: drop (1), walk (2, 0x20 frames, two
   pixels a frame), mount (3: the roller shows), settle (4, 5); then it's a roller (0x12).
   Off the ground, he's gone. */
void enemy_11_roller_rider(uint32_t obj)
{
    uint32_t rider = obj + OBJ_SIZE;
    I32(PROBE_DX) = -0x10;
    I32(PROBE_W) = 6;
    I32(PROBE_H) = 0x10;
    I32(PROBE_DY) = -0x10;
    I32(PUSH_X) = 0;
    I32(PUSH_Y) = 0;
    if (object_despawn_off(obj, 0) & 0xFFFF) {
        roller_gone(obj, 0x12);
        return;
    }
    if (!(U8(obj + OBJ_FLAGS) & ON_SCREEN)) {
        if (!(U8(obj + OBJ_STATE + 1) & 0x40) && !(spawn_in_view(obj) & 0xFFFF))
            return;
        U32(PALETTE_TYPE) = U32(obj + OBJ_TYPE);
        set_type_band(obj);
        object_reset(obj, obj, 0x11, stage_frames(ROLLER_SET, 0x16), 0);
        U8(obj + OBJ_STATE + 1) |= 0x80;
        U8(obj + OBJ_FLAGS) |= ON_SCREEN;
        object_reset(rider, obj, 0x11, stage_frames(ROLLER_SET, 3), 4);
        U16(rider + OBJ_FLAGS) = 0;
        U8(rider + OBJ_FLAGS) |= ON_SCREEN | 8 | 2;
        U16(rider + OBJ_STATE) = 0;
        U32(rider + OBJ_SPEED_X) = 0;
        U32(rider + OBJ_SPEED_Y) = 0;
        U16(rider + OBJ_WEAPON) = 1;
        U16(rider + OBJ_DAMAGE) = 1;
        return;
    }
    if (I16(rider + OBJ_HITS) <= 0) {
        object_spawn(rider, 0);
        drop_random_item(rider);
        roller_gone(obj, 0x12);
        return;
    }
    uint8_t st = U8(obj + OBJ_STATE);
    if (st & 1) {                                       /* dropping */
        U32(rider + OBJ_SPEED_X) = 0;
        uint16_t hit = (uint16_t)ASM(LAYER_RENDER, rider, 1, 3);
        I32(rider + OBJ_Y) += I32(PUSH_Y);
        object_set_frame(rider, stage_frames(ROLLER_SET, 3));
        U32(obj + OBJ_X) = U32(rider + OBJ_X);
        U32(obj + OBJ_Y) = U32(rider + OBJ_Y);
        if (hit & 4) {
            U8(obj + OBJ_STATE) &= 0xFE;
            U32(obj + OBJ_ANIM_STEP)++;
        }
    } else if (st & 2) {                                /* walking */
        I32(PUSH_X) = (U8(rider + OBJ_FACING) & 0x80) ? -2 : 2;
        U32(rider + OBJ_SPEED_X) = 0;
        uint16_t hit = (uint16_t)ASM(LAYER_RENDER, rider, 1, 3);
        I32(rider + OBJ_X) += I32(PUSH_X);
        I32(rider + OBJ_Y) += I32(PUSH_Y);
        object_set_frame(rider, stage_frames(ROLLER_SET, (I16(rider + OBJ_STEPS) >> 2) & 3));
        U32(obj + OBJ_X) = U32(rider + OBJ_X);
        U32(obj + OBJ_Y) = U32(rider + OBJ_Y);
        U16(rider + OBJ_STEPS)++;
        if (!(hit & 4))
            roller_gone(obj, 0x12);
        else if (I16(rider + OBJ_STEPS) > 0x1F) {
            U8(obj + OBJ_STATE) &= 0xFD;
            U32(obj + OBJ_ANIM_STEP)++;
        }
    } else if (st & 0x1C) {                             /* mounting, settling */
        static const uint8_t first[3] = { 8, 0x12, 0x15 }, last[3] = { 0x27, 0xF, 0xF };
        int k = (st & 4) ? 0 : (st & 8) ? 1 : 2;
        U32(obj + OBJ_SPEED_X) = 0;
        uint16_t hit = (uint16_t)ASM(LAYER_RENDER, obj, 1, 3);
        I32(obj + OBJ_Y) += I32(PUSH_Y);
        int16_t s = I16(obj + OBJ_STEPS);
        object_set_frame(obj, stage_frames(ROLLER_SET, k == 2 ? 0x15 : first[k] + (s >> 2)));
        int32_t rf = 4;
        if (k == 2 && s >= 4 && s <= 0xF)
            rf = (s < 8 || s > 0xB) ? 5 : 6;
        roller_carry_frame(obj, rf);
        U16(obj + OBJ_STEPS)++;
        if (!(hit & 4))
            roller_gone(obj, 0x12);
        else if (I16(obj + OBJ_STEPS) > last[k]) {
            if (k < 2) {
                U8(obj + OBJ_STATE) &= k ? 0xF7 : 0xFB;
                U32(obj + OBJ_ANIM_STEP)++;
            } else {                                    /* a roller now */
                U8(obj + OBJ_STATE) &= 0xEF;
                U32(obj + OBJ_TYPE) = 0x12;
                U32(obj + OBJ_ANIM_STEP) = 0;
                U16(obj + OBJ_STEPS) = 0;
                U32(obj + OBJ_LAST_LEFT) = U32(obj + OBJ_EDGE);
            }
        }
    } else {
        ASM(ANIM_RUN, RIDER_SCRIPT, obj);
        switch ((uint16_t)(U16(ANIM_CMD) - 1)) {
        case 0:
            U8(obj + OBJ_FLAGS) &= 0xF7;
            U8(obj + OBJ_STATE) |= 1;
            U32(rider + OBJ_SPEED_Y) = 0;
            break;
        case 1:
            U8(obj + OBJ_STATE) |= 2;
            U16(rider + OBJ_STEPS) = 0;
            break;
        case 2:
            U8(obj + OBJ_FLAGS) |= 8;
            U8(obj + OBJ_FACING) = U8(rider + OBJ_FACING);
            U32(obj + OBJ_X) = U32(rider + OBJ_MOUNT_X);
            U32(obj + OBJ_Y) = U32(rider + OBJ_MOUNT_Y);
            U16(obj + OBJ_STEPS) = 0;
            object_set_frame(obj, stage_frames(ROLLER_SET, 8));
            roller_carry_frame(obj, 4);
            U8(obj + OBJ_STATE) |= 4;
            break;
        case 3:
            U16(obj + OBJ_STEPS) = 0;
            U8(obj + OBJ_STATE) |= 8;
            break;
        case 4:
            U16(obj + OBJ_STEPS) = 0;
            U8(obj + OBJ_STATE) |= 0x10;
            break;
        }
    }
    object_hurt_player(rider);
}

#define DROP_BLOCKS     0x13D8A4    /* 8 words: the floor blocks a crane drops its crusher on */

static int drop_block(uint16_t block)
{
    for (int i = 0; i < 8; i++)
        if (U16(DROP_BLOCKS + 2 * i) == block)
            return 1;
    return 0;
}

/* Enemy 5: a crane carrying a crusher, 13 objects: its head (the first), a cable of eight
   pieces, the crusher (+9, enemy 6), its body (+10, hit and hurting) and two claws (+11, +12).
   It patrols between its range's ends bobbing; on a block boundary, now and then, if both its
   edges are over drop blocks (looking down 0xA0), it lets go: it turns, opens its claws, the
   crusher falls (state 2 then the crusher's own), the cable paying out after it (0x40 at
   most); far enough down it hauls it back up (1) to where it started. Wrecked, it explodes and
   the cable goes a piece a frame. Its energy: 4. */
void enemy_05_crane(uint32_t obj)
{
    uint32_t cable = obj + OBJ_SIZE, crusher = obj + 9 * OBJ_SIZE, crane = obj + 10 * OBJ_SIZE;
    uint32_t left = obj + 11 * OBJ_SIZE, right = obj + 12 * OBJ_SIZE;
    if (object_despawn_off(crane, obj) & 0xFFFF) {
        U8(obj + OBJ_FLAGS) |= 0x40;
        return;
    }
    if (!(U8(crane + OBJ_FLAGS) & ON_SCREEN)) {
        if (!(spawn_in_view(obj) & 0xFFFF))
            return;
        set_type_band(obj);
        object_reset(crane, obj, 5, stage_frames(CRUSHER_SET, 0), 4);
        U16(crane + OBJ_STATE) = 0;
        U8(crane + OBJ_FLAGS) |= ON_SCREEN | 8 | 2;
        U16(crane + OBJ_WEAPON) = 1;
        U16(crane + OBJ_DAMAGE) = 4;
        object_reset(obj, obj, 5, stage_frames(CRUSHER_SET, 2), 0);
        U8(obj + OBJ_FLAGS) |= 8;
        object_reset(crusher, obj, 6, stage_frames(CRUSHER_SET, 6), 4);
        U16(crusher + OBJ_WEAPON) = 1;
        U16(crusher + OBJ_DAMAGE) = 4;
        return;
    }
    if (I16(crane + OBJ_HITS) <= 0) {
        if (U8(crane + OBJ_STATE) & 8) {                /* the cable's all gone */
            U16(crane + OBJ_FLAGS) = 0;
            U16(left + OBJ_FLAGS) = 0;
            U16(right + OBJ_FLAGS) = 0;
            if (I16(crusher + OBJ_HITS) > 0) {
                if (!(U8(crusher + OBJ_STATE) & 6)) {
                    U32(crusher + OBJ_X) = U32(obj + OBJ_X);
                    U32(crusher + OBJ_Y) = U32(obj + OBJ_Y);
                    object_set_frame(crusher, stage_frames(CRUSHER_SET, 6));
                }
                U16(crusher + OBJ_STATE) = 0;
                U8(crusher + OBJ_FLAGS) |= 0x48;
            }
        } else if (U8(crane + OBJ_FLAGS) & 8) {
            object_spawn(crane, 0);
            drop_random_item(crane);
            U8(crane + OBJ_FLAGS2) = 0;
            U8(crane + OBJ_FLAGS) &= 0x80;
            U16(crane + OBJ_STATE) = 0;
            U16(obj + OBJ_FLAGS) = 0;
            U8(obj + OBJ_FLAGS) |= 0x40;
        } else if (I16(crusher + OBJ_HITS) > 0) {
            uint32_t tmp = LOCALS(0x110);    /* where the original's is: 0x100 below its frame */
            int k;
            for (k = 0; k < 8; k++) {
                uint32_t piece = cable + k * OBJ_SIZE;
                if (U8(piece + OBJ_FLAGS) & 8) {
                    I32(tmp + OBJ_X) = I32(crane + OBJ_X);
                    I32(tmp + OBJ_Y) = I32(crane + OBJ_LAST_TOP);
                    object_spawn(tmp, 5);
                    I32(crane + OBJ_LAST_TOP) += 8;
                    U16(piece + OBJ_FLAGS) = 0;
                    break;
                }
            }
            FREE(0x110);
            if (k == 8)
                U8(crane + OBJ_STATE) |= 8;
        } else
            U8(crane + OBJ_STATE) |= 8;
        return;
    }
    if (I16(crusher + OBJ_HITS) > 0) {
        for (int k = 0; k < 8; k++)
            U8(cable + k * OBJ_SIZE + OBJ_FLAGS) &= 0xF7;
        U8(crusher + OBJ_FLAGS) |= 8;
    }
    object_set_frame(crane, stage_frames(CRUSHER_SET, 0));
    if (!(U8(crusher + OBJ_STATE) & 4)) {               /* patrolling */
        U8(crusher + OBJ_FLAGS) &= 0xF7;
        if (I32(crane + OBJ_X) > I32(obj + OBJ_RANGE_RIGHT))
            U8(crane + OBJ_FACING) = 0x80;
        else if (I32(crane + OBJ_X) < I32(obj + OBJ_RANGE_LEFT))
            U8(crane + OBJ_FACING) = 0;
        I32(crane + OBJ_Y) += (U8(crane + OBJ_TIMER) & 1) ? -1 : 1;
        I32(crane + OBJ_X) += (U8(crane + OBJ_FACING) & 0x80) ? -1 : 1;
        object_set_frame(crane, stage_frames(CRUSHER_SET, 1));
        U16(crane + OBJ_TIMER)++;
        if ((U32(crane + OBJ_X) & 0xFFF0) == U32(crane + OBJ_X) && (int32_t)ASM0(RAND) % 3 == 0)
            for (int32_t dy = 0; dy != 0xA0; dy += 8) {
                int32_t y = I32(crane + OBJ_BOTTOM) + 1 + dy;
                uint16_t lb = (uint16_t)map_get_block(I32(crane + OBJ_LEFT), y, 1);
                uint16_t rb = (uint16_t)map_get_block(I32(crane + OBJ_RIGHT), y, 1);
                if (drop_block(lb) && drop_block(rb)) {
                    U16(crane + OBJ_STEPS) = 0;
                    U8(crusher + OBJ_STATE) |= 6;
                    U32(crusher + OBJ_X) = U32(crane + OBJ_X);
                    U32(crusher + OBJ_Y) = U32(crane + OBJ_Y);
                    U32(left + OBJ_X) = U32(crane + OBJ_X);
                    U32(left + OBJ_Y) = U32(crane + OBJ_Y);
                    U8(left + OBJ_FACING) = 0x80;
                    U32(right + OBJ_X) = U32(crane + OBJ_X);
                    U32(right + OBJ_Y) = U32(crane + OBJ_Y);
                    U8(right + OBJ_FACING) = 0;
                }
            }
    } else if (U8(crusher + OBJ_STATE) & 2) {           /* letting go */
        int16_t s = I16(crane + OBJ_STEPS);
        if (s >= 0 && s <= 3) {
            object_set_frame(crane, stage_frames(CRUSHER_SET, 0));
            U16(crane + OBJ_STEPS)++;
        } else if (s >= 4 && s <= 7) {
            if (s == 4)
                U8(crane + OBJ_FACING) ^= 0x80;
            U8(crusher + OBJ_FLAGS) &= 0xF7;
            object_set_frame(crane, stage_frames(CRUSHER_SET, 1));
            U16(crane + OBJ_STEPS)++;
        } else if (s >= 8 && s <= 0x13) {
            if (s == 8)
                U8(crane + OBJ_FACING) ^= 0x80;
            U8(left + OBJ_FLAGS) |= 8;
            U8(right + OBJ_FLAGS) |= 8;
            object_set_frame(crane, stage_frames(CRUSHER_SET, 0));
            object_set_frame(left, stage_frames(CRUSHER_SET, 0xB + (s >> 2) - 2));
            object_set_frame(right, stage_frames(CRUSHER_SET, 0xB + (s >> 2) - 2));
            U16(crane + OBJ_STEPS)++;
        } else {
            U8(crusher + OBJ_STATE) &= 0xFD;
            U8(crusher + OBJ_FLAGS) |= 0x42;
            U8(left + OBJ_FLAGS) &= 0xF7;
            U8(right + OBJ_FLAGS) &= 0xF7;
        }
    } else if ((U8(crusher + OBJ_STATE) & 1) && I16(crusher + OBJ_HITS) > 0) {   /* hauling */
        if (I32(crusher + OBJ_SPEED_Y) > 0) {
            I32(crane + OBJ_Y) += I32(crusher + OBJ_SPEED_Y);
            object_set_frame(crane, U32(crane + OBJ_FRAME));
            U32(crusher + OBJ_SPEED_Y)--;
        } else {
            if (I32(crane + OBJ_Y) > I32(obj + OBJ_SPAWN_Y))
                U32(crane + OBJ_Y)--;
            else
                U32(crane + OBJ_Y) = U32(obj + OBJ_SPAWN_Y);
            object_set_frame(crane, stage_frames(CRUSHER_SET, 0));
            I32(crusher + OBJ_Y) -= 2;
            if (I32(crusher + OBJ_Y) <= I32(crane + OBJ_Y)) {
                U32(crusher + OBJ_X) = U32(crane + OBJ_X);
                U32(crusher + OBJ_Y) = U32(crane + OBJ_Y);
            }
            object_set_frame(crusher, stage_frames(CRUSHER_SET, 6));
            if (U32(crane + OBJ_Y) == U32(obj + OBJ_SPAWN_Y) &&
                U32(crusher + OBJ_Y) == U32(crane + OBJ_Y)) {
                U8(crusher + OBJ_STATE) &= 0xFA;
                U8(crusher + OBJ_FLAGS) &= 0xBD;
            }
        }
    }
    if (I16(crusher + OBJ_HITS) > 0) {                  /* the cable down to the crusher */
        int32_t d = I32(crusher + OBJ_Y) - I32(crane + OBJ_Y);
        if (d > 0x40) {
            I32(crane + OBJ_Y) += d - 0x40;
            object_set_frame(crane, U32(crane + OBJ_FRAME));
        }
        if (I32(crane + OBJ_Y) - I32(obj + OBJ_SPAWN_Y) > 0x80)
            U8(crusher + OBJ_STATE) |= 1;
        for (int k = 0; k < 8; k++) {
            uint32_t piece = cable + k * OBJ_SIZE;
            if (I32(crane + OBJ_Y) + 8 * k < I32(crusher + OBJ_Y)) {
                U8(piece + OBJ_FLAGS) |= 8;
                U32(piece + OBJ_X) = U32(crane + OBJ_X);
                I32(piece + OBJ_Y) = I32(crane + OBJ_Y) + 8 * k;
                U8(piece + OBJ_FACING) = U8(crane + OBJ_FACING);
                object_set_frame(piece, stage_frames(CRUSHER_SET, 7));
            }
        }
    }
    U32(obj + OBJ_X) = U32(crane + OBJ_X);
    U32(obj + OBJ_Y) = U32(crane + OBJ_Y);
    U16(obj + OBJ_TIMER)++;
    if (I16(obj + OBJ_TIMER) > 3)
        U16(obj + OBJ_TIMER) = 0;
    object_set_frame(obj, stage_frames(CRUSHER_SET, 2 + I16(obj + OBJ_TIMER)));
    U32(crane + OBJ_LAST_TOP) = U32(crane + OBJ_Y);
    object_hurt_player(crane);
}

#define BREAK_BLOCKS    0x13E6E8    /* 12 words: the blocks a breaking floor puffs and crumbles at */
#define BREAK_EDGES_L   0x13E700    /* 14 triples: a block left of it, what it and the gap's left
                                       block become */
#define BREAK_EDGES_R   0x13E754    /* 16 triples: the same on the right */

static int break_block(uint16_t block)
{
    for (int i = 0; i < 12; i++)
        if (U16(BREAK_BLOCKS + 2 * i) == block)
            return 1;
    return 0;
}

/* A puff of smoke (type 4) at a spot, and maybe a piece (type 1) thrown up from it. */
static void break_puff(int32_t x, int32_t y, int piece)
{
    I32(SPAWNER + OBJ_X) = x;
    I32(SPAWNER + OBJ_Y) = y;
    I32(SPAWNER + OBJ_AIM_X) = 0;
    I32(SPAWNER + OBJ_AIM_Y) = 0;
    object_spawn(SPAWNER, 4);
    if (!piece)
        return;
    I32(SPAWNER + OBJ_X) = x;
    I32(SPAWNER + OBJ_Y) = y;
    I32(SPAWNER + OBJ_AIM_X) = (int32_t)ASM0(RAND) % 0xF - 7;
    I32(SPAWNER + OBJ_AIM_Y) = -5;
    U32(SPAWNER + OBJ_FRAME) = stage_frames(EFFECT_SET, 0x13 + (int32_t)ASM0(RAND) % 2 + 1);
    object_spawn(SPAWNER, 1);
}

/* Edge blocks: where the block at x matches a triple, it and the one at to become the rest. */
static void break_edge(int32_t x, int32_t to, int32_t y, uint32_t table, int n)
{
    uint16_t b = (uint16_t)map_get_block(x, y, 1);
    for (int i = 0; i < n; i++)
        if (U16(table + 6 * i) == b) {
            map_set_block(x, y, 1, U16(table + 6 * i + 2));
            map_set_block(to, y, 1, U16(table + 6 * i + 4));
            return;
        }
}

/* Enemy 0xD: a floor that breaks, 0x20 wide and 0x40 deep, three objects (the first and the
   next two) for its falling chunks. X on it (in its range, above it, not mid-move), it shakes
   (sound 0x35): it puffs at both its sides (two frames, rows 0x20 apart), waits, crumbles
   with pieces flying, waits; then the map loses it (its edges patched) and the chunks fall
   until they're off the screen. */
void enemy_0D_breaking_floor(uint32_t obj)
{
    uint32_t p0 = obj, p1 = obj + OBJ_SIZE;
    int32_t sx = I32(obj + OBJ_SPAWN_X), sy = I32(obj + OBJ_SPAWN_Y);
    I32(PROBE_W) = 4;
    I32(PROBE_DX) = -0x10;
    I32(PROBE_H) = 3;
    I32(PROBE_DY) = -3;
    I32(PUSH_X) = 0;
    I32(PUSH_Y) = 0;
    if (!(U8(obj + OBJ_FLAGS) & ON_SCREEN)) {
        if (I32(PLAYER + OBJ_X) < I32(obj + OBJ_RANGE_LEFT) ||
            I32(PLAYER + OBJ_X) > I32(obj + OBJ_RANGE_RIGHT) ||
            I32(PLAYER + OBJ_Y) >= sy || (U8(PLAYER + 0x80) & 0x1F))
            return;
        U32(PALETTE_TYPE) = U32(obj + OBJ_TYPE);
        set_type_band(obj);
        static const int8_t dx[3] = { -8, 8, 0x20 }, frame[3] = { 0x1A, 0x1B, 0x1A };
        for (int i = 0; i < 3; i++) {
            uint32_t p = obj + i * OBJ_SIZE;
            U16(p + OBJ_HITS) = 0;
            U16(p + OBJ_GIVE) = 0;
            I32(p + OBJ_X) = sx + dx[i];
            I32(p + OBJ_Y) = sy;
            U8(p + OBJ_FACING) = i == 2 ? 0x80 : 0;
            U16(p + OBJ_TIMER) = 0;
            if (i == 0)
                U16(p + OBJ_STEPS) = 0;
            U16(p + OBJ_STATE) = 0;
            if (i)
                U16(p + OBJ_FLAGS) = 0;
            object_set_frame(p, stage_frames(EFFECT_SET, frame[i]));
        }
        U8(obj + OBJ_FLAGS) |= ON_SCREEN;
        ASM(SOUND_PLAY, 0x35);
        return;
    }
    int16_t t = I16(p0 + OBJ_TIMER);
    if (t == 0 || t == 0x18) {                          /* puffs; crumbling */
        /* (as the original, the spot and step read again for the right side: a spawn can take
           this object's own slot if it isn't marked in use) */
        int crumble = t == 0x18;
        int32_t s = I16(p0 + OBJ_STEPS) << 4;
        int32_t x = I32(obj + OBJ_SPAWN_X) - s, y0 = I32(obj + OBJ_SPAWN_Y) + s;
        for (int32_t y = y0; y < y0 + 0x40; y += crumble ? 0x10 : 0x20)
            if (break_block((uint16_t)map_get_block(x, y, 1)))
                break_puff(crumble ? x + 0x10 : x, y, crumble);
        s = I16(p0 + OBJ_STEPS) << 4;
        x = I32(obj + OBJ_SPAWN_X) + 0x20 + s;
        y0 = I32(obj + OBJ_SPAWN_Y) + s;
        for (int32_t y = y0; y < y0 + 0x40; y += 0x20)
            if (break_block((uint16_t)map_get_block(x, y, 1)))
                break_puff(crumble ? x - 0x10 : x, y, crumble);
        U16(p0 + OBJ_STEPS)++;
        if (I16(p0 + OBJ_STEPS) > 1) {
            U16(p0 + OBJ_TIMER)++;
            U16(p0 + OBJ_STEPS) = 0;
        }
    } else if (t <= 0x24) {                            /* waiting */
        if (t == 0x24) {                                /* gone from the map */
            for (int32_t y = sy - 0x10; y < sy + 0x30; y += 0x10)
                for (int32_t x = sx; x < sx + 0x20; x += 0x10)
                    map_set_block(x, y, 1, 0);
            for (int32_t y = sy - 0x10; y < sy + 0x30; y += 0x10)
                break_edge(sx - 0x10, sx, y, BREAK_EDGES_L, 14);
            for (int32_t y = sy - 0x10; y < sy + 0x30; y += 0x10)
                break_edge(sx + 0x20, sx + 0x10, y, BREAK_EDGES_R, 16);
            for (int i = 0; i < 3; i++)
                U8(obj + i * OBJ_SIZE + OBJ_FLAGS) |= 8;
        }
        U16(p0 + OBJ_TIMER)++;
    } else {                                            /* falling */
        ASM(LAYER_RENDER, p1, 1, 3);
        for (int i = 0; i < 3; i++) {
            uint32_t p = obj + i * OBJ_SIZE;
            I32(p + OBJ_Y) += I32(PUSH_Y);
            object_set_frame(p, U32(p + OBJ_FRAME));
        }
        if (I32(CAMERA_Y) + 0xC8 < I32(p0 + OBJ_TOP))
            for (int i = 0; i < 3; i++) {
                U16(obj + i * OBJ_SIZE + OBJ_STATE) = 0;
                U16(obj + i * OBJ_SIZE + OBJ_FLAGS) = 0;
            }
    }
}

#define GUNNER_STEPS    0x13D048    /* 6 dwords: the gunner's frames, a step each two frames */

/* Enemy 1: an armoured car, nine objects: two body parts (the first, +1), two wheels (+2, +3),
   the car (+4, hit and hurting), its turret (+5, turned toward X), a gunner (+6), his shot
   (+7, type 4) and its exhaust (+8). It drives the way it faces; once X is 0x40 behind it, it
   stops, turns (its parts hidden while it does) and drives off the other way. Now and then
   with X ahead the gunner rises and fires. Wrecked, it bursts (the gunner thrown up, three
   pieces) and after 12 frames turns into the next type. */
void enemy_01_gun_car(uint32_t obj)
{
    uint32_t p1 = obj + OBJ_SIZE, w1 = obj + 2 * OBJ_SIZE, w2 = obj + 3 * OBJ_SIZE;
    uint32_t car = obj + 4 * OBJ_SIZE, turret = obj + 5 * OBJ_SIZE;
    uint32_t gunner = obj + 6 * OBJ_SIZE, shot = obj + 7 * OBJ_SIZE, exhaust = obj + 8 * OBJ_SIZE;
    I32(PROBE_W) = 6;
    I32(PROBE_DX) = -0x10;
    I32(PROBE_H) = 5;
    I32(PROBE_DY) = -5;
    I32(PUSH_X) = 0;
    I32(PUSH_Y) = 0;
    if (!(U8(obj + OBJ_STATE) & 4)) {
        if (object_despawn_off(car, obj) & 0xFFFF) {
            U8(obj + OBJ_FLAGS) |= 0x40;
            return;
        }
    } else if (!(U8(obj + OBJ_STATE) & 1) && (object_despawn_off(car, obj) & 0xFFFF)) {
        object_clear(car);
        object_clear(obj);
        object_clear(p1);
        object_clear(w1);
        object_clear(w2);
        object_clear(turret);
        object_clear(gunner);
        object_clear(exhaust);
        U8(obj + OBJ_STATE + 1) |= 0x80;
        return;
    }
    if (!(U8(car + OBJ_FLAGS) & ON_SCREEN)) {
        if (!(U8(obj + OBJ_STATE) & 1) && !(spawn_in_view(obj) & 0xFFFF))
            return;
        set_type_band(obj);
        U8(car + OBJ_FLAGS) |= ON_SCREEN | 8 | 2;
        U16(car + OBJ_STATE) = 0;
        U16(car + OBJ_WEAPON) = 3;
        U16(car + OBJ_DAMAGE) = 2;
        object_reset(car, obj, 1, stage_frames(PIECE_SET, 0), 5);
        static const uint8_t part[7] = { 1, 2, 0, 3, 5, 6, 8 }, frame[7] = {
            0xE, 0xE, 0xC, 0xC, 0x12, 0x16, 0x1E };
        for (int i = 0; i < 7; i++) {
            uint32_t p = obj + part[i] * OBJ_SIZE;
            U8(p + OBJ_FLAGS) |= part[i] == 8 ? ON_SCREEN : ON_SCREEN | 8;
            object_reset(p, obj, 1, stage_frames(PIECE_SET, frame[i]), 0);
        }
        return;
    }
    if (I16(car + OBJ_HITS) > 0 || (U8(car + OBJ_STATE) & 4)) {
        object_save_box(obj);
        object_save_box(p1);
        object_save_box(w2);
        object_save_box(w1);
        object_save_box(car);
        object_save_box(turret);
        object_save_box(gunner);
        uint8_t st = U8(car + OBJ_STATE);
        int left = U8(car + OBJ_FACING) & 0x80;
        if (st & 3) {                                   /* turning */
            int16_t s = I16(car + OBJ_STEPS);
            if (s == 0) {
                U8(car + OBJ_STATE) |= 4;
                static const uint8_t hide[7] = { 0, 1, 2, 3, 5, 6, 8 };
                for (int i = 0; i < 7; i++)
                    U8(obj + hide[i] * OBJ_SIZE + OBJ_FLAGS) &= 0xF7;
                object_set_frame(car, stage_frames(PIECE_SET, 1));
            } else if (s == 2) {
                if ((st & 1) && !left)
                    U8(car + OBJ_FACING) = 0x80;
                else if ((st & 2) && left)
                    U8(car + OBJ_FACING) = 0;
            } else if (s == 4)
                object_set_frame(car, stage_frames(PIECE_SET, 0));
            U16(car + OBJ_STEPS)++;
            if (I16(car + OBJ_STEPS) > 0xA && (U8(car + OBJ_STEPS) & 1))
                I32(PUSH_X) = (U8(car + OBJ_STATE) & 1) ? -1 : 1;
            st = U8(car + OBJ_STATE);
            int32_t vx = I32(car + OBJ_SPEED_X);
            if (((st & 1) && vx <= 0) || ((st & 2) && vx >= 0)) {
                U8(car + OBJ_STATE) &= 0xF8;
                U16(car + OBJ_STEPS) = 0;
                for (int i = 0; i < 7; i++)
                    if (i != 4)
                        U8(obj + i * OBJ_SIZE + OBJ_FLAGS) |= 8;
            }
        } else if (I16(car + OBJ_STEPS) >= 4 && !(U8(obj + OBJ_STATE) & 1)) {
            int32_t d = I32(car + OBJ_X) - I32(PLAYER + OBJ_X);
            if (!left && d > 0x40) {
                U8(car + OBJ_STATE) |= 1;
                U16(car + OBJ_STEPS) = 0;
            } else if (left && d < -0x40) {
                U8(car + OBJ_STATE) |= 2;
                U16(car + OBJ_STEPS) = 0;
            } else
                I32(PUSH_X) = left ? -1 : 1;
            if (U8(exhaust + OBJ_STEPS) & 1)            /* the exhaust puffs every other frame */
                U8(exhaust + OBJ_FLAGS) |= 8;
            else
                U8(exhaust + OBJ_FLAGS) &= 0xF7;
            U8(exhaust + OBJ_STEPS) ^= 1;
        } else {
            I32(PUSH_X) = left ? -1 : 1;
            U16(car + OBJ_STEPS)++;
        }
        if (!(U8(car + OBJ_STATE) & 0x10)) {            /* X ahead: sometimes the gunner rises */
            int32_t px = I32(PLAYER + OBJ_X), x = I32(car + OBJ_X);
            if ((U8(car + OBJ_FACING) & 0x80) ? px < x : px > x)
                if (!(ASM0(RAND) & 0x7F)) {
                    U8(car + OBJ_STATE) |= 0x10;
                    U16(gunner + OBJ_STEPS) = 0;
                }
        } else if (I16(gunner + OBJ_STEPS) < 0xC) {
            int16_t s = I16(gunner + OBJ_STEPS);
            U32(gunner + OBJ_FRAME) = stage_frames(PIECE_SET, 0x16 + I32(GUNNER_STEPS + (s >> 1) * 4));
            if (s == 3) {                               /* fires */
                U8(shot + OBJ_FLAGS) |= 0x40;
                U32(shot + OBJ_TYPE) = 4;
                object_spawn_at(shot, car, 0, 0, stage_frames(PIECE_SET, 0x1D));
                U16(shot + OBJ_DAMAGE) = 1;
            }
            U16(gunner + OBJ_STEPS)++;
        } else if (!(U8(shot + OBJ_FLAGS) & 0x40))
            U8(car + OBJ_STATE) &= 0xEF;
        if ((U8(obj + OBJ_STATE) & 1) && !(U8(obj + OBJ_STATE) & 2)) {
            I32(car + OBJ_SPEED_X) = 0;
            I32(PUSH_X) = 0;
        }
        if (U8(car + OBJ_FLAGS) & 0x20) {
            U8(car + OBJ_STATE) &= 0xDF;
            int32_t vx = I32(car + OBJ_SPEED_X);
            if (!(U8(car + OBJ_STATE) & 7)) {
                if (vx < -2)
                    I32(car + OBJ_SPEED_X) = -2;
                else if (vx > 2)
                    I32(car + OBJ_SPEED_X) = 2;
            }
        }
        if ((ASM(LAYER_RENDER, car, 1, 1) & 4) && (U8(obj + OBJ_STATE) & 1))
            U8(obj + OBJ_STATE) &= 0xFC;
        I32(car + OBJ_X) += I32(PUSH_X);
        I32(car + OBJ_Y) += I32(PUSH_Y);
        object_set_frame(car, U32(car + OBJ_FRAME));
        object_hurt_player(car);
        if (U8(car + OBJ_STATE) & 4)
            return;
        object_set_frame(car, stage_frames(PIECE_SET, 2));
        int still = U8(obj + OBJ_STATE) & 1;
        object_spawn_at(w1, car, 0, 0,
                        stage_frames(PIECE_SET, 0xE + (still ? 0 : I16(w1 + OBJ_TIMER))));
        U8(w1 + OBJ_TIMER) ^= 1;
        object_spawn_at(w2, car, 0, 0,
                        stage_frames(PIECE_SET, 0xC + (still ? 0 : I16(w2 + OBJ_TIMER))));
        U8(w2 + OBJ_TIMER) ^= 1;
        object_spawn_at(obj, car, 0, 0, stage_frames(PIECE_SET, 0x10));
        object_spawn_at(p1, car, 0, 0, stage_frames(PIECE_SET, 0x11));
        object_spawn_at(exhaust, car, 0, 0, stage_frames(PIECE_SET, 0x1E));
        object_spawn_at(gunner, car, 0, 0, U32(gunner + OBJ_FRAME));
        int32_t px = I32(PLAYER + OBJ_X), f;             /* the turret toward X */
        if (!(U8(car + OBJ_FACING) & 0x80))
            f = px > I32(car + OBJ_RIGHT) ? 0x12 : px > I32(car + OBJ_X) ? 0x13 :
                px < I32(car + OBJ_LEFT) ? 0x15 : 0x14;
        else
            f = px < I32(car + OBJ_LEFT) ? 0x12 : px < I32(car + OBJ_X) ? 0x13 :
                px > I32(car + OBJ_RIGHT) ? 0x15 : 0x14;
        U32(turret + OBJ_FRAME) = stage_frames(PIECE_SET, f);
        object_spawn_at(turret, car, 0, 0, U32(turret + OBJ_FRAME));
    } else if (!(U8(car + OBJ_STATE) & 0x20)) {         /* wrecked */
        U8(turret + OBJ_FLAGS) &= 0xF7;
        U8(gunner + OBJ_FLAGS) &= 0xF7;
        U8(exhaust + OBJ_FLAGS) &= 0xF7;
        object_spawn(car, 0);
        U8(car + OBJ_STATE) |= 0x20;
        U32(car + OBJ_WRECK_TIME) = 0;
        object_set_frame(car, stage_frames(PIECE_SET, 3));
        object_spawn_at(w1, car, 0, 0, stage_frames(PIECE_SET, 0xE));
        object_spawn_at(w2, car, 0, 0, stage_frames(PIECE_SET, 0xC));
        I32(gunner + OBJ_AIM_X) = 0;
        I32(gunner + OBJ_AIM_Y) = -10;
        object_spawn(gunner, 1);
        for (int i = 0; i < 3; i++) {
            I32(exhaust + OBJ_X) = I32(car + OBJ_X) + (int32_t)ASM0(RAND) % 0x41 - 0x20;
            I32(exhaust + OBJ_Y) = I32(car + OBJ_Y);
            I32(exhaust + OBJ_AIM_X) = I32(car + OBJ_SPEED_X) + (int32_t)ASM0(RAND) % 0x21 - 0x10;
            I32(exhaust + OBJ_AIM_Y) = (int32_t)ASM0(RAND) % 0x14 - 0x14;
            U32(exhaust + OBJ_FRAME) = stage_frames(PIECE_SET, 0x1F);
            object_spawn(exhaust, 2);
        }
    } else {
        U32(car + OBJ_WRECK_TIME)++;
        if (I32(car + OBJ_WRECK_TIME) > 0xB) {
            U8(car + OBJ_FLAGS) &= 0x7D;
            U32(obj + OBJ_TYPE)++;
        }
    }
}

#define CANNON_SCRIPT   0x13AFB8    /* the wall cannon's animation script */

/* The wall cannon's shots: from one of its four muzzles (pairs of x, y at +0x49), facing left. */
static void cannon_fire(uint32_t body, int muzzle, uint32_t type)
{
    I32(SPAWNER + OBJ_X) = I32(body + 0x49 + 8 * muzzle);
    I32(SPAWNER + OBJ_Y) = I32(body + 0x4D + 8 * muzzle);
    U8(SPAWNER + OBJ_FACING) = 0x80;
    object_spawn(SPAWNER, type);
}

/* Enemy 0x1A (and 0x67, the same in a wall that opens): a cannon of four objects: a hatch (the
   first), the cannon (+1, hit and hurting), its barrel (+2) and its recoil (+3). Its script says
   when it rises out of the hatch (state 1), opens it (2) or shuts it (0x10), recoils (4) and
   settles (8), and fires: a shell (0x10) from a muzzle at random, or two bombs (0x11).
   Destroyed (16 hits), it bursts and maybe drops an item; as 0x67 the wall around it then
   opens, 0x10 to 0x30 blocks wider every 4 frames, with smoke at its edges. */
void enemy_1A_gun_volt(uint32_t obj)
{
    uint32_t body = obj + OBJ_SIZE, barrel = obj + 2 * OBJ_SIZE, recoil = obj + 3 * OBJ_SIZE;
    if (I16(body + OBJ_HITS) > 0 && (object_despawn_off(body, obj) & 0xFFFF)) {
        U8(obj + OBJ_FLAGS) |= 0x40;
        return;
    }
    if (!(U8(body + OBJ_FLAGS) & ON_SCREEN)) {
        if (!(spawn_in_view(obj) & 0xFFFF))
            return;
        U32(PALETTE_TYPE) = U32(obj + OBJ_TYPE);
        set_type_band(obj);
        uint32_t type = U32(PALETTE_TYPE);
        object_reset(body, obj, type, stage_frames(SHOT_SET, 0), 0x10);
        object_reset(obj, obj, type, stage_frames(SHOT_SET, 1), 0);
        object_reset(barrel, obj, type, stage_frames(SHOT_SET, 6), 0);
        object_reset(recoil, obj, type, stage_frames(SHOT_SET, 0xA), 0);
        U8(body + OBJ_FLAGS) |= ON_SCREEN | 8 | 2;
        U8(obj + OBJ_FLAGS) |= 8;
        U8(barrel + OBJ_FLAGS) |= 8;
        U16(body + OBJ_WEAPON) = 3;
        U16(body + OBJ_DAMAGE) = 3;
        return;
    }
    if (I16(body + OBJ_HITS) > 0) {
        uint8_t st = U8(body + OBJ_STATE);
        if (st & 1) {                                   /* rising out of the hatch */
            I32(body + OBJ_X) = I32(obj + 0x3D);
            I32(body + OBJ_Y) = I32(obj + 0x45) + I16(body + OBJ_STEPS);
            object_set_frame(body, stage_frames(SHOT_SET, 0));
            object_spawn_at(barrel, body, 0, 0, stage_frames(SHOT_SET, 6));
            object_spawn_at(recoil, body, 0, 0, U32(recoil + OBJ_FRAME));
            U16(body + OBJ_STEPS)++;
            if (I16(body + OBJ_STEPS) > 4)
                U8(body + OBJ_STATE) &= 0xFE;
        } else if (st & 0x12) {                         /* the hatch opening, or shutting */
            int16_t s = I16(obj + OBJ_STEPS);
            U16(obj + OBJ_STEPS) += (st & 2) ? 1 : -1;
            object_set_frame(obj, stage_frames(SHOT_SET, 1 + s));
            I32(body + OBJ_X) = I32(obj + 0x3D);
            I32(body + OBJ_Y) = I32(obj + 0x45);
            object_set_frame(body, U32(body + OBJ_FRAME));
            object_spawn_at(barrel, body, 0, 0, stage_frames(SHOT_SET, 6));
            object_spawn_at(recoil, body, 0, 0, U32(recoil + OBJ_FRAME));
            if (st & 2) {
                if (I16(obj + OBJ_STEPS) > 4)
                    U8(body + OBJ_STATE) &= 0xFD;
            } else if (I16(obj + OBJ_STEPS) < 0)
                U8(body + OBJ_STATE) &= 0xEF;
        } else if (st & 4) {                            /* recoiling */
            int16_t s = I16(barrel + OBJ_STEPS);
            U16(barrel + OBJ_STEPS)++;
            I32(body + OBJ_X) += s < 3 ? -1 : 1;
            U16(barrel + OBJ_STEPS)++;
            object_set_frame(body, U32(body + OBJ_FRAME));
            int16_t b = I16(barrel + OBJ_STEPS);
            object_spawn_at(barrel, body, 0, 0, stage_frames(SHOT_SET, 6 + (b >> 1)));
            if (b < 6) {
                object_spawn_at(recoil, body, 0, 0, stage_frames(SHOT_SET, 0xA + (b >> 1)));
                U8(recoil + OBJ_FLAGS) |= 8;
            } else
                object_spawn_at(recoil, body, 0, 0, stage_frames(SHOT_SET, 0xC));
            if (I16(barrel + OBJ_STEPS) > 5)
                U8(body + OBJ_STATE) &= 0xFB;
        } else if (st & 8) {                            /* settling */
            int16_t s = I16(barrel + OBJ_STEPS);
            U16(barrel + OBJ_STEPS)--;
            object_set_frame(barrel, stage_frames(SHOT_SET, 6 + s));
            if (I16(barrel + OBJ_STEPS) < 0)
                U8(body + OBJ_STATE) &= 0xF7;
            if (I16(recoil + OBJ_STEPS) >= 0) {
                int16_t r = I16(recoil + OBJ_STEPS);
                U16(recoil + OBJ_STEPS) = r - 1;
                object_set_frame(recoil, stage_frames(SHOT_SET, 0xA + r));
            } else
                U8(recoil + OBJ_FLAGS) &= 0xF7;
        } else {
            ASM(ANIM_RUN, CANNON_SCRIPT, obj);
            switch (U16(ANIM_CMD)) {
            case 1:                                     /* rise, the hatch's count of times */
                if (U16(obj + OBJ_TIMER)--) {
                    U16(body + OBJ_STEPS) = 0;
                    U8(body + OBJ_STATE) |= 1;
                } else
                    U32(obj + OBJ_ANIM_STEP)++;
                break;
            case 2:
                U8(body + OBJ_STATE) |= 2;
                U16(obj + OBJ_STEPS) = 0;
                break;
            case 3:                                     /* recoil, with a flash */
                U8(body + OBJ_STATE) |= 4;
                U16(barrel + OBJ_STEPS) = 0;
                U16(recoil + OBJ_STEPS) = 0;
                object_spawn(body, 0x1D);
                break;
            case 4:
                U8(body + OBJ_STATE) |= 8;
                U16(barrel + OBJ_STEPS) = 3;
                U16(recoil + OBJ_STEPS) = 2;
                break;
            case 5:
                U8(body + OBJ_STATE) |= 0x10;
                U16(obj + OBJ_STEPS) = 4;
                break;
            case 6:                                     /* a shell, or two bombs */
                if (ASM0(RAND) & 1)
                    cannon_fire(body, ASM0(RAND) & 3, 0x10);
                else {
                    cannon_fire(body, 1, 0x11);
                    cannon_fire(body, 3, 0x11);
                    anim_goto(CANNON_SCRIPT, obj, 0x8001);
                }
                U16(body + OBJ_TIMER) = 0;
                break;
            case 7:
                cannon_fire(body, ASM0(RAND) & 3, 0x10);
                U16(body + OBJ_TIMER) = 0;
                break;
            case 8:                                     /* shaking */
                I32(body + OBJ_X) += I16(body + OBJ_TIMER) < 3 ? 1 : -1;
                object_set_frame(body, U32(body + OBJ_FRAME));
                object_spawn_at(barrel, body, 0, 0, U32(barrel + OBJ_FRAME));
                U16(body + OBJ_TIMER)++;
                if (I16(body + OBJ_TIMER) > 5) {
                    object_spawn_at(recoil, body, 0, 0, stage_frames(SHOT_SET, 0xC));
                    U32(obj + OBJ_ANIM_STEP)++;
                } else
                    object_spawn_at(recoil, body, 0, 0, stage_frames(SHOT_SET, 0xA));
                break;
            }
        }
        object_hurt_player(body);
        return;
    }
    int cannon = U32(obj + OBJ_TYPE) == 0x1A;            /* (the item can take this slot) */
    if (cannon || (U8(body + OBJ_FLAGS) & 8)) {          /* destroyed */
        object_spawn(body, 0);
        drop_random_item(body);
        for (uint32_t i = 0, p = obj; (int32_t)i < I32(TYPE_SLOTS + 4 * U32(obj + OBJ_TYPE));
             i++, p += OBJ_SIZE) {
            U16(p + OBJ_FLAGS) = 0;
            U16(p + OBJ_STATE) = 0;
        }
        if (cannon)
            return;
        U8(obj + OBJ_FLAGS) |= 0x40;                    /* the wall: its opening, 0x10 wide */
        I32(obj + OBJ_LEFT) = I32(obj + OBJ_SPAWN_X) - 0x10;
        I32(obj + OBJ_RIGHT) = I32(obj + OBJ_SPAWN_X);
        I32(obj + 0x39) = I32(obj + OBJ_RANGE_LEFT) + 0xE8;   /* where the open wall's blocks */
        I32(obj + 0x3D) = I32(obj + OBJ_RANGE_LEFT) + 0xF8;   /* are copied from */
        I32(obj + OBJ_TOP) = I32(obj + OBJ_SPAWN_Y) - 0x60;
        I32(obj + OBJ_AIM_X) = 1;
        U16(obj + OBJ_STEPS) = 0;
        U8(body + OBJ_FLAGS) |= ON_SCREEN;
        I32(SPAWNER + OBJ_X) = I32(obj + OBJ_LEFT) + 8;
        I32(SPAWNER + OBJ_Y) = I32(obj + OBJ_TOP);
        U8(SPAWNER + OBJ_FACING) = 0;
        object_spawn(SPAWNER, 0x55);
    }
    U16(obj + OBJ_STEPS)++;
    if (U8(obj + OBJ_STEPS) & 3) {
        if ((U8(obj + OBJ_STEPS) & 3) == 1)
            ASM(SOUND_PLAY, 0x27);
        return;
    }
    int32_t w = I32(obj + OBJ_AIM_X), sy = I32(obj + 0x75);
    for (int layer = 1; layer <= 2; layer++) {
        map_copy_area(I32(obj + 0x39), sy, w, 6, I32(obj + OBJ_LEFT), I32(obj + OBJ_TOP), layer);
        map_copy_area(I32(obj + 0x3D), sy, w, 6, I32(obj + OBJ_RIGHT), I32(obj + OBJ_TOP), layer);
    }
    int32_t k = I16(obj + OBJ_STEPS) >> 2, dl, dr;
    if (k >= 8) {
        U16(obj + OBJ_FLAGS) = 0;
        U16(body + OBJ_FLAGS) = 0;
    } else {
        dl = k < 7 ? 0x20 : 0x30;
        dr = k < 2 ? 0x10 : 0x20;
        I32(obj + OBJ_LEFT) -= dl;
        I32(obj + OBJ_RIGHT) += dr;
        I32(obj + 0x39) -= dl;
        I32(obj + 0x3D) += dr;
        if (k < 2)
            I32(obj + OBJ_AIM_X) = 2;
        else if (k == 7)
            I32(obj + OBJ_AIM_X) = 3;
    }
    if (!(U8(obj + OBJ_FLAGS) & 0x40))
        return;
    I32(SPAWNER + OBJ_X) = I32(obj + OBJ_LEFT) + 8;
    I32(SPAWNER + OBJ_Y) = I32(obj + OBJ_TOP);
    U8(SPAWNER + OBJ_FACING) = 0;
    object_spawn(SPAWNER, 0x55);
    I32(SPAWNER + OBJ_X) = I32(obj + OBJ_RIGHT) + 8;
    I32(SPAWNER + OBJ_Y) = I32(obj + OBJ_TOP);
    U8(SPAWNER + OBJ_FACING) = 0;
    object_spawn(SPAWNER, 0x55);
}

#define ARENAS          0x13BCC0    /* 0x44 each, by RUBBLE_SPOT: the mid-boss's arena (below) */
#define ARENA_BLOCKS_L  0x13BD48    /* 8 words: the hole it crashes through, its left */
#define ARENA_BLOCKS_R  0x13BD58    /* and its right */
#define CAMERA_TARGET_X 0x29F1D8    /* where the camera slides to, 4 pixels a frame */
#define CAMERA_SLIDING  0x082AD4    /* (word) set while it slides; cleared once there */
#define CAMERA_FREE     0x082AD0    /* (word) 0 while a fight holds the camera */
#define STAGE_SCROLL    0x1D98D4    /* -> the stage's scroll: +0x18 its left, +0x1C its right */

/* An arena: +0 X's x that starts it (0x20 wide), +4 the camera's x, +8/+0xC the scroll's
   limits, +0x10 where it's pushed back to once beaten, +0x14/+0x18 its wall (13 objects 0x10
   apart and one 0xE0 along), +0x1C/+0x20 and +0x24/+0x28 the hole's two sides (2 by 4 blocks),
   +0x2C/+0x30 the floor it takes (12 by 3), +0x34/+0x38 the rubble left. */
static inline int32_t arena(int field)
{
    return I32(ARENAS + U16(RUBBLE_SPOT) * 0x44 + field);
}

static void midboss_blocks(int32_t x0, int32_t y0, uint32_t table)
{
    int n = 0;
    for (int32_t y = y0; y < y0 + 0x40; y += 0x10)
        for (int32_t x = x0; x < x0 + 0x20; x += 0x10)
            map_set_block(x, y, 1, U16(table + 2 * n++));
}

/* Enemies 7 and 8: the intro's mid-boss, in arena 0 or 1: a carrier (the first, which carries
   X when he's on it, effect_rider_update), its body (+1, 32 hits, hurting), its shots (+2,
   type 9, now and then; +3, type 0xA, ten at a time), two more it sends (+0x12 and +0x14, type
   0x11, rarely) and a wall of 14 (+4 to +0x11, type 0xB). With X at the arena the camera
   slides there and holds; it drops in from 0x40 above, and bobs between its limits (+0x71,
   +0x75) firing. Hit, it's pushed back 3 pixels a hit. Beaten, it crashes through the floor
   in four bounces (the hole, the rubble, debris, smoke) and the camera is let go; X under it
   as it lands is crushed. */
void enemy_07_bee_blader(uint32_t obj)
{
    uint32_t body = obj + OBJ_SIZE, shot = obj + 2 * OBJ_SIZE, burst = obj + 3 * OBJ_SIZE;
    uint32_t sent[2] = { obj + 0x12 * OBJ_SIZE, obj + 0x14 * OBJ_SIZE };
    uint32_t wall = obj + 4 * OBJ_SIZE;                /* 14 of them */
    I32(PROBE_W) = 4;
    I32(PROBE_DX) = -0x10;
    I32(PROBE_H) = 3;
    I32(PROBE_DY) = -3;
    I32(PUSH_X) = 0;
    I32(PUSH_Y) = 0;
    if (!(U8(body + OBJ_STATE) & 3))
        U16(body + OBJ_STATE) |= (uint16_t)(U16(obj + OBJ_TYPE) - 6);
    U16(RUBBLE_SPOT) = (uint16_t)((U16(body + OBJ_STATE) & 3) - 1);
    if (!(U8(body + OBJ_FLAGS) & ON_SCREEN)) {
        int32_t px = I32(PLAYER + OBJ_X);
        if ((px < arena(0) || arena(0) + 0x20 < px) && !(U8(body + OBJ_STATE) & 0x10))
            return;
        if (!(U8(body + OBJ_STATE) & 0x10)) {           /* X is there: hold the camera */
            uint32_t scroll = U32(STAGE_SCROLL);
            I32(scroll + 0x18) = arena(8);
            I32(scroll + 0x1C) = arena(0xC);
            U16(CAMERA_FREE) = 0;
            U16(CAMERA_SLIDING) = 1;
            I32(CAMERA_TARGET_X) = arena(4);
            U8(body + OBJ_STATE) |= 0x10;
            U16(body + OBJ_TIMER) = 0;
            U16(body + OBJ_STEPS) = 0;
        } else if (U16(CAMERA_SLIDING)) {
        } else if (I16(body + OBJ_TIMER) == 0) {        /* the camera's there: it appears */
            U32(PALETTE_TYPE) = U32(obj + OBJ_TYPE);
            set_type_band(obj);
            U8(obj + OBJ_FLAGS) |= 8;
            U8(obj + OBJ_FACING) = U8(obj + OBJ_SPAWN_FACING);
            U16(obj + OBJ_TIMER) = 0;
            U16(obj + OBJ_STEPS) = 0;
            U16(body + OBJ_FLAGS) |= 0x4008;
            U32(body + OBJ_TYPE) = U32(obj + OBJ_TYPE);
            U16(body + OBJ_WEAPON) = 5;
            U16(body + OBJ_HITS) = 0x20;
            U16(body + OBJ_DAMAGE) = 4;
            U16(body + OBJ_GIVE) = 0;
            I32(body + OBJ_X) = I32(obj + OBJ_SPAWN_X);
            I32(body + OBJ_Y) = I32(obj + OBJ_SPAWN_Y) - 0x40;
            U8(body + OBJ_FACING) = U8(obj + OBJ_SPAWN_FACING);
            U16(body + OBJ_TIMER)++;
            U16(body + OBJ_STEPS) = 0;
            U8(body + 0xB0) = 0;
            I32(body + OBJ_WRECK_TIME) = I16(body + OBJ_HITS);
            object_set_frame(body, stage_frames(EFFECT_SET, 0));
            U32(PALETTE_TYPE) = 0xB;
            palette_set_band(U16(TYPE_BANDS + 0xB * 4), U16(TYPE_BANDS + 2 + 0xB * 4));
            for (int i = 0; i < 13; i++) {
                uint32_t w = wall + i * OBJ_SIZE;
                I32(w + OBJ_X) = arena(0x14) + 0x10 * i;
                I32(w + OBJ_Y) = arena(0x18);
                U8(w + OBJ_FACING) = 0;
                U32(w + OBJ_TYPE) = 0xB;
                object_set_frame(w, stage_frames(EFFECT_SET, i ? 0x1B : 0x1A));
            }
            uint32_t w = wall + 13 * OBJ_SIZE;
            I32(w + OBJ_X) = arena(0x14) + 0xE0;
            I32(w + OBJ_Y) = arena(0x18);
            U8(w + OBJ_FACING) = 0x80;
            U32(w + OBJ_TYPE) = 0xB;
            object_set_frame(w, stage_frames(EFFECT_SET, 0x1A));
        } else if (I16(body + OBJ_TIMER) == 1) {        /* dropping in */
            if (I32(body + OBJ_Y) < I32(obj + OBJ_SPAWN_Y)) {
                I32(body + OBJ_Y) += 2;
                object_set_frame(body, stage_frames(EFFECT_SET, 0));
            } else {
                U8(body + OBJ_STATE) &= 0xEF;
                U8(body + OBJ_FLAGS) |= ON_SCREEN | 2;
                U16(body + OBJ_WEAPON) = 3;
                U16(body + OBJ_TIMER) = 0;
                U8(GAME_FLAGS) |= 0x10;
            }
        }
        effect_rider_update(obj);
        return;
    }
    if (I32(body + OBJ_WRECK_TIME) > 0) {               /* fighting */
        if (U8(body + OBJ_FLAGS) & 0x20)
            U8(body + OBJ_FLAGS) &= 0xDF;
        if (I16(body + OBJ_HITS) < I32(body + OBJ_WRECK_TIME)) {   /* hit: pushed back */
            I32(body + OBJ_WRECK_TIME)--;
            I32(body + OBJ_X) -= 3;
        }
        if (I32(body + OBJ_WRECK_TIME) <= 0) {
            I32(body + OBJ_WRECK_TIME) = 0;
            U16(body + OBJ_HITS) = 0;
            U16(body + OBJ_STEPS) = 0;
            I32(body + OBJ_X) = arena(0x10);
        }
        int16_t t = I16(body + OBJ_TIMER);              /* bobbing, a pixel each 5 frames */
        if (t < 4)
            U16(body + OBJ_TIMER)++;
        else {
            if (!(U8(body + 0xB0) & 1) ? I32(body + OBJ_Y) < I32(obj + 0x71)
                                       : I32(body + OBJ_Y) > I32(obj + 0x75))
                I32(body + OBJ_Y) += (U8(body + 0xB0) & 1) ? -1 : 1;
            else
                U8(body + 0xB0) ^= 1;
            U16(body + OBJ_TIMER) = 0;
        }
        object_set_frame(body, stage_frames(EFFECT_SET, 0));
        if (!(U8(shot + OBJ_FLAGS) & 0x40) && (int32_t)ASM0(RAND) % 0x46 == 0) {
            U8(shot + OBJ_FLAGS) |= 0x48;
            U32(shot + OBJ_TYPE) = 9;
            U8(shot + OBJ_FACING) = U8(body + OBJ_FACING);
            I32(shot + OBJ_X) = I32(body + OBJ_X);
            I32(shot + OBJ_Y) = I32(body + OBJ_Y);
            U16(shot + OBJ_DAMAGE) = 2;
            U16(shot + OBJ_STEPS) = 0;
            U16(shot + OBJ_TIMER) = 0;
            object_set_frame(shot, stage_frames(EFFECT_SET, 5));
            ASM(SOUND_PLAY, 0x30);
        }
        if (I16(burst + OBJ_TIMER)) {                   /* a burst: one each time it's free */
            if (!(U8(burst + OBJ_FLAGS) & 0x40)) {
                U8(burst + OBJ_FLAGS) |= 0x48;
                U32(burst + OBJ_TYPE) = 0xA;
                U8(burst + OBJ_FACING) = U8(body + OBJ_FACING);
                I32(burst + OBJ_X) = I32(body + OBJ_X);
                I32(burst + OBJ_Y) = I32(body + OBJ_Y);
                U16(burst + OBJ_DAMAGE) = 1;
                U16(burst + OBJ_STEPS) = 0;
                U16(burst + OBJ_TIMER)--;
                object_set_frame(burst, stage_frames(EFFECT_SET, 0xE));
                ASM(SOUND_PLAY, 0x33);
            }
        } else if ((int32_t)ASM0(RAND) % 0x1E == 0)
            U16(burst + OBJ_TIMER) = 0xA;
        for (int i = 0; i < 2; i++) {
            uint32_t s = sent[i];
            if (U8(s + OBJ_FLAGS) & 0x40 || (ASM0(RAND) & 0xFF))
                continue;
            U32(s + OBJ_TYPE) = 0x11;
            U8(s + OBJ_SPAWN_FACING) = U8(body + OBJ_FACING);
            I32(s + OBJ_SPAWN_X) = I32(body + OBJ_MOUNT_X);
            I32(s + OBJ_SPAWN_Y) = I32(body + OBJ_MOUNT_Y);
            I32(s + OBJ_RANGE_LEFT) = I32(CAMERA_X) - 0xA0;
            I32(s + OBJ_RANGE_RIGHT) = I32(CAMERA_X) + 0x1E0;
            U8(s + OBJ_FLAGS) |= 0x40;
            U8(s + OBJ_STATE + 1) |= 0x40;
        }
        object_hurt_player(body);
        effect_rider_update(obj);
        return;
    }
    int16_t step = I16(body + OBJ_STEPS);               /* beaten: crashing through the floor */
    if (step >= 6) {
        effect_rider_update(obj);
        return;
    }
    I32(body + OBJ_LAST_LEFT) = I32(body + OBJ_LEFT);
    I32(body + OBJ_LAST_TOP) = I32(body + OBJ_TOP);
    I32(body + OBJ_LAST_RIGHT) = I32(body + OBJ_RIGHT);
    I32(body + OBJ_LAST_BOTTOM) = I32(body + OBJ_BOTTOM);
    if (step >= 0 && step <= 4) {
        if (step == 0) {
            U8(body + OBJ_FLAGS) |= 1;
            if (!(U8(obj + OBJ_STATE) & 1))
                U8(obj + OBJ_STATE) |= 1;
        } else if (step == 1) {                         /* the hole opens, the wall goes */
            midboss_blocks(arena(0x1C), arena(0x20), ARENA_BLOCKS_L);
            midboss_blocks(arena(0x24), arena(0x28), ARENA_BLOCKS_R);
            int32_t x0 = arena(0x2C), y0 = arena(0x30);
            for (int32_t y = y0; y < y0 + 0x30; y += 0x10)
                for (int32_t x = x0; x < x0 + 0xC0; x += 0x10)
                    map_set_block(x, y, 1, 0);
            U16(body + OBJ_STEPS)++;
            U8(wall + OBJ_FLAGS) |= 0x49;
            for (int i = 1; i < 14; i++)
                U8(wall + i * OBJ_SIZE + OBJ_FLAGS) |= 9;
        }
        uint32_t hit = ASM(LAYER_RENDER, body, 1, 3);
        I32(body + OBJ_Y) += I32(PUSH_Y);
        int landed = step != 1 && (hit & 4);
        if (!landed)
            object_set_frame(body, stage_frames(EFFECT_SET, step == 0 ? 0 : step <= 2 ? 1 : 2));
        else {
            if (step == 0) {
                object_set_frame(body, stage_frames(EFFECT_SET, 1));
                object_spawn(body, 0xA);
            } else if (step == 2)
                object_set_frame(body, stage_frames(EFFECT_SET, 2));
            else if (step == 3)
                I32(body + OBJ_SPEED_Y) = -5;
            else {                                      /* down: debris, and the rubble */
                for (int i = 0; i < 4; i++) {
                    I32(SPAWNER + OBJ_X) = I32(body + OBJ_X) + (int32_t)ASM0(RAND) % 0x14 - 0xA;
                    I32(SPAWNER + OBJ_Y) = I32(body + OBJ_Y) + (int32_t)ASM0(RAND) % 0xA - 5;
                    U32(SPAWNER + OBJ_FRAME) = stage_frames(EFFECT_SET,
                                                            0x16 + (int32_t)ASM0(RAND) % 4);
                    I32(SPAWNER + OBJ_AIM_X) = (int32_t)ASM0(RAND) % 0x23 - 0x11;
                    I32(SPAWNER + OBJ_AIM_Y) = -10;
                    object_spawn(SPAWNER, 1);
                }
                U16(body + OBJ_TIMER) = 0;
                int32_t x0 = arena(0x34), y0 = arena(0x38);
                uint16_t id = 0x28A;
                for (int32_t x = x0 + 0x10; x < x0 + 0x70; x += 0x10)
                    map_set_block(x, y0, 1, id++);
                for (int32_t x = x0; x < x0 + 0x80; x += 0x10)
                    map_set_block(x, y0 + 0x10, 1, id++);
                for (int32_t x = x0 + 0x10; x < x0 + 0x80; x += 0x10)
                    map_set_block(x, y0 + 0x20, 1, id++);
            }
            U16(body + OBJ_STEPS)++;
            ASM(SOUND_PLAY, 0x34);
        }
    } else if (step == 5) {                             /* smoke, then the camera's let go */
        if (I16(body + OBJ_TIMER) < 4) {
            U16(body + OBJ_TIMER)++;
            for (int i = 0; i < 4; i++) {
                I32(SPAWNER + OBJ_X) = I32(body + OBJ_X) - 0x40 + (int32_t)ASM0(RAND) % 0x80;
                I32(SPAWNER + OBJ_Y) = I32(body + OBJ_Y) + 0x10 + (int32_t)ASM0(RAND) % 4 - 2;
                I32(SPAWNER + OBJ_AIM_X) = 0;
                I32(SPAWNER + OBJ_AIM_Y) = 0;
                object_spawn(SPAWNER, 4);
            }
        } else {
            U16(body + OBJ_TIMER)++;
            U16(CAMERA_FREE) = 1;
            uint32_t scroll = U32(STAGE_SCROLL);
            I32(scroll + 0x18) = 0;
            I32(scroll + 0x1C) = I32(scroll) << 4;
            U16(body + OBJ_FLAGS) = 0;
            U16(body + OBJ_STATE) = 0;
            U16(obj + OBJ_FLAGS) = 0;
            U16(obj + OBJ_STATE) = 0;
        }
    }
    if ((hitbox_collide(PLAYER, body) & 0xFFFF) && I32(PLAYER + OBJ_X) >= I32(body + OBJ_LEFT) &&
        I32(PLAYER + OBJ_X) <= I32(body + OBJ_RIGHT) && I32(PLAYER + OBJ_Y) >= I32(body + OBJ_TOP))
        U16(PLAYER_ENERGY) = 0;                         /* crushed */
    if (!(ASM0(RAND) & 7)) {
        I32(SPAWNER + OBJ_X) = I32(body + OBJ_X) + (int32_t)ASM0(RAND) % 0x64 - 0x32;
        I32(SPAWNER + OBJ_Y) = I32(body + OBJ_Y);
        object_spawn(SPAWNER, 0);
    }
    I32(body + OBJ_AIM_X) = I32(PUSH_X);
    I32(body + OBJ_AIM_Y) = I32(PUSH_Y);
    effect_rider_update(obj);
}

#define LOAD_STAGE_BLOCKS 0x011D7D  /* (name, layer, ?, dest): LVL\name.BLS into a layer */
#define LOAD_STAGE_MAP  0x011CA2    /* (name, layer, flags): LVL\name.SCS into a layer */
#define MUSIC_PLAY      0x018D32    /* (song, loops) */
#define MUSIC_SET_VOLUME 0x018DD4
#define SOUND_PLAY_THEN 0x018AB5    /* (sound, routine): plays it, the routine called at its end; the sample */
#define LAYER2_SETUP    0x02CF3C
#define SHIP_SCRIPT     0x13CA9C    /* the battleship's animation script */
#define SHIP_CAR        0x2B262C    /* which of its three armoured cars it lets out next */
#define SHIP_ENGINE_ON  0x13CE9E    /* (word) its engine sound (SHIP_ENGINE) wanted */
#define SHIP_SAMPLE     0x13CEA0    /* the sample its engine sound is on; 8 or more: none */
#define SHIP_ENGINE     0x05268E    /* its engine sound again at each end, while X is there */
#define LAYER2_X        0x29F1A8    /* where the second layer (the ship) is drawn from */
#define LAYER2_Y        0x29F1A4
#define SHIP_SET        0x29F154    /* the stage's first frames for the ship's parts */
#define STAGES_DONE     0x29F1C8    /* a bit per stage beaten (0: the intro) */

static inline void ship_rock(uint32_t ship)          /* up and down a pixel a frame */
{
    int16_t s = I16(ship + OBJ_STEPS);
    U16(ship + OBJ_STEPS)++;
    I32(ship + OBJ_Y) += (s & 1) ? -1 : 1;
}

/* The battleship's hatch (its state), else a step of its script. */
static void ship_hatch(uint32_t ship, uint32_t hatch, uint32_t deck, uint32_t car,
                       uint32_t vile, uint32_t ride, const uint32_t *cars)
{
    uint8_t hs = U8(hatch + OBJ_STATE);
    if (hs & 2) {                                       /* lowering */
        if (I32(hatch + OBJ_AIM_Y) > 0) {
            I32(hatch + OBJ_AIM_Y)--;
            I32(deck + OBJ_AIM_Y)--;
        } else
            U8(hatch + OBJ_STATE) &= 0xFD;
    } else if (hs & 4) {                                /* the car drives out */
        if (!(U8(car + OBJ_STATE) & 2))
            U8(car + OBJ_STATE) |= 2;
        if (!(U8(hatch + OBJ_FLAGS + 1) & 8))
            U8(hatch + OBJ_STATE) &= 0xFB;
    } else if (hs & 8) {                                /* Vile comes out */
        if (U8(vile + OBJ_STATE) & 1)
            U8(vile + OBJ_STATE) &= 0xFE;
        if (!(U8(hatch + OBJ_FLAGS + 1) & 8))
            U8(hatch + OBJ_STATE) &= 0xF7;
    } else if (hs & 0x10) {
        if (I32(hatch + OBJ_AIM_Y) < 0x40)
            I32(hatch + OBJ_AIM_Y)++;
        else
            U8(hatch + OBJ_STATE) &= 0xEF;
    } else if (hs & 0x20) {
        if (I32(hatch + OBJ_AIM_Y) > 0x30)
            I32(hatch + OBJ_AIM_Y)--;
        else
            U8(hatch + OBJ_STATE) &= 0xDF;
    } else if (hs & 1) {                                /* raising, with what it lets out */
        if (U8(ship + OBJ_STATE) & 0x40) {
            for (int i = 0; i < 9; i++)
                I32(car + i * OBJ_SIZE + OBJ_LAST_BOTTOM) = I32(hatch + OBJ_TOP);
            U32(car + OBJ_TYPE) = 1;
            I32(car + OBJ_SPAWN_X) = I32(hatch + OBJ_X) + 0x20;
            I32(car + OBJ_SPAWN_Y) = I32(hatch + OBJ_TOP) + 4;
            U8(car + OBJ_SPAWN_FACING) = 0x80;
            U8(car + OBJ_FLAGS) |= 0x40;
            U8(car + OBJ_STATE) |= 5;
            U8(ship + OBJ_STATE) &= 0xBF;
        } else if (U8(ship + OBJ_STATE) & 0x80) {
            U32(vile + OBJ_TYPE) = 0x17;
            I32(vile + OBJ_SPAWN_X) = I32(hatch + OBJ_X) + 0x20;
            I32(vile + OBJ_SPAWN_Y) = I32(hatch + OBJ_TOP);
            U8(vile + OBJ_SPAWN_FACING) = 0x80;
            U8(vile + OBJ_FLAGS) |= 0x40;
            U8(vile + OBJ_STATE) |= 1;
            U8(ship + OBJ_STATE) &= 0x7F;
        }
        if (I32(deck + OBJ_AIM_Y) < 0x30) {
            I32(deck + OBJ_AIM_Y)++;
            I32(hatch + OBJ_AIM_Y)++;
        } else
            U8(hatch + OBJ_STATE) &= 0xFE;
    } else {
        ASM(ANIM_RUN, SHIP_SCRIPT, ship);
        uint32_t scroll = U32(STAGE_SCROLL);
        switch (U16(ANIM_CMD)) {
        case 1:                                         /* a car next */
            U8(ship + OBJ_STATE) |= 0x40;
            break;
        case 2:                                         /* Vile next; X held */
            U8(ship + OBJ_STATE) |= 0x80;
            U32(PLAYER + OBJ_TYPE) = 4;
            U16(CAMERA_SLIDING) = 1;
            I32(CAMERA_TARGET_X) = (I32(PLAYER + OBJ_X) - 0x20) & ~0xF;
            I32(scroll + 0x18) = I32(CAMERA_TARGET_X);
            I32(scroll + 0x1C) = I32(CAMERA_TARGET_X) + 0x140;
            break;
        case 3:
            U16(hatch + OBJ_STATE) |= U16(ANIM_PART);
            break;
        case 4:
            I32(SHIP_CAR) = I16(ANIM_PART);
            break;
        case 5:
            U16(ship + OBJ_STATE) |= U16(ANIM_PART);
            if (U16(ANIM_PART) == 8)                    /* sinking: the music fades */
                ASM(MUSIC_SET_VOLUME, 0, 0x7D0);
            break;
        case 6:                                         /* Vile's ride comes */
            if (U8(vile + 0x80) & 1) {
                U8(ride + OBJ_FLAGS) |= 0x40;
                U32(ride + OBJ_TYPE) = 0x18;
                I32(ride + OBJ_SPAWN_X) = I32(CAMERA_X) - 0x20;
                I32(ride + OBJ_SPAWN_Y) = I32(vile + OBJ_SIZE + OBJ_BOTTOM);
                U8(ride + OBJ_SPAWN_FACING) = 0;
                U32(ship + OBJ_ANIM_STEP)++;
                U8(vile + 0x80) &= 0xFE;
            }
            break;
        case 7:                                         /* and goes for X */
            if (U8(vile + 0x80) & 4) {
                U8(vile + 0x80) &= 0xFB;
                U8(ride + OBJ_STATE) |= 8;
                uint32_t r1 = ride + OBJ_SIZE;
                int32_t d = I32(r1 + OBJ_X) - (I32(PLAYER + OBJ_X) + 0x20);
                U16(r1 + OBJ_STEPS) = (uint16_t)((d < 0 ? -d : d) >> 3);
                I32(r1 + OBJ_AIM_X) = 8;
                U32(ship + OBJ_ANIM_STEP)++;
            }
            break;
        case 8:                                         /* to the camera */
            if (U16(CAMERA_SLIDING))
                break;
            if (I32(CAMERA_X) - 8 < I32(ship + OBJ_X) && I32(CAMERA_X) + 8 > I32(ship + OBJ_X)) {
                I32(ship + OBJ_X) = I32(CAMERA_X);
                I32(ship + OBJ_AIM_X) = 0;
                U32(ship + OBJ_ANIM_STEP)++;
            } else if (I32(ship + OBJ_X) < I32(CAMERA_X))
                I32(ship + OBJ_AIM_X) = 4;
            else if (I32(ship + OBJ_X) > I32(CAMERA_X))
                I32(ship + OBJ_AIM_X) = -4;
            break;
        case 9: {                                       /* a car wrecked: its part of the script */
            int i;
            for (i = 0; i < 3; i++)
                if (U8(cars[i] + OBJ_STATE + 1) & 0x80) {
                    U8(cars[i] + OBJ_STATE + 1) &= 0x7F;
                    anim_call(SHIP_SCRIPT, ship, 0x8000 + i);
                    break;
                }
            if (i == 3 && !(U8(cars[0] + OBJ_FLAGS) & 0x40) && !(U8(cars[1] + OBJ_FLAGS) & 0x40) &&
                !(U8(cars[2] + OBJ_FLAGS) & 0x40))
                U32(ship + OBJ_ANIM_STEP) += I16(ANIM_PART);
            break;
        }
        case 10:                                        /* Vile's music */
            U8(vile + 0x80) |= 8;
            I32(ship + OBJ_Y) = 0;
            U8(ship + OBJ_X) &= 0xF0;
            U16(SHIP_ENGINE_ON) = 0;
            ASM(MUSIC_PLAY, 7, 0);
            break;
        case 11:
            if (U8(ride + 0x80) & 1) {
                U8(ride + 0x80) &= 0xFE;
                U8(ship + OBJ_STATE) |= 2;
                I32(ship + OBJ_X) = I32(CAMERA_X);
                U16(SHIP_ENGINE_ON) = 1;
                U32(ship + OBJ_ANIM_STEP)++;
            }
            break;
        case 12:
            U8(vile + 0x80) |= 0x80;
            U8(ride + 0x80) |= 2;
            break;
        case 13:
            if (U8(hatch + OBJ_FLAGS + 1) & 8)
                U32(ship + OBJ_ANIM_STEP)++;
            break;
        case 14:
            U8(hatch + OBJ_FLAGS) &= 0xFE;
            break;
        case 15:
            U8(vile + OBJ_STATE) &= 0xDF;
            break;
        case 16:                                        /* gone: the stage is over */
            U32(ride + OBJ_ANIM_STEP)++;
            I32(scroll + 0x18) = 0;
            I32(scroll + 0x1C) = I32(scroll) << 4;
            I32(ship + OBJ_Y) = 0;
            U8(ship + OBJ_X) &= 0xF0;
            U8(STAGES_DONE) |= 1;
            U16(SHIP_ENGINE_ON) = 0;
            break;
        case 17:
            U8(ship + OBJ_STATE + 1) &= 0xFE;
            ASM(MUSIC_PLAY, 3, 0);
            break;
        }
    }
}

/* Enemy 0x13: the battleship that ends the intro, drawn as the map's second layer (SENK.BLS,
   SENK.SCS) and moved by its position (+0x25, +0x31). The first object is the ship, +1 its
   hull's hatch (hit, hurting), +2 its deck; after them three armoured cars (type 1, nine each)
   it lets out, a group of 0x17 and one of 0x18 (Vile and his ride). Once X passes its spot the
   camera slides there and the screen shakes; then it loads and rises, rocking, and its script
   runs it: opening the hatch, sending the cars and the rest, following X, sinking when done.
   Every frame its deck and hatch follow it, and the layer is drawn where it is. */
void enemy_13_battleship(uint32_t obj)
{
    uint32_t ship = obj, hatch = obj + OBJ_SIZE, deck = obj + 2 * OBJ_SIZE;
    int32_t car_size = I32(TYPE_SLOTS + 4 * 1);
    uint32_t cars[3];
    for (int i = 0; i < 3; i++)
        cars[i] = obj + 3 * OBJ_SIZE + i * car_size * OBJ_SIZE;
    uint32_t vile = obj + 3 * OBJ_SIZE + 3 * car_size * OBJ_SIZE;     /* type 0x17's group */
    uint32_t ride = vile + I32(TYPE_SLOTS + 4 * 0x17) * OBJ_SIZE;     /* and 0x18's */
    uint32_t car = cars[I32(SHIP_CAR)];
    if (!(U8(ship + OBJ_FLAGS) & ON_SCREEN) && I32(PLAYER + OBJ_X) > I32(ship + OBJ_SPAWN_X)) {
        int32_t sx = I32(ship + OBJ_SPAWN_X) & ~0xF;
        if (I32(CAMERA_X) < I32(ship + OBJ_SPAWN_X) && !(U8(ship + OBJ_STATE) & 1)) {
            U16(CAMERA_FREE) = 0;                       /* X has passed: hold the camera */
            uint32_t scroll = U32(STAGE_SCROLL);
            I32(scroll + 0x18) = sx;
            I32(scroll + 0x1C) = sx + 0x280;
            U8(ship + OBJ_FLAGS + 1) = 0;
            U8(ship + OBJ_FLAGS) &= 0x40;
            U16(ship + OBJ_STATE) = 0;
            U8(ship + OBJ_STATE) |= 1;
            U16(ship + OBJ_TIMER) = 0;
            U16(SHIP_ENGINE_ON) = 0;
            U16(CAMERA_SLIDING) = 1;
            I32(CAMERA_TARGET_X) = sx;
        } else if (U16(CAMERA_SLIDING) && (U8(ship + OBJ_STATE) & 1)) {
            if (U16(ship + OBJ_STEPS)++ == 0)           /* the screen shakes as it comes */
                U32(SHAKE) = 0xF;
            if (I16(ship + OBJ_STEPS) > 0xF)
                U16(ship + OBJ_STEPS) = 0;
        } else if (I16(ship + OBJ_TIMER) == 0) {        /* there: it loads */
            ASM(LOAD_STAGE_BLOCKS, 0x082748, 2, 1, 0x245A10);  /* "SENK.BLS" */
            ASM(LOAD_STAGE_MAP, 0x082751, 2, 0);               /* "SENK.SCS" */
            U32(0x29F1B4) = ASM0(LAYER2_SETUP);
            palette_set_band(0x38, 6);
            palette_set_band(0x39, 4);
            palette_set_band(0x3A, 1);
            U32(PALETTE_TYPE) = U32(obj + OBJ_TYPE);
            set_type_band(obj);
            U8(ship + OBJ_FLAGS) |= ON_SCREEN;
            U16(ship + OBJ_STATE) |= 0x102;
            U32(ship + OBJ_ANIM_STEP) = 0;
            I32(ship + OBJ_X) = I32(obj + OBJ_SPAWN_X);
            I32(ship + OBJ_Y) = 0;
            U16(ship + OBJ_STEPS) = 0;
            U16(ship + OBJ_TIMER) = 0;
            I32(ship + OBJ_AIM_X) = -4;
            U8(GAME_FLAGS) |= 1;
            U16(CAMERA_FREE) = 1;
            I32(deck + OBJ_AIM_X) = 0;
            I32(deck + OBJ_AIM_Y) = 0;
            I32(hatch + OBJ_AIM_X) = 0;
            I32(hatch + OBJ_AIM_Y) = 0;
            U16(SHIP_ENGINE_ON) = 1;
        }
    } else if (U8(ship + OBJ_FLAGS) & ON_SCREEN) {
        object_save_box(hatch);
        uint8_t st = U8(ship + OBJ_STATE);
        if (st & 2) {                                   /* rising */
            if (I16(ship + OBJ_STEPS) == 0 && I16(ship + OBJ_TIMER) < 3)
                U32(SHAKE) = 0xF;
            if (I32(ship + OBJ_Y) < 0x4F) {
                I32(ship + OBJ_Y)++;
                ship_rock(ship);
            } else {
                U8(ship + OBJ_STATE) = (st & 0xF9) | 4;
                U8(deck + OBJ_FLAGS) |= 8;
                U8(hatch + OBJ_FLAGS) |= 9;
                U32(hatch + OBJ_TYPE) = 0x13;
                U16(ship + OBJ_TIMER) = 0;
            }
            if (I16(ship + OBJ_STEPS) == 0xF) {
                U16(ship + OBJ_STEPS) = 0;
                U16(ship + OBJ_TIMER)++;
            }
        } else if (st & 8) {                            /* sinking */
            if (U8(hatch + OBJ_FLAGS) & 8) {
                U8(deck + OBJ_FLAGS) &= 0xF7;
                U8(hatch + OBJ_FLAGS) &= 0xF6;
            }
            if (I32(ship + OBJ_Y) > 0) {
                I32(ship + OBJ_Y)--;
                ship_rock(ship);
            } else {
                U8(ship + OBJ_STATE) &= 0xF3;
                I32(ship + OBJ_Y) = 0;
            }
        } else {
            if (st & 4) {                               /* afloat */
                ship_rock(ship);
                if (I32(ship + OBJ_Y) > 0x50)
                    I32(ship + OBJ_Y) = 0x50;
                I32(ship + OBJ_X) += I32(ship + OBJ_AIM_X);
            }
            if (U8(ship + OBJ_STATE + 1) & 1) {         /* keeping up with X */
                if (I32(ship + OBJ_X) + 0x140 < I32(PLAYER + OBJ_X))
                    I32(ship + OBJ_AIM_X) = 3;
                else if (I32(ship + OBJ_X) > I32(PLAYER + OBJ_X))
                    I32(ship + OBJ_AIM_X) = -3;
            }
            I32(hatch + 0x9A) = I32(ship + OBJ_AIM_X);
            ship_hatch(ship, hatch, deck, car, vile, ride, cars);
        }
    }
    I32(deck + OBJ_X) = I32(ship + OBJ_X) + 0xF0;       /* its parts follow it */
    I32(deck + OBJ_Y) = I32(CAMERA_Y) + 0x20 + I32(deck + OBJ_AIM_Y);
    object_set_frame(deck, stage_frames(SHIP_SET, 0));
    I32(hatch + OBJ_X) = I32(ship + OBJ_X) + 0xF0;
    I32(hatch + OBJ_Y) = I32(CAMERA_Y) + 0x20 + I32(hatch + OBJ_AIM_Y);
    object_set_frame(hatch, stage_frames(SHIP_SET, 1));
    I32(LAYER2_X) = I32(CAMERA_X) - I32(ship + OBJ_X) + 0x280;
    I32(LAYER2_Y) = I32(CAMERA_Y) - I32(ship + OBJ_Y) + 0x50;
    if (U16(SHIP_ENGINE_ON) && I32(SHIP_SAMPLE) >= 8)
        U32(SHIP_SAMPLE) = ASM(SOUND_PLAY_THEN, 0x36, SHIP_ENGINE);
    else if (!U16(SHIP_ENGINE_ON) && I32(SHIP_SAMPLE) < 8)
        U32(SHIP_SAMPLE) = 8;
}
