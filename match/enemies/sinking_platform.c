/* Sinking platform: a flying platform that falls once X is on it. */
#include "enemy.h"

extern struct { unsigned short first, count; } type_bands[]; /* per type: palette_set_band's arguments */
extern int platform1_set, scratch;
extern void object_save_box(struct object *obj);
extern void object_spawn_at(struct object *obj, struct object *from, int dx, int dy, struct frame *frame);
extern void palette_set_band(int band, int count, int set);
extern void object_reset(struct object *obj, struct object *spot, int type, struct frame *frame, int hits);
extern short spawn_in_view(struct object *spot);
extern short object_despawn_off(struct object *obj, struct object *group);

/* a flying platform that falls once X is on it */
void enemy_68_sinking_platform(struct object *obj)
{
    struct object *me;
    struct object *part1;
    struct object *part2;

    me = obj;
    part1 = &obj[1];
    part2 = &obj[2];
    if (object_despawn_off(me, me) != 0)
        me->flags.in_use = 1;
    else if (!me->flags.on_screen) {
        if (spawn_in_view(me) != 0) {
            scratch = me->type;
            palette_set_band(type_bands[scratch].first, type_bands[scratch].count, 3);
            object_reset(me, me, 0x68, &stage_frames[platform1_set], 0);
            FLAGS_LOW(me) |= F_SOLID | F_DRAWN | F_ON_SCREEN;
            me->state.b.s0 = 1;
            me->weapon = 5;
            me->speed_y = 0;
            me->steps = 0;
            me->timer = 0;
        }
    } else if (me->state.b.s0) {
        object_save_box(me);
        object_set_frame(me, &stage_frames[platform1_set]);
        if (me->steps < (short)6) {
            part1->x = me->boxes[4];
            part1->y = me->boxes[5];
        } else {
            part1->x = me->boxes[6];
            part1->y = me->boxes[7];
        }
        object_set_frame(part1, &stage_frames[platform1_set + 1]);
        part1->flags.drawn = 1;
        object_spawn_at(part2, me, 0, 0, &stage_frames[platform1_set + 2 + (me->steps % 6 >> 1)]);
        part2->flags.drawn = 1;
        me->steps++;
        if (me->steps > (short)11)
            me->steps = 0;
        if (me->flags.ridden)
            me->state.b.s0 = 0;
    } else {
        object_save_box(me);
        me->timer++;
        if (me->timer > (short)16) {
            me->speed_y++;
            if (me->speed_y > 8)
                me->speed_y = 8;
            me->y += me->speed_y;
        }
        object_set_frame(me, &stage_frames[platform1_set]);
        if (me->steps < (short)6) {
            part1->x = me->boxes[4];
            part1->y = me->boxes[5];
        } else {
            part1->x = me->boxes[6];
            part1->y = me->boxes[7];
        }
        object_set_frame(part1, &stage_frames[platform1_set + 1]);
        part1->flags.drawn = 1;
        object_spawn_at(part2, me, 0, 0, &stage_frames[platform1_set + 2 + (2 - (me->steps % 6 >> 1))]);
        part2->flags.drawn = 1;
        me->steps++;
        if (me->steps > (short)11)
            me->steps = 0;
        if (camera_y + 0xC8 < me->top) {
            FLAGS(me) = 0;
            me->state.all = 0;
            FLAGS(part1) = 0;
            FLAGS(part2) = 0;
        }
    }
}
