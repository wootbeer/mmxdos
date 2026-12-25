/* Made by tools/port_enemies.py: how the rest of the port calls the enemies. */
#include "port.h"

struct object;
struct frame;
#define X(address, name, returns, args) uint32_t e_##name args;
#include "../enemies.inc"
#undef X

extern void enemy_26_hoganmer(struct object *p0);
uint32_t e_enemy_26_hoganmer(uint32_t p0) { enemy_26_hoganmer(INTO(p0)); return 0; }

extern void enemy_27_ray_bit(struct object *p0);
uint32_t e_enemy_27_ray_bit(uint32_t p0) { enemy_27_ray_bit(INTO(p0)); return 0; }

extern void scrap_robo_burst(struct object *p0);
uint32_t e_scrap_robo_burst(uint32_t p0) { scrap_robo_burst(INTO(p0)); return 0; }

extern void scrap_robo_half_burst(struct object *p0);
uint32_t e_scrap_robo_half_burst(uint32_t p0) { scrap_robo_half_burst(INTO(p0)); return 0; }

extern void enemy_4E_scrap_robo(struct object *p0);
uint32_t e_enemy_4E_scrap_robo(uint32_t p0) { enemy_4E_scrap_robo(INTO(p0)); return 0; }

extern void enemy_4F_scrap_robo_half(struct object *p0);
uint32_t e_enemy_4F_scrap_robo_half(uint32_t p0) { enemy_4F_scrap_robo_half(INTO(p0)); return 0; }

extern void enemy_4D_press(struct object *p0);
uint32_t e_enemy_4D_press(uint32_t p0) { enemy_4D_press(INTO(p0)); return 0; }

extern void enemy_50_scrap_chute(struct object *p0);
uint32_t e_enemy_50_scrap_chute(uint32_t p0) { enemy_50_scrap_chute(INTO(p0)); return 0; }

extern void enemy_41_dig_labour(struct object *p0);
uint32_t e_enemy_41_dig_labour(uint32_t p0) { enemy_41_dig_labour(INTO(p0)); return 0; }

extern void enemy_42_pickaxe(struct object *p0);
uint32_t e_enemy_42_pickaxe(uint32_t p0) { enemy_42_pickaxe(INTO(p0)); return 0; }

extern void enemy_3E_sensor_h(struct object *p0);
uint32_t e_enemy_3E_sensor_h(uint32_t p0) { enemy_3E_sensor_h(INTO(p0)); return 0; }

extern void enemy_3F_sensor_v(struct object *p0);
uint32_t e_enemy_3F_sensor_v(uint32_t p0) { enemy_3F_sensor_v(INTO(p0)); return 0; }

extern void enemy_3D_ray_trap(struct object *p0);
uint32_t e_enemy_3D_ray_trap(uint32_t p0) { enemy_3D_ray_trap(INTO(p0)); return 0; }

extern void enemy_43_metal_wing(struct object *p0);
uint32_t e_enemy_43_metal_wing(uint32_t p0) { enemy_43_metal_wing(INTO(p0)); return 0; }

extern void chameleon_tongue(struct object *p0, struct object *p1, int p2);
uint32_t e_chameleon_tongue(uint32_t p0, uint32_t p1, uint32_t p2) { chameleon_tongue(INTO(p0), INTO(p1), (int)p2); return 0; }

extern void chameleon_tongue_frame(int p0, struct object *p1, int p2);
uint32_t e_chameleon_tongue_frame(uint32_t p0, uint32_t p1, uint32_t p2) { chameleon_tongue_frame((int)p0, INTO(p1), (int)p2); return 0; }

extern void chameleon_dart(int p0, struct object *p1);
uint32_t e_chameleon_dart(uint32_t p0, uint32_t p1) { chameleon_dart((int)p0, INTO(p1)); return 0; }

extern void enemy_4B_sting_chameleon(struct object *p0);
uint32_t e_enemy_4B_sting_chameleon(uint32_t p0) { enemy_4B_sting_chameleon(INTO(p0)); return 0; }

extern void enemy_52_lava_drips(struct object *p0);
uint32_t e_enemy_52_lava_drips(uint32_t p0) { enemy_52_lava_drips(INTO(p0)); return 0; }

extern void enemy_2D_metall(struct object *p0);
uint32_t e_enemy_2D_metall(uint32_t p0) { enemy_2D_metall(INTO(p0)); return 0; }

extern void cart_sound_next(int p0);
uint32_t e_cart_sound_next(uint32_t p0) { cart_sound_next((int)p0); return 0; }

extern void enemy_40_mine_cart(struct object *p0);
uint32_t e_enemy_40_mine_cart(uint32_t p0) { enemy_40_mine_cart(INTO(p0)); return 0; }

