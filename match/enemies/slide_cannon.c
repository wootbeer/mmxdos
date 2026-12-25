/* Slide Cannon: a cannon on a block that slides out along the floor, pushing X, fires at the end and slides
 * back. The block can't be destroyed and goes on without the cannon. */
#include "enemy.h"

extern unsigned short anim_cmd;         /* the command of the script's step anim_run has come to */
extern struct { unsigned short set, band; } type_bands[]; /* per type: its palette set and its band */
extern char slide_cannon_script2[], slide_cannon_script[];
extern int scratch, gun_set;
extern void object_save_box(struct object *obj);
extern void anim_run(struct anim_step *script, struct object *obj);
extern long slide_cannon_move(struct object *obj, struct object *cannon, long dx);
extern void anim_goto(struct anim_step *script, struct object *obj, unsigned short label);
extern short object_hurt_player(struct object *obj);
extern void palette_set_band(int set, int band, int unused);
extern void object_reset(struct object *obj, struct object *spot, int type, struct frame *frame, int hits);
extern short spawn_in_view(struct object *spot);
extern short object_despawn_off(struct object *obj, struct object *group);

/* the cannon's state */
#define alive          s0
#define firing         s1               /* by its own script; the block waits */

/* moves both parts by dx; returns 1 at an end: its range's right, for one side of the block or the other */
long slide_cannon_move(struct object *obj, struct object *cannon, long dx)
{
    long at_end;
    long past;
    long short_by;

    at_end = 0;
    obj->x += dx;
    obj->speed_x = dx;
    obj->last_speed_x = dx;
    object_set_frame(obj, obj->frame);
    if (obj->left <= obj->range_right) {
        ;
    } else {
        past = obj->range_right - obj->left;
        obj->x += past;
        obj->speed_x += past;
        obj->last_speed_x += past;
        at_end = 1;
    }
    if (obj->right < obj->range_right) {
        short_by = obj->range_right - obj->right;
        obj->x += short_by;
        obj->speed_x += short_by;
        obj->last_speed_x += short_by;
        at_end = 1;
    }
    object_set_frame(obj, obj->frame);
    cannon->x = obj->left + (cannon->x - cannon->left);
    object_set_frame(cannon, cannon->frame);
    return at_end;
}

/* a cannon that slides on the floor, pushing X */
void enemy_3C_slide_cannon(struct object *obj)
{
    struct object *me;
    struct object *cannon;

    me = obj;
    cannon = &obj[1];
    if (object_despawn_off(me, me) != 0) {
        me->flags.in_use = 1;
    } else {
        if (!me->flags.on_screen) {
            if (spawn_in_view(me) != 0) {
                scratch = me->type;
                palette_set_band(type_bands[scratch].set, type_bands[scratch].band, 3);
                object_reset(me, me, 60, &stage_frames[gun_set], 1);
                object_reset(cannon, me, 60, &stage_frames[gun_set + 1], 3);
                me->x = me->spawn_x - (me->right - me->x);
                object_set_frame(me, me->frame);
                FLAGS_LOW(me) |= F_SOLID | F_DRAWN | F_ON_SCREEN;
                me->weapon = 5;
                FLAGS_LOW(cannon) |= F_SHOOTABLE | F_DRAWN | F_ON_SCREEN;
                cannon->state.b.alive = 1;
                cannon->weapon = 3;
                cannon->damage = 2;
                cannon->x = me->left + (cannon->x - cannon->left);
                cannon->y = me->top - (cannon->bottom - cannon->y);
            }
        } else {
            object_save_box(me);
            if (cannon->state.b.firing) {
                anim_run(slide_cannon_script2, cannon);
                switch (anim_cmd) {
                case 4:                 /* fires */
                    cannon->state.b.firing = 0;
                    if (cannon->hits > 0)
                        object_spawn(cannon, OBJ_SLIDE_CANNON_SHOT);
                    break;
                }
            } else {
                anim_run(slide_cannon_script, me);
                switch (anim_cmd) {
                case 1:                 /* slides right; at the end the cannon fires */
                    if (slide_cannon_move(me, cannon, 2)) {
                        cannon->state.b.firing = 1;
                        anim_goto(slide_cannon_script, me, 0x8002);
                    }
                    break;
                case 2:                 /* slides back */
                    if (slide_cannon_move(me, cannon, -2))
                        anim_goto(slide_cannon_script, me, 0x8000);
                    break;
                case 3:                 /* stands (one more look at the range) */
                    slide_cannon_move(me, cannon, 0);
                    break;
                }
            }
            if (cannon->hits > 0)
                object_hurt_player(cannon);
            else if (cannon->state.b.alive) {
                object_spawn(cannon, OBJ_EXPLOSION);
                FLAGS(cannon) = 0;
                cannon->state.all = 0;
            }
        }
        if (cannon->flags.on_screen) {
            if (cannon->right < me->spawn_x)
                cannon->flags.shootable = 0;
            else
                cannon->flags.shootable = 1;
        }
    }
}

/* turns it to X */
void object_face_player(struct object *obj)
{
    if (obj->x > player.x)
        obj->facing.b.left = 1;
    else
        obj->facing.b.left = 0;
}
