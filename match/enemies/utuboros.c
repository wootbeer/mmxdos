/* Utuboros. */
#include "enemy.h"

extern int probe_w;                     /* layer_render's probe: w, then dx at 29F230, h 29F25C, dy 29F234 */
extern int shake;                       /* the screen shakes this many frames */
extern int stage_scroll;                /* -> the stage's scroll: +0x18 its left, +0x1C its right */
extern int utuboros_old_right;          /* the camera's limits before the fight */
extern int type_slots[];                /* objects in a group, by type */
extern unsigned short camera_free;      /* (word) 0 while a fight holds the camera */
extern unsigned short camera_sliding;   /* (word) set while it slides there */
extern struct { unsigned short first, count; } type_bands[]; /* per type: palette_set_band's arguments */
extern int camera_target_x;             /* where the camera slides to, 4 pixels a frame */
extern int utuboros_trail_y[];          /* where the head was, 56 frames back */
extern char utuboros_trail_facing[], utuboros_trail_dir[];
extern int eel_set, utuboros_old_left, utuboros_flash, utuboros_burst_x, utuboros_burst_y,
        dword_2B283C, dword_2B275C, scratch, utuboros_trail_x[], data_140648[], data_14064C[];
extern unsigned char frame_count, byte_2B28AF, byte_2B2877;
extern unsigned short layer_render(struct object *obj, int layer, int flags);
extern void drop_random_item(struct object *obj);
extern void utuboros_trail_start(struct object *obj);
extern void object_save_box(struct object *obj);
extern short object_hurt_player(struct object *obj);
extern void palette_set_band(int band, int count, int set);
extern void object_reset(struct object *obj, struct object *spot, int type, struct frame *frame, int hits);

/* fills the trail its body follows */
void utuboros_trail_start(struct object *obj)
{
    long n3;
    long n;
    long i;

    n = obj->x - obj->speed_x;
    n3 = obj->y - obj->speed_y;
    for (i = 55; i >= 0; i--) {
        utuboros_trail_x[i] = n;
        utuboros_trail_y[i] = n3;
        *((unsigned char *)(utuboros_trail_facing + i)) = obj->facing.all;
        *((unsigned char *)(utuboros_trail_dir + i)) = (unsigned char)obj->dir_x;
        n -= obj->speed_x;
        n3 -= obj->speed_y;
    }
}

