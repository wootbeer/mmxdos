/* Made by tools/port_enemies.py: where what amenhopper.c uses is in the game. */
#define type_bands               IN_GAME(type_bands, 0x082B9E)
#define amenhopper_script        IN_GAME(amenhopper_script, 0x13BC0C)
#define stage_frames             IN_GAME(stage_frames, 0x28A1C8)
#define scratch                  IN_GAME(scratch, 0x29EFD4)
#define ball_set                 IN_GAME(ball_set, 0x29F054)
#define probe_dy                 IN_GAME(probe_dy, 0x29F234)
#define push_x                   IN_GAME(push_x, 0x29F240)
#define push_y                   IN_GAME(push_y, 0x29F244)
#define probe_h                  IN_GAME(probe_h, 0x29F25C)
#define anim_cmd                 IN_GAME(anim_cmd, 0x2AF792)
#define land_hit                 IN_GAME(land_hit, 0x2AF794)
#define land_hit_high            IN_GAME(land_hit_high, 0x2AF795)
#define player                   IN_GAME(player, 0x2AFE67)

static inline short game_object_despawn_off(void *p0, void *p1) { return (short)n_object_despawn_off(AT(p0), AT(p1)); }
static inline short game_spawn_in_view(void *p0) { return (short)n_spawn_in_view(AT(p0)); }
static inline void game_palette_set_band(int p0, int p1, int p2) { n_palette_set_band((uint32_t)p0, (uint32_t)p1); }
static inline void game_object_reset(void *p0, void *p1, int p2, void *p3, int p4) { n_object_reset(AT(p0), AT(p1), (uint32_t)p2, AT(p3), (uint32_t)p4); }
static inline unsigned short game_layer_render(void *p0, int p1, int p2) { return (unsigned short)CALL(0x035F87, AT(p0), (uint32_t)p1, (uint32_t)p2); }
static inline union attr game_map_attr_at(int p0, int p1, int p2) { union attr r; r.all = (unsigned short)n_map_attr_at((uint32_t)p0, (uint32_t)p1, (uint32_t)p2); return r; }
static inline void game_object_set_frame(void *p0, void *p1) { n_object_set_frame(AT(p0), AT(p1)); }
static inline void game_anim_run(void *p0, void *p1) { e_anim_run(AT(p0), AT(p1)); }
static inline int game_rand(void) { return (int)CALL0(0x072981); }
static inline void game_object_spawn(void *p0, int p1) { n_object_spawn(AT(p0), (uint32_t)p1); }
static inline short game_object_hurt_player(void *p0) { return (short)n_object_hurt_player(AT(p0)); }
static inline void game_drop_random_item(void *p0) { n_drop_random_item(AT(p0)); }
#define object_despawn_off       game_object_despawn_off
#define spawn_in_view            game_spawn_in_view
#define palette_set_band         game_palette_set_band
#define object_reset             game_object_reset
#define layer_render             game_layer_render
#define map_attr_at              game_map_attr_at
#define object_set_frame         game_object_set_frame
#define anim_run                 game_anim_run
#define rand                     game_rand
#define object_spawn             game_object_spawn
#define object_hurt_player       game_object_hurt_player
#define drop_random_item         game_drop_random_item
