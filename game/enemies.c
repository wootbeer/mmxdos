/* The enemies and their weapons: a routine per object type, run each frame. */
#include "mmx.h"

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
void enemy_04_update(uint32_t obj)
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
void enemy_0A_update(uint32_t obj)
{
    I32(PUSH_X) = -8;
    I32(PUSH_Y) = 8;
    U32(obj + OBJ_SPEED_X) = 0;
    U32(obj + OBJ_SPEED_Y) = 0;
    uint16_t hit = (uint16_t)ASM(LAYER_RENDER, obj, 1, 0);
    I32(obj + OBJ_X) += I32(PUSH_X);
    I32(obj + OBJ_Y) += I32(PUSH_Y);
    object_set_frame(obj, stage_frames(0x29F168, 0xE));
    if (hit & 4) {
        object_spawn(obj, 7);
        U8(obj + OBJ_FLAGS) &= 0xB7;
    }
    object_hurt_player(obj);
}

/* Enemy 9: a missile flying the way it faces, 5 pixels a frame. When X is within 0x30 across,
   it turns once towards him, up (state 1) or down (state 2): 2 pixels for two frames, then 5.
   A trail (type 6) every other frame. Gone off the screen's width. It hurts X. */
void enemy_09_update(uint32_t obj)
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
    object_set_frame(obj, stage_frames(0x29F168, f));
    if (U8(obj + OBJ_STEPS) & 1)
        object_spawn(obj, 6);
    U8(obj + OBJ_STEPS) ^= 1;
    object_hurt_player(obj);
    if (I32(obj + OBJ_X) < I32(CAMERA_X) || I32(CAMERA_X) + 0x140 < I32(obj + OBJ_X)) {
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
void enemy_00_update(uint32_t obj)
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
#define SHAKE           0x082AE6    /* the screen shakes this many frames */
#define RUBBLE_SPOT     0x2B261C    /* (word) which of RUBBLE_SPOTS the block lands on */
#define RUBBLE_SPOTS    0x13BCFC    /* 0x44 each: x, y of the rubble the map takes */
#define RUBBLE_BLOCKS   0x13BD68    /* the rubble's blocks (words) */
#define RUBBLE_PIECES   0x13BDB8    /* ten pieces thrown: dx, dy, frame (dwords) */

/* Enemy 0xB: a falling block, 14 parts. It falls (the map's collision) until it lands; then
   the map takes rubble where it lands (three rows of blocks and two more), the screen shakes,
   ten pieces fly (type 1), and for four frames it puffs smoke (type 4) at its two ends; then it's
   gone. */
void enemy_0B_update(uint32_t obj)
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
        U32(SPAWNER + OBJ_FRAME) = stage_frames(0x29F168, 0x13 + I32(e + 8));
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
void enemy_0F_update(uint32_t obj)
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
static void roller_gone(uint32_t obj)
{
    uint32_t rider = obj + OBJ_SIZE;
    if (U8(obj + OBJ_STATE + 1) & 0x80)
        U32(obj + OBJ_TYPE) = 0x11;
    U16(obj + OBJ_FLAGS) = 0;
    U16(rider + OBJ_FLAGS) = 0;
    U16(rider + OBJ_STATE) = 0;
    if (!(U8(obj + OBJ_STATE + 1) & 0x40))
        U8(obj + OBJ_FLAGS) |= 0x40;
    U16(obj + OBJ_STATE) = 0;
}

static void roller_carry(uint32_t obj, int32_t frame)
{
    uint32_t rider = obj + OBJ_SIZE;
    U8(rider + OBJ_FACING) = U8(obj + OBJ_FACING);
    U32(rider + OBJ_X) = U32(obj + OBJ_MOUNT_X);
    U32(rider + OBJ_Y) = U32(obj + OBJ_MOUNT_Y);
    object_set_frame(rider, stage_frames(ROLLER_SET, frame));
}

void enemy_12_update(uint32_t obj)
{
    uint32_t rider = obj + OBJ_SIZE;
    I32(PROBE_DX) = -0x10;
    I32(PROBE_W) = 6;
    I32(PROBE_H) = 0x10;
    I32(PROBE_DY) = -0x10;
    I32(PUSH_X) = 0;
    I32(PUSH_Y) = 0;
    if (object_despawn_off(obj, 0) & 0xFFFF) {
        roller_gone(obj);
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
        roller_gone(obj);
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
            roller_gone(obj);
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
