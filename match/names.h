/* The numbers the C has names for. The original's source had its own, long gone: these come from
 * what the code does with each, from the manual (the Mavericks, the weapons) and from the game's
 * own files. Included by mmx.h. */
#ifndef NAMES_H
#define NAMES_H

/* a 16-bit word's bits but for f: some masks are written so, and compile so */
#define NOT16(f) (0xFFFF & ~(f))

/* the keys, as last read: held, but for the last two, which are set as a key goes down and cleared
 * when it is acted on */
#define K_RIGHT                    0x1
#define K_LEFT                     0x2
#define K_DOWN                     0x4
#define K_UP                       0x8
#define K_JUMP_HELD                0x10
#define K_FIRE_HELD                0x20
#define K_JUMP                     0x40
#define K_FIRE                     0x80

/* the second set, keys2_held */
#define K2_HADOUKEN                0x8  /* the light capsule has him fire it */
#define K2_WEAPON_HELD             0x10
#define K2_STATUS_HELD             0x20
#define K2_WEAPON                  0x40
#define K2_STATUS                  0x80

/* dash_taps: a direction pressed twice, or its key */
#define DASH_RIGHT                 0x10
#define DASH_LEFT                  0x20
#define DASH_KEY                   0xC0

/* struct object's flags, for what sets or tests several (FLAGS) */
#define F_SOLID                    0x1  /* X stands on it and is held by its sides (enemy_touch has how) */
#define F_SHOOTABLE                0x2  /* X's shots hit it */
#define F_DRAWN                    0x8  /* into the sprite lists */
#define F_SPENT                    0x10 /* a shot that has struck, a boss beaten: what follows has started */
#define F_HURT                     0x20 /* just hit: flashing, and nothing more hurts it */
#define F_IN_USE                   0x40 /* its routine runs */
#define F_ON_SCREEN                0x80 /* it has started */
#define F_SHIELDED                 0x100 /* X inside the Rolling Shield; an enemy Zero's shot can't hurt */
#define F_PUSHED                   0x200 /* X against its side; hit by Zero's shot */
#define F_LANDED                   0x400 /* X stands on something */
#define F_RIDDEN                   0x800 /* something stands on it */
#define F_LIST_3                   0x1000 /* drawn over the second layer */
#define F_ONCE_SEEN                0x2000 /* no longer drawn once off the screen */
#define F_LIST_2                   0x4000 /* drawn in front */
#define F_LIST_0                   0x8000 /* drawn behind the map */

/* player.status: what X is doing */
#define X_JUMPING                  0xF  /* the frames of a jump with its key held, before AIR */
#define X_AIR                      0x10
#define X_OFF_GROUND               0x1F /* the two */
#define X_DASHING                  0x20
#define X_CHARGING                 0x40
#define X_CHARGED                  0x80
#define X_CHARGE                   0xC0 /* the two; both set: full */
#define X_SLIDING                  0x100 /* down a wall */
#define X_LADDER                   0x200
#define X_GETTING_ON               0x400 /* a ladder; with GETTING_OFF: from its top */
#define X_GETTING_OFF              0x800
#define X_CLIMBING                 0xE00 /* the three */
#define X_STANDING                 0x1000
#define X_LANDING                  0x2000
#define X_DASH_ENDS                0x4000

/* player.state: what is done to him */
#define X_LET_GO                   0x1  /* Vile's hold on him ends */
#define X_CUE                      0x2  /* his script tells the scene's to go on */
#define X_HELD                     0x8  /* he doesn't move by himself (a door, a scene, the Sky Claw) */
#define X_GRABBED                  0x10 /* by an enemy: he loses energy */
#define X_PULLED                   0x20 /* by wind or water, till the next frame */
#define X_LIFTED                   0x40 /* by a whirlpool; he can jump from it */
#define X_HURT_LEFT                0x80 /* which side he was hurt from */

