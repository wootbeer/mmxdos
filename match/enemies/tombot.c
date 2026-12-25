/* Tombot: a dragonfly, of five objects. */
#include "enemy.h"

extern int type_slots[];                /* objects in a group, by type */
extern struct { unsigned short first, count; } type_bands[]; /* per type: palette_set_band's arguments */
extern unsigned short anim_cmd;         /* anim_run's command: 0x8000 more; then part, frame, dx */
extern int scratch, dragonfly_set, dword_13FED0[];
extern char tombot_script[];
extern short spawn_in_view(struct object *spot);
extern void palette_set_band(int band, int count, short set);
extern void object_reset(struct object *obj, struct object *spot, int type, struct frame *frame, short hits);
extern int tombot_draw();
extern void anim_run(struct anim_step *script, struct object *obj);
extern void object_aim_at(struct object *obj, int x, int y, short speed);
extern void object_step(struct object *obj);
extern void anim_goto(struct anim_step *script, struct object *obj, unsigned short label);
extern short object_despawn_off(struct object *obj, struct object *group);
extern short object_hurt_player(struct object *obj);
extern void drop_random_item(struct object *obj);

/* a dragonfly, of five objects */
void enemy_2A_tombot(struct object *obj)
{
    struct object *part2;
    long j;
    struct object *me;
    struct object *part4;
    short n3;
    struct object *part3;
    long n2;
    struct object *part1;

    me = obj;
    part1 = &obj[1];
    part2 = &me[2];
    part3 = &me[3];
    part4 = &me[4];
    if (object_despawn_off(part1, 0) != (unsigned short)0) {
        n3 = AS_INT(obj->state.all) & 0x8000;
        for (n2 = 0; n2 < type_slots[obj->type]; n2++) {
            FLAGS(&obj[n2]) = 0;
            obj[n2].state.all = 0;
        }
        if (n3 == (unsigned short)0)
            obj->flags.in_use = 1;
        return;
    } else {
        if (!part1->flags.on_screen) {
            if (obj->state.b.s15 || spawn_in_view(obj) != (unsigned short)0) {
                scratch = obj->type;
                palette_set_band(type_bands[scratch].first, type_bands[scratch].count, 3);
                object_reset(part1, obj, 42, &stage_frames[dragonfly_set], 2);
                FLAGS_LOW(part1) |= F_SHOOTABLE | F_DRAWN | F_ON_SCREEN;
                part1->state.all = 0;
                if (obj->state.b.s15)
                    part1->facing.all = obj->spawn_facing;
                else if (player.x >= obj->spawn_x)
                    part1->facing.all = 0;
                else
                    part1->facing.all = 0x80;
                part1->weapon = 1;
                part1->damage = 2;
                FLAGS_LOW(me) |= F_DRAWN | F_ON_SCREEN;
                me->frame = &stage_frames[7 + dragonfly_set];
                FLAGS_LOW(part2) |= F_DRAWN | F_ON_SCREEN;
                part2->frame = &stage_frames[10 + dragonfly_set];
                *((unsigned char *)(((char *)(&part3->flags)) + 1)) = 0;
                FLAGS_LOW(part3) &= F_IN_USE;
                FLAGS_LOW(part3) |= F_DRAWN | F_ON_SCREEN;
                part3->x = part1->x;
                part3->y = part1->y;
                part3->facing.all = part1->facing.all;
                part3->speed_x = 0;
                part3->speed_y = 0;
                FLAGS_LOW(part4) |= F_DRAWN | F_ON_SCREEN;
                tombot_draw(obj);
                if (obj->state.b.s15)
                    obj->anim_step = 1;
                else
                    obj->anim_step = 0;
            }
        } else if ((short)0 < part1->hits) {
            if (part1->state.b.s4) {
                part1->y -= 4;
                part1->frame = &stage_frames[dragonfly_set];
                obj->frame = &stage_frames[dragonfly_set + 7 + dword_13FED0[3 & part1->timer >> 1]];
                part2->frame = &stage_frames[10 + dragonfly_set + dword_13FED0[part1->timer >> 1 & 3]];
            } else if (part1->state.b.s0) {
                part1->y -= 3;
                part3->y = part1->y;
                part1->frame = &stage_frames[dragonfly_set];
                me->frame = &stage_frames[7 + dragonfly_set];
                part2->frame = &stage_frames[dragonfly_set + 10];
                part1->timer++;
                if (part1->timer >= (short)12) {
                    part1->state.b.s0 = 0;
                    obj->anim_step++;
                }
            } else if (part1->state.b.s1) {
                if (part1->facing.b.left)
                    n2 = -3;
                else
                    n2 = 3;
                part1->x += n2;
                part3->x = part1->x;
                part1->y--;
                part3->y = part1->y;
                part1->frame = &stage_frames[dragonfly_set];
                me->frame = &stage_frames[7 + dragonfly_set];
                part2->frame = &stage_frames[dragonfly_set + 10];
                part1->timer++;
                if ((short)24 <= part1->timer) {
                    FLAGS(part4) = 0;
                    part3->speed_x = n2;
                    part3->speed_y = 0;
                    part1->state.b.s1 = 0;
                    part1->flags.list_3 = 1;
                    me->flags.list_3 = 1;
                    part2->flags.list_3 = 1;
                    part3->flags.list_3 = 1;
                    obj->anim_step++;
                }
            } else if (part1->state.b.s2) {
                if (!part1->timer) {
                    object_aim_at(part1, player.x, player.y, 2);
                    if (part1->x < player.x)
                        part1->facing.all = 0;
                    else
                        part1->facing.all = 0x80;
                }
                part1->x += part1->aim_x;
                part1->y += part1->aim_y;
                object_step(part1);
                part1->frame = &stage_frames[dragonfly_set];
                me->frame = &stage_frames[dragonfly_set + 7 + dword_13FED0[3 & part1->timer >> 1]];
                part2->frame = &stage_frames[dragonfly_set + 10 + dword_13FED0[part1->timer >> 1 & 3]];
                part1->timer++;
                if (part1->timer >= (short)32)
                    part1->timer = 0;
                if (part1->x >= obj->range_left && part1->x <= obj->range_right) {
                    if (part1->y < obj->check_top || part1->y > obj->check_bottom) {
                        part1->state.b.s2 = 0;
                        anim_goto(tombot_script, obj, 0x8001);
                    }
                } else {
                    part1->state.b.s2 = 0;
                    anim_goto(tombot_script, obj, 0x8001);
                }
            } else {
                anim_run(tombot_script, obj);
                switch (anim_cmd) {
                case 1:
                    part1->state.b.s0 = 1;
                    part1->timer = 0;
                    break;
                case 2:
                    part1->state.b.s1 = 1;
                    part1->timer = 0;
                    break;
                case 3:
                    part1->state.b.s2 = 1;
                    part1->timer = 0;
                    break;
                case 4:
                    part1->state.b.s4 = 1;
                    part1->timer = 0;
                    break;
                }
            }
            if (!(0x3 & AS_INT(part1->state))) {
                if (part3->flags.drawn) {
                    part3->x += part3->speed_x;
                    part3->speed_y++;
                    if (part3->speed_y > (unsigned short)12)
                        part3->speed_y = 12;
                    part3->y += part3->speed_y;
                    if (object_despawn_off(part3, 0) != (unsigned short)0)
                        FLAGS(part3) = 0;
                }
            }
            tombot_draw(obj);
            object_hurt_player(part1);
        } else {
            object_spawn(part1, OBJ_EXPLOSION);
            drop_random_item(part1);
            n3 = 0x8000 & obj->state.all;
            for (j = 0; j < type_slots[obj->type]; j++) {
                FLAGS(&obj[j]) = 0;
                obj[j].state.all = 0;
            }
            switch (n3) {
            case 0:
                obj->flags.in_use = 1;
                break;
            }
        }
        return;
    }
}
