/* Made by tools/port_enemies.py from match/enemies/sea_attacker.c: not to be edited. */
/* Sea Attacker: a sea horse. Bubbles, then it comes up from below, turns to X and dashes across, sinks,
 * and starts over, till it is hit. Launch Octopus's arms and missiles are here too. */
#include "enemy.h"

extern unsigned short anim_cmd;         /* the command of the script's step anim_run has come to */
extern struct { unsigned short set, band; } type_bands[]; /* per type: its palette set and its band */
extern int missile_set, scratch, rise2_set;
extern char sea_attacker_script[];
extern void object_spawn_at(struct object *obj, struct object *from, int dx, int dy, struct frame *frame);
extern void object_attach(struct object *part, struct object *to, struct frame *frame, short place);
extern void drop_random_item(struct object *obj);
extern void anim_run(struct anim_step *script, struct object *obj);
extern short object_hurt_player(struct object *obj);
extern void palette_set_band(int set, int band, int unused);
extern void object_reset(struct object *obj, struct object *spot, int type, struct frame *frame, int hits);
extern short spawn_in_view_x(struct object *spot, short again);
extern short object_despawn_off_x(struct object *obj, struct object *group);
#include "sea_attacker.h"

/* puts a part at one of the four places the frame of another has for them; 2 and 4 turned the other way */
void object_attach(struct object *part, struct object *to, struct frame *frame, short place)
{
    switch (place) {
    case 1:
        part->x = to->points[4];
        part->y = to->points[5];
        part->facing.all = to->facing.all;
        break;
    case 2:
        part->x = to->points[6];
        part->y = to->points[7];
        part->facing.all = to->facing.all ^ 0x80;
        break;
    case 3:
        part->x = to->points[8];
        part->y = to->points[9];
        part->facing.all = to->facing.all;
        break;
    case 4:
        part->x = to->points[10];
        part->y = to->points[11];
        part->facing.all = to->facing.all ^ 0x80;
        break;
    }
    object_set_frame(part, frame);
}

/* three missiles, spreading: they are the sea horse's */
void octopus_missiles(long x, long y, long facing)
{
    spawner.x = x;
    spawner.y = y;
    spawner.facing.all = facing;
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

/* turns to X, with his four arms (left, right: as he looks to the right) */
void octopus_turn(struct object *obj)
{
    struct object *left_arm;
    struct object *right_arm;
    struct object *right_arm_2;
    struct object *body;
    struct object *left_arm_2;
    struct object *me;                  /* his legs */

    me = obj;
    right_arm = &me[1];
    right_arm_2 = &me[2];
    body = &me[3];
    left_arm = &me[5];
    left_arm_2 = &me[6];
    if (player.x < body->x && (!body->facing.b.left) || player.x > body->x && body->facing.b.left) {
        me->facing.all ^= LEFT;
        object_set_frame(me, &stage_frames[missile_set + 1]);
        object_spawn_at(body, me, 0, 0, &stage_frames[missile_set]);
        object_attach(left_arm, body, &stage_frames[missile_set + 19], 1);
        object_attach(right_arm, body, &stage_frames[missile_set + 19], 2);
        object_attach(left_arm_2, body, &stage_frames[missile_set + 61], 3);
        object_attach(right_arm_2, body, &stage_frames[missile_set + 61], 4);
    }
}

/* the sea horse */
void enemy_2F_sea_attacker(struct object *obj)
{
    struct object *me;

    me = obj;
    if (object_despawn_off_x(obj, obj) != 0)
        me->flags.in_use = 1;
    else if (!me->flags.on_screen) {
        if (spawn_in_view_x(obj, 1) != 0) {
            scratch = obj->type;
            palette_set_band(type_bands[scratch].set, type_bands[scratch].band, 3);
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
        case 5:                         /* bubbles: it is coming */
            object_spawn(me, OBJ_SEA_ATTACKER_BUBBLE);
            goto touch;
            anim_return(obj);
            break;
        case 3:                         /* rises, 16 pixels a frame, turned to X */
            if (me->hits > (short)0) {
                FLAGS(me) |= F_SHOOTABLE | F_DRAWN | F_LIST_0;
                me->damage = 1;
            }
            if (me->x < player.x)
                me->facing.all = RIGHT;
            else
                me->facing.all = LEFT;
            me->y -= 16;
            if (me->y < obj->check_top)
                me->y = obj->check_top;
            object_set_frame(me, HOST(me->frame));
            me->steps--;
            if (me->steps == (short)0) {
                me->flags.list_0 = 0;
                anim_return(obj);
            }
            break;
        case 1:                         /* dashes, till it is out of its range */
            me->x += (me->facing.b.left) ? (-8) : (8);
            object_set_frame(me, HOST(me->frame));
            if (me->x < obj->range_left || me->x > obj->range_right) {
                me->steps = 20;
                anim_return(obj);
            }
            break;
        case 2:                         /* sinks */
            if (me->hits > (short)0)
                me->flags.list_0 = 1;
            me->y += 8;
            if (me->y > obj->check_bottom)
                me->y = obj->check_bottom;
            object_set_frame(me, HOST(me->frame));
            me->steps--;
            if (me->steps == (short)0)
                anim_return(obj);
            break;
        case 4:                         /* gone, till it comes into view again */
            FLAGS_LOW(me) &= ~(F_SHOOTABLE | F_DRAWN | F_ON_SCREEN);
            break;
        }
touch:
        ;
        if (me->flags.drawn)
            object_hurt_player(me);
    }
}