extern void enemy_22_sky_claw(struct object *p0);
uint32_t e_enemy_22_sky_claw(uint32_t p0) { enemy_22_sky_claw(INTO(p0)); return 0; }

extern void belt_draw(struct object *p0);
uint32_t e_belt_draw(uint32_t p0) { belt_draw(INTO(p0)); return 0; }

extern void belt_turn(struct object *p0);
uint32_t e_belt_turn(uint32_t p0) { belt_turn(INTO(p0)); return 0; }

extern void belt_maybe_turn(struct object *p0);
uint32_t e_belt_maybe_turn(uint32_t p0) { belt_maybe_turn(INTO(p0)); return 0; }

extern int mammoth_against_belt(struct object *p0);
uint32_t e_mammoth_against_belt(uint32_t p0) { return (uint32_t)mammoth_against_belt(INTO(p0)); }

extern int mammoth_should_turn(struct object *p0);
uint32_t e_mammoth_should_turn(uint32_t p0) { return (uint32_t)mammoth_should_turn(INTO(p0)); }

extern void enemy_53_flame_mammoth(struct object *p0);
uint32_t e_enemy_53_flame_mammoth(uint32_t p0) { enemy_53_flame_mammoth(INTO(p0)); return 0; }

extern void enemy_24_burner_platform(struct object *p0);
uint32_t e_enemy_24_burner_platform(uint32_t p0) { enemy_24_burner_platform(INTO(p0)); return 0; }

extern void enemy_25_flamer(struct object *p0);
uint32_t e_enemy_25_flamer(uint32_t p0) { enemy_25_flamer(INTO(p0)); return 0; }

extern void enemy_0F_bomb_been(struct object *p0);
uint32_t e_enemy_0F_bomb_been(uint32_t p0) { enemy_0F_bomb_been(INTO(p0)); return 0; }

extern void bomb_update(struct object *p0);
uint32_t e_bomb_update(uint32_t p0) { bomb_update(INTO(p0)); return 0; }

extern void enemy_1A_gun_volt(struct object *p0);
uint32_t e_enemy_1A_gun_volt(uint32_t p0) { enemy_1A_gun_volt(INTO(p0)); return 0; }

extern void enemy_32_mad_pecker(struct object *p0);
uint32_t e_enemy_32_mad_pecker(uint32_t p0) { enemy_32_mad_pecker(INTO(p0)); return 0; }

extern void enemy_33_pecker_drill(struct object *p0);
uint32_t e_enemy_33_pecker_drill(uint32_t p0) { enemy_33_pecker_drill(INTO(p0)); return 0; }

extern void enemy_23_moving_platform(struct object *p0);
uint32_t e_enemy_23_moving_platform(uint32_t p0) { enemy_23_moving_platform(INTO(p0)); return 0; }

extern void enemy_2E_cannon_lift(struct object *p0);
uint32_t e_enemy_2E_cannon_lift(uint32_t p0) { enemy_2E_cannon_lift(INTO(p0)); return 0; }

extern int slide_cannon_move(struct object *p0, struct object *p1, int p2);
uint32_t e_slide_cannon_move(uint32_t p0, uint32_t p1, uint32_t p2) { return (uint32_t)slide_cannon_move(INTO(p0), INTO(p1), (int)p2); }

extern void enemy_3C_slide_cannon(struct object *p0);
uint32_t e_enemy_3C_slide_cannon(uint32_t p0) { enemy_3C_slide_cannon(INTO(p0)); return 0; }

extern int slide_cannon_in_box(struct object *p0, struct object *p1);
uint32_t e_slide_cannon_in_box(uint32_t p0, uint32_t p1) { return (uint32_t)slide_cannon_in_box(INTO(p0), INTO(p1)); }

extern void enemy_4C_boomer_kuwanger(struct object *p0);
uint32_t e_enemy_4C_boomer_kuwanger(uint32_t p0) { enemy_4C_boomer_kuwanger(INTO(p0)); return 0; }

extern void enemy_34_amenhopper(struct object *p0);
uint32_t e_enemy_34_amenhopper(uint32_t p0) { enemy_34_amenhopper(INTO(p0)); return 0; }

extern void enemy_07_bee_blader(struct object *p0);
uint32_t e_enemy_07_bee_blader(uint32_t p0) { enemy_07_bee_blader(INTO(p0)); return 0; }

extern void enemy_09_missile(struct object *p0);
uint32_t e_enemy_09_missile(uint32_t p0) { enemy_09_missile(INTO(p0)); return 0; }

extern void enemy_0A_falling_piece(struct object *p0);
uint32_t e_enemy_0A_falling_piece(uint32_t p0) { enemy_0A_falling_piece(INTO(p0)); return 0; }

