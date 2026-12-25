/* What the bee transport carries and drops. */
#include "enemy.h"

union hit {                             /* layer_render's bits, one by one */
    unsigned short all;
    struct { unsigned short h0:1, h1:1, h2:1, h3:1, h4:1, h5:1, h6:1, h7:1, h8:1, h9:1, h10:1, h11:1, h12:1, h13:1, h14:1, h15:1; } b;
};
extern int camera_x, camera_y;
extern int effect_set;
extern unsigned short layer_render(struct object *obj, int layer, int flags);
extern short object_hurt_player(struct object *obj);
#define layer_render_hit ((union hit (*)(struct object *, int, int))layer_render)
extern int probe_w;                     /* layer_render's probe: w, then dx at 29F230, h 29F25C, dy 29F234 */
extern int game_flags;                  /* 8: the camera is held (objects aren't spawned or removed) */
extern unsigned short camera_free;      /* (word) 0 while a fight holds the camera */
extern short camera_sliding;            /* (word) set while it slides there */
extern int camera_target_x;             /* where the camera slides to, 4 pixels a frame */
extern unsigned short arena_blocks_left[8]; /* 8 words: the hole it crashes through */
extern int flash_type;
extern int probe_dx;
extern int probe_h;
extern int probe_dy;
extern unsigned short rubble_spot;
extern unsigned short arena_blocks_right[8];
extern short hitbox_collide(struct object *a, struct object *b);
extern void effect_rider_update();
extern struct { unsigned short first; unsigned short count; } type_bands[];
struct scroll { int width; int unknown_04[5]; int left; int right; };
extern struct scroll *stage_scroll;
extern struct arena { int x; int camera; int left; int right; int stop_x; int wall_x; int wall_y; int hole_x; int hole_y; int side_x; int side_y; int gap_x; int gap_y; int floor_x; int floor_y; int u3c; int u40; } arenas[];
extern int shake;                       /* the screen shakes this many frames */
extern unsigned short rubble_blocks[];
extern struct { int x; int y; char rest[0x3C]; } rubble_spots[];
extern struct { int x; int y; int frame; } rubble_pieces[];

struct bit0 { unsigned char b0:1; };

