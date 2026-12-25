/* Made by tools/port_enemies.py from match/enemies/mine_cart.c: not to be edited. */
/* Mine cart: starts once X gets on, bounces off walls, flies off the top of a slope, runs enemies over. */
#include "enemy.h"

extern int cart_sample;                 /* the sample its sound is on, 8 for none */
extern int probe_w;                     /* layer_render's probe: w, then dx at 29F230, h 29F25C, dy 29F234 */
extern int shake;                       /* the screen shakes this many frames */
extern int player_shots;                /* X's three shots */
extern struct { unsigned short set, band; } type_bands[]; /* per type: its palette set and its band */
extern unsigned short screen_lit;       /* the picture is faded in */
extern int probe_h, probe_dy, wisp_set, scratch;
extern unsigned short cart_rolling, land_hit;
extern unsigned char player_shot_flags;
extern short object_despawn_off_x(struct object *obj, struct object *group);
extern void object_save_box(struct object *obj);
extern unsigned short layer_render(struct object *obj, int layer, int flags);
extern void object_spawn_at();
extern short hitbox_collide(struct object *a, struct object *b);
extern short object_hurt_player(struct object *obj);
extern void palette_set_band(int set, int band, int unused);
extern void object_reset(struct object *obj, struct object *spot, int type, struct frame *frame, int hits);
extern short spawn_in_view_x(struct object *spot, short again);
#include "mine_cart.h"

/* its state */
#define waiting      s0                 /* till X gets on */
#define started      s1                 /* (set, never read) */
#define on_floor     s2

/* the mine cart's sound, on and on while it rolls */
void cart_sound_next(int sample)
{
    if (sound_effects_on && cart_sample < 8 && (player.type == XT_PLAY || player.type == XT_SCRIPTED))
        sound_replay(sample, SND_CART, ROUTINE(cart_sound_next));
    else
        cart_sample = 8;
}

/* a cart X rides; it runs enemies over */
void enemy_40_mine_cart(struct object *obj)
{
    long bounced;
    short met;
    struct object *me;                  /* the wheels */
    long i;
    struct object *cart;

    me = obj;
    cart = &obj[1];
    probe_h = 10;
    probe_dy = -10;
    if (object_despawn_off_x(obj, obj) != 0) {
        cart_rolling = 0;
        cart_sample = 8;
        me->flags.in_use = 1;
    } else {
        if (!me->flags.on_screen) {
            if ((short)0 != spawn_in_view_x(obj, 0) || obj->spawn_x < (short)0x1E0 && player.x < 0x1E0
                    && (!screen_lit)) {
                scratch = obj->type;
                palette_set_band(type_bands[scratch].set, type_bands[scratch].band, 3);
                object_reset(me, obj, 64, &stage_frames[wisp_set], 1);
                FLAGS_LOW(me) |= F_DRAWN | F_ON_SCREEN;
                me->state.all = 0;
                me->state.b.waiting = 1;
                me->speed_x = 0;
                me->speed_y = 0;
                me->aim_x = 0;
                me->aim_y = 0;
                me->steps = 0;
                me->timer = 0;
                me->damage = 0;
                object_spawn_at(cart, me, 0, 0, &stage_frames[wisp_set + 2]);
                cart->type = obj->type;
                FLAGS_LOW(cart) |= F_SOLID | F_DRAWN;
                cart->state.all = 0;
                cart->damage = 2;
            }
            cart_rolling = 0;
        } else if (me->hits > (short)0) {
            object_save_box(me);
            object_save_box(cart);
            if (me->state.b.waiting) {
                push_x = 0;
                push_y = 0;
                land_hit = met = layer_render(me, 1, 1);
                me->y += push_y;
                object_set_frame(me, &stage_frames[wisp_set]);
                if ((unsigned short)(land_hit & MET_FLOOR))
                    me->state.b.on_floor = 1;
                if (cart->flags.ridden) {
                    me->aim_x = 1;
                    *((unsigned char *)(&me->state)) &= ~(BIT(waiting) | BIT(started));
                    me->state.b.started = 1;
                }
            } else {
                push_x = me->aim_x;
                if (me->state.b.on_floor)
                    push_y = probe_w;
                else if ((!((unsigned short)me->timer)) || me->timer == (short)4)
                    push_y = 0;
                else
                    push_y = -1;
                me->timer++;
                if (me->timer > (short)6)
                    me->timer = 0;
                land_hit = met = layer_render(me, 1, 1);
                if (((unsigned char)(met & MET_FLOOR)) == 0 || me->state.b.on_floor
                    && me->aim_y < (unsigned short)0
                        && push_y >= 0) {
                    if (((unsigned char)(land_hit & MET_FLOOR)) != 0) {
                        if (me->aim_y < (-3))
                            push_y = -4;
                        else
                            push_y = -3;
                    } else if (me->state.b.on_floor)
                        push_y = -1;
                    me->speed_y = push_y;
                    me->state.b.on_floor = 0;
                    cart_rolling = 0;
                } else if (MET_FLOOR & AS_INT((*(unsigned char *)&land_hit))) {
                    if (!me->state.b.on_floor)
                        object_spawn(me, OBJ_CART_LANDING);
                    me->state.b.on_floor = 1;
                    cart_rolling = 1;
                }
                if ((unsigned short)(land_hit & MET_SIDE)) {
                    bounced = -me->last_speed_x;
                    me->speed_x = bounced;
                    me->aim_x = -me->aim_x;
                }
                me->x += push_x;
                me->y += push_y;
                me->aim_y = push_y;
                object_set_frame(me, &stage_frames[(me->steps >> 1) + wisp_set]);
                me->steps++;
                if (me->steps > (short)3)
                    me->steps = 0;
                if ((!shake) && cart->flags.ridden)
                    shake = 15;
                if ((unsigned short)(land_hit & MET_PIT))
                    me->hits = 0;
                if (cart->flags.ridden) {
                    player.speed_y = push_y;
                    player_speed_limit[0] = -10;
                    player_speed_limit[1] = 10;
                }
            }
            object_spawn_at(cart, me, (short)0, 0, &stage_frames[wisp_set + 2]);
            cart->last_speed_x = push_x;
            cart->last_speed_y = push_y;
            cart->speed_x = push_x;
            cart->speed_y = push_y;
            for (i = 0; (unsigned short)i < enemy_count; i++) {
                if (enemies[(unsigned short)i].flags.shootable) {
                    if (&enemies[(unsigned short)i] != obj
                            && 0 != hitbox_collide(&enemies[(unsigned short)i], cart))
                        enemies[(unsigned short)i].hits = 0;
                }
            }
            if (player.bottom >= cart->bottom
                && (weapon != ROLLING_SHIELD || (!(AS_INT(player_shot_flags) & 0x80))
                    || player_shots != 15)) {
                player.left -= 6;
                player.right += 6;
                object_hurt_player(cart);
                player.left += 6;
                player.right -= 6;
            }
        } else {
            cart_rolling = 0;
            object_spawn(obj, OBJ_EXPLOSION);
            FLAGS_LOW(obj) &= ~(F_DRAWN | F_ON_SCREEN);
            me->state.all = 0;
            FLAGS(cart) = 0;
            cart->state.all = 0;
        }
        if (cart_rolling && cart_sample >= (short)8)
            cart_sample = sound_play_then(SND_CART, ROUTINE(cart_sound_next));
        else if ((!cart_rolling) && cart_sample < 8)
            cart_sample = 8;
    }
}
