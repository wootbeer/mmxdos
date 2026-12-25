/* Made by tools/port_enemies.py: where what jamminger.c uses is in the game. */
#define type_bands               IN_GAME(type_bands, 0x082B9E)
#define stage_frames             IN_GAME(stage_frames, 0x28A1C8)
#define scratch                  IN_GAME(scratch, 0x29EFD4)
#define swooper_set              IN_GAME(swooper_set, 0x29F15C)
#define player                   IN_GAME(player, 0x2AFE67)

static inline short game_object_despawn_off(void *p0, void *p1) { return (short)n_object_despawn_off(AT(p0), AT(p1)); }
static inline short game_spawn_in_view(void *p0) { return (short)n_spawn_in_view(AT(p0)); }
static inline void game_palette_set_band(unsigned short p0, unsigned short p1, unsigned short p2) { n_palette_set_band((uint32_t)p0, (uint32_t)p1); }
static inline void game_object_set_frame(void *p0, void *p1) { n_object_set_frame(AT(p0), AT(p1)); }
static inline void game_object_step(void *p0) { n_object_step(AT(p0)); }
static inline void game_object_aim_at(void *p0, int p1, int p2, int p3) { n_object_aim_at(AT(p0), (uint32_t)p1, (uint32_t)p2, (uint32_t)p3); }
static inline short game_object_hurt_player(void *p0) { return (short)n_object_hurt_player(AT(p0)); }
static inline void game_object_spawn(void *p0, int p1) { n_object_spawn(AT(p0), (uint32_t)p1); }
static inline void game_drop_random_item(void *p0) { n_drop_random_item(AT(p0)); }
#define object_despawn_off       game_object_despawn_off
#define spawn_in_view            game_spawn_in_view
#define palette_set_band         game_palette_set_band
#define object_set_frame         game_object_set_frame
#define object_step              game_object_step
#define object_aim_at            game_object_aim_at
#define object_hurt_player       game_object_hurt_player
#define object_spawn             game_object_spawn
#define drop_random_item         game_drop_random_item
