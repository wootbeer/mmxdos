/* Sensor h: a sensor's level beam. */
#include "enemy.h"

extern int game_flags;                  /* G_ in names.h */
extern unsigned short anim_cmd;         /* anim_run's command: 0x8000 more; then part, frame, dx */
extern struct { unsigned short first, count; } type_bands[]; /* per type: palette_set_band's arguments */
extern char sensor_h_script[];
extern int scratch, laser_h_set;
extern void anim_run(struct anim_step *script, struct object *obj);
extern short hitbox_collide(struct object *a, struct object *b);
extern void palette_set_band(int band, int count, int set);
extern void object_reset(struct object *obj, struct object *spot, int type, struct frame *frame, int hits);
extern short spawn_in_view(struct object *spot);

/* a sensor's level beam */
void enemy_3E_sensor_h(struct object *obj)
{
    struct object *me;

    me = obj;
    if (!me->flags.on_screen) {
        if (spawn_in_view(me) != 0) {
            scratch = me->type;
            palette_set_band(type_bands[scratch].first, type_bands[scratch].count, 3);
            object_reset(me, me, 62, &stage_frames[laser_h_set], 1);
            FLAGS_LOW(obj) |= F_DRAWN | F_ON_SCREEN;
            obj->weapon = 5;
            obj->x -= 8;
            obj->y -= 8;
            object_set_frame(obj, obj->frame);
        }
    } else {
        if (obj->state.b.s0) {
            game_flags &= NOT16(G_SEEN);
            obj->state.b.s0 = 0;
        }
        anim_run(sensor_h_script, obj);
        switch (anim_cmd) {
        case 1:
            if (hitbox_collide(&player, me) != 0) {
                game_flags |= G_SEEN;
                me->state.b.s0 = 1;
            }
            break;
        }
    }
}
