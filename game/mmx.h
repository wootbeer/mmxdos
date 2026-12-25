/* Mega Man X (DOS) in C: what every file of the game shares.
 *
 * The game's memory is one block, M, laid out as the original's: code at 0x10000, data at
 * 0x80000, so an address in decomp/symbols.txt is the same address here. While routines are
 * being converted, C and the original's assembly both work on it; the test rig (rig/) runs a
 * routine both ways from the same state and compares everything they leave behind.
 */
#ifndef MMX_H
#define MMX_H
#include <stdint.h>

extern uint8_t *M;

#ifdef PORT
#include "extras.h"
#define MENDS extra[X_MENDS]        /* the port's player wants the original's mistakes put right */
#else
#define MENDS 0
#endif

/* A routine of the original not yet in C: called through the rig (rig_asm), with dword
   arguments. ASM(addr, args...) or ASM0(addr); the result is the routine's eax. */
/* The original's routines the C calls (until they're C too) */
#define RAND            0x072981
#define SOUND_PLAY      0x0189C6
#define OBJECT_TAKE_SHOTS 0x01D12C
#define ANIM_RUN        0x015C04   /* (script, obj): a step of an animation script */
#define LAYER_RENDER    0x035F87   /* (obj, layer, flags): the map's collision for an object */
#define OBJECT_INIT_TABLE 0x08346A   /* each type's start routine */

extern uint32_t (*rig_asm)(uint32_t addr, uint32_t n, const uint32_t *args);
#define ASM(addr, ...) rig_asm((addr), sizeof((uint32_t[]){__VA_ARGS__}) / 4, \
                               (const uint32_t[]){__VA_ARGS__})
#define ASM0(addr) rig_asm((addr), 0, 0)

/* The game's stack pointer at the call (pointing at the return address): where a routine
   keeps what the original kept on its stack and passed to others by address, so the
   addresses are the original's. LOCALS(n) takes n bytes below it; the original's routines the
   C calls get their stack below that. FREE puts it back. */
extern uint32_t rig_stack;
#define LOCALS(n) (rig_stack -= (n))
#define FREE(n)   (rig_stack += (n))

#define U8(a)  (*(uint8_t  *)(M + (uint32_t)(a)))
#define I8(a)  (*(int8_t   *)(M + (uint32_t)(a)))
#define U16(a) (*(uint16_t *)(M + (uint32_t)(a)))
#define I16(a) (*(int16_t  *)(M + (uint32_t)(a)))
#define U32(a) (*(uint32_t *)(M + (uint32_t)(a)))
#define I32(a) (*(int32_t  *)(M + (uint32_t)(a)))

/* Objects: X, enemies, shots and items are all OBJ_SIZE-byte records (see decomp/symbols.txt). */
#define OBJECTS         0x29D418   /* the 32 objects */
#define OBJ_SIZE        0xBF
#define OBJ_TYPE        0x00
#define OBJ_START_Y     0x08    /* (some types) where it started */
#define OBJ_STATE       0x19    /* an object's own state bits */
#define OBJ_FLAGS       0x1B    /* 0x80 on screen, 0x40 in use */
#define OBJ_FRAME       0x1D    /* the frame's record */
#define OBJ_LEFT        0x21    /* the hitbox, in the stage's pixels */
#define OBJ_X           0x25
#define OBJ_RIGHT       0x29
#define OBJ_TOP         0x2D
#define OBJ_Y           0x31
#define OBJ_BOTTOM      0x35
#define OBJ_BOXES       0x39    /* six more boxes, left/right then top/bottom */
#define OBJ_FACING      0x7F    /* 0x80 facing left */
#define OBJ_SPEED_X     0x82
#define OBJ_SPEED_Y     0x86
#define OBJ_LAST_LEFT   0x8A    /* the hitbox and speed before this frame */
#define OBJ_LAST_TOP    0x8E
#define OBJ_LAST_RIGHT  0x92
#define OBJ_LAST_BOTTOM 0x96
#define OBJ_LAST_SPEED_X 0x9A
#define OBJ_LAST_SPEED_Y 0x9E
#define OBJ_STEP_X      0xAA    /* fractions: a pixel each time the sum carries */
#define OBJ_STEP_Y      0xAB
#define OBJ_FRAC_X      0xAC
#define OBJ_FRAC_Y      0xAD
#define OBJ_DIR_X       0xAF    /* -1, 0 or 1 */
#define OBJ_DIR_Y       0xB0