/* player.type: X's routine (player_types) */
#define XT_BEAM_IN                 0
#define XT_BEAM_IN_2               1
#define XT_BEAM_LAND               2
#define XT_PLAY                    3
#define XT_STAND                   4
#define XT_DROP                    5
#define XT_POSE                    6
#define XT_TALK                    7
#define XT_DIE                     8
#define XT_BEAM_OUT                9
#define XT_BEAM_OUT_WALK           10
#define XT_GONE                    11
#define XT_UPGRADE                 12
#define XT_SHOW                    13
#define XT_WIN                     14
#define XT_WIN_WALK                15
#define XT_FROZEN                  16
#define XT_FROZEN_2                17
#define XT_SCENE                   18
#define XT_DOOR                    19
#define XT_SCRIPTED                20
#define XT_TRAPPED                 21
#define XT_STUNNED                 22

/* layer_render's answer: what of the map an object met */
#define MET_BREAKABLE              0x1  /* going up: only blocks that break, by X with the helmet */
#define MET_SPIKES                 0x2
#define MET_FLOOR                  0x4
#define MET_LEFT                   0x8
#define MET_RIGHT                  0x10
#define MET_SIDE                   0x18
#define MET_CEILING                0x20
#define MET_SLOPE_LEFT             0x40 /* its slope goes the other way: the block is mirrored */
#define MET_SLOPE_KIND             0x380 /* which of the seven slopes it stands on */
#define MET_PIT                    0x400

/* hitbox_collide's answer */
#define TOUCH                      0x2
#define TOUCH_LEFT                 0x80 /* from the left */

/* game_flags */
#define G_LAYER2_OWN               0x1  /* the second layer has a place of its own (the battleship) */
#define G_HALFWAY                  0x2  /* start at the restart point */
#define G_AT_BOSS                  0x4  /* the boss's part of the stage is loaded */
#define G_HELD                     0x8  /* a door: nothing is spawned or removed, no charging */
#define G_SEEN                     0x10 /* a light or a sensor's beam: the dark part is lit, traps go off */
#define G_WON                      0x20 /* a Maverick is beaten: its weapon is next */
#define G_CAMERA_JUMPS             0x8000 /* the first frame: it doesn't have to move there */

/* X's weapons, by the manual's names */
#define BUSTER                     0
#define HOMING_TORPEDO             1
#define CHAMELEON_STING            2
#define ROLLING_SHIELD             3
#define FIRE_WAVE                  4
#define STORM_TORNADO              5
#define ELECTRIC_SPARK             6
#define BOOMERANG_CUTTER           7
#define SHOTGUN_ICE                8

/* the stages; stages_done has a bit for each, and four more */
#define STAGE_INTRO                0
#define STAGE_LAUNCH_OCTOPUS       1
#define STAGE_CHILL_PENGUIN        2
#define STAGE_ARMORED_ARMADILLO    3
#define STAGE_FLAME_MAMMOTH        4
#define STAGE_STORM_EAGLE          5
#define STAGE_BOOMER_KUWANGER      6
#define STAGE_SPARK_MANDRILL       7
#define STAGE_STING_CHAMELEON      8
#define STAGE_SIGMA_1              9
#define STAGE_SIGMA_2              10
#define STAGE_SIGMA_3              11
#define STAGE_SIGMA_4              12
#define DONE(stage)                (1 << (stage))
#define DONE_ZERO_LEAVES           0x2000 /* in Sigma 1: Zero has gone ahead */
#define DONE_VILE_RUNS             0x4000 /* Vile was met: the fight starts at once */
#define DONE_ZERO_DIES             0x8000 /* Vile is beaten */
#define DONE_EAGLE_AGAIN           0x10000 /* Storm Eagle is beaten in Sigma 2 */

#ifndef NAMES_FEW                       /* airship.c's: the compiler's choice of registers changes with
                                         * how much it has read, and these are too much for a match */

/* sound effects (sound_play). Those from 0x30 on are the stage's own, and a few screens load
 * others under the same numbers. */
