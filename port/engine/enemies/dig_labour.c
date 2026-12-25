/* Made by tools/port_enemies.py from match/enemies/dig_labour.c: not to be edited. */
/* Dig Labour: a miner that throws his pickaxe at X, one at a time, and laughs when it has hit him. */
#include "enemy.h"

extern struct { unsigned short set, band; } type_bands[]; /* per type: its palette set and its band */
extern unsigned short anim_cmd;         /* the command of the script's step anim_run has come to */
extern int scratch, mineman_set;
extern char dig_labour_script[];
extern short spawn_in_view(struct object *spot);
extern void palette_set_band(int set, int band, int unused);
extern void object_reset(struct object *obj, struct object *spot, int type, struct frame *frame, int hits);
extern void anim_run(struct anim_step *script, struct object *obj);
extern void anim_call(struct anim_step *script, struct object *obj, unsigned short label);
extern short object_hurt_player(struct object *obj);
extern void drop_random_item(struct object *obj);
extern short object_despawn_off(struct object *obj, struct object *group);
#include "dig_labour.h"

/* the pickaxe's state (pickaxe.c) */
#define hit_x        s0                 /* it hit X */

void enemy_41_dig_labour(struct object *obj)
{
    struct object *me;
    struct object *pickaxe;

    me = obj;
    pickaxe = &obj[1];
    if (object_despawn_off(obj, NOTHING) != 0) {
        *((unsigned char *)(((char *)(&me->flags)) + 1)) = 0;
        FLAGS_LOW(me) &= F_IN_USE;
    } else {
        if (!me->flags.on_screen) {
            if (spawn_in_view(obj) != 0) {
                scratch = obj->type;
                palette_set_band(type_bands[scratch].set, type_bands[scratch].band, 3);
                object_reset(me, obj, 65, &stage_frames[mineman_set], 8);
                FLAGS_LOW(me) |= F_SHOOTABLE | F_DRAWN | F_ON_SCREEN;
                me->weapon = 1;
                me->damage = 3;
            }
            return;
        }
        if (me->hits > (short)0) {
            anim_run(dig_labour_script, obj);
            switch (anim_cmd) {
            case 1:                     /* turns to X; when the pickaxe is gone, laughs or throws another */
                if (player.x < me->x && (!me->facing.b.left)) {
                    me->facing.all ^= 0x80;
                    object_set_frame(me, HOST(me->frame));
                } else if (player.x > me->x && me->facing.b.left) {
                    me->facing.all ^= 0x80;
                    object_set_frame(me, HOST(me->frame));
                } else if (!pickaxe->flags.in_use) {
                    if (pickaxe->state.b.hit_x) {
                        pickaxe->state.b.hit_x = 0;
                        anim_call(dig_labour_script, obj, 0x8002);
                    } else {
                        anim_call(dig_labour_script, obj, 0x8001);
                    }
                }
                break;
            case 2:                     /* lets go of it */
                pickaxe->type = 0x42;
                pickaxe->spawn_x = me->points[4];
                pickaxe->spawn_y = me->points[5];
                pickaxe->spawn_facing = me->facing.all;
                pickaxe->flags.in_use = 1;
                pickaxe->state.all = 0;
                break;
            }
            object_hurt_player(me);
            return;
        }
        object_spawn(me, OBJ_EXPLOSION);
        drop_random_item(obj);
        FLAGS(me) = 0;
        me->flags.in_use = 1;
    }
    obj->state.all = 0;
}