extern void enemy_0B_falling_block(struct object *p0);
uint32_t e_enemy_0B_falling_block(uint32_t p0) { enemy_0B_falling_block(INTO(p0)); return 0; }

extern void enemy_0C_rotor(struct object *p0);
uint32_t e_enemy_0C_rotor(uint32_t p0) { enemy_0C_rotor(INTO(p0)); return 0; }

extern void wall_cannon_down(struct object *p0, int p1);
uint32_t e_wall_cannon_down(uint32_t p0, uint32_t p1) { wall_cannon_down(INTO(p0), (int)p1); return 0; }

extern void wall_cannon_up(struct object *p0, int p1);
uint32_t e_wall_cannon_up(uint32_t p0, uint32_t p1) { wall_cannon_up(INTO(p0), (int)p1); return 0; }

extern void enemy_3A_wall_cannon(struct object *p0);
uint32_t e_enemy_3A_wall_cannon(uint32_t p0) { enemy_3A_wall_cannon(INTO(p0)); return 0; }

extern void enemy_31_light_capsule(struct object *p0);
uint32_t e_enemy_31_light_capsule(uint32_t p0) { enemy_31_light_capsule(INTO(p0)); return 0; }

extern void capsule_draw(struct object *p0);
uint32_t e_capsule_draw(uint32_t p0) { capsule_draw(INTO(p0)); return 0; }

extern void enemy_46_chill_penguin(struct object *p0);
uint32_t e_enemy_46_chill_penguin(uint32_t p0) { enemy_46_chill_penguin(INTO(p0)); return 0; }

extern void enemy_47_ice_statue(struct object *p0);
uint32_t e_enemy_47_ice_statue(uint32_t p0) { enemy_47_ice_statue(INTO(p0)); return 0; }

extern void enemy_28_axe_max(struct object *p0);
uint32_t e_enemy_28_axe_max(uint32_t p0) { enemy_28_axe_max(INTO(p0)); return 0; }

extern void enemy_13_battleship(struct object *p0);
uint32_t e_enemy_13_battleship(uint32_t p0) { enemy_13_battleship(INTO(p0)); return 0; }

extern void enemy_11_ball_alone(struct object *p0);
uint32_t e_enemy_11_ball_alone(uint32_t p0) { enemy_11_ball_alone(INTO(p0)); return 0; }

extern void enemy_12_ball_de_voux(struct object *p0);
uint32_t e_enemy_12_ball_de_voux(uint32_t p0) { enemy_12_ball_de_voux(INTO(p0)); return 0; }

extern void enemy_0E_jamminger(struct object *p0);
uint32_t e_enemy_0E_jamminger(uint32_t p0) { enemy_0E_jamminger(INTO(p0)); return 0; }

extern void enemy_20_mega_tortoise(struct object *p0);
uint32_t e_enemy_20_mega_tortoise(uint32_t p0) { enemy_20_mega_tortoise(INTO(p0)); return 0; }

extern void enemy_2C_snow_shooter(struct object *p0);
uint32_t e_enemy_2C_snow_shooter(uint32_t p0) { enemy_2C_snow_shooter(INTO(p0)); return 0; }

extern void enemy_01_gun_car(struct object *p0);
uint32_t e_enemy_01_gun_car(uint32_t p0) { enemy_01_gun_car(INTO(p0)); return 0; }

extern void enemy_02_car(struct object *p0);
uint32_t e_enemy_02_car(uint32_t p0) { enemy_02_car(INTO(p0)); return 0; }

extern void enemy_03_car_wreck(struct object *p0);
uint32_t e_enemy_03_car_wreck(uint32_t p0) { enemy_03_car_wreck(INTO(p0)); return 0; }

extern void enemy_04_shot(struct object *p0);
uint32_t e_enemy_04_shot(uint32_t p0) { enemy_04_shot(INTO(p0)); return 0; }

extern void enemy_1D_ground_spark(struct object *p0);
uint32_t e_enemy_1D_ground_spark(uint32_t p0) { enemy_1D_ground_spark(INTO(p0)); return 0; }

extern void enemy_17_vile_intro(struct object *p0);
uint32_t e_enemy_17_vile_intro(uint32_t p0) { enemy_17_vile_intro(INTO(p0)); return 0; }

extern void vile_seat(struct object *p0);
uint32_t e_vile_seat(uint32_t p0) { vile_seat(INTO(p0)); return 0; }

extern short vile_catch_shot(struct object *p0);
uint32_t e_vile_catch_shot(uint32_t p0) { return (uint32_t)vile_catch_shot(INTO(p0)); }

extern short armadillo_shot_near(struct object *p0, int p1);
uint32_t e_armadillo_shot_near(uint32_t p0, uint32_t p1) { return (uint32_t)armadillo_shot_near(INTO(p0), (int)p1); }

