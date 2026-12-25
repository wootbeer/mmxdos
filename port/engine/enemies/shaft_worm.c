/* Made by tools/port_enemies.py from match/enemies/shaft_worm.c: not to be edited. */
/* Shaft worm: a hole in the wall of the last shaft; now and then a worm comes out of it, and goes
 * down and up till it is shot. */
#include "enemy.h"

extern unsigned short anim_cmd;         /* the command of the script's step anim_run has come to */
extern struct { unsigned short set, band; } type_bands[]; /* per type: its palette set and its band */
extern char worm_script[];
extern int worm_set, scratch;
extern short object_despawn_off(struct object *obj, struct object *group);
extern void drop_item(struct object *obj);
extern void anim_run(struct anim_step *script, struct object *obj);
extern void anim_goto(struct anim_step *script, struct object *obj, unsigned short label);
extern short object_hurt_player(struct object *obj);
extern void object_reset(struct object *obj, struct object *spot, int type, struct frame *frame, int hits);
extern void palette_set_band(int set, int band, int unused);
#include "shaft_worm.h"

void enemy_7B_shaft_worm(struct object *obj)
{
    struct object *worm;
    struct object *me;                  /* the hole */

    me = obj;
    worm = &obj[1];
    if (object_despawn_off(worm, NOTHING) != 0) {
        FLAGS(worm) = 0;
        worm->state.all = 0;
    }
    if (!me->flags.on_screen) {
        scratch = obj->type;
        palette_set_band(type_bands[obj->type].set, type_bands[obj->type].band, 3);
        object_reset(me, obj, 0x7B, &stage_frames[worm_set], 0);
        FLAGS_LOW(me) |= F_DRAWN | F_ON_SCREEN;
        me->damage = 0;
    } else if (!worm->flags.on_screen) {
        if (((long)(rand() & 0xFF)) < 8) {
            object_reset(worm, obj, 51, &stage_frames[worm_set + 1], 1);
            worm->x = me->x;
            worm->y = me->y;
            worm->facing.all = me->facing.all;
            object_set_frame(worm, &stage_frames[worm_set + 1]);
            FLAGS_LOW(worm) |= F_SHOOTABLE | F_DRAWN | F_ON_SCREEN;
            worm->weapon = 1;
            worm->damage = 1;
            worm->speed_x = 0;
            worm->speed_y = 0;
            worm->anim_step = 0;
        }
    } else if (worm->hits > 0) {
        anim_run(worm_script, worm);
        switch (anim_cmd) {
        case 0:                         /* it comes out */
            break;
        case 1:                         /* down, to the end of its range */
            worm->y++;
            object_set_frame(worm, HOST(worm->frame));
            if (worm->bottom >= obj->check_bottom)
                anim_goto(worm_script, worm, 0x8001);
            break;
        case 2:                         /* up, to the top of it */
            worm->y--;
            object_set_frame(worm, HOST(worm->frame));
            if (worm->top <= obj->check_top)
                anim_goto(worm_script, worm, 0x8000);
            break;
        default:
            break;
        }
        object_set_frame(worm, HOST(worm->frame));
        object_hurt_player(worm);
    } else {
        worm->x = worm->points[4];
        worm->y = worm->points[5];
        object_spawn(worm, OBJ_EXPLOSION);
        drop_item(worm);
        FLAGS(worm) = 0;
    }
}
