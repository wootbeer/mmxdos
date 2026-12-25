/* Hotarion: a firefly that lights the dark. */
#include "enemy.h"

extern unsigned char game_flags;        /* G_ in names.h */
extern struct { unsigned short first, count; } type_bands[]; /* per type: palette_set_band's arguments */
extern int puff_set, scratch;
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
            scratch = me->type;
            palette_set_band(type_bands[scratch].first, type_bands[scratch].count, 3);
            object_reset(me, me, 33, &stage_frames[puff_set], 2);
            FLAGS_LOW(me) |= F_SHOOTABLE | F_DRAWN | F_ON_SCREEN;
            me->weapon = 1;
            me->damage = 2;
            if (player.x < me->x)
                me->facing.all = 0x80;
            else
                me->facing.all = 0;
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
