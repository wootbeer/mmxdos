/* What all objects share: running, touching and drawing the table of them, items to drop,
 * platforms that carry X, aimed flight and hurting X. Matching the original byte for byte. */
#include <stdlib.h>
#include "mmx.h"

#define ABS(x) ((x) < 0 ? -(x) : (x))

extern void (*enemy_types[])(struct object *obj);   /* each type's routine, run every frame */
extern void (*enemy_touch[])(struct object *obj);   /* and its routine against X, moved */
extern struct { unsigned short type, time; } hurt_times[];  /* how long a type flashes, if not 4 */
extern short touching;                  /* enemies_touch is running */
extern int probe_w, probe_dx, probe_h, probe_dy;
extern int overlap_x, overlap_y;        /* how far hitbox_collide's boxes are into each other */
extern int last_bottom, last_top, last_left, last_right;    /* X's box last frame */
extern short hitbox_collide(struct object *a, struct object *b);
extern int layer_render(struct object *obj, int layer, int flags);
extern int sprite_single(int camera_x, int camera_y, struct object *obj, struct frame *frame);
extern int sprite_list_0(int camera_x, int camera_y, struct object *obj, struct frame *frame);
extern int sprite_list_2(int camera_x, int camera_y, struct object *obj, struct frame *frame);
extern int sprite_list_3(int camera_x, int camera_y, struct object *obj, struct frame *frame);
extern void camera_update(int push_y);
extern int camera_last_x, camera_last_y;
extern int game_flags;                  /* G_ in names.h */
extern int type_slots[];                /* how many objects in a type's group */
extern struct { int dx, dy; } aim_directions[16];
extern int restart_x, restart_y;
extern struct object player_shots[5];
extern int player_energy_max;
extern int stores_count, stores[];      /* X's energy stores (14 units each) */

extern int weapon_energy[9];
extern int lives;
extern struct { unsigned short set, band; } type_bands[]; /* per type: its palette set and its band */
extern int scratch;                  /* the type object_flash last flashed */

/* a flags word written whole */
#define FLAGS(o) (*(unsigned short *)&(o)->flags)

#define PROBE_PLATFORM() \
    probe_w = 6; \
    probe_dx = -16; \
    probe_h = 3; \
    probe_dy = -3; \
    push_x = 0; \
    push_y = 0

/* run every object in use, and count down its flash */
void enemies_update(void)
{
    long i, j, time;

    for (i = 0; i < enemy_count; i++) {
        if (enemies[i].flags.hurt && enemies[i].count <= (short)0) {
            time = 4;
            for (j = 0;; j++) {
                if (hurt_times[j].type == (unsigned short)0 && hurt_times[j].time == (unsigned short)0)
                    break;
                if (hurt_times[j].type == enemies[i].type) {
                    time = hurt_times[j].time;
                    break;
                }
            }
            enemies[i].count = time;
        }
        if (enemies[i].flags.in_use) {
            PROBE_PLATFORM();
            enemy_types[enemies[i].type](&enemies[i]);
        }
        if (enemies[i].flags.hurt) {
            enemies[i].count--;
            if (enemies[i].count <= (short)0) {
                enemies[i].flags.hurt = 0;
                enemies[i].count = 0;
            }
        }
    }
}

/* after X has moved: the platforms and pushers (flags.solid) against him */
void enemies_touch(void)
{
    long i;

    player.flags.landed = 0;
    if (!(AS_INT(player.status) & X_CLIMBING) && !(AS_INT(player.state) & (X_HELD | X_GRABBED))) {
        touching = 1;
        for (i = 0; i < enemy_count; i++)
            if (enemies[i].flags.solid)
                enemy_touch[enemies[i].type](&enemies[i]);
        touching = 0;
    }
}

/* each object into the sprite list its flags name; one off the screen may stop being drawn */
void enemies_draw(void)
{
    long i;
    short seen;

    for (i = 0; i < enemy_count; i++) {
        if (enemies[i].flags.drawn) {
            if (enemies[i].flags.list_2)
                seen = sprite_list_2(camera_x, camera_y, &enemies[i], enemies[i].frame);
            else if (enemies[i].flags.list_0)
                seen = sprite_list_0(camera_x, camera_y, &enemies[i], enemies[i].frame);
            else if (enemies[i].flags.list_3)
                seen = sprite_list_3(camera_x, camera_y, &enemies[i], enemies[i].frame);
            else
                seen = sprite_list_1(camera_x, camera_y, &enemies[i], enemies[i].frame);
            if (!seen && enemies[i].flags.once_seen)
                enemies[i].flags.drawn = 0;
        }
    }
}

