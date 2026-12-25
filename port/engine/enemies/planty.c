/* Made by tools/port_enemies.py from match/enemies/planty.c: not to be edited. */
/* Planty: a bush that hides something with feet. With X in its range it jumps out of the ground, its
 * leaves flying, and throws its seeds (0x37, they crawl), up to six at a time. It can't be hit before
 * that. */
#include "enemy.h"

extern unsigned short anim_cmd;         /* the command of the script's step anim_run has come to */
extern struct { unsigned short set, band; } type_bands[]; /* per type: its palette set and its band */
extern char planty_script[];
extern int hop_set, scratch;
extern void drop_random_item(struct object *obj);
extern void anim_run(struct anim_step *script, struct object *obj);
extern void planty_throw(struct object *obj, long dx, long dy, long speed_y);
extern int object_face_player();
extern void anim_goto(struct anim_step *script, struct object *obj, unsigned short label);
extern short object_hurt_player(struct object *obj);
extern void palette_set_band(int set, int band, int unused);
extern void object_reset(struct object *obj, struct object *spot, int type, struct frame *frame, int hits);
extern short spawn_in_view(struct object *spot);
extern short object_despawn_off(struct object *obj, struct object *group);
#include "planty.h"

/* a seed's state */
#define carried       s0                /* it stays over the Planty, till that hops */

/* a leaf flies up from the bush, at an offset; it sways down */
void planty_throw(struct object *obj, long dx, long dy, long speed_y)
{
    obj->x += dx;
    obj->y += dy;
    obj->aim_y = speed_y;
    object_spawn(obj, OBJ_PLANTY_SEEDLING);
    obj->x -= dx;
    obj->y -= dy;
}

void enemy_36_planty(struct object *obj)
{
    struct object *me;
    struct object *seeds[6];
    struct object *seed;
    long n;
    long i;
    long j;
    long k;

    me = obj;
    for (seed = &obj[1], i = 0; i < 6; i++, seed++)
        seeds[i] = seed;
    if (object_despawn_off(me, NOTHING) != 0) {
        *((unsigned char *)(((char *)(&me->flags)) + 1)) = 0;
        FLAGS_LOW(me) &= F_IN_USE;
        me->state.all = 0;
    } else if (!me->flags.on_screen) {
        if (spawn_in_view(obj) != 0) {
            scratch = obj->type;
            palette_set_band(type_bands[scratch].set, type_bands[scratch].band, 3);
            object_reset(me, obj, 54, &stage_frames[hop_set], 2);
            FLAGS_LOW(me) |= F_DRAWN | F_ON_SCREEN;
            me->weapon = 3;
            me->damage = 3;
        }
    } else if (me->hits > (short)0) {
        anim_run(planty_script, obj);
        object_set_frame(me, HOST(me->frame));
        switch (anim_cmd) {
        case 1:                         /* hides, till X is in its range and it has a seed left */
            for (i = 0; i < 6 && seeds[i]->flags.in_use; i++) {
                ;
            }
            if (player.x >= obj->range_left && player.x <= obj->range_right && i < 6)
                me->anim_step++;
            object_set_frame(me, &stage_frames[hop_set]);
            break;
        case 7:                         /* can be hit from now on */
            me->flags.shootable = 1;
            goto touch;
            object_set_frame(me, HOST(me->frame));
            break;
        case 2:                         /* jumps out */
            me->y -= 7;
            object_set_frame(me, HOST(me->frame));
            planty_throw(me, -8, -1, -7);
            planty_throw(me, 7, -4, -5);
            planty_throw(me, 11, 1, -8);
            sound_play(SND_EAGLE_WIND);
            break;
        case 3:                         /* lands */
            me->y += 7;
            object_set_frame(me, HOST(me->frame));
            break;
        case 4:                         /* turns to X, holds up a seed */
            object_face_player(me);
            object_set_frame(me, HOST(me->frame));
            for (i = 0; i < 6 && seeds[i]->flags.in_use; i++) {
                ;
            }
            if (i < 6) {
                seeds[i]->spawn_x = me->x;
                seeds[i]->spawn_y = me->y;
                seeds[i]->spawn_facing = me->facing.all;
                seeds[i]->type = 55;
                seeds[i]->flags.in_use = 1;
                seeds[i]->state.b.carried = 1;
            }
            break;
        case 5:                         /* hops: the seed goes */
            me->y -= 7;
            object_set_frame(me, HOST(me->frame));
            for (j = 0; j < 6; j++)
                seeds[j]->state.b.carried = 0;
            break;
        case 6:                         /* hides again if X is gone or its seeds are all out */
            for (k = 0; k < 6 && seeds[k]->flags.in_use; k++) {
                ;
            }
            if (player.x < obj->range_left || player.x > obj->range_right || k >= 6) {
                planty_throw(me, -8, -1, -7);
                planty_throw(me, 7, -4, -5);
                planty_throw(me, 11, 1, -8);
                anim_goto(planty_script, me, 0x8000); /* hides */
            }
            break;
        }
touch:
        ;
        if (me->flags.shootable)
            object_hurt_player(me);
    } else {
        object_spawn(me, OBJ_EXPLOSION);
        drop_random_item(me);
        for (n = 0; n < 6; n++)
            seeds[n]->state.b.carried = 0;
        FLAGS_LOW(me) &= ~(F_SHOOTABLE | F_DRAWN | F_ON_SCREEN);
    }
}
