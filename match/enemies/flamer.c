/* Flamer. */
#include "enemy.h"

extern int type_slots[];                /* objects in a group, by type */
extern unsigned short anim_cmd;         /* anim_run's command: 0x8000 more; then part, frame, dx */
extern struct { unsigned short first, count; } type_bands[]; /* per type: palette_set_band's arguments */
extern int burner_set, scratch;
extern char flamer_script[];
extern short object_hurt_player(struct object *obj);
extern void anim_run(struct anim_step *script, struct object *obj);
extern void palette_set_band(int band, int count, int set);

void enemy_25_flamer(struct object *obj)
{
    struct object *flames[4];
    struct object *part;
    unsigned m;
    long type;
    struct object *me;
    int n;
    int steps;

    me = obj;
    for (part = &obj[1], n = 0; n < 4; n++, part++)
        flames[n] = part;
    if (!me->flags.on_screen) {
        type = obj->type;
        scratch = type;
        palette_set_band(type_bands[scratch].first, type_bands[scratch].count, 3);
        FLAGS_LOW(me) |= F_SHOOTABLE | F_DRAWN | F_ON_SCREEN;
        me->weapon = 1;
        me->hits = 6;
        me->damage = 3;
        for (steps = 0; steps < (short)4; steps++)
            flames[steps]->damage = 2;
    } else if (me->hits > (short)0) {
        if (me->state.b.s0) {
            object_set_frame(me, &stage_frames[burner_set + (((short)(me->steps++)) >> 2)]);
            if (me->steps > (short)15)
                me->steps = 0;
            for (n = 0; 4 > n; n++) {
                if (flames[n]->x > me->x - 16 * n)
                    flames[n]->x--;
                flames[n]->y = me->y;
                object_set_frame(flames[n],
                        &stage_frames[4 + burner_set + (((short)(flames[n]->steps++)) >> 2)]);
                if (flames[n]->steps > (short)11)
                    flames[n]->steps = 0;
                object_hurt_player(flames[n]);
            }
            if ((me->timer--) == (unsigned short)0) {
                *((unsigned char *)(&me->state)) &= ~3;
                me->state.b.s1 = 1;
                for (n = 0; n < 4; n++)
                    flames[n]->steps = 0;
            }
        } else if (me->state.b.s1) {
            for (m = 0; m < 4; m++) {
                object_set_frame(flames[m],
                        &stage_frames[7 + burner_set + (((short)(flames[m]->steps++)) >> 2)]);
                if ((short)11 < flames[m]->steps) {
                    me->state.b.s1 = 0;
                    flames[m]->flags.drawn = 0;
                }
            }
        } else {
            anim_run(flamer_script, obj);
            switch (anim_cmd) {
            case 1:
                object_set_frame(me, &stage_frames[burner_set]);
                if (player.right > me->x - 80 && player.left < me->x && player.bottom > me->top) {
                    if (player.top < me->bottom)
                        obj->anim_step++;
                }
                break;
            case 2:
                me->state.b.s0 = 1;
                me->steps = 0;
                me->timer = 0x96;
                for (m = 0; m < 4; m++) {
                    flames[m]->x = me->x;
                    flames[m]->y = me->y;
                    flames[m]->facing.all = me->facing.all;
                    flames[m]->steps = 0;
                    object_set_frame(flames[m], &stage_frames[burner_set + 4]);
                    flames[m]->flags.drawn = 1;
                }
                break;
            }
        }
        object_hurt_player(me);
    } else {
        object_spawn(me, (short)OBJ_EXPLOSION);
        for (n = 0; n < type_slots[obj->type]; n++) {
            FLAGS(&obj[n]) = 0;
            obj[n].state.all = 0;
        }
    }
}
