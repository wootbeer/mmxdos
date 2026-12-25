/* Slide cannon: a cannon that slides on the floor, pushing X. */
#include "enemy.h"

extern unsigned short anim_cmd;         /* anim_run's command: 0x8000 more; then part, frame, dx */
extern struct { unsigned short first, count; } type_bands[]; /* per type: palette_set_band's arguments */
extern char slide_cannon_script2[], slide_cannon_script[];
extern int scratch, gun_set;
extern void object_save_box(struct object *obj);
extern void anim_run(struct anim_step *script, struct object *obj);
extern long slide_cannon_move(struct object *obj, struct object *other, long c);
extern void anim_goto(struct anim_step *script, struct object *obj, unsigned short label);
extern short object_hurt_player(struct object *obj);
extern void palette_set_band(int band, int count, int set);
extern void object_reset(struct object *obj, struct object *spot, int type, struct frame *frame, int hits);
extern short spawn_in_view(struct object *spot);
extern short object_despawn_off(struct object *obj, struct object *group);

/* moves both parts; returns 1 at the end of its rail */
long slide_cannon_move(struct object *obj, struct object *other, long c)
{
    long n;
    long n2;
    long n3;

    n = 0;
    obj->x += c;
    obj->speed_x = c;
    obj->last_speed_x = c;
    object_set_frame(obj, obj->frame);
    if (obj->left <= obj->range_right) {
        ;
    } else {
        n2 = obj->range_right - obj->left;
        obj->x += n2;
        obj->speed_x += n2;
        obj->last_speed_x += n2;
        n = 1;
    }
    if (obj->right < obj->range_right) {
        n3 = obj->range_right - obj->right;
        obj->x += n3;
        obj->speed_x += n3;
        obj->last_speed_x += n3;
        n = 1;
    }
    object_set_frame(obj, obj->frame);
    other->x = obj->left + (other->x - other->left);
    object_set_frame(other, other->frame);
    return n;
}

/* a cannon that slides on the floor, pushing X */
void enemy_3C_slide_cannon(struct object *obj)
{
    struct object *me;
    struct object *part1;

    me = obj;
    part1 = &obj[1];
    if (object_despawn_off(me, me) != 0) {
        me->flags.in_use = 1;
    } else {
        if (!me->flags.on_screen) {
            if (spawn_in_view(me) != 0) {
                scratch = me->type;
                palette_set_band(type_bands[scratch].first, type_bands[scratch].count, 3);
                object_reset(me, me, 60, &stage_frames[gun_set], 1);
                object_reset(part1, me, 60, &stage_frames[gun_set + 1], 3);
                me->x = me->spawn_x - (me->right - me->x);
                object_set_frame(me, me->frame);
                FLAGS_LOW(me) |= F_SOLID | F_DRAWN | F_ON_SCREEN;
                me->weapon = 5;
                FLAGS_LOW(part1) |= F_SHOOTABLE | F_DRAWN | F_ON_SCREEN;
                part1->state.b.s0 = 1;
                part1->weapon = 3;
                part1->damage = 2;
                part1->x = me->left + (part1->x - part1->left);
                part1->y = me->top - (part1->bottom - part1->y);
            }
        } else {
            object_save_box(me);
            if (part1->state.b.s1) {
                anim_run(slide_cannon_script2, part1);
                switch (anim_cmd) {
                case 4:
                    part1->state.b.s1 = 0;
                    if (part1->hits > 0)
                        object_spawn(part1, OBJ_SLIDE_CANNON_SHOT);
                    break;
                }
            } else {
                anim_run(slide_cannon_script, me);
                switch (anim_cmd) {
                case 1:
                    if (slide_cannon_move(me, part1, 2)) {
                        part1->state.b.s1 = 1;
                        anim_goto(slide_cannon_script, me, 0x8002);
                    }
                    break;
                case 2:
                    if (slide_cannon_move(me, part1, -2))
                        anim_goto(slide_cannon_script, me, 0x8000);
                    break;
                case 3:
                    slide_cannon_move(me, part1, 0);
                    break;
                }
            }
            if (part1->hits > 0)
                object_hurt_player(part1);
            else if (part1->state.b.s0) {
                object_spawn(part1, OBJ_EXPLOSION);
                FLAGS(part1) = 0;
                part1->state.all = 0;
            }
        }
        if (part1->flags.on_screen) {
            if (part1->right < me->spawn_x)
                part1->flags.shootable = 0;
            else
                part1->flags.shootable = 1;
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