/* one of the items, always: 14 chances in 57 each of the first four, 1 of the last */
void drop_item(struct object *obj)
{
    long r;

    r = rand() % 57;
    if (r < 14)
        object_spawn(obj, OBJ_LIFE_ENERGY_SMALL);
    else if (r < 28)
        object_spawn(obj, OBJ_LIFE_ENERGY_BIG);
    else if (r < 42)
        object_spawn(obj, OBJ_WEAPON_ENERGY_SMALL);
    else if (r < 56)
        object_spawn(obj, OBJ_WEAPON_ENERGY_BIG);
    else if (r == 56)
        object_spawn(obj, OBJ_EXTRA_LIFE);
}

/* the same out of 128: mostly none */
void drop_random_item(struct object *obj)
{
    long r;

    r = rand() & 0x7F;
    if (r < 14)
        object_spawn(obj, OBJ_LIFE_ENERGY_SMALL);
    else if (r < 28)
        object_spawn(obj, OBJ_LIFE_ENERGY_BIG);
    else if (r < 42)
        object_spawn(obj, OBJ_WEAPON_ENERGY_SMALL);
    else if (r < 56)
        object_spawn(obj, OBJ_WEAPON_ENERGY_BIG);
    else if (r == 56)
        object_spawn(obj, OBJ_EXTRA_LIFE);
}

/* X stops falling or jumping, on a platform */
#define PLAYER_LAND() \
    if (AS_INT(player.status) & X_OFF_GROUND) { \
        player.status.all &= NOT16(X_OFF_GROUND | X_LANDING); \
        player.status.all |= X_LANDING; \
        player.timer = 0; \
        player.steps = 0; \
    }

/* draw X where he now is, the camera moved with him by dy */
#define PLAYER_REDRAW(dy) \
    object_set_frame(&player, player.frame); \
    camera_update(dy); \
    sprite_single(camera_x, camera_y, &player, player.frame)

/* the ice sled against X: he lands on it from above, or it pushes him from a side */
void sled_carry(struct object *obj)
{
    PROBE_PLATFORM();
    obj->flags.ridden = 0;
    if (last_bottom <= obj->last_top && player.bottom >= obj->top) {
        if (hitbox_collide(&player, obj)) {
            push_x = obj->last_speed_x;
            push_y = overlap_y;
            player.flags.landed = 1;
            obj->flags.ridden = 1;
            PLAYER_LAND();
            layer_render(&player, 1, 0);
            player.x += push_x;
            player.y += push_y;
            PLAYER_REDRAW(push_y);
        }
    } else if (last_right <= obj->last_left && player.right >= obj->left) {
        if (hitbox_collide(&player, obj)) {
            push_x = overlap_x;
            push_y = 0;
            layer_render(&player, 1, 0);
            player.x += push_x;
            PLAYER_REDRAW(0);
        }
    } else if (last_left >= obj->last_right && player.left <= obj->right) {
        if (hitbox_collide(&player, obj)) {
            push_x = overlap_x;
            push_y = 0;
            layer_render(&player, 1, 0);
            player.x += push_x;
            PLAYER_REDRAW(0);
        }
    }
}

/* a platform against X; it stops his fall too */
void platform_carry(struct object *obj)
{
    obj->flags.ridden = 0;
    if (last_bottom <= obj->last_top && player.bottom >= obj->top) {
        if (hitbox_collide(&player, obj)) {
            push_x = obj->last_speed_x;
            push_y = overlap_y;
            player.flags.landed = 1;
            obj->flags.ridden = 1;
            PLAYER_LAND();
            player.speed_y = 0;
            layer_render(&player, 1, 0);
            player.x += push_x;
            player.y += push_y;
            PLAYER_REDRAW(push_y);
        }
    } else if (last_right < obj->last_left && player.right >= obj->left) {
        if (hitbox_collide(&player, obj)) {
            push_x = overlap_x;
            push_y = 0;
            layer_render(&player, 1, 0);
            player.x += push_x;
            player.y += push_y;
            PLAYER_REDRAW(0);
        }
    } else if (last_left > obj->last_right && player.left <= obj->right) {
        if (hitbox_collide(&player, obj)) {
            push_x = overlap_x;
            push_y = 0;
            layer_render(&player, 1, 0);
            player.x += push_x;
            player.y += push_y;
            PLAYER_REDRAW(0);
        }
    }
}

