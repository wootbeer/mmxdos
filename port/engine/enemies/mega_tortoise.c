/* Made by tools/port_enemies.py from match/enemies/mega_tortoise.c: not to be edited. */
/* Mega Tortoise: a big tortoise that stands still and throws grenades from the two launchers on its shell. */
#include "enemy.h"

extern int type_slots[];                /* objects in a group, by type */
extern unsigned short anim_cmd;         /* the command of the script's step anim_run has come to */
extern struct { unsigned short set, band; } type_bands[]; /* per type: its palette set and its band */
extern int grenade_set, scratch;
extern char mega_tortoise_script[];
extern void drop_random_item(struct object *obj);
extern void anim_run(struct anim_step *script, struct object *obj);
extern void object_spawn_at(struct object *obj, struct object *from, int dx, int dy, struct frame *frame);
extern short object_hurt_player(struct object *obj);
extern void palette_set_band(int set, int band, int unused);
extern void object_reset(struct object *obj, struct object *spot, int type, struct frame *frame, int hits);
extern short spawn_in_view(struct object *spot);
extern short object_despawn_off(struct object *obj, struct object *group);
#include "mega_tortoise.h"

/* its state (the body's) */
#define firing_1 s0                     /* the first launcher kicks back, the shell sinks */
#define firing_2 s1                     /* the second */

/* the group: a foot (obj), the second launcher, the shell, the first launcher, the body, which is
 * what is hit, the other feet, and its head drawn over the body as it fires */
void enemy_20_mega_tortoise(struct object *obj)
{
    long shell_down;
    struct object *launcher_2;
    struct object *shell;
    struct object *launcher_1;
    struct object *body;
    struct object *feet;
    struct object *head;
    long i;

    launcher_2 = &obj[1];
    shell = &obj[2];
    launcher_1 = &obj[3];
    body = &obj[4];
    feet = &obj[5];
    head = &obj[6];
    if (object_despawn_off(body, obj) != 0)
        obj->flags.in_use = 1;
    else if (!body->flags.on_screen) {
        if (spawn_in_view(obj) != 0) {
            scratch = obj->type;
            palette_set_band(type_bands[scratch].set, type_bands[scratch].band, 3);
            object_reset(obj, obj, 32, &stage_frames[grenade_set + 3], 0);
            object_reset(launcher_2, obj, 32, &stage_frames[grenade_set + 5], 0);
            object_reset(shell, obj, 32, &stage_frames[grenade_set + 4], 0);
            object_reset(launcher_1, obj, 32, &stage_frames[grenade_set + 5], 0);
            object_reset(body, obj, 32, &stage_frames[grenade_set], 16);
            object_reset(feet, obj, 32, &stage_frames[grenade_set + 2], 0);
            object_reset(head, obj, 32, &stage_frames[grenade_set + 1], 0);
            launcher_1->x = shell->points[4];
            launcher_1->y = shell->points[5];
            object_set_frame(launcher_1, &stage_frames[grenade_set + 5]);
            launcher_2->x = shell->points[6];
            launcher_2->y = shell->points[7];
            object_set_frame(launcher_2, &stage_frames[grenade_set + 5]);
            obj->flags.drawn = 1;
            launcher_2->flags.drawn = 1;
            shell->flags.drawn = 1;
            launcher_1->flags.drawn = 1;
            FLAGS_LOW(body) |= F_SHOOTABLE | F_DRAWN | F_ON_SCREEN;
            feet->flags.drawn = 1;
            body->weapon = 3;
            body->damage = 4;
        }
    } else if (body->hits > (short)0) {
        shell_down = 0;
        if (body->state.b.firing_1) {
            shell_down = 2;
            object_set_frame(launcher_1, &stage_frames[grenade_set + 5 + (((launcher_1->steps++) >> 1) + 1)]);
            if (launcher_1->steps > (short)3) {
                body->state.b.firing_1 = 0;
                head->flags.drawn = 0;
            }
        } else if (body->state.b.firing_2) {
            shell_down = 2;
            object_set_frame(launcher_2, &stage_frames[grenade_set + 5 + (((launcher_2->steps++) >> 1) + 1)]);
            if (launcher_2->steps > (short)3) {
                body->state.b.firing_2 = 0;
                head->flags.drawn = 0;
            }
        } else {
            anim_run(mega_tortoise_script, obj);
            switch (anim_cmd) {
            case 1:                     /* throws from the first launcher */
                spawner.x = launcher_1->points[4];
                spawner.y = launcher_1->points[5];
                spawner.facing.all = 0;
                object_spawn(&spawner, OBJ_TORTOISE_GRENADE);
                object_spawn(&spawner, OBJ_TORTOISE_SMOKE);
                body->steps = 0;
                body->state.b.firing_1 = 1;
                launcher_1->steps = 0;
                object_set_frame(launcher_2, &stage_frames[grenade_set + 5]);
                head->flags.drawn = 1;
                break;
            case 2:                     /* from the second */
                spawner.x = launcher_2->points[4];
                spawner.y = launcher_2->points[5];
                spawner.facing.all = 0;
                object_spawn(&spawner, OBJ_TORTOISE_GRENADE);
                object_spawn(&spawner, OBJ_TORTOISE_SMOKE);
                body->steps = 0;
                body->state.b.firing_2 = 1;
                launcher_2->steps = 0;
                object_set_frame(launcher_1, &stage_frames[grenade_set + 5]);
                head->flags.drawn = 1;
                break;
            case 3:                     /* breathes: the body goes down three pixels, again and again */
                body->steps++;
                break;
            }
        }
        body->y = feet->y + (body->steps >> 2);
        object_set_frame(body, &stage_frames[grenade_set]);
        object_spawn_at(head, body, 0, 0, &stage_frames[grenade_set + 1]);
        object_spawn_at(shell, body, 0, shell_down, &stage_frames[grenade_set + 4]);
        launcher_1->x = shell->points[4];
        launcher_1->y = shell->points[5];
        object_set_frame(launcher_1, HOST(launcher_1->frame));
        launcher_2->x = shell->points[6];
        launcher_2->y = shell->points[7];
        object_set_frame(launcher_2, HOST(launcher_2->frame));
        if (body->steps > (short)11)
            body->steps = 0;
        object_hurt_player(body);
    } else {
        object_spawn(body, OBJ_EXPLOSION);
        drop_random_item(body);
        for (i = 0; i < type_slots[obj->type]; i++) {
            FLAGS(&obj[i]) = 0;
            obj[i].state.all = 0;
        }
    }
}
