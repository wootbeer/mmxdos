/* Made by tools/port_enemies.py from match/enemies/breaking_floor.c: not to be edited. */
/* Breaking floor: once X stands on it a stretch of the highway, two blocks wide, puffs at its edges,
 * crumbles, then falls as three pieces, leaving a hole in the map. */
#include "enemy.h"

extern int probe_w;                     /* layer_render's probe: w, then dx at 29F230, h 29F25C, dy 29F234 */
extern int effect_set;                  /* the stage's first effect frame */
extern unsigned short break_blocks[12]; /* 12: the blocks a breaking floor puffs and crumbles at */
extern int scratch, probe_dx, probe_h, probe_dy;
extern unsigned short layer_render(struct object *obj, int layer, int flags);
extern void palette_set_band(int set, int band, int unused);
extern struct { unsigned short set, band; } type_bands[]; /* per type: its palette set and its band */
extern struct { unsigned short from; unsigned short to; unsigned short next; } break_edges_left[14];
extern struct { unsigned short from; unsigned short to; unsigned short next; } break_edges_right[16];
#include "breaking_floor.h"

/* By its timer: 0 smoke at the blocks along both edges, two steps; 24 debris from them; 36 the hole, its
 * edges made good, and the pieces drawn; from then on they fall till they are under the screen.
 * x, x2, y, y4, block, top3, top4, i4 and i5 serve one step after another.
 * NOT YET MATCHING: 50 of 519 instructions differ, 34 of them only in a local's stack slot. */
