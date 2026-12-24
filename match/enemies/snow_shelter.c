/* Snow shelter: an igloo; breaks into pieces.
 * Not here yet, as they don't match: enemy_62_snow_shelter. */
#include "enemy.h"


/* throws a piece: speed x, y, frame */
void shelter_piece(int dx, int dy, struct frame *frame)
{
    spawner.frame = frame;
    spawner.aim_x = dx;
    spawner.aim_y = dy;
    object_spawn(&spawner, 40);
}
