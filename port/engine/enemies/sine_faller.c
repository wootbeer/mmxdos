/* Made by tools/port_enemies.py from match/enemies/sine_faller.c: not to be edited. */
/* Sine Faller: waits, unseen, then comes in at the top of the screen and falls, swinging from side
 * to side across X, wider the further it has come. Once it has touched him it flies off, up. */
#include "enemy.h"

extern unsigned short anim_cmd;         /* the command of the script's step anim_run has come to */
extern struct { unsigned short set, band; } type_bands[]; /* per type: its palette set and its band */
extern char sine_faller_script[];
extern int faller_set, scratch;
extern short object_despawn_off(struct object *obj, struct object *group);
extern void drop_random_item(struct object *obj);
extern void anim_run(struct anim_step *script, struct object *obj);
extern void anim_goto(struct anim_step *script, struct object *obj, unsigned short label);
extern short object_hurt_player(struct object *obj);
extern void palette_set_band(int set, int band, int unused);
extern void object_reset(struct object *obj, struct object *spot, int type, struct frame *frame, int hits);
#include "sine_faller.h"

/* its state */
#define rightward    s0                 /* swinging to the right, not the left */

/* -1 or 1 (never called) */
long sign_unused(long value)
{
    return (value < 0) ? (-1) : (1);
}

void enemy_39_sine_faller(struct object *obj)
{
    long most;                          /* its greatest speed sideways */
    long past;                          /* how far it is to the right of X */
    struct object *me;

    me = obj;
    if (object_despawn_off(me, me) != 0)
        me->flags.in_use = 1;
    else if (!me->flags.on_screen) {
        if (player.x >= me->range_left && player.x <= me->range_right) {
            if (player.y >= me->check_top && player.y <= me->check_bottom) {
                scratch = me->type;
                palette_set_band(type_bands[scratch].set, type_bands[scratch].band, 3);
                object_reset(me, me, 57, &stage_frames[faller_set], 1);
                me->flags.on_screen = 1;
                me->state.b.rightward = 1;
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
        case 3:                         /* waits for 128 frames, then comes in at the top */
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
        case 1:                         /* falls, swinging */
            most = me->y - me->spawn_y >> 3;
            if (most + 4 <= 12)
                most += 4;
            else
                most = 12;
            if ((unsigned short)(((unsigned short)me->steps) & 0x1))
                me->y++;
            past = me->x - player.x;
            if (me->state.b.rightward) {
                me->speed_x++;
                if (most < me->speed_x)
                    me->speed_x = most;
            } else {
                most = -most;
                me->speed_x--;
                if (most > me->speed_x)
                    me->speed_x = most;
            }
            me->x += me->speed_x;
            if (me->state.b.rightward) {
                if (past >= 12)
                    me->state.b.rightward = 0;
            } else if (past <= (-12))
                me->state.b.rightward = 1;
            break;
        case 2:                         /* flies off, up */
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
