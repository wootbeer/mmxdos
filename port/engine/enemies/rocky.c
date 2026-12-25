/* Made by tools/port_enemies.py from match/enemies/rocky.c: not to be edited. */
/* Rocky: digs its way to the right through stage 3's earth, once X is down at its height: the blocks
 * at its spikes go, and those around get the tunnel's edges, in the map. Its spikes kill at once. It
 * blows up in a pit, or after 40 hits. */
#include "enemy.h"

extern int shake;                       /* the screen shakes this many frames */
extern struct { unsigned short set, band; } type_bands[]; /* per type: its palette set and its band */
extern int probe_h, probe_dy, rocky_set, scratch, rocky_frames[];
extern long rocky_can_dig(int x, int y);
extern int rocky_digs_out(int x, int y);
extern void rocky_dig(long x, long y, long floor);
extern unsigned short layer_render(struct object *obj, int layer, int flags);
extern short object_hurt_player(struct object *obj);
extern short hitbox_collide(struct object *a, struct object *b);
extern void palette_set_band(int set, int band, int unused);
extern void object_reset(struct object *obj, struct object *spot, int type, struct frame *frame, int hits);
extern short spawn_in_view(struct object *spot);
extern void object_flash(struct object *obj);
#include "rocky.h"

/* its state */
#define digging s0                      /* X has come down to it */
#define in_pit  s1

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

/* whether the block at x, y goes as it digs: those, and a few more */
int rocky_digs_out(int x, int y)
{
    long block;

    block = (unsigned short)map_get_block(x, y, 1);
    if (block >= 0xC2 && block <= 0xC9 || block >= 0x130 && block <= 0x139 || block == 0x124
            || block == 0x141 || block == 0x142 || block == 0x145)
        return 1;
    return 0;
}

/* the tunnel's floor or edge for the block at x, y, by the earth around it; floor: the pixel row it
 * digs on */
void rocky_dig(long x, long y, long floor)
{
    long left;
    long right;
    long above;
    long below;
    long block;

    left = rocky_can_dig(x - 16, y);
    right = rocky_can_dig(x + 16, y);
    above = rocky_can_dig(x, y - 16);
    below = rocky_can_dig(x, y + 16);
    floor = floor - 3 & (~15);
    if (y > floor) {
        if (map_get_block(x, y - 16, 1) == 0 && rocky_can_dig(x, y)) {
            block = map_get_block(x - 16, y, 1);
            if (block >= 0x13E && block <= 0x140) {
                block++;
                if (block == 0x141)
                    block = 0x13E;
            } else {
                block = 0x140;
            }
            map_set_block(x, y, 1, (unsigned short)block);
        }
    } else if (!rocky_digs_out(x, y)) {
        if (left && above)
            block = 0x256;
        else if (right && above)
            block = 0x252;
        else if (right && below)
            block = 0x25A;
        else if (left && below)
            block = 0x259;
        else if (left)
            block = 0x257;
        else if (right)
            block = 0x25B;
        else if (above)
            block = 0x251;
        else
            block = 0;
        if (below)
            block = -1;
        if (block >= 0)
            map_set_block(x, y, 1, (unsigned short)block);
    }
}

void enemy_5C_rocky(struct object *obj)
{
    struct object *me;
    long left;
    long right;
    long top;
    long bottom;
    long x;
    long y;
    long i;
    long edge_x;
    long edge_y;
    long hit;

    me = obj;
    probe_h = 2;
    probe_dy = -2;
    if (!me->flags.on_screen) {
        if (spawn_in_view(me) != 0) {
            scratch = me->type;
            palette_set_band(type_bands[scratch].set, type_bands[scratch].band, 3);
            object_reset(me, me, 92, &stage_frames[rocky_set], 40);
            FLAGS_LOW(me) |= F_SHOOTABLE | F_DRAWN | F_ON_SCREEN;
            me->steps = 1;
            me->timer = 0;
            me->speed_x = 0;
            me->speed_y = 0;
            me->weapon = 9;
            me->damage = 2;
            object_set_frame(me, HOST(me->frame));
        }
    } else if (!me->state.b.digging) {
        if (player.y >= me->top)
            me->state.b.digging = 1;
    } else if ((!me->state.b.in_pit) && me->hits > (short)0) {
        /* the earth at its spikes */
        for (x = me->points[0] & (~15); x <= me->points[1]; x += 16) {
            for (y = me->points[2] & (~15); y <= me->points[3]; y += 16) {
                if (rocky_can_dig(x, y)) {
                    for (i = 0; i < 3; i++) {
                        spawner.x = (rand() & 0xF) + x - 8;
                        spawner.y = (rand() & 0xF) + y - 8;
                        spawner.aim_x = (rand() & 7) - 3;
                        spawner.aim_y = (rand() & 3) - 3;
                        KEEP(spawner.frame, &stage_frames[rocky_set + 4 + i]);
                        object_spawn(&spawner, OBJ_DEBRIS_FALLING);
                    }
                    if (!shake)
                        shake = 15;
                }
                if (rocky_digs_out(x, y))
                    map_set_block(x, y, 1, 0);
            }
        }
        object_set_frame(me, HOST(me->frame));
        left = me->points[0] - 16 & (~15);
        right = me->points[1] + 32 & (~15);
        top = me->points[2] - 16 & (~15);
        bottom = me->points[3] + 32 & (~15);
        for (edge_x = left; edge_x <= right; edge_x += 16) {
            for (edge_y = top; edge_y <= bottom; edge_y += 16) {
                if (edge_x >= me->range_left && edge_x <= me->range_right && edge_y >= me->check_top
                        && edge_y <= me->check_bottom)
                    rocky_dig(edge_x, edge_y, me->bottom);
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
            me->state.b.in_pit = 1;
        }
        object_set_frame(me, &stage_frames[rocky_set + (rocky_frames[me->steps >> 1])]);
        if (me->steps == (short)6)
            sound_play(SND_ROCKY_DIGS);
        spawner.left = me->points[0];
        spawner.right = me->points[1];
        spawner.top = me->points[2];
        spawner.bottom = me->points[3];
        if (hitbox_collide(&spawner, &player) != 0)     /* the spikes */
            player.hits = 0;
        else
            object_hurt_player(me);
    } else {
        if (AS_INT(me->steps) & 0x1) {
            FLAGS_LOW(me) ^= F_DRAWN;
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
