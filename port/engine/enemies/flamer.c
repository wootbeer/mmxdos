/* Made by tools/port_enemies.py from match/enemies/flamer.c: not to be edited. */
/* Flamer: a fire jet on a flying platform (burner_platform.c). When X is before it, to its left, it burns
 * for 150 frames: four flames, one behind the other. */
#include "enemy.h"

extern int type_slots[];                /* objects in a group, by type */
extern unsigned short anim_cmd;         /* the command of the script's step anim_run has come to */
extern struct { unsigned short set, band; } type_bands[]; /* per type: its palette set and its band */
extern int burner_set, scratch;
extern char flamer_script[];
extern short object_hurt_player(struct object *obj);
extern void anim_run(struct anim_step *script, struct object *obj);
extern void palette_set_band(int set, int band, int unused);
#include "flamer.h"

/* its state */
#define burning        s0               /* for its timer's frames */
#define going_out      s1               /* the flames' last frames */

/* the fire jet */
void enemy_25_flamer(struct object *obj)
{
    struct object *flames[4];
    struct object *flame;
    unsigned m;
    long type;
    struct object *me;
    int n;
    int k;

    me = obj;
    for (flame = &obj[1], n = 0; n < 4; n++, flame++)
        flames[n] = flame;
    if (!me->flags.on_screen) {
        type = obj->type;
        scratch = type;
        palette_set_band(type_bands[scratch].set, type_bands[scratch].band, 3);
        FLAGS_LOW(me) |= F_SHOOTABLE | F_DRAWN | F_ON_SCREEN;
        me->weapon = 1;
        me->hits = 6;
        me->damage = 3;
        for (k = 0; k < (short)4; k++)
            flames[k]->damage = 2;
    } else if (me->hits > (short)0) {
        if (me->state.b.burning) {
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
                *((unsigned char *)(&me->state)) &= ~(BIT(burning) | BIT(going_out));
                me->state.b.going_out = 1;
                for (n = 0; n < 4; n++)
                    flames[n]->steps = 0;
            }
        } else if (me->state.b.going_out) {
            for (m = 0; m < 4; m++) {
                object_set_frame(flames[m],
                        &stage_frames[7 + burner_set + (((short)(flames[m]->steps++)) >> 2)]);
                if ((short)11 < flames[m]->steps) {
                    me->state.b.going_out = 0;
                    flames[m]->flags.drawn = 0;
                }
            }
        } else {
            anim_run(flamer_script, obj);
            switch (anim_cmd) {
            case 1:                     /* waits till X is within 80 pixels, at its height */
                object_set_frame(me, &stage_frames[burner_set]);
                if (player.right > me->x - 80 && player.left < me->x && player.bottom > me->top) {
                    if (player.top < me->bottom)
                        obj->anim_step++;
                }
                break;
            case 2:                     /* lights the flames */
                me->state.b.burning = 1;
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
