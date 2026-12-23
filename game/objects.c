/* Objects: frames, hitboxes, movement. */
#include "mmx.h"

/* A frame record holds the hitbox (left, right, top, bottom) and six more boxes, as offsets
 * from the hot spot; this puts them at the object's position, mirrored when it faces left. */
void object_set_frame(uint32_t obj, uint32_t frame)
{
    int32_t x = I32(obj + OBJ_X), y = I32(obj + OBJ_Y);
    U32(obj + OBJ_FRAME) = frame;
    /* tops and bottoms */
    I32(obj + OBJ_TOP)    = y + I32(frame + 0x08);
    I32(obj + OBJ_BOTTOM) = y + I32(frame + 0x0C);
    I32(obj + 0x41) = y + I32(frame + 0x18);
    I32(obj + 0x45) = y + I32(frame + 0x1C);
    I32(obj + 0x4D) = y + I32(frame + 0x24);
    I32(obj + 0x55) = y + I32(frame + 0x2C);
    I32(obj + 0x5D) = y + I32(frame + 0x34);
    I32(obj + 0x65) = y + I32(frame + 0x3C);
    /* lefts and rights: facing left, right becomes left and the offsets change sign */
    if (U8(obj + OBJ_FACING) & FACING_LEFT) {
        I32(obj + OBJ_LEFT)  = x - I32(frame + 0x04);
        I32(obj + OBJ_RIGHT) = x - I32(frame + 0x00);
        I32(obj + 0x39) = x - I32(frame + 0x14);
        I32(obj + 0x3D) = x - I32(frame + 0x10);
        I32(obj + 0x49) = x - I32(frame + 0x20);
        I32(obj + 0x51) = x - I32(frame + 0x28);
        I32(obj + 0x59) = x - I32(frame + 0x30);
        I32(obj + 0x61) = x - I32(frame + 0x38);
    } else {
        I32(obj + OBJ_LEFT)  = x + I32(frame + 0x00);
        I32(obj + OBJ_RIGHT) = x + I32(frame + 0x04);
        I32(obj + 0x39) = x + I32(frame + 0x10);
        I32(obj + 0x3D) = x + I32(frame + 0x14);
        I32(obj + 0x49) = x + I32(frame + 0x20);
        I32(obj + 0x51) = x + I32(frame + 0x28);
        I32(obj + 0x59) = x + I32(frame + 0x30);
        I32(obj + 0x61) = x + I32(frame + 0x38);
    }
}

void object_save_box(uint32_t obj)
{
    U32(obj + OBJ_LAST_TOP)     = U32(obj + OBJ_TOP);
    U32(obj + OBJ_LAST_BOTTOM)  = U32(obj + OBJ_BOTTOM);
    U32(obj + OBJ_LAST_LEFT)    = U32(obj + OBJ_LEFT);
    U32(obj + OBJ_LAST_RIGHT)   = U32(obj + OBJ_RIGHT);
    U32(obj + OBJ_LAST_SPEED_X) = U32(obj + OBJ_SPEED_X);
    U32(obj + OBJ_LAST_SPEED_Y) = U32(obj + OBJ_SPEED_Y);
}

/* Sub-pixel movement: the step is added to a fraction, and the object moves a pixel in its
 * direction each time that carries. */
void object_step(uint32_t obj)
{
    unsigned sum = U8(obj + OBJ_FRAC_X) + U8(obj + OBJ_STEP_X);
    U8(obj + OBJ_FRAC_X) = (uint8_t)sum;
    if (sum > 0xFF)
        I32(obj + OBJ_X) += I8(obj + OBJ_DIR_X);
    sum = U8(obj + OBJ_FRAC_Y) + U8(obj + OBJ_STEP_Y);
    U8(obj + OBJ_FRAC_Y) = (uint8_t)sum;
    if (sum > 0xFF)
        I32(obj + OBJ_Y) += I8(obj + OBJ_DIR_Y);
}

void object_face_player(uint32_t obj)
{
    if (I32(obj + OBJ_X) > I32(PLAYER_X))
        U8(obj + OBJ_FACING) |= FACING_LEFT;
    else
        U8(obj + OBJ_FACING) &= ~FACING_LEFT;
}

