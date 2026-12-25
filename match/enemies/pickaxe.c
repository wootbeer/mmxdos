/* Pickaxe: the Dig Labour's pickaxe. */
#include "enemy.h"

extern int probe_w;                     /* layer_render's probe: w, then dx at 29F230, h 29F25C, dy 29F234 */
extern unsigned short anim_cmd;         /* anim_run's command: 0x8000 more; then part, frame, dx */
extern int probe_dy, probe_h, probe_dx, mineman_set;
extern char pickaxe_script[];
extern void anim_run(struct anim_step *script, struct object *obj);
extern short object_hurt_player(struct object *obj);
extern short object_despawn_off(struct object *obj, struct object *group);

/* the Dig Labour's pickaxe */
void enemy_42_pickaxe(struct object *obj)
{
    short frac;
    short step;
    short step2;
    long n;
    long n3;
    short s;
    long n2;

    probe_dy = -32;
    probe_h = 32;
    probe_dx = -32;
    probe_w = 32;
    if (object_despawn_off(obj, 0) != 0) {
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
            obj->state.b.s1 = 1;
            obj->steps = 0;
            obj->damage = 2;
        } else {
            anim_run(pickaxe_script, obj);
            if (anim_cmd == (unsigned short)1)
                obj->facing.all ^= 0x80;
            if (obj->state.b.s1) {
                if (player.x < obj->x)
                    obj->dir_x = 0xFF;
                else if (player.x > obj->x)
                    obj->dir_x = 1;
                else
                    obj->dir_x = 0;
                if ((unsigned char)obj->dir_x) {
                    n3 = player.x - obj->x;
                    if (n3 < 0)
                        n3 = -n3;
                    n = n3;
                    n = n % 25 << 8;
                    n3 = player.x - obj->x;
                    n2 = (n3 < 0) ? (-n3) : (n3);
                    n = (unsigned short)n;
                    obj->step_x = n / n2;
                } else {
                    obj->step_x = 0;
                }
                obj->frac_x = 0;
                obj->speed_x = (player.x - obj->x) / 25;
                obj->speed_y = -12;
                obj->state.b.s1 = 0;
            }
            obj->speed_y++;
            obj->x += obj->speed_x;
            obj->y += obj->speed_y;
            frac = obj->frac_x;
            step = obj->step_x;
            step2 = step;
            step = step2;
            s = frac;
            s += step;
            obj->frac_x = s;
            if ((unsigned short)(s & 0xFF00))
                obj->x += obj->dir_x;
            object_set_frame(obj, obj->frame);
        }
        if (object_hurt_player(obj) != 0) {
            FLAGS(obj) = 0;
            obj->state.b.s0 = 1;
        }
    }
}
