/* Made by tools/port_enemies.py: where what bee_blader.c uses is in the game. */
#define camera_free              IN_GAME(camera_free, 0x082AD0)
#define camera_sliding           IN_GAME(camera_sliding, 0x082AD4)
#define shake                    IN_GAME(shake, 0x082AE6)
#define type_bands               IN_GAME(type_bands, 0x082B9E)
#define arenas                   IN_GAME(arenas, 0x13BCC0)
#define rubble_spots             IN_GAME(rubble_spots, 0x13BCFC)
#define arena_blocks_left        IN_GAME(arena_blocks_left, 0x13BD48)
#define arena_blocks_right       IN_GAME(arena_blocks_right, 0x13BD58)
#define rubble_blocks            IN_GAME(rubble_blocks, 0x13BD68)
#define rubble_pieces            IN_GAME(rubble_pieces, 0x13BDB8)
#define stage_scroll             IN_GAME(stage_scroll, 0x1D98D4)
#define stage_frames             IN_GAME(stage_frames, 0x28A1C8)
#define scratch                  IN_GAME(scratch, 0x29EFD4)
#define effect_set               IN_GAME(effect_set, 0x29F168)
#define game_flags               IN_GAME(game_flags, 0x29F1B8)
#define camera_target_x          IN_GAME(camera_target_x, 0x29F1D8)
#define camera_y                 IN_GAME(camera_y, 0x29F204)
#define camera_x                 IN_GAME(camera_x, 0x29F214)
#define probe_dx                 IN_GAME(probe_dx, 0x29F230)
#define probe_dy                 IN_GAME(probe_dy, 0x29F234)
#define push_x                   IN_GAME(push_x, 0x29F240)
#define push_y                   IN_GAME(push_y, 0x29F244)
#define probe_w                  IN_GAME(probe_w, 0x29F258)
#define probe_h                  IN_GAME(probe_h, 0x29F25C)
#define spawner                  IN_GAME(spawner, 0x2AF92E)
#define player                   IN_GAME(player, 0x2AFE67)
#define rubble_spot              IN_GAME(rubble_spot, 0x2B261C)

static inline int game_palette_set_band(int p0, int p1, int p2) { n_palette_set_band((uint32_t)p0, (uint32_t)p1); return 0; }
static inline void game_object_set_frame(void *p0, void *p1) { n_object_set_frame(AT(p0), AT(p1)); }
static inline int game_rand(void) { return (int)CALL0(0x072981); }
static inline int game_sound_play(int p0) { return (int)e_sound_play((uint32_t)p0); }
static inline short game_object_hurt_player(void *p0) { return (short)n_object_hurt_player(AT(p0)); }
static inline void game_object_spawn(void *p0, int p1) { n_object_spawn(AT(p0), (uint32_t)p1); }
static inline void game_map_set_block(int p0, int p1, int p2, unsigned short p3) { n_map_set_block((uint32_t)p0, (uint32_t)p1, (uint32_t)p2, (uint32_t)p3); }
static inline unsigned short game_layer_render(void *p0, int p1, int p2) { return (unsigned short)CALL(0x035F87, AT(p0), (uint32_t)p1, (uint32_t)p2); }
static inline short game_hitbox_collide(void *p0, void *p1) { return (short)n_hitbox_collide(AT(p0), AT(p1)); }
static inline union hit game_layer_render_hit(void *p0, int p1, int p2) { union hit r; r.all = (unsigned short)CALL(0x035F87, AT(p0), (uint32_t)p1, (uint32_t)p2); return r; }
#define palette_set_band         game_palette_set_band
#define object_set_frame         game_object_set_frame
#define rand                     game_rand
#define sound_play               game_sound_play
#define object_hurt_player       game_object_hurt_player
#define object_spawn             game_object_spawn
#define map_set_block            game_map_set_block
#define layer_render             game_layer_render
#define hitbox_collide           game_hitbox_collide
