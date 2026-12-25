/* Made by tools/port_enemies.py: where what rt_55j_block.c uses is in the game. */
#define shake                    IN_GAME(shake, 0x082AE6)
#define push_y                   IN_GAME(push_y, 0x29F244)
#define probe_w                  IN_GAME(probe_w, 0x29F258)
#define land_hit                 IN_GAME(land_hit, 0x2AF794)

static inline unsigned short game_layer_render(void *p0, int p1, int p2) { return (unsigned short)CALL(0x035F87, AT(p0), (uint32_t)p1, (uint32_t)p2); }
static inline void game_object_set_frame(void *p0, void *p1) { n_object_set_frame(AT(p0), AT(p1)); }
static inline void game_map_copy_area(int p0, int p1, int p2, int p3, int p4, int p5, int p6) { n_map_copy_area((uint32_t)p0, (uint32_t)p1, (uint32_t)p2, (uint32_t)p3, (uint32_t)p4, (uint32_t)p5, (uint32_t)p6); }
static inline int game_sound_play(int p0) { return (int)e_sound_play((uint32_t)p0); }
#define layer_render             game_layer_render
#define object_set_frame         game_object_set_frame
#define map_copy_area            game_map_copy_area
#define sound_play               game_sound_play
