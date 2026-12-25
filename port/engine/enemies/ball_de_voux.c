/* Made by tools/port_enemies.py from match/enemies/ball_de_voux.c: not to be edited. */
/* Ball De Voux: a ball on long legs. The legs are the first object, the ball the second; alone, the ball is
 * type 0x11 (ball_alone.c), which grows legs and becomes this. */
#include "enemy.h"

union hit {                             /* layer_render's bits, one by one */
    unsigned short all;
    struct { unsigned short head:1, spikes:1, floor:1, left:1, right:1, h5:1, h6:1, h7:1, h8:1, h9:1,
            pit:1, h11:1, h12:1, h13:1, h14:1, h15:1; } b;
};
extern unsigned short anim_cmd;         /* the command of the script's step anim_run has come to */
extern struct { unsigned short set, band; } type_bands[]; /* per type: its palette set and its band */
extern int scratch, probe_w, probe_dx, probe_h, probe_dy;
extern int balld_set;
extern struct anim_step ball_de_voux_script[];
extern void drop_random_item(struct object *obj);
extern unsigned short layer_render(struct object *obj, int layer, int flags);
extern void anim_run(struct anim_step *script, struct object *obj);
extern short object_hurt_player(struct object *obj);
extern void palette_set_band(int set, int band, int unused);
extern void object_reset(struct object *obj, struct object *spot, int type, struct frame *frame, int hits);
extern short spawn_in_view(struct object *spot);
extern short object_despawn_off(struct object *obj, struct object *group);
#include "ball_de_voux.h"

/* its state, on the legs */
#define walking         s5
#define turning         s6
#define dropped         s14             /* by a Bee Blader: isn't put back */
#define was_ball        s15             /* it came as the ball alone, type 0x11 */
#define layer_render_hit game_layer_render_hit
#define CARRY(n) ball->facing.all = me->facing.all; ball->x = me->points[4]; ball->y = me->points[5]; \
    object_set_frame(ball, &stage_frames[balld_set + n])
#define GONE() if (obj->state.b.was_ball) obj->type = 0x11; FLAGS(me) = 0; FLAGS(ball) = 0; ball->state.all = 0; \
    if (!obj->state.b.dropped) obj->flags.in_use = 1; me->state.all = 0
#define GONE2() if (me->state.b.was_ball) obj->type = 0x11; FLAGS(me) = 0; FLAGS(ball) = 0; ball->state.all = 0; \
    if (!obj->state.b.dropped) obj->flags.in_use = 1; me->state.all = 0

/* walks on its long legs, turning at walls and at the ends of its range */
void enemy_12_ball_de_voux(struct object *obj)
{
    struct object *me, *ball;
    union hit hit;

    me = obj;
    ball = &obj[1];
    probe_dx = -16;
    probe_w = 6;
    probe_h = 16;
    probe_dy = -16;
    push_x = 0;
    push_y = 0;
    if (object_despawn_off(obj, NOTHING) != 0) {
        GONE();
        return;
    }
    if (!obj->flags.on_screen) {
        if (spawn_in_view(obj) != 0) {
            scratch = obj->type;
            palette_set_band(type_bands[scratch].set, type_bands[scratch].band, 3);
            object_reset(obj, obj, 0x12, &stage_frames[balld_set + 22], 0);
            FLAGS_LOW(obj) |= F_DRAWN | F_ON_SCREEN;
            obj->state.b.was_ball = 0;
            object_reset(ball, obj, 0x12, &stage_frames[balld_set + 4], 4);
            FLAGS(ball) = 0;
            FLAGS_LOW(ball) |= F_SHOOTABLE | F_DRAWN | F_ON_SCREEN;
            ball->state.all = 0;
            ball->facing.all = obj->facing.all;
            ball->x = obj->points[4];
            ball->y = obj->points[5];
            object_set_frame(ball, &stage_frames[balld_set + 4]);
            ball->weapon = 1;
            ball->damage = 1;
        }
        return;
    }
    if (ball->hits > (short)0) {
        if (obj->state.b.walking) {
            object_set_frame(obj, &stage_frames[balld_set + 22 + (obj->steps >> 3)]);
            if (obj->steps == (short)0 || obj->steps == (short)32)
                push_x = me->facing.b.left ? -4 : 4;
            else if (!(unsigned char)(obj->steps & 7))
                push_x = obj->last_left - obj->points[6];
            me->speed_x = 0;
            hit = layer_render_hit(me, 1, 3);
            me->x += push_x;
            me->y += push_y;
            object_set_frame(me, &stage_frames[balld_set + 22 + (me->steps >> 3)]);
            CARRY(4);
            me->steps++;
            if (me->steps > (short)63)
                me->steps = 0;
            me->last_left = me->points[6];
            if (!hit.b.floor) {
                GONE2();
            } else if ((unsigned char)(hit.all & 0x18) || (me->left < obj->range_left && me->facing.b.left)
                    || (me->right > obj->range_right && !me->facing.b.left)) {
                me->state.b.walking = 0;
                obj->anim_step++;
            }
        } else if (obj->state.b.turning) {
            if (obj->steps < (short)4 || obj->steps > (short)11) {
                object_set_frame(me, &stage_frames[balld_set + 30]);
                CARRY(4);
            } else {
                if (obj->steps == (short)8)
                    obj->facing.all ^= 0x80;
                object_set_frame(me, &stage_frames[balld_set + 31]);
                CARRY(7);
            }
            me->steps++;
            if (me->steps > (short)15) {
                me->state.b.turning = 0;
                obj->anim_step++;
            }
        } else {
            anim_run(ball_de_voux_script, obj);
            switch (anim_cmd) {
            case 6:                     /* walks, till a wall or the end of its range */
                obj->state.b.walking = 1;
                obj->steps = 0;
                break;
            case 7:                     /* turns round */
                obj->state.b.turning = 1;
                obj->steps = 0;
                break;
            }
        }
        object_hurt_player(ball);
    } else {
        object_spawn(ball, OBJ_EXPLOSION);
        drop_random_item(ball);
        GONE();
    }
}
