/* The sprite lists: each frame the objects to draw are put in lists, one per layer, each
 * entry an object's frame clipped to the screen. Matching the original byte for byte. */
#include "mmx.h"

struct sprite { char _[0x22]; };        /* one entry: what sprite_setup fills in */
extern short sprite_setup(int camera_x, int camera_y, struct object *obj, struct frame *frame,
                          struct sprite *sprite);

extern struct sprite sprites_0[16], sprites_1[0x38], sprites_2[0x38], sprites_3[0x60], sprites_4[0x60];
extern struct sprite sprites_top[16];   /* the single sprite, then up to 15 more */
extern int sprite_count_0, sprite_count_1, sprite_count_2, sprite_count_3, sprite_count_4;
extern int sprite_count_top;
/* the most each list has held */
extern int sprite_most_0, sprite_most_1, sprite_most_top, sprite_most_2, sprite_most_3, sprite_most_4;

/* Each adds an object's sprite to its list if there is room and the sprite is on screen: 1 if
 * it did. */
int sprite_list_0(int camera_x, int camera_y, struct object *obj, struct frame *frame)
{
    int added;

    added = 0;
    if (sprite_count_0 < 16 && sprite_setup(camera_x, camera_y, obj, frame, &sprites_0[sprite_count_0])) {
        sprite_count_0++;
        if (sprite_most_0 < sprite_count_0)
            sprite_most_0 = sprite_count_0;
        added = 1;
    }
    return added;
}

int sprite_list_1(int camera_x, int camera_y, struct object *obj, struct frame *frame)
{
    int added;

    added = 0;
    if (sprite_count_1 < 56 && sprite_setup(camera_x, camera_y, obj, frame, &sprites_1[sprite_count_1])) {
        sprite_count_1++;
        if (sprite_most_1 < sprite_count_1)
            sprite_most_1 = sprite_count_1;
        added = 1;
    }
    return added;
}

/* the one sprite drawn over the lists (X); sprite_single_set says whether it was.
 * NOT YET MATCHING: the original keeps `added` in ebx on both paths, with a return on each;
 * Watcom folds it to constants when written so, and shares the return when not. */
short sprite_single(int camera_x, int camera_y, struct object *obj, struct frame *frame)
{
    short added;

    added = 0;
    if (sprite_setup(camera_x, camera_y, obj, frame, &sprites_top[0])) {
        sprite_single_set = 1;
        added = 1;
    } else
        sprite_single_set = 0;
    return added;
}

/* NOT YET MATCHING by one register: the original compares the high-water mark in eax, this
 * in ebx. */
int sprite_list_extra(int camera_x, int camera_y, struct object *obj, struct frame *frame)
{
    int added;

    added = 0;
    if (sprite_count_top < 15 && sprite_setup(camera_x, camera_y, obj, frame, &sprites_top[sprite_count_top + 1])) {
        sprite_count_top++;
        if (sprite_most_top < sprite_count_top)
            sprite_most_top = sprite_count_top;
        added = 1;
    }
    return added;
}

int sprite_list_2(int camera_x, int camera_y, struct object *obj, struct frame *frame)
{
    int added;

    added = 0;
    if (sprite_count_2 < 56 && sprite_setup(camera_x, camera_y, obj, frame, &sprites_2[sprite_count_2])) {
        sprite_count_2++;
        if (sprite_most_2 < sprite_count_2)
            sprite_most_2 = sprite_count_2;
        added = 1;
    }
    return added;
}

int sprite_list_3(int camera_x, int camera_y, struct object *obj, struct frame *frame)
{
    int added;

    added = 0;
    if (sprite_count_3 < 96 && sprite_setup(camera_x, camera_y, obj, frame, &sprites_3[sprite_count_3])) {
        sprite_count_3++;
        if (sprite_most_3 < sprite_count_3)
            sprite_most_3 = sprite_count_3;
        added = 1;
    }
    return added;
}

int sprite_list_4(int camera_x, int camera_y, struct object *obj, struct frame *frame)
{
    int added;

    added = 0;
    if (sprite_count_4 < 96 && sprite_setup(camera_x, camera_y, obj, frame, &sprites_4[sprite_count_4])) {
        sprite_count_4++;
        if (sprite_most_4 < sprite_count_4)
            sprite_most_4 = sprite_count_4;
        added = 1;
    }
    return added;
}

/* a bar put off till the status display is drawn (meter_draw_later) */
extern int meter_later, meter_x, meter_y, meter_units;

/* An energy bar at (x, y) on the screen: its cap (above the bar's full height), the icon at the
 * bottom, and a 2-pixel segment for each unit. A bar right of x = 160 is drawn later. */
void meter_draw(int x, int y, int units, int max, struct frame *icon)
{
    struct object m;
    int i;

    if (x > 160) {
        meter_later = 1;
        meter_x = x;
        meter_y = y;
        meter_units = units;
        return;
    }
    m.x = camera_x + x;
    m.y = camera_y + y - (max * 2 - 32);
    m.facing.all = 0;
    object_set_frame(&m, &fx_frames[3]);
    sprite_list_4(camera_x, camera_y, &m, m.frame);
    m.y = camera_y + y;
    object_set_frame(&m, icon);
    sprite_list_4(camera_x, camera_y, &m, m.frame);
    object_set_frame(&m, &fx_frames[4]);
    for (i = 0; i < units; i++) {
        sprite_list_4(camera_x, camera_y, &m, m.frame);
        m.y -= 2;
    }
}

/* the bar meter_draw put off, with the boss's icon */
void meter_draw_later(void)
{
    struct object m;
    int i;

    if (meter_later) {
        meter_later = 0;
        m.x = camera_x + meter_x;
        m.y = camera_y + meter_y - 32;
        m.facing.all = 0;
        object_set_frame(&m, &fx_frames[3]);
        sprite_list_4(camera_x, camera_y, &m, m.frame);
        m.y = camera_y + meter_y;
        object_set_frame(&m, &fx_frames[2]);
        sprite_list_4(camera_x, camera_y, &m, m.frame);
        object_set_frame(&m, &fx_frames[4]);
        for (i = 0; i < meter_units; i++) {
            sprite_list_4(camera_x, camera_y, &m, m.frame);
            m.y -= 2;
        }
    }
}
