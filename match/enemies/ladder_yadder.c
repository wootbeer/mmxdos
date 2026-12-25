/* Ladder yadder: goes up and down a ladder. */
#include "enemy.h"

extern unsigned short anim_cmd;         /* anim_run's command: 0x8000 more; then part, frame, dx */
extern struct { unsigned short first, count; } type_bands[]; /* per type: palette_set_band's arguments */
extern char yadder_script[];
extern int scratch, yaddar_set;
extern void drop_random_item(struct object *obj);
extern void anim_run(struct anim_step *script, struct object *obj);
extern short object_hurt_player(struct object *obj);
extern void anim_goto(struct anim_step *script, struct object *obj, unsigned short label);
extern void palette_set_band(int band, int count, int set);
extern void object_reset(struct object *obj, struct object *spot, int type, struct frame *frame, int hits);
extern short spawn_in_view(struct object *spot);
extern short object_despawn_off(struct object *obj, struct object *group);

/* goes up and down a ladder */
void enemy_38_ladder_yadder(struct object *obj)
{
    struct object *me;

    me = obj;
    if (object_despawn_off(me, me) != 0)
        me->flags.in_use = 1;
    else if (!me->flags.on_screen) {
        if (spawn_in_view(me) != 0) {
            scratch = me->type;
            palette_set_band(type_bands[scratch].first, type_bands[scratch].count, 3);
            object_reset(me, me, 56, &stage_frames[yaddar_set], 3);
            FLAGS_LOW(me) |= F_SHOOTABLE | F_DRAWN | F_ON_SCREEN;
            me->state.b.s0 = 1;
            me->weapon = 3;
            me->damage = 2;
        }
    } else if (me->hits > 0) {
        anim_run(yadder_script, me);
        switch (anim_cmd) {
        case 1:
            if (me->state.b.s0)
                me->y -= 2;
            else
                me->y += 2;
            if (me->state.b.s0 && me->top <= me->check_top) {
                anim_goto(yadder_script, obj, 0x8001);
                me->state.b.s0 = 0;
            } else if ((!me->state.b.s0) && me->bottom >= me->check_bottom) {
                anim_goto(yadder_script, obj, 0x8001);
                me->state.b.s0 = 1;
            } else if (!(rand() & 0x1F))
                anim_goto(yadder_script, obj, 0x8001);
            object_set_frame(me, me->frame);
            break;
        }
        object_hurt_player(me);
    } else {
        object_spawn(me, OBJ_EXPLOSION);
        drop_random_item(me);
        FLAGS_LOW(me) &= ~(F_SHOOTABLE | F_DRAWN | F_ON_SCREEN);
    }
}
