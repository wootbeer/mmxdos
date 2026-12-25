/* Made by tools/port_enemies.py: where what sub_tank.c uses is in the game. */
#define bit_masks                IN_GAME(bit_masks, 0x083AD6)
#define stage_frames             IN_GAME(stage_frames, 0x28A1C8)
#define stores                   IN_GAME(stores, 0x29EC20)
#define scratch                  IN_GAME(scratch, 0x29EFD4)
#define etank_set                IN_GAME(etank_set, 0x29F120)
#define weapon                   IN_GAME(weapon, 0x29F19C)
#define stores_count             IN_GAME(stores_count, 0x29F1CC)
#define tanks_got                IN_GAME(tanks_got, 0x29F1D0)
#define stage                    IN_GAME(stage, 0x29F1F4)
#define player_shots             IN_GAME(player_shots, 0x2AFAAC)
#define player                   IN_GAME(player, 0x2AFE67)

static inline short game_object_despawn_off(void *p0, void *p1) { return (short)n_object_despawn_off(AT(p0), AT(p1)); }
static inline short game_spawn_in_view(void *p0) { return (short)n_spawn_in_view(AT(p0)); }
static inline void game_object_reset(void *p0, void *p1, int p2, void *p3, int p4) { n_object_reset(AT(p0), AT(p1), (uint32_t)p2, AT(p3), (uint32_t)p4); }
static inline void game_object_set_frame(void *p0, void *p1) { n_object_set_frame(AT(p0), AT(p1)); }
static inline short game_hitbox_collide(void *p0, void *p1) { return (short)n_hitbox_collide(AT(p0), AT(p1)); }
static inline int game_sound_play(int p0) { return (int)e_sound_play((uint32_t)p0); }
#define object_despawn_off       game_object_despawn_off
#define spawn_in_view            game_spawn_in_view
#define object_reset             game_object_reset
#define object_set_frame         game_object_set_frame
#define hitbox_collide           game_hitbox_collide
#define sound_play               game_sound_play