/* NOT YET MATCHING: 25 of 785 instructions differ. */
void enemy_07_bee_blader(struct object *obj)
{
    struct object *w2;
    long left2;
    int i;
    long top;
    long x2;
    int i2;
    struct object *shot;
    unsigned short block;
    struct object *me;
    long x3;
    struct object *rider1;
    struct object *walls[14];
    union hit hit;
    struct object *v3;
    int i3;
    int top2;
    long left3;
    long left4;
    struct object *burst;
    int y2;
    unsigned i4;
    struct object *body;
    long x4;
    long i5;
    long y3;
    long y4;
    long x5;
    int x6;
    struct object *v2;

    me = obj;
    body = &obj[1];
    shot = &obj[2];
    v2 = &obj[3];
    rider1 = &obj[18];
    w2 = rider1;
    v3 = w2;
    w2 = v3;
    rider1 = w2;
    burst = &me[20];
    probe_w = 4;
    probe_dx = -16;
    probe_h = 3;
    probe_dy = -3;
    push_x = 0;
    push_y = 0;
    for (i = 0; i < 14; i++)
        walls[i] = &obj[i + 4];
    if (!((unsigned char)(body->state.all & 3)))
        body->state.all |= obj->type - 6;
    rubble_spot = (body->state.all & 3) - 1;
    if (!body->flags.on_screen) {
        if (!(player.x >= arenas[rubble_spot].x && player.x <= arenas[rubble_spot].x + 32
                || body->state.b.s4))
            return;
        if (!body->state.b.s4) {
            stage_scroll->left = arenas[rubble_spot].left;
            stage_scroll->right = arenas[rubble_spot].right;
            camera_free = 0;
            camera_sliding = 1;
            camera_target_x = arenas[rubble_spot].camera;
            body->state.b.s4 = 1;
            body->timer = 0;
            body->steps = 0;
        } else if (camera_sliding == 0) {
            if (body->timer == (short)0) {
                flash_type = obj->type;
                palette_set_band(type_bands[flash_type].first, type_bands[flash_type].count, 3);
                me->flags.drawn = 1;
                me->facing.all = obj->spawn_facing;
                me->timer = 0;
                me->steps = 0;
                FLAGS(body) |= 0x4008;
                body->type = obj->type;
                body->weapon = 5;
                body->hits = 32;
                body->damage = 4;
                body->count = 0;
                body->x = obj->spawn_x;
                body->y = obj->spawn_y - 64;
                body->facing.all = obj->spawn_facing;
                body->timer++;
                body->steps = 0;
                body->dir_y = 0;
                body->wreck_time = body->hits;
                object_set_frame(body, &stage_frames[effect_set]);
                flash_type = 11;
                palette_set_band(type_bands[flash_type].first, type_bands[flash_type].count, 3);
                for (i5 = 0; i5 < 13L; i5++) {
                    walls[i5]->x = arenas[rubble_spot].wall_x + i5 * 16;
                    walls[i5]->y = arenas[rubble_spot].wall_y;
                    walls[i5]->facing.all = 0;
                    walls[i5]->type = 11;
                    if (i5 == 0)
                        object_set_frame(walls[i5], &stage_frames[effect_set + 26]);
                    else
                        object_set_frame(walls[i5], &stage_frames[effect_set + 27]);
                }
                walls[13]->x = arenas[rubble_spot].wall_x + 224;
                walls[13]->y = arenas[rubble_spot].wall_y;
                walls[13]->facing.all = 0x80;
                walls[13]->type = 11;
                object_set_frame(walls[13], &stage_frames[effect_set + 26]);
            } else if (body->timer == (short)1) {
                if (body->y < obj->spawn_y) {
                    body->y += 2;
                    object_set_frame(body, &stage_frames[effect_set]);
                } else {
                    body->state.b.s4 = 0;
                    FLAGS_LOW(body) |= 0x82;
                    body->weapon = 3;
                    body->timer = 0;
                    game_flags |= 0x10;
                }
            }
        }
    } else if (body->wreck_time > 0) {
        if (body->flags.hurt)
            body->flags.hurt = 0;
        if (body->hits < body->wreck_time) {
            body->wreck_time--;
            body->x -= 3;
        }
        if (body->wreck_time <= 0) {
            body->wreck_time = 0;
            body->hits = 0;
            body->steps = 0;
            body->x = arenas[rubble_spot].stop_x;
        }
        if (!((struct bit0 *) (&body->dir_y))->b0) {
            if (body->timer >= (short)4 && body->y < obj->check_bottom) {
                body->y++;
                body->timer = 0;
            } else if (body->timer >= (short)4) {
                body->dir_y ^= 1;
                body->timer = 0;
            } else {
                body->timer++;
            }
        } else if (body->timer >= (short)4 && body->y > obj->check_top) {
            body->y--;
            body->timer = 0;
        } else if (body->timer >= (short)4) {
            body->dir_y ^= 1;
            body->timer = 0;
        } else {
            body->timer++;
        }
        object_set_frame(body, &stage_frames[effect_set]);
        if ((!shot->flags.in_use) && rand() % 70 == 0) {
            FLAGS_LOW(shot) |= 0x48;
            shot->type = 9;
            shot->facing.all = body->facing.all;
            shot->x = body->x;
            shot->y = body->y;
            shot->damage = 2;
            shot->steps = 0;
            shot->timer = 0;
            object_set_frame(shot, &stage_frames[effect_set + 5]);
            sound_play(48);
        }
        if (v2->timer != (short)0) {
            if (!v2->flags.in_use) {
                FLAGS_LOW(v2) |= 0x48;
                v2->type = 10;
                v2->facing.all = body->facing.all;
                v2->x = body->x;
                v2->y = body->y;
                v2->damage = 1;
                v2->steps = 0;
                v2->timer--;
                object_set_frame(v2, &stage_frames[effect_set + 14]);
                sound_play(51);
            }
        } else if (rand() % 30 == 0)
            v2->timer = 10;
        if ((!rider1->flags.in_use) && (!((unsigned char)(rand() & 0xFF)))) {
            rider1->type = 17;
            rider1->spawn_facing = body->facing.all;
            rider1->spawn_x = body->boxes[4];
            rider1->spawn_y = body->boxes[5];
            rider1->range_left = camera_x - 160;
            rider1->range_right = 480 + camera_x;
            rider1->flags.in_use = 1;
            rider1->state.b.s14 = 1;
        }
        if ((!burst->flags.in_use) && (!(rand() & 0xFF))) {
            burst->type = 17;
            burst->spawn_facing = body->facing.all;
            burst->spawn_x = body->boxes[4];
            burst->spawn_y = body->boxes[5];
            burst->range_left = camera_x - 160;
            burst->range_right = camera_x + 480;
            burst->flags.in_use = 1;
            burst->state.b.s14 = 1;
        }
        object_hurt_player(body);
    } else if (body->steps < (short)6) {
        body->last_left = body->left;
        body->last_top = body->top;
        body->last_right = body->right;
        body->last_bottom = body->bottom;
        if (body->steps == ((unsigned char)0)) {
            body->flags.f0 = 1;
            if (!me->state.b.s0)
                me->state.b.s0 = 1;
            hit = ((union hit (*)(struct object *, int, int)) layer_render)(body, 1, 3);
            body->y += push_y;
            if (hit.b.h2) {
                object_set_frame(body, &stage_frames[effect_set + 1]);
                object_spawn(body, 10);
                body->steps++;
                sound_play(52);
            } else {
                object_set_frame(body, &stage_frames[effect_set]);
            }
        } else if ((short)1 == body->steps) {
            left3 = arenas[rubble_spot].hole_x;
            top2 = arenas[rubble_spot].hole_y;
            i = 0;
            for (y3 = top2; y3 < top2 + 64; y3 += 16) {
                for (x3 = left3; x3 < left3 + 32; x3 += 16)
                    map_set_block(x3, y3, 1, arena_blocks_left[i++]);
            }
            left4 = arenas[rubble_spot].side_x;
            top = arenas[rubble_spot].side_y;
            i4 = 0;
            for (y4 = top; y4 < top + 64; y4 += 16) {
                for (x2 = left4; x2 < left4 + 32; x2 += 16)
                    map_set_block(x2, y4, 1, arena_blocks_right[i4++]);
            }
            left2 = arenas[rubble_spot].gap_x;
            top = arenas[rubble_spot].gap_y;
            for (y2 = top; y2 < top + 48; y2 += 16) {
                for (x2 = left2; x2 < left2 + 192; x2 += 16)
                    map_set_block(x2, y2, 1, 0);
            }
            body->steps++;
            FLAGS_LOW(walls[0]) |= 0x49;
            for (i = 1; i < 14; i++)
                FLAGS_LOW(walls[i]) |= 9;
            layer_render(body, 1, 3);
            body->y += push_y;
            object_set_frame(body, &stage_frames[effect_set + 1]);
        } else if (body->steps == (short)2) {
            hit = ((union hit (*)(struct object *, int, int)) layer_render)(body, 1, 3);
            body->y = push_y + body->y;
            if (hit.b.h2) {
                object_set_frame(body, &stage_frames[effect_set + 2]);
                body->steps++;
                sound_play(52);
            } else {
                object_set_frame(body, &stage_frames[effect_set + 1]);
            }
        } else if (body->steps == (short)3) {
            hit = ((union hit (*)(struct object *, int, int)) layer_render)(body, 1, 3);
            body->y += push_y;
            if (hit.b.h2) {
                body->speed_y = -5;
                body->steps++;
                sound_play(52);
            } else {
                object_set_frame(body, &stage_frames[effect_set + 2]);
            }
        } else if (body->steps == (short)4) {
            hit = ((union hit (*)(struct object *, int, int)) layer_render)(body, 1, 3);
            body->y += push_y;
            if (hit.b.h2) {
                for (i3 = 0; i3 < 4; i3++) {
                    spawner.x = body->x + (rand() % 20 - 10);
                    spawner.y = rand() % 10 - 5 + body->y;
                    spawner.frame = &stage_frames[effect_set + 22 + rand() % 4];
                    spawner.aim_x = rand() % 35 - 17;
                    spawner.aim_y = -10;
                    object_spawn(&spawner, 1);
                }
                body->timer = 0;
                left2 = arenas[rubble_spot].floor_x;
                top = arenas[rubble_spot].floor_y;
                block = 0x28A;
                for (x6 = left2 + 16; x6 < left2 + 112; x6 += 16)
                    map_set_block(x6, top, 1, block++);
                for (x5 = left2; x5 < left2 + 128; x5 += 16)
                    map_set_block(x5, top + 16, 1, block++);
                for (x4 = left2 + 16; x4 < left2 + 128; x4 += 16)
                    map_set_block(x4, top + 32, 1, block++);
                body->steps++;
                sound_play(52);
            } else {
                object_set_frame(body, &stage_frames[effect_set + 2]);
            }
        } else if (body->steps == (short)5) {
            if ((body->timer++) < (short)4) {
                for (i2 = 0; i2 < 4; i2++) {
                    spawner.x = body->x - 64 + rand() % 128;
                    spawner.y = body->y + 16 + (rand() % 4 - 2);
                    spawner.aim_x = 0;
                    spawner.aim_y = 0;
                    object_spawn(&spawner, 4);
                }
            } else {
                camera_free = 1;
                stage_scroll->left = 0;
                stage_scroll->right = stage_scroll->width << 4;
                FLAGS(body) = 0;
                body->state.all = 0;
                FLAGS(obj) = 0;
                obj->state.all = 0;
            }
        }
        if (hitbox_collide(&player, body) != 0 && player.x >= body->left && player.x <= body->right
                && player.y >= body->top)
            player.hits = 0;
        if (!((unsigned char)(rand() & 7))) {
            spawner.x = body->x + (rand() % 100 - 50);
            spawner.y = body->y;
            object_spawn(&spawner, 0);
        }
        body->aim_x = push_x;
        body->aim_y = push_y;
    }
    effect_rider_update(obj);
}

