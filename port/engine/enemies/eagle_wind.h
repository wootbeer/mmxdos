/* Made by tools/port_enemies.py: where what eagle_wind.c uses is in the game. */
#define frame_parity             IN_GAME(frame_parity, 0x082ACB)
#define stage_frames             IN_GAME(stage_frames, 0x28A1C8)
#define egg_set                  IN_GAME(egg_set, 0x29F064)
#define camera_y                 IN_GAME(camera_y, 0x29F204)
#define camera_x                 IN_GAME(camera_x, 0x29F214)
#define spawner                  IN_GAME(spawner, 0x2AF92E)
#define player                   IN_GAME(player, 0x2AFE67)

static inline int game_sound_play(int p0) { return (int)e_sound_play((uint32_t)p0); }
static inline void game_object_set_frame(void *p0, void *p1) { n_object_set_frame(AT(p0), AT(p1)); }
static inline short game_sprite_list_2(int p0, int p1, void *p2, void *p3) { return (short)n_sprite_list_2((uint32_t)p0, (uint32_t)p1, AT(p2), AT(p3)); }
#define sound_play               game_sound_play
#define object_set_frame         game_object_set_frame
#define sprite_list_2            game_sprite_list_2
