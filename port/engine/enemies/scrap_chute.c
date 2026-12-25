/* Made by tools/port_enemies.py from match/enemies/scrap_chute.c: not to be edited. */
/* Scrap chute: lets out scrap robots, whole or broken, one every 100 frames while X isn't right under it; up
 * to five at once. */
#include "enemy.h"

extern struct { unsigned short set, band; } type_bands[]; /* per type: its palette set and its band */
extern int scratch;
extern short object_despawn_off(struct object *obj, struct object *group);
extern void palette_set_band(int set, int band, int unused);
extern short spawn_in_view(struct object *spot);
#include "scrap_chute.h"

/* a robot's state */
#define whole s1                        /* the whole one; both types clear it as they start */

void enemy_50_scrap_chute(struct object *obj)
{
    struct object *robots[5];
    struct object *flashes[5];
    long n;
    struct object *robot;
    struct object *flash;
    long i;
    long empty;
    long distance;
    struct object *me;

    me = obj;
    robot = &obj[1];
    flash = &obj[2];
    for (n = 0; n < 5; n++) {
        robots[n] = &robot[n * 2];
        flashes[n] = &flash[n * 2];
    }
    if (object_despawn_off(me, NOTHING) != 0)
        me->flags.on_screen = 0;
    else if (!me->flags.on_screen) {
        if (spawn_in_view(me) != 0) {
            scratch = obj->type;
            palette_set_band(type_bands[scratch].set, type_bands[scratch].band, 3);
            me->flags.on_screen = 1;
            me->x = (me->range_left + me->range_right) / 2;
            me->y = (me->check_top + me->check_bottom) / 2;
            me->steps = 0;
        }
    } else if (me->steps > (short)100) {
        me->steps = 0;
        for (i = 0, empty = -1; i < 5 && empty < 0; i++) {
            if (!robots[i]->flags.in_use)
                empty = i;
        }
        if (empty >= 0) {
            distance = player.x - me->x;
            if (distance < 0)
                distance = -distance;
            if (distance > 25) {
                robots[empty]->x = me->x;
                robots[empty]->y = me->y;
                robots[empty]->aim_x = (me->facing.b.left) ? (-1) : (1);
                robots[empty]->speed_y = 0;
                robots[empty]->flags.in_use = 1;
                robots[empty]->flags.on_screen = 0;
                if (rand() & 1) {
                    robots[empty]->type = 0x4E;
                    robots[empty]->state.b.whole = 1;
                } else {
                    robots[empty]->type = 0x4F;
                    robots[empty]->state.b.whole = 0;
                }
            }
        }
    } else {
        me->steps++;
    }
}
