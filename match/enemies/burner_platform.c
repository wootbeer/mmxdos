/* Burner platform: a flying platform with a Flamer on it. */
#include "enemy.h"

extern struct { unsigned short first, count; } type_bands[]; /* per type: palette_set_band's arguments */
extern unsigned short anim_cmd;         /* anim_run's command: 0x8000 more; then part, frame, dx */
extern int flash_type, platform1_set, burner_set;
extern char burner_platform_script[];
extern void palette_set_band(int band, int count, int set);
extern short spawn_in_view_x(struct object *spot, short again);
extern short object_despawn_off_x(struct object *obj, struct object *group);
extern void object_save_box(struct object *obj);
extern void object_spawn_at(struct object *obj, struct object *from, int dx, int dy, struct frame *frame);
extern void anim_run(struct anim_step *script, struct object *obj);
extern void object_reset(struct object *obj, struct object *spot, int type, struct frame *frame, int hits);
extern void anim_goto(struct anim_step *script, struct object *obj, unsigned short label);

/* a flying platform with a Flamer on it */
void enemy_24_burner_platform(struct object *obj)
{
    struct object *me;
    struct object *part1;
    struct object *part2;
    struct object *part3;
    struct object *part4;

    me = obj;
    part1 = &obj[1];
    part2 = &obj[2];
    part3 = &obj[3];
    part4 = &obj[4];
    if (!part1->flags.on_screen) {
        flash_type = obj->type;
        palette_set_band(type_bands[flash_type].first, type_bands[flash_type].count, 3);
        object_reset(obj, obj, 36, &stage_frames[platform1_set + 5], 0);
        object_reset(part1, obj, 36, &stage_frames[platform1_set], 0);
        object_reset(part2, obj, 36, &stage_frames[platform1_set + 1], 0);
        object_reset(part3, obj, 36, &stage_frames[platform1_set + 2], 0);
        object_reset(part4, obj, 37, &stage_frames[burner_set], 6);
        FLAGS_LOW(part1) |= 0x89;
        part1->weapon = 5;
        part4->flags.in_use = 1;
        obj->state.b.s15 = 1;
        if (obj->spawn_y < obj->check_bottom)
            anim_goto(burner_platform_script, obj, 0x8001);
    } else {
        if (obj->state.b.s15 && spawn_in_view_x(obj, 0) != 0) {
            flash_type = obj->type;
            palette_set_band(type_bands[flash_type].first, type_bands[flash_type].count, 3);
            if (part4->flags.in_use) {
                flash_type = part4->type;
                palette_set_band(type_bands[flash_type].first, type_bands[flash_type].count, 3);
            }
            obj->state.b.s15 = 0;
        }
        if (object_despawn_off_x(obj, 0) != 0)
            obj->state.b.s15 = 1;
        object_save_box(part1);
        if (part1->state.b.s0) {
            part1->y -= 2;
            object_set_frame(part1, &stage_frames[platform1_set]);
            if (part1->steps < (short)6) {
                part2->x = part1->boxes[4];
                part2->y = part1->boxes[5];
            } else {
                part2->x = part1->boxes[6];
                part2->y = part1->boxes[7];
            }
            part2->flags.drawn = 1;
            object_set_frame(part2, &stage_frames[platform1_set + 1]);
            object_spawn_at(part3, part1, 0, 0, &stage_frames[platform1_set + 2 + (part1->steps % 6 >> 1)]);
            part3->flags.drawn = 1;
            part1->steps++;
            if (part1->steps > (short)11)
                part1->steps = 0;
            if (part1->y < obj->check_top) {
                part1->state.b.s0 = 0;
                me->flags.drawn = 0;
                part2->flags.drawn = 0;
                part3->flags.drawn = 0;
            }
        } else if (part1->state.b.s1) {
            part1->y += 2;
            object_set_frame(part1, &stage_frames[platform1_set]);
            if (part1->steps < (short)6) {
                part2->x = part1->boxes[4];
                part2->y = part1->boxes[5];
            } else {
                part2->x = part1->boxes[4];
                part2->y = part1->boxes[5];
            }
            part2->flags.drawn = 1;
            object_set_frame(part2, &stage_frames[platform1_set + 1]);
            object_spawn_at(part3, part1, 0, 0,
                    &stage_frames[platform1_set + 2 + (2 - (part1->steps % 6 >> 1))]);
            part3->flags.drawn = 1;
            part1->steps++;
            if (part1->steps > (short)11)
                part1->steps = 0;
            if (part1->y > obj->check_bottom) {
                part1->state.b.s1 = 0;
                me->flags.drawn = 0;
                part2->flags.drawn = 0;
                part3->flags.drawn = 0;
            }
        } else {
            anim_run(burner_platform_script, obj);
            switch (anim_cmd) {
            case 1:
                part1->state.b.s0 = 1;
                part1->steps = 0;
                me->steps = 0;
                break;
            case 2:
                part1->state.b.s1 = 1;
                part1->steps = 0;
                me->steps = 0;
                break;
            case 3:
                part1->state.b.s2 = 1;
                me->steps = 0;
                break;
            case 4:
                if (!part1->state.b.s2)
                    obj->anim_step++;
                break;
            }
        }
        if (part1->state.b.s0) {
            switch (me->steps++) {
            case 0:
                object_spawn_at(me, part1, 0, 0, &stage_frames[platform1_set + 6]);
                me->flags.drawn = 1;
                break;
            case 2:
                object_spawn_at(me, part1, 0, 0, &stage_frames[platform1_set + 7]);
                me->flags.drawn = 1;
                break;
            case 1:
            case 3:
                me->flags.drawn = 0;
                break;
            }
            if (me->steps > (short)3)
                me->steps = 0;
        } else if (part1->state.b.s1) {
            switch (me->steps++) {
            case 0:
                object_spawn_at(me, part1, 0, 0, &stage_frames[platform1_set + 5]);
                me->flags.drawn = 1;
                break;
            case 2:
                object_spawn_at(me, part1, 0, 0, &stage_frames[platform1_set + 6]);
                me->flags.drawn = 1;
                break;
            case 1:
            case 3:
                me->flags.drawn = 0;
                break;
            }
            if (me->steps > (short)3)
                me->steps = 0;
        } else if (part1->state.b.s2) {
            switch (me->steps++) {
            case 0:
                object_spawn_at(me, part1, 0, 0, &stage_frames[platform1_set + 8]);
                me->flags.drawn = 1;
                break;
            case 2:
                object_spawn_at(me, part1, 0, 0, &stage_frames[platform1_set + 9]);
                me->flags.drawn = 1;
                break;
            case 1:
            case 3:
                me->flags.drawn = 0;
                break;
            }
            if (me->steps > (short)3)
                part1->state.b.s2 = 0;
        }
        part4->x = part1->x;
        part4->y = part1->y;
        object_set_frame(part4, part4->frame);
    }
}
