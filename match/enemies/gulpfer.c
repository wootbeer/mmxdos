/* Gulpfer: a fish that swallows X. */
#include "enemy.h"

extern unsigned short anim_cmd;         /* anim_run's command: 0x8000 more; then part, frame, dx */
extern unsigned char keys_held;          /* the keys held now: K_ in names.h */
extern struct { unsigned short first, count; } type_bands[]; /* per type: palette_set_band's arguments */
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
extern void palette_set_band(int band, int count, int set);
extern void object_reset(struct object *obj, struct object *spot, int type, struct frame *frame, int hits);
extern short spawn_in_view(struct object *spot);
extern short object_despawn_off(struct object *obj, struct object *group);

/* a fish that swallows X */
void enemy_30_gulpfer(struct object *obj)
{
    struct object *me;
    long size;
    long size2;
    long size3;
    long n;
    long n9;
    long random;
    struct object *part1;
    struct object *part2;

    me = obj;
    part1 = &obj[1];
    part2 = &obj[2];
    if (object_despawn_off(part1, obj) != 0)
        me->flags.in_use = 1;
    else if (!part1->flags.on_screen) {
        if (spawn_in_view(obj) != 0) {
            scratch = obj->type;
            palette_set_band(type_bands[scratch].first, type_bands[scratch].count, 3);
            object_reset(me, obj, 48, &stage_frames[burst_set + 10], 0);
            object_reset(part1, obj, 48, &stage_frames[burst_set], 10);
            object_reset(part2, obj, 48, &stage_frames[burst_set + 8], 0);
            me->flags.drawn = 1;
            FLAGS_LOW(part1) |= F_SHOOTABLE | F_DRAWN | F_ON_SCREEN;
            part1->state.all = 0;
            part2->flags.drawn = 1;
            part1->weapon = 3;
            part1->damage = 2;
        }
    } else if (part1->hits > (short)0) {
        if (part1->state.b.s1) {
            if (part1->facing.b.left && part1->x < obj->range_left) {
                part1->facing.all = 0;
                part1->aim_x = abs_(part1->aim_x);
                part1->dir_x = 1;
            } else if ((!part1->facing.b.left) && part1->x > obj->range_right) {
                part1->facing.all = 0x80;
                n9 = -abs_(part1->aim_x);
                part1->aim_x = n9;
                part1->dir_x = 0xFF;
            }
            push_x = object_next_x(part1);
            push_y = object_next_y(part1);
            layer_render(part1, 1, 0);
            part1->x += push_x;
            part1->y += push_y;
            if (part1->y > obj->check_bottom)
                part1->y = obj->check_bottom;
            object_set_frame(part1, part1->frame);
            if (((unsigned short)(part1->steps--)) == 0)
                part1->state.b.s1 = 0;
        } else if (part1->state.b.s0) {
            size = abs_(player.x - part1->x);
            size2 = abs_(player.y - part1->y);
            if ((!player.flags.hurt) && (!(AS_INT(player.state) & (X_GRABBED | X_PULLED))) && size < 0x64
                    && size2 + (size2 >> 1) <= size) {
                if (part1->facing.b.left && player.x < part1->x) {
                    player.state.x.pulled = 1;
                    player.speed_x += 2;
                } else if ((!part1->facing.b.left) && player.x > part1->x) {
                    player.state.x.pulled = 1;
                    player.speed_x -= 2;
                }
                if (player.state.x.pulled) {
                    if (player.y < part1->y && player.speed_y < 4)
                        player.speed_y += 2;
                    if (player.y > part1->y && player.speed_y > (-4)) {
                        if (!(AS_INT(player.status.all) & 0x1f)) {
                            player.speed_y = 0;
                            player.steps = 0;
                            player.status.all &= NOT16(X_OFF_GROUND | X_DASHING | X_STANDING | X_LANDING | X_DASH_ENDS);
                            *((unsigned char *)(&player.status.all)) |= X_AIR;
                        }
                        player.speed_y -= 2;
                    }
                    size3 = abs_(player.x - part1->x);
                    if (size3 > 40)
                        object_set_frame(part1, &stage_frames[burst_set]);
                    else if (size3 > 32)
                        object_set_frame(part1, &stage_frames[burst_set + 1]);
                    else if (size3 > 24)
                        object_set_frame(part1, &stage_frames[burst_set + 2]);
                    else if (size3 > 16) {
                        object_set_frame(part1, &stage_frames[burst_set + 1]);
                    } else {
                        object_set_frame(part1, &stage_frames[burst_set + 3]);
                        part1->state.b.s0 = 0;
                        anim_goto(gulpfer_script, obj, 0x8001);
                        player.state.x.grabbed = 1;
                        player.x = part1->x;
                        player.y = part1->y;
                        object_spawn(part1, OBJ_GULPFER_BUBBLE);
                    }
                } else {
                    object_set_frame(part1, &stage_frames[burst_set]);
                }
            } else {
                object_set_frame(part1, &stage_frames[burst_set]);
            }
            if (part1->timer > (short)16 & (!(AS_INT(part1->timer) & 0x3))) {
                n = 0x64 - (rand() & 0x1F);
                random = (rand() & 0x3F) - 32;
                spawner.x = ((part1->facing.b.left) ? (-n) : (n)) + part1->x;
                spawner.y = part1->y + random;
                spawner.aim_x = part1->boxes[4];
                spawner.aim_y = part1->boxes[5];
                object_spawn(&spawner, OBJ_GULPFER_SUCTION);
            }
            part1->timer--;
            if (part1->timer == (short)0)
                part1->state.b.s0 = 0;
        } else {
            anim_run(gulpfer_script, obj);
            switch (anim_cmd) {
            case 2:
                object_aim_at(part1, player.x, player.y, 1);
                if (part1->steps > (short)64)
                    part1->steps = 64;
                if (part1->dir_x < ((unsigned char)0))
                    part1->facing.all = 0x80;
                else if (part1->dir_x > ((unsigned char)0))
                    part1->facing.all = 0;
                object_set_frame(part1, &stage_frames[burst_set]);
                part1->state.b.s1 = 1;
                break;
            case 1:
                part1->state.b.s0 = 1;
                part1->timer = 96;
                break;
            case 3:
                push_x = (part1->facing.b.left) ? (-1) : (1);
                push_y = 1;
                land_hit = layer_render(part1, 1, 0);
                part1->x += push_x;
                player.x += push_x;
                if (push_y < 0) {
                    part1->y += push_y;
                    player.y += push_y;
                }
                object_set_frame(part1, part1->frame);
                if (part1->facing.b.left && (part1->x < obj->range_left
                        || (unsigned short)(land_hit & 0x80)))
                    part1->facing.all = 0;
                else if ((!part1->facing.b.left) && (part1->x > obj->range_right
                        || (unsigned short)(land_hit & 0x80)))
                    part1->facing.all = 0x80;
                if (AS_INT(keys_held) & K_JUMP) {
                    part1->hits--;
                    anim_call(gulpfer_script, obj, 0x8002);
                } else if (AS_INT(keys_held) & (K_RIGHT | K_LEFT))
                    anim_call(gulpfer_script, obj, 0x8003);
                else
                    break;
                break;
            }
        }
        object_spawn_at(me, part1, 0, 0, &stage_frames[burst_set + 10 + (((short)(me->steps++)) >> 1)]);
        object_spawn_at(part2, part1, 0, 0, &stage_frames[burst_set + 8 + (((short)(part2->steps++)) >> 1)]);
        if (me->steps > (short)3)
            me->steps = 0;
        if (part2->steps > (short)3)
            part2->steps = 0;
        if (!(AS_INT(player.state) & (X_GRABBED | X_PULLED)))
            object_hurt_player(part1);
    } else {
        object_spawn(part1, OBJ_GULPFER_BURST_1);
        object_spawn(part1, OBJ_GULPFER_BURST_2);
        object_spawn(part1, OBJ_GULPFER_BUBBLE);
        FLAGS_LOW(part1) &= ~(F_SHOOTABLE | F_DRAWN | F_ON_SCREEN);
        me->flags.drawn = 0;
        part2->flags.drawn = 0;
        player.state.x.grabbed = 0;
    }
}
