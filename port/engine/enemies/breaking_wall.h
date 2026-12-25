/* Made by tools/port_enemies.py: where what breaking_wall.c uses is in the game. */
#define scratch                  IN_GAME(scratch, 0x29EFD4)
#define spawner                  IN_GAME(spawner, 0x2AF92E)

static inline short game_spawn_in_view(void *p0) { return (short)n_spawn_in_view(AT(p0)); }
static inline void game_map_copy_area(int p0, int p1, int p2, int p3, int p4, int p5, int p6) { n_map_copy_area((uint32_t)p0, (uint32_t)p1, (uint32_t)p2, (uint32_t)p3, (uint32_t)p4, (uint32_t)p5, (uint32_t)p6); }
static inline int game_rand(void) { return (int)CALL0(0x072981); }
static inline void game_object_spawn(void *p0, int p1) { n_object_spawn(AT(p0), (uint32_t)p1); }
#define spawn_in_view            game_spawn_in_view
#define map_copy_area            game_map_copy_area
#define rand                     game_rand
#define object_spawn             game_object_spawn