/* a platform that notes when X steps on (state 8, steps from 0), for 6 frames after he leaves */
void platform_carry_state(struct object *obj)
{
    if (last_bottom <= obj->last_top && player.bottom >= obj->top) {
        if (hitbox_collide(&player, obj)) {
            push_x = obj->last_speed_x;
            push_y = overlap_y;
            player.flags.landed = 1;
            if (!(AS_INT(obj->state) & 8)) {
                obj->state |= 8;
                obj->steps = 0;
            }
            PLAYER_LAND();
            player.speed_y = 0;
            layer_render(&player, 1, 0);
            player.x += push_x;
            player.y += push_y;
            PLAYER_REDRAW(push_y);
        }
    } else {
        if (last_right <= obj->last_left && player.right >= obj->left) {
            if (hitbox_collide(&player, obj)) {
                push_x = overlap_x;
                push_y = 0;
                layer_render(&player, 1, 0);
                player.x += push_x;
                player.y += push_y;
                PLAYER_REDRAW(0);
            }
        } else if (last_left >= obj->last_right && player.left <= obj->right) {
            if (hitbox_collide(&player, obj)) {
                push_x = overlap_x;
                push_y = 0;
                layer_render(&player, 1, 0);
                player.x += push_x;
                player.y += push_y;
                PLAYER_REDRAW(0);
            }
        }
        if (AS_INT(obj->state) & 8 && obj->steps > (short)6)
            obj->state &= ~8;
    }
}

/* a solid block against X: he stands on it, hits his head on it, or is held at its sides */
void block_carry(struct object *obj)
{
    PROBE_PLATFORM();
    if (last_bottom <= obj->last_top && player.bottom >= obj->top) {
        if (hitbox_collide(&player, obj)) {
            push_x = obj->last_speed_x;
            push_y = overlap_y;
            player.flags.landed = 1;
            obj->flags.ridden = 1;
            PLAYER_LAND();
            layer_render(&player, 1, 0);
            player.x += push_x;
            player.y += push_y;
            PLAYER_REDRAW(push_y);
        }
    } else if (last_top >= obj->last_bottom && player.top <= obj->bottom) {
        if (hitbox_collide(&player, obj)) {
            push_x = 0;
            push_y = overlap_y;
            if (AS_INT(player.status) & X_OFF_GROUND) {
                player.status.all &= ~X_OFF_GROUND;
                player.status.all |= X_AIR;
                player.speed_y = 0;
            }
            layer_render(&player, 1, 0);
            player.y += push_y;
            PLAYER_REDRAW(push_y);
        }
    } else if (last_right <= obj->last_left && player.right >= obj->left) {
        if (hitbox_collide(&player, obj)) {
            obj->flags.pushed = 1;
            push_x = overlap_x;
            push_y = 0;
            layer_render(&player, 1, 0);
            player.x += push_x;
            PLAYER_REDRAW(0);
        }
    } else if (last_left >= obj->last_right && player.left <= obj->right) {
        if (hitbox_collide(&player, obj)) {
            obj->flags.pushed = 1;
            push_x = overlap_x;
            push_y = 0;
            layer_render(&player, 1, 0);
            player.x += push_x;
            PLAYER_REDRAW(0);
        }
    }
}

/* a platform with only a top, which carries X through walls */
void ledge_carry(struct object *obj)
{
    PROBE_PLATFORM();
    obj->flags.ridden = 0;
    if (last_bottom <= obj->last_top && player.bottom >= obj->top) {
        if (hitbox_collide(&player, obj)) {
            push_x = obj->last_speed_x;
            push_y = overlap_y;
            player.flags.landed = 1;
            obj->flags.ridden = 1;
            PLAYER_LAND();
            player.x += push_x;
            player.y += push_y;
            PLAYER_REDRAW(push_y);
        }
    }
}

