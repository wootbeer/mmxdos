/* Made by tools/port_enemies.py from match/enemies/molebore.c: not to be edited. */
/* Molebore: a small driller. It gathers speed towards X; at a ledge, or once X is behind it, it brakes and
 * turns. A wall throws it back in three hops. */
#include "enemy.h"

extern struct { unsigned short set, band; } type_bands[]; /* per type: its palette set and its band */
extern int probe_h, probe_dy, mole_set, scratch;
extern unsigned short land_hit;
extern void palette_set_band(int set, int band, short unused);
extern void object_reset(struct object *obj, struct object *spot, int type, struct frame *frame, short hits);
extern void drop_random_item(struct object *obj);
extern unsigned short layer_render(struct object *obj, int layer, int flags);
extern short object_hurt_player(struct object *obj);
extern short spawn_in_view(struct object *spot);
extern short object_despawn_off(struct object *obj, struct object *group);
#include "molebore.h"

/* its state */
#define braking  s0                     /* slows down, then turns round */
#define bouncing s1                     /* back from a wall, each hop lower */
#define spinning s2                     /* hit as it brakes, it may turn round and round from then on */

/* in none of its states it drives on, a little faster every second frame */
void enemy_1C_molebore(struct object *obj)
{
    struct object *me;
    long speed;

    me = obj;
    if (object_despawn_off(obj, obj) != 0)
        me->flags.in_use = 1;
    else if (!me->flags.on_screen) {
        if (spawn_in_view(obj) != 0) {
            scratch = obj->type;
            palette_set_band(type_bands[scratch].set, type_bands[scratch].band, 3);
            object_reset(me, obj, 28, &stage_frames[mole_set], 6);
            FLAGS_LOW(me) |= F_SHOOTABLE | F_DRAWN | F_ON_SCREEN;
            me->state.all = 0;
            me->weapon = 3;
            me->damage = 2;
        }
    } else if (me->hits > (short)0) {
        probe_h = 4;
        probe_dy = -4;
        if (me->state.b.spinning) {
            push_y = 0;
            push_x = 0;
            layer_render(me, 1, 1);
            me->x += push_x;
            me->y += push_y;
            me->steps++;
            if (me->steps < (short)3)
                object_set_frame(me, &stage_frames[mole_set + 2]);
            else if (me->steps < (short)5)
                object_set_frame(me, &stage_frames[mole_set + 3]);
            else if (me->steps < (short)7) {
                me->speed_x = 0;
                object_set_frame(me, &stage_frames[mole_set + 4]);
            } else if (me->steps < (short)9) {
                if (me->steps == (short)7)
                    me->facing.all ^= 0x80;
                object_set_frame(me, &stage_frames[mole_set + 2]);
            } else {
                if (me->facing.b.left)
                    me->speed_x = -1;
                else
                    me->speed_x = 1;
                me->steps = 0;
                object_set_frame(me, &stage_frames[mole_set]);
            }
        } else if (me->state.b.braking) {
            push_y = 0;
            push_x = 0;
            layer_render(me, 1, 1);
            me->x += push_x;
            me->y += push_y;
            if (me->speed_x < 0)
                speed = -me->speed_x;
            else
                speed = me->speed_x;
            me->steps++;
            if (me->steps < (short)5) {
                if (me->steps == (short)4 && speed > 1)
                    me->speed_x += (me->speed_x < 0) ? (1) : (-1);
                object_set_frame(me, &stage_frames[mole_set + 2]);
            } else if (me->steps < (short)9) {
                if (me->steps == (short)8 && speed > 1)
                    me->speed_x += (me->speed_x < 0) ? (1) : (-1);
                object_set_frame(me, &stage_frames[mole_set + 3]);
            } else if (me->steps < (short)12) {
                if (me->steps == (short)11) {
                    if (speed > 0)
                        me->speed_x += (me->speed_x < 0) ? (1) : (-1);
                }
                object_set_frame(me, &stage_frames[mole_set + 4]);
            } else if (me->steps < (short)18) {
                if (me->steps == (short)17) {
                    if (speed > 0)
                        me->speed_x += (me->speed_x < 0) ? (1) : (-1);
                }
                object_set_frame(me, &stage_frames[mole_set + 4]);
            } else {
                me->state.b.braking = 0;
                me->facing.all ^= 0x80;
                me->speed_x = 0;
                me->steps = 0;
                object_set_frame(me, &stage_frames[mole_set]);
            }
            if (me->count == (short)1 && (!((unsigned char)(rand() & 7))))
                me->state.b.spinning = 1;
        } else if (me->state.b.bouncing) {
            push_y = 0;
            push_x = (me->facing.b.left) ? (2) : (-2);
            me->speed_x = 0;
            land_hit = layer_render(me, 1, 1);
            me->x += push_x;
            me->y += push_y;
            me->steps++;
            if (me->steps > (short)3)
                me->steps = 0;
            object_set_frame(me, &stage_frames[(me->steps >> 1) + mole_set]);
            if (AS_INT((*(unsigned char *)&land_hit)) & MET_FLOOR) {
                me->aim_y += 2;
                if (me->aim_y >= 0) {
                    me->state.b.bouncing = 0;
                    me->steps = 0;
                } else {
                    me->speed_y = me->aim_y;
                }
            }
        } else {
            push_y = 0;
            if (AS_INT(me->steps) & 0x1)
                push_x = (me->facing.b.left) ? (-1) : (1);
            else
                push_x = 0;
            land_hit = layer_render(me, 1, 1);
            me->x += push_x;
            me->y += push_y;
            me->steps++;
            if (me->steps > (short)3)
                me->steps = 0;
            object_set_frame(me, &stage_frames[(me->steps >> 1) + mole_set]);
            if (!(AS_INT((*(unsigned char *)&land_hit)) & MET_FLOOR))
                me->speed_x = 0;
            else if (AS_INT((*(unsigned char *)&land_hit)) & MET_SIDE) {
                me->state.b.bouncing = 1;
                me->aim_y = -6;
                me->speed_y = -6;
            } else if (me->facing.b.left) {
                if (me->speed_x <= probe_dy && (!((unsigned char)(map_attr_at(me->x - 32, me->bottom + 15,
                        1).all & 0x81)))) {
                    me->state.b.braking = 1;
                    me->steps = 0;
                } else if (player.x - 16 > me->x && probe_dy + 1 >= me->speed_x) {
                    me->state.b.braking = 1;
                    me->steps = 0;
                }
            } else if (me->speed_x >= probe_h && (!((unsigned char)(map_attr_at(me->x + 32, me->bottom + 15,
                    1).all & 0x81)))) {
                me->state.b.braking = 1;
                me->steps = 0;
            } else if (player.x + 16 < me->x && probe_h - 1 <= me->speed_x) {
                me->state.b.braking = 1;
                me->steps = 0;
            }
        }
        object_hurt_player(me);
    } else {
        object_spawn(me, OBJ_EXPLOSION);
        drop_random_item(obj);
        FLAGS_LOW(me) &= ~(F_SHOOTABLE | F_DRAWN | F_ON_SCREEN);
    }
}