#define OBJ_SPAWN_X     0x04    /* where a spawn spot puts an object (see object_place) */
#define OBJ_SPAWN_Y     0x08
#define OBJ_SPAWN_FACING 0x0C
#define OBJ_ENERGY      0x15
#define OBJ_FLAGS2      0x1C    /* 4 riding a platform, 8 ridden */
#define OBJ_CHECK_RIGHT 0x69    /* a checkpoint's box, which X must be in */
#define OBJ_CHECK_LEFT  0x6D
#define OBJ_CHECK_BOTTOM 0x71
#define OBJ_CHECK_TOP   0x75
#define OBJ_DAMAGE      0x17
#define OBJ_HITS        0x15    /* (word) hits left */
#define OBJ_WEAPON      0x13    /* (word) a shot's weapon; weapon_damage's row */
#define OBJ_GIVE        0x79    /* (a pickup) units left to give */
#define OBJ_TIMER       0x7B
#define OBJ_STEPS       0x7D    /* how many moves the aimed path takes */
#define OBJ_AIM_X       0xA2    /* pixels a move, from object_aim_at */
#define OBJ_AIM_Y       0xA6
#define OBJ_ANIM_STEP   0xB1
#define OBJ_ANIM_RETURN 0xB5
#define OBJ_ANIM_TIME   0xB9

#define FACING_LEFT 0x80
#define IN_USE      0x40
#define ON_SCREEN   0x80
#define ANIM_STEP_SIZE 0x12     /* an animation script's step; its label is the word at +4 */

/* Data */
#define PLAYER          0x2AFE67
#define PLAYER_X        (PLAYER + OBJ_X)
#define PLAYER_ENERGY   0x2AFE7C
#define PLAYER_HIT_SIDE 0x2AFE80
#define PLAYER_STATUS   0x2AFE82
#define UPGRADES        0x2AF790   /* 4: the body armour, half damage */
#define GAME_FLAGS      0x29F1B8   /* 8: the camera is held */
#define CAMERA_X        0x29F214
#define CAMERA_Y        0x29F204
#define CAMERA_LAST_X   0x29F20C
#define CAMERA_LAST_Y   0x29F208
/* The port's Wide mode: how much further than the screen things are active, left and right, this
 * frame and at the one before. 0 as the original. */
