/* Made by tools/port_enemies.py from match/enemies/moving_platform.c: not to be edited. */
/* Moving platform: its script has the routes, and picks one by where the platform was placed. */
#include "enemy.h"

extern struct { unsigned short set, band; } type_bands[]; /* per type: its palette set and its band */
extern unsigned short anim_cmd;         /* the command of the script's step anim_run has come to */
extern short anim_args;                 /* anim_run's command's arguments (words) */
extern int scratch, platform2_set;
extern char moving_platform_script[];
extern short anim_arg_2, anim_arg_4, anim_arg_3, anim_arg_5;
extern void palette_set_band(int set, int band, int unused);
extern short spawn_in_view_x(struct object *spot, short again);
extern short object_despawn_off_x(struct object *obj, struct object *group);
extern void object_save_box(struct object *obj);
extern void anim_run(struct anim_step *script, struct object *obj);
extern void anim_goto(struct anim_step *script, struct object *obj, unsigned short label);
extern void object_spawn_at(struct object *obj, struct object *from, int dx, int dy, struct frame *frame);
extern void object_reset(struct object *obj, struct object *spot, int type, struct frame *frame, int hits);
#include "moving_platform.h"

/* its state */
#define away         s15                /* off the screen: it moves on, but its colours must be set again */

void enemy_23_moving_platform(struct object *obj)
{
    struct object *me;
    long step;
    struct object *light;

    me = obj;
    light = &obj[1];
    if (!me->flags.on_screen) {
        object_reset(me, obj, 35, &stage_frames[platform2_set], 0);
        object_reset(light, obj, 35, &stage_frames[platform2_set + 3], 0);
        FLAGS_LOW(me) |= F_SOLID | F_DRAWN | F_ON_SCREEN;
        me->weapon = 5;
        me->state.b.away = 1;
    } else {
        if (me->state.b.away && spawn_in_view_x(obj, 0) != 0) {
            scratch = obj->type;
            palette_set_band(type_bands[obj->type].set, type_bands[obj->type].band, 3);
            me->state.b.away = 0;
        }
        if (object_despawn_off_x(obj, NOTHING) != 0)
            obj->state.b.away = 1;
        object_save_box(me);
        anim_run(moving_platform_script, obj);
        switch (anim_cmd) {
        case 6:                         /* takes this route, if it was placed in this box */
            if (anim_arg_2 <= obj->spawn_x && anim_arg_4 >= obj->spawn_x && anim_arg_3 <= obj->spawn_y
                    && anim_arg_5 >= obj->spawn_y && (stage < STAGE_SIGMA_1 || anim_args > (short)0x8008))
                anim_goto(moving_platform_script, obj, (unsigned short)anim_args);
            break;
        case 1:                         /* to the left, till x */
            me->x -= 2;
            me->last_speed_x = -2;
            if (anim_args >= me->x) {
                me->x = anim_args;
                obj->anim_step++;
            }
            break;
        case 2:                         /* up, till y */
            me->y -= 2;
            me->last_speed_x = 0;
            if (anim_args >= me->y) {
                me->y = anim_args;
                obj->anim_step++;
            }
            break;
        case 3:                         /* up and to the right, till y */
            me->y -= 2;
            me->x += 2;
            me->last_speed_x = 2;
            if (anim_args >= me->y) {
                me->y = anim_args;
                obj->anim_step++;
            }
            break;
        case 4:                         /* to the right, till x */
            me->x += 2;
            me->last_speed_x = 2;
            if (anim_args <= me->x) {
                me->x = anim_args;
                obj->anim_step++;
            }
            break;
        case 5:                         /* down, till y */
            me->y += 2;
            me->last_speed_x = 0;
            if (anim_args <= me->y) {
                me->y = anim_args;
                obj->anim_step++;
            }
            break;
        }
        object_set_frame(me, &stage_frames[((me->steps++) >> 2) + platform2_set]);
        if (me->steps > (short)11)
            me->steps = 0;
        step = (light->steps++) >> 2;
        switch (step) {
        case 1:
            light->flags.drawn = 1;
            object_spawn_at(light, me, 0, 0, &stage_frames[platform2_set + 3]);
            break;
        case 2:
            object_spawn_at(light, me, 0, 0, &stage_frames[platform2_set + 4]);
            break;
        case 3:
            object_spawn_at(light, me, 0, 0, &stage_frames[platform2_set + 5]);
            break;
        case 4:
            object_spawn_at(light, me, 0, 0, &stage_frames[platform2_set + 4]);
            break;
        case 5:
            object_spawn_at(light, me, 0, 0, &stage_frames[platform2_set + 3]);
            break;
        case 6:
            light->flags.drawn = 0;
            break;
        case 0:
            break;
        default:
            light->steps = 0;
            break;
        }
    }
}