extern void enemy_48_armored_armadillo(struct object *p0);
uint32_t e_enemy_48_armored_armadillo(uint32_t p0) { enemy_48_armored_armadillo(INTO(p0)); return 0; }

extern void enemy_00_spiky(struct object *p0);
uint32_t e_enemy_00_spiky(uint32_t p0) { enemy_00_spiky(INTO(p0)); return 0; }

extern void enemy_1B_flammingle(struct object *p0);
uint32_t e_enemy_1B_flammingle(uint32_t p0) { enemy_1B_flammingle(INTO(p0)); return 0; }

extern void enemy_05_crane(struct object *p0);
uint32_t e_enemy_05_crane(uint32_t p0) { enemy_05_crane(INTO(p0)); return 0; }

extern void enemy_06_crusher(struct object *p0);
uint32_t e_enemy_06_crusher(uint32_t p0) { enemy_06_crusher(INTO(p0)); return 0; }

extern void scripted_group_update(struct object *p0);
uint32_t e_scripted_group_update(uint32_t p0) { scripted_group_update(INTO(p0)); return 0; }

extern void rt_55j_box(struct object *p0, struct object *p1);
uint32_t e_rt_55j_box(uint32_t p0, uint32_t p1) { rt_55j_box(INTO(p0), INTO(p1)); return 0; }

extern void enemy_49_rt_55j(struct object *p0);
uint32_t e_enemy_49_rt_55j(uint32_t p0) { enemy_49_rt_55j(INTO(p0)); return 0; }

extern void enemy_4A_rt_55j_block(struct object *p0);
uint32_t e_enemy_4A_rt_55j_block(uint32_t p0) { enemy_4A_rt_55j_block(INTO(p0)); return 0; }

extern void zero_sound_next(int p0);
uint32_t e_zero_sound_next(uint32_t p0) { zero_sound_next((int)p0); return 0; }

extern void enemy_18_zero_intro(struct object *p0);
uint32_t e_enemy_18_zero_intro(uint32_t p0) { enemy_18_zero_intro(INTO(p0)); return 0; }

extern void enemy_19_zero_shot(struct object *p0);
uint32_t e_enemy_19_zero_shot(uint32_t p0) { enemy_19_zero_shot(INTO(p0)); return 0; }

extern void enemy_29_batton(struct object *p0);
uint32_t e_enemy_29_batton(uint32_t p0) { enemy_29_batton(INTO(p0)); return 0; }

extern void enemy_0D_breaking_floor(struct object *p0);
uint32_t e_enemy_0D_breaking_floor(uint32_t p0) { enemy_0D_breaking_floor(INTO(p0)); return 0; }

extern void enemy_38_ladder_yadder(struct object *p0);
uint32_t e_enemy_38_ladder_yadder(uint32_t p0) { enemy_38_ladder_yadder(INTO(p0)); return 0; }

extern void enemy_2B_snowball(struct object *p0);
uint32_t e_enemy_2B_snowball(uint32_t p0) { enemy_2B_snowball(INTO(p0)); return 0; }

extern void enemy_51_factory_fire(struct object *p0);
uint32_t e_enemy_51_factory_fire(uint32_t p0) { enemy_51_factory_fire(INTO(p0)); return 0; }

extern void enemy_30_gulpfer(struct object *p0);
uint32_t e_enemy_30_gulpfer(uint32_t p0) { enemy_30_gulpfer(INTO(p0)); return 0; }

extern void enemy_21_hotarion(struct object *p0);
uint32_t e_enemy_21_hotarion(uint32_t p0) { enemy_21_hotarion(INTO(p0)); return 0; }

extern int sign_unused(int p0);
uint32_t e_sign_unused(uint32_t p0) { return (uint32_t)sign_unused((int)p0); }

extern void enemy_39_sine_faller(struct object *p0);
uint32_t e_enemy_39_sine_faller(uint32_t p0) { enemy_39_sine_faller(INTO(p0)); return 0; }

extern void enemy_1C_molebore(struct object *p0);
uint32_t e_enemy_1C_molebore(uint32_t p0) { enemy_1C_molebore(INTO(p0)); return 0; }

extern void enemy_45_launch_octopus(struct object *p0);
uint32_t e_enemy_45_launch_octopus(uint32_t p0) { enemy_45_launch_octopus(INTO(p0)); return 0; }

extern void object_attach(struct object *p0, struct object *p1, struct frame *p2, short p3);
uint32_t e_object_attach(uint32_t p0, uint32_t p1, uint32_t p2, uint32_t p3) { object_attach(INTO(p0), INTO(p1), INTO(p2), (short)p3); return 0; }

