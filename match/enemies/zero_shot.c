/* Zero shot: Zero's shot: 20 pixels a frame, hits enemies. */
#include "enemy.h"

extern char data_2888F0[];
extern short hitbox_collide(struct object *a, struct object *b);

/* Zero's shot: 20 pixels a frame, hits enemies */
void enemy_19_zero_shot(struct object *obj)
{
    long i;
    long j;

    push_x = 0;
    push_y = 0;
    if (!obj->flags.on_screen) {
        FLAGS_LOW(obj) |= 0x88;
        obj->x = obj->spawn_x;
        obj->y = obj->spawn_y;
        obj->facing.all = obj->spawn_facing;
        obj->timer = 0;
        obj->steps = 0;
        obj->damage = 2;
        object_set_frame(obj, data_2888F0);
    } else if (!obj->flags.f4) {
        push_x = (signed char) (obj->facing.all | 1);
        if (obj->steps >= 0 && obj->steps <= (short)3) {
            obj->frame = &fx_frames[12 + obj->steps];
            obj->steps++;
        } else {
            obj->frame = &fx_frames[16 + (obj->timer++)];
            if (obj->timer > (short)2)
                obj->timer = 0;
        }
        for (i = 0; i < 20; i++) {
            obj->left += push_x;
            obj->x += push_x;
            obj->right += push_x;
            obj->boxes[0] += push_x;
            obj->boxes[1] += push_x;
            for (j = 0; j < enemy_count; j++) {
                if (enemies[j].flags.f1 && enemies[j].hits > 0
                        && hitbox_collide(obj, &enemies[j]) != 0) {
                    enemies[j].flags.f9 = 1;
                    object_spawn(obj, 8);
                    if (!enemies[j].flags.f8)
                        enemies[j].hits -= obj->damage;
                    obj->flags.f4 = 1;
                    obj->steps = 0;
                    i = 20;
                    break;
                }
            }
        }
    } else if (obj->steps < (short)4) {
        obj->frame = &fx_frames[12 + (obj->steps >> 1)];
        obj->steps++;
    } else {
        FLAGS_LOW(obj) &= 0x27;
    }
}
