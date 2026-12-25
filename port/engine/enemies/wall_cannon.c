/* Made by tools/port_enemies.py from match/enemies/wall_cannon.c: not to be edited. */
/* Wall Cannon: a cannon that slides on a wall: slowly to X's height, where it fires; and quickly out of the
 * way when he shoots near it. */
#include "enemy.h"

extern unsigned short anim_cmd;         /* the command of the script's step anim_run has come to */
extern struct { unsigned short set, band; } type_bands[]; /* per type: its palette set and its band */
extern char wall_cannon_script[];
extern int scratch, wave_set;
extern void drop_random_item(struct object *obj);
extern void anim_run(struct anim_step *script, struct object *obj);
extern void wall_cannon_down(struct object *obj, long dy);
extern void wall_cannon_up(struct object *obj, long dy);
extern void anim_goto(struct anim_step *script, struct object *obj, unsigned short label);
extern short object_hurt_player(struct object *obj);
extern void palette_set_band(int set, int band, int unused);
extern void object_reset(struct object *obj, struct object *spot, int type, struct frame *frame, int hits);
extern short spawn_in_view(struct object *spot);
extern short object_despawn_off(struct object *obj, struct object *group);
#include "wall_cannon.h"

/* its state */
#define firing         s0               /* it no longer gets out of the way */
#define odd_frame      s1               /* it moves to X's height every other frame */

/* moves it down, to the end of its range */
void wall_cannon_down(struct object *obj, long dy)
{
    obj->y += dy;
    object_set_frame(obj, HOST(obj->frame));
    if (obj->bottom > obj->check_bottom)
        obj->y = obj->check_bottom - (obj->bottom - obj->y);
}

/* and up */
void wall_cannon_up(struct object *obj, long dy)
{
    obj->y -= dy;
    object_set_frame(obj, HOST(obj->frame));
    if (obj->top < obj->check_top)
        obj->y = obj->check_top + (obj->y - obj->top);
}

/* a cannon that slides on a wall */
void enemy_3A_wall_cannon(struct object *obj)
{
    long distance;
    long below;                         /* how far X is below it */
    long step;
    struct object *me;

    me = obj;
    if (object_despawn_off(me, me) != 0)
        me->flags.in_use = 1;
    else if (!me->flags.on_screen) {
        if (spawn_in_view(me) != 0) {
            scratch = me->type;
            palette_set_band(type_bands[scratch].set, type_bands[scratch].band, 3);
            object_reset(me, me, 58, &stage_frames[wave_set], 3);
            FLAGS_LOW(me) |= F_SHOOTABLE | F_DRAWN | F_ON_SCREEN;
            obj->state.all = 0;
            me->weapon = 3;
            obj->damage = 1;
        }
    } else if (obj->hits > (short)0) {
        anim_run(wall_cannon_script, obj);
        below = player.y - obj->y;
        *((unsigned char *)(&obj->state)) ^= BIT(odd_frame);
        if (anim_cmd != (unsigned short)3 && anim_cmd != (unsigned short)4 && obj->state.b.odd_frame) {
            if (below < 0) {
                step = -below;
                if (step > 1)
                    step = 1;
                wall_cannon_up(me, step);
            } else {
                step = below;
                if (step > 1)
                    step = 1;
                wall_cannon_down(me, step);
            }
        }
        if (shooting && (!me->state.b.firing)) {
            if (below < 0)
                distance = -below;
            else
                distance = below;
            if (distance <= 30) {
                if (below < 0) {
                    anim_goto(wall_cannon_script, obj, 0x8003);
                    me->y += 3;
                } else {
                    anim_goto(wall_cannon_script, obj, 0x8002);
                    me->y -= 3;
                }
            }
        }
        switch (anim_cmd) {
        case 1:                         /* level with X: gets ready to fire */
            if (below < 0)
                below = -below;
            if (below <= 2) {
                anim_goto(wall_cannon_script, obj, 0x8001);
                me->steps = 5;
            }
            break;
        case 2:                         /* fires, after five of these */
            me->state.b.firing = 1;
            me->steps--;
            if (me->steps <= (short)0) {
                anim_goto(wall_cannon_script, obj, 0x8000);
                me->aim_x = (!me->facing.all) ? (4) : (-4);
                object_spawn(me, OBJ_WALL_CANNON_WAVE);
                me->aim_x = 0;
                me->state.b.firing = 0;
            }
            break;
        case 3:                         /* up, out of the way */
            wall_cannon_up(me, 3);
            object_set_frame(me, HOST(me->frame));
            break;
        case 4:                         /* or down */
            wall_cannon_down(me, 3);
            object_set_frame(me, HOST(me->frame));
            break;
        }
        object_hurt_player(me);
    } else {
        object_spawn(me, OBJ_EXPLOSION);
        drop_random_item(me);
        FLAGS(me) = F_IN_USE;
    }
}
