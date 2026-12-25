/* Made by tools/port_enemies.py from match/enemies/lava_drips.c: not to be edited. */
/* Lava from the ceiling: it swells, and a drop falls, spreads on the floor and turns to steam. */
#include "enemy.h"

extern unsigned short anim_cmd;         /* the command of the script's step anim_run has come to */
extern struct { unsigned short set, band; } type_bands[]; /* per type: its palette set and its band */
extern char lava_drips_script[];
extern int rise_set, scratch;
extern void anim_run(struct anim_step *script, struct object *obj);
extern unsigned short layer_render(struct object *obj, int layer, int flags);
extern short object_hurt_player(struct object *obj);
extern void palette_set_band(int set, int band, int unused);
extern void object_reset(struct object *obj, struct object *spot, int type, struct frame *frame, int hits);
extern short spawn_in_view(struct object *spot);
extern short object_despawn_off(struct object *obj, struct object *group);
#include "lava_drips.h"

void enemy_52_lava_drips(struct object *obj)
{
    struct object *me;
    long hit;
    struct object *drop;

    me = obj;
    drop = &obj[1];
    if (object_despawn_off(obj, me) != 0) {
        me->flags.in_use = 1;
        FLAGS_LOW(drop) &= ~(F_DRAWN | F_ON_SCREEN);
    } else if (!me->flags.on_screen) {
        if (spawn_in_view(me) != 0) {
            scratch = me->type;
            palette_set_band(type_bands[scratch].set, type_bands[scratch].band, 3);
            object_reset(me, me, 82, &stage_frames[rise_set], 1);
            FLAGS_LOW(me) |= F_DRAWN | F_ON_SCREEN;
            me->weapon = 1;
            me->damage = 2;
            me->steps = 0;
            me->facing.b.left = 0;
            *((unsigned char *)(&me->x)) &= 0xF0;
            *((unsigned char *)(&me->y)) &= 0xF0;
            drop->damage = 2;
        }
    } else {
        anim_run(lava_drips_script, me);
        switch (anim_cmd) {
        case 1:                     /* swells, 21 frames */
            if (AS_INT(me->steps) & 0x1)
                object_set_frame(me, &stage_frames[rise_set + 5]);
            else
                object_set_frame(me, &stage_frames[rise_set + 1]);
            me->steps++;
            if (me->steps > (short)20) {
                me->steps = 0;
                me->anim_step++;
            }
            break;
        case 2:                     /* a drop comes off */
            object_set_frame(me, &stage_frames[rise_set + (1 + me->steps / 5)]);
            if (me->steps == (short)15) {
                drop->flags.drawn = 1;
                drop->x = me->points[4];
                drop->y = me->points[5];
                drop->speed_x = 0;
                drop->speed_y = 0;
                drop->steps = 0;
                drop->timer = 0;
                object_set_frame(drop, &stage_frames[rise_set + 6]);
            }
            me->steps++;
            if (me->steps >= (short)25) {
                me->steps = 0;
                me->anim_step++;
            }
            break;
        }
        if (drop->flags.drawn) {
            hit = (unsigned short)layer_render(drop, 1, 1);
            drop->y += push_y;
            object_set_frame(drop, HOST(drop->frame));
            if (hit & MET_FLOOR) {
                object_set_frame(drop, &stage_frames[rise_set + 7 + (drop->timer >> 2)]);
                drop->timer++;
                if (drop->timer > (short)7) {
                    drop->flags.drawn = 0;
                    drop->y -= 3;
                    object_spawn(drop, OBJ_LAVA_STEAM);
                }
            }
            object_hurt_player(drop);
        }
        object_hurt_player(me);
    }
}
