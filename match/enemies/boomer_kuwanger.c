/* Boomer kuwanger: boss of stage 6.
 * Not here yet, as they don't match: object_face_player, enemy_4C_boomer_kuwanger. */
#include "enemy.h"


/* whether its middle is in a box (never called) */
long slide_cannon_in_box(struct object *obj, struct object *box)
{
    if (obj->x >= box->boxes[0] && obj->x <= box->boxes[1] && obj->y >= box->boxes[2]
            && obj->y <= box->boxes[3])
        return 1;
    return 0;
}
