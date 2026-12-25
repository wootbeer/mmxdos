/* Made by tools/port_enemies.py: where what gulpfer.c uses is in the game. */
#define type_bands               IN_GAME(type_bands, 0x082B9E)
#define keys_held                IN_GAME(keys_held, 0x09291C)
#define gulpfer_script           IN_GAME(gulpfer_script, 0x13E954)
#define stage_frames             IN_GAME(stage_frames, 0x28A1C8)
#define scratch                  IN_GAME(scratch, 0x29EFD4)
#define burst_set                IN_GAME(burst_set, 0x29F17C)
#define push_x                   IN_GAME(push_x, 0x29F240)
#define push_y                   IN_GAME(push_y, 0x29F244)
#define anim_cmd                 IN_GAME(anim_cmd, 0x2AF792)
#define land_hit                 IN_GAME(land_hit, 0x2AF794)
#define spawner                  IN_GAME(spawner, 0x2AF92E)
#define player                   IN_GAME(player, 0x2AFE67)

static inline short game_object_despawn_off(void *p0, void *p1) { return (short)n_object_despawn_off(AT(p0), AT(p1)); }
static inline short game_spawn_in_view(void *p0) { return (short)n_spawn_in_view(AT(p0)); }
static inline void game_palette_set_band(int p0, int p1, int p2) { n_palette_set_band((uint32_t)p0, (uint32_t)p1); }
static inline void game_object_reset(void *p0, void *p1, int p2, void *p3, int p4) { n_object_reset(AT(p0), AT(p1), (uint32_t)p2, AT(p3), (uint32_t)p4); }
static inline int game_abs_(int p0) { return (int)CALL(0x07376F, (uint32_t)p0); }
static inline int game_object_next_x(void *p0) { return (int)n_object_next_x(AT(p0)); }
static inline int game_object_next_y(void *p0) { return (int)n_object_next_y(AT(p0)); }
static inline unsigned short game_layer_render(void *p0, int p1, int p2) { return (unsigned short)CALL(0x035F87, AT(p0), (uint32_t)p1, (uint32_t)p2); }
static inline void game_object_set_frame(void *p0, void *p1) { n_object_set_frame(AT(p0), AT(p1)); }
static inline void game_anim_goto(void *p0, void *p1, unsigned short p2) { n_anim_goto(AT(p0), AT(p1), (uint32_t)p2); }
static inline void game_object_spawn(void *p0, int p1) { n_object_spawn(AT(p0), (uint32_t)p1); }
static inline int game_rand(void) { return (int)CALL0(0x072981); }
static inline void game_anim_run(void *p0, void *p1) { e_anim_run(AT(p0), AT(p1)); }
static inline void game_object_aim_at(void *p0, int p1, int p2, int p3) { n_object_aim_at(AT(p0), (uint32_t)p1, (uint32_t)p2, (uint32_t)p3); }
static inline void game_anim_call(void *p0, void *p1, unsigned short p2) { n_anim_call(AT(p0), AT(p1), (uint32_t)p2); }
static inline void game_object_spawn_at(void *p0, void *p1, int p2, int p3, void *p4) { n_object_spawn_at(AT(p0), AT(p1), (uint32_t)p2, (uint32_t)p3, AT(p4)); }
static inline short game_object_hurt_player(void *p0) { return (short)n_object_hurt_player(AT(p0)); }
#define object_despawn_off       game_object_despawn_off
#define spawn_in_view            game_spawn_in_view
#define palette_set_band         game_palette_set_band
#define object_reset             game_object_reset
#define abs_                     game_abs_
#define object_next_x            game_object_next_x
#define object_next_y            game_object_next_y
#define layer_render             game_layer_render
#define object_set_frame         game_object_set_frame
#define anim_goto                game_anim_goto
#define object_spawn             game_object_spawn
#define rand                     game_rand
#define anim_run                 game_anim_run
#define object_aim_at            game_object_aim_at
#define anim_call                game_anim_call
#define object_spawn_at          game_object_spawn_at
#define object_hurt_player       game_object_hurt_player
