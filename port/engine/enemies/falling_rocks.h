/* Made by tools/port_enemies.py: where what falling_rocks.c uses is in the game. */
#define shake                    IN_GAME(shake, 0x082AE6)
#define type_slots               IN_GAME(type_slots, 0x083082)
#define stage_frames             IN_GAME(stage_frames, 0x28A1C8)
#define enemy_count              IN_GAME(enemy_count, 0x29F00C)
#define rubble_set               IN_GAME(rubble_set, 0x29F0C4)
#define game_flags               IN_GAME(game_flags, 0x29F1B8)
#define camera_y                 IN_GAME(camera_y, 0x29F204)
#define camera_x                 IN_GAME(camera_x, 0x29F214)
#define probe_dx                 IN_GAME(probe_dx, 0x29F230)
#define push_y                   IN_GAME(push_y, 0x29F244)
#define frame_count              IN_GAME(frame_count, 0x29F248)
#define probe_w                  IN_GAME(probe_w, 0x29F258)
#define enemies                  IN_GAME(enemies, 0x29F266)
#define upgrades                 IN_GAME(upgrades, 0x2AF790)
#define land_hit                 IN_GAME(land_hit, 0x2AF794)
#define player                   IN_GAME(player, 0x2AFE67)

static inline void game_rubble_throw(int p0, int p1) { e_rubble_throw((uint32_t)p0, (uint32_t)p1); }
static inline void game_object_set_frame(void *p0, void *p1) { n_object_set_frame(AT(p0), AT(p1)); }
static inline unsigned short game_layer_render(void *p0, int p1, int p2) { return (unsigned short)CALL(0x035F87, AT(p0), (uint32_t)p1, (uint32_t)p2); }
static inline unsigned short game_map_get_block(int p0, int p1, int p2) { return (unsigned short)n_map_get_block((uint32_t)p0, (uint32_t)p1, (uint32_t)p2); }
static inline void game_map_set_block(int p0, int p1, int p2, unsigned short p3) { n_map_set_block((uint32_t)p0, (uint32_t)p1, (uint32_t)p2, (uint32_t)p3); }
static inline int game_rand(void) { return (int)CALL0(0x072981); }
static inline union attr game_map_attr_at(int p0, int p1, int p2) { union attr r; r.all = (unsigned short)n_map_attr_at((uint32_t)p0, (uint32_t)p1, (uint32_t)p2); return r; }
static inline int game_sound_play(int p0) { return (int)e_sound_play((uint32_t)p0); }
static inline short game_hitbox_collide(void *p0, void *p1) { return (short)n_hitbox_collide(AT(p0), AT(p1)); }
static inline short game_object_hurt_player(void *p0) { return (short)n_object_hurt_player(AT(p0)); }
#define rubble_throw             game_rubble_throw
#define object_set_frame         game_object_set_frame
#define layer_render             game_layer_render
#define map_get_block            game_map_get_block
#define map_set_block            game_map_set_block
#define rand                     game_rand
#define map_attr_at              game_map_attr_at
#define sound_play               game_sound_play
#define hitbox_collide           game_hitbox_collide
#define object_hurt_player       game_object_hurt_player
