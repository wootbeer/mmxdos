/* Made by tools/port_enemies.py: where what mine_cart.c uses is in the game. */
#define sound_effects_on         IN_GAME(sound_effects_on, 0x082ABC)
#define player_speed_limit       IN_GAME(player_speed_limit, 0x082ADC)
#define shake                    IN_GAME(shake, 0x082AE6)
#define type_bands               IN_GAME(type_bands, 0x082B9E)
#define cart_rolling             IN_GAME(cart_rolling, 0x13ACB8)
#define cart_sample              IN_GAME(cart_sample, 0x13ACBA)
#define stage_frames             IN_GAME(stage_frames, 0x28A1C8)
#define scratch                  IN_GAME(scratch, 0x29EFD4)
#define enemy_count              IN_GAME(enemy_count, 0x29F00C)
#define wisp_set                 IN_GAME(wisp_set, 0x29F0E4)
#define weapon                   IN_GAME(weapon, 0x29F19C)
#define probe_dy                 IN_GAME(probe_dy, 0x29F234)
#define push_x                   IN_GAME(push_x, 0x29F240)
#define push_y                   IN_GAME(push_y, 0x29F244)
#define probe_w                  IN_GAME(probe_w, 0x29F258)
#define probe_h                  IN_GAME(probe_h, 0x29F25C)
#define enemies                  IN_GAME(enemies, 0x29F266)
#define land_hit                 IN_GAME(land_hit, 0x2AF794)
#define screen_lit               IN_GAME(screen_lit, 0x2AF7A4)
#define player_shots             IN_GAME(player_shots, 0x2AFAAC)
#define player_shot_flags        IN_GAME(player_shot_flags, 0x2AFAC7)
#define player                   IN_GAME(player, 0x2AFE67)

#define AT_cart_sound_next       0x0496CB

static inline void game_sound_replay(int p0, int p1, void *p2) { e_sound_replay((uint32_t)p0, (uint32_t)p1, AT(p2)); }
static inline short game_object_despawn_off_x(void *p0, void *p1) { return (short)n_object_despawn_off_x(AT(p0), AT(p1)); }
static inline short game_spawn_in_view_x(void *p0, short p1) { return (short)n_spawn_in_view_x(AT(p0), (uint32_t)p1); }
static inline void game_palette_set_band(int p0, int p1, int p2) { n_palette_set_band((uint32_t)p0, (uint32_t)p1); }
static inline void game_object_reset(void *p0, void *p1, int p2, void *p3, int p4) { n_object_reset(AT(p0), AT(p1), (uint32_t)p2, AT(p3), (uint32_t)p4); }
static inline void game_object_spawn_at(void *p0, void *p1, int p2, int p3, void *p4) { n_object_spawn_at(AT(p0), AT(p1), (uint32_t)p2, (uint32_t)p3, AT(p4)); }
static inline void game_object_save_box(void *p0) { n_object_save_box(AT(p0)); }
static inline unsigned short game_layer_render(void *p0, int p1, int p2) { return (unsigned short)CALL(0x035F87, AT(p0), (uint32_t)p1, (uint32_t)p2); }
static inline void game_object_set_frame(void *p0, void *p1) { n_object_set_frame(AT(p0), AT(p1)); }
static inline void game_object_spawn(void *p0, int p1) { n_object_spawn(AT(p0), (uint32_t)p1); }
static inline short game_hitbox_collide(void *p0, void *p1) { return (short)n_hitbox_collide(AT(p0), AT(p1)); }
static inline short game_object_hurt_player(void *p0) { return (short)n_object_hurt_player(AT(p0)); }
static inline int game_sound_play_then(int p0, void *p1) { return (int)e_sound_play_then((uint32_t)p0, AT(p1)); }
#define sound_replay             game_sound_replay
#define object_despawn_off_x     game_object_despawn_off_x
#define spawn_in_view_x          game_spawn_in_view_x
#define palette_set_band         game_palette_set_band
#define object_reset             game_object_reset
#define object_spawn_at          game_object_spawn_at
#define object_save_box          game_object_save_box
#define layer_render             game_layer_render
#define object_set_frame         game_object_set_frame
#define object_spawn             game_object_spawn
#define hitbox_collide           game_hitbox_collide
#define object_hurt_player       game_object_hurt_player
#define sound_play_then          game_sound_play_then
