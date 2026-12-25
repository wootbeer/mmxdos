/* Made by tools/port_enemies.py: where what flamer.c uses is in the game. */
#define type_bands               IN_GAME(type_bands, 0x082B9E)
#define type_slots               IN_GAME(type_slots, 0x083082)
#define flamer_script            IN_GAME(flamer_script, 0x13AF6E)
#define stage_frames             IN_GAME(stage_frames, 0x28A1C8)
#define scratch                  IN_GAME(scratch, 0x29EFD4)
#define burner_set               IN_GAME(burner_set, 0x29F0B4)
#define anim_cmd                 IN_GAME(anim_cmd, 0x2AF792)
#define player                   IN_GAME(player, 0x2AFE67)

static inline void game_palette_set_band(int p0, int p1, int p2) { n_palette_set_band((uint32_t)p0, (uint32_t)p1); }
static inline void game_object_set_frame(void *p0, void *p1) { n_object_set_frame(AT(p0), AT(p1)); }
static inline short game_object_hurt_player(void *p0) { return (short)n_object_hurt_player(AT(p0)); }
static inline void game_anim_run(void *p0, void *p1) { e_anim_run(AT(p0), AT(p1)); }
static inline void game_object_spawn(void *p0, int p1) { n_object_spawn(AT(p0), (uint32_t)p1); }
#define palette_set_band         game_palette_set_band
#define object_set_frame         game_object_set_frame
#define object_hurt_player       game_object_hurt_player
#define anim_run                 game_anim_run
#define object_spawn             game_object_spawn
