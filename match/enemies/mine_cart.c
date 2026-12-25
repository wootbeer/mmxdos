/* Mine cart: a cart X rides; it runs enemies over. */
#include "enemy.h"

extern int cart_sample;                 /* the sample its sound is on, 8 for none */
extern int probe_w;                     /* layer_render's probe: w, then dx at 29F230, h 29F25C, dy 29F234 */
extern int shake;                       /* the screen shakes this many frames */
extern int player_shots;                /* X's three shots */
extern struct { unsigned short first, count; } type_bands[]; /* per type: palette_set_band's arguments */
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
extern void palette_set_band(int band, int count, int set);
extern void object_reset(struct object *obj, struct object *spot, int type, struct frame *frame, int hits);
extern short spawn_in_view_x(struct object *spot, short again);

/* the mine cart's sound, on and on while it rolls */
void cart_sound_next(int sample)
{
    if (sound_effects_on && cart_sample < 8 && (player.type == XT_PLAY || player.type == XT_SCRIPTED))
        sound_replay(sample, SND_CART, cart_sound_next);
    else
        cart_sample = 8;
}

/* a cart X rides; it runs enemies over */
void enemy_40_mine_cart(struct object *obj)
{
    long n9;
    short h9;
    struct object *me;
    long i;
    struct object *part1;

    me = obj;
    part1 = &obj[1];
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
                palette_set_band(type_bands[scratch].first, type_bands[scratch].count, 3);
                object_reset(me, obj, 64, &stage_frames[wisp_set], 1);
                FLAGS_LOW(me) |= F_DRAWN | F_ON_SCREEN;
                me->state.all = 0;
                me->state.b.s0 = 1;
                me->speed_x = 0;
                me->speed_y = 0;
                me->aim_x = 0;
                me->aim_y = 0;
                me->steps = 0;
                me->timer = 0;
                me->damage = 0;
                object_spawn_at(part1, me, 0, 0, &stage_frames[wisp_set + 2]);
                part1->type = obj->type;
                FLAGS_LOW(part1) |= F_SOLID | F_DRAWN;
                part1->state.all = 0;
                part1->damage = 2;
            }
            cart_rolling = 0;
        } else if (me->hits > (short)0) {
            object_save_box(me);
            object_save_box(part1);
            if (me->state.b.s0) {
                push_x = 0;
                push_y = 0;
                land_hit = h9 = layer_render(me, 1, 1);
                me->y += push_y;
                object_set_frame(me, &stage_frames[wisp_set]);
                if ((unsigned short)(land_hit & MET_FLOOR))
                    me->state.b.s2 = 1;
                if (part1->flags.ridden) {
                    me->aim_x = 1;
                    *((unsigned char *)(&me->state)) &= ~3;
                    me->state.b.s1 = 1;
                }
            } else {
                push_x = me->aim_x;
                if (me->state.b.s2)
                    push_y = probe_w;
                else if ((!((unsigned short)me->timer)) || me->timer == (short)4)
                    push_y = 0;
                else
                    push_y = -1;
                me->timer++;
                if (me->timer > (short)6)
                    me->timer = 0;
                land_hit = h9 = layer_render(me, 1, 1);
                if (((unsigned char)(h9 & 4)) == 0 || me->state.b.s2 && me->aim_y < (unsigned short)0
                        && push_y >= 0) {
                    if (((unsigned char)(land_hit & MET_FLOOR)) != 0) {
                        if (me->aim_y < (-3))
                            push_y = -4;
                        else
                            push_y = -3;
                    } else if (me->state.b.s2)
                        push_y = -1;
                    me->speed_y = push_y;
                    me->state.b.s2 = 0;
                    cart_rolling = 0;
                } else if (0x4 & AS_INT((*(unsigned char *)&land_hit))) {
                    if (!me->state.b.s2)
                        object_spawn(me, OBJ_CART_LANDING);
                    me->state.b.s2 = 1;
                    cart_rolling = 1;
                }
                if ((unsigned short)(land_hit & MET_SIDE)) {
                    n9 = -me->last_speed_x;
                    me->speed_x = n9;
                    me->aim_x = -me->aim_x;
                }
                me->x += push_x;
                me->y += push_y;
                me->aim_y = push_y;
                object_set_frame(me, &stage_frames[(me->steps >> 1) + wisp_set]);
                me->steps++;
                if (me->steps > (short)3)
                    me->steps = 0;
                if ((!shake) && part1->flags.ridden)
                    shake = 15;
                if ((unsigned short)(land_hit & MET_PIT))
                    me->hits = 0;
                if (part1->flags.ridden) {
                    player.speed_y = push_y;
                    player_speed_limit[0] = -10;
                    player_speed_limit[1] = 10;
                }
            }
            object_spawn_at(part1, me, (short)0, 0, &stage_frames[wisp_set + 2]);
            part1->last_speed_x = push_x;
            part1->last_speed_y = push_y;
            part1->speed_x = push_x;
            part1->speed_y = push_y;
            for (i = 0; (unsigned short)i < enemy_count; i++) {
                if (enemies[(unsigned short)i].flags.shootable) {
                    if (&enemies[(unsigned short)i] != obj
                            && 0 != hitbox_collide(&enemies[(unsigned short)i], part1))
                        enemies[(unsigned short)i].hits = 0;
                }
            }
            if (player.bottom >= part1->bottom && (weapon != ROLLING_SHIELD || (!(AS_INT(player_shot_flags) & 0x80))
                    || player_shots != 15)) {
                player.left -= 6;
                player.right += 6;
                object_hurt_player(part1);
                player.left += 6;
                player.right -= 6;
            }
        } else {
            cart_rolling = 0;
            object_spawn(obj, OBJ_EXPLOSION);
            FLAGS_LOW(obj) &= ~(F_DRAWN | F_ON_SCREEN);
            me->state.all = 0;
            FLAGS(part1) = 0;
            part1->state.all = 0;
        }
        if (cart_rolling && cart_sample >= (short)8)
            cart_sample = sound_play_then(SND_CART, cart_sound_next);
        else if ((!cart_rolling) && cart_sample < 8)
            cart_sample = 8;
    }
}
