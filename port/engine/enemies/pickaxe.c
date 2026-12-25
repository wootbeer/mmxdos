/* Made by tools/port_enemies.py from match/enemies/pickaxe.c: not to be edited. */
/* Pickaxe: the Dig Labour's pickaxe. */
#include "enemy.h"

extern int probe_w;                     /* layer_render's probe: w, then dx at 29F230, h 29F25C, dy 29F234 */
extern unsigned short anim_cmd;         /* the command of the script's step anim_run has come to */
extern int probe_dy, probe_h, probe_dx, mineman_set;
extern char pickaxe_script[];
extern void anim_run(struct anim_step *script, struct object *obj);
extern short object_hurt_player(struct object *obj);
extern short object_despawn_off(struct object *obj, struct object *group);
#include "pickaxe.h"

/* its state */
#define struck          s0              /* it hit X: tells the Dig Labour */
#define thrown          s1              /* just now: its speed is to be set */

/* thrown so as to come down where X was, 25 frames later */
void enemy_42_pickaxe(struct object *obj)
{
    short frac;
    short step;
    short step2;
    long rest;
    long gap;
    short sum;
    long gap_2;

    probe_dy = -32;
    probe_h = 32;
    probe_dx = -32;
    probe_w = 32;
    if (object_despawn_off(obj, NOTHING) != 0) {
        FLAGS(obj) = 0;
        obj->state.all = 0;
    } else {
        if (!obj->flags.on_screen) {
            obj->x = obj->spawn_x;
            obj->y = obj->spawn_y;
            obj->facing.all = obj->spawn_facing;
            obj->speed_x = 0;
            obj->speed_y = 0;
            obj->anim_step = 0;
            object_set_frame(obj, &stage_frames[mineman_set + 6]);
            FLAGS_LOW(obj) |= F_DRAWN | F_ON_SCREEN;
            obj->state.b.thrown = 1;
            obj->steps = 0;
            obj->damage = 2;
        } else {
            anim_run(pickaxe_script, obj);
            if (anim_cmd == (unsigned short)1)
                obj->facing.all ^= 0x80;
            if (obj->state.b.thrown) {
                if (player.x < obj->x)
                    obj->dir_x = 0xFF;
                else if (player.x > obj->x)
                    obj->dir_x = 1;
                else
                    obj->dir_x = 0;
                if ((unsigned char)obj->dir_x) {
                    gap = player.x - obj->x;
                    if (gap < 0)
                        gap = -gap;
                    rest = gap;
                    rest = rest % 25 << 8;
                    gap = player.x - obj->x;
                    gap_2 = (gap < 0) ? (-gap) : (gap);
                    rest = (unsigned short)rest;
                    obj->step_x = rest / gap_2;
                } else {
                    obj->step_x = 0;
                }
                obj->frac_x = 0;
                obj->speed_x = (player.x - obj->x) / 25;
                obj->speed_y = -12;
                obj->state.b.thrown = 0;
            }
            obj->speed_y++;
            obj->x += obj->speed_x;
            obj->y += obj->speed_y;
            frac = obj->frac_x;
            step = obj->step_x;
            step2 = step;
            step = step2;
            sum = frac;
            sum += step;
            obj->frac_x = sum;
            if ((unsigned short)(sum & 0xFF00))
                obj->x += obj->dir_x;
            object_set_frame(obj, HOST(obj->frame));
        }
        if (object_hurt_player(obj) != 0) {
            FLAGS(obj) = 0;
            obj->state.b.struck = 1;
        }
    }
}
