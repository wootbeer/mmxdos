/* Glass wall: a glass wall, one hit. */
#include "enemy.h"

extern int scratch;
extern void map_copy_area(int x, int y, int w, int h, int to_x, int to_y, int layer);
extern short spawn_in_view(struct object *spot);

/* a glass wall, one hit */
void enemy_66_glass_wall(struct object *obj)
{
    long v2;
    long v3;

    if (!obj->flags.on_screen) {
        if (spawn_in_view(obj) != 0) {
            scratch = obj->type;
            obj->x = obj->spawn_x;
            obj->left = obj->x & (~15);
            obj->right = obj->left + 15;
            obj->top = (obj->y = (obj->bottom = obj->spawn_y) - 1) + obj->check_top - obj->check_bottom;
            obj->weapon = 1;
            obj->hits = 1;
            obj->steps = 0;
            FLAGS_LOW(obj) |= F_SHOOTABLE | F_ON_SCREEN;
        }
    } else if (obj->hits <= 0) {
        v2 = obj->spawn_y - 1;
        v2 -= obj->check_bottom - obj->check_top;
        v3 = (obj->check_bottom - obj->check_top >> 4) + 1;
        map_copy_area(obj->range_left, obj->check_top, 1, v3, obj->spawn_x, v2, 1);
        map_copy_area(obj->range_left, obj->check_top, 1, v3, obj->spawn_x, v2, 2);
        spawner.x = obj->spawn_x;
        spawner.y = v2;
        spawner.facing.all = 0;
        object_spawn(&spawner, OBJ_GLASS_BREAKING);
        FLAGS(obj) = 0;
        sound_play(SND_BREAK);
    } else if (!map_attr_at(obj->x, obj->y, 1).b.wall)
        FLAGS(obj) = 0;
}
