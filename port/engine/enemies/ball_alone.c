/* Made by tools/port_enemies.py from match/enemies/ball_alone.c: not to be edited. */
/* Ball De Voux as it comes from the Bee Blader: a ball without its legs yet. */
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
extern struct anim_step ball_alone_script[];
extern void drop_random_item(struct object *obj);
extern unsigned short layer_render(struct object *obj, int layer, int flags);
extern void anim_run(struct anim_step *script, struct object *obj);
extern short object_hurt_player(struct object *obj);
extern void palette_set_band(int set, int band, int unused);
extern void object_reset(struct object *obj, struct object *spot, int type, struct frame *frame, int hits);
extern short spawn_in_view(struct object *spot);
extern short object_despawn_off(struct object *obj, struct object *group);
#include "ball_alone.h"
/* layer_render, for what it hit as bits; its last argument an int, or a short */
#define layer_render_hit game_layer_render_hit
#define layer_render_hit_short game_layer_render_hit_short
/* its state */
#define falling      s0                 /* down to the floor */
#define rolling      s1
#define unfolding    s2                 /* its legs */
#define standing_up  s3
#define looking      s4                 /* round, then walks (type 0x12) */
#define let_out      s14                /* by the Bee Blader: starts at once, does not come back */
#define was_ball     s15                /* it started as this type, and goes back to it */
#define GONE(o) if (!o->state.b.was_ball) obj->type = 0x12; FLAGS(me) = 0; FLAGS(ball) = 0; \
    ball->state.all = 0; if (!obj->state.b.let_out) obj->flags.in_use = 1; me->state.all = 0

/* falls to the floor, rolls a little, puts out its legs, stands up on them, looks round, and goes on as
 * type 0x12 (ball_de_voux.c); its script says which is next */
void enemy_11_ball_alone(struct object *obj)
{
    struct object *me, *ball;           /* me: its legs */
    union hit hit;
    int at;

    me = obj;
    ball = &obj[1];
    probe_dx = -16;
    probe_w = 6;
    probe_h = 16;
    probe_dy = -16;
    push_x = 0;
    push_y = 0;
    if (object_despawn_off(obj, NOTHING) != 0) {
        GONE(obj);
        return;
    }
    if (!obj->flags.on_screen) {
        if (obj->state.b.let_out || spawn_in_view(obj) != 0) {
            scratch = obj->type;
            palette_set_band(type_bands[scratch].set, type_bands[scratch].band, 3);
            object_reset(me, obj, 0x11, &stage_frames[balld_set + 22], 0);
            me->state.b.was_ball = 1;
            me->flags.on_screen = 1;
            object_reset(ball, obj, 0x11, &stage_frames[balld_set + 3], 4);
            FLAGS(ball) = 0;
            FLAGS_LOW(ball) |= F_SHOOTABLE | F_DRAWN | F_ON_SCREEN;
            ball->state.all = 0;
            ball->speed_x = 0;
            ball->speed_y = 0;
            ball->weapon = 1;
            ball->damage = 1;
        }
        return;
    }
    if (ball->hits > (short)0) {
        if (obj->state.b.falling) {
            ball->speed_x = 0;
            hit = layer_render_hit_short(ball, 1, 3);
            ball->y += push_y;
            object_set_frame(ball, &stage_frames[balld_set + 3]);
            obj->x = ball->x;
            at = ball->y;
            obj->y = at;
            if (hit.b.floor) {
                obj->state.b.falling = 0;
                obj->anim_step++;
            }
        } else if (obj->state.b.rolling) {
            push_x = ball->facing.b.left ? -2 : 2;
            ball->speed_x = 0;
            hit = layer_render_hit(ball, 1, 3);
            ball->x += push_x;
            ball->y += push_y;
            object_set_frame(ball, &stage_frames[balld_set + ((ball->steps >> 2) & 3)]);
            me->x = ball->x;
            me->y = ball->y;
            ball->steps++;
            if (!hit.b.floor) {
                GONE(me);
            } else if (ball->steps > (short)31) {
                me->state.b.rolling = 0;
                obj->anim_step++;
            }
        } else if (obj->state.b.unfolding) {
            obj->speed_x = 0;
            hit = layer_render_hit(obj, 1, 3);
            obj->y += push_y;
            object_set_frame(obj, &stage_frames[(obj->steps >> 2) + (balld_set + 8)]);
            ball->x = obj->points[4];
            ball->y = obj->points[5];
            object_set_frame(ball, &stage_frames[balld_set + 4]);
            obj->steps++;
            if (!hit.b.floor) {
                GONE(obj);
            } else if (obj->steps > (short)39) {
                obj->state.b.unfolding = 0;
                obj->anim_step++;
            }
        } else if (obj->state.b.standing_up) {
            obj->speed_x = 0;
            hit = layer_render_hit(obj, 1, 3);
            obj->y += push_y;
            object_set_frame(obj, &stage_frames[balld_set + 18 + (obj->steps >> 2)]);
            ball->x = obj->points[4];
            ball->y = obj->points[5];
            object_set_frame(ball, &stage_frames[balld_set + 4]);
            obj->steps++;
            if (!hit.b.floor) {
                GONE(obj);
            } else if (obj->steps > (short)15) {
                obj->state.b.standing_up = 0;
                obj->anim_step++;
            }
        } else if (obj->state.b.looking) {
            obj->speed_x = 0;
            hit = layer_render_hit(obj, 1, 3);
            obj->y += push_y;
            object_set_frame(obj, &stage_frames[balld_set + 21]);
            ball->x = obj->points[4];
            ball->y = obj->points[5];
            if (obj->steps < (short)4 || obj->steps > (short)15)
                object_set_frame(ball, &stage_frames[balld_set + 4]);
            else if (obj->steps < (short)8 || obj->steps > (short)11)
                object_set_frame(ball, &stage_frames[balld_set + 5]);
            else
                object_set_frame(ball, &stage_frames[balld_set + 6]);
            me->steps++;
            if (!(unsigned short)(hit.all & MET_FLOOR)) {
                GONE(me);
            } else if (me->steps > (short)15) {
                me->state.b.looking = 0;
                obj->type = 0x12;
                obj->anim_step = 0;
                me->steps = 0;
                me->last_left = me->points[6];
            }
        } else {
            anim_run(ball_alone_script, obj);
            switch (anim_cmd) {
            case 1:                     /* falls */
                obj->flags.drawn = 0;
                obj->state.b.falling = 1;
                ball->speed_y = 0;
                break;
            case 2:                     /* rolls, for 32 frames */
                obj->state.b.rolling = 1;
                ball->steps = 0;
                break;
            case 3:                     /* puts out its legs */
                obj->flags.drawn = 1;
                obj->facing.all = ball->facing.all;
                at = ball->points[4];
                obj->x = at;
                obj->y = ball->points[5];
                obj->steps = 0;
                object_set_frame(obj, &stage_frames[balld_set + 8]);
                ball->x = obj->points[4];
                ball->y = obj->points[5];
                object_set_frame(ball, &stage_frames[balld_set + 4]);
                obj->state.b.unfolding = 1;
                break;
            case 4:                     /* stands up */
                obj->steps = 0;
                obj->state.b.standing_up = 1;
                break;
            case 5:                     /* looks round */
                obj->steps = 0;
                obj->state.b.looking = 1;
                break;
            }
        }
        object_hurt_player(ball);
        return;
    }
    object_spawn(ball, OBJ_EXPLOSION);
    drop_random_item(ball);
    GONE(obj);
}
