/* Made by tools/port_enemies.py from match/enemies/hotarion.c: not to be edited. */
/* Hotarion: a firefly that flies straight across, leaving a trail; while there is one the dark is lit. */
#include "enemy.h"

extern unsigned char game_flags;        /* G_ in names.h */
extern struct { unsigned short set, band; } type_bands[]; /* per type: its palette set and its band */
extern int puff_set, scratch;
extern void drop_random_item(struct object *obj);
extern short object_hurt_player(struct object *obj);
extern void palette_set_band(int set, int band, int unused);
extern void object_reset(struct object *obj, struct object *spot, int type, struct frame *frame, int hits);
extern short spawn_in_view(struct object *spot);
extern short object_despawn_off(struct object *obj, struct object *group);
#include "hotarion.h"

/* G_SEEN: the dark part is lit */
void enemy_21_hotarion(struct object *obj)
{
    struct object *me;

    me = obj;
    if (object_despawn_off(me, me) != 0)
        me->flags.in_use = 1;
    else if (!me->flags.on_screen) {
        if (spawn_in_view(me) != 0) {
            scratch = me->type;
            palette_set_band(type_bands[scratch].set, type_bands[scratch].band, 3);
            object_reset(me, me, 33, &stage_frames[puff_set], 2);
            FLAGS_LOW(me) |= F_SHOOTABLE | F_DRAWN | F_ON_SCREEN;
            me->weapon = 1;
            me->damage = 2;
            if (player.x < me->x)
                me->facing.all = LEFT;
            else
                me->facing.all = RIGHT;
            sound_play(SND_ENEMY_SHOT);
        }
    } else if (me->hits > 0) {
        me->x += (me->facing.b.left) ? (-12) : (12);
        object_set_frame(me, &stage_frames[puff_set]);
        me->steps += 2;
        if (me->steps > (short)4) {
            object_spawn(me, OBJ_HOTARION_TRAIL);
            me->steps = 0;
        }
        game_flags |= G_SEEN;
        object_hurt_player(me);
    } else {
        object_spawn(me, OBJ_EXPLOSION);
        drop_random_item(me);
        FLAGS_LOW(me) &= ~(F_SHOOTABLE | F_DRAWN | F_ON_SCREEN);
    }
}