/* Whether two hitboxes touch: 2 if they do, with 0x80 when a hits b from behind (b is on the
 * side a isn't facing); how far each would have to move to stop touching goes in
 * HIT_OVERLAP_X/Y. */
uint32_t hitbox_collide(uint32_t a, uint32_t b)
{
    uint8_t flags = 0;
    U8(HIT_FLAGS) = 0;
    if (I32(a + OBJ_LEFT) > I32(b + OBJ_RIGHT) || I32(a + OBJ_RIGHT) < I32(b + OBJ_LEFT) ||
        I32(a + OBJ_TOP) > I32(b + OBJ_BOTTOM) || I32(a + OBJ_BOTTOM) < I32(b + OBJ_TOP))
        return 0;
    if (I32(a + OBJ_X) < I32(b + OBJ_X)) {
        if (U8(a + OBJ_FACING) & FACING_LEFT)
            flags |= 0x80;
        I32(HIT_OVERLAP_X) = I32(b + OBJ_LEFT) - I32(a + OBJ_RIGHT) - 1;
    } else {
        if (!(U8(a + OBJ_FACING) & FACING_LEFT))
            flags |= 0x80;
        I32(HIT_OVERLAP_X) = I32(b + OBJ_RIGHT) - I32(a + OBJ_LEFT) + 1;
    }
    if (I32(a + OBJ_Y) < I32(b + OBJ_Y))
        I32(HIT_OVERLAP_Y) = I32(b + OBJ_TOP) - I32(a + OBJ_BOTTOM);
    else
        I32(HIT_OVERLAP_Y) = I32(b + OBJ_BOTTOM) - I32(a + OBJ_TOP) + 1;
    flags |= 2;
    U8(HIT_FLAGS) = flags;
    return flags;
}

/* Sprite-frame slots are handed out in order while a stage loads; the most ever used is kept. */
void slot_alloc(int32_t count, uint32_t first)
{
    U32(first) = U32(SLOTS_NEXT);
    U32(SLOTS_NEXT) += count;
    if (I32(SLOTS_MOST) < I32(SLOTS_NEXT))
        U32(SLOTS_MOST) = U32(SLOTS_NEXT);
}

/* X is hurt by an object touching him, unless he can't be hurt now: the object's damage comes
 * off his energy, halved (rounded up) with the body armour. Returns 1 if he was hurt. */
static int player_hurtable(void)
{
    int32_t state = I32(PLAYER);
    if (state != 3 && state != 0x11 && state != 0x15)
        return 0;
    return !(U16(PLAYER_STATUS) & 0x120);
}

static uint32_t hurt_player(uint32_t obj, uint32_t hit)
{
    if (!(hit & 2))
        return 0;
    U16(PLAYER_HIT_SIDE) = hit & 0x80;
    U8(PLAYER_STATUS) |= 0x20;
    if (U8(UPGRADES) & 4)
        I16(PLAYER_ENERGY) = (int16_t)(I16(PLAYER_ENERGY) - ((I16(obj + OBJ_DAMAGE) + 1) >> 1));
    else
        U16(PLAYER_ENERGY) -= U16(obj + OBJ_DAMAGE);
    return 1;
}

uint32_t object_hurt_player(uint32_t obj)
{
    if (!player_hurtable())
        return 0;
    return hurt_player(obj, hitbox_collide(PLAYER, obj));
}

/* object_hurt_player with the object's second box (its first of OBJ_BOXES) in place of its
   hitbox for the test. */
uint32_t object_hurt_player_box(uint32_t obj)
{
    if (!player_hurtable())
        return 0;
    uint32_t box[4];
    static const uint8_t f[4] = { OBJ_LEFT, OBJ_RIGHT, OBJ_TOP, OBJ_BOTTOM };
    for (int i = 0; i < 4; i++) {
        box[i] = U32(obj + f[i]);
        U32(obj + f[i]) = U32(obj + OBJ_BOXES + 4 * i);
    }
    uint32_t hit = hitbox_collide(PLAYER, obj);
    for (int i = 0; i < 4; i++)
        U32(obj + f[i]) = box[i];
    return hurt_player(obj, hit);
}

