/* Made by tools/port_enemies.py from match/enemies/lift_cannon.c: not to be edited. */
/* Lift cannon: a flying platform with a Turn Cannon on it. */
#include "enemy.h"

extern struct { unsigned short set, band; } type_bands[]; /* per type: its palette set and its band */
extern int scratch, cannon_plate2_set, star_set;
extern char lift_cannon_script[];
extern void palette_set_band(int set, int band, int unused);
extern short spawn_in_view(struct object *spot);
extern short spawn_in_view_x(struct object *spot, short again);
extern void object_save_box(struct object *obj);
extern void anim_run(struct anim_step *script, struct object *obj);
extern void object_reset(struct object *obj, struct object *spot, int type, struct frame *frame, int hits);
#include "lift_cannon.h"

/* the platform's state */
#define going_left      s0
/* the cannon's (turn_cannon.c) */
#define waiting         s0              /* for the platform to move */
#define on_lift         s1              /* it stands on a platform */
#define firing          s2              /* the platform waits */

/* a flying platform with a Turn Cannon on it */
void enemy_54_lift_cannon(struct object *obj)
{
    struct object *me;
    struct object *cannon;

    me = obj;
    cannon = &obj[1];
    if (!me->flags.on_screen) {
        if (stage == STAGE_SIGMA_1 || spawn_in_view(obj) != 0) {
            scratch = obj->type;
            palette_set_band(type_bands[scratch].set, type_bands[scratch].band, 3);
            object_reset(me, obj, 84, &stage_frames[cannon_plate2_set], 0);
            FLAGS_LOW(me) |= F_SOLID | F_DRAWN | F_ON_SCREEN;
            me->state.all = 0;
            me->facing.all = 0;
            if (!(AS_INT(obj->spawn_facing) & 0x80)) {
                cannon->type = 0x1E;
                FLAGS(cannon) = F_IN_USE;
                cannon->state.all = BIT(on_lift);
                cannon->x = me->x;
                cannon->y = me->y;
                cannon->facing.all = 0;
                object_set_frame(cannon, &stage_frames[star_set]);
                cannon->x = me->x;
                cannon->spawn_x = cannon->x;
                cannon->y = me->top - (cannon->bottom - cannon->y);
                cannon->spawn_y = cannon->y;
                object_set_frame(cannon, HOST(cannon->frame));
            }
        }
    } else {
        if (stage == STAGE_BOOMER_KUWANGER && spawn_in_view(obj) != 0 || stage == STAGE_SIGMA_1
            && spawn_in_view_x(obj, 0) != 0
                || stage == STAGE_SIGMA_2 && spawn_in_view(obj) != 0) {
            scratch = obj->type;
            palette_set_band(type_bands[scratch].set, type_bands[scratch].band, 3);
        }
        object_save_box(me);
        anim_run(lift_cannon_script, me);
        if (me->steps <= (short)0 && (!cannon->state.b.firing)) {
            cannon->state.b.waiting = 0;
            if (me->state.b.going_left) {
                me->speed_x = -2;
                object_set_frame(me, HOST(me->frame));
                if (me->left < me->range_left) {
                    *((unsigned char *)(&me->state)) ^= BIT(going_left);
                    me->steps = 10;
                }
            } else {
                me->speed_x = 2;
                object_set_frame(me, HOST(me->frame));
                if (me->right > me->range_right) {
                    *((unsigned char *)(&me->state)) ^= BIT(going_left);
                    me->steps = 10;
                }
            }
        } else {
            me->speed_x = 0;
            me->steps--;
        }
        me->last_speed_x = me->speed_x;
        me->x += me->last_speed_x;
    }
    object_set_frame(me, HOST(me->frame));
    if (cannon->flags.on_screen) {
        cannon->x = me->x;
        cannon->y = me->top - (cannon->bottom - cannon->y);
        object_set_frame(cannon, HOST(cannon->frame));
    }
}
