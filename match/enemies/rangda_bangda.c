/* Rangda bangda.
 * Not here yet, as they don't match: enemy_79_rangda_bangda. */
#include "enemy.h"

extern struct { unsigned short first, count; } type_bands[]; /* per type: palette_set_band's arguments */
extern int rangda_colors;               /* which of its palettes */
extern int flash_type, spit_set;
extern void palette_set_band(int band, int count, int set);

/* the part's colours, white while it's hit */
void rangda_flash(struct object *obj)
{
    long n;
    long n2;
    long type;

    if (obj->flags.hurt && ((unsigned short)obj->count)) {
        if (!(AS_INT(obj->count) & 0x2)) {
            type = obj->type;
            flash_type = type;
            palette_set_band(type_bands[type].first + rangda_colors, type_bands[type].count, 3);
        } else {
            n = type_bands[obj->type].count << 4;
            n2 = n;
            do {
                palette_set_color(n2, 63, 63, 63);
                n2++;
            } while (n2 != n + 16);
        }
    }
}

/* eight pieces */
void rangda_pieces(void)
{
    long i;

    spawner.facing.all = 0;
    for (i = 0; i < 8; i++) {
        spawner.frame = &stage_frames[spit_set + 12 + (rand() & 3)];
        spawner.aim_x = (rand() & 0xC) - 6;
        spawner.aim_y = (rand() & 7) - 5;
        object_spawn(&spawner, 40);
    }
    sound_play(37);
}