/* Aims the object at a point at speed 2, and gives which of the 16 directions (1 to 16) in
   AIM_DIRECTIONS the move is, or 0. */
uint32_t object_aim_dir(uint32_t obj, int32_t x, int32_t y)
{
    object_aim_at(obj, x, y, 2);
    for (uint32_t i = 0; i < 16; i++)
        if (U32(obj + OBJ_AIM_X) == U32(AIM_DIRECTIONS + 8 * i)
            && U32(obj + OBJ_AIM_Y) == U32(AIM_DIRECTIONS + 8 * i + 4))
            return i + 1;
    return 0;
}

/* The fraction part of a move: (remainder of a / b) * 256 / b, as the sub-pixel step. */
static uint8_t step_fraction(int32_t a, int32_t b)
{
    return (uint8_t)((int32_t)((uint32_t)(a % b) << 8) / b);
}

/* Sets an object moving toward a point at a speed: along the longer axis `speed` pixels a
 * move, along the other what keeps it on the line; fractions go in the sub-pixel steps. */
void object_aim_at(uint32_t obj, int32_t x, int32_t y, int32_t speed)
{
    int32_t dx = x - I32(obj + OBJ_X), dy = y - I32(obj + OBJ_Y);
    int32_t ax = dx < 0 ? -dx : dx, ay = dy < 0 ? -dy : dy;
    I8(obj + OBJ_DIR_X) = dx < 0 ? -1 : dx > 0;
    I8(obj + OBJ_DIR_Y) = dy < 0 ? -1 : dy > 0;
    int16_t steps;
    if (ax >= ay) {
        I32(obj + OBJ_AIM_X) = dx < 0 ? -speed : speed;
        U8(obj + OBJ_STEP_X) = step_fraction(ax, speed);
        U8(obj + OBJ_FRAC_X) = 0;
        steps = (int16_t)(ax / speed);
        I16(obj + OBJ_STEPS) = steps;
        I32(obj + OBJ_AIM_Y) = steps > 1 ? dy / steps : dy;
        U8(obj + OBJ_FRAC_Y) = 0;
        if (steps == 0)
            return;
        U8(obj + OBJ_STEP_Y) = step_fraction(ay, steps);
    } else {
        I32(obj + OBJ_AIM_Y) = dy < 0 ? -speed : speed;
        U8(obj + OBJ_STEP_Y) = step_fraction(ay, speed);
        U8(obj + OBJ_FRAC_Y) = 0;
        steps = (int16_t)(ay / speed);
        I16(obj + OBJ_STEPS) = steps;
        I32(obj + OBJ_AIM_X) = steps > 1 ? dx / steps : dx;
        U8(obj + OBJ_FRAC_X) = 0;
        if (steps == 0)
            return;
        U8(obj + OBJ_STEP_X) = step_fraction(ax, steps);
    }
}

/* Puts an object on a spawn spot: its x, its y less the frame's bottom (so it stands there),
 * its facing; then the frame. */
void object_place(uint32_t obj, uint32_t spot, uint32_t frame)
{
    I32(obj + OBJ_X) = I32(spot + OBJ_SPAWN_X);
    I32(obj + OBJ_Y) = I32(spot + OBJ_SPAWN_Y) - I32(frame + 0x0C);
    U8(obj + OBJ_FACING) = U8(spot + OBJ_SPAWN_FACING);
    object_set_frame(obj, frame);
}

