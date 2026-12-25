/* Made by tools/port_enemies.py: where what pickaxe.c uses is in the game. */
#define pickaxe_script           IN_GAME(pickaxe_script, 0x139EEC)
#define stage_frames             IN_GAME(stage_frames, 0x28A1C8)
#define mineman_set              IN_GAME(mineman_set, 0x29F0DC)
#define probe_dx                 IN_GAME(probe_dx, 0x29F230)
#define probe_dy                 IN_GAME(probe_dy, 0x29F234)
#define probe_w                  IN_GAME(probe_w, 0x29F258)
#define probe_h                  IN_GAME(probe_h, 0x29F25C)
#define anim_cmd                 IN_GAME(anim_cmd, 0x2AF792)
#define player                   IN_GAME(player, 0x2AFE67)

static inline short game_object_despawn_off(void *p0, void *p1) { return (short)n_object_despawn_off(AT(p0), AT(p1)); }
static inline void game_object_set_frame(void *p0, void *p1) { n_object_set_frame(AT(p0), AT(p1)); }
static inline void game_anim_run(void *p0, void *p1) { e_anim_run(AT(p0), AT(p1)); }
static inline short game_object_hurt_player(void *p0) { return (short)n_object_hurt_player(AT(p0)); }
#define object_despawn_off       game_object_despawn_off
#define object_set_frame         game_object_set_frame
#define anim_run                 game_anim_run
#define object_hurt_player       game_object_hurt_player