/* its missile: once it's near X it turns up or down, one time */
void enemy_09_missile(struct object *obj)
{
    if (!(unsigned char)(obj->state.all & 3)) {
        if (obj->x - player.x >= -48 && obj->x - player.x <= 48) {
            if (player.y > obj->y)
                obj->state.b.s1 = 1;
            else if (player.y < obj->y)
                obj->state.b.s0 = 1;
        }
    }
    obj->x += obj->facing.b.left ? -5 : 5;
    if (obj->state.b.s0) {
        if (obj->timer == (short)0 || obj->timer == (short)1) {
            obj->y -= 2;
            obj->timer++;
            object_set_frame(obj, &stage_frames[effect_set + 6]);
        } else {
            obj->y -= 5;
            object_set_frame(obj, &stage_frames[effect_set + 7]);
        }
    } else if (obj->state.b.s1) {
        if (obj->timer == (short)0 || obj->timer == (short)1) {
            obj->y += 2;
            obj->timer++;
            object_set_frame(obj, &stage_frames[effect_set + 8]);
        } else {
            obj->y += 5;
            object_set_frame(obj, &stage_frames[effect_set + 9]);
        }
    } else
        object_set_frame(obj, &stage_frames[effect_set + 5]);
    if ((unsigned char)(obj->steps & 1))
        object_spawn(obj, 6);
    obj->steps ^= 1;
    object_hurt_player(obj);
    if (obj->x < camera_x || camera_x + 320 < obj->x) {
        obj->state.all = 0;
        FLAGS_LOW(obj) &= ~0x48;
    }
}

