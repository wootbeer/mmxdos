/* Made by tools/port_enemies.py from match/enemies/snowball.c: not to be edited. */
/* A snowball that rolls the way it faces, growing (and hurting more) as it goes. It bounces after a
 * fall, and breaks on a wall. */
#include "enemy.h"

extern int probe_w;                     /* layer_render's probe: w, then dx at 29F230, h 29F25C, dy 29F234 */
extern unsigned short anim_cmd;         /* the command of the script's step anim_run has come to */
extern struct { unsigned short set, band; } type_bands[]; /* per type: its palette set and its band */
extern int probe_dy, probe_h, probe_dx, hold_set, scratch;
extern char snowball_script[];
extern void drop_random_item(struct object *obj);
extern unsigned short layer_render(struct object *obj, int layer, int flags);
extern short object_hurt_player(struct object *obj);
extern void anim_run(struct anim_step *script, struct object *obj);
extern void palette_set_band(int set, int band, int unused);
extern void object_reset(struct object *obj, struct object *spot, int type, struct frame *frame, int hits);
extern short spawn_in_view(struct object *spot);
#include "snowball.h"

/* its state */
#define rolling  s0                     /* or falling */
#define bouncing s1                     /* till it is down again */

void enemy_2B_snowball(struct object *obj)
{
    struct object *me;
    long unused;
    unsigned short hit;

    me = obj;
    unused = 0;
    if (!me->flags.on_screen) {
        if (spawn_in_view(obj) != 0) {
            scratch = obj->type;
            palette_set_band(type_bands[scratch].set, type_bands[scratch].band, 3);
            object_reset(me, obj, 43, &stage_frames[hold_set], 4);
            me->state.all = 0;
            FLAGS_LOW(me) |= F_SHOOTABLE | F_DRAWN | F_ON_SCREEN;
            me->speed_y = 0;
            *((unsigned char *)(((char *)me) + 174)) = MET_FLOOR;   /* its _ae: what it met last */
            me->timer = 0;
            me->weapon = 3;
            me->damage = 1;
            obj->anim_step = 0;
        }
    } else if (me->hits > (short)0) {
        if (AS_INT(me->state) & (BIT(bouncing) | BIT(rolling))) {
            push_x = (me->facing.b.left) ? (-1) : (1);
            push_y = 0;
            probe_dy = -4;
            probe_h = 4;
            probe_dx = -6;
            probe_w = 4;
            hit = layer_render(me, 1, 1);
            me->x += push_x;
            me->y += push_y;
            object_set_frame(me, &stage_frames[((me->timer & 7 | (me->timer & 0x30) >> 1) >> 1) + hold_set]);
            if ((!((unsigned short)(((unsigned short)me->timer) & 0x7)))
                    && ((unsigned short)((unsigned short)hit & MET_FLOOR)))
                object_spawn(me, OBJ_SNOWBALL_MARK);
            me->timer++;
            if (me->timer < (short)16)
                me->damage = 1;
            else if (me->timer < (short)32)
                me->damage = 2;
            else if (me->timer < (short)48)
                me->damage = 3;
            else
                me->timer = 32;
            if ((!((*((int *)((unsigned char *)(((char *)me) + 174)))) & MET_FLOOR))
                    && ((unsigned short)((unsigned short)hit & MET_FLOOR)) && me->state.b.rolling) {
                *((unsigned char *)(&me->state)) &= ~(BIT(bouncing) | BIT(rolling));
                me->state.b.bouncing = 1;
                me->speed_y = -6;
            } else if (me->state.b.bouncing && ((unsigned short)((unsigned short)hit & MET_FLOOR))) {
                *((unsigned char *)(&me->state)) &= ~(BIT(bouncing) | BIT(rolling));
                me->state.b.rolling = 1;
                obj->anim_step++;
            }
            *((unsigned char *)(((char *)me) + 174)) = hit;
            if ((unsigned short)((unsigned short)hit & MET_SIDE)) {
                KEEP(me->frame, &stage_frames[hold_set + 13]);
                me->aim_x = (me->facing.b.left) ? (4) : (-4);
                me->aim_y = -2;
                object_spawn(me, OBJ_SNOWBALL_PIECE);
                KEEP(me->frame, &stage_frames[hold_set + 14]);
                me->aim_x = (me->facing.b.left) ? (6) : (-6);
                me->aim_y = -2;
                object_spawn(me, OBJ_SNOWBALL_PIECE);
                KEEP(me->frame, &stage_frames[hold_set + 14]);
                me->aim_x = (me->facing.b.left) ? (2) : (-2);
                me->aim_y = -6;
                object_spawn(me, OBJ_SNOWBALL_PIECE);
                KEEP(me->frame, &stage_frames[hold_set + 15]);
                me->aim_x = (me->facing.b.left) ? (8) : (-8);
                me->aim_y = 0;
                object_spawn(me, OBJ_SNOWBALL_PIECE);
                KEEP(me->frame, &stage_frames[hold_set + 15]);
                me->aim_x = (me->facing.b.left) ? (1) : (-1);
                me->aim_y = -10;
                object_spawn(me, OBJ_SNOWBALL_PIECE);
                FLAGS_LOW(me) &= ~(F_SHOOTABLE | F_DRAWN | F_ON_SCREEN);
                sound_play(SND_SNOWBALL_BREAKS);
            }
        } else {
            anim_run(snowball_script, obj);
            switch (anim_cmd) {
            case 1:                 /* rolls */
                me->state.b.rolling = 1;
                break;
            }
        }
        object_hurt_player(me);
    } else {
        object_spawn(me, OBJ_EXPLOSION);
        drop_random_item(obj);
        FLAGS_LOW(me) &= ~(F_SHOOTABLE | F_DRAWN | F_ON_SCREEN);
    }
}