void object_ride(struct object *platform, struct object *rider);

/* the other objects on a platform */
void platform_carry_objects(struct object *obj)
{
    long i;

    obj->flags.ridden = 0;
    for (i = 0; i < enemy_count; i++)
        if (&enemies[i] != obj && enemies[i].flags.on_screen)
            object_ride(obj, &enemies[i]);
}

void object_ride(struct object *platform, struct object *rider)
{
    if (rider->last_bottom <= platform->last_top && rider->bottom >= platform->top
        && hitbox_collide(rider, platform)) {
        push_x = platform->last_speed_x;
        push_y = overlap_y;
        rider->x += push_x;
        rider->y += push_y;
        object_set_frame(rider, rider->frame);
        platform->flags.ridden = 1;
        rider->flags.landed = 1;
    }
}

/* put an object where its spawn spot has it, standing on it */
void object_place(struct object *obj, struct object *spot, struct frame *frame)
{
    obj->x = spot->spawn_x;
    obj->y = spot->spawn_y - frame->bottom;
    obj->facing.all = spot->spawn_facing;
    object_set_frame(obj, frame);
}

/* start an object afresh from its spot */
void object_reset(struct object *obj, struct object *spot, int type, struct frame *frame, int hits)
{
    obj->type = type;
    object_place(obj, spot, frame);
    obj->speed_x = 0;
    obj->speed_y = 0;
    obj->last_speed_x = 0;
    obj->last_speed_y = 0;
    obj->aim_x = 0;
    obj->aim_y = 0;
    obj->hits = hits;
    obj->count = 0;
    obj->timer = 0;
    obj->steps = 0;
    obj->anim_step = 0;
    spot->anim_step = 0;
}

/* put an object dx, dy from another, facing as it does */
void object_spawn_at(struct object *obj, struct object *from, int dx, int dy, struct frame *frame)
{
    obj->x = from->x + dx;
    obj->y = from->y + dy;
    obj->facing = from->facing;
    object_set_frame(obj, frame);
}

/* aim an object at a point, speed pixels a move along the longer axis: whole pixels in aim_x and
 * aim_y, 256ths in step_x and step_y, the moves to get there in steps */
void object_aim_at(struct object *obj, int x, int y, int speed)
{
    long dy, dx;

    dx = x - obj->x;
    dy = y - obj->y;
    if (dx < 0)
        obj->dir_x = -1;
    else if (dx == 0)
        obj->dir_x = 0;
    else if (dx > 0)
        obj->dir_x = 1;
    if (dy < 0)
        obj->dir_y = -1;
    else if (dy == 0)
        obj->dir_y = 0;
    else if (dy > 0)
        obj->dir_y = 1;
    if (ABS(dx) >= ABS(dy)) {
        obj->aim_x = dx < 0 ? -speed : speed;
        obj->step_x = ((ABS(dx) % speed) << 8) / speed;
        obj->frac_x = 0;
        obj->steps = ABS(dx) / speed;
        obj->aim_y = obj->steps > (short)1 ? dy / obj->steps : dy;
        obj->frac_y = 0;
        if (obj->steps != (short)0)
            obj->step_y = ((ABS(dy) % obj->steps) << 8) / obj->steps;
    } else {
        obj->aim_y = dy < 0 ? -speed : speed;
        obj->step_y = ((ABS(dy) % speed) << 8) / speed;
        obj->frac_y = 0;
        obj->steps = ABS(dy) / speed;
        obj->aim_x = obj->steps > (short)1 ? dx / obj->steps : dx;
        obj->frac_x = 0;
        if (obj->steps != (short)0)
            obj->step_x = ((ABS(dx) % obj->steps) << 8) / obj->steps;
    }
}

/* the 256ths of an aimed move: a pixel more when they carry */
void object_step(struct object *obj)
{
    long sum;

    sum = obj->frac_x;
    sum += obj->step_x;
    obj->frac_x = sum;
    if (sum & 0xFF00)
        obj->x += obj->dir_x;
    sum = obj->frac_y;
    sum += obj->step_y;
    obj->frac_y = sum;
    if (sum & 0xFF00)
        obj->y += obj->dir_y;
}

