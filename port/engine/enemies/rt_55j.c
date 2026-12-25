/* Made by tools/port_enemies.py from match/enemies/rt_55j.c: not to be edited. */
/* RT-55J: stage 8's mid-boss. Six boulders fall and shut the way, then it drops in. It jumps at X, or
 * throws its hand on a chain: X caught by it is brought back, swung round and thrown at the wall; a hand that
 * meets the wall sticks there and pulls the rest of it over. Once it's beaten Dr. Light's capsule comes, if X
 * hasn't its armour yet; then the way opens. */
#include "enemy.h"

extern unsigned short anim_cmd;         /* the command of the script's step anim_run has come to */
extern short anim_args;                 /* anim_run's command's arguments (words) */
extern int probe_w;                     /* layer_render's probe: w, then dx at 29F230, h 29F25C, dy 29F234 */
extern int type_slots[];                /* objects in a group, by type */
extern int stage_scroll;                /* -> the stage's scroll: +0x18 its left, +0x1C its right */
extern unsigned short camera_free;      /* (word) 0 while a fight holds the camera */
extern unsigned short camera_sliding;   /* (word) set while it slides there */
extern int shake;                       /* the screen shakes this many frames */
extern struct { unsigned short set, band; } type_bands[]; /* per type: its palette set and its band */
extern int camera_target_x;             /* where the camera slides to, 4 pixels a frame */
extern unsigned char game_flags;        /* G_ in names.h */
extern int scratch, probe_dy, probe_h, probe_dx, room_left, room_right, boulders_set,
        roadster_set, rt_55j_link_frames[], camera_target_y;
extern short anim_arg_2, anim_arg_3;
extern unsigned short camera_free_y, camera_sliding_y, land_hit;
extern char rt_55j_script[], rt_55j_script2[], x_frame_81[];
extern struct { unsigned short a, b, c, d; } rt_55j_blocks[];
extern void anim_run(struct anim_step *script, struct object *obj);
extern void palette_set_band(int set, int band, int unused);
extern void object_reset(struct object *obj, struct object *spot, int type, struct frame *frame, int hits);
extern short spawn_in_view(struct object *spot);
extern short object_despawn_off(struct object *obj, struct object *group);
extern unsigned short layer_render(struct object *obj, int layer, int flags);
extern void anim_goto(struct anim_step *script, struct object *obj, unsigned short label);
extern short hitbox_collide(struct object *a, struct object *b);
extern short object_hurt_player(struct object *obj);
extern void object_flash(struct object *obj);
extern int object_face_player();
extern void rt_55j_box(struct object *from, struct object *obj);
#include "rt_55j.h"

/* the thrown hand's state */
#define struck         s0               /* it hurt X: it doesn't stick in the wall */
#define stuck          s1               /* in the wall: the rest of it is pulled there */
#define holding_x      s2
/* a boulder's (rt_55j_block.c) */
#define bounced        s0
/* Dr. Light's capsule's (light_capsule.c) */
#define called         s5               /* it may come */

/* puts an object over another's second box: its front hand's */
void rt_55j_box(struct object *from, struct object *obj)
{
    obj->top = from->points[2];
    obj->bottom = from->points[3];
    obj->left = from->points[0];
    obj->right = from->points[1];
    obj->x = (obj->left + obj->right) / 2;
    obj->y = (obj->top + obj->bottom) / 2;
    obj->facing.all = from->facing.all;
}

