/* Ball de Voux and its rider. */
#include "enemy.h"

union hit {                             /* layer_render's bits, one by one */
    unsigned short all;
    struct { unsigned short head:1, spikes:1, floor:1, left:1, right:1, h5:1, h6:1, h7:1, h8:1, h9:1, pit:1, h11:1, h12:1, h13:1, h14:1, h15:1; } b;
};
extern unsigned short anim_cmd;         /* anim_run's command: 0x8000 more; then part, frame, dx */
extern struct { unsigned short first, count; } type_bands[]; /* per type: palette_set_band's arguments */
extern int scratch, probe_w, probe_dx, probe_h, probe_dy;
extern int roller_set;
extern struct anim_step roller_script[];
extern void drop_random_item(struct object *obj);
extern unsigned short layer_render(struct object *obj, int layer, int flags);
extern void anim_run(struct anim_step *script, struct object *obj);
extern short object_hurt_player(struct object *obj);
extern void palette_set_band(int band, int count, int set);
extern void object_reset(struct object *obj, struct object *spot, int type, struct frame *frame, int hits);
extern short spawn_in_view(struct object *spot);
extern short object_despawn_off(struct object *obj, struct object *group);
#define layer_render_hit ((union hit (*)(struct object *, int, int))layer_render)
#define CARRY(n) rider->facing.all = me->facing.all; rider->x = me->boxes[4]; rider->y = me->boxes[5]; \
    object_set_frame(rider, &stage_frames[roller_set + n])
#define GONE() if (obj->state.b.s15) obj->type = 0x11; FLAGS(me) = 0; FLAGS(rider) = 0; rider->state.all = 0; \
    if (!obj->state.b.s14) obj->flags.in_use = 1; me->state.all = 0
#define GONE2() if (me->state.b.s15) obj->type = 0x11; FLAGS(me) = 0; FLAGS(rider) = 0; rider->state.all = 0; \
    if (!obj->state.b.s14) obj->flags.in_use = 1; me->state.all = 0

/* a spiked ball that rolls at X; what rides it walks, gets on and off by its script */
void enemy_12_ball_de_voux(struct object *obj)
{
    struct object *me, *rider;
    union hit hit;

    me = obj;
    rider = &obj[1];
    probe_dx = -16;
    probe_w = 6;
    probe_h = 16;
    probe_dy = -16;
    push_x = 0;
    push_y = 0;
    if (object_despawn_off(obj, 0) != 0) {
        GONE();
        return;
    }
    if (!obj->flags.on_screen) {
        if (spawn_in_view(obj) != 0) {
            scratch = obj->type;
            palette_set_band(type_bands[scratch].first, type_bands[scratch].count, 3);
            object_reset(obj, obj, 0x12, &stage_frames[roller_set + 22], 0);
            FLAGS_LOW(obj) |= F_DRAWN | F_ON_SCREEN;
            obj->state.b.s15 = 0;
            object_reset(rider, obj, 0x12, &stage_frames[roller_set + 4], 4);
            FLAGS(rider) = 0;
            FLAGS_LOW(rider) |= F_SHOOTABLE | F_DRAWN | F_ON_SCREEN;
            rider->state.all = 0;
            rider->facing.all = obj->facing.all;
            rider->x = obj->boxes[4];
            rider->y = obj->boxes[5];
            object_set_frame(rider, &stage_frames[roller_set + 4]);
            rider->weapon = 1;
            rider->damage = 1;
        }
        return;
    }
    if (rider->hits > (short)0) {
        if (obj->state.b.s5) {
            object_set_frame(obj, &stage_frames[roller_set + 22 + (obj->steps >> 3)]);
            if (obj->steps == (short)0 || obj->steps == (short)32)
                push_x = me->facing.b.left ? -4 : 4;
            else if (!(unsigned char)(obj->steps & 7))
                push_x = obj->last_left - obj->boxes[6];
            me->speed_x = 0;
            hit = layer_render_hit(me, 1, 3);
            me->x += push_x;
            me->y += push_y;
            object_set_frame(me, &stage_frames[roller_set + 22 + (me->steps >> 3)]);
            CARRY(4);
            me->steps++;
            if (me->steps > (short)63)
                me->steps = 0;
            me->last_left = me->boxes[6];
            if (!hit.b.floor) {
                GONE2();
            } else if ((unsigned char)(hit.all & 0x18) || (me->left < obj->range_left && me->facing.b.left)
                    || (me->right > obj->range_right && !me->facing.b.left)) {
                me->state.b.s5 = 0;
                obj->anim_step++;
            }
        } else if (obj->state.b.s6) {
            if (obj->steps < (short)4 || obj->steps > (short)11) {
                object_set_frame(me, &stage_frames[roller_set + 30]);
                CARRY(4);
            } else {
                if (obj->steps == (short)8)
                    obj->facing.all ^= 0x80;
                object_set_frame(me, &stage_frames[roller_set + 31]);
                CARRY(7);
            }
            me->steps++;
            if (me->steps > (short)15) {
                me->state.b.s6 = 0;
                obj->anim_step++;
            }
        } else {
            anim_run(roller_script, obj);
            switch (anim_cmd) {
            case 6:
                obj->state.b.s5 = 1;
                obj->steps = 0;
                break;
            case 7:
                obj->state.b.s6 = 1;
                obj->steps = 0;
                break;
            }
        }
        object_hurt_player(rider);
    } else {
        object_spawn(rider, OBJ_EXPLOSION);
        drop_random_item(rider);
        GONE();
    }
}
