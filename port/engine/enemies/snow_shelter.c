/* Made by tools/port_enemies.py from match/enemies/snow_shelter.c: not to be edited. */
/* Snow shelter: an igloo. It lets out Tombots on X's side, three at most at a time; shot down it breaks into
 * pieces and is cleared from the map. */
#include "enemy.h"

extern struct { unsigned short set, band; } type_bands[]; /* per type: its palette set and its band */
extern int shelter_set, scratch;
extern void shelter_piece(int dx, int dy, struct frame *frame);
extern void map_copy_area(int x, int y, int w, int h, int to_x, int to_y, int layer);
extern void palette_set_band(int set, int band, int unused);
extern short spawn_in_view(struct object *spot);
extern short object_despawn_off(struct object *obj, struct object *group);
#include "snow_shelter.h"

/* a Tombot's state (tombot.c) */
#define let_out        s15              /* by the shelter */

/* throws a piece: speed x, y, frame */
void shelter_piece(int dx, int dy, struct frame *frame)
{
    KEEP(spawner.frame, frame);
    spawner.aim_x = dx;
    spawner.aim_y = dy;
    object_spawn(&spawner, OBJ_DEBRIS_FALLING);
}

/* the igloo: a Tombot at 64, 128 and 192 of every 512 frames */
void enemy_62_snow_shelter(struct object *obj)
{
    struct object *tombot;              /* one not in use */
    struct object *tombot_1;            /* the three, of five objects each */
    struct object *tombot_3;
    struct object *me;
    struct object *tombot_2;

    me = obj;
    tombot_1 = &obj[1];
    tombot_2 = &obj[6];
    tombot_3 = &obj[11];
    if (object_despawn_off(obj, NOTHING) != 0) {
        FLAGS(me) = 0;
        me->state.all = 0;
        me->flags.in_use = 1;
    } else if (!me->flags.on_screen) {
        if (spawn_in_view(obj) != 0) {
            scratch = obj->type;
            palette_set_band(type_bands[scratch].set, type_bands[scratch].band, 3);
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
            if (!tombot_1->flags.in_use)
                tombot = tombot_1;
            else if (!tombot_2->flags.in_use)
                tombot = tombot_2;
            else if (!tombot_3->flags.in_use)
                tombot = tombot_3;
            else
                tombot = NOTHING;
            if ((tombot != NOTHING)) {
                tombot->type = 42;
                tombot->flags.in_use = 1;
                tombot->state.b.let_out = 1;
                tombot->spawn_y = me->y;
                if (me->x + 8 > player.x) {
                    tombot->spawn_x = me->left + 8;
                    tombot->spawn_facing = 0x80;
                } else {
                    tombot->spawn_x = me->right - 8;
                    tombot->spawn_facing = 0;
                }
                tombot->range_left = obj->range_left;
                tombot->range_right = obj->range_right;
                tombot->check_top = obj->check_top;
                tombot->check_bottom = obj->check_bottom;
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