#define SND_X_SHOT                 0x1
#define SND_X_SHOT_1               0x2
#define SND_X_SHOT_2               0x3
#define SND_X_SHOT_3               0x4
#define SND_TORPEDO                0x5
#define SND_SHIELD                 0x6
#define SND_SHIELD_ON              0x7
#define SND_SHIELD_HUM             0x8
#define SND_FIRE_WAVE              0x9
#define SND_TORNADO                0xA
#define SND_CUTTER                 0xB
#define SND_SPARK                  0xC
#define SND_STING                  0xD
#define SND_DIALOG                 0xE
#define SND_CHOSEN                 0xF
#define SND_LETTER                 0x10
#define SND_CURSOR                 0x11
#define SND_REFUSED                0x12
#define SND_OPENING_2              0x13
#define SND_CHARGE                 0x14
#define SND_CHARGE_HUM             0x15
#define SND_JUMP                   0x16
#define SND_LAND                   0x17
#define SND_DASH                   0x18
#define SND_X_HURT                 0x19
#define SND_SPLASH                 0x1A
#define SND_X_DIES                 0x1B
#define SND_BEAM_IN                0x1C
#define SND_BEAM_OUT               0x1D
#define SND_ENERGY                 0x1E
#define SND_TANK_FILLS             0x1F
#define SND_TANK_FULL              0x20
#define SND_EXTRA_LIFE             0x21
#define SND_TANK_FOUND             0x22
#define SND_CHANGED                0x23
#define SND_HIT                    0x24
#define SND_HIT_BOSS               0x25
#define SND_EXPLOSION              0x26
#define SND_BREAK                  0x27
#define SND_THUD                   0x28
#define SND_HADOUKEN               0x29
#define SND_ROCKET                 0x30
#define SND_FLOOR_SHOT             0x31
#define SND_CREAK                  0x32
#define SND_PIECE_FALLS            0x33
#define SND_CRASH                  0x34
#define SND_FLOOR_BREAKS           0x35
#define SND_SHIP_ENGINE            0x36
#define SND_ARMOR_JUMP             0x38
#define SND_ARMOR_STEP_1           0x39
#define SND_ARMOR_STEP_2           0x3A
#define SND_ARMOR_DASH             0x3B
#define SND_ARMOR_PUNCH            0x3C
#define SND_DOOR_OPENS             0x3D
#define SND_DOOR_SHUTS             0x3E
#define SND_UPGRADE                0x3F
#define SND_CAPSULE_BEAM           0x40
#define SND_GRENADE_BOUNCE         0x41
#define SND_SUB_BLAST              0x42
#define SND_ANGLERGE_WALL          0x43
#define SND_SUCTION                0x44
#define SND_WHIRLPOOL              0x45
#define SND_CRUIZILER_HIT          0x46
#define SND_CRUIZILER_BREAKS       0x47
#define SND_UTUBOROS_WATER         0x48
#define SND_UTUBOROS_HURT          0x49
#define SND_MISSILE                0x4A
#define SND_OCTOPUS_LETS_GO        0x4B
#define SND_ENEMY_SHOT             0x4C
#define SND_AXE                    0x4D
#define SND_SNOWBALL_BREAKS        0x4E
#define SND_PENGUIN_JUMP           0x4F
#define SND_PENGUIN_WIND           0x50
#define SND_PENGUIN_BURNS          0x51
#define SND_CART                   0x52
#define SND_BAT_WINGS              0x53
#define SND_ROCKY_DIGS             0x54
#define SND_ARMADILLO_SHOT         0x55
#define SND_HEAVY_LANDING          0x56
#define SND_ROLLING                0x57
#define SND_PRESS                  0x58
#define SND_SCRAP_BREAKS           0x59
#define SND_RAY                    0x5A
#define SND_FIRE_JET               0x5B
#define SND_OIL                    0x5C
#define SND_FLAME                  0x5D
#define SND_BURNING                0x5E
#define SND_BOSS_LANDS             0x5F
#define SND_MAMMOTH_ROAR           0x60
#define SND_EAGLE_WINGS            0x61
#define SND_EAGLE_WIND             0x62
#define SND_ELEVATOR               0x64
#define SND_ELEVATOR_HUM           0x65
#define SND_ELEVATOR_STOPS         0x66
#define SND_KUWANGER_STEP          0x67
#define SND_KUWANGER_DASH          0x68
#define SND_KUWANGER_THROW         0x69
#define SND_BOOMERANG              0x6A
#define SND_SLIMER_FOAM            0x6B
#define SND_LIGHTNING              0x6C
#define SND_SLIMER_DIES            0x6D
#define SND_MANDRILL_SPARK         0x6F
#define SND_MANDRILL_PUNCH         0x70
#define SND_ROCKS                  0x71
#define SND_CAPSULE_RISES          0x72
#define SND_BIG_EXPLOSION          0x73
#define SND_D_REX_ENGINE           0x74
#define SND_SIGMA_CLOAK            0x75
#define SND_SABER                  0x76

