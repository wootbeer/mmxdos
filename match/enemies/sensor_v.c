/* Sensor v: a sensor's upright beam. */
#include "enemy.h"

extern int game_flags;                  /* 8: the camera is held (objects aren't spawned or removed) */
extern unsigned short anim_cmd;         /* anim_run's command: 0x8000 more; then part, frame, dx */
extern struct { unsigned short first, count; } type_bands[]; /* per type: palette_set_band's arguments */
extern char sensor_v_script[];
extern int flash_type, laser_v_set;
extern void anim_run(struct anim_step *script, struct object *obj);
extern short hitbox_collide(struct object *a, struct object *b);
extern void palette_set_band(int band, int count, int set);
extern void object_reset(struct object *obj, struct object *spot, int type, struct frame *frame, int hits);
extern short spawn_in_view(struct object *spot);

/* a sensor's upright beam */
void enemy_3F_sensor_v(struct object *obj)
{
    struct object *me;

    me = obj;
    if (!me->flags.on_screen) {
        if (spawn_in_view(obj) != 0) {
            flash_type = obj->type;
            palette_set_band(type_bands[flash_type].first, type_bands[flash_type].count, 3);
            object_reset(obj, obj, 63, &stage_frames[laser_v_set], 1);
            FLAGS_LOW(obj) |= 0x88;
            obj->weapon = 5;
        }
    } else {
        if (obj->state.b.s0) {
            game_flags &= 0xFFEF;
            obj->state.b.s0 = 0;
        }
        anim_run(sensor_v_script, obj);
        switch (anim_cmd) {
        case 1:
            if (hitbox_collide(&player, me) != 0) {
                game_flags |= 0x10;
                me->state.b.s0 = 1;
            }
            break;
        }
    }
}
