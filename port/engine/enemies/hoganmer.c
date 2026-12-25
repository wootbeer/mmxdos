/* Made by tools/port_enemies.py from match/enemies/hoganmer.c: not to be edited. */
/* Hoganmer: a guard behind a shield, which shots bounce off. With X in its range it swings a ball on a
 * chain of six links and throws it at him, pulls it back and takes up the shield again: that is when
 * shots reach it. */
#include "enemy.h"

extern int type_slots[];                /* objects in a group, by type */
extern unsigned short anim_cmd;         /* the command of the script's step anim_run has come to */
extern struct { unsigned short set, band; } type_bands[]; /* per type: its palette set and its band */
extern int hogan_set, scratch;
extern char hoganmer_script[];
extern void palette_set_band(int set, int band, short unused);
extern void object_reset(struct object *obj, struct object *spot, int type, struct frame *frame, short hits);
extern void drop_random_item(struct object *obj);
extern void object_step(struct object *obj);
extern void object_step_back(struct object *obj);
extern void anim_run(struct anim_step *script, struct object *obj);
extern int object_face_player();
extern void object_aim_at(struct object *obj, int x, int y, int speed);
extern short object_hurt_player(struct object *obj);
extern short spawn_in_view(struct object *spot);
extern short object_despawn_off(struct object *obj, struct object *group);
#include "hoganmer.h"

/* its state; with none set the script goes on */
#define swinging      s0                /* the ball up, before the throw */
#define throwing      s1                /* the ball and its chain fly out */
#define pulling       s2                /* them back */
#define covering      s3                /* takes up the shield again */