/* RT-55J. NOT YET MATCHING: it differs in the stack slots of its locals only (14 of 1051 instructions). */
void enemy_49_rt_55j(struct object *obj)
{
    struct object *hand;                /* thrown, or the claw at the chain's end */
    unsigned long wall_x;
    struct object *boulder;             /* the next group's: the falling block (rt_55j_block.c) */
    struct object *capsule;             /* and the one after: Dr. Light's capsule */
    struct object *links[9];            /* of the chain */
    unsigned column;
    struct object *link;
    long p;
    struct object *me;
    unsigned long m;
    int i;
    long n;
    int y;
    int row;
    int k;
    int each;
    long j;
    int which;
    struct object *front_hand;          /* the hand it holds before it: shots bounce off */
    long wall_y;

    me = obj;
    hand = &obj[1];
    front_hand = &obj[11];
    boulder = &obj[12];
    capsule = &obj[13];
    for (link = &obj[2], i = 0; i < 9; i++, link++)
        links[i] = link;
    probe_dy = -16;
    probe_h = 16;
    probe_dx = -16;
    probe_w = 16;
    if (!me->flags.on_screen) {
        if (player.x >= obj->range_left && player.x <= obj->range_right && player.y <= obj->check_bottom) {
            scratch = obj->type;
            palette_set_band(type_bands[scratch].set, type_bands[scratch].band, 3);
            object_reset(me, obj, 73, &stage_frames[roadster_set + 8], 64);
            FLAGS_LOW(me) |= F_SHOOTABLE | F_ON_SCREEN;
            me->weapon = 6;
            me->damage = 2;
            me->speed_x = 0;
            me->speed_y = 0;
            me->steps = 0;
            me->timer = 6;
            me->wreck_time = 60;
            front_hand->flags.shootable = 1;
            front_hand->weapon = 0;
            front_hand->hits = 1;
            front_hand->damage = 2;
            hand->weapon = 0;
            hand->damage = 2;
            boulder->steps = 0;
            capsule->state.b.called = 0;
            player.type = XT_SCENE;
            camera_sliding = 1;
            camera_target_x = obj->range_left - 48;
            camera_sliding_y = 1;
            camera_target_y = obj->check_top;
            camera_free = 0;
            camera_free_y = 0;
            column = camera_target_x;
            y = obj->check_bottom - 0xBF;
            for (row = 0; row < 6; row++, y += 32) {
                rt_55j_blocks[row].a = map_get_block(column, y, 1);
                rt_55j_blocks[row].b = map_get_block(column + 16, y, 1);
                rt_55j_blocks[row].c = map_get_block(column, y + 16, 1);
                rt_55j_blocks[row].d = map_get_block(column + 16, y + 16, 1);
            }
            scratch = boulder->type;
            palette_set_band(type_bands[scratch].set, type_bands[scratch].band, 3);
            *((unsigned char *)(&boulder->spawn_x)) &= 0xF0;
            *((unsigned char *)(&boulder->spawn_y)) &= 0xF0;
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
                spawner.x = me->points[4];
                spawner.y = me->points[5];
                spawner.aim_x = (me->facing.b.left) ? (2) : (-2);
                spawner.aim_y = -4;
                break;
            case 1:
                spawner.x = me->points[6];
                spawner.y = me->points[7];
                spawner.aim_x = (me->facing.b.left) ? (-2) : (2);
                spawner.aim_y = -5;
                break;
            case 2:
                spawner.x = me->points[8];
                spawner.y = me->points[9];
                spawner.aim_x = (me->facing.b.left) ? (1) : (-1);
                spawner.aim_y = -4;
                break;
            }
            spawner.facing.all = me->facing.all;
            object_spawn(&spawner, OBJ_SMOKE);
        }
        anim_run(rt_55j_script, obj);
        switch (anim_cmd) {
        case 1:                         /* when the camera is there: it is held */
            if ((!camera_sliding) && (!camera_sliding_y)) {
                *((int *)INTO((stage_scroll + 24))) = obj->range_left - 48;
                *((int *)INTO((stage_scroll + 28))) = obj->range_left + 0x110;
                obj->anim_step++;
            }
            break;
        case 2:                         /* drops the boulders, one after another, then shows */
            if ((!boulder->flags.on_screen) && me->timer > (short)0) {
                object_reset(boulder, boulder, 74, &stage_frames[boulders_set], 1);
                object_set_frame(boulder, HOST(boulder->frame));
                FLAGS_LOW(boulder) |= F_DRAWN | F_ON_SCREEN;
                boulder->state.b.bounced = 0;
                boulder->speed_y = 0;
                boulder->speed_x = 0;
                me->timer--;
            } else if (!boulder->flags.on_screen) {
                me->flags.drawn = 1;
                obj->anim_step++;
            }
            break;
        case 3:                         /* falls in; X may move */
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
        case 4:                         /* far from X, or half the time: jumps; else throws its hand */
            object_face_player(me);
            if (((player.x - me->x < 0) ? (-(player.x - me->x)) : (player.x - me->x)) > 0x6E
                    || (rand() & 0xFF) < 0x80)
                anim_goto(rt_55j_script, me, 0x8002);
            else
                anim_goto(rt_55j_script, me, 0x8003);
            break;
        case 5:                         /* aims the jump at X */
            object_face_player(me);
            me->aim_x = (player.x - me->x) / 29;
            me->speed_y = -15;
            break;
        case 6:                         /* till it lands */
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
        case 7:                         /* its hand flies off */
            FLAGS(hand) |= F_SHOOTABLE | F_DRAWN | F_LIST_2;
            hand->state.all = 0;
            hand->x = me->points[10];
            hand->y = me->points[11];
            hand->facing.all = me->facing.all;
            hand->anim_step = 0;
            for (which = 0; which < 9; which++) {
                links[which]->flags.drawn = 1;
                links[which]->x = hand->x;
                links[which]->y = hand->y;
                links[which]->facing.all = hand->facing.all;
                links[which]->steps = which * 3 % 12;
                KEEP(links[which]->frame, &stage_frames[roadster_set + 17 + rt_55j_link_frames[which / 3]]);
            }
            break;
        case 8:                         /* the hand flies: catches X on the ground, or meets the wall */
            push_x = (hand->facing.b.left) ? (-9) : (9);
            land_hit = layer_render(hand, 1, 0);
            hand->x += push_x;
            anim_run(rt_55j_script2, hand);
            for (k = 0; k < 9; k++) {
                links[k]->x += k * push_x / 9;
                links[k]->steps++;
                links[k]->steps %= (short)12;
                object_set_frame(links[k],
                        &stage_frames[roadster_set + 17 + rt_55j_link_frames[links[k]->steps / 3]]);
            }
            if (hitbox_collide(&player, hand) != 0 && (!player.flags.hurt)
                    && (!((unsigned short)(player.status.all & X_OFF_GROUND)))) {
                player.x = hand->points[4];
                player.y = hand->points[5];
                player.facing.all = hand->facing.all;
                player.type = XT_SHOW;
                object_set_frame(&player, x_frame_81);
                hand->state.b.holding_x = 1;
                KEEP(hand->frame, &stage_frames[roadster_set + 15]);
                anim_goto(rt_55j_script, me, 0x8007);
            } else if ((unsigned short)(land_hit & MET_SIDE)) {
                if (!hand->state.b.struck) {
                    hand->state.b.stuck = 1;
                    object_set_frame(hand, &stage_frames[roadster_set + 13]);
                }
                anim_goto(rt_55j_script, me, 0x8004);
            }
            if ((!hand->state.b.holding_x) && object_hurt_player(hand) != 0)
                hand->state.b.struck = 1;
            break;
        case 9:                         /* the hand stays there a while */
            if (!hand->state.b.stuck) {
                anim_run(rt_55j_script2, hand);
                for (m = 0; ((int)m) < 9; m++) {
                    links[m]->steps++;
                    links[m]->steps %= (short)12;
                    object_set_frame(links[m],
                            &stage_frames[roadster_set + 17 + rt_55j_link_frames[links[m]->steps / 3]]);
                }
                object_hurt_player(hand);
            }
            break;
        case 10:                        /* the hand comes back; stuck, it pulls the rest over */
            if (hand->facing.b.left) {
                push_x = 9;
                if (me->points[10] - hand->x <= 9) {
                    push_x = me->points[10] - hand->x;
                    anim_goto(rt_55j_script, me, 0x8006);
                }
            } else {
                push_x = -9;
                if (me->points[10] - hand->x >= (-9)) {
                    push_x = me->points[10] - hand->x;
                    anim_goto(rt_55j_script, me, 0x8006);
                }
            }
            for (n = 0; n < 9; n++) {
                if (hand->state.b.stuck)
                    links[n]->x -= (8 - n) * push_x / 9;
                else
                    links[n]->x += n * push_x / 9;
                links[n]->steps++;
                links[n]->steps %= (short)12;
                object_set_frame(links[n],
                        &stage_frames[roadster_set + 17 + rt_55j_link_frames[links[n]->steps / 3]]);
            }
            if (!hand->state.b.stuck) {
                hand->x += push_x;
                anim_run(rt_55j_script2, hand);
                object_hurt_player(hand);
            } else {
                me->x -= push_x;
            }
            break;
        case 11:                        /* the hand is back */
            FLAGS(hand) &= ~(F_SHOOTABLE | F_DRAWN | F_LIST_2);
            hand->state.b.stuck = 0;
            for (j = 0; j < 9; j++)
                links[j]->flags.drawn = 0;
            break;
        case 12:                        /* the hand comes back with X */
            push_x = (hand->facing.b.left) ? (9) : (-9);
            if (((hand->x - me->points[10] < 0) ? (-(hand->x - me->points[10]))
                 : (hand->x - me->points[10])) <=
                    9) {
                if (push_x < 0)
                    push_x = hand->x - me->points[10];
                else
                    push_x = me->points[10] - hand->x;
                anim_goto(rt_55j_script, me, 0x8008);
            }
            hand->x += push_x;
            object_set_frame(hand, HOST(hand->frame));
            for (each = 0; each < 9; each++) {
                links[each]->x += each * push_x / 9;
                links[each]->steps++;
                links[each]->steps %= (short)12;
                object_set_frame(links[each],
                        &stage_frames[roadster_set + 17 + rt_55j_link_frames[links[each]->steps / 3]]);
            }
            player.x = hand->points[4];
            player.y = hand->points[5];
            object_set_frame(&player, HOST(player.frame));
            break;
        case 13:                        /* swings him round */
            hand->flags.drawn = 0;
            for (j = 0; j < 9; j++)
                links[j]->flags.drawn = 0;
            player.x = me->points[10];
            player.y = me->points[11];
            player.facing.all = me->facing.all ^ 0x80;
            object_set_frame(&player, HOST(player.frame));
            break;
        case 14:                        /* throws him at the wall */
            hand->flags.drawn = 1;
            player.x = hand->points[4];
            player.y = hand->points[5];
            player.facing.all = hand->facing.all;
            for (each = 0; each < 9; each++)
                links[each]->flags.drawn = 1;
            push_x = (hand->facing.b.left) ? (-18) : (18);
            land_hit = layer_render(hand, 1, 0);
            hand->x += push_x;
            object_set_frame(hand, HOST(hand->frame));
            for (each = 0; each < 9; each++) {
                links[each]->x += each * push_x / 9;
                links[each]->steps++;
                links[each]->steps %= (short)12;
                object_set_frame(links[each],
                        &stage_frames[roadster_set + 17 + rt_55j_link_frames[links[each]->steps / 3]]);
            }
            land_hit |= layer_render(&player, 1, 0);
            player.x += push_x;
            object_set_frame(&player, HOST(player.frame));
            if ((unsigned short)(land_hit & MET_SIDE)) {
                hand->state.b.holding_x = 0;
                player.type = XT_PLAY;
                anim_goto(rt_55j_script, me, 0x8005);
                object_hurt_player(hand);
            }
            break;
        }
        object_set_frame(me, HOST(me->frame));
        object_set_frame(hand, HOST(hand->frame));
        rt_55j_box(me, front_hand);
        object_flash(me);
        if (!hand->state.b.holding_x) {
            object_hurt_player(me);
            object_hurt_player(front_hand);
        }
    } else if (!me->flags.spent) {
        if (hand->state.b.holding_x) {
            hand->state.b.holding_x = 0;
            player.type = XT_PLAY;
        }
        me->wreck_time = 0;
        me->flags.spent = 1;
        FLAGS(boulder) = 0;
        boulder->state.all = 0;
        boulder->x = obj->range_left - 48;
        boulder->y = obj->check_bottom - 0xBF;
        boulder->steps = 0;
        for (i = 0; i < 9; i++) {
            if (links[i]->flags.drawn) {
                FLAGS(links[i]) = 0;
                links[i]->aim_x = (rand() & 7) - 4;
                links[i]->aim_y = (rand() & 3) - 5;
                object_spawn(links[i], OBJ_DEBRIS_FALLING);
            }
        }
        if (hand->flags.drawn) {
            FLAGS(hand) = 0;
            hand->state.all = 0;
            hand->aim_x = (rand() & 7) - 4;
            hand->aim_y = (rand() & 3) - 5;
            object_spawn(hand, OBJ_DEBRIS_FALLING);
        }
    } else if (me->wreck_time < 32) {
        me->wreck_time++;
        if ((unsigned char)(me->wreck_time & 1)) {
            spawner.x = me->x + ((rand() & 0x3F) - 32);
            spawner.y = me->y + ((rand() & 0x1F) - 16);
            object_spawn(&spawner, OBJ_EXPLOSION);
        }
    } else if ((!upgrades.body) || capsule->state.b.called) {
        me->flags.drawn = 0;
        if ((!upgrades.body) && (!capsule->state.b.called))
            capsule->state.b.called = 1;
    } else if (boulder->steps < (short)6) {
        me->flags.drawn = 0;
        me->wreck_time++;
        if (!((unsigned char)(me->wreck_time & 0xF))) {
            wall_x = boulder->x;
            wall_y = boulder->y;
            map_set_block(wall_x, wall_y, 1, rt_55j_blocks[boulder->steps].a);
            map_set_block(wall_x + 16, wall_y, 1, rt_55j_blocks[boulder->steps].b);
            map_set_block(wall_x, wall_y + 16, 1, rt_55j_blocks[boulder->steps].c);
            map_set_block(wall_x + 16, wall_y + 16, 1, rt_55j_blocks[boulder->steps].d);
            spawner.x = boulder->x + 16;
            spawner.y = boulder->y + 16;
            spawner.facing.all = 0;
            object_spawn(boulder, OBJ_EXPLOSION);
            for (each = 0; each < 8; each++) {
                spawner.aim_x = (rand() & 7) - 4;
                spawner.aim_y = (rand() & 7) - 5;
                KEEP(spawner.frame, &stage_frames[boulders_set + 1 + (each & 3)]);
                object_spawn(&spawner, OBJ_DEBRIS_FALLING);
            }
            boulder->y += 32;
            boulder->steps++;
        }
    } else {
        for (p = 0; p < type_slots[obj->type]; p++) {
            FLAGS(&obj[p]) = 0;
            obj[p].state.all = 0;
        }
        FLAGS(boulder) = 0;
        boulder->state.all = 0;
        *((int *)INTO((stage_scroll + 24))) = room_left;
        *((int *)INTO((stage_scroll + 28))) = room_right;
        camera_free = 1;
        camera_free_y = 1;
    }
}
