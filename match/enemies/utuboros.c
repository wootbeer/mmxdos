/* Utuboros.
 * Not here yet, as they don't match: enemy_5A_utuboros. */
#include "enemy.h"

extern int utuboros_trail_y[];          /* where the head was, 56 frames back */
extern char utuboros_trail_facing[], utuboros_trail_dir[];
extern int utuboros_trail_x[];

/* fills the trail its body follows */
void utuboros_trail_start(struct object *obj)
{
    long n3;
    long n;
    long i;

    n = obj->x - obj->speed_x;
    n3 = obj->y - obj->speed_y;
    for (i = 55; i >= 0; i--) {
        utuboros_trail_x[i] = n;
        utuboros_trail_y[i] = n3;
        *((unsigned char *)(utuboros_trail_facing + i)) = obj->facing.all;
        *((unsigned char *)(utuboros_trail_dir + i)) = (unsigned char)obj->dir_x;
        n -= obj->speed_x;
        n3 -= obj->speed_y;
    }
}
