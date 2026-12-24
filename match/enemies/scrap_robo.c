/* Scrap robo: a robot from the scrap (0x50 lets them out).
 * Not here yet, as they don't match: enemy_4E_scrap_robo. */
#include "enemy.h"

extern int press_set;

/* throws the robot's three pieces */
void scrap_robo_burst(struct object *obj)
{
    spawner.x = obj->x;
    spawner.y = obj->y;
    spawner.frame = &stage_frames[press_set + 12];
    spawner.aim_x = -7;
    spawner.aim_y = -7;
    object_spawn(&spawner, 40);
    spawner.frame = &stage_frames[press_set + 13];
    spawner.aim_x = -1;
    spawner.aim_y = -9;
    object_spawn(&spawner, 40);
    spawner.frame = &stage_frames[press_set + 14];
    spawner.aim_x = 6;
    spawner.aim_y = -8;
    object_spawn(&spawner, 40);
    sound_play(89);
}

/* throws the broken robot's three pieces */
void scrap_robo_half_burst(struct object *obj)
{
    spawner.x = obj->x;
    spawner.y = obj->y;
    spawner.frame = &stage_frames[press_set + 18];
    spawner.aim_x = -7;
    spawner.aim_y = -7;
    object_spawn(&spawner, 40);
    spawner.frame = &stage_frames[press_set + 19];
    spawner.aim_x = -1;
    spawner.aim_y = -9;
    object_spawn(&spawner, 40);
    spawner.frame = &stage_frames[press_set + 20];
    spawner.aim_x = 6;
    spawner.aim_y = -8;
    object_spawn(&spawner, 40);
    sound_play(89);
}
