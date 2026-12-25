/* Lift cannon: a flying platform with a Turn Cannon on it. */
#include "enemy.h"

extern struct { unsigned short first, count; } type_bands[]; /* per type: palette_set_band's arguments */
extern int scratch, cannon_plate2_set, star_set;
extern char lift_cannon_script[];
extern void palette_set_band(int band, int count, int set);
extern short spawn_in_view(struct object *spot);
extern short spawn_in_view_x(struct object *spot, short again);
extern void object_save_box(struct object *obj);
extern void anim_run(struct anim_step *script, struct object *obj);
extern void object_reset(struct object *obj, struct object *spot, int type, struct frame *frame, int hits);

/* a flying platform with a Turn Cannon on it */
void enemy_54_lift_cannon(struct object *obj)
{
    struct object *me;
    struct object *part1;

    me = obj;
    part1 = &obj[1];
    if (!me->flags.on_screen) {
        if (stage == STAGE_SIGMA_1 || spawn_in_view(obj) != 0) {
            scratch = obj->type;
            palette_set_band(type_bands[scratch].first, type_bands[scratch].count, 3);
            object_reset(me, obj, 84, &stage_frames[cannon_plate2_set], 0);
            FLAGS_LOW(me) |= F_SOLID | F_DRAWN | F_ON_SCREEN;
            me->state.all = 0;
            me->facing.all = 0;
            if (!(AS_INT(obj->spawn_facing) & 0x80)) {
                part1->type = 30;
                FLAGS(part1) = F_IN_USE;
                part1->state.all = 2;
                part1->x = me->x;
                part1->y = me->y;
                part1->facing.all = 0;
                object_set_frame(part1, &stage_frames[star_set]);
                part1->x = me->x;
                part1->spawn_x = part1->x;
                part1->y = me->top - (part1->bottom - part1->y);
                part1->spawn_y = part1->y;
                object_set_frame(part1, part1->frame);
            }
        }
    } else {
        if (stage == STAGE_BOOMER_KUWANGER && spawn_in_view(obj) != 0 || stage == STAGE_SIGMA_1 && spawn_in_view_x(obj, 0) != 0
                || stage == STAGE_SIGMA_2 && spawn_in_view(obj) != 0) {
            scratch = obj->type;
            palette_set_band(type_bands[scratch].first, type_bands[scratch].count, 3);
        }
        object_save_box(me);
        anim_run(lift_cannon_script, me);
        if (me->steps <= (short)0 && (!part1->state.b.s2)) {
            part1->state.b.s0 = 0;
            if (me->state.b.s0) {
                me->speed_x = -2;
                object_set_frame(me, me->frame);
                if (me->left < me->range_left) {
                    *((unsigned char *)(&me->state)) ^= 1;
                    me->steps = 10;
                }
            } else {
                me->speed_x = 2;
                object_set_frame(me, me->frame);
                if (me->right > me->range_right) {
                    *((unsigned char *)(&me->state)) ^= 1;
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
    object_set_frame(me, me->frame);
    if (part1->flags.on_screen) {
        part1->x = me->x;
        part1->y = me->top - (part1->bottom - part1->y);
        object_set_frame(part1, part1->frame);
    }
}
