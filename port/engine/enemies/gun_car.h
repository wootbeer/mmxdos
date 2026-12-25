/* Made by tools/port_enemies.py: where what gun_car.c uses is in the game. */
#define type_bands               IN_GAME(type_bands, 0x082B9E)
#define gun_car_cannon_steps     IN_GAME(gun_car_cannon_steps, 0x13D048)
#define stage_frames             IN_GAME(stage_frames, 0x28A1C8)
#define debris_set               IN_GAME(debris_set, 0x29F198)
#define probe_dx                 IN_GAME(probe_dx, 0x29F230)
#define probe_dy                 IN_GAME(probe_dy, 0x29F234)
#define push_x                   IN_GAME(push_x, 0x29F240)
#define push_y                   IN_GAME(push_y, 0x29F244)
#define probe_w                  IN_GAME(probe_w, 0x29F258)
#define probe_h                  IN_GAME(probe_h, 0x29F25C)
#define player                   IN_GAME(player, 0x2AFE67)

static inline short game_object_despawn_off(void *p0, void *p1) { return (short)n_object_despawn_off(AT(p0), AT(p1)); }
static inline void game_object_clear(void *p0) { e_object_clear(AT(p0)); }
static inline short game_spawn_in_view(void *p0) { return (short)n_spawn_in_view(AT(p0)); }
static inline void game_palette_set_band(int p0, int p1, int p2) { n_palette_set_band((uint32_t)p0, (uint32_t)p1); }
static inline void game_object_reset(void *p0, void *p1, int p2, void *p3, int p4) { n_object_reset(AT(p0), AT(p1), (uint32_t)p2, AT(p3), (uint32_t)p4); }
static inline void game_object_save_box(void *p0) { n_object_save_box(AT(p0)); }
static inline void game_object_set_frame(void *p0, void *p1) { n_object_set_frame(AT(p0), AT(p1)); }
static inline int game_rand(void) { return (int)CALL0(0x072981); }
static inline void game_object_spawn_at(void *p0, void *p1, int p2, int p3, void *p4) { n_object_spawn_at(AT(p0), AT(p1), (uint32_t)p2, (uint32_t)p3, AT(p4)); }
static inline unsigned short game_layer_render(void *p0, int p1, int p2) { return (unsigned short)CALL(0x035F87, AT(p0), (uint32_t)p1, (uint32_t)p2); }
static inline short game_object_hurt_player(void *p0) { return (short)n_object_hurt_player(AT(p0)); }
static inline void game_object_spawn(void *p0, int p1) { n_object_spawn(AT(p0), (uint32_t)p1); }
#define object_despawn_off       game_object_despawn_off
#define object_clear             game_object_clear
#define spawn_in_view            game_spawn_in_view
#define palette_set_band         game_palette_set_band
#define object_reset             game_object_reset
#define object_save_box          game_object_save_box
#define object_set_frame         game_object_set_frame
#define rand                     game_rand
#define object_spawn_at          game_object_spawn_at
#define layer_render             game_layer_render
#define object_hurt_player       game_object_hurt_player
#define object_spawn             game_object_spawn
