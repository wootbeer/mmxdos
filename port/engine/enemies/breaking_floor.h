/* Made by tools/port_enemies.py: where what breaking_floor.c uses is in the game. */
#define type_bands               IN_GAME(type_bands, 0x082B9E)
#define break_blocks             IN_GAME(break_blocks, 0x13E6E8)
#define break_edges_left         IN_GAME(break_edges_left, 0x13E700)
#define break_edges_right        IN_GAME(break_edges_right, 0x13E754)
#define stage_frames             IN_GAME(stage_frames, 0x28A1C8)
#define scratch                  IN_GAME(scratch, 0x29EFD4)
#define effect_set               IN_GAME(effect_set, 0x29F168)
#define camera_y                 IN_GAME(camera_y, 0x29F204)
#define probe_dx                 IN_GAME(probe_dx, 0x29F230)
#define probe_dy                 IN_GAME(probe_dy, 0x29F234)
#define push_x                   IN_GAME(push_x, 0x29F240)
#define push_y                   IN_GAME(push_y, 0x29F244)
#define probe_w                  IN_GAME(probe_w, 0x29F258)
#define probe_h                  IN_GAME(probe_h, 0x29F25C)
#define spawner                  IN_GAME(spawner, 0x2AF92E)
#define player                   IN_GAME(player, 0x2AFE67)

static inline void game_palette_set_band(int p0, int p1, int p2) { n_palette_set_band((uint32_t)p0, (uint32_t)p1); }
static inline void game_object_set_frame(void *p0, void *p1) { n_object_set_frame(AT(p0), AT(p1)); }
static inline int game_sound_play(int p0) { return (int)e_sound_play((uint32_t)p0); }
static inline unsigned short game_map_get_block(int p0, int p1, int p2) { return (unsigned short)n_map_get_block((uint32_t)p0, (uint32_t)p1, (uint32_t)p2); }
static inline void game_object_spawn(void *p0, int p1) { n_object_spawn(AT(p0), (uint32_t)p1); }
static inline int game_rand(void) { return (int)CALL0(0x072981); }
static inline void game_map_set_block(int p0, int p1, int p2, unsigned short p3) { n_map_set_block((uint32_t)p0, (uint32_t)p1, (uint32_t)p2, (uint32_t)p3); }
static inline unsigned short game_layer_render(void *p0, int p1, int p2) { return (unsigned short)CALL(0x035F87, AT(p0), (uint32_t)p1, (uint32_t)p2); }
#define palette_set_band         game_palette_set_band
#define object_set_frame         game_object_set_frame
#define sound_play               game_sound_play
#define map_get_block            game_map_get_block
#define object_spawn             game_object_spawn
#define rand                     game_rand
#define map_set_block            game_map_set_block
#define layer_render             game_layer_render
