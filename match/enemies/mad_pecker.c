/* Mad pecker. */
#include "enemy.h"

extern unsigned short anim_cmd;         /* anim_run's command: 0x8000 more; then part, frame, dx */
extern struct { unsigned short first, count; } type_bands[]; /* per type: palette_set_band's arguments */
extern char mad_pecker_script[];
extern int scratch, pecker_set;
extern void drop_random_item(struct object *obj);
extern void anim_run(struct anim_step *script, struct object *obj);
extern void anim_call(struct anim_step *script, struct object *obj, unsigned short label);
extern short object_hurt_player(struct object *obj);
extern void palette_set_band(int band, int count, int set);
extern void object_reset(struct object *obj, struct object *spot, int type, struct frame *frame, int hits);
extern int object_face_player();
extern short spawn_in_view(struct object *spot);
extern short object_despawn_off(struct object *obj, struct object *group);

void enemy_32_mad_pecker(struct object *obj)
{
    struct object *at00[2];
    long check_left;
    long x_;
    long n2;
    struct object *me;

    me = obj;
    at00[0] = &obj[1];
    at00[1] = &obj[2];
    if (object_despawn_off(me, 0) != 0) {
        *((unsigned char *)(((char *)(&me->flags)) + 1)) = 0;
        FLAGS_LOW(me) &= F_IN_USE;
        me->state.all = 0;
    } else if (!me->flags.on_screen) {
        if (spawn_in_view(me) != 0) {
            scratch = me->type;
            palette_set_band(type_bands[scratch].first, type_bands[scratch].count, 3);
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
        case 1:
            if ((!at00[0]->flags.in_use) || (!at00[1]->flags.in_use)) {
                if (me->facing.b.left) {
                    check_left = obj->range_left;
                    x_ = me->x;
                } else {
                    check_left = me->x;
                    x_ = obj->range_right;
                }
                me->steps++;
                if (me->steps > (short)23 && check_left <= player.x && x_ >= player.x
                        && ((long)(rand() & 0xFF)) < 64) {
                    anim_call(mad_pecker_script, obj, 0x8001);
                    me->steps = 0;
                }
            }
            break;
        case 2:
            if (!at00[0]->flags.in_use)
                check_left = 0;
            else if (at00[1]->flags.in_use)
                break;
            else
                check_left = 1;
            at00[check_left]->type = 51;
            FLAGS(at00[check_left]) = F_IN_USE;
            at00[check_left]->state.all = 1;
            at00[check_left]->spawn_x = me->boxes[4];
            at00[check_left]->spawn_y = me->boxes[5];
            at00[check_left]->spawn_facing = me->facing.all;
            break;
        case 6:
            if (at00[0]->state.b.s0)
                n2 = 0;
            else if (at00[1]->state.b.s0)
                n2 = 1;
            else
                break;
            at00[n2]->state.b.s0 = 0;
            at00[n2]->x = me->boxes[4];
            at00[n2]->y = me->boxes[5];
            break;
        }
        object_hurt_player(me);
    } else {
        object_spawn(me, OBJ_EXPLOSION);
        drop_random_item(me);
        FLAGS_LOW(me) &= ~(F_SHOOTABLE | F_DRAWN | F_ON_SCREEN);
    }
}
