/* Made by tools/port_enemies.py from match/enemies/ray_bit.c: not to be edited. */
/* Ray Bit: a rabbit that fires a bolt or hops towards X, as chance has it, within its range. */
#include "enemy.h"

extern unsigned short anim_cmd;         /* the command of the script's step anim_run has come to */
extern struct { unsigned short set, band; } type_bands[]; /* per type: its palette set and its band */
extern int bolt_set, scratch;
extern char ray_bit_script[];
extern void palette_set_band(int set, int band, short unused);
extern void object_reset(struct object *obj, struct object *spot, int type, struct frame *frame, short hits);
extern void drop_random_item(struct object *obj);
extern void anim_goto(struct anim_step *script, struct object *obj, unsigned short label);
extern void anim_run(struct anim_step *script, struct object *obj);
extern unsigned short layer_render(struct object *obj, int layer, int flags);
extern short object_hurt_player(struct object *obj);
extern short spawn_in_view(struct object *spot);
extern short object_despawn_off(struct object *obj, struct object *group);
#include "ray_bit.h"

/* its state */
#define choosing s0                     /* turns to X, or back into its range, and may skip the bolt */
#define firing   s1                     /* a bolt the way it faces */
#define hopping  s2                     /* crouches, then a hop till it lands */

/* it waits, chooses, then fires or hops (its script: ray_bit_script) */
void enemy_27_ray_bit(struct object *obj)
{
    struct object *me;
    unsigned short hit;

    me = obj;
    if (object_despawn_off(obj, obj) != 0)
        me->flags.in_use = 1;
    else if (!me->flags.on_screen) {
        if (spawn_in_view(obj) != 0) {
            scratch = obj->type;
            palette_set_band(type_bands[scratch].set, type_bands[scratch].band, 3);
            object_reset(me, obj, 39, &stage_frames[bolt_set], 4);
            me->state.all = 0;
            FLAGS_LOW(me) |= F_SHOOTABLE | F_DRAWN | F_ON_SCREEN;
            me->weapon = 1;
            me->damage = 4;
            obj->anim_step = 0;
        }
    } else if (me->hits > (short)0) {
        if (me->state.b.choosing) {
            object_set_frame(me, &stage_frames[bolt_set]);
            if (me->x < obj->range_left)
                me->facing.all = 0;
            else if (me->x > obj->range_right)
                me->facing.all = 0x80;
            else if (me->x < player.x)
                me->facing.all = 0;
            else
                me->facing.all = 0x80;
            me->state.b.choosing = 0;
            if (((long)(rand() & 0xFF)) >= 96)
                anim_goto(ray_bit_script, obj, 0x8001); /* hop */
        } else if (me->state.b.firing) {
            object_set_frame(me, &stage_frames[bolt_set + 4]);
            me->steps++;
            if (me->steps == (short)2)
                object_spawn(me, OBJ_RAY_BIT_BOLT);
            if (me->steps > (short)8) {
                me->state.b.firing = 0;
                obj->anim_step++;
            }
        } else if (me->state.b.hopping) {
            if (me->steps <= (short)4) {
                object_set_frame(me, &stage_frames[bolt_set + 1 + (me->steps >> 1)]);
                me->steps++;
                if (me->steps > (short)4) {
                    if (me->facing.b.left)
                        push_x = -4;
                    else
                        push_x = 4;
                    push_y = -8;
                    layer_render(me, 1, 1);
                    me->x += push_x;
                    me->y += push_y;
                    object_set_frame(me, HOST(me->frame));
                }
            } else {
                if (me->facing.b.left)
                    push_x = -4;
                else
                    push_x = 4;
                push_y = 0;
                hit = layer_render(me, 1, 1);
                me->x += push_x;
                me->y += push_y;
                if ((unsigned short)(hit & MET_FLOOR)) {
                    me->state.b.hopping = 0;
                    object_set_frame(me, &stage_frames[bolt_set]);
                    obj->anim_step++;
                } else if (me->speed_y < 0)
                    object_set_frame(me, &stage_frames[bolt_set + 3]);
                else
                    object_set_frame(me, &stage_frames[bolt_set + 2]);
            }
        } else {
            anim_run(ray_bit_script, obj);
            switch (anim_cmd) {
            case 1:                     /* chooses */
                me->state.b.choosing = 1;
                me->steps = 0;
                break;
            case 2:                     /* fires */
                me->state.b.firing = 1;
                me->steps = 0;
                break;
            case 3:                     /* hops */
                me->state.b.hopping = 1;
                me->steps = 0;
                me->speed_x = 0;
                me->speed_y = 0;
                break;
            }
        }
        object_hurt_player(me);
    } else {
        object_spawn(me, OBJ_EXPLOSION);
        drop_random_item(obj);
        FLAGS_LOW(me) &= ~(F_SHOOTABLE | F_DRAWN | F_ON_SCREEN);
    }
}
