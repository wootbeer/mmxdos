/* Made by tools/port_enemies.py: where what heart_tank.c uses is in the game. */
#define player_energy_max        IN_GAME(player_energy_max, 0x082AD8)
#define type_bands               IN_GAME(type_bands, 0x082B9E)
#define bit_masks                IN_GAME(bit_masks, 0x083AD6)
#define stage_frames             IN_GAME(stage_frames, 0x28A1C8)
#define scratch                  IN_GAME(scratch, 0x29EFD4)
#define heart_set                IN_GAME(heart_set, 0x29F124)
#define weapon                   IN_GAME(weapon, 0x29F19C)
#define hearts_got               IN_GAME(hearts_got, 0x29F1D4)
#define stage                    IN_GAME(stage, 0x29F1F4)
#define player_shots             IN_GAME(player_shots, 0x2AFAAC)
#define player                   IN_GAME(player, 0x2AFE67)

static inline short game_object_despawn_off(void *p0, void *p1) { return (short)n_object_despawn_off(AT(p0), AT(p1)); }
static inline short game_spawn_in_view(void *p0) { return (short)n_spawn_in_view(AT(p0)); }
static inline void game_palette_set_band(int p0, int p1, int p2) { n_palette_set_band((uint32_t)p0, (uint32_t)p1); }
static inline void game_object_reset(void *p0, void *p1, int p2, void *p3, int p4) { n_object_reset(AT(p0), AT(p1), (uint32_t)p2, AT(p3), (uint32_t)p4); }
static inline void game_object_set_frame(void *p0, void *p1) { n_object_set_frame(AT(p0), AT(p1)); }
static inline short game_hitbox_collide(void *p0, void *p1) { return (short)n_hitbox_collide(AT(p0), AT(p1)); }
static inline int game_sound_play(int p0) { return (int)e_sound_play((uint32_t)p0); }
#define object_despawn_off       game_object_despawn_off
#define spawn_in_view            game_spawn_in_view
#define palette_set_band         game_palette_set_band
#define object_reset             game_object_reset
#define object_set_frame         game_object_set_frame
#define hitbox_collide           game_hitbox_collide
#define sound_play               game_sound_play
