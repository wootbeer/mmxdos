/* Made by tools/port_enemies.py: where what metal_wing.c uses is in the game. */
#define type_bands               IN_GAME(type_bands, 0x082B9E)
#define metal_wing_script        IN_GAME(metal_wing_script, 0x13A618)
#define stage_frames             IN_GAME(stage_frames, 0x28A1C8)
#define scratch                  IN_GAME(scratch, 0x29EFD4)
#define wing_set                 IN_GAME(wing_set, 0x29F0D0)
#define camera_x                 IN_GAME(camera_x, 0x29F214)
#define anim_cmd                 IN_GAME(anim_cmd, 0x2AF792)
#define spawner                  IN_GAME(spawner, 0x2AF92E)

static inline short game_object_despawn_off(void *p0, void *p1) { return (short)n_object_despawn_off(AT(p0), AT(p1)); }
static inline short game_spawn_in_view(void *p0) { return (short)n_spawn_in_view(AT(p0)); }
static inline void game_palette_set_band(int p0, int p1, int p2) { n_palette_set_band((uint32_t)p0, (uint32_t)p1); }
static inline void game_object_reset(void *p0, void *p1, int p2, void *p3, int p4) { n_object_reset(AT(p0), AT(p1), (uint32_t)p2, AT(p3), (uint32_t)p4); }
static inline void game_anim_run(void *p0, void *p1) { e_anim_run(AT(p0), AT(p1)); }
static inline int game_rand(void) { return (int)CALL0(0x072981); }
static inline void game_object_set_frame(void *p0, void *p1) { n_object_set_frame(AT(p0), AT(p1)); }
static inline void game_object_spawn_at(void *p0, void *p1, int p2, int p3, void *p4) { n_object_spawn_at(AT(p0), AT(p1), (uint32_t)p2, (uint32_t)p3, AT(p4)); }
static inline short game_object_hurt_player(void *p0) { return (short)n_object_hurt_player(AT(p0)); }
static inline void game_anim_call(void *p0, void *p1, unsigned short p2) { n_anim_call(AT(p0), AT(p1), (uint32_t)p2); }
static inline void game_object_spawn(void *p0, int p1) { n_object_spawn(AT(p0), (uint32_t)p1); }
static inline union attr game_map_attr_at(int p0, int p1, int p2) { union attr r; r.all = (unsigned short)n_map_attr_at((uint32_t)p0, (uint32_t)p1, (uint32_t)p2); return r; }
#define object_despawn_off       game_object_despawn_off
#define spawn_in_view            game_spawn_in_view
#define palette_set_band         game_palette_set_band
#define object_reset             game_object_reset
#define anim_run                 game_anim_run
#define rand                     game_rand
#define object_set_frame         game_object_set_frame
#define object_spawn_at          game_object_spawn_at
#define object_hurt_player       game_object_hurt_player
#define anim_call                game_anim_call
#define object_spawn             game_object_spawn
#define map_attr_at              game_map_attr_at
