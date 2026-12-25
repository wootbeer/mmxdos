/* Made by tools/port_enemies.py from match/enemies/heart_tank.c: not to be edited. */
/* Heart Tank: a longer energy bar, one in each stage; the Boomerang Cutter can fetch it. */
#include "enemy.h"

extern int hearts_got;                  /* heart tanks, a bit each */
extern int bit_masks[];                 /* 1, 2, 4... */
extern struct { unsigned short set, band; } type_bands[]; /* per type: its palette set and its band */
extern struct object player_shots[5];   /* X's three shots */
extern int player_energy_max, heart_set, scratch;
extern short hitbox_collide(struct object *a, struct object *b);
extern void palette_set_band(int set, int band, int unused);
extern void object_reset(struct object *obj, struct object *spot, int type, struct frame *frame, int hits);
extern short spawn_in_view(struct object *spot);
extern short object_despawn_off(struct object *obj, struct object *group);
#include "heart_tank.h"

/* a longer energy bar */
void enemy_55_heart_tank(struct object *obj)
{
    long i;
    struct object *me;

    me = obj;
    if (object_despawn_off(me, me) != 0) {
        FLAGS(me) = 0;
        me->flags.in_use = 1;
    } else if (!me->flags.on_screen) {
        if ((!(hearts_got & bit_masks[stage])) && spawn_in_view(me) != 0) {
            scratch = me->type;
            palette_set_band(type_bands[scratch].set, type_bands[scratch].band, 3);
            object_reset(me, me, 85, &stage_frames[heart_set], 0);
            FLAGS_LOW(me) |= F_DRAWN | F_ON_SCREEN;
            *((unsigned char *)(&me->y)) &= 0xF0;
            me->timer = 0;
            me->steps = 0;
        }
    } else if (!((unsigned short)me->timer)) {
        object_set_frame(me, &stage_frames[(me->steps >> 2) + heart_set]);
        me->steps++;
        *(((unsigned char *)(&me->steps)) + 1) = 0;
        *((unsigned char *)(&me->steps)) &= 0xF;
        if (hitbox_collide(&player, me) != 0) {
            hearts_got |= bit_masks[stage];
            me->timer = 32;
            me->flags.drawn = 0;
            sound_play(SND_TANK_FOUND);
        } else if (weapon == BOOMERANG_CUTTER) {
            for (i = 0; i < 3; i++) {
                if (player_shots[i].flags.on_screen && hitbox_collide(&player_shots[i], me) != 0) {
                    me->x = player_shots[i].x;
                    me->y = player_shots[i].y;
                    object_set_frame(me, HOST(me->frame));
                    return;
                }
            }
        }
    } else {
        me->timer--;
        if (me->timer < (short)2) {
            player_energy_max++;
            if (player.hits < player_energy_max)
                player.hits++;
            sound_play(SND_ENERGY);
        }
        if (!((unsigned short)me->timer))
            FLAGS(me) = 0;
    }
}
