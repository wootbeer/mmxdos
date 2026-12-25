/* Made by tools/port_enemies.py: where what blown_gate.c uses is in the game. */
#define spawner                  IN_GAME(spawner, 0x2AF92E)

static inline void game_map_copy_area(int p0, int p1, int p2, int p3, int p4, int p5, int p6) { n_map_copy_area((uint32_t)p0, (uint32_t)p1, (uint32_t)p2, (uint32_t)p3, (uint32_t)p4, (uint32_t)p5, (uint32_t)p6); }
static inline void game_object_spawn(void *p0, int p1) { n_object_spawn(AT(p0), (uint32_t)p1); }
#define map_copy_area            game_map_copy_area
#define object_spawn             game_object_spawn
