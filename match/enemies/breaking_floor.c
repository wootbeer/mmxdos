/* Breaking floor. */
#include "enemy.h"

extern int probe_w;                     /* layer_render's probe: w, then dx at 29F230, h 29F25C, dy 29F234 */
extern int effect_set;                  /* the stage's first effect frame */
extern unsigned short break_blocks[12]; /* 12: the blocks a breaking floor puffs and crumbles at */
extern int scratch, probe_dx, probe_h, probe_dy;
extern unsigned short layer_render(struct object *obj, int layer, int flags);
extern void palette_set_band(int band, int count, int set);
extern struct { unsigned short first; unsigned short count; } type_bands[];
extern struct { unsigned short from; unsigned short to; unsigned short next; } break_edges_left[14];
extern struct { unsigned short from; unsigned short to; unsigned short next; } break_edges_right[16];

/* NOT YET MATCHING: 50 of 519 instructions differ, 34 of them only in a local's stack slot. */
void enemy_0D_breaking_floor(struct object *obj)
{
    long top;
    long i;
    long i2;
    int x;
    int y;
    unsigned short block;
    int x2;
    int i3;
    int x3;
    int top2;
    unsigned short block2;
    int y2;
    int x4;
    int i4;
    unsigned short block3;
    struct object *part[3];
    int y3;
    int left;
    int top3;
    int y4;
    long x5;
    long i5;
    long top4;
    int top5;
    int i6;

    probe_w = 4;
    probe_dx = -16;
    probe_h = 3;
    probe_dy = -3;
    push_x = 0;
    push_y = 0;
    for (i2 = 0; i2 < 3; i2++)
        part[i2] = &obj[i2];
    if (!obj->flags.on_screen) {
        if (player.x >= obj->range_left && player.x <= obj->range_right && player.y < obj->spawn_y
                && (!((unsigned char)(player.status.all & X_OFF_GROUND)))) {
            scratch = obj->type;
            palette_set_band(type_bands[scratch].first, type_bands[scratch].count, 3);
            part[0]->hits = 0;
            part[0]->count = 0;
            part[0]->x = obj->spawn_x - 8;
            part[0]->y = obj->spawn_y;
            part[0]->facing.all = 0;
            part[0]->timer = 0;
            part[0]->steps = 0;
            part[0]->state.all = 0;
            object_set_frame(part[0], &stage_frames[effect_set + 26]);
            part[1]->hits = 0;
            part[1]->count = 0;
            part[1]->x = obj->spawn_x + 8;
            part[1]->y = obj->spawn_y;
            part[1]->facing.all = 0;
            part[1]->timer = 0;
            part[1]->state.all = 0;
            FLAGS(part[1]) = 0;
            object_set_frame(part[1], &stage_frames[effect_set + 27]);
            part[2]->hits = 0;
            part[2]->count = 0;
            part[2]->x = obj->spawn_x + 32;
            part[2]->y = obj->spawn_y;
            part[2]->facing.all = 0x80;
            part[2]->timer = 0;
            part[2]->state.all = 0;
            FLAGS(part[2]) = 0;
            object_set_frame(part[2], &stage_frames[effect_set + 26]);
            obj->flags.on_screen = 1;
            sound_play(SND_FLOOR_BREAKS);
        }
        return;
    }
    if (part[0]->timer == (short)0) {
        x = obj->spawn_x - (part[0]->steps << 4);
        top3 = obj->spawn_y + (part[0]->steps << 4);
        for (y = top3; y < top3 + 64; y += 32) {
            block3 = map_get_block(x, y, 1);
            for (i3 = 0; i3 < (sizeof(break_blocks)) / (sizeof(break_blocks[0])); i3++) {
                if (break_blocks[i3] == block3)
                    break;
            }
            if (i3 < 12) {
                spawner.x = x;
                spawner.y = y;
                spawner.aim_x = 0;
                spawner.aim_y = 0;
                object_spawn(&spawner, OBJ_SMOKE);
            }
        }
        x2 = obj->spawn_x + 32 + (part[0]->steps << 4);
        top4 = obj->spawn_y + (part[0]->steps << 4);
        for (y2 = top4; y2 < top4 + 64; y2 += 32) {
            block = map_get_block(x2, y2, 1);
            for (i6 = 0; i6 < (sizeof(break_blocks)) / (sizeof(break_blocks[0])); i6++) {
                if (break_blocks[i6] == block)
                    break;
            }
            if (i6 < 12) {
                spawner.x = x2;
                spawner.y = y2;
                spawner.aim_x = 0;
                spawner.aim_y = 0;
                object_spawn(&spawner, OBJ_SMOKE);
            }
        }
        part[0]->steps++;
        if (part[0]->steps > (short)1) {
            part[0]->timer++;
            part[0]->steps = 0;
        }
    } else if (part[0]->timer < (short)24)
        part[0]->timer++;
    else if (part[0]->timer == (short)24) {
        x2 = obj->spawn_x - (part[0]->steps << 4);
        top5 = obj->spawn_y + (part[0]->steps << 4);
        for (y = top5; y < top5 + 64; y += 16) {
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
                spawner.frame = (&stage_frames[effect_set + 19 + rand() % 2]) + 1;
                object_spawn(&spawner, OBJ_DEBRIS);
            }
        }
        x4 = obj->spawn_x + 32 + (part[0]->steps << 4);
        top = obj->spawn_y + (part[0]->steps << 4);
        for (y3 = top; y3 < top + 64; y3 += 32) {
            block = map_get_block(x4, y3, 1);
            for (i4 = 0; i4 < (sizeof(break_blocks)) / (sizeof(break_blocks[0])); i4++) {
                if (break_blocks[i4] == block)
                    break;
            }
            if (i4 < 12) {
                spawner.x = x4 - 16;
                spawner.y = y3;
                spawner.aim_x = 0;
                spawner.aim_y = 0;
                object_spawn(&spawner, OBJ_SMOKE);
                spawner.x = x4 - 16;
                spawner.y = y3;
                spawner.aim_x = rand() % 15 - 7;
                spawner.aim_y = -5;
                spawner.frame = (&stage_frames[effect_set + 19 + rand() % 2]) + 1;
                object_spawn(&spawner, OBJ_DEBRIS);
            }
        }
        part[0]->steps++;
        if (part[0]->steps > (short)1) {
            part[0]->timer++;
            part[0]->steps = 0;
        }
    } else if (part[0]->timer < (short)36)
        part[0]->timer++;
    else if (part[0]->timer == (short)36) {
        left = obj->spawn_x;
        top3 = obj->spawn_y - 16;
        for (y4 = top3; y4 < top3 + 64; y4 += 16) {
            for (x5 = left; x5 < left + 32; x5 += 16)
                map_set_block(x5, y4, 1, 0);
        }
        x3 = obj->spawn_x - 16;
        top4 = obj->spawn_y - 16;
        for (y = top4; y < top4 + 64; y += 16) {
            block2 = map_get_block(x3, y, 1);
            for (i5 = 0; i5 < (sizeof(break_edges_left)) / (sizeof(break_edges_left[0])); i5++) {
                if (break_edges_left[i5].from == block2) {
                    map_set_block(x3, y, 1, break_edges_left[i5].to);
                    map_set_block(x3 + 16, y, 1, break_edges_left[i5].next);
                    break;
                }
            }
        }
        x = obj->spawn_x + 32;
        top2 = obj->spawn_y - 16;
        for (y4 = top2; y4 < top2 + 64; y4 += 16) {
            block = map_get_block(x, y4, 1);
            for (i = 0; i < (sizeof(break_edges_right)) / (sizeof(break_edges_right[0])); i++) {
                if (break_edges_right[i].from == block) {
                    map_set_block(x, y4, 1, break_edges_right[i].to);
                    map_set_block(x - 16, y4, 1, break_edges_right[i].next);
                    break;
                }
            }
        }
        for (i4 = 0; i4 < 3; i4++)
            part[i4]->flags.drawn = 1;
        part[0]->timer++;
    } else {
        layer_render(part[1], 1, 3);
        for (i5 = 0; i5 < 3; i5++) {
            part[i5]->y += push_y;
            object_set_frame(part[i5], part[i5]->frame);
        }
        if (camera_y + 200 < part[0]->top) {
            for (i5 = 0; i5 < 3; i5++) {
                part[i5]->state.all = 0;
                FLAGS(part[i5]) = 0;
            }
        }
    }
}
