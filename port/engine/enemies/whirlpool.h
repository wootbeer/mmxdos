/* Made by tools/port_enemies.py: where what whirlpool.c uses is in the game. */
#define type_bands               IN_GAME(type_bands, 0x082B9E)
#define whirlpool_script         IN_GAME(whirlpool_script, 0x140B3C)
#define stage_frames             IN_GAME(stage_frames, 0x28A1C8)
#define scratch                  IN_GAME(scratch, 0x29EFD4)
#define whirl_set                IN_GAME(whirl_set, 0x29F138)
#define camera_y                 IN_GAME(camera_y, 0x29F204)
#define anim_cmd                 IN_GAME(anim_cmd, 0x2AF792)
#define player                   IN_GAME(player, 0x2AFE67)

static inline short game_object_despawn_off_x(void *p0, void *p1) { return (short)n_object_despawn_off_x(AT(p0), AT(p1)); }
static inline short game_spawn_in_view_x(void *p0, short p1) { return (short)n_spawn_in_view_x(AT(p0), (uint32_t)p1); }
static inline void game_palette_set_band(int p0, int p1, int p2) { n_palette_set_band((uint32_t)p0, (uint32_t)p1); }
static inline void game_object_reset(void *p0, void *p1, int p2, void *p3, int p4) { n_object_reset(AT(p0), AT(p1), (uint32_t)p2, AT(p3), (uint32_t)p4); }
static inline void game_object_set_frame(void *p0, void *p1) { n_object_set_frame(AT(p0), AT(p1)); }
static inline int game_sound_play(int p0) { return (int)e_sound_play((uint32_t)p0); }
static inline void game_anim_run(void *p0, void *p1) { e_anim_run(AT(p0), AT(p1)); }
#define object_despawn_off_x     game_object_despawn_off_x
#define spawn_in_view_x          game_spawn_in_view_x
#define palette_set_band         game_palette_set_band
#define object_reset             game_object_reset
#define object_set_frame         game_object_set_frame
#define sound_play               game_sound_play
#define anim_run                 game_anim_run
