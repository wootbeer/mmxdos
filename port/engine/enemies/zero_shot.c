/* Made by tools/port_enemies.py from match/enemies/zero_shot.c: not to be edited. */
/* Zero shot: Zero's shot, in the intro: 20 pixels a frame, a pixel at a time; it stops at the first enemy. */
#include "enemy.h"

extern char fx_frame_16[];
extern short hitbox_collide(struct object *a, struct object *b);
#include "zero_shot.h"

/* Zero's shot: 20 pixels a frame, hits enemies */
void enemy_19_zero_shot(struct object *obj)
{
    long i;
    long j;

    push_x = 0;
    push_y = 0;
    if (!obj->flags.on_screen) {
        FLAGS_LOW(obj) |= F_DRAWN | F_ON_SCREEN;
        obj->x = obj->spawn_x;
        obj->y = obj->spawn_y;
        obj->facing.all = obj->spawn_facing;
        obj->timer = 0;
        obj->steps = 0;
        obj->damage = 2;
        object_set_frame(obj, fx_frame_16);
    } else if (!obj->flags.spent) {
        push_x = (signed char) (obj->facing.all | 1);
        if (obj->steps >= 0 && obj->steps <= (short)3) {
            KEEP(obj->frame, &fx_frames[12 + obj->steps]);
            obj->steps++;
        } else {
            KEEP(obj->frame, &fx_frames[16 + (obj->timer++)]);
            if (obj->timer > (short)2)
                obj->timer = 0;
        }
        for (i = 0; i < 20; i++) {
            obj->left += push_x;
            obj->x += push_x;
            obj->right += push_x;
            obj->points[0] += push_x;
            obj->points[1] += push_x;
            for (j = 0; j < enemy_count; j++) {
                if (enemies[j].flags.shootable && enemies[j].hits > 0
                        && hitbox_collide(obj, &enemies[j]) != 0) {
                    enemies[j].flags.pushed = 1;
                    object_spawn(obj, OBJ_SHOT_STOPPED);
                    if (!enemies[j].flags.shielded)
                        enemies[j].hits -= obj->damage;
                    obj->flags.spent = 1;
                    obj->steps = 0;
                    i = 20;
                    break;
                }
            }
        }
    } else if (obj->steps < (short)4) {
        KEEP(obj->frame, &fx_frames[12 + (obj->steps >> 1)]);
        obj->steps++;
    } else {
        FLAGS_LOW(obj) &= ~(F_DRAWN | F_SPENT | F_IN_USE | F_ON_SCREEN);
    }
}
