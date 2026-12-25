/* Made by tools/port_enemies.py from match/enemies/metal_wing.c: not to be edited. */
/* Metal Wing: a flying machine, several one after the other. It flies to the right, a little up and down;
 * shot, it comes down smoking, and bursts where it meets the map. */
#include "enemy.h"

extern unsigned short anim_cmd;         /* the command of the script's step anim_run has come to */
extern struct { unsigned short set, band; } type_bands[]; /* per type: its palette set and its band */
extern char metal_wing_script[];
extern int wing_set, scratch, camera_x;
extern void anim_run(struct anim_step *script, struct object *obj);
extern void object_spawn_at(struct object *obj, struct object *from, int dx, int dy, struct frame *frame);
extern void anim_call(struct anim_step *script, struct object *obj, unsigned short label);
extern short object_hurt_player(struct object *obj);
extern void palette_set_band(int set, int band, int unused);
extern void object_reset(struct object *obj, struct object *spot, int type, struct frame *frame, int hits);
extern short spawn_in_view(struct object *spot);
extern short object_despawn_off(struct object *obj, struct object *group);
#include "metal_wing.h"

/* its state */
#define jet_on        s0                /* its jet burns */
#define shot_down     s1                /* falls */

/* one of the flock */
void enemy_43_metal_wing(struct object *obj)
{
    struct object *me;
    struct object *jet;

    me = obj;
    jet = &obj[1];
    if (object_despawn_off(obj, obj) != 0)
        me->flags.in_use = 1;
    else if (!me->flags.on_screen) {
        if (spawn_in_view(obj) != 0 && obj->spawn_x > camera_x) {
            scratch = obj->type;
            palette_set_band(type_bands[scratch].set, type_bands[scratch].band, 3);
            object_reset(me, obj, 67, &stage_frames[wing_set], 2);
            object_reset(jet, obj, 67, &stage_frames[wing_set + 1], 0);
            FLAGS_LOW(me) |= F_SHOOTABLE | F_DRAWN | F_ON_SCREEN;
            me->state.all = 0;
            me->weapon = 1;
            me->hits = 2;
            me->damage = 3;
            me->steps = 0;
            me->aim_x = 7;
            me->aim_y = 0;
        }
    } else {
        anim_run(metal_wing_script, obj);
        switch (anim_cmd) {
        case 2:                         /* the jet burns */
            me->state.b.jet_on = 1;
            jet->flags.drawn = 1;
            jet->steps = 0;
            break;
        case 1:                         /* it is off, as the machine rolls or falls */
            me->state.b.jet_on = 0;
            jet->flags.drawn = 0;
            break;
        }
        me->steps++;
        if (me->steps > (short)11) {
            if (!me->state.b.shot_down) {
                me->aim_x = (rand() & 3) + 7;
                me->aim_y = ((long)rand()) % 3 - 1;
            } else {
                me->aim_y++;
            }
            me->steps = 0;
        }
        me->x += me->aim_x;
        if (me->state.b.shot_down || (!(AS_INT(me->steps) & 0x3)))
            me->y += me->aim_y;
        object_set_frame(me, HOST(me->frame));
        if (me->state.b.jet_on) {
            object_spawn_at(jet, me, 0, 0, &stage_frames[wing_set + 1 + (jet->steps >> 1)]);
            jet->steps++;
            if (jet->steps > (short)7)
                jet->steps = 0;
        }
        if (me->hits > (short)0)
            object_hurt_player(me);
        else if (!me->state.b.shot_down) {
            me->state.b.shot_down = 1;
            me->aim_x = 5;
            me->aim_y = 0;
            anim_call(metal_wing_script, obj, 0x8001); /* rolls as it falls */
        }
        if (me->state.b.shot_down) {
            if (!(AS_INT(me->steps) & 0x3)) {
                spawner.x = (rand() & 7) + me->x - 4;
                spawner.y = me->y - (rand() & 7);
                spawner.facing.all = me->facing.all;
                spawner.aim_x = 3;
                spawner.aim_y = (rand() & 3) - 2;
                object_spawn(&spawner, OBJ_SMOKE);
            }
            if (((unsigned short)(map_attr_at(me->x, me->y, 1).all
                    & (A_SLOPE | A_SLOPE_KIND | A_WALL | A_FLOOR))) != 0) {
                object_spawn(me, OBJ_EXPLOSION);
                FLAGS(me) = 0;
                me->state.all = 0;
                FLAGS(jet) = 0;
                me->flags.in_use = 1;
            }
        }
    }
}
