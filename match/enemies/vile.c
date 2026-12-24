/* Vile: the fight with Vile: first in his ride armor, then on foot.
 * Not here yet, as they don't match: enemy_76_vile. */
#include "enemy.h"

extern int vile_sample, net_set;

/* the charging sound, on and on */
void vile_sound_next(int sample)
{
    if (sound_effects_on && vile_sample < 8)
        sound_replay(sample, 21, vile_sound_next);
    else
        vile_sample = 8;
}

/* throws a piece: speed x, y, frame */
void vile_piece(int dx, int dy, struct frame *frame)
{
    spawner.frame = frame;
    spawner.aim_x = dx;
    spawner.aim_y = dy;
    object_spawn(&spawner, 40);
}

/* what holds X, from where he is */
void vile_net(int dx, int dy)
{
    spawner.frame = &stage_frames[net_set + 12];
    spawner.x = player.x;
    spawner.y = player.y;
    spawner.aim_x = dx;
    spawner.aim_y = dy;
    object_spawn(&spawner, 94);
}
