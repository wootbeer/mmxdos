/* Hotarion: a firefly that lights the dark. */
#include "enemy.h"

extern unsigned char game_flags;        /* 8: the camera is held (objects aren't spawned or removed) */
extern struct { unsigned short first, count; } type_bands[]; /* per type: palette_set_band's arguments */
extern int puff_set, flash_type;
extern void drop_random_item(struct object *obj);
extern short object_hurt_player(struct object *obj);
extern void palette_set_band(int band, int count, int set);
extern void object_reset(struct object *obj, struct object *spot, int type, struct frame *frame, int hits);
extern short spawn_in_view(struct object *spot);
extern short object_despawn_off(struct object *obj, struct object *group);

/* a firefly that lights the dark */
void enemy_21_hotarion(struct object *obj)
{
    struct object *me;

    me = obj;
    if (object_despawn_off(me, me) != 0)
        me->flags.in_use = 1;
    else if (!me->flags.on_screen) {
        if (spawn_in_view(me) != 0) {
            flash_type = me->type;
            palette_set_band(type_bands[flash_type].first, type_bands[flash_type].count, 3);
            object_reset(me, me, 33, &stage_frames[puff_set], 2);
            FLAGS_LOW(me) |= 0x8A;
            me->weapon = 1;
            me->damage = 2;
            if (player.x < me->x)
                me->facing.all = 0x80;
            else
                me->facing.all = 0;
            sound_play(76);
        }
    } else if (me->hits > 0) {
        me->x += (me->facing.b.left) ? (-12) : (12);
        object_set_frame(me, &stage_frames[puff_set]);
        me->steps += 2;
        if (me->steps > (short)4) {
            object_spawn(me, 22);
            me->steps = 0;
        }
        game_flags |= 0x10;
        object_hurt_player(me);
    } else {
        object_spawn(me, 0);
        drop_random_item(me);
        FLAGS_LOW(me) &= ~0x8A;
    }
}