extern int32_t view_left, view_right, view_was_left, view_was_right;
#define VIEW_SPOTS 512
extern uint8_t view_waiting[VIEW_SPOTS];
uint32_t view_appears(uint32_t spot, int now, int was, int wide_now, int wide_was);
int view_gives_way(uint32_t obj);
#define TYPE_SLOTS      0x083082
#define LAYERS          0x1D98A0   /* the three layer records, 0x28 bytes each */
#define LAYER_TABLE     0x1376AF
#define CURRENT_LAYER   0x1376BB
#define PALETTE         0x1D80E8
#define PALETTE_SETS    0x245110
#define PALETTE_DIRTY   0x2AF78C
#define SLOTS_NEXT      0x2B218C
#define SLOTS_MOST      0x082A90
#define HIT_FLAGS       0x092915
#define HIT_OVERLAP_X   0x0928FD
#define HIT_OVERLAP_Y   0x092901
#define ENEMIES         0x29F266   /* the enemies' table (objects) */
#define ENEMY_COUNT     0x29F00C
#define PLAYER_ENERGY_MAX 0x082AD8
#define HURT_TIME       0x2AFEE0   /* X's hurt timer (word), from 0x40 */
#define PLAYER_SPEED_LIMIT 0x082ADC
#define FRAME_PARITY    0x082ACB   /* bit 1 flips every frame */
#define BUSTER_X        0x2AFEB0   /* where X's shots start */
#define BUSTER_Y        0x2AFEB4
#define PLAYER_SHOTS    0x2AFAAC   /* X's three shots, objects */
#define WEAPON          0x29F19C   /* X's weapon */
#define STORES          0x29EC20   /* stores of energy, up to 0xE each (dwords) */
#define STORES_COUNT    0x29F1CC
#define ANIM_CMD        0x2AF792   /* what anim_run leaves: a command, 0x8000 more to come */
#define ANIM_PART       0x2AF796   /* the part (objects after this one) */
#define ANIM_FRAME      0x2AF798   /* a frame, from the set FRAME_SET_PTR points to */
#define ANIM_DX         0x2AF79A
#define FRAME_SET_PTR   0x29F1B0
#define ANIM_SCRIPTS    0x13D8B4   /* the scripted groups' scripts, from type 0x14 */
#define ANIM_SCRIPT_SIZE 0x1C2
#define PALETTE_TYPE    0x29EFD4   /* the type whose palette band is set */
#define TYPE_BANDS      0x082B9E   /* per type, two words: palette_set_band's arguments */
#define FRAME_SIZE      0x58
#define SHOT_SET    0x29F188     /* the stage's first frames for enemy shots */
#define EFFECT_SET      0x29F168    /* the stage's first effect frame, in FRAME_SIZE units */
#define PIECE_SET       0x29F198    /* the stage's first frame for thrown pieces */
#define EFFECT_FRAMES   0x28A1C8   /* the stage's frames (FRAME_SIZE each) */
#define METER_NOTED     0x2B0390   /* a meter past x 0xA0, for later: 1, x, y, units */
#define METER_X         0x2B0388
#define METER_Y         0x2B038C
#define METER_UNITS     0x2B0384
#define METER_CAP       0x288478   /* the meters' frames */
#define METER_UNIT      0x2884D0
#define SPRITE_SINGLE   0x248490   /* a sprite entry outside the lists */
#define SPRITE_SINGLE_SET 0x29F010
#define AIM_DIRECTIONS  0x082B1A   /* 16 moves (x, y dwords) at speed 2 */
#define RESTART_X       0x29F1E8   /* where X comes back after losing a life (a checkpoint) */
#define RESTART_Y       0x29F1EC
#define PUSH_X          0x29F240   /* how far a platform moved its rider */
#define PUSH_Y          0x29F244
#define PROBE_W         0x29F258   /* the map probe for layer_render: size and offsets */
#define PROBE_DX        0x29F230
#define PROBE_H         0x29F25C
#define PROBE_DY        0x29F234
#define MAP_RESULT      0x092916   /* a word: the block, or two attribute bytes */

/* A layer's record */
#define LAYER_BLOCKS    0x08    /* the map: a word per block */
#define LAYER_SIZE      0x0C    /* -> width (dword), ?, height (dword), in blocks */
#define LAYER_ROWS      0x10    /* -> the index of each row's first block */
#define LAYER_ATTR_A    0x1C    /* -> an attribute byte per block */
#define LAYER_ATTR_B    0x20

