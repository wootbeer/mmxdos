/* Made by tools/port_enemies.py from match/enemies/sub_tank.c: not to be edited. */
/* Sub-Tank: a tank for spare energy, one a stage. X touches it to have it; the Boomerang Cutter
 * brings it to him. */
#include "enemy.h"

extern int tanks_got;                   /* sub tanks, a bit each */
extern int bit_masks[];                 /* 1, 2, 4... */
extern int stores[];                    /* energy stores, up to 0xE each */
extern struct object player_shots[5];   /* X's three shots */
extern int etank_set, stores_count, scratch;
extern short hitbox_collide(struct object *a, struct object *b);
extern void object_reset(struct object *obj, struct object *spot, int type, struct frame *frame, int hits);
extern short spawn_in_view(struct object *spot);
extern short object_despawn_off(struct object *obj, struct object *group);
#include "sub_tank.h"

/* gone for good once X has this stage's */
void enemy_64_sub_tank(struct object *obj)
{
    long i;
    struct object *me;

    me = obj;
    if (object_despawn_off(me, me) != 0) {
        FLAGS(me) = 0;
        me->flags.in_use = 1;
    } else if (!me->flags.on_screen) {
        if ((!(tanks_got & bit_masks[stage])) && spawn_in_view(me) != 0) {
            scratch = me->type;
            object_reset(me, me, 0x64, &stage_frames[etank_set], 0);
            FLAGS_LOW(me) |= F_DRAWN | F_ON_SCREEN;
            me->steps = 0;
        }
    } else {
        object_set_frame(me, &stage_frames[(me->steps >> 2) + etank_set]);
        me->steps++;
        *(((unsigned char *)(&me->steps)) + 1) = 0;
        *((unsigned char *)(&me->steps)) &= 7;
        if (hitbox_collide(&player, me) != 0) {
            FLAGS(me) = 0;
            tanks_got |= bit_masks[stage];
            stores[stores_count] = 0;
            stores_count++;
            sound_play(SND_TANK_FOUND);
        } else if (weapon == BOOMERANG_CUTTER) {
            for (i = 0; i < 3; i++) {
                if (player_shots[i].flags.on_screen && hitbox_collide(&player_shots[i], me) != 0) {
                    me->x = player_shots[i].x;
                    me->y = player_shots[i].y;
                    object_set_frame(me, HOST(me->frame));
                    return;
                }
            }
        }
    }
}
