/* Metal wing: a flock of flying machines. */
#include "enemy.h"

extern unsigned short anim_cmd;         /* anim_run's command: 0x8000 more; then part, frame, dx */
extern struct { unsigned short first, count; } type_bands[]; /* per type: palette_set_band's arguments */
extern char metal_wing_script[];
extern int wing_set, scratch, camera_x;
extern void anim_run(struct anim_step *script, struct object *obj);
extern void object_spawn_at(struct object *obj, struct object *from, int dx, int dy, struct frame *frame);
extern void anim_call(struct anim_step *script, struct object *obj, unsigned short label);
extern short object_hurt_player(struct object *obj);
extern void palette_set_band(int band, int count, int set);
extern void object_reset(struct object *obj, struct object *spot, int type, struct frame *frame, int hits);
extern short spawn_in_view(struct object *spot);
extern short object_despawn_off(struct object *obj, struct object *group);

/* a flock of flying machines */
void enemy_43_metal_wing(struct object *obj)
{
    struct object *me;
    struct object *part1;

    me = obj;
    part1 = &obj[1];
    if (object_despawn_off(obj, obj) != 0)
        me->flags.in_use = 1;
    else if (!me->flags.on_screen) {
        if (spawn_in_view(obj) != 0 && obj->spawn_x > camera_x) {
            scratch = obj->type;
            palette_set_band(type_bands[scratch].first, type_bands[scratch].count, 3);
            object_reset(me, obj, 67, &stage_frames[wing_set], 2);
            object_reset(part1, obj, 67, &stage_frames[wing_set + 1], 0);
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
        case 2:
            me->state.b.s0 = 1;
            part1->flags.drawn = 1;
            part1->steps = 0;
            break;
        case 1:
            me->state.b.s0 = 0;
            part1->flags.drawn = 0;
            break;
        }
        me->steps++;
        if (me->steps > (short)11) {
            if (!me->state.b.s1) {
                me->aim_x = (rand() & 3) + 7;
                me->aim_y = ((long)rand()) % 3 - 1;
            } else {
                me->aim_y++;
            }
            me->steps = 0;
        }
        me->x += me->aim_x;
        if (me->state.b.s1 || (!(AS_INT(me->steps) & 0x3)))
            me->y += me->aim_y;
        object_set_frame(me, me->frame);
        if (me->state.b.s0) {
            object_spawn_at(part1, me, 0, 0, &stage_frames[wing_set + 1 + (part1->steps >> 1)]);
            part1->steps++;
            if (part1->steps > (short)7)
                part1->steps = 0;
        }
        if (me->hits > (short)0)
            object_hurt_player(me);
        else if (!me->state.b.s1) {
            me->state.b.s1 = 1;
            me->aim_x = 5;
            me->aim_y = 0;
            anim_call(metal_wing_script, obj, 0x8001);
        }
        if (me->state.b.s1) {
            if (!(AS_INT(me->steps) & 0x3)) {
                spawner.x = (rand() & 7) + me->x - 4;
                spawner.y = me->y - (rand() & 7);
                spawner.facing.all = me->facing.all;
                spawner.aim_x = 3;
                spawner.aim_y = (rand() & 3) - 2;
                object_spawn(&spawner, OBJ_SMOKE);
            }
            if (((unsigned short)(map_attr_at(me->x, me->y, 1).all & 0x20F1)) != 0) {
                object_spawn(me, OBJ_EXPLOSION);
                FLAGS(me) = 0;
                me->state.all = 0;
                FLAGS(part1) = 0;
                me->flags.in_use = 1;
            }
        }
    }
}