/* Converted routines, by address (the rig finds them through this list). */
#define ROUTINES(X) \
    X(0x0121E9, object_set_frame,   void,     (uint32_t obj, uint32_t frame)) \
    X(0x0227CA, object_save_box,    void,     (uint32_t obj)) \
    X(0x02254A, object_step,        void,     (uint32_t obj)) \
    X(0x04D568, object_face_player, void,     (uint32_t obj)) \
    X(0x03617B, hitbox_collide,     uint32_t, (uint32_t a, uint32_t b)) \
    X(0x02C96C, slot_alloc,         void,     (int32_t count, uint32_t first)) \
    X(0x012BB4, palette_set_band,   void,     (int32_t set, int32_t band)) \
    X(0x03622E, map_attr_at,        uint32_t, (int32_t x, int32_t y, int32_t layer)) \
    X(0x03636E, map_get_block,      uint32_t, (int32_t x, int32_t y, int32_t layer)) \
    X(0x036312, map_set_block,      void,     (int32_t x, int32_t y, int32_t layer, uint32_t block)) \
    X(0x011E89, copy_layer,         void,     (int32_t to, int32_t from)) \
    X(0x012B87, palette_set_color,  void,     (int32_t colour, uint32_t r, uint32_t g, uint32_t b)) \
    X(0x02266A, object_hurt_player, uint32_t, (uint32_t obj)) \
    X(0x0223B2, object_aim_at,      void,     (uint32_t obj, int32_t x, int32_t y, int32_t speed)) \
    X(0x0222CF, object_place,       void,     (uint32_t obj, uint32_t spot, uint32_t frame)) \
    X(0x0222FE, object_reset,       void,     (uint32_t obj, uint32_t spot, uint32_t type, uint32_t frame, uint32_t energy)) \
    X(0x022388, object_spawn_at,    void,     (uint32_t obj, uint32_t parent, int32_t dx, int32_t dy, uint32_t frame)) \
    X(0x02280E, spawn_in_view,      uint32_t, (uint32_t spot)) \
    X(0x0228A4, spawn_in_view_x,    uint32_t, (uint32_t spot, uint32_t again)) \
    X(0x022903, object_despawn_off, uint32_t, (uint32_t obj, uint32_t group)) \
    X(0x022992, object_despawn_off_x, uint32_t, (uint32_t obj, uint32_t group)) \
    X(0x015D92, anim_call,          void,     (uint32_t script, uint32_t obj, uint32_t label)) \
    X(0x015DD1, anim_goto,          void,     (uint32_t script, uint32_t obj, uint32_t label)) \
    X(0x02259E, object_step_back,   void,     (uint32_t obj)) \
    X(0x0225F0, object_next_x,      uint32_t, (uint32_t obj)) \
    X(0x02262D, object_next_y,      uint32_t, (uint32_t obj)) \
    X(0x0229FE, object_near_view,   uint32_t, (uint32_t obj)) \
    X(0x022B9B, checkpoint_touch,   void,     (uint32_t obj)) \
    X(0x022262, object_ride,        void,     (uint32_t platform, uint32_t rider)) \
    X(0x0226F5, object_hurt_player_box, uint32_t, (uint32_t obj)) \
    X(0x022ADF, object_aim_dir,     uint32_t, (uint32_t obj, int32_t x, int32_t y)) \
    X(0x01BA58, sprite_list_0,      uint32_t, (uint32_t x, uint32_t y, uint32_t obj, uint32_t frame)) \
    X(0x01BAB4, sprite_list_1,      uint32_t, (uint32_t x, uint32_t y, uint32_t obj, uint32_t frame)) \
    X(0x01BBB5, sprite_list_2,      uint32_t, (uint32_t x, uint32_t y, uint32_t obj, uint32_t frame)) \
    X(0x01BC11, sprite_list_3,      uint32_t, (uint32_t x, uint32_t y, uint32_t obj, uint32_t frame)) \
    X(0x01BB10, sprite_single,      uint32_t, (uint32_t x, uint32_t y, uint32_t obj, uint32_t frame)) \
    X(0x0217CB, drop_random_item,   void,     (uint32_t obj)) \
    X(0x0230B0, object_spawn,       void,     (uint32_t parent, uint32_t type)) \
    X(0x023197, object_draw,        void,     (uint32_t obj, uint32_t priority)) \
    X(0x01BC6D, sprite_list_4,      uint32_t, (uint32_t x, uint32_t y, uint32_t obj, uint32_t frame)) \
    X(0x01BCC9, meter_draw,         void,     (int32_t x, int32_t y, int32_t units, int32_t max, uint32_t frame)) \
    X(0x022BE5, energy_pickup_update, void,   (uint32_t obj)) \
    X(0x0192D1, player_hurt,        void,     (void)) \
    X(0x01D7C5, buster_shot_update, void,     (uint32_t obj)) \
    X(0x023226, object_00_explosion,     void,     (uint32_t obj)) \
    X(0x023337, object_02_debris_turning,     void,     (uint32_t obj)) \
    X(0x023401, object_03_debris_flickering,     void,     (uint32_t obj)) \
    X(0x023A47, object_05_crusher_dust,     void,     (uint32_t obj)) \
    X(0x023BAD, object_08_shot_stopped,     void,     (uint32_t obj)) \
    X(0x024101, object_0E_ride_armor_dust,     void,     (uint32_t obj)) \
    X(0x024166, object_0F_stun_field,     void,     (uint32_t obj)) \
    X(0x024263, object_10_gun_volt_shell,     void,     (uint32_t obj)) \
    X(0x024307, object_1D_gun_volt_flash,     void,     (uint32_t obj)) \
    X(0x024379, object_1E_gun_volt_trail,     void,     (uint32_t obj)) \
    X(0x0243EB, object_11_gun_volt_floor_shot,     void,     (uint32_t obj)) \
    X(0x0244F8, object_12_ground_spark_shot,     void,     (uint32_t obj)) \
    X(0x024597, object_13_turn_cannon_shot,     void,     (uint32_t obj)) \
    X(0x023548, object_2E_torpedo_trail,     void,     (uint32_t obj)) \
    X(0x023819, object_2F_buster_mark,     void,     (uint32_t obj)) \
    X(0x023D7D, item_update,        void,     (uint32_t obj)) \
    X(0x0248EF, object_15_tortoise_smoke,     void,     (uint32_t obj)) \
    X(0x024966, object_16_hotarion_trail,     void,     (uint32_t obj)) \
    X(0x0249DB, object_17_ray_bit_bolt,     void,     (uint32_t obj)) \
    X(0x024A86, object_18_batton_ring,     void,     (uint32_t obj)) \
    X(0x024AF9, object_19_snowball_mark,     void,     (uint32_t obj)) \
    X(0x024B51, object_1A_snowball_piece,     void,     (uint32_t obj)) \
    X(0x024BC3, object_1B_snow_shooter_shot,     void,     (uint32_t obj)) \
    X(0x024CB6, object_1C_snow_shooter_puff,     void,     (uint32_t obj)) \
    X(0x024D28, object_1F_grenade_explosion,     void,     (uint32_t obj)) \
    X(0x024DB7, object_20_metall_shot,     void,     (uint32_t obj)) \
    X(0x024EC8, object_21_gulpfer_burst_1,     void,     (uint32_t obj)) \
    X(0x024F3E, object_22_gulpfer_burst_2,     void,     (uint32_t obj)) \
    X(0x024FBE, object_23_capsule_drop,     void,     (uint32_t obj)) \
    X(0x025454, object_25_planty_seedling,     void,     (uint32_t obj)) \
    X(0x02558C, object_26_crag_man_rock,     void,     (uint32_t obj)) \
    X(0x02563B, object_27_crag_man_rock_thrown,     void,     (uint32_t obj)) \
    X(0x0256D7, object_28_debris_falling,     void,     (uint32_t obj)) \
    X(0x025722, object_29_wall_cannon_wave,     void,     (uint32_t obj)) \
    X(0x0257C9, object_2A_slide_cannon_shot,     void,     (uint32_t obj)) \
    X(0x025858, object_2B_ray_trap_ray,     void,     (uint32_t obj)) \
    X(0x025912, object_2C_ray_trap_ray_end,     void,     (uint32_t obj)) \
    X(0x0259EE, object_2D_cart_landing,     void,     (uint32_t obj)) \
    X(0x025C68, object_31_octopus_missile_puff,     void,     (uint32_t obj)) \
    X(0x025CCD, object_32_sea_attacker_missile,     void,     (uint32_t obj)) \
    X(0x0262A7, object_36_nothing,     void,     (uint32_t obj)) \
    X(0x0262AC, object_37_chameleon_ceiling_spike,     void,     (uint32_t obj)) \
    X(0x02630C, object_38_chameleon_dart,     void,     (uint32_t obj)) \
    X(0x02636C, object_39_scrap_robo_shot,     void,     (uint32_t obj)) \
    X(0x0263CC, object_3A_factory_fire_spark,     void,     (uint32_t obj)) \
    X(0x026429, object_3B_factory_fire_piece,     void,     (uint32_t obj)) \
    X(0x0264AE, object_3C_lava_steam,     void,     (uint32_t obj)) \
    X(0x026536, object_3D_armadillo_shot,     void,     (uint32_t obj)) \
    X(0x0265EE, object_3E_leaf,     void,     (uint32_t obj)) \
    X(0x026706, object_3F_oil_flame,     void,     (uint32_t obj)) \
    X(0x025FFA, object_34_penguin_ice_flying,     void,     (uint32_t obj)) \
    X(0x0261D0, object_35_penguin_breath,     void,     (uint32_t obj)) \
    X(0x025A65, object_30_octopus_missile,     void,     (uint32_t obj)) \
    X(0x025D5C, object_33_penguin_ice_bouncing,     void,     (uint32_t obj)) \
    X(0x024653, object_14_tortoise_grenade,     void,     (uint32_t obj)) \
    X(0x025026, object_24_capsule_drop_2,     void,     (uint32_t obj)) \
    X(0x0232A1, object_01_debris,     void,     (uint32_t obj)) \
    X(0x0234C2, object_04_smoke,     void,     (uint32_t obj)) \
    X(0x023ABF, object_06_missile_trail,     void,     (uint32_t obj)) \
    X(0x023B37, object_07_piece_landing,     void,     (uint32_t obj)) \
    X(0x022A56, map_copy_area,      void,     (int32_t sx, int32_t sy, int32_t w, int32_t h, int32_t dx, int32_t dy, int32_t layer))

