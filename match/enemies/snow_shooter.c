/* Snow shooter: throws snow at X. */
#include "enemy.h"

extern unsigned short anim_cmd;         /* anim_run's command: 0x8000 more; then part, frame, dx */
extern struct { unsigned short first, count; } type_bands[]; /* per type: palette_set_band's arguments */
extern char snow_shooter_script[];
extern int aimed_set, scratch;
extern void drop_random_item(struct object *obj);
extern void anim_goto(struct anim_step *script, struct object *obj, unsigned short label);
extern void anim_run(struct anim_step *script, struct object *obj);
extern short object_hurt_player(struct object *obj);
extern void palette_set_band(int band, int count, int set);
extern void object_reset(struct object *obj, struct object *spot, int type, struct frame *frame, int hits);
extern short spawn_in_view(struct object *spot);
extern short object_despawn_off(struct object *obj, struct object *group);

/* throws snow at X */
void enemy_2C_snow_shooter(struct object *obj)
{
    short cmd;
    short cmd2;
    struct object *v0;
    long n;
    long n2;
    long n3;
    struct object *part1;
    struct object *part2;

    v0 = obj;
    part1 = &obj[1];
    part2 = &obj[2];
    if (object_despawn_off(obj, obj) != 0)
        v0->flags.in_use = 1;
    else if (!v0->flags.on_screen) {
        if (spawn_in_view(obj) != 0) {
            scratch = obj->type;
            palette_set_band(type_bands[scratch].first, type_bands[scratch].count, 3);
            object_reset(v0, obj, 44, &stage_frames[aimed_set], 8);
            v0->state.all = 0;
            FLAGS_LOW(v0) |= F_SHOOTABLE | F_DRAWN | F_ON_SCREEN;
            v0->weapon = 1;
            v0->damage = 3;
            object_reset(part1, obj, 44, &stage_frames[aimed_set + 1], 0);
            part1->state.all = 0;
            FLAGS_LOW(part1) |= F_DRAWN | F_ON_SCREEN;
            object_reset(part2, obj, 44, &stage_frames[aimed_set + 4], 0);
            part2->state.all = 0;
            FLAGS_LOW(part2) |= F_DRAWN | F_ON_SCREEN;
            obj->anim_step = 0;
        }
    } else if (v0->hits > (short)0) {
        if (v0->state.b.s0) {
            if (v0->x <= player.x)
                v0->facing.all = 0;
            else
                v0->facing.all = 0x80;
            part1->facing.all = v0->facing.all;
            part2->facing.all = part1->facing.all;
            n3 = v0->x - player.x;
            if (n3 < 0)
                n3 = -n3;
            n = n3;
            n2 = v0->y - player.y;
            if (n2 < 0)
                n2 = -n2;
            if (n < n2)
                anim_goto(snow_shooter_script, obj, 0x8000);
            v0->state.b.s0 = 0;
        }
        if (v0->state.b.s1) {
            object_set_frame(part2, &stage_frames[aimed_set + 4 + (v0->timer >> 2)]);
            if (v0->timer < (short)6) {
                part1->y++;
                part2->y++;
                object_set_frame(part1, &stage_frames[aimed_set + 1 + (v0->timer >> 1)]);
                if (v0->timer == (short)2)
                    object_spawn(part1, OBJ_SNOW_SHOOTER_PUFF);
            } else if (v0->timer < (short)12) {
                part1->y--;
                part2->y--;
                object_set_frame(part1, &stage_frames[aimed_set + 1 + (11 - v0->timer >> 1)]);
            } else if (v0->timer == (short)24 && (player.x < v0->x && v0->facing.b.left
                    || player.x >= v0->x && (!v0->facing.b.left)))
                object_spawn(part2, OBJ_SNOW_SHOOTER_SHOT);
            v0->timer++;
            if (v0->timer >= (short)32) {
                object_set_frame(part2, &stage_frames[aimed_set + 4]);
                v0->state.b.s1 = 0;
                v0->timer = 0;
                obj->anim_step++;
            }
        } else {
            anim_run(snow_shooter_script, obj);
            cmd = anim_cmd;
            cmd2 = cmd;
            cmd = cmd2;
            switch (cmd) {
            case 1:
                v0->state.b.s0 = 1;
                break;
            case 2:
                v0->state.b.s1 = 1;
                v0->timer = 0;
                break;
            }
        }
        object_hurt_player(v0);
    } else {
        object_spawn(v0, OBJ_EXPLOSION);
        drop_random_item(obj);
        FLAGS_LOW(v0) &= ~(F_SHOOTABLE | F_DRAWN | F_ON_SCREEN);
        FLAGS_LOW(part1) &= ~(F_DRAWN | F_ON_SCREEN);
        FLAGS_LOW(part2) &= ~(F_DRAWN | F_ON_SCREEN);
    }
}
