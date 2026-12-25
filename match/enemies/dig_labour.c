/* Dig labour: a miner that throws his pickaxe. */
#include "enemy.h"

extern struct { unsigned short first, count; } type_bands[]; /* per type: palette_set_band's arguments */
extern unsigned short anim_cmd;         /* anim_run's command: 0x8000 more; then part, frame, dx */
extern int scratch, mineman_set;
extern char dig_labour_script[];
extern short spawn_in_view(struct object *spot);
extern void palette_set_band(int band, int count, int set);
extern void object_reset(struct object *obj, struct object *spot, int type, struct frame *frame, int hits);
extern void anim_run(struct anim_step *script, struct object *obj);
extern void anim_call(struct anim_step *script, struct object *obj, unsigned short label);
extern short object_hurt_player(struct object *obj);
extern void drop_random_item(struct object *obj);
extern short object_despawn_off(struct object *obj, struct object *group);

/* a miner that throws his pickaxe */
void enemy_41_dig_labour(struct object *obj)
{
    struct object *me;
    struct object *part1;

    me = obj;
    part1 = &obj[1];
    if (object_despawn_off(obj, 0) != 0) {
        *((unsigned char *)(((char *)(&me->flags)) + 1)) = 0;
        FLAGS_LOW(me) &= F_IN_USE;
    } else {
        if (!me->flags.on_screen) {
            if (spawn_in_view(obj) != 0) {
                scratch = obj->type;
                palette_set_band(type_bands[scratch].first, type_bands[scratch].count, 3);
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
            case 1:
                if (player.x < me->x && (!me->facing.b.left)) {
                    me->facing.all ^= 0x80;
                    object_set_frame(me, me->frame);
                } else if (player.x > me->x && me->facing.b.left) {
                    me->facing.all ^= 0x80;
                    object_set_frame(me, me->frame);
                } else if (!part1->flags.in_use) {
                    if (part1->state.b.s0) {
                        part1->state.b.s0 = 0;
                        anim_call(dig_labour_script, obj, 0x8002);
                    } else {
                        anim_call(dig_labour_script, obj, 0x8001);
                    }
                }
                break;
            case 2:
                part1->type = 66;
                part1->spawn_x = me->boxes[4];
                part1->spawn_y = me->boxes[5];
                part1->spawn_facing = me->facing.all;
                part1->flags.in_use = 1;
                part1->state.all = 0;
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