/* a piece of it sliding down to the left; it bursts where it lands */
void enemy_0A_falling_piece(struct object *obj)
{
    union hit hit;

    push_x = -8;
    push_y = 8;
    obj->speed_x = 0;
    obj->speed_y = 0;
    hit = layer_render_hit(obj, 1, 0);
    obj->x += push_x;
    obj->y += push_y;
    object_set_frame(obj, &stage_frames[effect_set + 14]);
    if (hit.b.h2) {
        object_spawn(obj, 7);
        FLAGS_LOW(obj) &= ~0x48;
    }
    object_hurt_player(obj);
}

/* its rotor: goes with the next object, then flies off by itself; a sound every fourth frame */
void effect_rider_update(struct object *obj)
{
    struct object *me, *on;

    me = obj;
    on = &obj[1];
    if (obj->flags.drawn) {
        if (obj->state.b.s0) {
            obj->x--;
            obj->y--;
            if (obj->y < camera_y)
                obj->flags.drawn = 0;
        } else {
            obj->x = on->x;
            obj->y = on->y;
        }
        me->steps++;
        if (me->steps > (short)3) {
            me->steps = 0;
            me->facing.all ^= 0x80;
        }
        if (me->steps == (short)0)
            object_set_frame(me, &stage_frames[effect_set + 3]);
        else if (me->steps == (short)1)
            object_set_frame(me, &stage_frames[effect_set + 4]);
        else if (me->steps == (short)2) {
            me->facing.all ^= 0x80;
            object_set_frame(me, &stage_frames[effect_set + 4]);
        } else if (me->steps == (short)3)
            object_set_frame(me, &stage_frames[effect_set + 3]);
        me->timer++;
        if (!(unsigned char)(me->timer & 3))
            sound_play(50);
    }
}

