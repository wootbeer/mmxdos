/* Made by tools/port_enemies.py from match/enemies/ladder_yadder.c: not to be edited. */
/* Ladder Yadder: goes up and down a ladder, stopping at its ends and now and then. */
#include "enemy.h"

extern unsigned short anim_cmd;         /* the command of the script's step anim_run has come to */
extern struct { unsigned short set, band; } type_bands[]; /* per type: its palette set and its band */
extern char yadder_script[];
extern int scratch, yaddar_set;
extern void drop_random_item(struct object *obj);
extern void anim_run(struct anim_step *script, struct object *obj);
extern short object_hurt_player(struct object *obj);
extern void anim_goto(struct anim_step *script, struct object *obj, unsigned short label);
extern void palette_set_band(int set, int band, int unused);
extern void object_reset(struct object *obj, struct object *spot, int type, struct frame *frame, int hits);
extern short spawn_in_view(struct object *spot);
extern short object_despawn_off(struct object *obj, struct object *group);
#include "ladder_yadder.h"

/* its state */
#define going_up       s0

/* up and down the ladder */
void enemy_38_ladder_yadder(struct object *obj)
{
    struct object *me;

    me = obj;
    if (object_despawn_off(me, me) != 0)
        me->flags.in_use = 1;
    else if (!me->flags.on_screen) {
        if (spawn_in_view(me) != 0) {
            scratch = me->type;
            palette_set_band(type_bands[scratch].set, type_bands[scratch].band, 3);
            object_reset(me, me, 56, &stage_frames[yaddar_set], 3);
            FLAGS_LOW(me) |= F_SHOOTABLE | F_DRAWN | F_ON_SCREEN;
            me->state.b.going_up = 1;
            me->weapon = 3;
            me->damage = 2;
        }
    } else if (me->hits > 0) {
        anim_run(yadder_script, me);
        switch (anim_cmd) {
        case 1:                         /* climbs; stops at an end, or by chance */
            if (me->state.b.going_up)
                me->y -= 2;
            else
                me->y += 2;
            if (me->state.b.going_up && me->top <= me->check_top) {
                anim_goto(yadder_script, obj, 0x8001);
                me->state.b.going_up = 0;
            } else if ((!me->state.b.going_up) && me->bottom >= me->check_bottom) {
                anim_goto(yadder_script, obj, 0x8001);
                me->state.b.going_up = 1;
            } else if (!(rand() & 0x1F))
                anim_goto(yadder_script, obj, 0x8001);
            object_set_frame(me, HOST(me->frame));
            break;
        }
        object_hurt_player(me);
    } else {
        object_spawn(me, OBJ_EXPLOSION);
        drop_random_item(me);
        FLAGS_LOW(me) &= ~(F_SHOOTABLE | F_DRAWN | F_ON_SCREEN);
    }
}
