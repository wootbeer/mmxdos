/* Made by tools/port_enemies.py: where what scrap_chute.c uses is in the game. */
#define type_bands               IN_GAME(type_bands, 0x082B9E)
#define scratch                  IN_GAME(scratch, 0x29EFD4)
#define player                   IN_GAME(player, 0x2AFE67)

static inline short game_object_despawn_off(void *p0, void *p1) { return (short)n_object_despawn_off(AT(p0), AT(p1)); }
static inline short game_spawn_in_view(void *p0) { return (short)n_spawn_in_view(AT(p0)); }
static inline void game_palette_set_band(int p0, int p1, int p2) { n_palette_set_band((uint32_t)p0, (uint32_t)p1); }
static inline int game_rand(void) { return (int)CALL0(0x072981); }
#define object_despawn_off       game_object_despawn_off
#define spawn_in_view            game_spawn_in_view
#define palette_set_band         game_palette_set_band
#define rand                     game_rand