/* An object starting out: its type, placed on the spot, still, with its energy. */
void object_reset(uint32_t obj, uint32_t spot, uint32_t type, uint32_t frame, uint32_t energy)
{
    U32(obj + OBJ_TYPE) = type;
    object_place(obj, spot, frame);
    U32(obj + OBJ_SPEED_X) = 0;
    U32(obj + OBJ_SPEED_Y) = 0;
    U32(obj + OBJ_LAST_SPEED_X) = 0;
    U32(obj + OBJ_LAST_SPEED_Y) = 0;
    U32(obj + OBJ_AIM_X) = 0;
    U32(obj + OBJ_AIM_Y) = 0;
    U16(obj + OBJ_ENERGY) = (uint16_t)energy;
    U16(obj + 0x79) = 0;
    U16(obj + 0x7B) = 0;
    U16(obj + OBJ_STEPS) = 0;
    U32(obj + OBJ_ANIM_STEP) = 0;
    U32(spot + OBJ_ANIM_STEP) = 0;
}

/* An object put relative to another (a shot from its gun, say), facing the same way. */
void object_spawn_at(uint32_t obj, uint32_t parent, int32_t dx, int32_t dy, uint32_t frame)
{
    I32(obj + OBJ_X) = I32(parent + OBJ_X) + dx;
    I32(obj + OBJ_Y) = I32(parent + OBJ_Y) + dy;
    U8(obj + OBJ_FACING) = U8(parent + OBJ_FACING);
    object_set_frame(obj, frame);
}

/* Whether x, y is in the screen around a camera position, with a margin. */
static int in_view(int32_t x, int32_t y, int32_t cx, int32_t cy, int32_t margin, int32_t left, int32_t right)
{
    return x >= cx - left - margin && x <= cx + 0x13F + right + margin &&
           y >= cy - margin && y <= cy + 0xC7 + margin;
}

/* A spawn spot has just come into view: it's in the screen (32 pixels around) now and wasn't
 * before this frame's scroll. Not while the camera is held. */
uint32_t spawn_in_view(uint32_t spot)
{
    int32_t x = I32(spot + OBJ_SPAWN_X), y = I32(spot + OBJ_SPAWN_Y);
    int32_t cx = I32(CAMERA_X), cy = I32(CAMERA_Y), lx = I32(CAMERA_LAST_X), ly = I32(CAMERA_LAST_Y);
    return view_appears(spot, in_view(x, y, cx, cy, 0x20, 0, 0), in_view(x, y, lx, ly, 0x20, 0, 0),
                        in_view(x, y, cx, cy, 0x20, view_left, view_right),
                        in_view(x, y, lx, ly, 0x20, view_was_left, view_was_right));
}

/* The same by x only; with `again`, a spot already in view counts too. */
uint32_t spawn_in_view_x(uint32_t spot, uint32_t again)
{
    int32_t x = I32(spot + OBJ_SPAWN_X);
    int32_t last = I32(CAMERA_LAST_X), now = I32(CAMERA_X);
    if ((uint16_t)again)
        return !(U8(GAME_FLAGS) & 8) && x >= now - view_left - 0x20 && x <= now + view_right + 0x15F;
    return view_appears(spot, x >= now - 0x20 && x <= now + 0x15F, x >= last - 0x20 && x <= last + 0x15F,
                        x >= now - view_left - 0x20 && x <= now + view_right + 0x15F,
                        x >= last - view_was_left - 0x20 && x <= last + view_was_right + 0x15F);
}

/* Frees an object's group: each of the type's slots from `group` on. */
static void free_group(uint32_t group)
{
    if (!group)
        return;
    uint32_t o = group;
    for (int32_t i = 0; i < I32(TYPE_SLOTS + U32(group) * 4); i++, o += OBJ_SIZE) {
        U16(o + OBJ_FLAGS) = 0;
        U16(o + 0x19) = 0;
    }
}

/* An object on screen that has gone 64 pixels off it (or any, while the camera is held) is
 * removed with its group. Returns 1 if it was. */
uint32_t object_despawn_off(uint32_t obj, uint32_t group)
{
    if (!(U8(obj + OBJ_FLAGS) & ON_SCREEN))
        return 0;
    int32_t x = I32(obj + OBJ_X), y = I32(obj + OBJ_Y), cx = I32(CAMERA_X), cy = I32(CAMERA_Y);
    if (in_view(x, y, cx, cy, 0x40, view_left, view_right) && !(U8(GAME_FLAGS) & 8) &&
        (in_view(x, y, cx, cy, 0x40, 0, 0) || !view_gives_way(obj)))
        return 0;
    free_group(group);
    return 1;
}