/* what object_spawn makes (object_init_table) */
#define OBJ_EXPLOSION              0x0  /* an explosion */
#define OBJ_DEBRIS                 0x1  /* thrown debris, in its spawner's frame */
#define OBJ_DEBRIS_TURNING         0x2
#define OBJ_DEBRIS_FLICKERING      0x3
#define OBJ_SMOKE                  0x4  /* smoke, dust, X's dash and slide */
#define OBJ_CRUSHER_DUST           0x5
#define OBJ_MISSILE_TRAIL          0x6  /* the Bee Blader's missile's */
#define OBJ_PIECE_LANDING          0x7  /* the Bee Blader's falling piece lands */
#define OBJ_SHOT_STOPPED           0x8  /* a shot of X's hits what it can't hurt */
#define OBJ_LIFE_ENERGY_SMALL      0x9  /* what enemies drop: 2 units of X's energy */
#define OBJ_LIFE_ENERGY_BIG        0xA  /* 6 units */
#define OBJ_WEAPON_ENERGY_SMALL    0xB  /* 2 units of the weapon's */
#define OBJ_WEAPON_ENERGY_BIG      0xC  /* 6 units */
#define OBJ_EXTRA_LIFE             0xD
#define OBJ_RIDE_ARMOR_DUST        0xE
#define OBJ_STUN_FIELD             0xF  /* round X, while Vile's shot holds him */
#define OBJ_GUN_VOLT_SHELL         0x10
#define OBJ_GUN_VOLT_FLOOR_SHOT    0x11
#define OBJ_GROUND_SPARK_SHOT      0x12
#define OBJ_TURN_CANNON_SHOT       0x13
#define OBJ_TORTOISE_GRENADE       0x14
#define OBJ_TORTOISE_SMOKE         0x15
#define OBJ_HOTARION_TRAIL         0x16
#define OBJ_RAY_BIT_BOLT           0x17
#define OBJ_BATTON_RING            0x18
#define OBJ_SNOWBALL_MARK          0x19
#define OBJ_SNOWBALL_PIECE         0x1A
#define OBJ_SNOW_SHOOTER_SHOT      0x1B
#define OBJ_SNOW_SHOOTER_PUFF      0x1C
#define OBJ_GUN_VOLT_FLASH         0x1D
#define OBJ_GUN_VOLT_TRAIL         0x1E
#define OBJ_GRENADE_EXPLOSION      0x1F /* one that hurts X */
#define OBJ_METALL_SHOT            0x20
#define OBJ_GULPFER_BURST_1        0x21
#define OBJ_GULPFER_BURST_2        0x22
#define OBJ_CAPSULE_DROP           0x23
#define OBJ_CAPSULE_DROP_2         0x24
#define OBJ_PLANTY_SEEDLING        0x25 /* thrown by the Planty, it sways down */
#define OBJ_CRAG_MAN_ROCK          0x26
#define OBJ_CRAG_MAN_ROCK_THROWN   0x27
#define OBJ_DEBRIS_FALLING         0x28
#define OBJ_WALL_CANNON_WAVE       0x29
#define OBJ_SLIDE_CANNON_SHOT      0x2A
#define OBJ_RAY_TRAP_RAY           0x2B
#define OBJ_RAY_TRAP_RAY_END       0x2C
#define OBJ_CART_LANDING           0x2D
#define OBJ_TORPEDO_TRAIL          0x2E /* and X's breath in the cold */
#define OBJ_BUSTER_MARK            0x2F
#define OBJ_OCTOPUS_MISSILE        0x30
#define OBJ_OCTOPUS_MISSILE_PUFF   0x31
#define OBJ_SEA_ATTACKER_MISSILE   0x32
#define OBJ_PENGUIN_ICE_BOUNCING   0x33
#define OBJ_PENGUIN_ICE_FLYING     0x34
#define OBJ_PENGUIN_BREATH         0x35 /* freezes X */
#define OBJ_NOTHING                0x36
#define OBJ_CHAMELEON_CEILING_SPIKE 0x37
#define OBJ_CHAMELEON_DART         0x38
#define OBJ_SCRAP_ROBO_SHOT        0x39
#define OBJ_FACTORY_FIRE_SPARK     0x3A
#define OBJ_FACTORY_FIRE_PIECE     0x3B
#define OBJ_LAVA_STEAM             0x3C
#define OBJ_ARMADILLO_SHOT         0x3D
#define OBJ_LEAF                   0x3E
#define OBJ_OIL_FLAME              0x3F
#define OBJ_MAMMOTH_FLAME          0x40
#define OBJ_MAMMOTH_OIL            0x41
#define OBJ_CRUIZILER_BOMB         0x42
#define OBJ_ANGLERGE_SUCTION       0x43
#define OBJ_AMENHOPPER_MINE        0x44
#define OBJ_FIRE_WAVE_END          0x45 /* a flame of X's going out */
#define OBJ_SHOTGUN_ICE_MIST       0x46
#define OBJ_ICE_SLED_CHIP          0x47
#define OBJ_ICE_SLED_CHIP_2        0x48
#define OBJ_CHARGED_SHOT_STOPPED   0x49
#define OBJ_CHARGE_2_MARK          0x4A
#define OBJ_CHARGE_3_MARK          0x4B
#define OBJ_SPLASH                 0x4C
#define OBJ_BUBBLE                 0x4D
#define OBJ_SEA_ATTACKER_BUBBLE    0x4E
#define OBJ_CAPSULE_LIGHT          0x4F /* over X, as he gets a part of the armour */
#define OBJ_CAPSULE_LIGHT_END      0x50
#define OBJ_CAPSULE_BEAM           0x51
#define OBJ_X_SPARKLE              0x52
#define OBJ_CANNON_DISC            0x53
#define OBJ_AIRSHIP_BLAST          0x54
#define OBJ_GUN_VOLT_WALL          0x55
#define OBJ_GLASS_BREAKING         0x56
#define OBJ_EAGLE_EGG              0x57
#define OBJ_EAGLE_CHICK            0x58
#define OBJ_SLIMER_FLASH           0x59
#define OBJ_SLIMER_FOAM            0x5A
#define OBJ_SLIMER_SPLASH          0x5B
#define OBJ_SLIMER_DROP            0x5C
#define OBJ_SLIMER_FOAM_TRAP       0x5D /* holds X */
#define OBJ_VILE_FIELD_PIECE               0x5E
#define OBJ_VILE_STUN_SHOT         0x5F
#define OBJ_VILE_BOMB              0x60
#define OBJ_VILE_FLOOR_FIRE        0x61
#define OBJ_BOSPIDER_CRAWLER       0x62
#define OBJ_RANGDA_SHOT            0x63
#define OBJ_GULPFER_BUBBLE         0x64
#define OBJ_GULPFER_SUCTION        0x65
#define OBJ_D_REX_VENT             0x66
#define OBJ_D_REX_VENT_2           0x67
#define OBJ_VELGUARDER_FLAME       0x68 /* rising */
#define OBJ_VELGUARDER_FLAME_2     0x69 /* falling */
#define OBJ_SIGMA_SHOT             0x6A
#define OBJ_WOLF_HAND_BEAM_UP      0x6B /* from Wolf Sigma's hands */
#define OBJ_WOLF_HAND_BEAM_DOWN    0x6C
#define OBJ_WOLF_SIGMA_FLAME       0x6D /* from his mouth */
#define OBJ_WOLF_SIGMA_SHOT        0x6E
/* The screens have sounds of their own, loaded in the places of a stage's. */
#define SND_SELECT_PAGE            0x30 /* the stage select's */
#define SND_SELECT_CHOSEN          0x31
#define SND_SELECT_BOSS            0x32
#define SND_OPENING_STARTS         0x30 /* the opening's */
#define SND_OPENING_KEY_1          0x31 /* a letter typed */
#define SND_OPENING_KEY_2          0x32
#define SND_OPENING_KEY_3          0x33
#define SND_OPENING_KEY_4          0x34
#define SND_OPENING_X_LIT          0x36
#define SND_OPENING_X_TURNS        0x37
#define SND_OPENING_TEXT           0x38
#define SND_OPENING_X_STOPS        0x39
#define SND_TITLE                  0x73

