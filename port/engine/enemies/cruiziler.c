/* Made by tools/port_enemies.py from match/enemies/cruiziler.c: not to be edited. */
/* Cruiziler: a submarine, of eight objects, stage 1's first mid-boss. Its bridge is what X's shots hurt.
 * It throws bombs up from its deck and drops them from its bay, and lets out two Sky Claws (0x22). When
 * the bridge is gone it goes down, breaks through the ground, and comes to rest below. */
#include "enemy.h"

extern int probe_w;                     /* layer_render's probe: w, then dx at 29F230, h 29F25C, dy 29F234 */
extern unsigned short cruiziler_away;   /* out of sight: its colours are to be set again */
extern struct { unsigned short set, band; } type_bands[]; /* per type: its palette set and its band */
extern int shake;                       /* the screen shakes this many frames */
extern int scratch, blob_set, cruiziler_fin_frames[];
extern short object_despawn_off_x(struct object *obj, struct object *group);
extern void palette_set_band(int set, int band, int unused);
extern short spawn_in_view_x(struct object *spot, short again);
extern void cruiziler_burst(int x, int y);
extern unsigned short layer_render();
extern void object_reset(struct object *obj, struct object *spot, int type, struct frame *frame, int hits);
extern void object_save_box(struct object *obj);
extern void object_flash(struct object *obj);
#include "cruiziler.h"