extern void octopus_missiles(int p0, int p1, int p2);
uint32_t e_octopus_missiles(uint32_t p0, uint32_t p1, uint32_t p2) { octopus_missiles((int)p0, (int)p1, (int)p2); return 0; }

extern void octopus_turn(struct object *p0);
uint32_t e_octopus_turn(uint32_t p0) { octopus_turn(INTO(p0)); return 0; }

extern void enemy_2F_sea_attacker(struct object *p0);
uint32_t e_enemy_2F_sea_attacker(uint32_t p0) { enemy_2F_sea_attacker(INTO(p0)); return 0; }

extern void enemy_44_boss_door(struct object *p0);
uint32_t e_enemy_44_boss_door(uint32_t p0) { enemy_44_boss_door(INTO(p0)); return 0; }

extern void elevator_sound_next(int p0);
uint32_t e_elevator_sound_next(uint32_t p0) { elevator_sound_next((int)p0); return 0; }

extern void enemy_3B_elevator(struct object *p0);
uint32_t e_enemy_3B_elevator(uint32_t p0) { enemy_3B_elevator(INTO(p0)); return 0; }

extern void enemy_1E_turn_cannon(struct object *p0);
uint32_t e_enemy_1E_turn_cannon(uint32_t p0) { enemy_1E_turn_cannon(INTO(p0)); return 0; }

extern void enemy_2A_tombot(struct object *p0);
uint32_t e_enemy_2A_tombot(uint32_t p0) { enemy_2A_tombot(INTO(p0)); return 0; }

extern void tombot_draw(struct object *p0);
uint32_t e_tombot_draw(uint32_t p0) { tombot_draw(INTO(p0)); return 0; }

extern void crag_man_piece(int p0, int p1, struct frame *p2);
uint32_t e_crag_man_piece(uint32_t p0, uint32_t p1, uint32_t p2) { crag_man_piece((int)p0, (int)p1, INTO(p2)); return 0; }

extern void enemy_35_crag_man(struct object *p0);
uint32_t e_enemy_35_crag_man(uint32_t p0) { enemy_35_crag_man(INTO(p0)); return 0; }

extern void planty_throw(struct object *p0, int p1, int p2, int p3);
uint32_t e_planty_throw(uint32_t p0, uint32_t p1, uint32_t p2, uint32_t p3) { planty_throw(INTO(p0), (int)p1, (int)p2, (int)p3); return 0; }

extern void enemy_36_planty(struct object *p0);
uint32_t e_enemy_36_planty(uint32_t p0) { enemy_36_planty(INTO(p0)); return 0; }

extern void enemy_37_planty_seed(struct object *p0);
uint32_t e_enemy_37_planty_seed(uint32_t p0) { enemy_37_planty_seed(INTO(p0)); return 0; }

extern void enemy_54_lift_cannon(struct object *p0);
uint32_t e_enemy_54_lift_cannon(uint32_t p0) { enemy_54_lift_cannon(INTO(p0)); return 0; }

extern void enemy_55_heart_tank(struct object *p0);
uint32_t e_enemy_55_heart_tank(uint32_t p0) { enemy_55_heart_tank(INTO(p0)); return 0; }

extern void enemy_56_leaves(struct object *p0);
uint32_t e_enemy_56_leaves(uint32_t p0) { enemy_56_leaves(INTO(p0)); return 0; }

extern void enemy_57_rolling_gabyoall(struct object *p0);
uint32_t e_enemy_57_rolling_gabyoall(uint32_t p0) { enemy_57_rolling_gabyoall(INTO(p0)); return 0; }

extern void enemy_58_blown_gate(struct object *p0);
uint32_t e_enemy_58_blown_gate(uint32_t p0) { enemy_58_blown_gate(INTO(p0)); return 0; }

extern void cruiziler_burst(int p0, int p1);
uint32_t e_cruiziler_burst(uint32_t p0, uint32_t p1) { cruiziler_burst((int)p0, (int)p1); return 0; }

extern void enemy_59_cruiziler(struct object *p0);
uint32_t e_enemy_59_cruiziler(uint32_t p0) { enemy_59_cruiziler(INTO(p0)); return 0; }

extern void utuboros_trail_start(struct object *p0);
uint32_t e_utuboros_trail_start(uint32_t p0) { utuboros_trail_start(INTO(p0)); return 0; }

extern void enemy_5A_utuboros(struct object *p0);
uint32_t e_enemy_5A_utuboros(uint32_t p0) { enemy_5A_utuboros(INTO(p0)); return 0; }

extern void enemy_5B_anglerge(struct object *p0);
uint32_t e_enemy_5B_anglerge(uint32_t p0) { enemy_5B_anglerge(INTO(p0)); return 0; }