void object_step_back(struct object *obj)
{
    long left;

    left = obj->frac_x;
    left -= obj->step_x;
    obj->frac_x = left;
    if (left < 0)
        obj->x -= obj->dir_x;
    left = obj->frac_y;
    left -= obj->step_y;
    obj->frac_y = left;
    if (left < 0)
        obj->y -= obj->dir_y;
}

/* the whole of the next aimed move, in x */
int object_next_x(struct object *obj)
{
    long sum;

    sum = obj->frac_x + obj->step_x;
    obj->frac_x = sum;
    if (sum & 0xFF00)
        return obj->aim_x + obj->dir_x;
    return obj->aim_x;
}

int object_next_y(struct object *obj)
{
    long sum;

    sum = obj->frac_y + obj->step_y;
    obj->frac_y = sum;
    if (sum & 0xFF00)
        return obj->aim_y + obj->dir_y;
    return obj->aim_y;
}

/* X hurt if an object touches him (and nothing keeps him from it): his state says from which
 * side; the armour halves it */
short object_hurt_player(struct object *obj)
{
    short hit;

    if ((player.type == XT_PLAY || player.type == XT_FROZEN_2 || player.type == XT_TRAPPED)
        && !(AS_INT(player.flags) & (F_HURT | F_SHIELDED))) {
        hit = hitbox_collide(&player, obj);
        if ((short)(hit & TOUCH)) {
            player.state = hit & X_HURT_LEFT;
            player.flags.hurt = 1;
            if (upgrades.body)
                player.hits -= (obj->damage + 1) >> 1;
            else
                player.hits -= obj->damage;
            return 1;
        }
    }
    return 0;
}

/* the same with the object's own box (points[0]-[3]) in place of its hitbox */
short object_hurt_player_box(struct object *obj)
{
    long left, right, top, bottom;
    short hit;

    if ((player.type == XT_PLAY || player.type == XT_FROZEN_2 || player.type == XT_TRAPPED)
        && !(AS_INT(player.flags) & (F_HURT | F_SHIELDED))) {
        left = obj->left;
        right = obj->right;
        top = obj->top;
        bottom = obj->bottom;
        obj->left = obj->points[0];
        obj->right = obj->points[1];
        obj->top = obj->points[2];
        obj->bottom = obj->points[3];
        hit = hitbox_collide(&player, obj);
        obj->left = left;
        obj->right = right;
        obj->top = top;
        obj->bottom = bottom;
        if ((short)(hit & TOUCH)) {
            player.state = hit & X_HURT_LEFT;
            player.flags.hurt = 1;
            if (upgrades.body)
                player.hits -= (obj->damage + 1) >> 1;
            else
                player.hits -= obj->damage;
            return 1;
        }
    }
    return 0;
}

/* keep this frame's box and speed, for the next to compare with */
void object_save_box(struct object *obj)
{
    obj->last_top = obj->top;
    obj->last_bottom = obj->bottom;
    obj->last_left = obj->left;
    obj->last_right = obj->right;
    obj->last_speed_x = obj->speed_x;
    obj->last_speed_y = obj->speed_y;
}

/* whether a map object is to appear: its spot has just come within 32 pixels of the screen */
short spawn_in_view(struct object *spot)
{
    if ((camera_last_x - 32 > spot->spawn_x || camera_last_x + 351 < spot->spawn_x
         || camera_last_y - 32 > spot->spawn_y || camera_last_y + 231 < spot->spawn_y)
        && camera_x - 32 <= spot->spawn_x && camera_x + 351 >= spot->spawn_x
        && camera_y - 32 <= spot->spawn_y && camera_y + 231 >= spot->spawn_y
        && !(game_flags & G_HELD))
        return 1;
    return 0;
}

/* the same by x alone; again: even if it was in view already */
short spawn_in_view_x(struct object *spot, short again)
{
    if ((camera_last_x - 32 > spot->spawn_x || camera_last_x + 351 < spot->spawn_x || again)
        && camera_x - 32 <= spot->spawn_x && camera_x + 351 >= spot->spawn_x
        && !(game_flags & G_HELD))
        return 1;
    return 0;
}