/* its state, each step kept as the next comes */
#define wrecked       s0                /* the bridge is gone: it falls, exploding */
#define aground       s1                /* it grinds through the blocks under it */
#define through       s2                /* it falls again */
#define bounced       s3
#define bounced_twice s4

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
    long bob;
    struct object *wrecked_deck;
    long hit3;
    long left;
    long top;
    long w;
    struct object *deck;
    long hit2;
    long on_y;
    long hit;
    long drop_y;
    unsigned long my_y;
    int last;
    int x;
    struct object *me;
    struct object *belly;
    long h;
    struct object *claw[2];             /* Sky Claws, of three objects each */
    struct object *far_fin;
    struct object *bridge;
    struct object *fin;
    struct object *bay;                 /* under the deck: bombs fall from it */

    me = obj;
    deck = &obj[1];
    belly = &obj[2];
    wrecked_deck = &obj[3];
    bridge = &obj[4];
    fin = &obj[5];
    far_fin = &obj[6];
    bay = &obj[7];
    probe_w = 3;
    push_y = 0;
    push_x = 0;
    claw[0] = &obj[10];
    claw[1] = &obj[13];
    if (object_despawn_off_x(me, NOTHING) != 0)
        cruiziler_away = 1;
    if (cruiziler_away && me->flags.on_screen && 0 != spawn_in_view_x(obj, 1)) {
        scratch = obj->type;
        palette_set_band(type_bands[scratch].set, type_bands[scratch].band, 3);
        palette_set_band(type_bands[scratch].set + 1, type_bands[scratch].band + 1, 3);
        cruiziler_away = 0;
    }
    if (!me->flags.on_screen) {
        if (spawn_in_view_x(obj, 1) != 0) {
            scratch = obj->type;
            palette_set_band(type_bands[scratch].set, type_bands[scratch].band, 3);
            palette_set_band(type_bands[scratch].set + 1, type_bands[scratch].band + 1, 3);
            object_reset(me, obj, 89, &stage_frames[blob_set], 0);
            me->type = obj->type;
            FLAGS_LOW(me) |= F_SOLID | F_DRAWN | F_ON_SCREEN;
            me->state.all = 0;
            me->timer = 40;
            FLAGS_LOW(deck) |= F_SOLID | F_DRAWN;
            deck->type = obj->type;
            deck->steps = 10;
            deck->timer = 8;
            object_set_frame(deck, &stage_frames[blob_set + 1]);
            FLAGS(bay) |= F_DRAWN | F_LIST_2;
            KEEP(bay->frame, &stage_frames[blob_set + 13]);
            belly->flags.drawn = 1;
            object_set_frame(belly, &stage_frames[blob_set + 2]);
            fin->flags.drawn = 1;
            fin->steps = 0;
            object_set_frame(fin, &stage_frames[blob_set + 7]);
            far_fin->flags.drawn = 1;
            far_fin->steps = 0;
            object_set_frame(far_fin, &stage_frames[blob_set + 10]);
            FLAGS_LOW(bridge) |= F_SOLID | F_SHOOTABLE | F_DRAWN;
            bridge->type = obj->type;
            bridge->steps = 0;
            bridge->weapon = 8;
            bridge->hits = 32;
            object_set_frame(bridge, &stage_frames[blob_set + 5]);
        }
    } else if (bridge->hits > (short)0) {
        bridge->steps++;
        if ((unsigned short)(((unsigned short)bridge->steps) & 8))
            KEEP(bridge->frame, &stage_frames[blob_set + 5]);
        else
            KEEP(bridge->frame, &stage_frames[blob_set + 6]);
        KEEP(fin->frame, &stage_frames[blob_set + 7 + cruiziler_fin_frames[fin->steps >> 2]]);
        KEEP(far_fin->frame, &stage_frames[blob_set + 10 + cruiziler_fin_frames[fin->steps >> 2]]);
        fin->steps++;
        if ((short)15 < fin->steps)
            fin->steps = 0;
        bob = 0;
        if (!(me->steps % 3)) {
            switch (me->steps / 3 % 6) {
            case 0:
            case 2:
            case 3:
            case 4:
                bob = 1;
                break;
            }
        }
        if (me->steps >= (short)18)
            bob = -bob;
        me->y += bob;
        me->steps++;
        me->steps %= (short)36;
    } else if (!me->state.b.aground) {
        if (!me->state.b.wrecked) {
            me->state.b.wrecked = 1;
            me->steps = 0;
            me->timer = 0;
            FLAGS(bay) = 0;
            FLAGS(fin) = 0;
            FLAGS(far_fin) = 0;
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
            h = belly->bottom - (top = me->top) + 1;
            long y = rand() % h + top;
            cruiziler_burst(rand() % w + left, y);
        }
        if (me->steps == (short)15) {
            KEEP(wrecked_deck->frame, &stage_frames[blob_set + 4]);
            FLAGS_LOW(wrecked_deck) |= F_SOLID | F_DRAWN;
            wrecked_deck->type = obj->type;
            deck->flags.solid = 0;
            FLAGS(bridge) = 0;
        }
        if (me->steps == (short)45) {
            claw[0]->hits = 0;
            claw[1]->hits = 0;
        }
        hit = (unsigned short)layer_render(belly, 1, 1);
        last = hit;
        hit = last;
        belly->y += push_y;
        me->y = belly->y;
        me->steps++;
        if (hit & MET_FLOOR) {
            me->state.b.aground = 1;
            me->steps = 0;
        }
    } else if (!me->state.b.through) {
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
                me->state.b.through = 1;
                break;
            }
            shake = 8;
            sound_play(SND_CRUIZILER_HIT);
        }
        if (!((unsigned short)(((unsigned short)me->steps) & 7))) {
            left = me->left;
            w = me->right - left + 1;
            top = me->top;
            h = belly->bottom - top + 1;
            long y = rand() % h + top;
            cruiziler_burst(rand() % w + left, y);
        }
    } else if (!me->state.b.bounced) {
        probe_w = 5;
        hit2 = (unsigned short)layer_render(belly, 1, 1);
        belly->y += push_y;
        me->y = belly->y;
        if (player.flags.landed) {
            push_x = 0;
            push_y = 0;
            layer_render(&player, 1, 1);
            player.y += push_y;
            object_set_frame(&player, HOST(player.frame));
        }
        if (0 != ((unsigned char)(hit2 & MET_FLOOR))) {
            belly->speed_y = -8;
            me->state.b.bounced = 1;
            shake = 12;
            sound_play(SND_CRUIZILER_BREAKS);
        }
        me->steps++;
        if (!((unsigned short)(((unsigned short)me->steps) & 3))) {
            left = me->left;
            w = me->right - left + 1;
            top = me->top;
            h = belly->bottom - top + 1;
            long y = rand() % h + top;
            cruiziler_burst(rand() % w + left, y);
        }
    } else if (!me->state.b.bounced_twice) {
        hit3 = (unsigned short)layer_render(belly, 1, 1);
        belly->y += push_y;
        on_y = belly->y;
        me->y = on_y;
        if (hit3 & MET_FLOOR) {
            belly->speed_y = -4;
            me->state.b.bounced_twice = 1;
            KEEP(belly->frame, &stage_frames[3 + blob_set]);
            shake = 8;
            sound_play(SND_CRUIZILER_BREAKS);
        }
    } else {
        layer_render(belly, (short)1, 1);
        belly->y += push_y;
        me->y = belly->y;
    }
    object_save_box(me);
    object_save_box(deck);
    object_save_box(wrecked_deck);
    object_save_box(bridge);
    object_set_frame(me, HOST(me->frame));
    wrecked_deck->x = me->x;
    my_y = me->y;
    wrecked_deck->y = my_y;
    object_set_frame(wrecked_deck, HOST(wrecked_deck->frame));
    deck->x = me->x;
    deck->y = me->y;
    object_set_frame(deck, HOST(deck->frame));
    bay->x = deck->x;
    bay->y = deck->y;
    object_set_frame(bay, HOST(bay->frame));
    belly->x = me->x;
    belly->y = me->y;
    object_set_frame(belly, HOST(belly->frame));
    fin->x = belly->points[4];
    fin->y = belly->points[5];
    object_set_frame(fin, HOST(fin->frame));
    far_fin->x = belly->points[4];
    far_fin->y = belly->points[5];
    object_set_frame(far_fin, HOST(far_fin->frame));
    bridge->x = me->x;
    bridge->y = me->y;
    object_set_frame(bridge, HOST(bridge->frame));
    if (bridge->hits > (short)0) {
        if (deck->steps <= (short)0) {
            if (!((unsigned char)(rand() & 7))) {
                spawner.x = deck->points[4] + (rand() % 3 << 4);
                spawner.y = deck->points[5];
                spawner.facing.all = 0;
                belly = INTO(-((rand() & 7) + 1));    /* only a number here */
                spawner.aim_x = AT(belly);
                spawner.aim_y = -12;
                object_spawn(&spawner, OBJ_CRUIZILER_BOMB);
            }
            deck->steps = 10;
        }
        deck->steps--;
        if (deck->timer <= (short)0) {
            if (!((unsigned char)(rand() & 7))) {
                spawner.x = bay->points[4] + (rand() & 0x1F);
                drop_y = bay->points[5];
                spawner.y = drop_y;
                spawner.facing.all = 0;
                spawner.aim_x = 0;
                spawner.aim_y = 0;
                object_spawn(&spawner, (short)OBJ_CRUIZILER_BOMB);
            }
            deck->timer = 7;
        }
        deck->timer--;
        if (me->timer <= (short)0) {
            if (!((unsigned char)(rand() & 1))) {
                if ((!claw[0]->flags.drawn) || (!claw[1]->flags.drawn)) {
                    h = claw[0]->flags.drawn != 0;      /* the one that is free */
                    claw[h]->type = 34;
                    FLAGS(claw[h]) = F_IN_USE;
                    claw[h]->spawn_x = bridge->points[4];
                    claw[h]->spawn_y = bridge->points[5];
                    claw[h]->spawn_facing = 0;
                    claw[h]->check_top = me->check_top;
                    claw[h]->check_bottom = me->check_bottom;
                    claw[h]->range_left = me->range_left;
                    claw[h]->range_right = me->range_right;
                }
            }
            me->timer = 25;
        }
        me->timer--;
    }
    if (bridge->flags.hurt)
        object_flash(bridge);
}