/* NOT YET MATCHING: it differs in the stack slots of its locals only (8 of 260 instructions). */
void enemy_0B_falling_block(struct object *obj)
{
    int c0;
    long c3;
    struct object *part[14];
    union hit hit;
    long n;
    int c2;
    long y;
    long x0;
    long c1;

    probe_w = 4;
    probe_dx = -16;
    probe_h = 3;
    probe_dy = -3;
    push_x = 0;
    push_y = 0;
    for (c0 = 0; c0 < 14; c0++)
        part[c0] = &obj[c0];
    if (!part[0]->state.b.s0) {
        for (c1 = 0; c1 < 14; c1++) {
            part[c1]->last_left = part[c1]->left;
            part[c1]->last_top = part[c1]->top;
            part[c1]->last_right = part[c1]->right;
            part[c1]->last_bottom = part[c1]->bottom;
            part[c1]->aim_x = 0;
        }
        hit = ((union hit (*)(struct object *, int, int)) layer_render)(part[0], 1, 3);
        for (c2 = 0; c2 < 14; c2++) {
            part[c2]->y += push_y;
            object_set_frame(part[c2], part[c2]->frame);
        }
        if (hit.b.h2) {
            part[0]->state.b.s0 = 1;
            part[0]->steps = 0;
            shake = 15;
            x0 = rubble_spots[rubble_spot].x;
            y = rubble_spots[rubble_spot].y;
            n = 0;
            for (c0 = x0; c0 < x0 + 0xE0; c0 += 16)
                map_set_block(c0, y, 1, rubble_blocks[n++]);
            for (c2 = x0; c2 < x0 + 0xE0; c2 += 16)
                map_set_block(c2, y + 16, 1, rubble_blocks[n++]);
            for (c3 = x0 + 16; c3 < x0 + 0xD0; c3 += 16)
                map_set_block(c3, y + 32, 1, rubble_blocks[n++]);
            map_set_block(x0 + 16, y + 48, 1, 0x258);
            map_set_block(x0 + 0xC0, y + 48, 1, 0x236);
            for (c2 = 0; c2 < 14; c2++)
                FLAGS_LOW(part[c2]) &= ~9;
            for (c3 = 0; c3 < 10; c3++) {
                spawner.x = part[0]->x + rubble_pieces[c3].x;
                spawner.y = part[0]->y + rubble_pieces[c3].y;
                spawner.frame = &stage_frames[effect_set + 19 + rubble_pieces[c3].frame];
                spawner.aim_x = rand() % 35 - 17;
                spawner.aim_y = -10;
                object_spawn(&spawner, 1);
            }
        }
    } else if ((part[0]->steps++) < (short)4) {
        spawner.x = part[0]->x + rand() % 32;
        spawner.y = part[0]->y + 48 + (rand() % 5 - 2);
        spawner.aim_x = 0;
        spawner.aim_y = 0;
        object_spawn(&spawner, 4);
        spawner.x = part[13]->x - rand() % 32;
        spawner.y = part[13]->y + 48 + (rand() % 5 - 2);
        spawner.aim_x = 0;
        spawner.aim_y = 0;
        object_spawn(&spawner, 4);
    } else {
        for (c2 = 0; c2 < 14; c2++) {
            part[c2]->state.all = 0;
            FLAGS(part[c2]) = 0;
        }
    }
}
