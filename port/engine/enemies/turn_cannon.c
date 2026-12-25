/* Made by tools/port_enemies.py from match/enemies/turn_cannon.c: not to be edited. */
/* Turn Cannon: a cannon that turns a step at a time and fires two shots, left and right: level, or at a
 * slant away from what it stands on. 0x1F hangs from above. On a lift (0x2E, 0x54) it turns only as
 * that moves, and the lift stops while it fires. */
#include "enemy.h"

extern unsigned short anim_cmd;         /* the command of the script's step anim_run has come to */
extern short anim_args;                 /* anim_run's command's arguments (words) */
extern int anim_frame;                  /* the step's frame: here -> its set's first */
extern struct { unsigned short set, band; } type_bands[]; /* per type: its palette set and its band */
extern int scratch, star_set;
extern struct anim_step turn_cannon_lift_script[], turn_cannon_hung_script[], turn_cannon_script[];
extern void anim_run(struct anim_step *script, struct object *obj);
extern short object_hurt_player(struct object *obj);
extern void palette_set_band(int set, int band, int unused);
extern void object_reset(struct object *obj, struct object *spot, int type, struct frame *frame, int hits);
extern short spawn_in_view(struct object *spot);
#include "turn_cannon.h"

/* its state */
#define waiting s0                      /* till its lift moves (which clears this) */
#define carried s1                      /* by a lift, which sets this */
#define firing  s2

void enemy_1E_turn_cannon(struct object *obj)
{
    struct object *me;

    me = obj;
    if (!me->flags.on_screen) {
        if (spawn_in_view(obj) != 0 || me->state.b.carried) {
            scratch = obj->type;
            palette_set_band(type_bands[scratch].set, type_bands[scratch].band, 3);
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
        if (me->state.b.carried)
            anim_run(turn_cannon_lift_script, obj);
        else if (obj->type == 30)
            anim_run(turn_cannon_script, obj);
        else if (obj->type == 31)
            anim_run(turn_cannon_hung_script, obj);
        switch (anim_cmd) {
        case 0x7FFF:                /* its next frame */
            object_set_frame(me, &stage_frames[(*((int *)INTO(anim_frame))) + anim_args]);
            break;
        case 1:                     /* the same, turned round */
            me->facing.all ^= 0x80;
            object_set_frame(me, &stage_frames[anim_args + (*((int *)INTO(anim_frame)))]);
            break;
        case 2:                     /* fires up to both sides */
            spawner.x = me->points[4];
            spawner.y = me->points[5];
            spawner.facing.all = 0;
            spawner.aim_x = -4;
            spawner.aim_y = -4;
            object_spawn(&spawner, OBJ_TURN_CANNON_SHOT);
            spawner.x = me->points[6];
            spawner.y = me->points[7];
            spawner.facing.all = 0;
            spawner.aim_x = 4;
            spawner.aim_y = -4;
            object_spawn(&spawner, OBJ_TURN_CANNON_SHOT);
            break;
        case 3:                     /* down to both sides */
            spawner.x = me->points[4];
            spawner.y = me->points[5];
            spawner.facing.all = 0;
            spawner.aim_x = -4;
            spawner.aim_y = 4;
            object_spawn(&spawner, OBJ_TURN_CANNON_SHOT);
            spawner.x = me->points[6];
            spawner.y = me->points[7];
            spawner.facing.all = 0;
            spawner.aim_x = 4;
            spawner.aim_y = 4;
            object_spawn(&spawner, OBJ_TURN_CANNON_SHOT);
            break;
        case 4:                     /* level */
            spawner.x = me->points[4];
            spawner.y = me->points[5];
            spawner.facing.all = 0;
            spawner.aim_x = -4;
            spawner.aim_y = 0;
            object_spawn(&spawner, OBJ_TURN_CANNON_SHOT);
            spawner.x = me->points[6];
            spawner.y = me->points[7];
            spawner.facing.all = 0;
            spawner.aim_x = 4;
            spawner.aim_y = 0;
            object_spawn(&spawner, OBJ_TURN_CANNON_SHOT);
            break;
        case 5:                     /* waits, on a lift, */
            me->state.b.waiting = 1;
            break;
        case 6:                     /* till that has moved */
            if (!me->state.b.waiting)
                obj->anim_step++;
            break;
        case 7:                     /* the lift is to stop */
            me->state.b.firing = 1;
            break;
        case 8:                     /* and go on */
            me->state.b.firing = 0;
            break;
            break;
        }
        object_hurt_player(me);
    } else {
        object_spawn(me, OBJ_EXPLOSION);
        FLAGS_LOW(me) &= ~(F_SHOOTABLE | F_DRAWN | F_ON_SCREEN);
        if (me->state.b.carried)
            me->flags.in_use = 0;
        me->state.all = 0;
    }
}
