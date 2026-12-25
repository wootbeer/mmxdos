/* Made by tools/port_enemies.py: where what closing_gate.c uses is in the game. */
#define player                   IN_GAME(player, 0x2AFE67)

static inline int game_sound_play(int p0) { return (int)e_sound_play((uint32_t)p0); }
static inline void game_map_copy_area(int p0, int p1, int p2, int p3, int p4, int p5, int p6) { n_map_copy_area((uint32_t)p0, (uint32_t)p1, (uint32_t)p2, (uint32_t)p3, (uint32_t)p4, (uint32_t)p5, (uint32_t)p6); }
#define sound_play               game_sound_play
#define map_copy_area            game_map_copy_area
