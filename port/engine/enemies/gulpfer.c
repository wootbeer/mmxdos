/* Made by tools/port_enemies.py from match/enemies/gulpfer.c: not to be edited. */
/* Gulpfer: a fish that swallows X. It swims at him, stops and sucks him in, 96 frames. With him
 * inside it drifts, and he loses energy; each time he presses jump it loses a hit, and it bursts once
 * it has none left. Its tail and a fin are objects of their own. */
#include "enemy.h"

extern unsigned short anim_cmd;         /* the command of the script's step anim_run has come to */
extern unsigned char keys_held;          /* the keys held now: K_ in names.h */
extern struct { unsigned short set, band; } type_bands[]; /* per type: its palette set and its band */
extern int burst_set, scratch;
extern char gulpfer_script[];
extern unsigned short land_hit;
extern int abs_();
extern int object_next_x(struct object *obj);
extern int object_next_y(struct object *obj);
extern unsigned short layer_render(struct object *obj, int layer, int flags);
extern void anim_goto(struct anim_step *script, struct object *obj, unsigned short label);
extern void anim_run(struct anim_step *script, struct object *obj);
extern void object_aim_at(struct object *obj, int x, int y, int speed);
extern void anim_call(struct anim_step *script, struct object *obj, unsigned short label);
extern void object_spawn_at(struct object *obj, struct object *from, int dx, int dy, struct frame *frame);
extern short object_hurt_player(struct object *obj);
extern void palette_set_band(int set, int band, int unused);
extern void object_reset(struct object *obj, struct object *spot, int type, struct frame *frame, int hits);
extern short spawn_in_view(struct object *spot);
extern short object_despawn_off(struct object *obj, struct object *group);
#include "gulpfer.h"

/* its body's state */
#define sucking  s0                     /* X, if he is near and before it */
#define swimming s1

