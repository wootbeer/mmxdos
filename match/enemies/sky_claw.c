/* Sky claw: a flying claw that grabs X. */
#include "enemy.h"

extern int type_slots[];                /* objects in a group, by type */
extern struct { unsigned short first, count; } type_bands[]; /* per type: palette_set_band's arguments */
extern unsigned short anim_cmd;         /* anim_run's command: 0x8000 more; then part, frame, dx */
extern int scratch, skyclaw_set;
extern char sky_claw_script[];
extern void drop_random_item(struct object *obj);
extern void palette_set_band(int band, int count, int set);
extern short spawn_in_view(struct object *spot);
extern short object_hurt_player(struct object *obj);
extern void anim_run(struct anim_step *script, struct object *obj);
extern void anim_goto(struct anim_step *script, struct object *obj, unsigned short label);
extern void object_spawn_at(struct object *obj, struct object *from, int dx, int dy, struct frame *frame);
extern void object_reset(struct object *obj, struct object *spot, int type, struct frame *frame, int hits);

/* a flying claw that grabs X */
void enemy_22_sky_claw(struct object *obj)
{
    struct object *me;
    long i;
    struct object *part1;
    struct object *part2;

    me = obj;
    part1 = &obj[1];
    part2 = &obj[2];
    if (!me->flags.on_screen) {
        if (spawn_in_view(obj) != 0 || stage == STAGE_LAUNCH_OCTOPUS) {
            scratch = obj->type;
            palette_set_band(type_bands[scratch].first, type_bands[scratch].count, 3);
            object_reset(me, obj, 34, &stage_frames[skyclaw_set], 2);
            object_reset(part1, obj, 34, &stage_frames[skyclaw_set + 1], 0);
            object_reset(part2, obj, 34, &stage_frames[skyclaw_set + 4], 0);
            FLAGS_LOW(me) |= F_SHOOTABLE | F_DRAWN | F_ON_SCREEN;
            part1->flags.drawn = 1;
            part2->flags.drawn = 1;
            part2->facing.all = 0;
            me->aim_x = 3;
            me->weapon = 3;
            me->damage = 2;
            obj->anim_step = 0;
        }
    } else if (me->hits > (short)0) {
        if (spawn_in_view(obj) != 0) {
            scratch = obj->type;
            palette_set_band(type_bands[scratch].first, type_bands[scratch].count, 3);
        }
        if (me->state.b.s5) {
            if (me->y > obj->check_top) {
                me->y -= 2;
            } else {
                me->state.b.s5 = 0;
                part2->flags.list_2 = 1;
            }
            object_set_frame(me, me->frame);
        } else if (AS_INT(me->state) & 0x11) {
            me->x += me->aim_x;
            me->y += ((unsigned short)(((unsigned short)(me->steps++)) & 1)) ? (-1) : (1);
            if (me->x > obj->range_right && me->aim_x > 0)
                me->aim_x = -3;
            if (me->x < obj->range_left && me->aim_x < 0)
                me->aim_x = 3;
            object_set_frame(me, &stage_frames[skyclaw_set]);
            if (player.x - 4 <= me->x && player.x + 4 >= me->x && player.y - 32 > me->y && me->state.b.s0
                    && (!player.state.x.held))
                me->state.b.s0 = 0;
            else if (me->state.b.s4 && me->steps > me->timer)
                me->state.b.s4 = 0;
            if (me->state.b.s0)
                object_hurt_player(me);
        } else if (me->state.b.s1) {
            me->y += 4;
            object_set_frame(me, &stage_frames[skyclaw_set]);
            if (me->y > obj->check_bottom || me->boxes[5] >= player.y)
                me->state.b.s1 = 0;
        } else if (me->state.b.s2) {
            me->y -= 2;
            object_set_frame(me, &stage_frames[skyclaw_set]);
            me->steps++;
            if (me->steps == (short)2)
                part2->frame = &stage_frames[skyclaw_set + 4];
            if (me->y <= obj->check_top)
                me->state.b.s2 = 0;
        } else {
            anim_run(sky_claw_script, obj);
            switch (anim_cmd) {
            case 6:
                me->state.b.s5 = 1;
                break;
            case 1:
                me->state.b.s0 = 1;
                me->steps = 0;
                part2->frame = &stage_frames[skyclaw_set + 4];
                break;
            case 2:
                me->state.b.s1 = 1;
                part2->frame = &stage_frames[skyclaw_set + 5];
                break;
            case 3:
                if (me->boxes[5] >= player.top && me->boxes[5] <= player.bottom) {
                    if (me->boxes[4] >= player.left && me->boxes[4] <= player.right && (!player.state.x.held)) {
                        player.state.x.held = 1;
                        me->state.b.s3 = 1;
                    }
                }
                me->state.b.s2 = 1;
                part2->frame = &stage_frames[skyclaw_set + 6];
                me->steps = 0;
                break;
            case 4:
                if (me->state.b.s3) {
                    me->state.b.s4 = 1;
                    me->steps = 0;
                    me->timer = 50;
                    part2->frame = &stage_frames[skyclaw_set + 4];
                } else {
                    anim_goto(sky_claw_script, obj, 0x8000);
                }
                break;
            case 5:
                if (player.state.x.held)
                    object_hurt_player(me);
                me->hits = 0;
                break;
            }
        }
        object_spawn_at(part1, me, 0, 0, &stage_frames[skyclaw_set + 1 + (part1->steps >> 1)]);
        object_spawn_at(part2, me, 0, 0, part2->frame);
        part1->steps++;
        if (part1->steps > (short)5)
            part1->steps = 0;
        if (me->state.b.s3) {
            player.x = me->boxes[4];
            player.y = me->boxes[5];
            player.steps = 2;
            *(((unsigned char *)(&player.status.all)) + 1) = 0;
            *((unsigned char *)(&player.status.all)) &= X_CHARGE;
            *((unsigned char *)(&player.status.all)) |= X_AIR;
            player.speed_y = 0;
        }
    } else {
        player.state.x.held = 0;
        object_spawn(obj, OBJ_EXPLOSION);
        drop_random_item(obj);
        for (i = 0; i < type_slots[obj->type]; i++) {
            FLAGS(&obj[i]) = 0;
            obj[i].state.all = 0;
        }
        if (stage != STAGE_LAUNCH_OCTOPUS)
            obj->flags.in_use = 1;
    }
}
