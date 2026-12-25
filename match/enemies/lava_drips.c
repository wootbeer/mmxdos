/* Lava drips: drops of lava. */
#include "enemy.h"

extern unsigned short anim_cmd;         /* anim_run's command: 0x8000 more; then part, frame, dx */
extern struct { unsigned short first, count; } type_bands[]; /* per type: palette_set_band's arguments */
extern char lava_drips_script[];
extern int rise_set, scratch;
extern void anim_run(struct anim_step *script, struct object *obj);
extern unsigned short layer_render(struct object *obj, int layer, int flags);
extern short object_hurt_player(struct object *obj);
extern void palette_set_band(int band, int count, int set);
extern void object_reset(struct object *obj, struct object *spot, int type, struct frame *frame, int hits);
extern short spawn_in_view(struct object *spot);
extern short object_despawn_off(struct object *obj, struct object *group);

/* drops of lava */
void enemy_52_lava_drips(struct object *obj)
{
    struct object *me;
    long hit;
    struct object *part1;

    me = obj;
    part1 = &obj[1];
    if (object_despawn_off(obj, me) != 0) {
        me->flags.in_use = 1;
        FLAGS_LOW(part1) &= ~(F_DRAWN | F_ON_SCREEN);
    } else if (!me->flags.on_screen) {
        if (spawn_in_view(me) != 0) {
            scratch = me->type;
            palette_set_band(type_bands[scratch].first, type_bands[scratch].count, 3);
            object_reset(me, me, 82, &stage_frames[rise_set], 1);
            FLAGS_LOW(me) |= F_DRAWN | F_ON_SCREEN;
            me->weapon = 1;
            me->damage = 2;
            me->steps = 0;
            me->facing.b.left = 0;
            *((unsigned char *)(&me->x)) &= 0xF0;
            *((unsigned char *)(&me->y)) &= 0xF0;
            part1->damage = 2;
        }
    } else {
        anim_run(lava_drips_script, me);
        switch (anim_cmd) {
        case 1:
            if (AS_INT(me->steps) & 0x1)
                object_set_frame(me, &stage_frames[rise_set + 5]);
            else
                object_set_frame(me, &stage_frames[rise_set + 1]);
            me->steps++;
            if (me->steps > (short)20) {
                me->steps = 0;
                me->anim_step++;
            }
            break;
        case 2:
            object_set_frame(me, &stage_frames[rise_set + (1 + me->steps / 5)]);
            if (me->steps == (short)15) {
                part1->flags.drawn = 1;
                part1->x = me->boxes[4];
                part1->y = me->boxes[5];
                part1->speed_x = 0;
                part1->speed_y = 0;
                part1->steps = 0;
                part1->timer = 0;
                object_set_frame(part1, &stage_frames[rise_set + 6]);
            }
            me->steps++;
            if (me->steps >= (short)25) {
                me->steps = 0;
                me->anim_step++;
            }
            break;
        }
        if (part1->flags.drawn) {
            hit = (unsigned short)layer_render(part1, 1, 1);
            part1->y += push_y;
            object_set_frame(part1, part1->frame);
            if (hit & MET_FLOOR) {
                object_set_frame(part1, &stage_frames[rise_set + 7 + (part1->timer >> 2)]);
                part1->timer++;
                if (part1->timer > (short)7) {
                    part1->flags.drawn = 0;
                    part1->y -= 3;
                    object_spawn(part1, OBJ_LAVA_STEAM);
                }
            }
            object_hurt_player(part1);
        }
        object_hurt_player(me);
    }
}
