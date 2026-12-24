/* Sigma.
 * Not here yet, as they don't match: enemy_7C_sigma. */
#include "enemy.h"

extern struct { unsigned short first, count; } type_bands[]; /* per type: palette_set_band's arguments */
extern int flash_type;
extern void palette_set_band(int band, int count, int set);

/* the part's colours, white while it's hit */
void sigma_flash(struct object *obj, long b, long c)
{
    long n;
    long n2;
    long type;

    if (obj->flags.hurt && ((unsigned short)obj->count)) {
        if (!(AS_INT(obj->count) & 0x2)) {
            type = obj->type;
            flash_type = type;
            palette_set_band(type_bands[type].first + b, c, 3);
        } else {
            n = c << 4;
            n2 = n;
            do {
                palette_set_color(n2, 63, 63, 63);
                n2++;
            } while (n2 != n + 16);
        }
    }
}

/* throws a piece: speed x, y, frame */
void sigma_piece(int dx, int dy, struct frame *frame)
{
    spawner.frame = frame;
    spawner.aim_x = dx;
    spawner.aim_y = dy;
    object_spawn(&spawner, 40);
}