void enemy_30_gulpfer(struct object *obj)
{
    struct object *tail;
    long dist_x;
    long dist_y;
    long gap;
    long ahead;
    long leftward;
    long dy;
    struct object *body;
    struct object *fin;

    tail = obj;
    body = &obj[1];
    fin = &obj[2];
    if (object_despawn_off(body, obj) != 0)
        tail->flags.in_use = 1;
    else if (!body->flags.on_screen) {
        if (spawn_in_view(obj) != 0) {
            scratch = obj->type;
            palette_set_band(type_bands[scratch].set, type_bands[scratch].band, 3);
            object_reset(tail, obj, 48, &stage_frames[burst_set + 10], 0);
            object_reset(body, obj, 48, &stage_frames[burst_set], 10);
            object_reset(fin, obj, 48, &stage_frames[burst_set + 8], 0);
            tail->flags.drawn = 1;
            FLAGS_LOW(body) |= F_SHOOTABLE | F_DRAWN | F_ON_SCREEN;
            body->state.all = 0;
            fin->flags.drawn = 1;
            body->weapon = 3;
            body->damage = 2;
        }
    } else if (body->hits > (short)0) {
        if (body->state.b.swimming) {
            if (body->facing.b.left && body->x < obj->range_left) {
                body->facing.all = 0;
                body->aim_x = abs_(body->aim_x);
                body->dir_x = 1;
            } else if ((!body->facing.b.left) && body->x > obj->range_right) {
                body->facing.all = 0x80;
                leftward = -abs_(body->aim_x);
                body->aim_x = leftward;
                body->dir_x = 0xFF;
            }
            push_x = object_next_x(body);
            push_y = object_next_y(body);
            layer_render(body, 1, 0);
            body->x += push_x;
            body->y += push_y;
            if (body->y > obj->check_bottom)
                body->y = obj->check_bottom;
            object_set_frame(body, HOST(body->frame));
            if (((unsigned short)(body->steps--)) == 0)
                body->state.b.swimming = 0;
        } else if (body->state.b.sucking) {
            dist_x = abs_(player.x - body->x);
            dist_y = abs_(player.y - body->y);
            if ((!player.flags.hurt) && (!(AS_INT(player.state) & (X_GRABBED | X_PULLED))) && dist_x < 0x64
                    && dist_y + (dist_y >> 1) <= dist_x) {
                if (body->facing.b.left && player.x < body->x) {
                    player.state.x.pulled = 1;
                    player.speed_x += 2;
                } else if ((!body->facing.b.left) && player.x > body->x) {
                    player.state.x.pulled = 1;
                    player.speed_x -= 2;
                }
                if (player.state.x.pulled) {
                    if (player.y < body->y && player.speed_y < 4)
                        player.speed_y += 2;
                    if (player.y > body->y && player.speed_y > (-4)) {
                        if (!(AS_INT(player.status.all) & 0x1f)) {
                            player.speed_y = 0;
                            player.steps = 0;
                            player.status.all &= NOT16(X_OFF_GROUND | X_DASHING | X_STANDING | X_LANDING
                                    | X_DASH_ENDS);
                            *((unsigned char *)(&player.status.all)) |= X_AIR;
                        }
                        player.speed_y -= 2;
                    }
                    gap = abs_(player.x - body->x);
                    if (gap > 40)
                        object_set_frame(body, &stage_frames[burst_set]);
                    else if (gap > 32)
                        object_set_frame(body, &stage_frames[burst_set + 1]);
                    else if (gap > 24)
                        object_set_frame(body, &stage_frames[burst_set + 2]);
                    else if (gap > 16) {
                        object_set_frame(body, &stage_frames[burst_set + 1]);
                    } else {
                        object_set_frame(body, &stage_frames[burst_set + 3]);
                        body->state.b.sucking = 0;
                        anim_goto(gulpfer_script, obj, 0x8001);  /* X is in */
                        player.state.x.grabbed = 1;
                        player.x = body->x;
                        player.y = body->y;
                        object_spawn(body, OBJ_GULPFER_BUBBLE);
                    }
                } else {
                    object_set_frame(body, &stage_frames[burst_set]);
                }
            } else {
                object_set_frame(body, &stage_frames[burst_set]);
            }
            if (body->timer > (short)16 & (!(AS_INT(body->timer) & 0x3))) {
                ahead = 0x64 - (rand() & 0x1F);
                dy = (rand() & 0x3F) - 32;
                spawner.x = ((body->facing.b.left) ? (-ahead) : (ahead)) + body->x;
                spawner.y = body->y + dy;
                spawner.aim_x = body->points[4];
                spawner.aim_y = body->points[5];
                object_spawn(&spawner, OBJ_GULPFER_SUCTION);
            }
            body->timer--;
            if (body->timer == (short)0)
                body->state.b.sucking = 0;
        } else {
            anim_run(gulpfer_script, obj);
            switch (anim_cmd) {
            case 2:                 /* swims at X, up to 64 frames */
                object_aim_at(body, player.x, player.y, 1);
                if (body->steps > (short)64)
                    body->steps = 64;
                if (body->dir_x < ((unsigned char)0))
                    body->facing.all = 0x80;
                else if (body->dir_x > ((unsigned char)0))
                    body->facing.all = 0;
                object_set_frame(body, &stage_frames[burst_set]);
                body->state.b.swimming = 1;
                break;
            case 1:                 /* opens its mouth */
                body->state.b.sucking = 1;
                body->timer = 96;
                break;
            case 3:                 /* has X in it: drifts, and he struggles */
                push_x = (body->facing.b.left) ? (-1) : (1);
                push_y = 1;
                land_hit = layer_render(body, 1, 0);
                body->x += push_x;
                player.x += push_x;
                if (push_y < 0) {
                    body->y += push_y;
                    player.y += push_y;
                }
                object_set_frame(body, HOST(body->frame));
                if (body->facing.b.left && (body->x < obj->range_left
                        || (unsigned short)(land_hit & 0x80)))
                    body->facing.all = 0;
                else if ((!body->facing.b.left) && (body->x > obj->range_right
                        || (unsigned short)(land_hit & 0x80)))
                    body->facing.all = 0x80;
                if (AS_INT(keys_held) & K_JUMP) {
                    body->hits--;
                    anim_call(gulpfer_script, obj, 0x8002);  /* he kicks */
                } else if (AS_INT(keys_held) & (K_RIGHT | K_LEFT))
                    anim_call(gulpfer_script, obj, 0x8003);  /* he pushes */
                else
                    break;
                break;
            }
        }
        object_spawn_at(tail, body, 0, 0, &stage_frames[burst_set + 10 + (((short)(tail->steps++)) >> 1)]);
        object_spawn_at(fin, body, 0, 0, &stage_frames[burst_set + 8 + (((short)(fin->steps++)) >> 1)]);
        if (tail->steps > (short)3)
            tail->steps = 0;
        if (fin->steps > (short)3)
            fin->steps = 0;
        if (!(AS_INT(player.state) & (X_GRABBED | X_PULLED)))
            object_hurt_player(body);
    } else {
        object_spawn(body, OBJ_GULPFER_BURST_1);
        object_spawn(body, OBJ_GULPFER_BURST_2);
        object_spawn(body, OBJ_GULPFER_BUBBLE);
        FLAGS_LOW(body) &= ~(F_SHOOTABLE | F_DRAWN | F_ON_SCREEN);
        tail->flags.drawn = 0;
        fin->flags.drawn = 0;
        player.state.x.grabbed = 0;
    }
}