void enemy_0D_breaking_floor(struct object *obj)
{
    long right_top;
    long edge;
    long n;
    int x;
    int y;
    unsigned short block;
    int x2;
    int left_i;
    int edge_x;
    int edge_top;
    unsigned short edge_block;
    int right_y;
    int right_x;
    int i4;
    unsigned short left_block;
    struct object *pieces[3];
    int crumble_y;
    int left;
    int top3;
    int y4;
    long hole_x;
    long i5;
    long top4;
    int crumble_top;
    int right_i;

    probe_w = 4;
    probe_dx = -16;
    probe_h = 3;
    probe_dy = -3;
    push_x = 0;
    push_y = 0;
    for (n = 0; n < 3; n++)
        pieces[n] = &obj[n];
    if (!obj->flags.on_screen) {
        if (player.x >= obj->range_left && player.x <= obj->range_right && player.y < obj->spawn_y
                && (!((unsigned char)(player.status.all & X_OFF_GROUND)))) {
            scratch = obj->type;
            palette_set_band(type_bands[scratch].set, type_bands[scratch].band, 3);
            pieces[0]->hits = 0;
            pieces[0]->count = 0;
            pieces[0]->x = obj->spawn_x - 8;
            pieces[0]->y = obj->spawn_y;
            pieces[0]->facing.all = 0;
            pieces[0]->timer = 0;
            pieces[0]->steps = 0;
            pieces[0]->state.all = 0;
            object_set_frame(pieces[0], &stage_frames[effect_set + 26]);
            pieces[1]->hits = 0;
            pieces[1]->count = 0;
            pieces[1]->x = obj->spawn_x + 8;
            pieces[1]->y = obj->spawn_y;
            pieces[1]->facing.all = 0;
            pieces[1]->timer = 0;
            pieces[1]->state.all = 0;
            FLAGS(pieces[1]) = 0;
            object_set_frame(pieces[1], &stage_frames[effect_set + 27]);
            pieces[2]->hits = 0;
            pieces[2]->count = 0;
            pieces[2]->x = obj->spawn_x + 32;
            pieces[2]->y = obj->spawn_y;
            pieces[2]->facing.all = 0x80;
            pieces[2]->timer = 0;
            pieces[2]->state.all = 0;
            FLAGS(pieces[2]) = 0;
            object_set_frame(pieces[2], &stage_frames[effect_set + 26]);
            obj->flags.on_screen = 1;
            sound_play(SND_FLOOR_BREAKS);
        }
        return;
    }
    if (pieces[0]->timer == (short)0) {
        x = obj->spawn_x - (pieces[0]->steps << 4);
        top3 = obj->spawn_y + (pieces[0]->steps << 4);
        for (y = top3; y < top3 + 64; y += 32) {
            left_block = map_get_block(x, y, 1);
            for (left_i = 0; left_i < (sizeof(break_blocks)) / (sizeof(break_blocks[0])); left_i++) {
                if (break_blocks[left_i] == left_block)
                    break;
            }
            if (left_i < 12) {
                spawner.x = x;
                spawner.y = y;
                spawner.aim_x = 0;
                spawner.aim_y = 0;
                object_spawn(&spawner, OBJ_SMOKE);
            }
        }
        x2 = obj->spawn_x + 32 + (pieces[0]->steps << 4);
        top4 = obj->spawn_y + (pieces[0]->steps << 4);
        for (right_y = top4; right_y < top4 + 64; right_y += 32) {
            block = map_get_block(x2, right_y, 1);
            for (right_i = 0; right_i < (sizeof(break_blocks)) / (sizeof(break_blocks[0])); right_i++) {
                if (break_blocks[right_i] == block)
                    break;
            }
            if (right_i < 12) {
                spawner.x = x2;
                spawner.y = right_y;
                spawner.aim_x = 0;
                spawner.aim_y = 0;
                object_spawn(&spawner, OBJ_SMOKE);
            }
        }
        pieces[0]->steps++;
        if (pieces[0]->steps > (short)1) {
            pieces[0]->timer++;
            pieces[0]->steps = 0;
        }
    } else if (pieces[0]->timer < (short)24)
        pieces[0]->timer++;
    else if (pieces[0]->timer == (short)24) {
        x2 = obj->spawn_x - (pieces[0]->steps << 4);
        crumble_top = obj->spawn_y + (pieces[0]->steps << 4);
        for (y = crumble_top; y < crumble_top + 64; y += 16) {
            block = map_get_block(x2, y, 1);
            for (i4 = 0; i4 < (sizeof(break_blocks)) / (sizeof(break_blocks[0])); i4++) {
                if (break_blocks[i4] == block)
                    break;
            }
            if (i4 < 12) {
                spawner.x = x2 + 16;
                spawner.y = y;
                spawner.aim_x = 0;
                spawner.aim_y = 0;
                object_spawn(&spawner, OBJ_SMOKE);
                spawner.x = x2 + 16;
                spawner.y = y;
                spawner.aim_x = rand() % 15 - 7;
                spawner.aim_y = -5;
                KEEP(spawner.frame, (&stage_frames[effect_set + 19 + rand() % 2]) + 1);
                object_spawn(&spawner, OBJ_DEBRIS);
            }
        }
        right_x = obj->spawn_x + 32 + (pieces[0]->steps << 4);
        right_top = obj->spawn_y + (pieces[0]->steps << 4);
        for (crumble_y = right_top; crumble_y < right_top + 64; crumble_y += 32) {
            block = map_get_block(right_x, crumble_y, 1);
            for (i4 = 0; i4 < (sizeof(break_blocks)) / (sizeof(break_blocks[0])); i4++) {
                if (break_blocks[i4] == block)
                    break;
            }
            if (i4 < 12) {
                spawner.x = right_x - 16;
                spawner.y = crumble_y;
                spawner.aim_x = 0;
                spawner.aim_y = 0;
                object_spawn(&spawner, OBJ_SMOKE);
                spawner.x = right_x - 16;
                spawner.y = crumble_y;
                spawner.aim_x = rand() % 15 - 7;
                spawner.aim_y = -5;
                KEEP(spawner.frame, (&stage_frames[effect_set + 19 + rand() % 2]) + 1);
                object_spawn(&spawner, OBJ_DEBRIS);
            }
        }
        pieces[0]->steps++;
        if (pieces[0]->steps > (short)1) {
            pieces[0]->timer++;
            pieces[0]->steps = 0;
        }
    } else if (pieces[0]->timer < (short)36)
        pieces[0]->timer++;
    else if (pieces[0]->timer == (short)36) {
        left = obj->spawn_x;
        top3 = obj->spawn_y - 16;
        for (y4 = top3; y4 < top3 + 64; y4 += 16) {
            for (hole_x = left; hole_x < left + 32; hole_x += 16)
                map_set_block(hole_x, y4, 1, 0);
        }
        edge_x = obj->spawn_x - 16;
        top4 = obj->spawn_y - 16;
        for (y = top4; y < top4 + 64; y += 16) {
            edge_block = map_get_block(edge_x, y, 1);
            for (i5 = 0; i5 < (sizeof(break_edges_left)) / (sizeof(break_edges_left[0])); i5++) {
                if (break_edges_left[i5].from == edge_block) {
                    map_set_block(edge_x, y, 1, break_edges_left[i5].to);
                    map_set_block(edge_x + 16, y, 1, break_edges_left[i5].next);
                    break;
                }
            }
        }
        x = obj->spawn_x + 32;
        edge_top = obj->spawn_y - 16;
        for (y4 = edge_top; y4 < edge_top + 64; y4 += 16) {
            block = map_get_block(x, y4, 1);
            for (edge = 0; edge < (sizeof(break_edges_right)) / (sizeof(break_edges_right[0])); edge++) {
                if (break_edges_right[edge].from == block) {
                    map_set_block(x, y4, 1, break_edges_right[edge].to);
                    map_set_block(x - 16, y4, 1, break_edges_right[edge].next);
                    break;
                }
            }
        }
        for (i4 = 0; i4 < 3; i4++)
            pieces[i4]->flags.drawn = 1;
        pieces[0]->timer++;
    } else {
        layer_render(pieces[1], 1, 3);
        for (i5 = 0; i5 < 3; i5++) {
            pieces[i5]->y += push_y;
            object_set_frame(pieces[i5], HOST(pieces[i5]->frame));
        }
        if (camera_y + 200 < pieces[0]->top) {
            for (i5 = 0; i5 < 3; i5++) {
                pieces[i5]->state.all = 0;
                FLAGS(pieces[i5]) = 0;
            }
        }
    }
}
