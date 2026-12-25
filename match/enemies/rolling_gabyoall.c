/* Rolling gabyoall: rolls around pipes. */
#include "enemy.h"

extern struct { unsigned short first, count; } type_bands[]; /* per type: palette_set_band's arguments */
extern int pipe_roller_set, scratch;
extern short object_hurt_player(struct object *obj);
extern void palette_set_band(int band, int count, int set);
extern void object_reset(struct object *obj, struct object *spot, int type, struct frame *frame, int hits);
extern short spawn_in_view(struct object *spot);
extern short object_despawn_off(struct object *obj, struct object *group);

/* rolls around pipes */
void enemy_57_rolling_gabyoall(struct object *obj)
{
    long n;
    long steps2;
    struct object *me;

    me = obj;
    if (object_despawn_off(me, me) != 0)
        me->flags.in_use = 1;
    else if (!me->flags.on_screen) {
        if (spawn_in_view(me) != 0) {
            scratch = me->type;
            palette_set_band(type_bands[scratch].first, type_bands[scratch].count, 3);
            object_reset(me, me, 87, &stage_frames[pipe_roller_set], 1);
            FLAGS_LOW(me) |= F_SHOOTABLE | F_DRAWN | F_ON_SCREEN;
            me->weapon = 0;
            *((unsigned char *)(&me->y)) &= 0xF0;
            me->steps = 0;
            me->damage = 3;
            me->speed_x = 2;
            me->y -= 8;
            me->state.b.s0 = 0;
        }
    } else {
        me->x += me->speed_x;
        if (me->x >= me->range_right) {
            me->x = me->range_right;
            me->speed_x = -me->speed_x;
            me->timer = 0;
        }
        if (me->x <= me->range_left) {
            me->x = me->range_left;
            me->speed_x = -me->speed_x;
            me->timer = 0;
        }
        if ((!(((long)rand()) % 30)) && me->timer >= (short)5) {
            me->speed_x = -me->speed_x;
            me->timer = 0;
        }
        n = player.x - me->x;
        if (n < 0)
            n = -n;
        if (n >= 0xA0 && (!(((long)rand()) % 3)) && (player.x > me->x && me->speed_x < 0
                || player.x < me->x && me->speed_x > 0)) {
            me->speed_x = -me->speed_x;
            me->timer = 0;
        }
        if (!me->state.b.s0) {
            steps2 = me->steps / 3 % 8;
            if (steps2 <= 3 && steps2 >= 1)
                me->flags.list_0 = 1;
            else
                me->flags.list_0 = 0;
            switch (steps2) {
            case 0:
            case 1:
                me->frame = &stage_frames[pipe_roller_set + steps2];
                break;
            case 2:
                me->flags.drawn = 0;
                break;
            default:
                me->flags.drawn = 1;
                me->frame = &stage_frames[steps2 - 1 + pipe_roller_set];
                break;
            }
            me->steps++;
            me->steps %= 24;
            if (((!steps2) || steps2 == 4) && (!(((long)rand()) % 5))) {
                if (steps2 == 4)
                    me->state.b.s1 = 1;
                else
                    me->state.b.s1 = 0;
                me->state.b.s0 = 1;
                me->steps = 30;
            }
            me->timer++;
        } else {
            me->steps--;
            if (me->steps == (short)0) {
                me->state.b.s0 = 0;
                me->steps = (me->state.b.s1) ? (12) : (0);
            }
        }
        object_set_frame(me, me->frame);
        object_hurt_player(me);
    }
}
