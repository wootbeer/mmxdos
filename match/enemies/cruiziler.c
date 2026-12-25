/* Cruiziler. */
#include "enemy.h"

extern int probe_w;                     /* layer_render's probe: w, then dx at 29F230, h 29F25C, dy 29F234 */
extern unsigned short cruiziler_away;   /* out of sight: its colours are to be set again */
extern struct { unsigned short first, count; } type_bands[]; /* per type: palette_set_band's arguments */
extern int shake;                       /* the screen shakes this many frames */
extern int scratch, blob_set, dword_140634[];
extern short object_despawn_off_x(struct object *obj, struct object *group);
extern void palette_set_band(int band, int count, int set);
extern short spawn_in_view_x(struct object *spot, short again);
extern void cruiziler_burst(int x, int y);
extern unsigned short layer_render();
extern void object_reset(struct object *obj, struct object *spot, int type, struct frame *frame, int hits);
extern void object_save_box(struct object *obj);
extern void object_flash(struct object *obj);

/* an explosion at x, y */
void cruiziler_burst(int x, int y)
{
    spawner.x = x;
    spawner.y = y;
    spawner.facing.b.left = 0;
    object_spawn(&spawner, OBJ_EXPLOSION);
}

void enemy_59_cruiziler(struct object *obj)
{
    long n;
    struct object *part3;
    long hit3;
    long left;
    long top;
    long w;
    struct object *part1;
    long hit2;
    long on_y;
    long hit;
    long drop_y;
    unsigned long my_y;
    int last;
    int x;
    struct object *me;
    struct object *part2;
    long h;
    struct object *at[2];
    struct object *part6;
    struct object *part4;
    struct object *part5;
    struct object *part7;

    me = obj;
    part1 = &obj[1];
    part2 = &obj[2];
    part3 = &obj[3];
    part4 = &obj[4];
    part5 = &obj[5];
    part6 = &obj[6];
    part7 = &obj[7];
    probe_w = 3;
    push_y = 0;
    push_x = 0;
    at[0] = &obj[10];
    at[1] = &obj[13];
    if (object_despawn_off_x(me, 0) != 0)
        cruiziler_away = 1;
    if (cruiziler_away && me->flags.on_screen && 0 != spawn_in_view_x(obj, 1)) {
        scratch = obj->type;
        palette_set_band(type_bands[scratch].first, type_bands[scratch].count, 3);
        palette_set_band(type_bands[scratch].first + 1, type_bands[scratch].count + 1, 3);
        cruiziler_away = 0;
    }
    if (!me->flags.on_screen) {
        if (spawn_in_view_x(obj, 1) != 0) {
            scratch = obj->type;
            palette_set_band(type_bands[scratch].first, type_bands[scratch].count, 3);
            palette_set_band(type_bands[scratch].first + 1, type_bands[scratch].count + 1, 3);
            object_reset(me, obj, 89, &stage_frames[blob_set], 0);
            me->type = obj->type;
            FLAGS_LOW(me) |= F_SOLID | F_DRAWN | F_ON_SCREEN;
            me->state.all = 0;
            me->timer = 40;
            FLAGS_LOW(part1) |= F_SOLID | F_DRAWN;
            part1->type = obj->type;
            part1->steps = 10;
            part1->timer = 8;
            object_set_frame(part1, &stage_frames[blob_set + 1]);
            FLAGS(part7) |= F_DRAWN | F_LIST_2;
            part7->frame = &stage_frames[blob_set + 13];
            part2->flags.drawn = 1;
            object_set_frame(part2, &stage_frames[blob_set + 2]);
            part5->flags.drawn = 1;
            part5->steps = 0;
            object_set_frame(part5, &stage_frames[blob_set + 7]);
            part6->flags.drawn = 1;
            part6->steps = 0;
            object_set_frame(part6, &stage_frames[blob_set + 10]);
            FLAGS_LOW(part4) |= F_SOLID | F_SHOOTABLE | F_DRAWN;
            part4->type = obj->type;
            part4->steps = 0;
            part4->weapon = 8;
            part4->hits = 32;
            object_set_frame(part4, &stage_frames[blob_set + 5]);
        }
    } else if (part4->hits > (short)0) {
        part4->steps++;
        if ((unsigned short)(((unsigned short)part4->steps) & 8))
            part4->frame = &stage_frames[blob_set + 5];
        else
            part4->frame = &stage_frames[blob_set + 6];
        part5->frame = &stage_frames[blob_set + 7 + dword_140634[part5->steps >> 2]];
        part6->frame = &stage_frames[blob_set + 10 + dword_140634[part5->steps >> 2]];
        part5->steps++;
        if ((short)15 < part5->steps)
            part5->steps = 0;
        n = 0;
        if (!(me->steps % 3)) {
            switch (me->steps / 3 % 6) {
            case 0:
            case 2:
            case 3:
            case 4:
                n = 1;
                break;
            }
        }
        if (me->steps >= (short)18)
            n = -n;
        me->y += n;
        me->steps++;
        me->steps %= (short)36;
    } else if (!me->state.b.s1) {
        if (!me->state.b.s0) {
            me->state.b.s0 = 1;
            me->steps = 0;
            me->timer = 0;
            FLAGS(part7) = 0;
            FLAGS(part5) = 0;
            FLAGS(part6) = 0;
            sound_play(SND_SUB_BLAST);
        }
        if (me->steps == (short)0)
            cruiziler_burst(me->left, me->top);
        else if (me->steps == (short)3)
            cruiziler_burst(30 + me->left, me->top);
        else if (me->steps == (short)6)
            cruiziler_burst(me->left + 60, me->top);
        else if (!((unsigned short)(((unsigned short)me->steps) & 7))) {
            left = me->left;
            w = me->right - left + 1;
            h = part2->bottom - (top = me->top) + 1;
            cruiziler_burst(rand() % w + left, rand() % h + top);
        }
        if (me->steps == (short)15) {
            part3->frame = &stage_frames[blob_set + 4];
            FLAGS_LOW(part3) |= F_SOLID | F_DRAWN;
            part3->type = obj->type;
            part1->flags.solid = 0;
            FLAGS(part4) = 0;
        }
        if (me->steps == (short)45) {
            at[0]->hits = 0;
            at[1]->hits = 0;
        }
        hit = (unsigned short)layer_render(part2, 1, 1);
        last = hit;
        hit = last;
        part2->y += push_y;
        me->y = part2->y;
        me->steps++;
        if (hit & MET_FLOOR) {
            me->state.b.s1 = 1;
            me->steps = 0;
        }
    } else if (!me->state.b.s2) {
        me->steps++;
        if (!((unsigned short)(((unsigned short)me->steps) & 1)))
            me->y += 2;
        else
            me->y--;
        if (((unsigned short)map_get_block(0x1500, me->y + 16, 1)) != (unsigned short)0xFB) {
            for (x = 0x1500; x != 0x15E0; x += 16)
                map_set_block(x, me->y + 16, 1, (short)0xFB);
            switch (map_get_block(0x1500, me->y + 32, 1)) {
            case 0xFB:
                me->state.b.s2 = 1;
                break;
            }
            shake = 8;
            sound_play(SND_CRUIZILER_HIT);
        }
        if (!((unsigned short)(((unsigned short)me->steps) & 7))) {
            left = me->left;
            w = me->right - left + 1;
            top = me->top;
            h = part2->bottom - top + 1;
            cruiziler_burst(rand() % w + left, rand() % h + top);
        }
    } else if (!me->state.b.s3) {
        probe_w = 5;
        hit2 = (unsigned short)layer_render(part2, 1, 1);
        part2->y += push_y;
        me->y = part2->y;
        if (player.flags.landed) {
            push_x = 0;
            push_y = 0;
            layer_render(&player, 1, 1);
            player.y += push_y;
            object_set_frame(&player, player.frame);
        }
        if (0 != ((unsigned char)(hit2 & MET_FLOOR))) {
            part2->speed_y = -8;
            me->state.b.s3 = 1;
            shake = 12;
            sound_play(SND_CRUIZILER_BREAKS);
        }
        me->steps++;
        if (!((unsigned short)(((unsigned short)me->steps) & 3))) {
            left = me->left;
            w = me->right - left + 1;
            top = me->top;
            h = part2->bottom - top + 1;
            cruiziler_burst(rand() % w + left, rand() % h + top);
        }
    } else if (!me->state.b.s4) {
        hit3 = (unsigned short)layer_render(part2, 1, 1);
        part2->y += push_y;
        on_y = part2->y;
        me->y = on_y;
        if (hit3 & 4) {
            part2->speed_y = -4;
            me->state.b.s4 = 1;
            part2->frame = &stage_frames[3 + blob_set];
            shake = 8;
            sound_play(SND_CRUIZILER_BREAKS);
        }
    } else {
        layer_render(part2, (short)1, 1);
        part2->y += push_y;
        me->y = part2->y;
    }
    object_save_box(me);
    object_save_box(part1);
    object_save_box(part3);
    object_save_box(part4);
    object_set_frame(me, me->frame);
    part3->x = me->x;
    my_y = me->y;
    part3->y = my_y;
    object_set_frame(part3, part3->frame);
    part1->x = me->x;
    part1->y = me->y;
    object_set_frame(part1, part1->frame);
    part7->x = part1->x;
    part7->y = part1->y;
    object_set_frame(part7, part7->frame);
    part2->x = me->x;
    part2->y = me->y;
    object_set_frame(part2, part2->frame);
    part5->x = part2->boxes[4];
    part5->y = part2->boxes[5];
    object_set_frame(part5, part5->frame);
    part6->x = part2->boxes[4];
    part6->y = part2->boxes[5];
    object_set_frame(part6, part6->frame);
    part4->x = me->x;
    part4->y = me->y;
    object_set_frame(part4, part4->frame);
    if (part4->hits > (short)0) {
        if (part1->steps <= (short)0) {
            if (!((unsigned char)(rand() & 7))) {
                spawner.x = part1->boxes[4] + (rand() % 3 << 4);
                spawner.y = part1->boxes[5];
                spawner.facing.all = 0;
                part2 = -((rand() & 7) + 1);
                spawner.aim_x = part2;
                spawner.aim_y = -12;
                object_spawn(&spawner, OBJ_CRUIZILER_BOMB);
            }
            part1->steps = 10;
        }
        part1->steps--;
        if (part1->timer <= (short)0) {
            if (!((unsigned char)(rand() & 7))) {
                spawner.x = part7->boxes[4] + (rand() & 0x1F);
                drop_y = part7->boxes[5];
                spawner.y = drop_y;
                spawner.facing.all = 0;
                spawner.aim_x = 0;
                spawner.aim_y = 0;
                object_spawn(&spawner, (short)OBJ_CRUIZILER_BOMB);
            }
            part1->timer = 7;
        }
        part1->timer--;
        if (me->timer <= (short)0) {
            if (!((unsigned char)(rand() & 1))) {
                if ((!at[0]->flags.drawn) || (!at[1]->flags.drawn)) {
                    h = at[0]->flags.drawn != 0;
                    at[h]->type = 34;
                    FLAGS(at[h]) = F_IN_USE;
                    at[h]->spawn_x = part4->boxes[4];
                    at[h]->spawn_y = part4->boxes[5];
                    at[h]->spawn_facing = 0;
                    at[h]->check_top = me->check_top;
                    at[h]->check_bottom = me->check_bottom;
                    at[h]->range_left = me->range_left;
                    at[h]->range_right = me->range_right;
                }
            }
            me->timer = 25;
        }
        me->timer--;
    }
    if (part4->flags.hurt)
        object_flash(part4);
}
