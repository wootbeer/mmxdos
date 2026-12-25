/* Shaft worm: goes up and down in the last shaft. */
#include "enemy.h"

extern unsigned short anim_cmd;         /* anim_run's command: 0x8000 more; then part, frame, dx */
extern struct { unsigned short first, count; } type_bands[]; /* per type: palette_set_band's arguments */
extern char worm_script[];
extern int worm_set, scratch;
extern short object_despawn_off(struct object *obj, struct object *group);
extern void drop_item(struct object *obj);
extern void anim_run(struct anim_step *script, struct object *obj);
extern void anim_goto(struct anim_step *script, struct object *obj, unsigned short label);
extern short object_hurt_player(struct object *obj);
extern void object_reset(struct object *obj, struct object *spot, int type, struct frame *frame, int hits);
extern void palette_set_band(int band, int count, int set);

/* goes up and down in the last shaft */
void enemy_7B_shaft_worm(struct object *obj)
{
    struct object *part1;
    struct object *me;

    me = obj;
    part1 = &obj[1];
    if (object_despawn_off(part1, 0) != 0) {
        FLAGS(part1) = 0;
        part1->state.all = 0;
    }
    if (!me->flags.on_screen) {
        scratch = obj->type;
        palette_set_band(type_bands[obj->type].first, type_bands[obj->type].count, 3);
        object_reset(me, obj, 0x7B, &stage_frames[worm_set], 0);
        FLAGS_LOW(me) |= F_DRAWN | F_ON_SCREEN;
        me->damage = 0;
    } else if (!part1->flags.on_screen) {
        if (((long)(rand() & 0xFF)) < 8) {
            object_reset(part1, obj, 51, &stage_frames[worm_set + 1], 1);
            part1->x = me->x;
            part1->y = me->y;
            part1->facing.all = me->facing.all;
            object_set_frame(part1, &stage_frames[worm_set + 1]);
            FLAGS_LOW(part1) |= F_SHOOTABLE | F_DRAWN | F_ON_SCREEN;
            part1->weapon = 1;
            part1->damage = 1;
            part1->speed_x = 0;
            part1->speed_y = 0;
            part1->anim_step = 0;
        }
    } else if (part1->hits > 0) {
        anim_run(worm_script, part1);
        switch (anim_cmd) {
        case 0:
            break;
        case 1:
            part1->y++;
            object_set_frame(part1, part1->frame);
            if (part1->bottom >= obj->check_bottom)
                anim_goto(worm_script, part1, 0x8001);
            break;
        case 2:
            part1->y--;
            object_set_frame(part1, part1->frame);
            if (part1->top <= obj->check_top)
                anim_goto(worm_script, part1, 0x8000);
            break;
        default:
            break;
        }
        object_set_frame(part1, part1->frame);
        object_hurt_player(part1);
    } else {
        part1->x = part1->boxes[4];
        part1->y = part1->boxes[5];
        object_spawn(part1, OBJ_EXPLOSION);
        drop_item(part1);
        FLAGS(part1) = 0;
    }
}
