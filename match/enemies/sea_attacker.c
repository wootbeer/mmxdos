/* Sea attacker: a sea horse.
 * Not here yet, as they don't match: enemy_2F_sea_attacker. */
#include "enemy.h"

extern int missile_set;
extern void object_spawn_at(struct object *obj, struct object *from, int dx, int dy, struct frame *frame);
extern void object_attach(struct object *part, struct object *to, struct frame *frame, short place);

void object_attach(struct object *part, struct object *to, struct frame *frame, short place)
{
    switch (place) {
    case 1:
        part->x = to->boxes[4];
        part->y = to->boxes[5];
        part->facing.all = to->facing.all;
        break;
    case 2:
        part->x = to->boxes[6];
        part->y = to->boxes[7];
        part->facing.all = to->facing.all ^ 0x80;
        break;
    case 3:
        part->x = to->boxes[8];
        part->y = to->boxes[9];
        part->facing.all = to->facing.all;
        break;
    case 4:
        part->x = to->boxes[10];
        part->y = to->boxes[11];
        part->facing.all = to->facing.all ^ 0x80;
        break;
    }
    object_set_frame(part, frame);
}

/* three missiles */
void octopus_missiles(long a, long b, long c)
{
    spawner.x = a;
    spawner.y = b;
    spawner.facing.all = c;
    spawner.aim_x = 8;
    spawner.aim_y = 2;
    object_spawn(&spawner, 50);
    spawner.aim_x = 8;
    spawner.aim_y = 0;
    object_spawn(&spawner, 50);
    spawner.aim_x = 8;
    spawner.aim_y = -1;
    object_spawn(&spawner, 50);
    sound_play(74);
}

/* turns to X, with his arms */
void octopus_turn(struct object *obj)
{
    struct object *part5;
    struct object *part1;
    struct object *part2;
    struct object *part3;
    struct object *part6;
    struct object *me;

    me = obj;
    part1 = &me[1];
    part2 = &me[2];
    part3 = &me[3];
    part5 = &me[5];
    part6 = &me[6];
    if (player.x < part3->x && (!part3->facing.b.left) || player.x > part3->x && part3->facing.b.left) {
        me->facing.all ^= 0x80;
        object_set_frame(me, &stage_frames[missile_set + 1]);
        object_spawn_at(part3, me, 0, 0, &stage_frames[missile_set]);
        object_attach(part5, part3, &stage_frames[missile_set + 19], 1);
        object_attach(part1, part3, &stage_frames[missile_set + 19], 2);
        object_attach(part6, part3, &stage_frames[missile_set + 61], 3);
        object_attach(part2, part3, &stage_frames[missile_set + 61], 4);
    }
}
