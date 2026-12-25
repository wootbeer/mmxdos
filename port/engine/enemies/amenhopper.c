/* Made by tools/port_enemies.py from match/enemies/amenhopper.c: not to be edited. */
/* Amenhopper: a water strider. On water it skates at X; on land, or with a wall before it, it hops. Now
 * and then it leaves a mine. */
#include "enemy.h"

extern unsigned short anim_cmd;         /* the command of the script's step anim_run has come to */
extern struct { unsigned short set, band; } type_bands[]; /* per type: its palette set and its band */
extern unsigned short land_hit;
extern int ball_set, probe_dy, probe_h, scratch;
extern unsigned char land_hit_high;
extern char amenhopper_script[];
extern void drop_random_item(struct object *obj);
extern unsigned short layer_render(struct object *obj, int layer, int flags);
extern void anim_run(struct anim_step *script, struct object *obj);
extern short object_hurt_player(struct object *obj);
extern void palette_set_band(int set, int band, int unused);
extern void object_reset(struct object *obj, struct object *spot, int type, struct frame *frame, int hits);
extern short spawn_in_view(struct object *spot);
extern short object_despawn_off(struct object *obj, struct object *group);
#include "amenhopper.h"

/* its state; with none set the script goes on */
#define hopping       s0                /* till it lands, on the floor or the water */
#define skating       s1                /* on the water, slower and slower */

/* land_hit here: MET_FLOOR, 0x1000 on water, 0x80 a wall ahead */
void enemy_34_amenhopper(struct object *obj)
{
    long speed;
    short hit;
    struct object *me;

    me = obj;
    if (object_despawn_off(me, me) != 0)
        me->flags.in_use = 1;
    else if (!me->flags.on_screen) {
        if (spawn_in_view(me) != 0) {
            scratch = me->type;
            palette_set_band(type_bands[scratch].set, type_bands[scratch].band, 3);
            object_reset(me, me, 52, &stage_frames[ball_set], 2);
            FLAGS_LOW(me) |= F_SHOOTABLE | F_DRAWN | F_ON_SCREEN;
            me->state.all = 0;
            me->weapon = 3;
            me->damage = 2;
            me->speed_x = 0;
            me->speed_y = 0;
            me->anim_step = 0;
        }
    } else if (me->hits > (short)0) {
        if (me->state.b.hopping) {
            push_x = (me->facing.b.left) ? (-4) : (4);
            hit = layer_render(me, 1, 1);
            me->x += push_x;
            me->y += push_y;
            me->bottom += push_y;
            land_hit = hit & MET_FLOOR;
            if ((unsigned short)(map_attr_at(me->x, me->bottom, 1).all & 0x1000)) {
                me->y -= me->bottom & 0xF;
                me->speed_x = 0;
                me->speed_y = 0;
                land_hit |= 0x1000 | MET_FLOOR;
            }
            if (push_y < 0)
                object_set_frame(me, &stage_frames[ball_set + 2]);
            else
                object_set_frame(me, &stage_frames[ball_set + 3]);
            if (AS_INT((*(unsigned char *)&land_hit)) & MET_FLOOR) {
                me->state.b.hopping = 0;
                if (AS_INT(land_hit_high) & 0x10)
                    object_set_frame(me, &stage_frames[ball_set + 5]);
                else
                    object_set_frame(me, &stage_frames[ball_set + 4]);
                me->anim_step++;
            }
        } else if (me->state.b.skating) {
            if (!((unsigned short)(((unsigned short)(me->steps++)) & 3)))
                me->speed_x += (me->facing.b.left) ? (1) : (-1);
            probe_dy = -8;
            probe_h = 8;
            push_x = me->speed_x;
            land_hit = layer_render(me, 1, 0);
            me->x += push_x;
            if (AS_INT(me->steps) & 0x2)
                object_set_frame(me, &stage_frames[ball_set + 6]);
            else
                object_set_frame(me, &stage_frames[ball_set + 7]);
            if (!me->speed_x) {
                me->state.b.skating = 0;
                object_set_frame(me, &stage_frames[ball_set + 1]);
                me->anim_step++;
            }
        } else {
            anim_run(amenhopper_script, me);
            switch (anim_cmd) {
            case 1:                     /* turns to X, or back into its range; maybe a mine */
                if (me->x < me->range_left)
                    me->facing.all = RIGHT;
                else if (me->x > me->range_right)
                    me->facing.all = LEFT;
                else if (player.x - me->x > 0)
                    me->facing.all = RIGHT;
                else
                    me->facing.all = LEFT;
                object_set_frame(me, &stage_frames[ball_set]);
                if (!(((unsigned char)(rand() & 0x1F)) != 0))
                    object_spawn(me, OBJ_AMENHOPPER_MINE);
                break;
            case 2:                     /* skates or hops */
                land_hit = map_attr_at(me->x, me->bottom, 1).all & 0x1000;
                if (me->facing.b.left)
                    land_hit |= map_attr_at(me->left - 8, me->bottom - 1, 1).all & A_WALL;
                else
                    land_hit |= map_attr_at(me->right + 8, me->bottom - 1, 1).all & A_WALL;
                if ((!(AS_INT(land_hit_high) & 0x10)) || AS_INT((*(unsigned char *)&land_hit)) & 0x80) {
                    push_x = (me->facing.b.left) ? (-4) : (4);
                    push_y = -10;
                    layer_render(me, 1, 1);
                    me->x += push_x;
                    me->y += push_y;
                    object_set_frame(me, &stage_frames[ball_set + 2]);
                    me->state.b.hopping = 1;
                } else {
                    if (me->facing.b.left)
                        speed = -8;
                    else
                        speed = 8;
                    push_x = speed;
                    me->speed_x = speed;
                    layer_render(me, 1, 0);
                    me->x += push_x;
                    me->steps = 0;
                    object_set_frame(me, &stage_frames[ball_set + 6]);
                    me->state.b.skating = 1;
                }
                break;
            }
        }
        object_hurt_player(me);
    } else {
        object_spawn(me, OBJ_EXPLOSION);
        drop_random_item(me);
        FLAGS_LOW(me) &= ~(F_SHOOTABLE | F_DRAWN | F_ON_SCREEN);
    }
}
