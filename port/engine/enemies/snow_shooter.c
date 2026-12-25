/* Made by tools/port_enemies.py from match/enemies/snow_shooter.c: not to be edited. */
/* Snow Shooter: stands on its post and throws snow at X. The post is the first object. */
#include "enemy.h"

extern unsigned short anim_cmd;         /* the command of the script's step anim_run has come to */
extern struct { unsigned short set, band; } type_bands[]; /* per type: its palette set and its band */
extern char snow_shooter_script[];
extern int aimed_set, scratch;
extern void drop_random_item(struct object *obj);
extern void anim_goto(struct anim_step *script, struct object *obj, unsigned short label);
extern void anim_run(struct anim_step *script, struct object *obj);
extern short object_hurt_player(struct object *obj);
extern void palette_set_band(int set, int band, int unused);
extern void object_reset(struct object *obj, struct object *spot, int type, struct frame *frame, int hits);
extern short spawn_in_view(struct object *spot);
extern short object_despawn_off(struct object *obj, struct object *group);
#include "snow_shooter.h"

/* its state */
#define looking         s0              /* at X; more above or below than beside: starts again */
#define throwing        s1

/* throws snow at X */
void enemy_2C_snow_shooter(struct object *obj)
{
    short cmd;
    short cmd2;
    struct object *me;
    long gap_x;
    long gap_y;
    long gap;
    struct object *head;
    struct object *arm;

    me = obj;
    head = &obj[1];
    arm = &obj[2];
    if (object_despawn_off(obj, obj) != 0)
        me->flags.in_use = 1;
    else if (!me->flags.on_screen) {
        if (spawn_in_view(obj) != 0) {
            scratch = obj->type;
            palette_set_band(type_bands[scratch].set, type_bands[scratch].band, 3);
            object_reset(me, obj, 44, &stage_frames[aimed_set], 8);
            me->state.all = 0;
            FLAGS_LOW(me) |= F_SHOOTABLE | F_DRAWN | F_ON_SCREEN;
            me->weapon = 1;
            me->damage = 3;
            object_reset(head, obj, 44, &stage_frames[aimed_set + 1], 0);
            head->state.all = 0;
            FLAGS_LOW(head) |= F_DRAWN | F_ON_SCREEN;
            object_reset(arm, obj, 44, &stage_frames[aimed_set + 4], 0);
            arm->state.all = 0;
            FLAGS_LOW(arm) |= F_DRAWN | F_ON_SCREEN;
            obj->anim_step = 0;
        }
    } else if (me->hits > (short)0) {
        if (me->state.b.looking) {
            if (me->x <= player.x)
                me->facing.all = 0;
            else
                me->facing.all = 0x80;
            head->facing.all = me->facing.all;
            arm->facing.all = head->facing.all;
            gap = me->x - player.x;
            if (gap < 0)
                gap = -gap;
            gap_x = gap;
            gap_y = me->y - player.y;
            if (gap_y < 0)
                gap_y = -gap_y;
            if (gap_x < gap_y)
                anim_goto(snow_shooter_script, obj, 0x8000);
            me->state.b.looking = 0;
        }
        if (me->state.b.throwing) {
            object_set_frame(arm, &stage_frames[aimed_set + 4 + (me->timer >> 2)]);
            if (me->timer < (short)6) {
                head->y++;
                arm->y++;
                object_set_frame(head, &stage_frames[aimed_set + 1 + (me->timer >> 1)]);
                if (me->timer == (short)2)
                    object_spawn(head, OBJ_SNOW_SHOOTER_PUFF);
            } else if (me->timer < (short)12) {
                head->y--;
                arm->y--;
                object_set_frame(head, &stage_frames[aimed_set + 1 + (11 - me->timer >> 1)]);
            } else if (me->timer == (short)24 && (player.x < me->x && me->facing.b.left
                    || player.x >= me->x && (!me->facing.b.left)))
                object_spawn(arm, OBJ_SNOW_SHOOTER_SHOT);
            me->timer++;
            if (me->timer >= (short)32) {
                object_set_frame(arm, &stage_frames[aimed_set + 4]);
                me->state.b.throwing = 0;
                me->timer = 0;
                obj->anim_step++;
            }
        } else {
            anim_run(snow_shooter_script, obj);
            cmd = anim_cmd;
            cmd2 = cmd;
            cmd = cmd2;
            switch (cmd) {
            case 1:                     /* turns to X */
                me->state.b.looking = 1;
                break;
            case 2:                     /* throws a snowball */
                me->state.b.throwing = 1;
                me->timer = 0;
                break;
            }
        }
        object_hurt_player(me);
    } else {
        object_spawn(me, OBJ_EXPLOSION);
        drop_random_item(obj);
        FLAGS_LOW(me) &= ~(F_SHOOTABLE | F_DRAWN | F_ON_SCREEN);
        FLAGS_LOW(head) &= ~(F_DRAWN | F_ON_SCREEN);
        FLAGS_LOW(arm) &= ~(F_DRAWN | F_ON_SCREEN);
    }
}
