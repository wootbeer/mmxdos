/* Falling rocks: from the ceiling. */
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

/* up to eight rocks: each shakes loose, falls, bounces once and breaks */
void enemy_72_falling_rocks(struct object *obj)
{
    unsigned x;
    long i, made, hit, n, frame, y;
    struct object *at[8];

    for (i = 0; i < 8; i++)
        at[i] = &obj[i];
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
        if (at[n]->flags.drawn && at[n]->hits <= (short)0) {
            rubble_throw(at[n]->x, at[n]->y);
            FLAGS_LOW(at[n]) &= ~(F_SHOOTABLE | F_DRAWN);
            at[n]->state.all = 0;
        } else if (at[n]->flags.drawn && at[n]->state.b.s0) {
            frame = at[n]->steps >> 1;
            frame += rubble_set + 4;
            object_set_frame(at[n], &stage_frames[frame]);
            if (++at[n]->steps > (short)5) {
                at[n]->state.b.s0 = 0;
                at[n]->steps = 0;
            }
        } else if (at[n]->flags.drawn) {
            land_hit = (unsigned short)layer_render(at[n], 1, 1);
            at[n]->y += push_y;
            if (at[n]->speed_y < 4)
                object_set_frame(at[n], &stage_frames[rubble_set + 6]);
            else if (at[n]->speed_y < 7)
                object_set_frame(at[n], &stage_frames[rubble_set + 7]);
            else if (at[n]->speed_y < 10)
                object_set_frame(at[n], &stage_frames[rubble_set + 8]);
            else
                object_set_frame(at[n], &stage_frames[rubble_set + 9]);
            if ((unsigned short)(land_hit & MET_FLOOR)) {
                if (at[n]->state.b.s1) {
                    FLAGS_LOW(at[n]) &= ~(F_SHOOTABLE | F_DRAWN);
                    at[n]->state.all = 0;
                    hit = (unsigned short)map_get_block(obj->spawn_x, obj->spawn_y - 8, 1);
                    map_set_block(at[n]->x, at[n]->y, 1, (unsigned short)hit);
                } else {
                    at[n]->state.b.s1 = 1;
                    at[n]->speed_y = -4;
                }
            }
            if (at[n]->top > camera_y + 200) {
                FLAGS_LOW(at[n]) &= ~(F_SHOOTABLE | F_DRAWN);
                at[n]->state.all = 0;
            }
        } else if (!made & !(unsigned char)(frame_count & 3)) {
            x = rand() % (obj->range_right - obj->range_left);
            x = (~15 & x) + obj->range_left;
            x += 8;
            if ((int)x >= camera_x && (int)x <= camera_x + 0x13F
                    && !(unsigned char)(map_attr_at(x, obj->check_top, 1).all & 0x81)) {
                for (y = obj->check_top; y > obj->spawn_y; y -= 16) {
                    if ((unsigned char)(map_attr_at(x, y, 1).all & 0x82))
                        break;
                }
                at[n]->type = obj->type;
                FLAGS_LOW(at[n]) |= F_SHOOTABLE | F_DRAWN;
                at[n]->state.b.s1 = 0;
                at[n]->state.b.s0 = 1;
                at[n]->weapon = 1;
                at[n]->hits = 1;
                at[n]->damage = 1;
                at[n]->x = x;
                at[n]->y = y + 16;
                at[n]->facing.all = 0;
                at[n]->speed_x = 0;
                at[n]->speed_y = 6;
                object_set_frame(at[n], &stage_frames[rubble_set + 4]);
                at[n]->steps = 0;
                shake = 16;
                sound_play(SND_ROCKS);
            }
            made = 1;
        }
        if (at[n]->flags.drawn) {
            hit = 0;
            for (i = 0; i < enemy_count; i++) {
                if (enemies[i].flags.shootable && enemies[i].type != obj->type
                        && hitbox_collide(&enemies[i], at[n]) != 0) {
                    hit = 1;
                    break;
                }
            }
            if (hit || hitbox_collide(&player, at[n]) != 0) {
                if (!upgrades.helmet)
                    object_hurt_player(at[n]);
                rubble_throw(at[n]->x, at[n]->y);
                FLAGS_LOW(at[n]) &= ~(F_SHOOTABLE | F_DRAWN);
                at[n]->state.all = 0;
            }
        }
    }
}
