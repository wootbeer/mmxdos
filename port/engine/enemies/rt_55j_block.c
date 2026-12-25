/* Made by tools/port_enemies.py from match/enemies/rt_55j_block.c: not to be edited. */
/* RT-55J's blocks: the blocks that fall with RT-55J: bounce once, then are the map's. */
#include "enemy.h"

extern int probe_w;                     /* layer_render's probe: w, then dx at 29F230, h 29F25C, dy 29F234 */
extern int shake;                       /* the screen shakes this many frames */
extern unsigned short land_hit;
extern unsigned short layer_render(struct object *obj, int layer, int flags);
extern void map_copy_area(int x, int y, int w, int h, int to_x, int to_y, int layer);
#include "rt_55j_block.h"

/* its state */
#define bounced         s0              /* it has landed once */

/* the blocks that fall with RT-55J: bounce once, then are the map's */
void enemy_4A_rt_55j_block(struct object *obj)
{
    if (obj->flags.on_screen) {
        probe_w = 12;
        land_hit = layer_render(obj, 1, 1);
        obj->y += push_y;
        object_set_frame(obj, HOST(obj->frame));
        if (AS_INT((*(unsigned char *)&land_hit)) & MET_FLOOR) {
            if (obj->state.b.bounced) {
                FLAGS_LOW(obj) &= ~(F_DRAWN | F_ON_SCREEN);
                map_copy_area(obj->range_left, obj->check_top, 2, 2, obj->x, obj->y, 1);
            } else {
                obj->state.b.bounced = 1;
                obj->speed_y = -5;
                shake = 16;
                sound_play(SND_ROCKS);
            }
        }
    }
}
