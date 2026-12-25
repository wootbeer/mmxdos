# Enemies, bosses and what else is placed in the stages

Each spot in a stage's `.SCS` file has a type; the type's routine is in the table at 082E8E. The routines are
called `enemy_` + the type + a name:

- the name players know it by, where it's clear which one it is. The game itself has no names in it, so these were
  matched by the sprites, the stage and what the routine does. The ones marked *not sure* could be another's
- or else the name of its sprites' file, or what it does

*Sprites* is the game's own name for the file (`.FRS`). In the C, where a file's frames start is `NAME_SET`.
*Stages*: 1 Launch Octopus, 2 Chill Penguin, 3 Armored Armadillo, 4 Flame Mammoth, 5 Storm Eagle, 6 Boomer Kuwanger,
7 Spark Mandrill, 8 Sting Chameleon; empty for what other objects let out.

| Type | Routine | Known as | Sprites | Stages | |
| --- | --- | --- | --- | --- | --- |
| 00 | `enemy_00_spiky` | Spiky | SPIKEY | intro, 2, 3, Sigma 1, Sigma 2 | a spiked wheel: turns at walls, falls off ledges |
| 01 | `enemy_01_gun_car` | Road Attacker |  | intro | an armoured car: turns when X gets behind; its cannon fires |
| 02 | `enemy_02_car` | Road Attacker |  |  | a car of nine objects |
| 03 | `enemy_03_car_wreck` |  |  |  | a car without its driver: X can stand on it; falls apart after 900 frames or three hits |
| 04 | `enemy_04_shot` |  |  |  | a straight shot |
| 05 | `enemy_05_crane` |  | PRESS | intro | a crane that flies; drops the crusher where it lines up |
| 06 | `enemy_06_crusher` | Crusher | PRESS |  | a crusher on a column; cracks the floor it lands on |
| 07, 08 | `enemy_07_bee_blader` | Bee Blader | BBLADE01 | intro | the intro's mid-boss (7 and 8, by arena): holds the camera, crashes through the floor |
| 09 | `enemy_09_missile` |  | BBLADE01 |  | a missile turning once at X |
| 0A | `enemy_0A_falling_piece` |  | BBLADE01 |  | a piece sliding down-left, bursting on landing |
| 0B | `enemy_0B_falling_block` |  | BBLADE01 |  | a falling block of 14 parts; the map takes its rubble |
| 0C | `enemy_0C_rotor` |  | BBLADE01 |  | the Bee Blader's rotor |
| 0D | `enemy_0D_breaking_floor` |  | BBLADE01 | intro | a floor that breaks under X and falls |
| 0E | `enemy_0E_jamminger` | Jamminger | PRO | intro, 2, 6, 8, Sigma 1 | a swooper diving at X |
| 0F | `enemy_0F_bomb_been` | Bomb Been | BOMBEE | intro, 2 | a bomber dropping three bombs |
| 10 | `bomb_update` |  | BOMBEE |  | falls, lands or meets a wall, goes off after 30 frames |
| 11 | `enemy_11_ball_alone` |  | BALLD |  | Ball De Voux as the ball alone; grows its legs (becomes 0x12) |
| 12 | `enemy_12_ball_de_voux` | Ball De Voux | BALLD | intro, 5, 7, Sigma 1 | a ball on long legs |
| 13 | `enemy_13_battleship` |  | CARDOOR | intro | the battleship that ends the intro: the map's second layer; lets out cars and Vile |
| 14, 15, 16 | `scripted_group_update` |  |  | intro | the three cars on the highway: parts moved by a script |
| 17 | `enemy_17_vile_intro` | Vile | RB_BSS01 RB_BSS02 |  | Vile in his ride armor, at the end of the intro |
| 18 | `enemy_18_zero_intro` | Zero | ZERO |  | Zero saves X, at the end of the intro |
| 19 | `enemy_19_zero_shot` |  |  |  | Zero's shot: 20 pixels a frame, hits enemies |
| 1A, 67 | `enemy_1A_gun_volt` | Gun Volt | GUNBOLT | intro, 5, 7, Sigma 1 | a robot on two legs: crouches, opens its covers and fires (0x67: behind a wall that opens when it's destroyed) |
| 1B | `enemy_1B_flammingle` | Flammingle | TORI | 2, 3, 7, Sigma 2 | a bird on one leg |
| 1C | `enemy_1C_molebore` | (not sure) | MOLEBORE | 7, Sigma 3 | a small driller |
| 1D | `enemy_1D_ground_spark` |  | SPARK | 7 | stays where it is and sends sparks along the ground; gone once its stage's power is off |
| 1E, 1F | `enemy_1E_turn_cannon` | Turn Cannon | TCANNON | 6, 7, Sigma 1, Sigma 2, Sigma 3 | a cannon that turns a step at a time as it fires (0x1F: hanging from above) |
| 20 | `enemy_20_mega_tortoise` | Mega Tortoise | MEGATRTL | 1, 6, 7, Sigma 1, Sigma 3 | a big tortoise that throws grenades |
| 21 | `enemy_21_hotarion` | Hotarion | LIGHTBUG | 7 | a firefly that lights the dark |
| 22 | `enemy_22_sky_claw` | Sky Claw | SKYCLAW | 4, 5 | a flying claw that grabs X; the Cruiziler lets one out too |
| 23 | `enemy_23_moving_platform` |  | PLATFRM2 | 5, Sigma 2 | a platform on a route |
| 24 | `enemy_24_burner_platform` |  | PLATFRM1 BURNER | 5 | a flying platform with a Flamer on it |
| 25 | `enemy_25_flamer` | Flamer | BURNER |  | a fire jet on a platform (0x24) |
| 26 | `enemy_26_hoganmer` | Hoganmer | HOGANMER | 4, 5, 6, 8, Sigma 1, Sigma 2 | a guard with a shield and a ball on a chain |
| 27 | `enemy_27_ray_bit` | Ray Bit | RAYBIT | 2 | a rabbit that hops and fires |
| 28 | `enemy_28_axe_max` | Axe Max | AXEMAN | 2, 8 | a woodcutter that knocks logs at X |
| 29 | `enemy_29_batton` | Batton M-501 | MECHBAT | 2, 3, Sigma 2, Sigma 3 | a bat that hangs until X is near |
| 2A | `enemy_2A_tombot` | Tombot (not sure) | DRGNFLY | 2 | a dragonfly, of five objects |
| 2B | `enemy_2B_snowball` |  | SNOWBALL | 2 | a snowball that grows as it rolls |
| 2C | `enemy_2C_snow_shooter` | Snow Shooter | SNOWSHOT | 2 | throws snow at X |
| 2D | `enemy_2D_metall` | Metall | HATMAN | 3, 4, 5, Sigma 1 | hides under its helmet |
| 2E | `enemy_2E_cannon_lift` |  | TCANPLAT | 5 | a column of plates that carries a Turn Cannon up and down |
| 2F | `enemy_2F_sea_attacker` | Sea Attacker | SEAHORSE | 1 | a sea horse |
| 30 | `enemy_30_gulpfer` | Gulpfer | GULPER | 1, Sigma 3 | a fish that swallows X |
| 31 | `enemy_31_light_capsule` | Dr. Light's capsule | LITE | 2, 3, 4, 5, 8 | a capsule: Dr. Light talks and gives an upgrade |
| 32 | `enemy_32_mad_pecker` | Mad Pecker | PECKER | 8 | a digging bird |
| 33 | `enemy_33_pecker_drill` |  | PECKER |  | what the Mad Pecker sends out: along the ground, turning at walls |
| 34 | `enemy_34_amenhopper` | Amenhopper | HOPPER | 1, 8 | a water strider |
| 35 | `enemy_35_crag_man` | Crag Man | ROCKMAN | 8 | a stone man: falls as a rock, then stands up |
| 36 | `enemy_36_planty` | Planty | PLANTY | 8 | a plant that throws its seed |
| 37 | `enemy_37_planty_seed` |  | PLANTY |  | the Planty's seed: thrown, then along the ground |
| 38 | `enemy_38_ladder_yadder` | Ladder Yadder | YADDAR | 6 | goes up and down a ladder |
| 39 | `enemy_39_sine_faller` | Sine Faller | FALLER | 6, Sigma 1, Sigma 2, Sigma 3 | falls in waves |
| 3A | `enemy_3A_wall_cannon` | Wall Cannon | WALCANON | 6, Sigma 1, Sigma 2 | a cannon that slides on a wall |
| 3B | `enemy_3B_elevator` |  | ELEVATOR | 6 | the tower's elevator |
| 3C | `enemy_3C_slide_cannon` | Slide Cannon | SLDCANON | 6 | a cannon that slides on the floor, pushing X |
| 3D | `enemy_3D_ray_trap` | Ray Trap | LZRTRAP | 6, Sigma 1, Sigma 3 | fires a ray when a sensor (0x3E, 0x3F) sees X |
| 3E | `enemy_3E_sensor_h` |  | LAZERH | 6, Sigma 1, Sigma 3 | a sensor's level beam |
| 3F | `enemy_3F_sensor_v` |  | LAZERV | 6, Sigma 1, Sigma 3 | a sensor's upright beam |
| 40 | `enemy_40_mine_cart` |  | HANDCAR | 3 | a cart X rides; it runs enemies over |
| 41 | `enemy_41_dig_labour` | Dig Labour | MINEMAN | 3, 4, Sigma 2, Sigma 3 | a miner that throws his pickaxe |
| 42 | `enemy_42_pickaxe` |  | MINEMAN |  | the Dig Labour's pickaxe |
| 43 | `enemy_43_metal_wing` | Metal Wing | MTLWING | 3 | a flying machine, placed in rows |
| 44 | `enemy_44_boss_door` |  | BOSSDOOR | 1, 2, 3, 4, 6, 7, 8, Sigma 1, Sigma 2, Sigma 3 | the doors before a boss |
| 45 | `enemy_45_launch_octopus` | Launch Octopus | OCTOBOSS | 1, Sigma 3 | boss of stage 1 |
| 46 | `enemy_46_chill_penguin` | Chill Penguin | PENGBOSS | 2, Sigma 2 | boss of stage 2 |
| 47 | `enemy_47_ice_statue` |  | PENGBOSS |  | Chill Penguin's statue of ice |
| 48 | `enemy_48_armored_armadillo` | Armored Armadillo | DILOBOSS | 3, Sigma 3 | boss of stage 3 |
| 49 | `enemy_49_rt_55j` | RT-55J | BOULDERS RT_55J | 8 | stage 8's mid-boss |
| 4A | `enemy_4A_rt_55j_block` |  |  | 8 | the blocks that fall with RT-55J: bounce once, then are the map's |
| 4B | `enemy_4B_sting_chameleon` | Sting Chameleon | STNGBOSS | 8, Sigma 3 | boss of stage 8 |
| 4C | `enemy_4C_boomer_kuwanger` | Boomer Kuwanger | BOOMER | 6, Sigma 1 | boss of stage 6 |
| 4D | `enemy_4D_press` |  | PRESMACH | 4 | the scrap press: crushes the robots on the belt |
| 4E | `enemy_4E_scrap_robo` | Scrap Robo | PRESMACH |  | a robot from the scrap (0x50 lets them out) |
| 4F | `enemy_4F_scrap_robo_half` | Scrap Robo | PRESMACH |  | a broken one: falls, is carried by the belt, sinks |
| 50 | `enemy_50_scrap_chute` |  |  | 4 | lets out scrap robots, up to five |
| 51 | `enemy_51_factory_fire` |  | FACTFIRE | 4 | fire from the floor |
| 52 | `enemy_52_lava_drips` |  | DRIPS | 4 | drops of lava |
| 53 | `enemy_53_flame_mammoth` | Flame Mammoth | FLAMBOSS | 4, Sigma 3 | boss of stage 4 |
| 54 | `enemy_54_lift_cannon` | Lift Cannon (not sure) | CANPLAT TCANNON | 6, Sigma 1, Sigma 2 | a flying platform with a Turn Cannon on it |
| 55 | `enemy_55_heart_tank` | Heart Tank | HEART | 1, 2, 3, 4, 5, 6, 7, 8 | a longer energy bar |
| 56 | `enemy_56_leaves` |  | LEAVES | 8 | leaves flying up where X lands |
| 57 | `enemy_57_rolling_gabyoall` | Rolling Gabyoall | PIPERLR | 4 | rolls around pipes |
| 58 | `enemy_58_blown_gate` |  |  | 7, Sigma 1, Sigma 2, Sigma 3 | a gate that blows open, once it's told to |
| 59 | `enemy_59_cruiziler` | Cruiziler | WHALE | 1 | a submarine, stage 1's first mid-boss |
| 5A | `enemy_5A_utuboros` | Utuboros | EEL | 1 | a sea serpent X can stand on; its body follows where its head was |
| 5B | `enemy_5B_anglerge` | Anglerge | MISSUB | 1 | a big fish that sucks X in |
| 5C | `enemy_5C_rocky` | Mole Borer (not sure) | ROCKY | 3 | digs its tunnel as it goes, in the map; its spikes kill at once |
| 5D | `checkpoint_touch` |  |  | intro, 1, 2, 3, 4, 5, 6, 7, 8, Sigma 1, Sigma 2, Sigma 3 | X in its box: sets the restart point (29F1E8/EC) |
| 5E | `enemy_5E_whirlpool` |  | WHIRL | 1 | a whirlpool that lifts X |
| 5F | `energy_pickup_update` |  |  | intro, 1, 3, 4, 5, 8, Sigma 3 | gives 6 units: X's energy, then the stores |
| 60 | `weapon_pickup_update` |  |  | Sigma 3 |  |
| 61 | `life_pickup_update` |  |  | 4, 5, 8, Sigma 3 |  |
| 62 | `enemy_62_snow_shelter` |  | SHELTER | 2 | an igloo; breaks into pieces |
| 63 | `enemy_63_boss_bat` | (not sure) | BOSBAT | 3 | stage 3's bat, hanging rolled up at first |
| 64 | `enemy_64_sub_tank` | Sub-Tank | ETANK | 3, 4, 5, 7 | a tank for spare energy |
| 65 | `enemy_65_breaking_wall` |  |  | 5 | a wall that falls column by column, 32 hits |
| 66 | `enemy_66_glass_wall` |  |  | 5 | a glass wall, one hit |
| 68 | `enemy_68_sinking_platform` |  | PLATFRM1 | 5 | a flying platform that falls once X is on it |
| 69 | `enemy_69_cannon` | (not sure) | CANNON | 5 | a standing cannon (stage 5) |
| 6A | `enemy_6A_airship` |  | CARDOOR SHIPIECE | 5 | Storm Eagle's airship: carries X up to it, then breaks off the stage's map |
| 6B | `enemy_6B_storm_eagle` | Storm Eagle | EAGLBOSS | 5, Sigma 2 | boss of stage 5 |
| 6C | `enemy_6C_eagle_wind` |  | EAGLBOSS |  | the wind from Storm Eagle's wings: pushes X |
| 6D | `enemy_6D_airship_door` |  | BOSSDOOR | 5 | the boss door of stage 5 |
| 6E | `enemy_6E_eagle_arena` |  |  | 5, Sigma 2 | brings the camera to Storm Eagle's arena, holding X |
| 6F | `enemy_6F_closing_gate` |  |  | 7 | a gate that shuts behind X |
| 70 | `enemy_70_thunder_slimer` | Thunder Slimer | SLIMER | 7 | stage 7's mid-boss |
| 71 | `enemy_71_spark_mandrill` | Spark Mandrill | SPRKBOSS | 7, Sigma 3 | boss of stage 7 |
| 72 | `enemy_72_falling_rocks` |  | EXPBLOCK | 8 | a rock from the ceiling; what isn't broken becomes the map's |
| 73 | `enemy_73_sigma_door` |  | BOSSDOOR | Sigma 1, Sigma 2, Sigma 3 | the doors in Sigma's stages; some wait for the boss |
| 74 | `enemy_74_zero_leaves` | Zero | ZERO | Sigma 1 | the first talk with Zero in Sigma's fortress |
| 75 | `enemy_75_vile_runs` | Zero | VILE ZERO | Sigma 1 | Vile talks and runs off, Zero goes after him |
| 76 | `enemy_76_vile` | Vile |  | Sigma 1 | the fight with Vile: first in his ride armor, then on foot |
| 77 | `enemy_77_zero_dies` | Zero | ZERO | Sigma 1 | the last talk with Zero |
| 78 | `enemy_78_bospider` | Bospider | BOSSPDR | Sigma 1 | boss of Sigma 1 |
| 79 | `enemy_79_rangda_bangda` | Rangda Bangda | EYEBOSS | Sigma 2 | boss of Sigma 2 |
| 7A | `enemy_7A_d_rex` | D-Rex | DREX | Sigma 3 | boss of Sigma 3 |
| 7B | `enemy_7B_shaft_worm` | (not sure) | WORM | Sigma 4 | goes up and down in the last shaft |
| 7C | `enemy_7C_sigma` | Sigma | DOG SIGMA SIGHEAD | Sigma 4 | the last fight: Velguarder, Sigma, Wolf Sigma |
