/* Armored armadillo: boss of stage 3.
 * Not here yet, as they don't match: enemy_48_armored_armadillo. */
#include "enemy.h"

extern unsigned short armadillo_armor;  /* Armored Armadillo has his armor (Electric Spark takes it) */
extern struct object player_shots[5];   /* X's three shots */

/* whether one of X's shots is close, to guard against */
short armadillo_shot_near(struct object *obj, long b)
{
    long n;

    if ((!armadillo_armor) || weapon == 6 || (!(b & rand())))
        return 0;
    for (n = 0; n < 3; n++) {
        if (player_shots[n].flags.on_screen && obj->left - 20 <= player_shots[n].right
                && obj->right + 20 >= player_shots[n].left && player_shots[n].bottom >= obj->top
                && player_shots[n].top <= obj->bottom)
            return 1;
    }
    return 0;
}
