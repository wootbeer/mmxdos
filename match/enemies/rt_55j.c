/* Rt 55j. */
#include "enemy.h"

extern unsigned short anim_cmd;         /* anim_run's command: 0x8000 more; then part, frame, dx */
extern short anim_args;                 /* anim_run's command's arguments (words) */
extern int probe_w;                     /* layer_render's probe: w, then dx at 29F230, h 29F25C, dy 29F234 */
extern int type_slots[];                /* objects in a group, by type */
extern int stage_scroll;                /* -> the stage's scroll: +0x18 its left, +0x1C its right */
extern unsigned short camera_free;      /* (word) 0 while a fight holds the camera */
extern unsigned short camera_sliding;   /* (word) set while it slides there */
extern int shake;                       /* the screen shakes this many frames */
extern struct { unsigned short first, count; } type_bands[]; /* per type: palette_set_band's arguments */
extern int camera_target_x;             /* where the camera slides to, 4 pixels a frame */
extern unsigned char game_flags;        /* G_ in names.h */
extern int scratch, probe_dy, probe_h, probe_dx, room_left, room_right, boulders_set,
        roadster_set, dword_13DDFC[], camera_target_y;
extern short anim_arg_2, anim_arg_3;
extern unsigned short camera_free_y, camera_sliding_y, land_hit;
extern char rt_55j_script[], rt_55j_script2[], x_frame_81[];
extern struct { unsigned short a, b, c, d; } data_2B2634[];
extern void anim_run(struct anim_step *script, struct object *obj);
extern void palette_set_band(int band, int count, int set);
extern void object_reset(struct object *obj, struct object *spot, int type, struct frame *frame, int hits);
extern short spawn_in_view(struct object *spot);
extern short object_despawn_off(struct object *obj, struct object *group);
extern unsigned short layer_render(struct object *obj, int layer, int flags);
extern void anim_goto(struct anim_step *script, struct object *obj, unsigned short label);
extern short hitbox_collide(struct object *a, struct object *b);
extern short object_hurt_player(struct object *obj);
extern void object_flash(struct object *obj);
extern int object_face_player();
extern void rt_55j_box(struct object *a, struct object *other);

/* an object over another's box */
void rt_55j_box(struct object *a, struct object *other)
{
    other->top = a->boxes[2];
    other->bottom = a->boxes[3];
    other->left = a->boxes[0];
    other->right = a->boxes[1];
    other->x = (other->left + other->right) / 2;
    other->y = (other->top + other->bottom) / 2;
    other->facing.all = a->facing.all;
}

