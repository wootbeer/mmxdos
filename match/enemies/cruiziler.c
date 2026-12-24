/* Cruiziler.
 * Not here yet, as they don't match: enemy_59_cruiziler. */
#include "enemy.h"


/* an explosion at x, y */
void cruiziler_burst(int x, int y)
{
    spawner.x = x;
    spawner.y = y;
    spawner.facing.b.left = 0;
    object_spawn(&spawner, 0);
}
