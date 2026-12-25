/* Made by tools/port_enemies.py from match/enemies/falling_rocks.c: not to be edited. */
/* Falling rocks: blocks that come down from the ceiling here and there, till G_SEEN is set. */
#include "enemy.h"

extern int probe_w;                     /* layer_render's probe: w, then dx at 29F230, h 29F25C, dy 29F234 */
extern int type_slots[];                /* objects in a group, by type */
extern int rubble_set;                  /* the stage's first rubble frame (in stage_frames) */
extern int shake;                       /* the screen shakes this many frames */
extern int game_flags;                  /* G_ in names.h */
extern int probe_dx, camera_x;
extern unsigned char frame_count;
extern unsigned short land_hit;
extern void rubble_throw(int x, int y);
extern unsigned short layer_render(struct object *obj, int layer, int flags);
extern short hitbox_collide(struct object *a, struct object *b);
extern short object_hurt_player(struct object *obj);
#include "falling_rocks.h"

/* a rock's state */
#define loose         s0                /* shakes in the ceiling, before it falls */
#define bounced       s1                /* has met the floor once */

/* up to eight rocks: each shakes loose, falls, bounces once, then stays as a block of the map; it breaks on
 * what it hits (not hurting an X with the helmet) or when shot */
void enemy_72_falling_rocks(struct object *obj)
{
    unsigned x;
    long i, made, hit, n, frame, y;
    struct object *rocks[8];

    for (i = 0; i < 8; i++)
        rocks[i] = &obj[i];
    probe_dx = -16;
    probe_w = 16;
    if (game_flags & G_SEEN) {
        for (i = 0; i < type_slots[obj->type]; i++) {
            FLAGS(&obj[i]) = 0;
            obj[i].state.all = 0;
        }
        return;
    }
    made = 0;
    for (n = 0; n < 8; n++) {
        if (rocks[n]->flags.drawn && rocks[n]->hits <= (short)0) {
            rubble_throw(rocks[n]->x, rocks[n]->y);
            FLAGS_LOW(rocks[n]) &= ~(F_SHOOTABLE | F_DRAWN);
            rocks[n]->state.all = 0;
        } else if (rocks[n]->flags.drawn && rocks[n]->state.b.loose) {
            frame = rocks[n]->steps >> 1;
            frame += rubble_set + 4;
            object_set_frame(rocks[n], &stage_frames[frame]);
            if (++rocks[n]->steps > (short)5) {
                rocks[n]->state.b.loose = 0;
                rocks[n]->steps = 0;
            }
        } else if (rocks[n]->flags.drawn) {
            land_hit = (unsigned short)layer_render(rocks[n], 1, 1);
            rocks[n]->y += push_y;
            if (rocks[n]->speed_y < 4)
                object_set_frame(rocks[n], &stage_frames[rubble_set + 6]);
            else if (rocks[n]->speed_y < 7)
                object_set_frame(rocks[n], &stage_frames[rubble_set + 7]);
            else if (rocks[n]->speed_y < 10)
                object_set_frame(rocks[n], &stage_frames[rubble_set + 8]);
            else
                object_set_frame(rocks[n], &stage_frames[rubble_set + 9]);
            if ((unsigned short)(land_hit & MET_FLOOR)) {
                if (rocks[n]->state.b.bounced) {
                    FLAGS_LOW(rocks[n]) &= ~(F_SHOOTABLE | F_DRAWN);
                    rocks[n]->state.all = 0;
                    hit = (unsigned short)map_get_block(obj->spawn_x, obj->spawn_y - 8, 1);
                    map_set_block(rocks[n]->x, rocks[n]->y, 1, (unsigned short)hit);
                } else {
                    rocks[n]->state.b.bounced = 1;
                    rocks[n]->speed_y = -4;
                }
            }
            if (rocks[n]->top > camera_y + 200) {
                FLAGS_LOW(rocks[n]) &= ~(F_SHOOTABLE | F_DRAWN);
                rocks[n]->state.all = 0;
            }
        } else if (!made & !(unsigned char)(frame_count & 3)) {
            x = rand() % (obj->range_right - obj->range_left);
            x = (~15 & x) + obj->range_left;
            x += 8;
            if ((int)x >= camera_x - view_left && (int)x <= camera_x + view_right + 0x13F
                    && !(unsigned char)(map_attr_at(x, obj->check_top, 1).all & (A_WALL | A_FLOOR))) {
                for (y = obj->check_top; y > obj->spawn_y; y -= 16) {
                    if ((unsigned char)(map_attr_at(x, y, 1).all & (A_WALL | A_CEILING)))
                        break;
                }
                rocks[n]->type = obj->type;
                FLAGS_LOW(rocks[n]) |= F_SHOOTABLE | F_DRAWN;
                rocks[n]->state.b.bounced = 0;
                rocks[n]->state.b.loose = 1;
                rocks[n]->weapon = 1;
                rocks[n]->hits = 1;
                rocks[n]->damage = 1;
                rocks[n]->x = x;
                rocks[n]->y = y + 16;
                rocks[n]->facing.all = RIGHT;
                rocks[n]->speed_x = 0;
                rocks[n]->speed_y = 6;
                object_set_frame(rocks[n], &stage_frames[rubble_set + 4]);
                rocks[n]->steps = 0;
                shake = 16;
                sound_play(SND_ROCKS);
            }
            made = 1;                   /* one try a frame */
        }
        if (rocks[n]->flags.drawn) {
            hit = 0;
            for (i = 0; i < enemy_count; i++) {
                if (enemies[i].flags.shootable && enemies[i].type != obj->type
                        && hitbox_collide(&enemies[i], rocks[n]) != 0) {
                    hit = 1;
                    break;
                }
            }
            if (hit || hitbox_collide(&player, rocks[n]) != 0) {
                if (!upgrades.helmet)
                    object_hurt_player(rocks[n]);
                rubble_throw(rocks[n]->x, rocks[n]->y);
                FLAGS_LOW(rocks[n]) &= ~(F_SHOOTABLE | F_DRAWN);
                rocks[n]->state.all = 0;
            }
        }
    }
}