/* The enemies in enemies.c: the port has those from match/enemies/ (port/engine/enemies/). */
#define ENEMY_ROUTINES(X) \
    X(0x04FB6F, enemy_0C_rotor, void,    (uint32_t obj)) \
    X(0x0592CB, scripted_group_update, void,  (uint32_t obj)) \
    X(0x04BD48, bomb_update,        void,     (uint32_t obj)) \
    X(0x05591D, enemy_04_shot,    void,     (uint32_t obj)) \
    X(0x04F742, enemy_0A_falling_piece,    void,     (uint32_t obj)) \
    X(0x04F62E, enemy_09_missile,    void,     (uint32_t obj)) \
    X(0x057EC0, enemy_00_spiky,    void,     (uint32_t obj)) \
    X(0x04F7CE, enemy_0B_falling_block,    void,     (uint32_t obj)) \
    X(0x04B99A, enemy_0F_bomb_been,    void,     (uint32_t obj)) \
    X(0x0536D3, enemy_12_ball_de_voux,    void,     (uint32_t obj)) \
    X(0x058E4F, enemy_06_crusher,    void,     (uint32_t obj)) \
    X(0x053AE9, enemy_0E_jamminger,    void,     (uint32_t obj)) \
    X(0x05504C, enemy_02_car,    void,     (uint32_t obj)) \
    X(0x05310F, enemy_11_ball_alone,    void,     (uint32_t obj)) \
    X(0x0587D9, enemy_05_crane,    void,     (uint32_t obj)) \
    X(0x05271A, enemy_13_battleship,    void,     (uint32_t obj)) \
    X(0x04EB07, enemy_07_bee_blader,    void,     (uint32_t obj)) \
    X(0x04BF13, enemy_1A_gun_volt,    void,     (uint32_t obj)) \
    X(0x054748, enemy_01_gun_car,    void,     (uint32_t obj)) \
    X(0x05AEF8, enemy_0D_breaking_floor,    void,     (uint32_t obj))

#define DECLARE(addr, name, ret, args) ret name args;
ROUTINES(DECLARE)
#ifndef PORT
ENEMY_ROUTINES(DECLARE)
#endif
#undef DECLARE

/* The stage's frames: a set's first frame (a variable, in FRAME_SIZE units) + first. */
static inline uint32_t stage_frames(uint32_t set, int32_t first)
{
    return EFFECT_FRAMES + (I32(set) + first) * FRAME_SIZE;
}

#endif