/* Dr. Light's upgrades (upgrades, a bit each) */
#define U_HELMET                   0x1
#define U_LEGS                     0x2
#define U_BODY                     0x4
#define U_ARMS                     0x8
#define U_ALL                      0xF
#define U_HADOUKEN                 0x10

/* facing: the way a thing looks */
#define RIGHT                      0
#define LEFT                       0x80

/* a joystick port's buttons, 0 while down */
#define PAD_1                      0x10
#define PAD_2                      0x20
#define PAD_3                      0x40
#define PAD_4                      0x80

/* X's sprite frames (x_frames[]): how many there are, where it is not one. The other numbers are
 * these and so many on. */
#define XF_STAND                   0
#define XF_EYES_HALF               1
#define XF_EYES_SHUT               2
#define XF_STEP                    3    /* starting to walk */
#define XF_PANT_1                  4    /* his energy low */
#define XF_PANT_2                  5
#define XF_STAND_SHOOT             6
#define XF_STAND_SHOOT_2           7
#define XF_RUN                     8    /* 10 frames */
#define XF_RUN_SHOOT               18   /* 10 */
#define XF_JUMP                    28   /* 3, by his speed */
#define XF_TOP                     31   /* of a jump */
#define XF_FALL                    32
#define XF_LAND                    33   /* 2 */
#define XF_JUMP_SHOOT              35   /* 3 */
#define XF_TOP_SHOOT               38
#define XF_FALL_SHOOT              39
#define XF_LAND_SHOOT              40   /* 2 */
#define XF_SLIDE                   42   /* 3, down a wall */
#define XF_SLIDE_SHOOT             45   /* 3 */
#define XF_KICK                    48   /* 2, off a wall */
#define XF_KICK_SHOOT              50   /* 2 */
#define XF_LADDER_ON               52
#define XF_CLIMB                   53   /* 4 */
#define XF_LADDER_TOP              57   /* 2 */
#define XF_LADDER_SHOOT            59
#define XF_DASH                    60   /* 2 */
#define XF_DASH_SHOOT              62   /* 2 */
#define XF_GETS_LEGS               64   /* 5, in the light capsules */
#define XF_HURT_ARMOR              69   /* 3, with Light's armor */
#define XF_HURT                    72   /* 3 */
#define XF_BEAM_FORMS              82   /* 3, from the beam to X */
#define XF_SMOKE                   85
#define XF_TRAIL                   91   /* a torpedo's, his breath */
#define XF_SPLASH                  95
#define XF_BUBBLE                  102  /* 2 */
#define XF_DASH_BURST              104  /* 4 */
#define XF_SPARKLE                 116
#define XF_BEAM                    138  /* 2 */
#define XF_POSE                    140  /* 3, the special shot */

