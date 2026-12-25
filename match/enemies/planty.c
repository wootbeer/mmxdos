/* Planty. */
#include "enemy.h"

extern unsigned short anim_cmd;         /* anim_run's command: 0x8000 more; then part, frame, dx */
extern struct { unsigned short first, count; } type_bands[]; /* per type: palette_set_band's arguments */
extern char planty_script[];
extern int hop_set, scratch;
extern void drop_random_item(struct object *obj);
extern void anim_run(struct anim_step *script, struct object *obj);
extern void planty_throw(struct object *obj, long b, long c, long d);
extern int object_face_player();
extern void anim_goto(struct anim_step *script, struct object *obj, unsigned short label);
extern short object_hurt_player(struct object *obj);
extern void palette_set_band(int band, int count, int set);
extern void object_reset(struct object *obj, struct object *spot, int type, struct frame *frame, int hits);
extern short spawn_in_view(struct object *spot);
extern short object_despawn_off(struct object *obj, struct object *group);

/* its seed, from an offset */
void planty_throw(struct object *obj, long b, long c, long d)
{
    obj->x += b;
    obj->y += c;
    obj->aim_y = d;
    object_spawn(obj, OBJ_PLANTY_SEEDLING);
    obj->x -= b;
    obj->y -= c;
}

void enemy_36_planty(struct object *obj)
{
    struct object *me;
    struct object *at00[6];
    struct object *p;
    long n3;
    long i;
    long n6;
    long k;

    me = obj;
    for (p = &obj[1], i = 0; i < 6; i++, p++)
        at00[i] = p;
    if (object_despawn_off(me, 0) != 0) {
        *((unsigned char *)(((char *)(&me->flags)) + 1)) = 0;
        FLAGS_LOW(me) &= F_IN_USE;
        me->state.all = 0;
    } else if (!me->flags.on_screen) {
        if (spawn_in_view(obj) != 0) {
            scratch = obj->type;
            palette_set_band(type_bands[scratch].first, type_bands[scratch].count, 3);
            object_reset(me, obj, 54, &stage_frames[hop_set], 2);
            FLAGS_LOW(me) |= F_DRAWN | F_ON_SCREEN;
            me->weapon = 3;
            me->damage = 3;
        }
    } else if (me->hits > (short)0) {
        anim_run(planty_script, obj);
        object_set_frame(me, me->frame);
        switch (anim_cmd) {
        case 1:
            for (i = 0; i < 6 && at00[i]->flags.in_use; i++) {
                ;
            }
            if (player.x >= obj->range_left && player.x <= obj->range_right && i < 6)
                me->anim_step++;
            object_set_frame(me, &stage_frames[hop_set]);
            break;
        case 7:
            me->flags.shootable = 1;
            goto L1;
            object_set_frame(me, me->frame);
            break;
        case 2:
            me->y -= 7;
            object_set_frame(me, me->frame);
            planty_throw(me, -8, -1, -7);
            planty_throw(me, 7, -4, -5);
            planty_throw(me, 11, 1, -8);
            sound_play(SND_EAGLE_WIND);
            break;
        case 3:
            me->y += 7;
            object_set_frame(me, me->frame);
            break;
        case 4:
            object_face_player(me);
            object_set_frame(me, me->frame);
            for (i = 0; i < 6 && at00[i]->flags.in_use; i++) {
                ;
            }
            if (i < 6) {
                at00[i]->spawn_x = me->x;
                at00[i]->spawn_y = me->y;
                at00[i]->spawn_facing = me->facing.all;
                at00[i]->type = 55;
                at00[i]->flags.in_use = 1;
                at00[i]->state.b.s0 = 1;
            }
            break;
        case 5:
            me->y -= 7;
            object_set_frame(me, me->frame);
            for (n6 = 0; n6 < 6; n6++)
                at00[n6]->state.b.s0 = 0;
            break;
        case 6:
            for (k = 0; k < 6 && at00[k]->flags.in_use; k++) {
                ;
            }
            if (player.x < obj->range_left || player.x > obj->range_right || k >= 6) {
                planty_throw(me, -8, -1, -7);
                planty_throw(me, 7, -4, -5);
                planty_throw(me, 11, 1, -8);
                anim_goto(planty_script, me, 0x8000);
            }
            break;
        }
L1:
        ;
        if (me->flags.shootable)
            object_hurt_player(me);
    } else {
        object_spawn(me, OBJ_EXPLOSION);
        drop_random_item(me);
        for (n3 = 0; n3 < 6; n3++)
            at00[n3]->state.b.s0 = 0;
        FLAGS_LOW(me) &= ~(F_SHOOTABLE | F_DRAWN | F_ON_SCREEN);
    }
}
