/* The rider of the big spiked roller, on foot. */
#include "enemy.h"

union hit {                             /* layer_render's bits, one by one */
    unsigned short all;
    struct { unsigned short head:1, spikes:1, floor:1, left:1, right:1, h5:1, h6:1, h7:1, h8:1, h9:1, pit:1, h11:1, h12:1, h13:1, h14:1, h15:1; } b;
};
extern unsigned short anim_cmd;         /* anim_run's command: 0x8000 more; then part, frame, dx */
extern struct { unsigned short first, count; } type_bands[]; /* per type: palette_set_band's arguments */
extern int scratch, probe_w, probe_dx, probe_h, probe_dy;
extern int roller_set;
extern struct anim_step rider_script[];
extern void drop_random_item(struct object *obj);
extern unsigned short layer_render(struct object *obj, int layer, int flags);
extern void anim_run(struct anim_step *script, struct object *obj);
extern short object_hurt_player(struct object *obj);
extern void palette_set_band(int band, int count, int set);
extern void object_reset(struct object *obj, struct object *spot, int type, struct frame *frame, int hits);
extern short spawn_in_view(struct object *spot);
extern short object_despawn_off(struct object *obj, struct object *group);
/* layer_render, for what it hit as bits; its last argument an int, or a short */
#define layer_render_hit ((union hit (*)(struct object *, int, int))layer_render)
#define layer_render_hit_short ((union hit (*)(struct object *, int, unsigned short))layer_render)
#define GONE(o) if (!o->state.b.s15) obj->type = 0x12; FLAGS(me) = 0; FLAGS(rider) = 0; rider->state.all = 0; \
    if (!obj->state.b.s14) obj->flags.in_use = 1; me->state.all = 0

/* lands, walks to its roller and climbs on (type 0x12, ball_de_voux.c); its script says which is next */
void enemy_11_roller_rider(struct object *obj)
{
    struct object *me, *rider;
    union hit hit;
    int n;

    me = obj;
    rider = &obj[1];
    probe_dx = -16;
    probe_w = 6;
    probe_h = 16;
    probe_dy = -16;
    push_x = 0;
    push_y = 0;
    if (object_despawn_off(obj, 0) != 0) {
        GONE(obj);
        return;
    }
    if (!obj->flags.on_screen) {
        if (obj->state.b.s14 || spawn_in_view(obj) != 0) {
            scratch = obj->type;
            palette_set_band(type_bands[scratch].first, type_bands[scratch].count, 3);
            object_reset(me, obj, 0x11, &stage_frames[roller_set + 22], 0);
            me->state.b.s15 = 1;
            me->flags.on_screen = 1;
            object_reset(rider, obj, 0x11, &stage_frames[roller_set + 3], 4);
            FLAGS(rider) = 0;
            FLAGS_LOW(rider) |= F_SHOOTABLE | F_DRAWN | F_ON_SCREEN;
            rider->state.all = 0;
            rider->speed_x = 0;
            rider->speed_y = 0;
            rider->weapon = 1;
            rider->damage = 1;
        }
        return;
    }
    if (rider->hits > (short)0) {
        if (obj->state.b.s0) {
            rider->speed_x = 0;
            hit = layer_render_hit_short(rider, 1, 3);
            rider->y += push_y;
            object_set_frame(rider, &stage_frames[roller_set + 3]);
            obj->x = rider->x;
            n = rider->y;
            obj->y = n;
            if (hit.b.floor) {
                obj->state.b.s0 = 0;
                obj->anim_step++;
            }
        } else if (obj->state.b.s1) {
            push_x = rider->facing.b.left ? -2 : 2;
            rider->speed_x = 0;
            hit = layer_render_hit(rider, 1, 3);
            rider->x += push_x;
            rider->y += push_y;
            object_set_frame(rider, &stage_frames[roller_set + ((rider->steps >> 2) & 3)]);
            me->x = rider->x;
            me->y = rider->y;
            rider->steps++;
            if (!hit.b.floor) {
                GONE(me);
            } else if (rider->steps > (short)31) {
                me->state.b.s1 = 0;
                obj->anim_step++;
            }
        } else if (obj->state.b.s2) {
            obj->speed_x = 0;
            hit = layer_render_hit(obj, 1, 3);
            obj->y += push_y;
            object_set_frame(obj, &stage_frames[(obj->steps >> 2) + (roller_set + 8)]);
            rider->x = obj->boxes[4];
            rider->y = obj->boxes[5];
            object_set_frame(rider, &stage_frames[roller_set + 4]);
            obj->steps++;
            if (!hit.b.floor) {
                GONE(obj);
            } else if (obj->steps > (short)39) {
                obj->state.b.s2 = 0;
                obj->anim_step++;
            }
        } else if (obj->state.b.s3) {
            obj->speed_x = 0;
            hit = layer_render_hit(obj, 1, 3);
            obj->y += push_y;
            object_set_frame(obj, &stage_frames[roller_set + 18 + (obj->steps >> 2)]);
            rider->x = obj->boxes[4];
            rider->y = obj->boxes[5];
            object_set_frame(rider, &stage_frames[roller_set + 4]);
            obj->steps++;
            if (!hit.b.floor) {
                GONE(obj);
            } else if (obj->steps > (short)15) {
                obj->state.b.s3 = 0;
                obj->anim_step++;
            }
        } else if (obj->state.b.s4) {
            obj->speed_x = 0;
            hit = layer_render_hit(obj, 1, 3);
            obj->y += push_y;
            object_set_frame(obj, &stage_frames[roller_set + 21]);
            rider->x = obj->boxes[4];
            rider->y = obj->boxes[5];
            if (obj->steps < (short)4 || obj->steps > (short)15)
                object_set_frame(rider, &stage_frames[roller_set + 4]);
            else if (obj->steps < (short)8 || obj->steps > (short)11)
                object_set_frame(rider, &stage_frames[roller_set + 5]);
            else
                object_set_frame(rider, &stage_frames[roller_set + 6]);
            me->steps++;
            if (!(unsigned short)(hit.all & 4)) {
                GONE(me);
            } else if (me->steps > (short)15) {
                me->state.b.s4 = 0;
                obj->type = 0x12;
                obj->anim_step = 0;
                me->steps = 0;
                me->last_left = me->boxes[6];
            }
        } else {
            anim_run(rider_script, obj);
            switch (anim_cmd) {
            case 1:
                obj->flags.drawn = 0;
                obj->state.b.s0 = 1;
                rider->speed_y = 0;
                break;
            case 2:
                obj->state.b.s1 = 1;
                rider->steps = 0;
                break;
            case 3:
                obj->flags.drawn = 1;
                obj->facing.all = rider->facing.all;
                n = rider->boxes[4];
                obj->x = n;
                obj->y = rider->boxes[5];
                obj->steps = 0;
                object_set_frame(obj, &stage_frames[roller_set + 8]);
                rider->x = obj->boxes[4];
                rider->y = obj->boxes[5];
                object_set_frame(rider, &stage_frames[roller_set + 4]);
                obj->state.b.s2 = 1;
                break;
            case 4:
                obj->steps = 0;
                obj->state.b.s3 = 1;
                break;
            case 5:
                obj->steps = 0;
                obj->state.b.s4 = 1;
                break;
            }
        }
        object_hurt_player(rider);
        return;
    }
    object_spawn(rider, OBJ_EXPLOSION);
    drop_random_item(rider);
    GONE(obj);
}
