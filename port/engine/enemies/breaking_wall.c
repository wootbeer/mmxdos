/* Made by tools/port_enemies.py from match/enemies/breaking_wall.c: not to be edited. */
/* A wall of stage 5 that takes 32 hits, then blows up column by column. */
#include "enemy.h"

extern int scratch;
extern void map_copy_area();
extern short spawn_in_view(struct object *spot);
#include "breaking_wall.h"

/* NOT YET MATCHING: 3 of 108 instructions differ. */
void enemy_65_breaking_wall(struct object *obj)
{
    long to_y;
    int height;

    if (!obj->flags.on_screen) {
        if (0 != spawn_in_view(obj)) {
            scratch = obj->type;
            obj->right = (obj->left = (obj->x = obj->spawn_x) & (~15)) + 15;
            obj->top = (obj->bottom = obj->spawn_y) - 1 + obj->check_top - obj->check_bottom;
            obj->y = obj->top + obj->bottom >> 1;
            obj->weapon = 3;
            obj->hits = 32;
            obj->steps = 0;
            FLAGS_LOW(obj) |= F_SHOOTABLE | F_ON_SCREEN;
        }
    } else if ((short)0 >= obj->hits) {
        if (obj->flags.shootable) {
            height = (obj->check_bottom - obj->check_top >> 4) + 1;
            map_copy_area(32 + obj->spawn_x, obj->top, 1, height, obj->spawn_x, obj->top, (short)1);
            obj->flags.shootable = 0;
        }
        if (obj->range_left <= obj->range_right) {
            if (obj->steps < (short)2) {
                spawner.x = (rand() & 7) - 4 + obj->spawn_x;
                spawner.y = obj->y + ((rand() & 0x1F) - 16);
                object_spawn(&spawner, OBJ_EXPLOSION);
            } else {
                to_y = obj->spawn_y - 1;
                height = obj->check_bottom - obj->check_top;
                to_y -= height;
                height = (height >> 4) + 1;
                map_copy_area(obj->range_left, obj->check_top, (short)1, height, obj->spawn_x, to_y,
                        (short)2);
                obj->spawn_x += 16;
                obj->range_left += 16;
            }
            obj->steps++;
            if ((short)2 < obj->steps)
                obj->steps = 0;
        } else {
            FLAGS(obj) = 0;
        }
    }
}
