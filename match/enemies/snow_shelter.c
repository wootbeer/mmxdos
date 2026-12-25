/* Snow shelter: an igloo; breaks into pieces. */
#include "enemy.h"

extern struct { unsigned short first, count; } type_bands[]; /* per type: palette_set_band's arguments */
extern int shelter_set, scratch;
extern void shelter_piece(int dx, int dy, struct frame *frame);
extern void map_copy_area(int x, int y, int w, int h, int to_x, int to_y, int layer);
extern void palette_set_band(int band, int count, int set);
extern short spawn_in_view(struct object *spot);
extern short object_despawn_off(struct object *obj, struct object *group);

/* throws a piece: speed x, y, frame */
void shelter_piece(int dx, int dy, struct frame *frame)
{
    spawner.frame = frame;
    spawner.aim_x = dx;
    spawner.aim_y = dy;
    object_spawn(&spawner, OBJ_DEBRIS_FALLING);
}

/* an igloo; breaks into pieces */
void enemy_62_snow_shelter(struct object *obj)
{
    struct object *part_;
    struct object *part1;
    struct object *part11;
    struct object *me;
    struct object *part6;

    me = obj;
    part1 = &obj[1];
    part6 = &obj[6];
    part11 = &obj[11];
    if (object_despawn_off(obj, 0) != 0) {
        FLAGS(me) = 0;
        me->state.all = 0;
        me->flags.in_use = 1;
    } else if (!me->flags.on_screen) {
        if (spawn_in_view(obj) != 0) {
            scratch = obj->type;
            palette_set_band(type_bands[scratch].first, type_bands[scratch].count, 3);
            FLAGS_LOW(me) |= F_SHOOTABLE | F_ON_SCREEN;
            me->x = obj->spawn_x;
            me->left = me->x - 32;
            me->right = obj->spawn_x + 48;
            me->y = obj->spawn_y - 9;
            me->top = obj->spawn_y - 33;
            me->bottom = obj->spawn_y;
            me->weapon = 17;
            me->hits = 16;
            me->timer = 0;
        }
    } else if (me->hits > (short)0) {
        if (me->timer == (short)0x40 || me->timer == (short)0x80 || me->timer == (short)0xC0) {
            if (!part1->flags.in_use)
                part_ = part1;
            else if (!part6->flags.in_use)
                part_ = part6;
            else if (!part11->flags.in_use)
                part_ = part11;
            else
                part_ = 0;
            if (part_) {
                part_->type = 42;
                part_->flags.in_use = 1;
                part_->state.b.s15 = 1;
                part_->spawn_y = me->y;
                if (me->x + 8 > player.x) {
                    part_->spawn_x = me->left + 8;
                    part_->spawn_facing = 0x80;
                } else {
                    part_->spawn_x = me->right - 8;
                    part_->spawn_facing = 0;
                }
                part_->range_left = obj->range_left;
                part_->range_right = obj->range_right;
                part_->check_top = obj->check_top;
                part_->check_bottom = obj->check_bottom;
            }
        }
        me->timer++;
        *(((unsigned char *)(&me->timer)) + 1) &= 1;
    } else {
        spawner.facing.all = 0;
        spawner.y = me->y;
        spawner.x = me->x - 32;
        shelter_piece(-4, -9, &stage_frames[shelter_set]);
        spawner.x = me->x + 48;
        shelter_piece(4, -9, &stage_frames[shelter_set + 1]);
        spawner.x = me->x + 8;
        shelter_piece(-3, -4, &stage_frames[shelter_set + 2]);
        shelter_piece(1, -5, &stage_frames[shelter_set + 2]);
        shelter_piece(-1, -10, &stage_frames[shelter_set + 3]);
        shelter_piece(2, -6, &stage_frames[shelter_set + 4]);
        shelter_piece(3, -6, &stage_frames[shelter_set + 5]);
        shelter_piece(4, -6, &stage_frames[shelter_set + 5]);
        shelter_piece(-3, -6, &stage_frames[shelter_set + 6]);
        shelter_piece(-1, -4, &stage_frames[shelter_set + 6]);
        shelter_piece(-4, -7, &stage_frames[shelter_set + 7]);
        shelter_piece(4, -6, &stage_frames[shelter_set + 7]);
        shelter_piece(3, -5, &stage_frames[shelter_set + 7]);
        shelter_piece(-2, -7, &stage_frames[shelter_set + 8]);
        shelter_piece(4, -5, &stage_frames[shelter_set + 8]);
        shelter_piece(3, -4, &stage_frames[shelter_set + 8]);
        me->x -= 8;
        object_spawn(me, OBJ_EXPLOSION);
        me->x += 32;
        object_spawn(me, OBJ_EXPLOSION);
        FLAGS(me) = 0;
        me->state.all = 0;
        map_copy_area(0, 0, 6, 4, obj->spawn_x - 32, obj->spawn_y - 64, 1);
        map_copy_area(0, 0, 6, 4, obj->spawn_x - 32, obj->spawn_y - 64, 2);
    }
}
