/* Made by tools/port_enemies.py from match/enemies/sinking_platform.c: not to be edited. */
/* Sinking platform: a flying platform that falls once X is on it, after 16 frames. */
#include "enemy.h"

extern struct { unsigned short set, band; } type_bands[]; /* per type: its palette set and its band */
extern int platform1_set, scratch;
extern void object_save_box(struct object *obj);
extern void object_spawn_at(struct object *obj, struct object *from, int dx, int dy, struct frame *frame);
extern void palette_set_band(int set, int band, int unused);
extern void object_reset(struct object *obj, struct object *spot, int type, struct frame *frame, int hits);
extern short spawn_in_view(struct object *spot);
extern short object_despawn_off(struct object *obj, struct object *group);
#include "sinking_platform.h"

/* its state */
#define floating       s0               /* X hasn't been on it yet */

/* the platform; its lights run on, the other way as it falls */
void enemy_68_sinking_platform(struct object *obj)
{
    struct object *me;
    struct object *light;               /* at one end, then at the other */
    struct object *middle_light;

    me = obj;
    light = &obj[1];
    middle_light = &obj[2];
    if (object_despawn_off(me, me) != 0)
        me->flags.in_use = 1;
    else if (!me->flags.on_screen) {
        if (spawn_in_view(me) != 0) {
            scratch = me->type;
            palette_set_band(type_bands[scratch].set, type_bands[scratch].band, 3);
            object_reset(me, me, 0x68, &stage_frames[platform1_set], 0);
            FLAGS_LOW(me) |= F_SOLID | F_DRAWN | F_ON_SCREEN;
            me->state.b.floating = 1;
            me->weapon = 5;
            me->speed_y = 0;
            me->steps = 0;
            me->timer = 0;
        }
    } else if (me->state.b.floating) {
        object_save_box(me);
        object_set_frame(me, &stage_frames[platform1_set]);
        if (me->steps < (short)6) {
            light->x = me->points[4];
            light->y = me->points[5];
        } else {
            light->x = me->points[6];
            light->y = me->points[7];
        }
        object_set_frame(light, &stage_frames[platform1_set + 1]);
        light->flags.drawn = 1;
        object_spawn_at(middle_light, me, 0, 0, &stage_frames[platform1_set + 2 + (me->steps % 6 >> 1)]);
        middle_light->flags.drawn = 1;
        me->steps++;
        if (me->steps > (short)11)
            me->steps = 0;
        if (me->flags.ridden)
            me->state.b.floating = 0;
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
            light->x = me->points[4];
            light->y = me->points[5];
        } else {
            light->x = me->points[6];
            light->y = me->points[7];
        }
        object_set_frame(light, &stage_frames[platform1_set + 1]);
        light->flags.drawn = 1;
        object_spawn_at(middle_light, me, 0, 0,
                &stage_frames[platform1_set + 2 + (2 - (me->steps % 6 >> 1))]);
        middle_light->flags.drawn = 1;
        me->steps++;
        if (me->steps > (short)11)
            me->steps = 0;
        if (camera_y + 0xC8 < me->top) {
            FLAGS(me) = 0;
            me->state.all = 0;
            FLAGS(light) = 0;
            FLAGS(middle_light) = 0;
        }
    }
}