/* NOT YET MATCHING: it differs in the stack slots of its locals only (14 of 1051 instructions). */
void enemy_49_rt_55j(struct object *obj)
{
    struct object *part1;
    unsigned long x;
    struct object *part12;
    struct object *part13;
    struct object *at[9];
    unsigned x2;
    struct object *part;
    long p;
    struct object *me;
    unsigned long m;
    int i;
    long n;
    int y;
    int m2;
    int k;
    int i2;
    long j;
    int n2;
    struct object *part11;
    long y2;

    me = obj;
    part1 = &obj[1];
    part11 = &obj[11];
    part12 = &obj[12];
    part13 = &obj[13];
    for (part = &obj[2], i = 0; i < 9; i++, part++)
        at[i] = part;
    probe_dy = -16;
    probe_h = 16;
    probe_dx = -16;
    probe_w = 16;
    if (!me->flags.on_screen) {
        if (player.x >= obj->range_left && player.x <= obj->range_right && player.y <= obj->check_bottom) {
            scratch = obj->type;
            palette_set_band(type_bands[scratch].first, type_bands[scratch].count, 3);
            object_reset(me, obj, 73, &stage_frames[roadster_set + 8], 64);
            FLAGS_LOW(me) |= F_SHOOTABLE | F_ON_SCREEN;
            me->weapon = 6;
            me->damage = 2;
            me->speed_x = 0;
            me->speed_y = 0;
            me->steps = 0;
            me->timer = 6;
            me->wreck_time = 60;
            part11->flags.shootable = 1;
            part11->weapon = 0;
            part11->hits = 1;
            part11->damage = 2;
            part1->weapon = 0;
            part1->damage = 2;
            part12->steps = 0;
            part13->state.b.s5 = 0;
            player.type = XT_SCENE;
            camera_sliding = 1;
            camera_target_x = obj->range_left - 48;
            camera_sliding_y = 1;
            camera_target_y = obj->check_top;
            camera_free = 0;
            camera_free_y = 0;
            x2 = camera_target_x;
            y = obj->check_bottom - 0xBF;
            for (m2 = 0; m2 < 6; m2++, y += 32) {
                data_2B2634[m2].a = map_get_block(x2, y, 1);
                data_2B2634[m2].b = map_get_block(x2 + 16, y, 1);
                data_2B2634[m2].c = map_get_block(x2, y + 16, 1);
                data_2B2634[m2].d = map_get_block(x2 + 16, y + 16, 1);
            }
            scratch = part12->type;
            palette_set_band(type_bands[scratch].first, type_bands[scratch].count, 3);
            *((unsigned char *)(&part12->spawn_x)) &= 0xF0;
            *((unsigned char *)(&part12->spawn_y)) &= 0xF0;
            game_flags |= G_SEEN;
        }
    } else if (me->hits > (short)0) {
        if (me->hits < (short)16)
            me->steps += 4;
        else if (me->hits < (short)32)
            me->steps++;
        else
            me->steps = 35;
        if (me->steps >= (short)40) {
            me->steps = 0;
            switch (rand() % 3) {
            case 0:
                spawner.x = me->boxes[4];
                spawner.y = me->boxes[5];
                spawner.aim_x = (me->facing.b.left) ? (2) : (-2);
                spawner.aim_y = -4;
                break;
            case 1:
                spawner.x = me->boxes[6];
                spawner.y = me->boxes[7];
                spawner.aim_x = (me->facing.b.left) ? (-2) : (2);
                spawner.aim_y = -5;
                break;
            case 2:
                spawner.x = me->boxes[8];
                spawner.y = me->boxes[9];
                spawner.aim_x = (me->facing.b.left) ? (1) : (-1);
                spawner.aim_y = -4;
                break;
            }
            spawner.facing.all = me->facing.all;
            object_spawn(&spawner, OBJ_SMOKE);
        }
        anim_run(rt_55j_script, obj);
        switch (anim_cmd) {
        case 1:
            if ((!camera_sliding) && (!camera_sliding_y)) {
                *((int *)(stage_scroll + 24)) = obj->range_left - 48;
                *((int *)(stage_scroll + 28)) = obj->range_left + 0x110;
                obj->anim_step++;
            }
            break;
        case 2:
            if ((!part12->flags.on_screen) && me->timer > (short)0) {
                object_reset(part12, part12, 74, &stage_frames[boulders_set], 1);
                object_set_frame(part12, part12->frame);
                FLAGS_LOW(part12) |= F_DRAWN | F_ON_SCREEN;
                part12->state.b.s0 = 0;
                part12->speed_y = 0;
                part12->speed_x = 0;
                me->timer--;
            } else if (!part12->flags.on_screen) {
                me->flags.drawn = 1;
                obj->anim_step++;
            }
            break;
        case 3:
            land_hit = layer_render(me, 1, 1);
            me->y += push_y;
            object_set_frame(me, &stage_frames[roadster_set + 8]);
            if ((unsigned short)(land_hit & MET_FLOOR)) {
                obj->anim_step++;
                player.type = XT_PLAY;
                shake = 16;
                sound_play(SND_ROCKS);
            }
            break;
        case 4:
            object_face_player(me);
            if (((player.x - me->x < 0) ? (-(player.x - me->x)) : (player.x - me->x)) > 0x6E
                    || (rand() & 0xFF) < 0x80)
                anim_goto(rt_55j_script, me, 0x8002);
            else
                anim_goto(rt_55j_script, me, 0x8003);
            break;
        case 5:
            object_face_player(me);
            me->aim_x = (player.x - me->x) / 29;
            me->speed_y = -15;
            break;
        case 6:
            push_x = me->aim_x;
            me->speed_x = 0;
            land_hit = layer_render(me, 1, 1);
            me->x += push_x;
            me->y += push_y;
            if (push_y <= 0)
                object_set_frame(me, &stage_frames[roadster_set + 7]);
            else
                object_set_frame(me, &stage_frames[roadster_set + 8]);
            if ((unsigned short)(land_hit & MET_FLOOR)) {
                object_face_player(me);
                shake = 8;
                obj->anim_step++;
                sound_play(SND_ROCKS);
            }
            break;
        case 7:
            FLAGS(part1) |= F_SHOOTABLE | F_DRAWN | F_LIST_2;
            part1->state.all = 0;
            part1->x = me->boxes[10];
            part1->y = me->boxes[11];
            part1->facing.all = me->facing.all;
            part1->anim_step = 0;
            for (n2 = 0; n2 < 9; n2++) {
                at[n2]->flags.drawn = 1;
                at[n2]->x = part1->x;
                at[n2]->y = part1->y;
                at[n2]->facing.all = part1->facing.all;
                at[n2]->steps = n2 * 3 % 12;
                at[n2]->frame = &stage_frames[roadster_set + 17 + dword_13DDFC[n2 / 3]];
            }
            break;
        case 8:
            push_x = (part1->facing.b.left) ? (-9) : (9);
            land_hit = layer_render(part1, 1, 0);
            part1->x += push_x;
            anim_run(rt_55j_script2, part1);
            for (k = 0; k < 9; k++) {
                at[k]->x += k * push_x / 9;
                at[k]->steps++;
                at[k]->steps %= (short)12;
                object_set_frame(at[k],
                        &stage_frames[roadster_set + 17 + dword_13DDFC[at[k]->steps / 3]]);
            }
            if (hitbox_collide(&player, part1) != 0 && (!player.flags.hurt)
                    && (!((unsigned short)(player.status.all & X_OFF_GROUND)))) {
                player.x = part1->boxes[4];
                player.y = part1->boxes[5];
                player.facing.all = part1->facing.all;
                player.type = XT_SHOW;
                object_set_frame(&player, x_frame_81);
                part1->state.b.s2 = 1;
                part1->frame = &stage_frames[roadster_set + 15];
                anim_goto(rt_55j_script, me, 0x8007);
            } else if ((unsigned short)(land_hit & MET_SIDE)) {
                if (!part1->state.b.s0) {
                    part1->state.b.s1 = 1;
                    object_set_frame(part1, &stage_frames[roadster_set + 13]);
                }
                anim_goto(rt_55j_script, me, 0x8004);
            }
            if ((!part1->state.b.s2) && object_hurt_player(part1) != 0)
                part1->state.b.s0 = 1;
            break;
        case 9:
            if (!part1->state.b.s1) {
                anim_run(rt_55j_script2, part1);
                for (m = 0; ((int)m) < 9; m++) {
                    at[m]->steps++;
                    at[m]->steps %= (short)12;
                    object_set_frame(at[m],
                            &stage_frames[roadster_set + 17 + dword_13DDFC[at[m]->steps / 3]]);
                }
                object_hurt_player(part1);
            }
            break;
        case 10:
            if (part1->facing.b.left) {
                push_x = 9;
                if (me->boxes[10] - part1->x <= 9) {
                    push_x = me->boxes[10] - part1->x;
                    anim_goto(rt_55j_script, me, 0x8006);
                }
            } else {
                push_x = -9;
                if (me->boxes[10] - part1->x >= (-9)) {
                    push_x = me->boxes[10] - part1->x;
                    anim_goto(rt_55j_script, me, 0x8006);
                }
            }
            for (n = 0; n < 9; n++) {
                if (part1->state.b.s1)
                    at[n]->x -= (8 - n) * push_x / 9;
                else
                    at[n]->x += n * push_x / 9;
                at[n]->steps++;
                at[n]->steps %= (short)12;
                object_set_frame(at[n],
                        &stage_frames[roadster_set + 17 + dword_13DDFC[at[n]->steps / 3]]);
            }
            if (!part1->state.b.s1) {
                part1->x += push_x;
                anim_run(rt_55j_script2, part1);
                object_hurt_player(part1);
            } else {
                me->x -= push_x;
            }
            break;
        case 11:
            FLAGS(part1) &= ~(F_SHOOTABLE | F_DRAWN | F_LIST_2);
            part1->state.b.s1 = 0;
            for (j = 0; j < 9; j++)
                at[j]->flags.drawn = 0;
            break;
        case 12:
            push_x = (part1->facing.b.left) ? (9) : (-9);
            if (((part1->x - me->boxes[10] < 0) ? (-(part1->x - me->boxes[10])) : (part1->x - me->boxes[10])) <= 9) {
                if (push_x < 0)
                    push_x = part1->x - me->boxes[10];
                else
                    push_x = me->boxes[10] - part1->x;
                anim_goto(rt_55j_script, me, 0x8008);
            }
            part1->x += push_x;
            object_set_frame(part1, part1->frame);
            for (i2 = 0; i2 < 9; i2++) {
                at[i2]->x += i2 * push_x / 9;
                at[i2]->steps++;
                at[i2]->steps %= (short)12;
                object_set_frame(at[i2],
                        &stage_frames[roadster_set + 17 + dword_13DDFC[at[i2]->steps / 3]]);
            }
            player.x = part1->boxes[4];
            player.y = part1->boxes[5];
            object_set_frame(&player, player.frame);
            break;
        case 13:
            part1->flags.drawn = 0;
            for (j = 0; j < 9; j++)
                at[j]->flags.drawn = 0;
            player.x = me->boxes[10];
            player.y = me->boxes[11];
            player.facing.all = me->facing.all ^ 0x80;
            object_set_frame(&player, player.frame);
            break;
        case 14:
            part1->flags.drawn = 1;
            player.x = part1->boxes[4];
            player.y = part1->boxes[5];
            player.facing.all = part1->facing.all;
            for (i2 = 0; i2 < 9; i2++)
                at[i2]->flags.drawn = 1;
            push_x = (part1->facing.b.left) ? (-18) : (18);
            land_hit = layer_render(part1, 1, 0);
            part1->x += push_x;
            object_set_frame(part1, part1->frame);
            for (i2 = 0; i2 < 9; i2++) {
                at[i2]->x += i2 * push_x / 9;
                at[i2]->steps++;
                at[i2]->steps %= (short)12;
                object_set_frame(at[i2],
                        &stage_frames[roadster_set + 17 + dword_13DDFC[at[i2]->steps / 3]]);
            }
            land_hit |= layer_render(&player, 1, 0);
            player.x += push_x;
            object_set_frame(&player, player.frame);
            if ((unsigned short)(land_hit & MET_SIDE)) {
                part1->state.b.s2 = 0;
                player.type = XT_PLAY;
                anim_goto(rt_55j_script, me, 0x8005);
                object_hurt_player(part1);
            }
            break;
        }
        object_set_frame(me, me->frame);
        object_set_frame(part1, part1->frame);
        rt_55j_box(me, part11);
        object_flash(me);
        if (!part1->state.b.s2) {
            object_hurt_player(me);
            object_hurt_player(part11);
        }
    } else if (!me->flags.spent) {
        if (part1->state.b.s2) {
            part1->state.b.s2 = 0;
            player.type = XT_PLAY;
        }
        me->wreck_time = 0;
        me->flags.spent = 1;
        FLAGS(part12) = 0;
        part12->state.all = 0;
        part12->x = obj->range_left - 48;
        part12->y = obj->check_bottom - 0xBF;
        part12->steps = 0;
        for (i = 0; i < 9; i++) {
            if (at[i]->flags.drawn) {
                FLAGS(at[i]) = 0;
                at[i]->aim_x = (rand() & 7) - 4;
                at[i]->aim_y = (rand() & 3) - 5;
                object_spawn(at[i], OBJ_DEBRIS_FALLING);
            }
        }
        if (part1->flags.drawn) {
            FLAGS(part1) = 0;
            part1->state.all = 0;
            part1->aim_x = (rand() & 7) - 4;
            part1->aim_y = (rand() & 3) - 5;
            object_spawn(part1, OBJ_DEBRIS_FALLING);
        }
    } else if (me->wreck_time < 32) {
        me->wreck_time++;
        if ((unsigned char)(me->wreck_time & 1)) {
            spawner.x = me->x + ((rand() & 0x3F) - 32);
            spawner.y = me->y + ((rand() & 0x1F) - 16);
            object_spawn(&spawner, OBJ_EXPLOSION);
        }
    } else if ((!upgrades.body) || part13->state.b.s5) {
        me->flags.drawn = 0;
        if ((!upgrades.body) && (!part13->state.b.s5))
            part13->state.b.s5 = 1;
    } else if (part12->steps < (short)6) {
        me->flags.drawn = 0;
        me->wreck_time++;
        if (!((unsigned char)(me->wreck_time & 0xF))) {
            x = part12->x;
            y2 = part12->y;
            map_set_block(x, y2, 1, data_2B2634[part12->steps].a);
            map_set_block(x + 16, y2, 1, data_2B2634[part12->steps].b);
            map_set_block(x, y2 + 16, 1, data_2B2634[part12->steps].c);
            map_set_block(x + 16, y2 + 16, 1, data_2B2634[part12->steps].d);
            spawner.x = part12->x + 16;
            spawner.y = part12->y + 16;
            spawner.facing.all = 0;
            object_spawn(part12, OBJ_EXPLOSION);
            for (i2 = 0; i2 < 8; i2++) {
                spawner.aim_x = (rand() & 7) - 4;
                spawner.aim_y = (rand() & 7) - 5;
                spawner.frame = &stage_frames[boulders_set + 1 + (i2 & 3)];
                object_spawn(&spawner, OBJ_DEBRIS_FALLING);
            }
            part12->y += 32;
            part12->steps++;
        }
    } else {
        for (p = 0; p < type_slots[obj->type]; p++) {
            FLAGS(&obj[p]) = 0;
            obj[p].state.all = 0;
        }
        FLAGS(part12) = 0;
        part12->state.all = 0;
        *((int *)(stage_scroll + 24)) = room_left;
        *((int *)(stage_scroll + 28)) = room_right;
        camera_free = 1;
        camera_free_y = 1;
    }
}
