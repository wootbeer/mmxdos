/* Made by tools/port_enemies.py: where what utuboros.c uses is in the game. */
#define camera_free              IN_GAME(camera_free, 0x082AD0)
#define camera_sliding           IN_GAME(camera_sliding, 0x082AD4)
#define shake                    IN_GAME(shake, 0x082AE6)
#define type_bands               IN_GAME(type_bands, 0x082B9E)
#define type_slots               IN_GAME(type_slots, 0x083082)
#define utuboros_moves_x         IN_GAME(utuboros_moves_x, 0x140648)
#define utuboros_moves_y         IN_GAME(utuboros_moves_y, 0x14064C)
#define stage_scroll             IN_GAME(stage_scroll, 0x1D98D4)
#define stage_frames             IN_GAME(stage_frames, 0x28A1C8)
#define scratch                  IN_GAME(scratch, 0x29EFD4)
#define eel_set                  IN_GAME(eel_set, 0x29F12C)
#define camera_target_x          IN_GAME(camera_target_x, 0x29F1D8)
#define push_x                   IN_GAME(push_x, 0x29F240)
#define push_y                   IN_GAME(push_y, 0x29F244)
#define frame_count              IN_GAME(frame_count, 0x29F248)
#define probe_w                  IN_GAME(probe_w, 0x29F258)
#define spawner                  IN_GAME(spawner, 0x2AF92E)
#define player                   IN_GAME(player, 0x2AFE67)
#define utuboros_trail_y         IN_GAME(utuboros_trail_y, 0x2B2680)
#define utuboros_tail_y          IN_GAME(utuboros_tail_y, 0x2B275C)
#define utuboros_trail_x         IN_GAME(utuboros_trail_x, 0x2B2760)
#define utuboros_tail_x          IN_GAME(utuboros_tail_x, 0x2B283C)
#define utuboros_trail_dir       IN_GAME(utuboros_trail_dir, 0x2B2840)
#define utuboros_tail_dir        IN_GAME(utuboros_tail_dir, 0x2B2877)
#define utuboros_trail_facing    IN_GAME(utuboros_trail_facing, 0x2B2878)
#define utuboros_tail_facing     IN_GAME(utuboros_tail_facing, 0x2B28AF)
#define utuboros_old_right       IN_GAME(utuboros_old_right, 0x2B28BC)
#define utuboros_old_left        IN_GAME(utuboros_old_left, 0x2B28C0)
#define utuboros_flash           IN_GAME(utuboros_flash, 0x2B28CC)
#define utuboros_burst_y         IN_GAME(utuboros_burst_y, 0x2B28D0)
#define utuboros_burst_x         IN_GAME(utuboros_burst_x, 0x2B28D4)

static inline void game_palette_set_band(int p0, int p1, int p2) { n_palette_set_band((uint32_t)p0, (uint32_t)p1); }
static inline void game_object_reset(void *p0, void *p1, int p2, void *p3, int p4) { n_object_reset(AT(p0), AT(p1), (uint32_t)p2, AT(p3), (uint32_t)p4); }
static inline void game_object_set_frame(void *p0, void *p1) { n_object_set_frame(AT(p0), AT(p1)); }
static inline int game_sound_play(int p0) { return (int)e_sound_play((uint32_t)p0); }
static inline int game_rand(void) { return (int)CALL0(0x072981); }
static inline void game_object_spawn(void *p0, int p1) { n_object_spawn(AT(p0), (uint32_t)p1); }
static inline union attr game_map_attr_at(int p0, int p1, int p2) { union attr r; r.all = (unsigned short)n_map_attr_at((uint32_t)p0, (uint32_t)p1, (uint32_t)p2); return r; }
static inline void game_object_save_box(void *p0) { n_object_save_box(AT(p0)); }
static inline short game_object_hurt_player(void *p0) { return (short)n_object_hurt_player(AT(p0)); }
static inline unsigned short game_layer_render(void *p0, int p1, int p2) { return (unsigned short)CALL(0x035F87, AT(p0), (uint32_t)p1, (uint32_t)p2); }
static inline void game_drop_random_item(void *p0) { n_drop_random_item(AT(p0)); }
#define palette_set_band         game_palette_set_band
#define object_reset             game_object_reset
#define object_set_frame         game_object_set_frame
#define sound_play               game_sound_play
#define rand                     game_rand
#define object_spawn             game_object_spawn
#define map_attr_at              game_map_attr_at
#define object_save_box          game_object_save_box
#define object_hurt_player       game_object_hurt_player
#define layer_render             game_layer_render
#define drop_random_item         game_drop_random_item
