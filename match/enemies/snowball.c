/* Snowball: a snowball that grows as it rolls. */
#include "enemy.h"

extern int probe_w;                     /* layer_render's probe: w, then dx at 29F230, h 29F25C, dy 29F234 */
extern unsigned short anim_cmd;         /* anim_run's command: 0x8000 more; then part, frame, dx */
extern struct { unsigned short first, count; } type_bands[]; /* per type: palette_set_band's arguments */
extern int probe_dy, probe_h, probe_dx, hold_set, flash_type;
extern char snowball_script[];
extern void drop_random_item(struct object *obj);
extern unsigned short layer_render(struct object *obj, int layer, int flags);
extern short object_hurt_player(struct object *obj);
extern void anim_run(struct anim_step *script, struct object *obj);
extern void palette_set_band(int band, int count, int set);
extern void object_reset(struct object *obj, struct object *spot, int type, struct frame *frame, int hits);
extern short spawn_in_view(struct object *spot);

/* a snowball that grows as it rolls */
void enemy_2B_snowball(struct object *obj)
{
    struct object *me;
    long hurt;
    unsigned short hit;

    me = obj;
    hurt = 0;
    if (!me->flags.on_screen) {
        if (spawn_in_view(obj) != 0) {
            flash_type = obj->type;
            palette_set_band(type_bands[flash_type].first, type_bands[flash_type].count, 3);
            object_reset(me, obj, 43, &stage_frames[hold_set], 4);
            me->state.all = 0;
            FLAGS_LOW(me) |= 0x8A;
            me->speed_y = 0;
            *((unsigned char *)(((char *)me) + 174)) = 4;
            me->timer = 0;
            me->weapon = 3;
            me->damage = 1;
            obj->anim_step = 0;
        }
    } else if (me->hits > (short)0) {
        if (AS_INT(me->state) & 0x3) {
            push_x = (me->facing.b.left) ? (-1) : (1);
            push_y = 0;
            probe_dy = -4;
            probe_h = 4;
            probe_dx = -6;
            probe_w = 4;
            hit = layer_render(me, 1, 1);
            me->x += push_x;
            me->y += push_y;
            object_set_frame(me, &stage_frames[((me->timer & 7 | (me->timer & 0x30) >> 1) >> 1) + hold_set]);
            if ((!((unsigned short)(((unsigned short)me->timer) & 0x7)))
                    && ((unsigned short)((unsigned short)hit & 4)))
                object_spawn(me, 25);
            me->timer++;
            if (me->timer < (short)16)
                me->damage = 1;
            else if (me->timer < (short)32)
                me->damage = 2;
            else if (me->timer < (short)48)
                me->damage = 3;
            else
                me->timer = 32;
            if ((!((*((int *)((unsigned char *)(((char *)me) + 174)))) & 0x4))
                    && ((unsigned short)((unsigned short)hit & 4)) && me->state.b.s0) {
                *((unsigned char *)(&me->state)) &= ~3;
                me->state.b.s1 = 1;
                me->speed_y = -6;
            } else if (me->state.b.s1 && ((unsigned short)((unsigned short)hit & 4))) {
                *((unsigned char *)(&me->state)) &= ~3;
                me->state.b.s0 = 1;
                obj->anim_step++;
            }
            *((unsigned char *)(((char *)me) + 174)) = hit;
            if ((unsigned short)((unsigned short)hit & 0x18)) {
                me->frame = &stage_frames[hold_set + 13];
                me->aim_x = (me->facing.b.left) ? (4) : (-4);
                me->aim_y = -2;
                object_spawn(me, 26);
                me->frame = &stage_frames[hold_set + 14];
                me->aim_x = (me->facing.b.left) ? (6) : (-6);
                me->aim_y = -2;
                object_spawn(me, 26);
                me->frame = &stage_frames[hold_set + 14];
                me->aim_x = (me->facing.b.left) ? (2) : (-2);
                me->aim_y = -6;
                object_spawn(me, 26);
                me->frame = &stage_frames[hold_set + 15];
                me->aim_x = (me->facing.b.left) ? (8) : (-8);
                me->aim_y = 0;
                object_spawn(me, 26);
                me->frame = &stage_frames[hold_set + 15];
                me->aim_x = (me->facing.b.left) ? (1) : (-1);
                me->aim_y = -10;
                object_spawn(me, 26);
                FLAGS_LOW(me) &= ~0x8A;
                sound_play(78);
            }
        } else {
            anim_run(snowball_script, obj);
            switch (anim_cmd) {
            case 1:
                me->state.b.s0 = 1;
                break;
            }
        }
        object_hurt_player(me);
    } else {
        object_spawn(me, 0);
        drop_random_item(obj);
        FLAGS_LOW(me) &= ~0x8A;
    }
}
