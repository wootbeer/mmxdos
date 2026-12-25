/* Made by tools/port_enemies.py from match/enemies/eagle_wind.c: not to be edited. */
/* Eagle wind: the wind from Storm Eagle's wings: pushes X. */
#include "enemy.h"

extern int egg_set, camera_x;
extern short sprite_list_2(int camera_x, int camera_y, struct object *obj, struct frame *frame);
#include "eagle_wind.h"

/* a stream that grows to 11 pieces, then moves on; harder on X when he is in it than above it */
void enemy_6C_eagle_wind(struct object *obj)
{
    long i;
    long first;                         /* of the three frames now: near end, middle, far end */

    if (!obj->flags.on_screen) {
        FLAGS_LOW(obj) |= F_DRAWN | F_IN_USE | F_ON_SCREEN;
        obj->timer = 0;
        obj->steps = 0;
        sound_play((short)99);
    }
    if (obj->flags.on_screen && (obj->x >= camera_x - view_left && obj->facing.b.left || obj->x <= camera_x + view_right + 0x13F
            && (!obj->facing.b.left))) {
        first = 3 * (obj->timer >> 1);
        obj->timer++;
        if (obj->timer > (short)7)
            obj->timer = 0;
        spawner.x = obj->x;
        spawner.y = obj->y;
        spawner.facing.all = obj->facing.all;
        object_set_frame(&spawner, &stage_frames[egg_set + 21 + first]);
        if (!(frame_parity & 1))
            sprite_list_2(camera_x, camera_y, &spawner, HOST(spawner.frame));
        for (i = 0; i < obj->steps; i++) {
            object_set_frame(&spawner, &stage_frames[egg_set + 21 + (first + 1)]);
            if (!player.state.x.pulled) {
                if (player.x >= spawner.left) {
                    if (player.x <= spawner.right) {
                        if (player.y >= spawner.top) {
                            player.speed_x += (obj->facing.b.left) ? (-3) : (3);
                            player.state.x.pulled = 1;
                        } else {
                            player.speed_x += (obj->facing.b.left) ? (-1) : (1);
                            player.state.x.pulled = 1;
                        }
                    }
                }
            }
            if (!(frame_parity & 1))
                sprite_list_2(camera_x, camera_y, &spawner, HOST(spawner.frame));
            spawner.x += (obj->facing.b.left) ? (-16) : (16);
        }
        spawner.x -= (obj->facing.b.left) ? (-16) : (16);
        object_set_frame(&spawner, &stage_frames[egg_set + 21 + (first + 2)]);
        if (!(frame_parity & 1))
            sprite_list_2(camera_x, camera_y, &spawner, HOST(spawner.frame));
        if (obj->steps > (short)10)
            obj->x += (obj->facing.b.left) ? (-10) : (10);
        else if (!((unsigned short)(0x3 & ((unsigned short)obj->timer))))
            obj->steps++;
    } else if (obj->flags.on_screen)
        FLAGS(obj) = 0;
}