extern int rocky_can_dig(int p0, int p1);
uint32_t e_rocky_can_dig(uint32_t p0, uint32_t p1) { return (uint32_t)rocky_can_dig((int)p0, (int)p1); }

extern int rocky_digs_out(int p0, int p1);
uint32_t e_rocky_digs_out(uint32_t p0, uint32_t p1) { return (uint32_t)rocky_digs_out((int)p0, (int)p1); }

extern void rocky_dig(int p0, int p1, int p2);
uint32_t e_rocky_dig(uint32_t p0, uint32_t p1, uint32_t p2) { rocky_dig((int)p0, (int)p1, (int)p2); return 0; }

extern void enemy_5C_rocky(struct object *p0);
uint32_t e_enemy_5C_rocky(uint32_t p0) { enemy_5C_rocky(INTO(p0)); return 0; }

extern void enemy_5E_whirlpool(struct object *p0);
uint32_t e_enemy_5E_whirlpool(uint32_t p0) { enemy_5E_whirlpool(INTO(p0)); return 0; }

extern void shelter_piece(int p0, int p1, struct frame *p2);
uint32_t e_shelter_piece(uint32_t p0, uint32_t p1, uint32_t p2) { shelter_piece((int)p0, (int)p1, INTO(p2)); return 0; }

extern void enemy_62_snow_shelter(struct object *p0);
uint32_t e_enemy_62_snow_shelter(uint32_t p0) { enemy_62_snow_shelter(INTO(p0)); return 0; }

extern void enemy_63_boss_bat(struct object *p0);
uint32_t e_enemy_63_boss_bat(uint32_t p0) { enemy_63_boss_bat(INTO(p0)); return 0; }

extern void enemy_64_sub_tank(struct object *p0);
uint32_t e_enemy_64_sub_tank(uint32_t p0) { enemy_64_sub_tank(INTO(p0)); return 0; }

extern void enemy_65_breaking_wall(struct object *p0);
uint32_t e_enemy_65_breaking_wall(uint32_t p0) { enemy_65_breaking_wall(INTO(p0)); return 0; }

extern void enemy_66_glass_wall(struct object *p0);
uint32_t e_enemy_66_glass_wall(uint32_t p0) { enemy_66_glass_wall(INTO(p0)); return 0; }

extern void enemy_68_sinking_platform(struct object *p0);
uint32_t e_enemy_68_sinking_platform(uint32_t p0) { enemy_68_sinking_platform(INTO(p0)); return 0; }

extern void enemy_69_cannon(struct object *p0);
uint32_t e_enemy_69_cannon(uint32_t p0) { enemy_69_cannon(INTO(p0)); return 0; }

extern void enemy_6A_airship(struct object *p0);
uint32_t e_enemy_6A_airship(uint32_t p0) { enemy_6A_airship(INTO(p0)); return 0; }

extern void enemy_6B_storm_eagle(struct object *p0);
uint32_t e_enemy_6B_storm_eagle(uint32_t p0) { enemy_6B_storm_eagle(INTO(p0)); return 0; }

extern void enemy_6C_eagle_wind(struct object *p0);
uint32_t e_enemy_6C_eagle_wind(uint32_t p0) { enemy_6C_eagle_wind(INTO(p0)); return 0; }

extern void enemy_6E_eagle_arena(struct object *p0);
uint32_t e_enemy_6E_eagle_arena(uint32_t p0) { enemy_6E_eagle_arena(INTO(p0)); return 0; }

extern void enemy_6D_airship_door(struct object *p0);
uint32_t e_enemy_6D_airship_door(uint32_t p0) { enemy_6D_airship_door(INTO(p0)); return 0; }

extern void enemy_6F_closing_gate(struct object *p0);
uint32_t e_enemy_6F_closing_gate(uint32_t p0) { enemy_6F_closing_gate(INTO(p0)); return 0; }

extern void slimer_draw(struct object *p0);
uint32_t e_slimer_draw(uint32_t p0) { slimer_draw(INTO(p0)); return 0; }

extern void enemy_70_thunder_slimer(struct object *p0);
uint32_t e_enemy_70_thunder_slimer(uint32_t p0) { enemy_70_thunder_slimer(INTO(p0)); return 0; }

extern void enemy_71_spark_mandrill(struct object *p0);
uint32_t e_enemy_71_spark_mandrill(uint32_t p0) { enemy_71_spark_mandrill(INTO(p0)); return 0; }

extern void enemy_72_falling_rocks(struct object *p0);
uint32_t e_enemy_72_falling_rocks(uint32_t p0) { enemy_72_falling_rocks(INTO(p0)); return 0; }

extern void enemy_73_sigma_door(struct object *p0);
uint32_t e_enemy_73_sigma_door(uint32_t p0) { enemy_73_sigma_door(INTO(p0)); return 0; }

