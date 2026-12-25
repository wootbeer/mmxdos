/* Made by tools/port_enemies.py: where what leaves.c uses is in the game. */
#define type_bands               IN_GAME(type_bands, 0x082B9E)
#define stage_frames             IN_GAME(stage_frames, 0x28A1C8)
#define scratch                  IN_GAME(scratch, 0x29EFD4)
#define leaf_set                 IN_GAME(leaf_set, 0x29F0C8)
#define spawner                  IN_GAME(spawner, 0x2AF92E)
#define player                   IN_GAME(player, 0x2AFE67)

static inline void game_palette_set_band(int p0, int p1, int p2) { n_palette_set_band((uint32_t)p0, (uint32_t)p1); }
static inline void game_object_reset(void *p0, void *p1, int p2, void *p3, int p4) { n_object_reset(AT(p0), AT(p1), (uint32_t)p2, AT(p3), (uint32_t)p4); }
static inline int game_rand(void) { return (int)CALL0(0x072981); }
static inline void game_object_spawn(void *p0, int p1) { n_object_spawn(AT(p0), (uint32_t)p1); }
#define palette_set_band         game_palette_set_band
#define object_reset             game_object_reset
#define rand                     game_rand
#define object_spawn             game_object_spawn