/* the effects' (fx_frames[]) */
#define FX_BAR_BOSS_ICON           2
#define FX_BAR_TOP                 3
#define FX_BAR_UNIT                4
#define FX_SHOT                    5
#define FX_SHOT_HITS               6    /* 3 */
#define FX_SHOT_STOPPED            9    /* 3 */
#define FX_CHARGE_1                12   /* 4 */
#define FX_CHARGE_1_FLIES          16   /* 3; the title menu's cursor too */
#define FX_CHARGE_STOPPED          19
#define FX_HADOUKEN                24   /* 2 */
#define FX_HADOUKEN_HITS           26
#define FX_EXPLOSION               29
#define FX_SPARKLE                 35   /* 2, charging: the first level */
#define FX_SPARKLE_2               37   /* 4 */
#define FX_SPARKLE_3               41   /* 4 */
#define FX_ENERGY                  49
#define FX_WEAPON_ENERGY           56
#define FX_LIFE                    59   /* 2 */

/* and the weapons', each in its own file loaded over the same places; the buster's charges come
 * from the file loaded with no weapon */
#define FX_WEAPON                  61   /* the weapon's own file from here on */

#define FX_CHARGE_2                61
#define FX_CHARGE_2_FLIES          63   /* 3 */
#define FX_CHARGE_2_HITS           66   /* 2 */
#define FX_CHARGE_2_MARK           68
#define FX_CHARGE_3_BURST          73
#define FX_CHARGE_3_RING           80
#define FX_CHARGE_3_BALL           81
#define FX_CHARGE_3_BALL_FLIES     83
#define FX_CHARGE_3_MARK           85
#define FX_SHOT_MARK               82   /* 3 */

