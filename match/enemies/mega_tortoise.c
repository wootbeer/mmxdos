/* Mega tortoise: a big tortoise that throws grenades. */
#include "enemy.h"

extern int type_slots[];                /* objects in a group, by type */
extern unsigned short anim_cmd;         /* anim_run's command: 0x8000 more; then part, frame, dx */
extern struct { unsigned short first, count; } type_bands[]; /* per type: palette_set_band's arguments */
extern int grenade_set, scratch;
extern char mega_tortoise_script[];
extern void drop_random_item(struct object *obj);
extern void anim_run(struct anim_step *script, struct object *obj);
extern void object_spawn_at(struct object *obj, struct object *from, int dx, int dy, struct frame *frame);
extern short object_hurt_player(struct object *obj);
extern void palette_set_band(int band, int count, int set);
extern void object_reset(struct object *obj, struct object *spot, int type, struct frame *frame, int hits);
extern short spawn_in_view(struct object *spot);
extern short object_despawn_off(struct object *obj, struct object *group);

/* a big tortoise that throws grenades */
void enemy_20_mega_tortoise(struct object *obj)
{
    long n;
    struct object *part1;
    struct object *part2;
    struct object *part3;
    struct object *part4;
    struct object *part5;
    struct object *part6;
    long i;

    part1 = &obj[1];
    part2 = &obj[2];
    part3 = &obj[3];
    part4 = &obj[4];
    part5 = &obj[5];
    part6 = &obj[6];
    if (object_despawn_off(part4, obj) != 0)
        obj->flags.in_use = 1;
    else if (!part4->flags.on_screen) {
        if (spawn_in_view(obj) != 0) {
            scratch = obj->type;
            palette_set_band(type_bands[scratch].first, type_bands[scratch].count, 3);
            object_reset(obj, obj, 32, &stage_frames[grenade_set + 3], 0);
            object_reset(part1, obj, 32, &stage_frames[grenade_set + 5], 0);
            object_reset(part2, obj, 32, &stage_frames[grenade_set + 4], 0);
            object_reset(part3, obj, 32, &stage_frames[grenade_set + 5], 0);
            object_reset(part4, obj, 32, &stage_frames[grenade_set], 16);
            object_reset(part5, obj, 32, &stage_frames[grenade_set + 2], 0);
            object_reset(part6, obj, 32, &stage_frames[grenade_set + 1], 0);
            part3->x = part2->boxes[4];
            part3->y = part2->boxes[5];
            object_set_frame(part3, &stage_frames[grenade_set + 5]);
            part1->x = part2->boxes[6];
            part1->y = part2->boxes[7];
            object_set_frame(part1, &stage_frames[grenade_set + 5]);
            obj->flags.drawn = 1;
            part1->flags.drawn = 1;
            part2->flags.drawn = 1;
            part3->flags.drawn = 1;
            FLAGS_LOW(part4) |= F_SHOOTABLE | F_DRAWN | F_ON_SCREEN;
            part5->flags.drawn = 1;
            part4->weapon = 3;
            part4->damage = 4;
        }
    } else if (part4->hits > (short)0) {
        n = 0;
        if (part4->state.b.s0) {
            n = 2;
            object_set_frame(part3, &stage_frames[grenade_set + 5 + (((part3->steps++) >> 1) + 1)]);
            if (part3->steps > (short)3) {
                part4->state.b.s0 = 0;
                part6->flags.drawn = 0;
            }
        } else if (part4->state.b.s1) {
            n = 2;
            object_set_frame(part1, &stage_frames[grenade_set + 5 + (((part1->steps++) >> 1) + 1)]);
            if (part1->steps > (short)3) {
                part4->state.b.s1 = 0;
                part6->flags.drawn = 0;
            }
        } else {
            anim_run(mega_tortoise_script, obj);
            switch (anim_cmd) {
            case 1:
                spawner.x = part3->boxes[4];
                spawner.y = part3->boxes[5];
                spawner.facing.all = 0;
                object_spawn(&spawner, OBJ_TORTOISE_GRENADE);
                object_spawn(&spawner, OBJ_TORTOISE_SMOKE);
                part4->steps = 0;
                part4->state.b.s0 = 1;
                part3->steps = 0;
                object_set_frame(part1, &stage_frames[grenade_set + 5]);
                part6->flags.drawn = 1;
                break;
            case 2:
                spawner.x = part1->boxes[4];
                spawner.y = part1->boxes[5];
                spawner.facing.all = 0;
                object_spawn(&spawner, OBJ_TORTOISE_GRENADE);
                object_spawn(&spawner, OBJ_TORTOISE_SMOKE);
                part4->steps = 0;
                part4->state.b.s1 = 1;
                part1->steps = 0;
                object_set_frame(part3, &stage_frames[grenade_set + 5]);
                part6->flags.drawn = 1;
                break;
            case 3:
                part4->steps++;
                break;
            }
        }
        part4->y = part5->y + (part4->steps >> 2);
        object_set_frame(part4, &stage_frames[grenade_set]);
        object_spawn_at(part6, part4, 0, 0, &stage_frames[grenade_set + 1]);
        object_spawn_at(part2, part4, 0, n, &stage_frames[grenade_set + 4]);
        part3->x = part2->boxes[4];
        part3->y = part2->boxes[5];
        object_set_frame(part3, part3->frame);
        part1->x = part2->boxes[6];
        part1->y = part2->boxes[7];
        object_set_frame(part1, part1->frame);
        if (part4->steps > (short)11)
            part4->steps = 0;
        object_hurt_player(part4);
    } else {
        object_spawn(part4, OBJ_EXPLOSION);
        drop_random_item(part4);
        for (i = 0; i < type_slots[obj->type]; i++) {
            FLAGS(&obj[i]) = 0;
            obj[i].state.all = 0;
        }
    }
}
