/* Sea attacker: a sea horse. */
#include "enemy.h"

extern unsigned short anim_cmd;         /* anim_run's command: 0x8000 more; then part, frame, dx */
extern struct { unsigned short first, count; } type_bands[]; /* per type: palette_set_band's arguments */
extern int missile_set, scratch, rise2_set;
extern char sea_attacker_script[];
extern void object_spawn_at(struct object *obj, struct object *from, int dx, int dy, struct frame *frame);
extern void object_attach(struct object *part, struct object *to, struct frame *frame, short place);
extern void drop_random_item(struct object *obj);
extern void anim_run(struct anim_step *script, struct object *obj);
extern short object_hurt_player(struct object *obj);
extern void palette_set_band(int band, int count, int set);
extern void object_reset(struct object *obj, struct object *spot, int type, struct frame *frame, int hits);
extern short spawn_in_view_x(struct object *spot, short again);
extern short object_despawn_off_x(struct object *obj, struct object *group);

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
    object_spawn(&spawner, OBJ_SEA_ATTACKER_MISSILE);
    spawner.aim_x = 8;
    spawner.aim_y = 0;
    object_spawn(&spawner, OBJ_SEA_ATTACKER_MISSILE);
    spawner.aim_x = 8;
    spawner.aim_y = -1;
    object_spawn(&spawner, OBJ_SEA_ATTACKER_MISSILE);
    sound_play(SND_MISSILE);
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

/* a sea horse */
void enemy_2F_sea_attacker(struct object *obj)
{
    struct object *me;

    me = obj;
    if (object_despawn_off_x(obj, obj) != 0)
        me->flags.in_use = 1;
    else if (!me->flags.on_screen) {
        if (spawn_in_view_x(obj, 1) != 0) {
            scratch = obj->type;
            palette_set_band(type_bands[scratch].first, type_bands[scratch].count, 3);
            object_reset(me, obj, 47, &stage_frames[rise2_set], 2);
            me->flags.on_screen = 1;
            me->flags.list_0 = 0;
            me->steps = 10;
            me->weapon = 3;
            me->damage = 2;
        }
    } else {
        if (me->hits <= (short)0) {
            if (me->flags.drawn) {
                drop_random_item(obj);
                object_spawn(me, OBJ_EXPLOSION);
            }
            FLAGS(me) &= ~(F_SHOOTABLE | F_DRAWN | F_LIST_0);
        }
        anim_run(sea_attacker_script, obj);
        switch (anim_cmd) {
        case 5:
            object_spawn(me, OBJ_SEA_ATTACKER_BUBBLE);
            goto L1;
            anim_return(obj);
            break;
        case 3:
            if (me->hits > (short)0) {
                FLAGS(me) |= F_SHOOTABLE | F_DRAWN | F_LIST_0;
                me->damage = 1;
            }
            if (me->x < player.x)
                me->facing.all = 0;
            else
                me->facing.all = 0x80;
            me->y -= 16;
            if (me->y < obj->check_top)
                me->y = obj->check_top;
            object_set_frame(me, me->frame);
            me->steps--;
            if (me->steps == (short)0) {
                me->flags.list_0 = 0;
                anim_return(obj);
            }
            break;
        case 1:
            me->x += (me->facing.b.left) ? (-8) : (8);
            object_set_frame(me, me->frame);
            if (me->x < obj->range_left || me->x > obj->range_right) {
                me->steps = 20;
                anim_return(obj);
            }
            break;
        case 2:
            if (me->hits > (short)0)
                me->flags.list_0 = 1;
            me->y += 8;
            if (me->y > obj->check_bottom)
                me->y = obj->check_bottom;
            object_set_frame(me, me->frame);
            me->steps--;
            if (me->steps == (short)0)
                anim_return(obj);
            break;
        case 4:
            FLAGS_LOW(me) &= ~(F_SHOOTABLE | F_DRAWN | F_ON_SCREEN);
            break;
        }
L1:
        ;
        if (me->flags.drawn)
            object_hurt_player(me);
    }
}