void enemy_26_hoganmer(struct object *obj)
{
    struct object *link[6];
    struct object *ball;                /* the shield, till it is thrown */
    struct object *part;
    struct object *body;
    struct object *me;
    long i;
    long y;
    int sum;
    int n;
    long j;

    me = body = obj;
    ball = &obj[7];
    for (i = 0, part = &obj[1]; 6 > i; i++, part++)
        link[i] = part;
    if (object_despawn_off(me, obj) != 0) {
        me->flags.in_use = 1;
        return;
    }
    if (!me->flags.on_screen) {
        if (spawn_in_view(obj) != 0) {
            scratch = obj->type;
            palette_set_band(type_bands[scratch].set, type_bands[scratch].band, 3);
            object_reset(me, obj, 38, &stage_frames[hogan_set], 8);
            me->state.all = 0;
            FLAGS_LOW(me) |= F_SHOOTABLE | F_DRAWN | F_ON_SCREEN;
            me->weapon = 3;
            me->damage = 3;
            FLAGS_LOW(ball) |= F_SHOOTABLE | F_DRAWN;
            ball->weapon = 0;
            ball->hits = 1;
            ball->damage = 2;
            ball->x = me->x;
            y = me->y;
            ball->y = y;
            ball->facing.all = me->facing.all;
            object_set_frame(ball, &stage_frames[hogan_set + 2]);
            ball->steps = 32;
        }
    } else if ((short)0 < me->hits) {
        if (me->state.b.swinging) {
            me->steps += 1;
            if (me->steps < (short)2) {
                object_set_frame(me, &stage_frames[hogan_set + 1]);
                object_set_frame(ball, &stage_frames[hogan_set + 3]);
            } else if (me->steps < (short)8) {
                object_set_frame(me, &stage_frames[hogan_set + 4 + (me->steps - 2 >> 1)]);
                ball->x = me->points[4];
                ball->y = me->points[5];
                object_set_frame(ball, &stage_frames[hogan_set + 8]);
            } else {
                me->state.b.swinging = 0;
            }
        } else if (me->state.b.throwing) {
            if (me->steps--) {
                ball->x += ball->aim_x;
                ball->y += ball->aim_y;
                object_step(ball);
                object_set_frame(ball, &stage_frames[hogan_set + 8]);
                for (n = 0; 6 > n; n++) {
                    link[n]->x += link[n]->aim_x;
                    link[n]->y += link[n]->aim_y;
                    object_step(link[n]);
                    object_set_frame(link[n], &stage_frames[hogan_set + 7]);
                }
            } else {
                me->state.b.throwing = 0;
            }
        } else if (me->state.b.pulling) {
            if (me->steps--) {
                ball->x -= ball->aim_x;
                ball->y -= ball->aim_y;
                object_step_back(ball);
                object_set_frame(ball, &stage_frames[hogan_set + 8]);
                for (j = 0; j < 6; j++) {
                    link[j]->x -= link[j]->aim_x;
                    link[j]->y -= link[j]->aim_y;
                    object_step_back(link[j]);
                    object_set_frame(link[j], &stage_frames[hogan_set + 7]);
                }
            } else {
                for (i = 0; i < 6; i++)
                    link[i]->flags.drawn = 0;
                me->state.b.pulling = 0;
            }
        } else if (me->state.b.covering) {
            me->steps += 1;
            if ((short)6 > me->steps) {
                object_set_frame(me, &stage_frames[(5 - me->steps >> 1) + (hogan_set + 4)]);
                ball->x = me->points[4];
                ball->y = me->points[5];
                object_set_frame(ball, &stage_frames[hogan_set + 8]);
            } else if (me->steps < (short)10) {
                object_set_frame(me, &stage_frames[(9 - me->steps >> 1) + hogan_set]);
                ball->x = me->x;
                ball->y = me->y;
                object_set_frame(ball, &stage_frames[hogan_set + 2 + (9 - me->steps >> 1)]);
            } else {
                me->state.b.covering = 0;
                ball->steps = 32;
            }
        } else {
            anim_run(hoganmer_script, obj);
            switch (anim_cmd) {
            case 1:                     /* waits behind the shield; aims if X is in its range */
                if (me->steps < (short)4)
                    object_face_player(me);
                object_set_frame(me, &stage_frames[hogan_set]);
                ball->x = me->x;
                ball->y = me->y;
                ball->facing.all = me->facing.all;
                object_set_frame(ball, &stage_frames[hogan_set + 2]);
                if (me->steps > (short)0)
                    me->steps--;
                if (player.x >= obj->range_left && player.x <= obj->range_right
                        && player.y >= obj->check_top && player.y <= obj->check_bottom && (!me->steps)) {
                    ball->x = me->points[4];
                    ball->y = me->points[5];
                    if (me->facing.b.left)
                        object_aim_at(ball, obj->range_left, player.y, 1);
                    else
                        object_aim_at(ball, obj->range_right, player.y, 1);
                    ball->x = me->x;
                    ball->y = me->y;
                    obj->anim_step++;
                }
                break;
            case 2:                     /* swings the ball */
                me->state.b.swinging = 1;
                me->steps = 0;
                object_set_frame(me, &stage_frames[1 + hogan_set]);
                object_set_frame(ball, &stage_frames[hogan_set + 3]);
                break;
            case 3:                     /* throws: each link a part of the way of the ball */
                ball->x = me->points[4];
                ball->y = me->points[5];
                for (n = 0; n < 6; n++) {
                    link[n]->x = me->points[4];
                    link[n]->y = me->points[5];
                    link[n]->facing.all = me->facing.all;
                    sum = ball->aim_x << 8;
                    sum += (ball->dir_x < 0) ? (-ball->step_x) : (ball->step_x);
                    sum *= n + 1;
                    link[n]->step_x = (ball->dir_x < 0) ? (0x100 - (sum & 0xFF)) : (sum & 0xFF);
                    link[n]->aim_x = sum / 256;
                    link[n]->frac_x = 0;
                    link[n]->dir_x = ball->dir_x;
                    sum = ball->aim_y << 8;
                    sum += (ball->dir_y < 0) ? (-ball->step_y) : (ball->step_y);
                    sum *= n + 1;
                    link[n]->step_y = (ball->dir_y < 0) ? (0x100 - (sum & 0xFF)) : (sum & 0xFF);
                    link[n]->aim_y = sum / 256;
                    link[n]->frac_y = 0;
                    link[n]->dir_y = ball->dir_y;
                    link[n]->flags.drawn = 1;
                    object_set_frame(link[n], &stage_frames[hogan_set + 7]);
                }
                sum = ball->aim_x << 8;
                sum += (ball->dir_x < 0) ? (-ball->step_x) : (ball->step_x);
                sum *= 7;
                ball->step_x = (ball->dir_x < 0) ? (0x100 - (sum & 0xFF)) : (0xFF & sum);
                ball->aim_x = sum / 256;
                sum = ball->aim_y << 8;
                sum += (0 > ball->dir_y) ? (-ball->step_y) : (ball->step_y);
                sum *= 7;
                i = (0 > ball->dir_y) ? (0x100 - (0xFF & sum)) : (0xFF & sum);
                ball->step_y = i;
                ball->aim_y = sum / 256;
                object_set_frame(ball, &stage_frames[hogan_set + 8]);
                me->state.b.throwing = 1;
                me->steps = 19;
                break;
            case 4:                     /* pulls it back */
                me->state.b.pulling = 1;
                me->steps = 19;
                break;
            case 5:                     /* covers itself */
                me->state.b.covering = 1;
                me->steps = 0;
                object_set_frame(me, &stage_frames[hogan_set + 6]);
                ball->x = me->points[4];
                ball->y = me->points[5];
                object_set_frame(ball, &stage_frames[hogan_set + 8]);
                break;
            }
        }
        object_hurt_player(me);
        if ((unsigned short)(me->state.all & (BIT(throwing) | BIT(pulling))))
            object_hurt_player(ball);
    } else {
        object_spawn(me, OBJ_EXPLOSION);
        drop_random_item(me);
        if (!ball->flags.drawn) {
            ball->x = (rand() & 7) + me->x - 4;
            ball->y = (rand() & 7) + me->y - 4;
        }
        KEEP(ball->frame, &stage_frames[hogan_set + 8]);
        ball->aim_x = (rand() & 7) - 4;
        ball->aim_y = (rand() & 3) - 5;
        object_spawn(ball, OBJ_DEBRIS_FALLING);
        for (j = 0; (short)6 > j; j++) {
            if (!link[j]->flags.drawn) {
                link[j]->x = me->x + (rand() & 7) - 4;
                link[j]->y = me->y + (rand() & 7) - 4;
            }
            KEEP(link[j]->frame, &stage_frames[hogan_set + 7]);
            link[j]->aim_x = (7 & rand()) - 4;
            link[j]->aim_y = (rand() & 3) - 5;
            object_spawn(link[j], OBJ_DEBRIS_FALLING);
        }
        for (n = 0; n < type_slots[obj->type]; n++) {
            FLAGS(&obj[n]) = 0;
            obj[n].state.all = 0;
        }
    }
}
