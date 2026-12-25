/* Rocky: digs its tunnel as it goes, in the map; its spikes kill at once. */
#include "enemy.h"

extern int shake;                       /* the screen shakes this many frames */
extern struct { unsigned short first, count; } type_bands[]; /* per type: palette_set_band's arguments */
extern int probe_h, probe_dy, rocky_set, scratch, data_140B24[];
extern long rocky_can_dig(int x, int y);
extern int rocky_dug(int x, int y);
extern void rocky_dig(long a, long b, long c);
extern unsigned short layer_render(struct object *obj, int layer, int flags);
extern short object_hurt_player(struct object *obj);
extern short hitbox_collide(struct object *a, struct object *b);
extern void palette_set_band(int band, int count, int set);
extern void object_reset(struct object *obj, struct object *spot, int type, struct frame *frame, int hits);
extern short spawn_in_view(struct object *spot);
extern void object_flash(struct object *obj);

/* whether the block at x, y is one it digs */
long rocky_can_dig(int x, int y)
{
    long block;

    block = map_get_block(x, y, 1);
    if (block >= 0xC2 && block <= 0xC9 || block >= 0x130 && block <= 0x135 || block == 0x141
            || block == 0x142)
        return 1;
    return 0;
}

/* whether it's dug already */
int rocky_dug(int x, int y)
{
    long block;

    block = (unsigned short)map_get_block(x, y, 1);
    if (block >= 0xC2 && block <= 0xC9 || block >= 0x130 && block <= 0x139 || block == 0x124
            || block == 0x141 || block == 0x142 || block == 0x145)
        return 1;
    return 0;
}

/* the block at x, y, dug, by what's around it */
void rocky_dig(long a, long b, long c)
{
    long got;
    long got2;
    long got3;
    long got4;
    long n;

    got = rocky_can_dig(a - 16, b);
    got2 = rocky_can_dig(a + 16, b);
    got3 = rocky_can_dig(a, b - 16);
    got4 = rocky_can_dig(a, b + 16);
    c = c - 3 & (~15);
    if (b > c) {
        if (map_get_block(a, b - 16, 1) == 0 && rocky_can_dig(a, b)) {
            n = map_get_block(a - 16, b, 1);
            if (n >= 0x13E && n <= 0x140) {
                n++;
                if (n == 0x141)
                    n = 0x13E;
            } else {
                n = 0x140;
            }
            map_set_block(a, b, 1, (unsigned short)n);
        }
    } else if (!rocky_dug(a, b)) {
        if (got && got3)
            n = 0x256;
        else if (got2 && got3)
            n = 0x252;
        else if (got2 && got4)
            n = 0x25A;
        else if (got && got4)
            n = 0x259;
        else if (got)
            n = 0x257;
        else if (got2)
            n = 0x25B;
        else if (got3)
            n = 0x251;
        else
            n = 0;
        if (got4)
            n = -1;
        if (n >= 0)
            map_set_block(a, b, 1, (unsigned short)n);
    }
}

/* digs its tunnel as it goes, in the map; its spikes kill at once */
void enemy_5C_rocky(struct object *obj)
{
    struct object *me;
    long left;
    long right;
    long top;
    long bottom;
    long n;
    long n3;
    long i;
    long n7;
    long n8;
    long hit;

    me = obj;
    probe_h = 2;
    probe_dy = -2;
    if (!me->flags.on_screen) {
        if (spawn_in_view(me) != 0) {
            scratch = me->type;
            palette_set_band(type_bands[scratch].first, type_bands[scratch].count, 3);
            object_reset(me, me, 92, &stage_frames[rocky_set], 40);
            FLAGS_LOW(me) |= F_SHOOTABLE | F_DRAWN | F_ON_SCREEN;
            me->steps = 1;
            me->timer = 0;
            me->speed_x = 0;
            me->speed_y = 0;
            me->weapon = 9;
            me->damage = 2;
            object_set_frame(me, me->frame);
        }
    } else if (!me->state.b.s0) {
        if (player.y >= me->top)
            me->state.b.s0 = 1;
    } else if ((!me->state.b.s1) && me->hits > (short)0) {
        for (n = me->boxes[0] & (~15); n <= me->boxes[1]; n += 16) {
            for (n3 = me->boxes[2] & (~15); n3 <= me->boxes[3]; n3 += 16) {
                if (rocky_can_dig(n, n3)) {
                    for (i = 0; i < 3; i++) {
                        spawner.x = (rand() & 0xF) + n - 8;
                        spawner.y = (rand() & 0xF) + n3 - 8;
                        spawner.aim_x = (rand() & 7) - 3;
                        spawner.aim_y = (rand() & 3) - 3;
                        spawner.frame = &stage_frames[rocky_set + 4 + i];
                        object_spawn(&spawner, OBJ_DEBRIS_FALLING);
                    }
                    if (!shake)
                        shake = 15;
                }
                if (rocky_dug(n, n3))
                    map_set_block(n, n3, 1, 0);
            }
        }
        object_set_frame(me, me->frame);
        left = me->boxes[0] - 16 & (~15);
        right = me->boxes[1] + 32 & (~15);
        top = me->boxes[2] - 16 & (~15);
        bottom = me->boxes[3] + 32 & (~15);
        for (n7 = left; n7 <= right; n7 += 16) {
            for (n8 = top; n8 <= bottom; n8 += 16) {
                if (n7 >= me->range_left && n7 <= me->range_right && n8 >= me->check_top
                        && n8 <= me->check_bottom)
                    rocky_dig(n7, n8, me->bottom);
            }
        }
        me->steps++;
        if (me->steps > (short)11)
            me->steps = 0;
        push_x = 2;
        me->timer++;
        hit = (unsigned short)layer_render(me, 1, 1);
        me->x += push_x;
        me->y += push_y;
        if (hit & MET_PIT) {
            me->steps = 0;
            me->timer = 0;
            me->state.b.s1 = 1;
        }
        object_set_frame(me, &stage_frames[rocky_set + (data_140B24[me->steps >> 1])]);
        if (me->steps == (short)6)
            sound_play(SND_ROCKY_DIGS);
        spawner.left = me->boxes[0];
        spawner.right = me->boxes[1];
        spawner.top = me->boxes[2];
        spawner.bottom = me->boxes[3];
        if (hitbox_collide(&spawner, &player) != 0)
            player.hits = 0;
        else
            object_hurt_player(me);
    } else {
        if (AS_INT(me->steps) & 0x1) {
            FLAGS_LOW(me) ^= 8;
            spawner.x = me->x - 24 + rand() % 50;
            spawner.y = me->y - 20 + rand() % 40;
            object_spawn(&spawner, OBJ_EXPLOSION);
        }
        me->steps++;
        if (me->steps >= (short)70)
            FLAGS(me) = 0;
    }
    if (me->flags.hurt && me->hits > (short)0)
        object_flash(me);
}
