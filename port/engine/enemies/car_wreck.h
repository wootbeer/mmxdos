/* Made by tools/port_enemies.py: where what car_wreck.c uses is in the game. */
#define stage_frames             IN_GAME(stage_frames, 0x28A1C8)
#define debris_set               IN_GAME(debris_set, 0x29F198)
#define probe_dx                 IN_GAME(probe_dx, 0x29F230)
#define probe_dy                 IN_GAME(probe_dy, 0x29F234)
#define push_x                   IN_GAME(push_x, 0x29F240)
#define push_y                   IN_GAME(push_y, 0x29F244)
#define probe_w                  IN_GAME(probe_w, 0x29F258)
#define probe_h                  IN_GAME(probe_h, 0x29F25C)

static inline short game_object_despawn_off(void *p0, void *p1) { return (short)n_object_despawn_off(AT(p0), AT(p1)); }
static inline void game_object_clear(void *p0) { e_object_clear(AT(p0)); }
static inline void game_object_set_frame(void *p0, void *p1) { n_object_set_frame(AT(p0), AT(p1)); }
static inline void game_object_save_box(void *p0) { n_object_save_box(AT(p0)); }
static inline unsigned short game_layer_render(void *p0, int p1, int p2) { return (unsigned short)CALL(0x035F87, AT(p0), (uint32_t)p1, (uint32_t)p2); }
static inline void game_object_spawn(void *p0, int p1) { n_object_spawn(AT(p0), (uint32_t)p1); }
static inline void game_drop_random_item(void *p0) { n_drop_random_item(AT(p0)); }
static inline int game_rand(void) { return (int)CALL0(0x072981); }
static inline void game_object_spawn_at(void *p0, void *p1, int p2, int p3, void *p4) { n_object_spawn_at(AT(p0), AT(p1), (uint32_t)p2, (uint32_t)p3, AT(p4)); }
#define object_despawn_off       game_object_despawn_off
#define object_clear             game_object_clear
#define object_set_frame         game_object_set_frame
#define object_save_box          game_object_save_box
#define layer_render             game_layer_render
#define object_spawn             game_object_spawn
#define drop_random_item         game_drop_random_item
#define rand                     game_rand
#define object_spawn_at          game_object_spawn_at