/* The same by x only. */
uint32_t object_despawn_off_x(uint32_t obj, uint32_t group)
{
    if (!(U8(obj + OBJ_FLAGS) & ON_SCREEN))
        return 0;
    int32_t x = I32(obj + OBJ_X), cx = I32(CAMERA_X);
    if (x >= cx - view_left - 0x40 && x <= cx + view_right + 0x17F && !(U8(GAME_FLAGS) & 8) &&
        ((x >= cx - 0x40 && x <= cx + 0x17F) || !view_gives_way(obj)))
        return 0;
    free_group(group);
    return 1;
}

/* Animation scripts are 18-byte steps; a step can carry a label (the word at +4). */
static uint32_t anim_find(uint32_t script, uint32_t label)
{
    uint32_t i = 0;
    while (U16(script + i * ANIM_STEP_SIZE + 4) != (uint16_t)label)
        i++;                    /* as the original: the label must be there */
    return i;
}

/* To the step with a label, keeping where the script was (to come back to). */
void anim_call(uint32_t script, uint32_t obj, uint32_t label)
{
    U8(obj + OBJ_ANIM_TIME) = 0;
    U8(obj + OBJ_ANIM_TIME + 1) = 0;
    U32(obj + OBJ_ANIM_RETURN) = U32(obj + OBJ_ANIM_STEP);
    U32(obj + OBJ_ANIM_STEP) = anim_find(script, label);
}

/* To the step with a label. */
void anim_goto(uint32_t script, uint32_t obj, uint32_t label)
{
    U8(obj + OBJ_ANIM_TIME) = 0;
    U8(obj + OBJ_ANIM_TIME + 1) = 0;
    U32(obj + OBJ_ANIM_STEP) = anim_find(script, label);
}

/* Undoes object_step: the fractions go back, and a pixel back each time they borrow. */
void object_step_back(uint32_t obj)
{
    int32_t fx = U8(obj + OBJ_FRAC_X) - U8(obj + OBJ_STEP_X);
    U8(obj + OBJ_FRAC_X) = (uint8_t)fx;
    if (fx < 0)
        I32(obj + OBJ_X) -= I8(obj + OBJ_DIR_X);
    int32_t fy = U8(obj + OBJ_FRAC_Y) - U8(obj + OBJ_STEP_Y);
    U8(obj + OBJ_FRAC_Y) = (uint8_t)fy;
    if (fy < 0)
        I32(obj + OBJ_Y) -= I8(obj + OBJ_DIR_Y);
}

/* The pixels of the next move along an aimed path (object_aim_at), x and y: the whole pixels,
   and one more each time the fraction carries. */
uint32_t object_next_x(uint32_t obj)
{
    uint32_t f = U8(obj + OBJ_FRAC_X) + U8(obj + OBJ_STEP_X);
    U8(obj + OBJ_FRAC_X) = (uint8_t)f;
    return U32(obj + OBJ_AIM_X) + ((f & 0xFF00) ? (uint32_t)(int32_t)I8(obj + OBJ_DIR_X) : 0);
}

uint32_t object_next_y(uint32_t obj)
{
    uint32_t f = U8(obj + OBJ_FRAC_Y) + U8(obj + OBJ_STEP_Y);
    U8(obj + OBJ_FRAC_Y) = (uint8_t)f;
    return U32(obj + OBJ_AIM_Y) + ((f & 0xFF00) ? (uint32_t)(int32_t)I8(obj + OBJ_DIR_Y) : 0);
}

/* 1 if the object is on the screen or within 0x40 of it, and the camera isn't held. */
uint32_t object_near_view(uint32_t obj)
{
    int32_t x = I32(obj + OBJ_X), y = I32(obj + OBJ_Y);
    int32_t cx = I32(CAMERA_X), cy = I32(CAMERA_Y);
    if (cx - view_left - 0x40 > x || cx + view_right + 0x17F < x || cy - 0x40 > y || cy + 0x107 < y)
        return 0;
    return (U8(GAME_FLAGS) & 8) ? 0 : 1;
}

