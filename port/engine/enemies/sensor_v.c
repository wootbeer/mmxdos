/* Made by tools/port_enemies.py from match/enemies/sensor_v.c: not to be edited. */
/* Sensor, upright: its beam blinks, then scans; X in it sets the Ray Traps off. */
#include "enemy.h"

extern int game_flags;                  /* G_ in names.h */
extern unsigned short anim_cmd;         /* the command of the script's step anim_run has come to */
extern struct { unsigned short set, band; } type_bands[]; /* per type: its palette set and its band */
extern char sensor_v_script[];
extern int scratch, laser_v_set;
extern void anim_run(struct anim_step *script, struct object *obj);
extern short hitbox_collide(struct object *a, struct object *b);
extern void palette_set_band(int set, int band, int unused);
extern void object_reset(struct object *obj, struct object *spot, int type, struct frame *frame, int hits);
extern short spawn_in_view(struct object *spot);
#include "sensor_v.h"

/* its state */
#define saw_x         s0                /* it set G_SEEN, to be cleared the next frame */

/* G_SEEN is set for one frame at a time */
void enemy_3F_sensor_v(struct object *obj)
{
    struct object *me;

    me = obj;
    if (!me->flags.on_screen) {
        if (spawn_in_view(obj) != 0) {
            scratch = obj->type;
            palette_set_band(type_bands[scratch].set, type_bands[scratch].band, 3);
            object_reset(obj, obj, 63, &stage_frames[laser_v_set], 1);
            FLAGS_LOW(obj) |= F_DRAWN | F_ON_SCREEN;
            obj->weapon = 5;
        }
    } else {
        if (obj->state.b.saw_x) {
            game_flags &= NOT16(G_SEEN);
            obj->state.b.saw_x = 0;
        }
        anim_run(sensor_v_script, obj);
        switch (anim_cmd) {
        case 1:                         /* the beam is on */
            if (hitbox_collide(&player, me) != 0) {
                game_flags |= G_SEEN;
                me->state.b.saw_x = 1;
            }
            break;
        }
    }
}
