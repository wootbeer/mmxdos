/* Turn cannon: a cannon that turns at X (0x1F: its other base). */
#include "enemy.h"

extern unsigned short anim_cmd;         /* anim_run's command: 0x8000 more; then part, frame, dx */
extern short anim_args;                 /* anim_run's command's arguments (words) */
extern int anim_frame;                  /* the frame anim_run chose */
extern struct { unsigned short first, count; } type_bands[]; /* per type: palette_set_band's arguments */
extern int scratch, star_set;
extern struct anim_step turn_cannon_lift_script[], turn_cannon_hung_script[], turn_cannon_script[];
extern void anim_run(struct anim_step *script, struct object *obj);
extern short object_hurt_player(struct object *obj);
extern void palette_set_band(int band, int count, int set);
extern void object_reset(struct object *obj, struct object *spot, int type, struct frame *frame, int hits);
extern short spawn_in_view(struct object *spot);

/* a cannon that turns at X (0x1F: its other base) */
void enemy_1E_turn_cannon(struct object *obj)
{
    struct object *me;

    me = obj;
    if (!me->flags.on_screen) {
        if (spawn_in_view(obj) != 0 || me->state.b.s1) {
            scratch = obj->type;
            palette_set_band(type_bands[scratch].first, type_bands[scratch].count, 3);
            if (obj->type == 30)
                object_reset(me, obj, obj->type, &stage_frames[star_set], 5);
            else if (obj->type == 31) {
                object_reset(me, obj, obj->type, &stage_frames[star_set + 4], 5);
                me->y = obj->spawn_y - stage_frames[star_set + 4].top - 16;
                object_set_frame(me, &stage_frames[star_set + 4]);
            }
            FLAGS_LOW(me) |= F_SHOOTABLE | F_DRAWN | F_ON_SCREEN;
            me->weapon = 3;
            me->damage = 3;
        }
    } else if (me->hits > (short)0) {
        if (me->state.b.s1)
            anim_run(turn_cannon_lift_script, obj);
        else if (obj->type == 30)
            anim_run(turn_cannon_script, obj);
        else if (obj->type == 31)
            anim_run(turn_cannon_hung_script, obj);
        switch (anim_cmd) {
        case 0x7FFF:
            object_set_frame(me, &stage_frames[(*((int *)anim_frame)) + anim_args]);
            break;
        case 1:
            me->facing.all ^= 0x80;
            object_set_frame(me, &stage_frames[anim_args + (*((int *)anim_frame))]);
            break;
        case 2:
            spawner.x = me->boxes[4];
            spawner.y = me->boxes[5];
            spawner.facing.all = 0;
            spawner.aim_x = -4;
            spawner.aim_y = -4;
            object_spawn(&spawner, OBJ_TURN_CANNON_SHOT);
            spawner.x = me->boxes[6];
            spawner.y = me->boxes[7];
            spawner.facing.all = 0;
            spawner.aim_x = 4;
            spawner.aim_y = -4;
            object_spawn(&spawner, OBJ_TURN_CANNON_SHOT);
            break;
        case 3:
            spawner.x = me->boxes[4];
            spawner.y = me->boxes[5];
            spawner.facing.all = 0;
            spawner.aim_x = -4;
            spawner.aim_y = 4;
            object_spawn(&spawner, OBJ_TURN_CANNON_SHOT);
            spawner.x = me->boxes[6];
            spawner.y = me->boxes[7];
            spawner.facing.all = 0;
            spawner.aim_x = 4;
            spawner.aim_y = 4;
            object_spawn(&spawner, OBJ_TURN_CANNON_SHOT);
            break;
        case 4:
            spawner.x = me->boxes[4];
            spawner.y = me->boxes[5];
            spawner.facing.all = 0;
            spawner.aim_x = -4;
            spawner.aim_y = 0;
            object_spawn(&spawner, OBJ_TURN_CANNON_SHOT);
            spawner.x = me->boxes[6];
            spawner.y = me->boxes[7];
            spawner.facing.all = 0;
            spawner.aim_x = 4;
            spawner.aim_y = 0;
            object_spawn(&spawner, OBJ_TURN_CANNON_SHOT);
            break;
        case 5:
            me->state.b.s0 = 1;
            break;
        case 6:
            if (!me->state.b.s0)
                obj->anim_step++;
            break;
        case 7:
            me->state.b.s2 = 1;
            break;
        case 8:
            me->state.b.s2 = 0;
            break;
            break;
        }
        object_hurt_player(me);
    } else {
        object_spawn(me, OBJ_EXPLOSION);
        FLAGS_LOW(me) &= ~(F_SHOOTABLE | F_DRAWN | F_ON_SCREEN);
        if (me->state.b.s1)
            me->flags.in_use = 0;
        me->state.all = 0;
    }
}
