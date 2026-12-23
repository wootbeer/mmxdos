/* Not the original's: the port's Wide mode, where enemies are active further than the screen.
 * The game has a few palette bands for enemies, and each type sets its own colours in one as it
 * appears. The stages are laid out so that no two types need the same band at once, for the original's
 * distances; at Wide's, some would. An enemy whose band is taken waits until it's where the original
 * would have it, and one whose band others need goes where it would have gone there. */
#include "mmx.h"

int32_t view_left, view_right, view_was_left, view_was_right;
uint8_t view_waiting[VIEW_SPOTS];       /* enemies to appear at the original's distance */

static int slot(uint32_t obj)
{
    uint32_t i = (obj - ENEMIES) / OBJ_SIZE;
    return obj >= ENEMIES && i < VIEW_SPOTS ? (int)i : -1;
}

/* whether an enemy that's active has other colours in this one's band; only those within the
 * original's distance count, or all */
static int band_taken(uint32_t obj, int near_only)
{
    uint32_t type = U32(obj + OBJ_TYPE), colours, band;
    int32_t n = I32(ENEMY_COUNT), cx = I32(CAMERA_X), cy = I32(CAMERA_Y);
    int32_t left = near_only ? 0 : view_left, right = near_only ? 0 : view_right;

    if (type >= 0x80 || !(band = U16(TYPE_BANDS + 2 + type * 4)))
        return 0;
    colours = U16(TYPE_BANDS + type * 4);
    for (int32_t i = 0; i < n && i < VIEW_SPOTS; i++) {
        uint32_t o = ENEMIES + (uint32_t)i * OBJ_SIZE, t = U32(o + OBJ_TYPE);
        if (o == obj || !(U8(o + OBJ_FLAGS) & ON_SCREEN) || t >= 0x80)
            continue;
        if (U16(TYPE_BANDS + 2 + t * 4) != band || U16(TYPE_BANDS + t * 4) == colours)
            continue;
        int32_t x = I32(o + OBJ_X), y = I32(o + OBJ_Y);
        if (x >= cx - 0x40 - left && x <= cx + 0x17F + right && y >= cy - 0x40 && y <= cy + 0x107)
            return 1;                   /* some are active at any distance: those don't count */
    }
    return 0;
}

/* An enemy's spot: it's in view at the original's distance now, was then, and the same at Wide's. */
uint32_t view_appears(uint32_t spot, int now, int was, int wide_now, int wide_was)
{
    int i = slot(spot), held = U8(GAME_FLAGS) & 8;      /* then nothing appears */

    if (!(view_left | view_right | view_was_left | view_was_right) || i < 0)
        return now && !was && !held;
    if (!wide_now) {
        view_waiting[i] = 0;
        return 0;
    }
    if (!wide_was) {
        if (now || (!held && !band_taken(spot, 0)))
            return !held;
        view_waiting[i] = 1;
        return 0;
    }
    if (view_waiting[i] && now && !was) {
        view_waiting[i] = 0;
        return !held;
    }
    return 0;
}

/* An enemy between the original's distance and Wide's is to go: its colours are needed. */
int view_gives_way(uint32_t obj)
{
    int i = slot(obj);

    if (!(view_left | view_right) || i < 0 || !band_taken(obj, 1))
        return 0;
    view_waiting[i] = 1;
    return 1;
}
