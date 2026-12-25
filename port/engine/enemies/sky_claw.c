/* Made by tools/port_enemies.py from match/enemies/sky_claw.c: not to be edited. */
/* Sky Claw: a flying claw. To and fro till X is below, then it drops on him,
 * carries him off and blows up. */
#include "enemy.h"

extern int type_slots[];                /* objects in a group, by type */
extern struct { unsigned short set, band; } type_bands[]; /* per type: its palette set and its band */
extern unsigned short anim_cmd;         /* the command of the script's step anim_run has come to */
extern int scratch, skyclaw_set;
extern char sky_claw_script[];
extern void drop_random_item(struct object *obj);
extern void palette_set_band(int set, int band, int unused);
extern short spawn_in_view(struct object *spot);
extern short object_hurt_player(struct object *obj);
extern void anim_run(struct anim_step *script, struct object *obj);
extern void anim_goto(struct anim_step *script, struct object *obj, unsigned short label);
extern void object_spawn_at(struct object *obj, struct object *from, int dx, int dy, struct frame *frame);
extern void object_reset(struct object *obj, struct object *spot, int type, struct frame *frame, int hits);
#include "sky_claw.h"

/* its state */
#define looking         s0              /* goes to and fro, till X is below */
#define dropping        s1              /* at him */
#define rising          s2              /* back up */
#define holding         s3              /* it has X */
#define carrying        s4              /* goes to and fro with him, 50 frames */
#define entering        s5              /* comes up to its height first */

/* a flying claw that grabs X */
void enemy_22_sky_claw(struct object *obj)
{
    struct object *me;
    long i;
    struct object *rotor;
    struct object *claw;

    me = obj;
    rotor = &obj[1];
    claw = &obj[2];
    if (!me->flags.on_screen) {
        if (spawn_in_view(obj) != 0 || stage == STAGE_LAUNCH_OCTOPUS) {
            scratch = obj->type;
            palette_set_band(type_bands[scratch].set, type_bands[scratch].band, 3);
            object_reset(me, obj, 34, &stage_frames[skyclaw_set], 2);
            object_reset(rotor, obj, 34, &stage_frames[skyclaw_set + 1], 0);
            object_reset(claw, obj, 34, &stage_frames[skyclaw_set + 4], 0);
            FLAGS_LOW(me) |= F_SHOOTABLE | F_DRAWN | F_ON_SCREEN;
            rotor->flags.drawn = 1;
            claw->flags.drawn = 1;
            claw->facing.all = 0;
            me->aim_x = 3;
            me->weapon = 3;
            me->damage = 2;
            obj->anim_step = 0;
        }
    } else if (me->hits > (short)0) {
        if (spawn_in_view(obj) != 0) {
            scratch = obj->type;
            palette_set_band(type_bands[scratch].set, type_bands[scratch].band, 3);
        }
        if (me->state.b.entering) {
            if (me->y > obj->check_top) {
                me->y -= 2;
            } else {
                me->state.b.entering = 0;
                claw->flags.list_2 = 1;
            }
            object_set_frame(me, HOST(me->frame));
        } else if (AS_INT(me->state) & (BIT(looking) | BIT(carrying))) {
            me->x += me->aim_x;
            me->y += ((unsigned short)(((unsigned short)(me->steps++)) & 1)) ? (-1) : (1);
            if (me->x > obj->range_right && me->aim_x > 0)
                me->aim_x = -3;
            if (me->x < obj->range_left && me->aim_x < 0)
                me->aim_x = 3;
            object_set_frame(me, &stage_frames[skyclaw_set]);
            if (player.x - 4 <= me->x && player.x + 4 >= me->x && player.y - 32 > me->y && me->state.b.looking
                    && (!player.state.x.held))
                me->state.b.looking = 0;
            else if (me->state.b.carrying && me->steps > me->timer)
                me->state.b.carrying = 0;
            if (me->state.b.looking)
                object_hurt_player(me);
        } else if (me->state.b.dropping) {
            me->y += 4;
            object_set_frame(me, &stage_frames[skyclaw_set]);
            if (me->y > obj->check_bottom || me->points[5] >= player.y)
                me->state.b.dropping = 0;
        } else if (me->state.b.rising) {
            me->y -= 2;
            object_set_frame(me, &stage_frames[skyclaw_set]);
            me->steps++;
            if (me->steps == (short)2)
                KEEP(claw->frame, &stage_frames[skyclaw_set + 4]);
            if (me->y <= obj->check_top)
                me->state.b.rising = 0;
        } else {
            anim_run(sky_claw_script, obj);
            switch (anim_cmd) {
            case 6:                     /* comes up to its height */
                me->state.b.entering = 1;
                break;
            case 1:                     /* looks for X */
                me->state.b.looking = 1;
                me->steps = 0;
                KEEP(claw->frame, &stage_frames[skyclaw_set + 4]);
                break;
            case 2:                     /* drops, the claw open */
                me->state.b.dropping = 1;
                KEEP(claw->frame, &stage_frames[skyclaw_set + 5]);
                break;
            case 3:                     /* shuts the claw, on X if he is there, and rises */
                if (me->points[5] >= player.top && me->points[5] <= player.bottom) {
                    if (me->points[4] >= player.left && me->points[4] <= player.right
                        && (!player.state.x.held)) {
                        player.state.x.held = 1;
                        me->state.b.holding = 1;
                    }
                }
                me->state.b.rising = 1;
                KEEP(claw->frame, &stage_frames[skyclaw_set + 6]);
                me->steps = 0;
                break;
            case 4:                     /* carries him; without him, starts again */
                if (me->state.b.holding) {
                    me->state.b.carrying = 1;
                    me->steps = 0;
                    me->timer = 50;
                    KEEP(claw->frame, &stage_frames[skyclaw_set + 4]);
                } else {
                    anim_goto(sky_claw_script, obj, 0x8000);
                }
                break;
            case 5:                     /* hurts him and blows up */
                if (player.state.x.held)
                    object_hurt_player(me);
                me->hits = 0;
                break;
            }
        }
        object_spawn_at(rotor, me, 0, 0, &stage_frames[skyclaw_set + 1 + (rotor->steps >> 1)]);
        object_spawn_at(claw, me, 0, 0, HOST(claw->frame));
        rotor->steps++;
        if (rotor->steps > (short)5)
            rotor->steps = 0;
        if (me->state.b.holding) {
            player.x = me->points[4];
            player.y = me->points[5];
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
