/* Made by tools/port_enemies.py: where what zero_shot.c uses is in the game. */
#define fx_frames                IN_GAME(fx_frames, 0x288370)
#define fx_frame_16              IN_GAME(fx_frame_16, 0x2888F0)
#define enemy_count              IN_GAME(enemy_count, 0x29F00C)
#define push_x                   IN_GAME(push_x, 0x29F240)
#define push_y                   IN_GAME(push_y, 0x29F244)
#define enemies                  IN_GAME(enemies, 0x29F266)

static inline void game_object_set_frame(void *p0, void *p1) { n_object_set_frame(AT(p0), AT(p1)); }
static inline short game_hitbox_collide(void *p0, void *p1) { return (short)n_hitbox_collide(AT(p0), AT(p1)); }
static inline void game_object_spawn(void *p0, int p1) { n_object_spawn(AT(p0), (uint32_t)p1); }
#define object_set_frame         game_object_set_frame
#define hitbox_collide           game_hitbox_collide
#define object_spawn             game_object_spawn