#define FX_TORPEDO                 61   /* 9 turns */
#define FX_TORPEDO_CHARGED         70   /* 9 turns */
#define FX_TORPEDO_ICON            79

#define FX_STING                   61   /* 5 */
#define FX_STING_FLASH             66
#define FX_STING_UP                67
#define FX_STING_DOWN              68
#define FX_STING_ICON              69

#define FX_SHIELD_STARTS           61
#define FX_SHIELD                  62
#define FX_SHIELD_CHARGED          66
#define FX_SHIELD_ENDS             76
#define FX_SHIELD_ICON             81

#define FX_FIRE                    61   /* 2 */
#define FX_FIRE_ENDS               63
#define FX_FIRE_WAVE_END           64
#define FX_FIRE_PILLAR             68
#define FX_FIRE_ICON               87

#define FX_TORNADO                 61
#define FX_TORNADO_CHARGED         73   /* 4 */
#define FX_TORNADO_ICON            77

#define FX_SPARK                   61   /* 3 */
#define FX_SPARK_SPLITS            64   /* 3 */
#define FX_SPARK_WAVE              67
#define FX_SPARK_ICON              71

#define FX_CUTTER                  61
#define FX_CUTTER_CHARGED          69
#define FX_CUTTER_CHARGED_TRAIL    77
#define FX_CUTTER_ICON             85

#define FX_ICE                     61
#define FX_ICE_MIST                62   /* 4 */
#define FX_ICE_PIECE               66
#define FX_ICE_SLED_FORMS          67
#define FX_ICE_SLED                72
#define FX_ICE_SLED_TRAIL          73   /* 4 */
#define FX_ICE_SLED_CHIP           77   /* 2 */
#define FX_ICE_ICON                79

/* the block attributes, in a mask (union attr in mmx.h has them by name) */
#define A_FLOOR                    0x01
#define A_CEILING                  0x02
#define A_SLOPE_KIND               0x70 /* which of seven slopes */
#define A_WALL                     0x80
#define A_WATER                    0x1000
#define A_SLOPE                    0x2000

#endif
#endif
