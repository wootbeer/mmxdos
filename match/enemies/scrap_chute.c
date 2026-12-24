/* Scrap chute. */
#include "enemy.h"

extern struct { unsigned short first, count; } type_bands[]; /* per type: palette_set_band's arguments */
extern int flash_type;
extern short object_despawn_off(struct object *obj, struct object *group);
extern void palette_set_band(int band, int count, int set);
extern short spawn_in_view(struct object *spot);

void enemy_50_scrap_chute(struct object *obj)
{
    struct object *at00[5];
    struct object *at14[5];
    long n2;
    struct object *p;
    struct object *q;
    long i;
    long n4;
    long n6;
    struct object *me;

    me = obj;
    p = &obj[1];
    q = &obj[2];
    for (n2 = 0; n2 < 5; n2++) {
        at00[n2] = &p[n2 * 2];
        at14[n2] = &q[n2 * 2];
    }
    if (object_despawn_off(me, 0) != 0)
        me->flags.on_screen = 0;
    else if (!me->flags.on_screen) {
        if (spawn_in_view(me) != 0) {
            flash_type = obj->type;
            palette_set_band(type_bands[flash_type].first, type_bands[flash_type].count, 3);
            me->flags.on_screen = 1;
            me->x = (me->range_left + me->range_right) / 2;
            me->y = (me->check_top + me->check_bottom) / 2;
            me->steps = 0;
        }
    } else if (me->steps > (short)0x64) {
        me->steps = 0;
        for (i = 0, n4 = -1; i < 5 && n4 < 0; i++) {
            if (!at00[i]->flags.in_use)
                n4 = i;
        }
        if (n4 >= 0) {
            n6 = player.x - me->x;
            if (n6 < 0)
                n6 = -n6;
            if (n6 > 25) {
                at00[n4]->x = me->x;
                at00[n4]->y = me->y;
                at00[n4]->aim_x = (me->facing.b.left) ? (-1) : (1);
                at00[n4]->speed_y = 0;
                at00[n4]->flags.in_use = 1;
                at00[n4]->flags.on_screen = 0;
                if (rand() & 1) {
                    at00[n4]->type = 78;
                    at00[n4]->state.b.s1 = 1;
                } else {
                    at00[n4]->type = 79;
                    at00[n4]->state.b.s1 = 0;
                }
            }
        }
    } else {
        me->steps++;
    }
}
