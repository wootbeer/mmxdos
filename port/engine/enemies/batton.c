/* Made by tools/port_enemies.py from match/enemies/batton.c: not to be edited. */
/* Batton M-501: a bat that hangs, flies at X, and once it has touched him goes back to the ceiling. */
#include "enemy.h"

extern int probe_w;                     /* layer_render's probe: w, then dx at 29F230, h 29F25C, dy 29F234 */
extern unsigned short anim_cmd;         /* the command of the script's step anim_run has come to */
extern struct { unsigned short set, band; } type_bands[]; /* per type: its palette set and its band */
extern int probe_dx, ring_set, batton_wings[], scratch;
extern char batton_script[];
extern void drop_random_item(struct object *obj);
extern void object_step(struct object *obj);
extern void object_aim_at(struct object *obj, int x, int y, int speed);
extern unsigned short layer_render(struct object *obj, int layer, int flags);
extern void anim_run(struct anim_step *script, struct object *obj);
extern short object_hurt_player(struct object *obj);
extern void anim_goto(struct anim_step *script, struct object *obj, unsigned short label);
extern void palette_set_band(int set, int band, int unused);
extern void object_reset(struct object *obj, struct object *spot, int type, struct frame *frame, int hits);
extern short spawn_in_view(struct object *spot);
extern short object_despawn_off(struct object *obj, struct object *group);
#include "batton.h"

/* its state */
#define chasing         s0              /* flies at X, aiming again every 12 frames */
#define rising          s1              /* back up, till it meets the ceiling */

/* a bat that hangs until X is near */
void enemy_29_batton(struct object *obj)
{
    struct object *me;

    me = obj;
    if (object_despawn_off(obj, obj) != 0)
        me->flags.in_use = 1;
    else if (!me->flags.on_screen) {
        if (spawn_in_view(obj) != 0) {
            scratch = obj->type;
            palette_set_band(type_bands[scratch].set, type_bands[scratch].band, 3);
            object_reset(me, obj, 41, &stage_frames[ring_set], 2);
            me->state.all = 0;
            *((unsigned char *)(((char *)(&me->flags)) + 1)) = 0;
            FLAGS_LOW(me) &= F_IN_USE;
            FLAGS_LOW(me) |= F_SHOOTABLE | F_DRAWN | F_ON_SCREEN;
            me->weapon = 1;
            me->damage = 1;
            obj->anim_step = 0;
        }
    } else if (me->hits > (short)0) {
        if (me->state.b.chasing) {
            me->x += me->aim_x;
            me->y += me->aim_y;
            object_step(me);
            if (!me->timer)
                object_aim_at(me, player.x, player.y - 12, 1);
        } else if (me->state.b.rising) {
            push_x = 0;
            push_y = -4;
            probe_dx = -16;
            probe_w = 6;
            if ((unsigned char)(layer_render(me, 1, 0) & MET_CEILING)) {     /* the ceiling */
                me->state.b.rising = 0;
                obj->anim_step++;
            }
            me->x += push_x;
            me->y += push_y;
            if (!me->flags.drawn)
                FLAGS_LOW(me) &= ~(F_SHOOTABLE | F_DRAWN | F_ON_SCREEN);
        } else {
            anim_run(batton_script, obj);
            switch (anim_cmd) {
            case 1:                     /* flies at X */
                me->state.b.chasing = 1;
                object_aim_at(me, player.x, player.y - 12, 1);
                me->timer = 0;
                break;
            case 2:                     /* goes back up */
                me->state.b.rising = 1;
                break;
            case 3:                     /* goes up and away: it left its range */
                me->y -= 4;
                break;
            }
        }
        if (AS_INT(me->state) & (BIT(chasing) | BIT(rising) | BIT(s2))) {
            object_set_frame(me, &stage_frames[ring_set + 5 + batton_wings[me->timer >> 1]]);
            if (!me->timer)
                object_spawn(me, OBJ_BATTON_RING);
            me->timer++;
            if (me->timer >= (short)12)
                me->timer = 0;
        }
        if (me->x < obj->range_left || me->x > obj->range_right || me->y < obj->check_top
                || me->y > obj->check_bottom) {
            *((unsigned char *)(&me->state)) &= ~(BIT(chasing) | BIT(rising));
            anim_goto(batton_script, obj, 0x8001);
        } else if (object_hurt_player(me) != 0 && me->state.b.chasing) {
            me->state.b.chasing = 0;
            obj->anim_step++;
        }
    } else {
        object_spawn(me, OBJ_EXPLOSION);
        drop_random_item(obj);
        FLAGS_LOW(me) &= ~(F_SHOOTABLE | F_DRAWN | F_ON_SCREEN);
        me->state.all = 0;
    }
}