/* an object more than 64 pixels off the screen is over, and its group (if given) freed */
short object_despawn_off(struct object *obj, struct object *group)
{
    long i;

    if (obj->flags.on_screen
        && (camera_x - 64 > obj->x || camera_x + 383 < obj->x || camera_y - 64 > obj->y
            || camera_y + 263 < obj->y || game_flags & G_HELD)) {
        if (group)
            for (i = 0; i < type_slots[group->type]; i++) {
                FLAGS(&group[i]) = 0;
                group[i].state = 0;
            }
        return 1;
    }
    return 0;
}

short object_despawn_off_x(struct object *obj, struct object *group)
{
    long i;

    if (obj->flags.on_screen
        && (camera_x - 64 > obj->x || camera_x + 383 < obj->x || game_flags & G_HELD)) {
        if (group)
            for (i = 0; i < type_slots[group->type]; i++) {
                FLAGS(&group[i]) = 0;
                group[i].state = 0;
            }
        return 1;
    }
    return 0;
}

short object_near_view(struct object *obj)
{
    if (camera_x - 64 > obj->x || camera_x + 383 < obj->x || camera_y - 64 > obj->y
        || camera_y + 263 < obj->y || game_flags & G_HELD)
        return 0;
    return 1;
}

/* copy w by h blocks of the map from sx, sy to dx, dy (all in pixels but w, h) */
void map_copy_area(int sx, int sy, int w, int h, int dx, int dy, int layer)
{
    long i, j;

    for (j = 0; j < h; j++)
        for (i = 0; i < w; i++)
            map_set_block(dx + i * 16, dy + j * 16, layer,
                          map_get_block(sx + i * 16, sy + j * 16, layer));
}

/* which of 16 directions (1-16) a point is in, or 0; the object is left aimed there, at speed 2 */
short object_aim_dir(struct object *obj, int x, int y)
{
    unsigned short i;

    object_aim_at(obj, x, y, 2);
    for (i = 0; i < (unsigned short)16; i++)
        if (obj->aim_x == aim_directions[i].dx && obj->aim_y == aim_directions[i].dy)
            return i + 1;
    return 0;
}

/* a hurt object's palette bands: white two frames, its own (set 3) the next two */
void object_flash(struct object *obj)
{
    long i, first;

    if (obj->flags.hurt && obj->count != (short)0) {
        if (!(AS_INT(obj->count) & 2)) {
            scratch = obj->type;
            palette_set_band(type_bands[scratch].set, type_bands[scratch].band, 3);
        } else {
            first = type_bands[obj->type].band * 16;
            for (i = 0; i < 16; i++)
                palette_set_color(first + i, 63, 63, 63);
        }
    }
}

/* X in a checkpoint's box: he restarts from here */
void checkpoint_touch(struct object *obj)
{
    if (player.x >= obj->range_left && player.x <= obj->range_right
        && player.y >= obj->check_top && player.y <= obj->check_bottom) {
        game_flags |= G_HALFWAY;
        restart_x = obj->spawn_x - 8;
        restart_y = obj->spawn_y;
        FLAGS(obj) = 0;
    }
}

/* an energy capsule: X (or his cutter, which brings it) takes it; it gives six units, one a
 * frame, to him and then to his stores */