extern void enemy_74_zero_leaves(struct object *p0);
uint32_t e_enemy_74_zero_leaves(uint32_t p0) { enemy_74_zero_leaves(INTO(p0)); return 0; }

extern void enemy_75_vile_runs(struct object *p0);
uint32_t e_enemy_75_vile_runs(uint32_t p0) { enemy_75_vile_runs(INTO(p0)); return 0; }

extern void vile_sound_next(int p0);
uint32_t e_vile_sound_next(uint32_t p0) { vile_sound_next((int)p0); return 0; }

extern void vile_piece(int p0, int p1, struct frame *p2);
uint32_t e_vile_piece(uint32_t p0, uint32_t p1, uint32_t p2) { vile_piece((int)p0, (int)p1, INTO(p2)); return 0; }

extern void vile_field_bursts(int p0, int p1);
uint32_t e_vile_field_bursts(uint32_t p0, uint32_t p1) { vile_field_bursts((int)p0, (int)p1); return 0; }

extern void enemy_76_vile(struct object *p0);
uint32_t e_enemy_76_vile(uint32_t p0) { enemy_76_vile(INTO(p0)); return 0; }

extern void vile_seat2(struct object *p0);
uint32_t e_vile_seat2(uint32_t p0) { vile_seat2(INTO(p0)); return 0; }

extern void enemy_77_zero_dies(struct object *p0);
uint32_t e_enemy_77_zero_dies(uint32_t p0) { enemy_77_zero_dies(INTO(p0)); return 0; }

extern void enemy_78_bospider(struct object *p0);
uint32_t e_enemy_78_bospider(uint32_t p0) { enemy_78_bospider(INTO(p0)); return 0; }

extern void rangda_flash(struct object *p0);
uint32_t e_rangda_flash(uint32_t p0) { rangda_flash(INTO(p0)); return 0; }

extern void rangda_pieces(void);
uint32_t e_rangda_pieces(void) { rangda_pieces(); return 0; }

extern void enemy_79_rangda_bangda(struct object *p0);
uint32_t e_enemy_79_rangda_bangda(uint32_t p0) { enemy_79_rangda_bangda(INTO(p0)); return 0; }

extern void enemy_7A_d_rex(struct object *p0);
uint32_t e_enemy_7A_d_rex(uint32_t p0) { enemy_7A_d_rex(INTO(p0)); return 0; }

extern void enemy_7B_shaft_worm(struct object *p0);
uint32_t e_enemy_7B_shaft_worm(uint32_t p0) { enemy_7B_shaft_worm(INTO(p0)); return 0; }

extern void sigma_flash(struct object *p0, int p1, int p2);
uint32_t e_sigma_flash(uint32_t p0, uint32_t p1, uint32_t p2) { sigma_flash(INTO(p0), (int)p1, (int)p2); return 0; }

extern void sigma_piece(int p0, int p1, struct frame *p2);
uint32_t e_sigma_piece(uint32_t p0, uint32_t p1, uint32_t p2) { sigma_piece((int)p0, (int)p1, INTO(p2)); return 0; }

extern void enemy_7C_sigma(struct object *p0);
uint32_t e_enemy_7C_sigma(uint32_t p0) { enemy_7C_sigma(INTO(p0)); return 0; }