/* A checkpoint: once X is in its box, the restart point is set and the checkpoint is gone. */
void checkpoint_touch(uint32_t obj)
{
    int32_t x = I32(PLAYER_X), y = I32(PLAYER + OBJ_Y);
    if (x < I32(obj + OBJ_CHECK_LEFT) || x > I32(obj + OBJ_CHECK_RIGHT)
        || y < I32(obj + OBJ_CHECK_TOP) || y > I32(obj + OBJ_CHECK_BOTTOM))
        return;
    U8(GAME_FLAGS) |= 2;
    I32(RESTART_X) = I32(obj + OBJ_SPAWN_X) - 8;
    U32(RESTART_Y) = U32(obj + OBJ_SPAWN_Y);
    U16(obj + OBJ_FLAGS) = 0;
}

/* A rider landing on a platform from above moves with it: by the platform's last move in x,
   and up out of it by the overlap hitbox_collide found. */
void object_ride(uint32_t platform, uint32_t rider)
{
    if (I32(rider + OBJ_LAST_BOTTOM) > I32(platform + OBJ_LAST_TOP)
        || I32(rider + OBJ_BOTTOM) < I32(platform + OBJ_TOP))
        return;
    if ((hitbox_collide(rider, platform) & 0xFFFF) == 0)
        return;
    U32(PUSH_X) = U32(platform + OBJ_LAST_SPEED_X);
    U32(PUSH_Y) = U32(HIT_OVERLAP_Y);
    I32(rider + OBJ_X) += I32(PUSH_X);
    I32(rider + OBJ_Y) += I32(PUSH_Y);
    object_set_frame(rider, U32(rider + OBJ_FRAME));
    U8(platform + OBJ_FLAGS2) |= 8;
    U8(rider + OBJ_FLAGS2) |= 4;
}

/* After an enemy is beaten: one of the items 9 to 0xD, by chance, or none (more than half the
   time). */
void drop_random_item(uint32_t obj)
{
    uint32_t roll = ASM0(RAND) & 0x7F;
    uint32_t type;
    if (roll < 0x0E)
        type = 9;
    else if (roll < 0x1C)
        type = 0xA;
    else if (roll < 0x2A)
        type = 0xB;
    else if (roll < 0x38)
        type = 0xC;
    else if (roll == 0x38)
        type = 0xD;
    else
        return;
    object_spawn(obj, type);
}

/* A new object of a type, in the first free one of the 32, at its parent's place with its
   frame, facing and aim; then the type's start routine (OBJECT_INIT_TABLE) sets it going.
   Nothing while the camera is held (game flag 8), or when none is free. */
void object_spawn(uint32_t parent, uint32_t type)
{
    if (U8(GAME_FLAGS) & 8)
        return;
    for (uint32_t obj = OBJECTS; obj < OBJECTS + 32 * OBJ_SIZE; obj += OBJ_SIZE) {
        if (U8(obj + OBJ_FLAGS) & IN_USE)
            continue;
        U32(obj + OBJ_TYPE) = type;
        U8(obj + OBJ_FACING) = U8(parent + OBJ_FACING);
        U32(obj + OBJ_X) = U32(parent + OBJ_X);
        U32(obj + OBJ_Y) = U32(parent + OBJ_Y);
        U32(obj + OBJ_FRAME) = U32(parent + OBJ_FRAME);
        U32(obj + OBJ_AIM_X) = U32(parent + OBJ_AIM_X);
        U32(obj + OBJ_AIM_Y) = U32(parent + OBJ_AIM_Y);
        U32(obj + OBJ_SPEED_X) = 0;
        U32(obj + OBJ_SPEED_Y) = 0;
        U16(obj + 0x19) = 0;
        U16(obj + OBJ_FLAGS) = 0;
        U16(obj + OBJ_ENERGY) = 0;
        U16(obj + OBJ_DAMAGE) = 0;
        U16(obj + 0x80) = 0;
        ASM(U32(OBJECT_INIT_TABLE + 4 * type), obj);
        return;
    }
}
