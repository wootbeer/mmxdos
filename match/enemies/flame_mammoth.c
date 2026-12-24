/* Flame mammoth: boss of stage 4.
 * Not here yet, as they don't match: enemy_53_flame_mammoth. */
#include "enemy.h"

extern int belt_left;                   /* the belt in the fight with type 0x41's maker runs left */
extern int belt_time;
extern void map_copy_area(int x, int y, int w, int h, int to_x, int to_y, int layer);
extern void belt_draw(struct object *obj);
extern void belt_turn(struct object *obj);

/* the belt's blocks in the map, for the way it runs */
void belt_draw(struct object *obj)
{
    long check_bottom;
    long got;

    check_bottom = 0;
    got = 0;
    if (belt_left) {
        check_bottom = obj->check_bottom + 96;
        map_copy_area(obj->range_left, check_bottom, 25, 1, obj->range_left, obj->check_bottom + 16, 1);
    } else {
        check_bottom = obj->check_bottom + 80;
        map_copy_area(obj->range_left, check_bottom, 25, 1, obj->range_left, obj->check_bottom + 16, 1);
    }
}

/* the belt runs the other way */
void belt_turn(struct object *obj)
{
    (*(unsigned char *)&belt_left) ^= 1;
    belt_draw(obj);
    belt_time = 0;
}

/* every 100 frames, half the time */
void belt_maybe_turn(struct object *obj)
{
    belt_time++;
    if (belt_time >= 0x64) {
        if (rand() & 1)
            belt_turn(obj);
        belt_time = 0;
    }
}

/* whether he faces the way the belt runs */
long mammoth_with_belt(struct object *obj)
{
    if (obj->facing.b.left) {
        if (belt_left)
            return 0;
        return 1;
    }
    if (!belt_left)
        return 0;
    return 1;
}

/* whether he faces the wall he's nearer to */
long mammoth_should_turn(struct object *obj)
{
    long n;
    long n2;

    n2 = obj->x - obj->range_left;
    if (n2 < 0)
        n = -n2;
    else
        n = n2;
    n2 = obj->x - obj->range_right;
    if (n2 < 0)
        n2 = -n2;
    n2 = (n < n2) ? (0) : (0x80);
    return ((signed char) (obj->facing.all & 0x80)) != n2;
}
