/* Sine faller: falls in waves. */
#include "enemy.h"

extern unsigned short anim_cmd;         /* anim_run's command: 0x8000 more; then part, frame, dx */
extern struct { unsigned short first, count; } type_bands[]; /* per type: palette_set_band's arguments */
extern char sine_faller_script[];
extern int faller_set, scratch;
extern short object_despawn_off(struct object *obj, struct object *group);
extern void drop_random_item(struct object *obj);
extern void anim_run(struct anim_step *script, struct object *obj);
extern void anim_goto(struct anim_step *script, struct object *obj, unsigned short label);
extern short object_hurt_player(struct object *obj);
extern void palette_set_band(int band, int count, int set);
extern void object_reset(struct object *obj, struct object *spot, int type, struct frame *frame, int hits);

/* -1, 0 or 1 (never called) */
long sign_unused(long a)
{
    return (a < 0) ? (-1) : (1);
}

/* falls in waves */
void enemy_39_sine_faller(struct object *obj)
{
    long n;
    long n2;
    struct object *me;

    me = obj;
    if (object_despawn_off(me, me) != 0)
        me->flags.in_use = 1;
    else if (!me->flags.on_screen) {
        if (player.x >= me->range_left && player.x <= me->range_right) {
            if (player.y >= me->check_top && player.y <= me->check_bottom) {
                scratch = me->type;
                palette_set_band(type_bands[scratch].first, type_bands[scratch].count, 3);
                object_reset(me, me, 57, &stage_frames[faller_set], 1);
                me->flags.on_screen = 1;
                me->state.b.s0 = 1;
                me->weapon = 1;
                me->damage = 2;
                me->speed_x = 0;
                me->steps = 0;
                me->timer = 0;
            }
        }
    } else if (me->hits > (short)0) {
        me->steps++;
        if (me->steps > (short)9)
            me->steps = 0;
        anim_run(sine_faller_script, obj);
        switch (anim_cmd) {
        case 3:
            me->timer++;
            if (me->timer > (short)0x7F) {
                FLAGS_LOW(me) |= F_SHOOTABLE | F_DRAWN;
                me->y++;
                if (me->timer == (short)0x80)
                    me->y = camera_y;
                else if (me->timer > (short)0x93) {
                    me->timer = 0;
                    obj->anim_step++;
                }
            }
            break;
        case 1:
            n = me->y - me->spawn_y >> 3;
            if (n + 4 <= 12)
                n += 4;
            else
                n = 12;
            if ((unsigned short)(((unsigned short)me->steps) & 0x1))
                me->y++;
            n2 = me->x - player.x;
            if (me->state.b.s0) {
                me->speed_x++;
                if (n < me->speed_x)
                    me->speed_x = n;
            } else {
                n = -n;
                me->speed_x--;
                if (n > me->speed_x)
                    me->speed_x = n;
            }
            me->x += me->speed_x;
            if (me->state.b.s0) {
                if (n2 >= 12)
                    me->state.b.s0 = 0;
            } else if (n2 <= (-12))
                me->state.b.s0 = 1;
            break;
        case 2:
            me->y -= 8;
            break;
        }
        object_set_frame(me, &stage_frames[(me->steps >> 1) + faller_set]);
        if (me->flags.drawn && object_hurt_player(me) != 0)
            anim_goto(sine_faller_script, me, 0x8002);
    } else {
        object_spawn(me, OBJ_EXPLOSION);
        drop_random_item(me);
        FLAGS_LOW(me) &= ~(F_SHOOTABLE | F_DRAWN | F_ON_SCREEN);
    }
}
