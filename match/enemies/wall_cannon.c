/* Wall cannon: a cannon that slides on a wall.
 * Not here yet, as they don't match: effect_rider_update. */
#include "enemy.h"

extern unsigned short anim_cmd;         /* anim_run's command: 0x8000 more; then part, frame, dx */
extern struct { unsigned short first, count; } type_bands[]; /* per type: palette_set_band's arguments */
extern char wall_cannon_script[];
extern int flash_type, wave_set;
extern void drop_random_item(struct object *obj);
extern void anim_run(struct anim_step *script, struct object *obj);
extern void wall_cannon_down(struct object *obj, long b);
extern void wall_cannon_up(struct object *obj, long b);
extern void anim_goto(struct anim_step *script, struct object *obj, unsigned short label);
extern short object_hurt_player(struct object *obj);
extern void palette_set_band(int band, int count, int set);
extern void object_reset(struct object *obj, struct object *spot, int type, struct frame *frame, int hits);
extern short spawn_in_view(struct object *spot);
extern short object_despawn_off(struct object *obj, struct object *group);

void wall_cannon_down(struct object *obj, long b)
{
    obj->y += b;
    object_set_frame(obj, obj->frame);
    if (obj->bottom > obj->check_bottom)
        obj->y = obj->check_bottom - (obj->bottom - obj->y);
}

void wall_cannon_up(struct object *obj, long b)
{
    obj->y -= b;
    object_set_frame(obj, obj->frame);
    if (obj->top < obj->check_top)
        obj->y = obj->check_top + (obj->y - obj->top);
}

/* a cannon that slides on a wall */
void enemy_3A_wall_cannon(struct object *obj)
{
    long n4;
    long n;
    long n3;
    struct object *me;

    me = obj;
    if (object_despawn_off(me, me) != 0)
        me->flags.in_use = 1;
    else if (!me->flags.on_screen) {
        if (spawn_in_view(me) != 0) {
            flash_type = me->type;
            palette_set_band(type_bands[flash_type].first, type_bands[flash_type].count, 3);
            object_reset(me, me, 58, &stage_frames[wave_set], 3);
            FLAGS_LOW(me) |= 0x8A;
            obj->state.all = 0;
            me->weapon = 3;
            obj->damage = 1;
        }
    } else if (obj->hits > (short)0) {
        anim_run(wall_cannon_script, obj);
        n = player.y - obj->y;
        *((unsigned char *)(&obj->state)) ^= 2;
        if (anim_cmd != (unsigned short)3 && anim_cmd != (unsigned short)4 && obj->state.b.s1) {
            if (n < 0) {
                n3 = -n;
                if (n3 > 1)
                    n3 = 1;
                wall_cannon_up(me, n3);
            } else {
                n3 = n;
                if (n3 > 1)
                    n3 = 1;
                wall_cannon_down(me, n3);
            }
        }
        if (shooting && (!me->state.b.s0)) {
            if (n < 0)
                n4 = -n;
            else
                n4 = n;
            if (n4 <= 30) {
                if (n < 0) {
                    anim_goto(wall_cannon_script, obj, 0x8003);
                    me->y += 3;
                } else {
                    anim_goto(wall_cannon_script, obj, 0x8002);
                    me->y -= 3;
                }
            }
        }
        switch (anim_cmd) {
        case 1:
            if (n < 0)
                n = -n;
            if (n <= 2) {
                anim_goto(wall_cannon_script, obj, 0x8001);
                me->steps = 5;
            }
            break;
        case 2:
            me->state.b.s0 = 1;
            me->steps--;
            if (me->steps <= (short)0) {
                anim_goto(wall_cannon_script, obj, 0x8000);
                me->aim_x = (!me->facing.all) ? (4) : (-4);
                object_spawn(me, 41);
                me->aim_x = 0;
                me->state.b.s0 = 0;
            }
            break;
        case 3:
            wall_cannon_up(me, 3);
            object_set_frame(me, me->frame);
            break;
        case 4:
            wall_cannon_down(me, 3);
            object_set_frame(me, me->frame);
            break;
        }
        object_hurt_player(me);
    } else {
        object_spawn(me, 0);
        drop_random_item(me);
        FLAGS(me) = 64;
    }
}