void enemy_5A_utuboros(struct object *obj)
{
    long count;
    struct object *me;
    struct object *at[6];
    long dist;
    unsigned short hit;
    struct object *base;
    long j;
    long i;

    base = obj;
    me = &obj[7];
    for (i = 0; i < 6; i++)
        at[i] = &(&obj[i])[1];
    if (!me->flags.on_screen) {
        if (player.x >= obj->range_left && player.y >= obj->check_top && player.x <= obj->range_right
                && player.y <= obj->check_bottom) {
            scratch = obj->type;
            palette_set_band(type_bands[scratch].first, type_bands[scratch].count, 3);
            object_reset(me, obj, 90, &stage_frames[eel_set], 72);
            FLAGS_LOW(me) |= F_SHOOTABLE | F_ON_SCREEN;
            me->state.all = 0;
            me->weapon = 6;
            me->hits = 72;
            me->damage = 4;
            me->dir_x = 14;
            me->speed_x = data_140648[(me->dir_x) * 2];
            me->speed_y = data_14064C[(me->dir_x) * 2];
            me->facing.all = 0x80;
            me->steps = 0;
            me->timer = 8;
            object_set_frame(me, &stage_frames[eel_set]);
            utuboros_flash = 0;
            utuboros_trail_start(me);
            for (j = 0; j < 6; j++) {
                at[j]->type = obj->type;
                FLAGS_LOW(at[j]) |= F_SOLID | F_SHOOTABLE;
                at[j]->state.all = 0;
                at[j]->weapon = 0;
                at[j]->hits = 1;
            }
            base->flags.shootable = 1;
            base->state.all = 0;
            base->weapon = 6;
            base->hits = 72;
            base->damage = 4;
            me->state.b.s15 = 1;
            utuboros_old_left = *((int *)(stage_scroll + 24));
            utuboros_old_right = *((int *)(stage_scroll + 28));
            camera_sliding = 1;
            camera_free = 0;
            camera_target_x = obj->range_left - 80;
        }
    } else if (base->hits + me->hits > 72) {
        if ((me->flags.hurt || base->flags.hurt) && (!utuboros_flash)) {
            utuboros_flash = 8;
            sound_play(SND_UTUBOROS_HURT);
        } else if (utuboros_flash)
            utuboros_flash--;
        if (me->state.b.s15 && (!camera_sliding)) {
            me->state.b.s15 = 0;
            *((int *)(stage_scroll + 24)) = obj->range_left - 80;
            *((int *)(stage_scroll + 28)) = obj->range_right + 81;
            camera_free = 1;
        }
        dist = player.y - me->y;
        if (me->state.b.s9) {
            if ((unsigned char)(frame_count & 1)) {
                spawner.x = (rand() & 0x1F) + utuboros_burst_x - 16;
                spawner.y = (rand() & 0x1F) + utuboros_burst_y - 16;
                spawner.facing.all = 0;
                spawner.aim_x = 0;
                spawner.aim_y = 0;
                object_spawn(&spawner, OBJ_SMOKE);
            }
            if (obj->check_bottom + 23 < base->y) {
                *((unsigned char *)(((char *)(&me->state)) + 1)) &= ~6;
                me->state.b.s10 = 1;
                me->steps = 100;
            }
        } else if (me->state.b.s10) {
            me->steps--;
            if (me->steps == (short)32) {
                if (obj->range_right + obj->range_left >> 1 > player.x) {
                    me->dir_x = 2;
                    me->facing.all = 0;
                    me->x = obj->range_left + 32;
                } else {
                    me->dir_x = 14;
                    me->facing.all = 0x80;
                    me->x = obj->range_right - 32;
                }
                me->y = obj->check_bottom + 24;
                me->speed_x = data_140648[(me->dir_x) * 2];
                me->speed_y = data_14064C[(me->dir_x) * 2];
                object_set_frame(me, &stage_frames[eel_set]);
                utuboros_trail_start(me);
                utuboros_flash = 0;
                utuboros_burst_x = me->x;
                utuboros_burst_y = me->y;
            } else if (me->steps < (short)32 && ((unsigned char)(frame_count & 1))) {
                spawner.x = (rand() & 0x1F) + utuboros_burst_x - 16;
                spawner.y = (rand() & 0x1F) + utuboros_burst_y - 16;
                spawner.facing.all = 0;
                spawner.aim_x = 0;
                spawner.aim_y = 0;
                object_spawn(&spawner, OBJ_SMOKE);
            }
            if (me->steps <= (short)0)
                me->state.all = 0x800;
        } else if (me->state.b.s0) {
            me->steps++;
            if (!((unsigned char)(me->steps & 1))) {
                me->dir_x--;
                me->dir_x &= 0x1F;
            }
            if (me->dir_x == ((signed char) 2) && dist < (-32) || me->dir_x == ((signed char) 1)
                    && dist < 0 || me->dir_x == ((signed char) 31) && dist < 32
                    || me->dir_x == ((signed char) 30))
                me->state.b.s0 = 0;
        } else if (me->state.b.s1) {
            me->steps++;
            if (!((unsigned char)(me->steps & 1))) {
                me->dir_x++;
                me->dir_x &= 0x1F;
            }
            if (me->dir_x == ((signed char) 30) && dist > 32 || me->dir_x == ((signed char) 31)
                    && dist > 0 || me->dir_x == ((signed char) 1) && dist > (-32)
                    || me->dir_x == ((signed char) 2))
                me->state.b.s1 = 0;
        } else if (me->state.b.s2) {
            me->steps++;
            if (!((unsigned char)(me->steps & 1))) {
                me->dir_x++;
                me->dir_x &= 0x1F;
            }
            if (me->dir_x == ((signed char) 14) && dist < (-32) || me->dir_x == ((signed char) 15)
                    && dist < 0 || me->dir_x == ((signed char) 17) && dist < 32
                    || me->dir_x == ((signed char) 18))
                me->state.b.s2 = 0;
        } else if (me->state.b.s3) {
            me->steps++;
            if (!((unsigned char)(me->steps & 1))) {
                me->dir_x--;
                me->dir_x &= 0x1F;
            }
            if (me->dir_x == ((signed char) 18) && dist > 32 || me->dir_x == ((signed char) 17)
                    && dist > 0 || me->dir_x == ((signed char) 15) && dist > (-32)
                    || me->dir_x == ((signed char) 14))
                me->state.b.s3 = 0;
        } else if (me->state.b.s5) {
            me->steps++;
            if (!((unsigned char)(me->steps & 1))) {
                me->dir_x++;
                me->dir_x &= 0x1F;
            }
            if (me->dir_x == ((signed char) 17) && dist < 32 || me->dir_x == ((signed char) 18))
                me->state.b.s5 = 0;
        } else if (me->state.b.s4) {
            me->steps++;
            if (!((unsigned char)(me->steps & 1))) {
                me->dir_x--;
                me->dir_x &= 0x1F;
            }
            if (me->dir_x == ((signed char) 31) && dist < 32 || me->dir_x == ((signed char) 30))
                me->state.b.s4 = 0;
        } else if (me->state.b.s7) {
            me->steps++;
            if (!((unsigned char)(me->steps & 1))) {
                me->dir_x--;
                me->dir_x &= 0x1F;
            }
            if (me->dir_x == ((signed char) 15) && dist > (-32) || me->dir_x == ((signed char) 14))
                me->state.b.s7 = 0;
        } else if (me->state.b.s6) {
            me->steps++;
            if (!((unsigned char)(me->steps & 1))) {
                me->dir_x++;
                me->dir_x &= 0x1F;
            }
            if (me->dir_x == ((signed char) 1) && dist > (-32) || me->dir_x == ((signed char) 2))
                me->state.b.s6 = 0;
        } else {
            if (obj->check_top < 0x200 && (!me->state.b.s11) && ((unsigned short)(map_attr_at(me->x,
                    me->y + 24, 1).all & 0x20F1))) {
                me->state.b.s9 = 1;
                me->dir_x = 24;
                utuboros_burst_x = me->x;
                utuboros_burst_y = obj->check_bottom + 24;
            } else if (me->left <= obj->range_left && me->speed_x < 0) {
                if (obj->check_top + 48 > me->bottom)
                    me->state.b.s1 = 1;
                else if (obj->check_bottom - 48 < me->bottom)
                    me->state.b.s0 = 1;
                else if (dist < 0)
                    me->state.b.s0 = 1;
                else
                    me->state.b.s1 = 1;
                me->state.b.s11 = 0;
            } else if (me->right >= obj->range_right && me->speed_x > 0) {
                if (obj->check_top + 48 > me->bottom)
                    me->state.b.s3 = 1;
                else if (obj->check_bottom - 48 < me->bottom)
                    me->state.b.s2 = 1;
                else if (dist < 0)
                    me->state.b.s2 = 1;
                else
                    me->state.b.s3 = 1;
                me->state.b.s11 = 0;
            } else if (me->top <= obj->check_top && me->speed_y < 0) {
                if (me->speed_x < 0)
                    me->state.b.s5 = 1;
                else
                    me->state.b.s4 = 1;
                me->state.b.s11 = 0;
            } else if (me->y >= obj->check_bottom && me->speed_y > 0) {
                if (me->speed_x < 0)
                    me->state.b.s7 = 1;
                else
                    me->state.b.s6 = 1;
                me->state.b.s11 = 0;
            }
            if (me->state.b.s11 && ((unsigned char)(frame_count & 1))) {
                spawner.x = (rand() & 0x1F) + utuboros_burst_x - 16;
                spawner.y = (rand() & 0x1F) + utuboros_burst_y - 16;
                spawner.facing.all = 0;
                spawner.aim_x = 0;
                spawner.aim_y = 0;
                object_spawn(&spawner, OBJ_SMOKE);
            }
        }
        if (!me->state.b.s10) {
            me->speed_x = data_140648[(me->dir_x) * 2];
            me->speed_y = data_14064C[(me->dir_x) * 2];
            me->facing.all = (me->speed_x < 0) ? (-128) : (0);
            me->x += me->speed_x;
            me->y += me->speed_y;
            for (i = 55; i > 0; i--) {
                utuboros_trail_x[i] = utuboros_trail_x[i - 1];
                utuboros_trail_y[i] = utuboros_trail_y[i - 1];
                *((unsigned char *)(utuboros_trail_facing + i)) = *((unsigned char *)(utuboros_trail_facing + i - 1));
                *((unsigned char *)(utuboros_trail_dir + i)) = *((unsigned char *)(utuboros_trail_dir + i - 1));
            }
            utuboros_trail_x[0] = me->x;
            utuboros_trail_y[0] = me->y;
            (*(unsigned char *)&utuboros_trail_facing) = me->facing.all;
            (*(unsigned char *)&utuboros_trail_dir) = (unsigned char)me->dir_x;
        }
        switch ((unsigned char)me->dir_x) {
        case 7:
        case 8:
        case 9:
        case 23:
        case 24:
        case 25:
            me->frame = &stage_frames[eel_set + 4];
            break;
        case 5:
        case 6:
        case 10:
        case 11:
        case 21:
        case 22:
        case 26:
        case 27:
            me->frame = &stage_frames[eel_set + 3];
            break;
        case 3:
        case 4:
        case 12:
        case 13:
        case 19:
        case 20:
        case 28:
        case 29:
            me->frame = &stage_frames[eel_set + 2];
            break;
        default:
            if (utuboros_flash)
                me->frame = &stage_frames[eel_set + 1];
            else
                me->frame = &stage_frames[eel_set];
            break;
        }
        object_set_frame(me, me->frame);
        if (obj->check_bottom + 23 < me->y) {
            if (me->flags.drawn) {
                sound_play(SND_UTUBOROS_WATER);
                shake = 4;
            }
            me->flags.drawn = 0;
        } else {
            if ((!me->flags.drawn) && me->state.b.s11) {
                sound_play(SND_UTUBOROS_WATER);
                shake = 4;
            }
            me->flags.drawn = 1;
        }
        for (j = 0; j < 6; j++) {
            object_save_box(at[j]);
            at[j]->speed_x = utuboros_trail_x[47 - j * 8] - at[j]->x;
            at[j]->speed_y = utuboros_trail_y[47 - j * 8] - at[j]->y;
            at[j]->x = utuboros_trail_x[47 - j * 8];
            at[j]->y = utuboros_trail_y[47 - j * 8];
            at[j]->facing.all = *((unsigned char *)(utuboros_trail_facing + (47 - j * 8)));
            at[j]->dir_x = *((unsigned char *)(utuboros_trail_dir + (47 - j * 8)));
            switch ((unsigned char)at[j]->dir_x) {
            case 7:
            case 8:
            case 9:
            case 23:
            case 24:
            case 25:
                at[j]->frame = &stage_frames[eel_set + 8];
                break;
            case 5:
            case 6:
            case 10:
            case 11:
            case 21:
            case 22:
            case 26:
            case 27:
                at[j]->frame = &stage_frames[eel_set + 7];
                break;
            case 3:
            case 4:
            case 12:
            case 13:
            case 19:
            case 20:
            case 28:
            case 29:
                at[j]->frame = &stage_frames[eel_set + 6];
                break;
            default:
                at[j]->frame = &stage_frames[eel_set + 5];
                break;
            }
            object_set_frame(at[j], at[j]->frame);
            if (obj->check_bottom + 23 < at[j]->y) {
                if (at[j]->flags.drawn) {
                    sound_play(SND_UTUBOROS_WATER);
                    shake = 4;
                }
                at[j]->flags.drawn = 0;
                at[j]->speed_x = 0;
                at[j]->speed_y = 0;
            } else {
                if ((!at[j]->flags.drawn) && me->state.b.s11) {
                    at[j]->speed_x = 0;
                    at[j]->speed_y = 0;
                    sound_play(SND_UTUBOROS_WATER);
                    shake = 4;
                }
                at[j]->flags.drawn = 1;
            }
        }
        /* the oldest place: _x[55], _y[55], _facing[55], _dir[55] */
        base->x = dword_2B283C;
        base->y = dword_2B275C;
        base->facing.all = byte_2B28AF;
        base->dir_x = byte_2B2877;
        switch ((unsigned char)base->dir_x) {
        case 24:
            if (me->state.b.s9) {
                base->frame = &stage_frames[eel_set + 13];
                break;
            }
        case 7:
        case 8:
        case 9:
        case 23:
        case 25:
            base->frame = &stage_frames[eel_set + 12];
            break;
        case 5:
        case 6:
        case 10:
        case 11:
        case 21:
        case 22:
        case 26:
        case 27:
            base->frame = &stage_frames[eel_set + 11];
            break;
        case 3:
        case 4:
        case 12:
        case 13:
        case 19:
        case 20:
        case 28:
        case 29:
            base->frame = &stage_frames[eel_set + 10];
            break;
        default:
            base->frame = &stage_frames[eel_set + 9];
            break;
        }
        object_set_frame(base, base->frame);
        if (obj->check_bottom + 23 < base->y) {
            if (base->flags.drawn) {
                sound_play(SND_UTUBOROS_WATER);
                shake = 4;
            }
            base->flags.drawn = 0;
        } else {
            if ((!base->flags.drawn) && me->state.b.s11) {
                sound_play(SND_UTUBOROS_WATER);
                shake = 4;
            }
            base->flags.drawn = 1;
        }
        if (me->flags.drawn)
            object_hurt_player(me);
        if (base->flags.drawn)
            object_hurt_player(base);
    } else if (me->timer > (short)0) {
        if (me->timer == (short)16)
            object_spawn(base, OBJ_EXPLOSION);
        else if (me->timer == (short)2)
            object_spawn(me, OBJ_EXPLOSION);
        else if (!((unsigned char)(me->timer & 1)))
            object_spawn(at[7 - (me->timer >> 1)], OBJ_EXPLOSION);
        me->timer--;
    } else {
        count = 0;
        if (me->flags.drawn) {
            push_x = 0;
            push_y = 0;
            probe_w = 3;
            count++;
            hit = layer_render(me, 1, 1);
            me->y += push_y;
            me->frame = &stage_frames[eel_set];
            object_set_frame(me, me->frame);
            if ((unsigned short)(hit & MET_FLOOR)) {
                me->flags.drawn = 0;
                drop_random_item(me);
                object_spawn(me, OBJ_EXPLOSION);
                shake = 4;
            }
        }
        for (j = 0; j < 6; j++) {
            at[j]->flags.solid = 0;
            if (at[j]->flags.drawn) {
                push_x = 0;
                push_y = 0;
                probe_w = 2;
                count++;
                hit = layer_render(at[j], 1, 3);
                at[j]->x += push_x;
                at[j]->y += push_y;
                at[j]->frame = &stage_frames[eel_set + 5];
                object_set_frame(at[j], at[j]->frame);
                if ((unsigned short)(hit & MET_FLOOR)) {
                    at[j]->flags.drawn = 0;
                    drop_random_item(at[j]);
                    object_spawn(at[j], OBJ_EXPLOSION);
                    shake = 4;
                }
            }
        }
        if (base->flags.drawn) {
            push_x = 0;
            push_y = 0;
            probe_w = 3;
            count++;
            hit = layer_render(me, 1, 1);
            base->y += push_y;
            base->frame = &stage_frames[eel_set + 13];
            object_set_frame(base, base->frame);
            if ((unsigned short)(hit & MET_FLOOR)) {
                base->flags.drawn = 0;
                drop_random_item(base);
                object_spawn(base, OBJ_EXPLOSION);
                shake = 4;
            }
        }
        if (!count) {
            *((int *)(stage_scroll + 24)) = utuboros_old_left;
            *((int *)(stage_scroll + 28)) = utuboros_old_right;
            for (i = 0; i < type_slots[obj->type]; i++) {
                FLAGS(&obj[i]) = 0;
                obj[i].state.all = 0;
            }
        }
    }
}