void energy_pickup_update(struct object *obj)
{
    long i;
    short hit;

    if (!obj->flags.on_screen) {
        FLAGS(obj) |= F_DRAWN | F_ON_SCREEN;
        obj->state &= ~0x20;
        object_reset(obj, obj, obj->type, &fx_frames[FX_ENERGY], 0);
        obj->timer = 0;
        obj->steps = 0;
        obj->count = 6;
    } else if (obj->steps == (short)0) {
        object_set_frame(obj, &fx_frames[((obj->timer < (short)8 ? obj->timer
                                           : 14 - obj->timer) >> 1) + FX_ENERGY]);
        obj->timer++;
        if (obj->timer > (short)11)
            obj->timer = 2;
        if (hitbox_collide(&player, obj)) {
            obj->steps = 1;
            sound_play(SND_ENERGY);
        } else if (weapon == BOOMERANG_CUTTER) {
            for (hit = 0, i = 0; i < 3; i++)
                if (player_shots[i].flags.on_screen
                    && (hit = hitbox_collide(&player_shots[i], obj))) {
                    obj->x = player_shots[i].x;
                    obj->y = player_shots[i].y;
                    object_set_frame(obj, obj->frame);
                    break;
                }
        }
    } else if (obj->count > (short)0) {
        if (player.hits < player_energy_max) {
            player.hits++;
            if (player.hits == player_energy_max)
                FLAGS(obj) = 0;
            sound_play(SND_ENERGY);
        } else {
            for (i = 0; i < stores_count; i++)
                if (stores[i] < 14) {
                    stores[i]++;
                    if (stores[i] == 14) {
                        sound_play(SND_TANK_FULL);
                        FLAGS(obj) = 0;
                    } else
                        sound_play(SND_TANK_FILLS);
                    break;
                }
            if (obj->count < (short)6)
                FLAGS(obj) = 0;
        }
        obj->count--;
    } else
        FLAGS(obj) = 0;
}

/* a weapon energy capsule, the same: six units to the weapon in use, or the first with room */
void weapon_pickup_update(struct object *obj)
{
    long i;
    short hit;

    if (!obj->flags.on_screen) {
        FLAGS(obj) |= F_DRAWN | F_ON_SCREEN;
        obj->state &= ~0x20;
        object_reset(obj, obj, obj->type, &fx_frames[FX_WEAPON_ENERGY], 0);
        obj->timer = 0;
        obj->steps = 0;
        obj->count = 6;
    } else if (obj->steps == (short)0) {
        object_set_frame(obj, &fx_frames[((obj->timer < (short)6 ? obj->timer
                                           : 10 - obj->timer) >> 1) + FX_WEAPON_ENERGY]);
        obj->timer++;
        if (obj->timer > (short)9)
            obj->timer = 0;
        if (hitbox_collide(&player, obj)) {
            obj->steps = 1;
            sound_play(SND_ENERGY);
        } else if (weapon == BOOMERANG_CUTTER) {
            for (hit = 0, i = 0; i < 3; i++)
                if (player_shots[i].flags.on_screen
                    && (hit = hitbox_collide(&player_shots[i], obj))) {
                    obj->x = player_shots[i].x;
                    obj->y = player_shots[i].y;
                    object_set_frame(obj, obj->frame);
                    break;
                }
        }
    } else if (obj->count > (short)0) {
        if (weapon_energy[weapon] < 28) {
            weapon_energy[weapon]++;
            sound_play(SND_ENERGY);
        } else {
            for (i = 1; i < COUNT(weapon_energy); i++)
                if (weapon_energy[i] < 28) {
                    weapon_energy[i]++;
                    sound_play(SND_ENERGY);
                    break;
                }
        }
        obj->count--;
    } else
        FLAGS(obj) = 0;
}

/* an extra life; ten are the most */
void life_pickup_update(struct object *obj)
{
    long i;
    short hit;

    if (!obj->flags.on_screen) {
        FLAGS(obj) |= F_DRAWN | F_ON_SCREEN;
        obj->state &= ~0x20;
        object_reset(obj, obj, obj->type, &fx_frames[FX_LIFE], 0);
        obj->timer = 0;
        obj->steps = 0;
    } else if (obj->steps == (short)0) {
        object_set_frame(obj, &fx_frames[(obj->timer >> 1) + FX_LIFE]);
        obj->timer++;
        if (obj->timer > (short)3)
            obj->timer = 0;
        if (hitbox_collide(&player, obj)) {
            obj->steps = 1;
        } else if (weapon == BOOMERANG_CUTTER) {
            for (hit = 0, i = 0; i < 3; i++)
                if (player_shots[i].flags.on_screen
                    && (hit = hitbox_collide(&player_shots[i], obj))) {
                    obj->x = player_shots[i].x;
                    obj->y = player_shots[i].y;
                    object_set_frame(obj, obj->frame);
                    break;
                }
        }
    } else {
        if (lives < 10)
            lives++;
        sound_play(SND_EXTRA_LIFE);
        FLAGS(obj) = 0;
    }
}
