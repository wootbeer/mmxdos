/* Made by tools/port_enemies.py from match/enemies/utuboros.c: not to be edited. */
/* Utuboros: a sea serpent X can stand on. Its head swims about the arena and turns at its ends, up or down
 * by where X is; the six pieces of its body and its tail follow where the head was. Over a low floor it
 * burrows into it and comes up again at X's end of the arena. The head and the tail can be hurt. */
#include "enemy.h"

extern int probe_w;                     /* layer_render's probe: w, then dx at 29F230, h 29F25C, dy 29F234 */
extern int shake;                       /* the screen shakes this many frames */
extern int stage_scroll;                /* -> the stage's scroll: +0x18 its left, +0x1C its right */
extern int utuboros_old_right;          /* the camera's limits before the fight */
extern int type_slots[];                /* objects in a group, by type */
extern unsigned short camera_free;      /* (word) 0 while a fight holds the camera */
extern unsigned short camera_sliding;   /* (word) set while it slides there */
extern struct { unsigned short set, band; } type_bands[]; /* per type: its palette set and its band */
extern int camera_target_x;             /* where the camera slides to, 4 pixels a frame */
extern int utuboros_trail_y[];          /* where the head was, 56 frames back */
extern char utuboros_trail_facing[], utuboros_trail_dir[];
extern int eel_set, utuboros_old_left, utuboros_flash, utuboros_burst_x, utuboros_burst_y,
        utuboros_tail_x, utuboros_tail_y, scratch, utuboros_trail_x[], utuboros_moves_x[], utuboros_moves_y[];
extern unsigned char frame_count, utuboros_tail_facing, utuboros_tail_dir;
extern unsigned short layer_render(struct object *obj, int layer, int flags);
extern void drop_random_item(struct object *obj);
extern void utuboros_trail_start(struct object *obj);
extern void object_save_box(struct object *obj);
extern short object_hurt_player(struct object *obj);
extern void palette_set_band(int set, int band, int unused);
extern void object_reset(struct object *obj, struct object *spot, int type, struct frame *frame, int hits);
#include "utuboros.h"

/* the head's state */
#define up_to_right     s0              /* at the left end: turns round upwards */
#define down_to_right   s1              /* turns round downwards */
#define up_to_left      s2              /* at the right end: upwards */
#define down_to_left    s3              /* downwards */
#define dips_right      s4              /* at the top, going right: noses down */
#define dips_left       s5              /* going left */
#define rises_right     s6              /* at the bottom, going right: noses up */
#define rises_left      s7              /* going left */
#define burrowing       s9              /* straight down into the floor */
#define under           s10             /* below the floor, 100 frames */
#define emerging        s11             /* comes up out of it, till it first turns */
#define arriving        s15             /* the camera still slides to its place */

/* fills the trail its body follows */
void utuboros_trail_start(struct object *obj)
{
    long y;
    long x;
    long i;

    x = obj->x - obj->speed_x;
    y = obj->y - obj->speed_y;
    for (i = 55; i >= 0; i--) {
        utuboros_trail_x[i] = x;
        utuboros_trail_y[i] = y;
        *((unsigned char *)(utuboros_trail_facing + i)) = obj->facing.all;
        *((unsigned char *)(utuboros_trail_dir + i)) = (unsigned char)obj->dir_x;
        x -= obj->speed_x;
        y -= obj->speed_y;
    }
}

