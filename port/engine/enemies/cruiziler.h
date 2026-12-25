/* Made by tools/port_enemies.py: where what cruiziler.c uses is in the game. */
#define shake                    IN_GAME(shake, 0x082AE6)
#define type_bands               IN_GAME(type_bands, 0x082B9E)
#define cruiziler_fin_frames     IN_GAME(cruiziler_fin_frames, 0x140634)
#define cruiziler_away           IN_GAME(cruiziler_away, 0x140644)
#define stage_frames             IN_GAME(stage_frames, 0x28A1C8)
#define scratch                  IN_GAME(scratch, 0x29EFD4)
#define blob_set                 IN_GAME(blob_set, 0x29F150)
#define push_x                   IN_GAME(push_x, 0x29F240)
#define push_y                   IN_GAME(push_y, 0x29F244)
#define probe_w                  IN_GAME(probe_w, 0x29F258)
#define spawner                  IN_GAME(spawner, 0x2AF92E)
#define player                   IN_GAME(player, 0x2AFE67)

static inline void game_object_spawn(void *p0, int p1) { n_object_spawn(AT(p0), (uint32_t)p1); }
static inline short game_object_despawn_off_x(void *p0, void *p1) { return (short)n_object_despawn_off_x(AT(p0), AT(p1)); }
static inline short game_spawn_in_view_x(void *p0, short p1) { return (short)n_spawn_in_view_x(AT(p0), (uint32_t)p1); }
static inline void game_palette_set_band(int p0, int p1, int p2) { n_palette_set_band((uint32_t)p0, (uint32_t)p1); }
static inline void game_object_reset(void *p0, void *p1, int p2, void *p3, int p4) { n_object_reset(AT(p0), AT(p1), (uint32_t)p2, AT(p3), (uint32_t)p4); }
static inline void game_object_set_frame(void *p0, void *p1) { n_object_set_frame(AT(p0), AT(p1)); }
static inline int game_sound_play(int p0) { return (int)e_sound_play((uint32_t)p0); }
static inline int game_rand(void) { return (int)CALL0(0x072981); }
static inline unsigned short game_layer_render(void *p0, int p1, int p2) { return (unsigned short)CALL(0x035F87, AT(p0), (uint32_t)p1, (uint32_t)p2); }
static inline unsigned short game_map_get_block(int p0, int p1, int p2) { return (unsigned short)n_map_get_block((uint32_t)p0, (uint32_t)p1, (uint32_t)p2); }
static inline void game_map_set_block(int p0, int p1, int p2, unsigned short p3) { n_map_set_block((uint32_t)p0, (uint32_t)p1, (uint32_t)p2, (uint32_t)p3); }
static inline void game_object_save_box(void *p0) { n_object_save_box(AT(p0)); }
static inline void game_object_flash(void *p0) { e_object_flash(AT(p0)); }
#define object_spawn             game_object_spawn
#define object_despawn_off_x     game_object_despawn_off_x
#define spawn_in_view_x          game_spawn_in_view_x
#define palette_set_band         game_palette_set_band
#define object_reset             game_object_reset
#define object_set_frame         game_object_set_frame
#define sound_play               game_sound_play
#define rand                     game_rand
#define layer_render             game_layer_render
#define map_get_block            game_map_get_block
#define map_set_block            game_map_set_block
#define object_save_box          game_object_save_box
#define object_flash             game_object_flash
