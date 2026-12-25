/* Made by tools/port_enemies.py from match/enemies/rolling_gabyoall.c: not to be edited. */
/* Rolling Gabyoall: rolls round a pipe as it goes along it, half the time behind it, and turns back at the
 * ends of its range, by chance, or towards X when he is far. */
#include "enemy.h"

extern struct { unsigned short set, band; } type_bands[]; /* per type: its palette set and its band */
extern int pipe_roller_set, scratch;
extern short object_hurt_player(struct object *obj);
extern void palette_set_band(int set, int band, int unused);
extern void object_reset(struct object *obj, struct object *spot, int type, struct frame *frame, int hits);
extern short spawn_in_view(struct object *spot);
extern short object_despawn_off(struct object *obj, struct object *group);
#include "rolling_gabyoall.h"

/* its state */
#define paused   s0                     /* 30 frames, at one side of the pipe */
#define half_way s1                     /* which side: half a turn on from the first */

/* turn: the eighths of a turn it has made; 1 to 3 are behind the pipe */
void enemy_57_rolling_gabyoall(struct object *obj)
{
    long distance;
    long turn;
    struct object *me;

    me = obj;
    if (object_despawn_off(me, me) != 0)
        me->flags.in_use = 1;
    else if (!me->flags.on_screen) {
        if (spawn_in_view(me) != 0) {
            scratch = me->type;
            palette_set_band(type_bands[scratch].set, type_bands[scratch].band, 3);
            object_reset(me, me, 87, &stage_frames[pipe_roller_set], 1);
            FLAGS_LOW(me) |= F_SHOOTABLE | F_DRAWN | F_ON_SCREEN;
            me->weapon = 0;
            *((unsigned char *)(&me->y)) &= 0xF0;
            me->steps = 0;
            me->damage = 3;
            me->speed_x = 2;
            me->y -= 8;
            me->state.b.paused = 0;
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
        distance = player.x - me->x;
        if (distance < 0)
            distance = -distance;
        if (distance >= 0xA0 && (!(((long)rand()) % 3)) && (player.x > me->x && me->speed_x < 0
                || player.x < me->x && me->speed_x > 0)) {
            me->speed_x = -me->speed_x;
            me->timer = 0;
        }
        if (!me->state.b.paused) {
            turn = me->steps / 3 % 8;
            if (turn <= 3 && turn >= 1)
                me->flags.list_0 = 1;
            else
                me->flags.list_0 = 0;
            switch (turn) {
            case 0:
            case 1:
                KEEP(me->frame, &stage_frames[pipe_roller_set + turn]);
                break;
            case 2:
                me->flags.drawn = 0;
                break;
            default:
                me->flags.drawn = 1;
                KEEP(me->frame, &stage_frames[turn - 1 + pipe_roller_set]);
                break;
            }
            me->steps++;
            me->steps %= 24;
            if (((!turn) || turn == 4) && (!(((long)rand()) % 5))) {
                if (turn == 4)
                    me->state.b.half_way = 1;
                else
                    me->state.b.half_way = 0;
                me->state.b.paused = 1;
                me->steps = 30;
            }
            me->timer++;
        } else {
            me->steps--;
            if (me->steps == (short)0) {
                me->state.b.paused = 0;
                me->steps = (me->state.b.half_way) ? (12) : (0);
            }
        }
        object_set_frame(me, HOST(me->frame));
        object_hurt_player(me);
    }
}