/* a sea serpent X can stand on. Which way it swims, dir_x, is one of 32: 0 right, 8 up, 16 left, 24 down */
void enemy_5A_utuboros(struct object *obj)
{
    long pieces;                        /* still falling, once it is beaten */
    struct object *head;
    struct object *body[6];
    long below;                         /* how far below the head X is */
    unsigned short met;
    struct object *tail;
    long j;
    long i;

    tail = obj;
    head = &obj[7];
    for (i = 0; i < 6; i++)
        body[i] = &(&obj[i])[1];
    if (!head->flags.on_screen) {
        if (player.x >= obj->range_left && player.y >= obj->check_top && player.x <= obj->range_right
                && player.y <= obj->check_bottom) {
            scratch = obj->type;
            palette_set_band(type_bands[scratch].set, type_bands[scratch].band, 3);
            object_reset(head, obj, 90, &stage_frames[eel_set], 72);
            FLAGS_LOW(head) |= F_SHOOTABLE | F_ON_SCREEN;
            head->state.all = 0;
            head->weapon = 6;
            head->hits = 72;
            head->damage = 4;
            head->dir_x = 14;
            head->speed_x = utuboros_moves_x[(head->dir_x) * 2];
            head->speed_y = utuboros_moves_y[(head->dir_x) * 2];
            head->facing.all = 0x80;
            head->steps = 0;
            head->timer = 8;
            object_set_frame(head, &stage_frames[eel_set]);
            utuboros_flash = 0;
            utuboros_trail_start(head);
            for (j = 0; j < 6; j++) {
                body[j]->type = obj->type;
                FLAGS_LOW(body[j]) |= F_SOLID | F_SHOOTABLE;
                body[j]->state.all = 0;
                body[j]->weapon = 0;
                body[j]->hits = 1;
            }
            tail->flags.shootable = 1;
            tail->state.all = 0;
            tail->weapon = 6;
            tail->hits = 72;
            tail->damage = 4;
            head->state.b.arriving = 1;
            utuboros_old_left = *((int *)INTO((stage_scroll + 24)));
            utuboros_old_right = *((int *)INTO((stage_scroll + 28)));
            camera_sliding = 1;
            camera_free = 0;
            camera_target_x = obj->range_left - 80;
        }
    } else if (tail->hits + head->hits > 72) {
        if ((head->flags.hurt || tail->flags.hurt) && (!utuboros_flash)) {
            utuboros_flash = 8;
            sound_play(SND_UTUBOROS_HURT);
        } else if (utuboros_flash)
            utuboros_flash--;
        if (head->state.b.arriving && (!camera_sliding)) {
            head->state.b.arriving = 0;
            *((int *)INTO((stage_scroll + 24))) = obj->range_left - 80;
            *((int *)INTO((stage_scroll + 28))) = obj->range_right + 81;
            camera_free = 1;
        }
        below = player.y - head->y;
        if (head->state.b.burrowing) {
            if ((unsigned char)(frame_count & 1)) {
                spawner.x = (rand() & 0x1F) + utuboros_burst_x - 16;
                spawner.y = (rand() & 0x1F) + utuboros_burst_y - 16;
                spawner.facing.all = 0;
                spawner.aim_x = 0;
                spawner.aim_y = 0;
                object_spawn(&spawner, OBJ_SMOKE);
            }
            if (obj->check_bottom + 23 < tail->y) {
                *((unsigned char *)(((char *)(&head->state)) + 1)) &= ~((BIT(burrowing) | BIT(under)) >> 8);
                head->state.b.under = 1;
                head->steps = 100;
            }
        } else if (head->state.b.under) {
            head->steps--;
            if (head->steps == (short)32) {
                if (obj->range_right + obj->range_left >> 1 > player.x) {
                    head->dir_x = 2;
                    head->facing.all = 0;
                    head->x = obj->range_left + 32;
                } else {
                    head->dir_x = 14;
                    head->facing.all = 0x80;
                    head->x = obj->range_right - 32;
                }
                head->y = obj->check_bottom + 24;
                head->speed_x = utuboros_moves_x[(head->dir_x) * 2];
                head->speed_y = utuboros_moves_y[(head->dir_x) * 2];
                object_set_frame(head, &stage_frames[eel_set]);
                utuboros_trail_start(head);
                utuboros_flash = 0;
                utuboros_burst_x = head->x;
                utuboros_burst_y = head->y;
            } else if (head->steps < (short)32 && ((unsigned char)(frame_count & 1))) {
                spawner.x = (rand() & 0x1F) + utuboros_burst_x - 16;
                spawner.y = (rand() & 0x1F) + utuboros_burst_y - 16;
                spawner.facing.all = 0;
                spawner.aim_x = 0;
                spawner.aim_y = 0;
                object_spawn(&spawner, OBJ_SMOKE);
            }
            if (head->steps <= (short)0)
                head->state.all = BIT(emerging);
        } else if (head->state.b.up_to_right) {
            head->steps++;
            if (!((unsigned char)(head->steps & 1))) {
                head->dir_x--;
                head->dir_x &= 0x1F;
            }
            if (head->dir_x == ((signed char) 2) && below < (-32) || head->dir_x == ((signed char) 1)
                    && below < 0 || head->dir_x == ((signed char) 31) && below < 32
                    || head->dir_x == ((signed char) 30))
                head->state.b.up_to_right = 0;
        } else if (head->state.b.down_to_right) {
            head->steps++;
            if (!((unsigned char)(head->steps & 1))) {
                head->dir_x++;
                head->dir_x &= 0x1F;
            }
            if (head->dir_x == ((signed char) 30) && below > 32 || head->dir_x == ((signed char) 31)
                    && below > 0 || head->dir_x == ((signed char) 1) && below > (-32)
                    || head->dir_x == ((signed char) 2))
                head->state.b.down_to_right = 0;
        } else if (head->state.b.up_to_left) {
            head->steps++;
            if (!((unsigned char)(head->steps & 1))) {
                head->dir_x++;
                head->dir_x &= 0x1F;
            }
            if (head->dir_x == ((signed char) 14) && below < (-32) || head->dir_x == ((signed char) 15)
                    && below < 0 || head->dir_x == ((signed char) 17) && below < 32
                    || head->dir_x == ((signed char) 18))
                head->state.b.up_to_left = 0;
        } else if (head->state.b.down_to_left) {
            head->steps++;
            if (!((unsigned char)(head->steps & 1))) {
                head->dir_x--;
                head->dir_x &= 0x1F;
            }
            if (head->dir_x == ((signed char) 18) && below > 32 || head->dir_x == ((signed char) 17)
                    && below > 0 || head->dir_x == ((signed char) 15) && below > (-32)
                    || head->dir_x == ((signed char) 14))
                head->state.b.down_to_left = 0;
        } else if (head->state.b.dips_left) {
            head->steps++;
            if (!((unsigned char)(head->steps & 1))) {
                head->dir_x++;
                head->dir_x &= 0x1F;
            }
            if (head->dir_x == ((signed char) 17) && below < 32 || head->dir_x == ((signed char) 18))
                head->state.b.dips_left = 0;
        } else if (head->state.b.dips_right) {
            head->steps++;
            if (!((unsigned char)(head->steps & 1))) {
                head->dir_x--;
                head->dir_x &= 0x1F;
            }
            if (head->dir_x == ((signed char) 31) && below < 32 || head->dir_x == ((signed char) 30))
                head->state.b.dips_right = 0;
        } else if (head->state.b.rises_left) {
            head->steps++;
            if (!((unsigned char)(head->steps & 1))) {
                head->dir_x--;
                head->dir_x &= 0x1F;
            }
            if (head->dir_x == ((signed char) 15) && below > (-32) || head->dir_x == ((signed char) 14))
                head->state.b.rises_left = 0;
        } else if (head->state.b.rises_right) {
            head->steps++;
            if (!((unsigned char)(head->steps & 1))) {
                head->dir_x++;
                head->dir_x &= 0x1F;
            }
            if (head->dir_x == ((signed char) 1) && below > (-32) || head->dir_x == ((signed char) 2))
                head->state.b.rises_right = 0;
        } else {
            if (obj->check_top < 0x200 && (!head->state.b.emerging) && ((unsigned short)(map_attr_at(head->x,
                    head->y + 24, 1).all & 0x20F1))) {
                head->state.b.burrowing = 1;
                head->dir_x = 24;
                utuboros_burst_x = head->x;
                utuboros_burst_y = obj->check_bottom + 24;
            } else if (head->left <= obj->range_left && head->speed_x < 0) {
                if (obj->check_top + 48 > head->bottom)
                    head->state.b.down_to_right = 1;
                else if (obj->check_bottom - 48 < head->bottom)
                    head->state.b.up_to_right = 1;
                else if (below < 0)
                    head->state.b.up_to_right = 1;
                else
                    head->state.b.down_to_right = 1;
                head->state.b.emerging = 0;
            } else if (head->right >= obj->range_right && head->speed_x > 0) {
                if (obj->check_top + 48 > head->bottom)
                    head->state.b.down_to_left = 1;
                else if (obj->check_bottom - 48 < head->bottom)
                    head->state.b.up_to_left = 1;
                else if (below < 0)
                    head->state.b.up_to_left = 1;
                else
                    head->state.b.down_to_left = 1;
                head->state.b.emerging = 0;
            } else if (head->top <= obj->check_top && head->speed_y < 0) {
                if (head->speed_x < 0)
                    head->state.b.dips_left = 1;
                else
                    head->state.b.dips_right = 1;
                head->state.b.emerging = 0;
            } else if (head->y >= obj->check_bottom && head->speed_y > 0) {
                if (head->speed_x < 0)
                    head->state.b.rises_left = 1;
                else
                    head->state.b.rises_right = 1;
                head->state.b.emerging = 0;
            }
            if (head->state.b.emerging && ((unsigned char)(frame_count & 1))) {
                spawner.x = (rand() & 0x1F) + utuboros_burst_x - 16;
                spawner.y = (rand() & 0x1F) + utuboros_burst_y - 16;
                spawner.facing.all = 0;
                spawner.aim_x = 0;
                spawner.aim_y = 0;
                object_spawn(&spawner, OBJ_SMOKE);
            }
        }
        if (!head->state.b.under) {
            head->speed_x = utuboros_moves_x[(head->dir_x) * 2];
            head->speed_y = utuboros_moves_y[(head->dir_x) * 2];
            head->facing.all = (head->speed_x < 0) ? (-128) : (0);
            head->x += head->speed_x;
            head->y += head->speed_y;
            for (i = 55; i > 0; i--) {
                utuboros_trail_x[i] = utuboros_trail_x[i - 1];
                utuboros_trail_y[i] = utuboros_trail_y[i - 1];
                *((unsigned char *)(utuboros_trail_facing + i)) = *((unsigned char *)(utuboros_trail_facing + i - 1));
                *((unsigned char *)(utuboros_trail_dir + i)) = *((unsigned char *)(utuboros_trail_dir + i - 1));
            }
            utuboros_trail_x[0] = head->x;
            utuboros_trail_y[0] = head->y;
            (*(unsigned char *)&utuboros_trail_facing) = head->facing.all;
            (*(unsigned char *)&utuboros_trail_dir) = (unsigned char)head->dir_x;
        }
        switch ((unsigned char)head->dir_x) {
        case 7:
        case 8:
        case 9:
        case 23:
        case 24:
        case 25:
            KEEP(head->frame, &stage_frames[eel_set + 4]);
            break;
        case 5:
        case 6:
        case 10:
        case 11:
        case 21:
        case 22:
        case 26:
        case 27:
            KEEP(head->frame, &stage_frames[eel_set + 3]);
            break;
        case 3:
        case 4:
        case 12:
        case 13:
        case 19:
        case 20:
        case 28:
        case 29:
            KEEP(head->frame, &stage_frames[eel_set + 2]);
            break;
        default:
            if (utuboros_flash)
                KEEP(head->frame, &stage_frames[eel_set + 1]);
            else
                KEEP(head->frame, &stage_frames[eel_set]);
            break;
        }
        object_set_frame(head, HOST(head->frame));
        if (obj->check_bottom + 23 < head->y) {
            if (head->flags.drawn) {
                sound_play(SND_UTUBOROS_WATER);
                shake = 4;
            }
            head->flags.drawn = 0;
        } else {
            if ((!head->flags.drawn) && head->state.b.emerging) {
                sound_play(SND_UTUBOROS_WATER);
                shake = 4;
            }
            head->flags.drawn = 1;
        }
        for (j = 0; j < 6; j++) {
            object_save_box(body[j]);
            body[j]->speed_x = utuboros_trail_x[47 - j * 8] - body[j]->x;
            body[j]->speed_y = utuboros_trail_y[47 - j * 8] - body[j]->y;
            body[j]->x = utuboros_trail_x[47 - j * 8];
            body[j]->y = utuboros_trail_y[47 - j * 8];
            body[j]->facing.all = *((unsigned char *)(utuboros_trail_facing + (47 - j * 8)));
            body[j]->dir_x = *((unsigned char *)(utuboros_trail_dir + (47 - j * 8)));
            switch ((unsigned char)body[j]->dir_x) {
            case 7:
            case 8:
            case 9:
            case 23:
            case 24:
            case 25:
                KEEP(body[j]->frame, &stage_frames[eel_set + 8]);
                break;
            case 5:
            case 6:
            case 10:
            case 11:
            case 21:
            case 22:
            case 26:
            case 27:
                KEEP(body[j]->frame, &stage_frames[eel_set + 7]);
                break;
            case 3:
            case 4:
            case 12:
            case 13:
            case 19:
            case 20:
            case 28:
            case 29:
                KEEP(body[j]->frame, &stage_frames[eel_set + 6]);
                break;
            default:
                KEEP(body[j]->frame, &stage_frames[eel_set + 5]);
                break;
            }
            object_set_frame(body[j], HOST(body[j]->frame));
            if (obj->check_bottom + 23 < body[j]->y) {
                if (body[j]->flags.drawn) {
                    sound_play(SND_UTUBOROS_WATER);
                    shake = 4;
                }
                body[j]->flags.drawn = 0;
                body[j]->speed_x = 0;
                body[j]->speed_y = 0;
            } else {
                if ((!body[j]->flags.drawn) && head->state.b.emerging) {
                    body[j]->speed_x = 0;
                    body[j]->speed_y = 0;
                    sound_play(SND_UTUBOROS_WATER);
                    shake = 4;
                }
                body[j]->flags.drawn = 1;
            }
        }
        /* the tail has the oldest place: _x[55], _y[55], _facing[55], _dir[55] */
        tail->x = utuboros_tail_x;
        tail->y = utuboros_tail_y;
        tail->facing.all = utuboros_tail_facing;
        tail->dir_x = utuboros_tail_dir;
        switch ((unsigned char)tail->dir_x) {
        case 24:
            if (head->state.b.burrowing) {
                KEEP(tail->frame, &stage_frames[eel_set + 13]);
                break;
            }
        case 7:
        case 8:
        case 9:
        case 23:
        case 25:
            KEEP(tail->frame, &stage_frames[eel_set + 12]);
            break;
        case 5:
        case 6:
        case 10:
        case 11:
        case 21:
        case 22:
        case 26:
        case 27:
            KEEP(tail->frame, &stage_frames[eel_set + 11]);
            break;
        case 3:
        case 4:
        case 12:
        case 13:
        case 19:
        case 20:
        case 28:
        case 29:
            KEEP(tail->frame, &stage_frames[eel_set + 10]);
            break;
        default:
            KEEP(tail->frame, &stage_frames[eel_set + 9]);
            break;
        }
        object_set_frame(tail, HOST(tail->frame));
        if (obj->check_bottom + 23 < tail->y) {
            if (tail->flags.drawn) {
                sound_play(SND_UTUBOROS_WATER);
                shake = 4;
            }
            tail->flags.drawn = 0;
        } else {
            if ((!tail->flags.drawn) && head->state.b.emerging) {
                sound_play(SND_UTUBOROS_WATER);
                shake = 4;
            }
            tail->flags.drawn = 1;
        }
        if (head->flags.drawn)
            object_hurt_player(head);
        if (tail->flags.drawn)
            object_hurt_player(tail);
    } else if (head->timer > (short)0) {
        if (head->timer == (short)16)
            object_spawn(tail, OBJ_EXPLOSION);
        else if (head->timer == (short)2)
            object_spawn(head, OBJ_EXPLOSION);
        else if (!((unsigned char)(head->timer & 1)))
            object_spawn(body[7 - (head->timer >> 1)], OBJ_EXPLOSION);
        head->timer--;
    } else {
        pieces = 0;
        if (head->flags.drawn) {
            push_x = 0;
            push_y = 0;
            probe_w = 3;
            pieces++;
            met = layer_render(head, 1, 1);
            head->y += push_y;
            KEEP(head->frame, &stage_frames[eel_set]);
            object_set_frame(head, HOST(head->frame));
            if ((unsigned short)(met & MET_FLOOR)) {
                head->flags.drawn = 0;
                drop_random_item(head);
                object_spawn(head, OBJ_EXPLOSION);
                shake = 4;
            }
        }
        for (j = 0; j < 6; j++) {
            body[j]->flags.solid = 0;
            if (body[j]->flags.drawn) {
                push_x = 0;
                push_y = 0;
                probe_w = 2;
                pieces++;
                met = layer_render(body[j], 1, 3);
                body[j]->x += push_x;
                body[j]->y += push_y;
                KEEP(body[j]->frame, &stage_frames[eel_set + 5]);
                object_set_frame(body[j], HOST(body[j]->frame));
                if ((unsigned short)(met & MET_FLOOR)) {
                    body[j]->flags.drawn = 0;
                    drop_random_item(body[j]);
                    object_spawn(body[j], OBJ_EXPLOSION);
                    shake = 4;
                }
            }
        }
        if (tail->flags.drawn) {
            push_x = 0;
            push_y = 0;
            probe_w = 3;
            pieces++;
            met = layer_render(head, 1, 1);
            tail->y += push_y;
            KEEP(tail->frame, &stage_frames[eel_set + 13]);
            object_set_frame(tail, HOST(tail->frame));
            if ((unsigned short)(met & MET_FLOOR)) {
                tail->flags.drawn = 0;
                drop_random_item(tail);
                object_spawn(tail, OBJ_EXPLOSION);
                shake = 4;
            }
        }
        if (!pieces) {
            *((int *)INTO((stage_scroll + 24))) = utuboros_old_left;
            *((int *)INTO((stage_scroll + 28))) = utuboros_old_right;
            for (i = 0; i < type_slots[obj->type]; i++) {
                FLAGS(&obj[i]) = 0;
                obj[i].state.all = 0;
            }
        }
    }
}
