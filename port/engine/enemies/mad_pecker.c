/* Made by tools/port_enemies.py from match/enemies/mad_pecker.c: not to be edited. */
/* Mad Pecker: a digging bird. It pecks at the ground, and when X is before it, it may take out a drill
 * (enemy_33_pecker_drill) and let it go; two at most. */
#include "enemy.h"

extern unsigned short anim_cmd;         /* the command of the script's step anim_run has come to */
extern struct { unsigned short set, band; } type_bands[]; /* per type: its palette set and its band */
extern char mad_pecker_script[];
extern int scratch, pecker_set;
extern void drop_random_item(struct object *obj);
extern void anim_run(struct anim_step *script, struct object *obj);
extern void anim_call(struct anim_step *script, struct object *obj, unsigned short label);
extern short object_hurt_player(struct object *obj);
extern void palette_set_band(int set, int band, int unused);
extern void object_reset(struct object *obj, struct object *spot, int type, struct frame *frame, int hits);
extern int object_face_player();
extern short spawn_in_view(struct object *spot);
extern short object_despawn_off(struct object *obj, struct object *group);
#include "mad_pecker.h"

/* a drill's state */
#define in_beak s0                      /* not let go yet */

void enemy_32_mad_pecker(struct object *obj)
{
    struct object *drills[2];
    long low;                           /* the left end of where it sees X; then, the free drill */
    long high;
    long i;
    struct object *me;

    me = obj;
    drills[0] = &obj[1];
    drills[1] = &obj[2];
    if (object_despawn_off(me, NOTHING) != 0) {
        *((unsigned char *)(((char *)(&me->flags)) + 1)) = 0;
        FLAGS_LOW(me) &= F_IN_USE;
        me->state.all = 0;
    } else if (!me->flags.on_screen) {
        if (spawn_in_view(me) != 0) {
            scratch = me->type;
            palette_set_band(type_bands[scratch].set, type_bands[scratch].band, 3);
            object_reset(me, me, 50, &stage_frames[pecker_set], 6);
            FLAGS_LOW(me) |= F_SHOOTABLE | F_DRAWN | F_ON_SCREEN;
            me->weapon = 3;
            me->damage = 2;
            me->steps = 0;
            object_face_player(me);
        }
    } else if (me->hits > 0) {
        anim_run(mad_pecker_script, me);
        switch (anim_cmd) {
        case 1:                         /* pecks */
            if ((!drills[0]->flags.in_use) || (!drills[1]->flags.in_use)) {
                if (me->facing.b.left) {
                    low = obj->range_left;
                    high = me->x;
                } else {
                    low = me->x;
                    high = obj->range_right;
                }
                me->steps++;
                if (me->steps > (short)23 && low <= player.x && high >= player.x
                        && ((long)(rand() & 0xFF)) < 64) {
                    anim_call(mad_pecker_script, obj, 0x8001); /* the drill */
                    me->steps = 0;
                }
            }
            break;
        case 2:                         /* takes out a drill, if one is free */
            if (!drills[0]->flags.in_use)
                low = 0;
            else if (drills[1]->flags.in_use)
                break;
            else
                low = 1;
            drills[low]->type = 51;
            FLAGS(drills[low]) = F_IN_USE;
            drills[low]->state.all = BIT(in_beak);
            drills[low]->spawn_x = me->points[4];
            drills[low]->spawn_y = me->points[5];
            drills[low]->spawn_facing = me->facing.all;
            break;
        case 6:                         /* lets it go */
            if (drills[0]->state.b.in_beak)
                i = 0;
            else if (drills[1]->state.b.in_beak)
                i = 1;
            else
                break;
            drills[i]->state.b.in_beak = 0;
            drills[i]->x = me->points[4];
            drills[i]->y = me->points[5];
            break;
        }
        object_hurt_player(me);
    } else {
        object_spawn(me, OBJ_EXPLOSION);
        drop_random_item(me);
        FLAGS_LOW(me) &= ~(F_SHOOTABLE | F_DRAWN | F_ON_SCREEN);
    }
}