/* and how they call the routines in game/ */
extern void anim_call(uint32_t script, uint32_t obj, uint32_t label);
void n_anim_call(uint32_t script, uint32_t obj, uint32_t label) { anim_call(script, obj, label); }
extern void anim_goto(uint32_t script, uint32_t obj, uint32_t label);
void n_anim_goto(uint32_t script, uint32_t obj, uint32_t label) { anim_goto(script, obj, label); }
extern void drop_random_item(uint32_t obj);
void n_drop_random_item(uint32_t obj) { drop_random_item(obj); }
extern uint32_t hitbox_collide(uint32_t a, uint32_t b);
uint32_t n_hitbox_collide(uint32_t a, uint32_t b) { return hitbox_collide(a, b); }
extern uint32_t map_attr_at(int32_t x, int32_t y, int32_t layer);
uint32_t n_map_attr_at(int32_t x, int32_t y, int32_t layer) { return map_attr_at(x, y, layer); }
extern void map_copy_area(int32_t sx, int32_t sy, int32_t w, int32_t h, int32_t dx, int32_t dy, int32_t layer);
void n_map_copy_area(int32_t sx, int32_t sy, int32_t w, int32_t h, int32_t dx, int32_t dy, int32_t layer) { map_copy_area(sx, sy, w, h, dx, dy, layer); }
extern uint32_t map_get_block(int32_t x, int32_t y, int32_t layer);
uint32_t n_map_get_block(int32_t x, int32_t y, int32_t layer) { return map_get_block(x, y, layer); }
extern void map_set_block(int32_t x, int32_t y, int32_t layer, uint32_t block);
void n_map_set_block(int32_t x, int32_t y, int32_t layer, uint32_t block) { map_set_block(x, y, layer, block); }
extern void meter_draw(int32_t x, int32_t y, int32_t units, int32_t max, uint32_t frame);
void n_meter_draw(int32_t x, int32_t y, int32_t units, int32_t max, uint32_t frame) { meter_draw(x, y, units, max, frame); }
extern void object_aim_at(uint32_t obj, int32_t x, int32_t y, int32_t speed);
void n_object_aim_at(uint32_t obj, int32_t x, int32_t y, int32_t speed) { object_aim_at(obj, x, y, speed); }
extern uint32_t object_aim_dir(uint32_t obj, int32_t x, int32_t y);
uint32_t n_object_aim_dir(uint32_t obj, int32_t x, int32_t y) { return object_aim_dir(obj, x, y); }
extern uint32_t object_despawn_off(uint32_t obj, uint32_t group);
uint32_t n_object_despawn_off(uint32_t obj, uint32_t group) { return object_despawn_off(obj, group); }
extern uint32_t object_despawn_off_x(uint32_t obj, uint32_t group);
uint32_t n_object_despawn_off_x(uint32_t obj, uint32_t group) { return object_despawn_off_x(obj, group); }
extern void object_face_player(uint32_t obj);
void n_object_face_player(uint32_t obj) { object_face_player(obj); }
extern uint32_t object_hurt_player(uint32_t obj);
uint32_t n_object_hurt_player(uint32_t obj) { return object_hurt_player(obj); }
extern uint32_t object_hurt_player_box(uint32_t obj);
uint32_t n_object_hurt_player_box(uint32_t obj) { return object_hurt_player_box(obj); }
extern uint32_t object_next_x(uint32_t obj);
uint32_t n_object_next_x(uint32_t obj) { return object_next_x(obj); }
extern uint32_t object_next_y(uint32_t obj);
uint32_t n_object_next_y(uint32_t obj) { return object_next_y(obj); }
extern void object_place(uint32_t obj, uint32_t spot, uint32_t frame);
void n_object_place(uint32_t obj, uint32_t spot, uint32_t frame) { object_place(obj, spot, frame); }
extern void object_reset(uint32_t obj, uint32_t spot, uint32_t type, uint32_t frame, uint32_t energy);
void n_object_reset(uint32_t obj, uint32_t spot, uint32_t type, uint32_t frame, uint32_t energy) { object_reset(obj, spot, type, frame, energy); }
extern void object_save_box(uint32_t obj);
void n_object_save_box(uint32_t obj) { object_save_box(obj); }
extern void object_set_frame(uint32_t obj, uint32_t frame);
void n_object_set_frame(uint32_t obj, uint32_t frame) { object_set_frame(obj, frame); }
extern void object_spawn(uint32_t parent, uint32_t type);
void n_object_spawn(uint32_t parent, uint32_t type) { object_spawn(parent, type); }
extern void object_spawn_at(uint32_t obj, uint32_t parent, int32_t dx, int32_t dy, uint32_t frame);
void n_object_spawn_at(uint32_t obj, uint32_t parent, int32_t dx, int32_t dy, uint32_t frame) { object_spawn_at(obj, parent, dx, dy, frame); }
extern void object_step(uint32_t obj);
void n_object_step(uint32_t obj) { object_step(obj); }
extern void object_step_back(uint32_t obj);
void n_object_step_back(uint32_t obj) { object_step_back(obj); }
extern void palette_set_band(int32_t set, int32_t band);
void n_palette_set_band(int32_t set, int32_t band) { palette_set_band(set, band); }
extern void palette_set_color(int32_t colour, uint32_t r, uint32_t g, uint32_t b);
void n_palette_set_color(int32_t colour, uint32_t r, uint32_t g, uint32_t b) { palette_set_color(colour, r, g, b); }
extern uint32_t spawn_in_view(uint32_t spot);
uint32_t n_spawn_in_view(uint32_t spot) { return spawn_in_view(spot); }
extern uint32_t spawn_in_view_x(uint32_t spot, uint32_t again);
uint32_t n_spawn_in_view_x(uint32_t spot, uint32_t again) { return spawn_in_view_x(spot, again); }
extern uint32_t sprite_list_2(uint32_t x, uint32_t y, uint32_t obj, uint32_t frame);
uint32_t n_sprite_list_2(uint32_t x, uint32_t y, uint32_t obj, uint32_t frame) { return sprite_list_2(x, y, obj, frame); }
