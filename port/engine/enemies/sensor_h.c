/* Made by tools/port_enemies.py from match/enemies/sensor_h.c: not to be edited. */
/* Sensor h: a sensor's level beam, blinking. When X is in it the Ray Traps go off. */
#include "enemy.h"

extern int game_flags;                  /* G_ in names.h */
extern unsigned short anim_cmd;         /* the command of the script's step anim_run has come to */
extern struct { unsigned short set, band; } type_bands[]; /* per type: its palette set and its band */
extern char sensor_h_script[];
extern int scratch, laser_h_set;
extern void anim_run(struct anim_step *script, struct object *obj);
extern short hitbox_collide(struct object *a, struct object *b);
extern void palette_set_band(int set, int band, int unused);
extern void object_reset(struct object *obj, struct object *spot, int type, struct frame *frame, int hits);
extern short spawn_in_view(struct object *spot);
#include "sensor_h.h"

/* its state */
#define saw          s0                 /* X, last frame: G_SEEN lasts for one */

void enemy_3E_sensor_h(struct object *obj)
{
    struct object *me;

    me = obj;
    if (!me->flags.on_screen) {
        if (spawn_in_view(me) != 0) {
            scratch = me->type;
            palette_set_band(type_bands[scratch].set, type_bands[scratch].band, 3);
            object_reset(me, me, 62, &stage_frames[laser_h_set], 1);
            FLAGS_LOW(obj) |= F_DRAWN | F_ON_SCREEN;
            obj->weapon = 5;
            obj->x -= 8;
            obj->y -= 8;
            object_set_frame(obj, HOST(obj->frame));
        }
    } else {
        if (obj->state.b.saw) {
            game_flags &= NOT16(G_SEEN);
            obj->state.b.saw = 0;
        }
        anim_run(sensor_h_script, obj);
        switch (anim_cmd) {
        case 1:                         /* the beam is on: is X in it? */
            if (hitbox_collide(&player, me) != 0) {
                game_flags |= G_SEEN;
                me->state.b.saw = 1;
            }
            break;
        }
    }
}
