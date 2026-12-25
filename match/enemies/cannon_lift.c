/* Cannon lift. */
#include "enemy.h"

extern struct { unsigned short first, count; } type_bands[]; /* per type: palette_set_band's arguments */
extern unsigned short anim_cmd;         /* anim_run's command: 0x8000 more; then part, frame, dx */
extern int scratch, cannon_plate_set;
extern char cannon_lift_script[];
extern void palette_set_band(int band, int count, int set);
extern short spawn_in_view(struct object *spot);
extern void object_save_box(struct object *obj);
extern void anim_run(struct anim_step *script, struct object *obj);
extern void object_reset(struct object *obj, struct object *spot, int type, struct frame *frame, int hits);

void enemy_2E_cannon_lift(struct object *obj)
{
    struct object *at[7];
    struct object *me;
    struct object *part8;
    unsigned short vd;
    unsigned short vb;
    unsigned short vc;
    unsigned short va;

    me = obj;
    part8 = &obj[8];
    for (va = 0; va < (unsigned short)7; va++)
        at[va] = (&obj[1]) + va;
    if (!me->flags.on_screen) {
        if (spawn_in_view(obj) != 0) {
            scratch = obj->type;
            palette_set_band(type_bands[scratch].first, type_bands[scratch].count, 3);
            object_reset(me, obj, 46, &stage_frames[cannon_plate_set], 0);
            FLAGS_LOW(me) |= F_SOLID | F_DRAWN | F_ON_SCREEN;
            me->steps = 32;
            for (vb = 0; vb < (unsigned short)7; vb++) {
                at[vb]->type = 46;
                at[vb]->x = me->boxes[6];
                at[vb]->y = me[vb].boxes[7] - stage_frames[cannon_plate_set + 1].boxes[5];
                object_set_frame(at[vb], &stage_frames[cannon_plate_set + 1]);
                FLAGS_LOW(at[vb]) |= F_SOLID | F_DRAWN;
            }
            FLAGS_LOW(me) |= F_DRAWN | F_ON_SCREEN;
            part8->type = 30;
            part8->spawn_x = me->boxes[4];
            part8->spawn_y = me->boxes[5];
            part8->facing.all = 0;
            part8->state.all = 0;
            FLAGS(part8) = 0;
            part8->flags.in_use = 1;
            part8->state.b.s1 = 1;
            part8->weapon = 1;
        }
    } else {
        if (spawn_in_view(obj) != 0) {
            scratch = obj->type;
            palette_set_band(type_bands[scratch].first, type_bands[scratch].count, 3);
        }
        object_save_box(me);
        for (va = 0; va < (unsigned short)7; va++)
            object_save_box(at[va]);
        if (me->state.b.s0) {
            if (!part8->state.b.s2)
                me->y -= 2;
            if (me->y <= me->aim_y) {
                me->y = me->aim_y;
                if ((!part8->flags.in_use) || part8->state.b.s2)
                    me->state.b.s0 = 0;
            }
            object_set_frame(me, &stage_frames[cannon_plate_set]);
            for (vc = 0; vc < (unsigned short)7; vc++) {
                at[vc]->type = 46;
                at[vc]->x = me->boxes[6];
                at[vc]->y = me[vc].boxes[7] - stage_frames[cannon_plate_set + 1].boxes[5];
                object_set_frame(at[vc], &stage_frames[cannon_plate_set + 1]);
                FLAGS_LOW(at[vc]) |= F_SOLID | F_DRAWN;
            }
            if (part8->flags.in_use)
                part8->state.b.s0 = 0;
        } else if (me->state.b.s1) {
            if (!part8->state.b.s2)
                me->y += 2;
            if (me->bottom >= obj->spawn_y) {
                me->y = obj->spawn_y - stage_frames[cannon_plate_set].bottom;
                if ((!part8->flags.in_use) || part8->state.b.s2)
                    me->state.b.s1 = 0;
            }
            object_set_frame(me, &stage_frames[cannon_plate_set]);
            for (vd = 0; vd < (unsigned short)7; vd++) {
                at[vd]->type = 46;
                at[vd]->x = me->boxes[6];
                at[vd]->y = me[vd].boxes[7] - stage_frames[cannon_plate_set + 1].boxes[5];
                object_set_frame(at[vd], &stage_frames[cannon_plate_set + 1]);
                FLAGS_LOW(at[vd]) |= F_SOLID | F_DRAWN;
            }
            if (part8->flags.in_use)
                part8->state.b.s0 = 0;
        } else if (part8->flags.in_use) {
            anim_run(cannon_lift_script, obj);
            switch (anim_cmd) {
            case 1:
                me->aim_y = obj->check_bottom + ((rand() & 7) << 4);
                me->state.b.s0 = 1;
                break;
            case 2:
                me->state.b.s1 = 1;
                break;
            }
        } else if (me->steps < (short)32) {
            me->steps++;
        } else {
            if (me->flags.ridden) {
                me->aim_y = obj->check_top;
                me->state.b.s0 = 1;
            } else {
                me->state.b.s1 = 1;
            }
            me->steps = 0;
        }
        if (part8->flags.in_use) {
            part8->x = me->boxes[4];
            part8->y = me->boxes[5] - part8->frame->bottom;
            object_set_frame(part8, part8->frame);
        }
    }
}
