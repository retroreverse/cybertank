/* Target-derived initialized module data, emitted by Borland C. */
#include <stdio.h>
struct ct_session;
extern void init__infct(void);
struct btvblk;
#pragma option -a4
typedef struct { char * /* +0x00 */ name; void (* /* +0x04 */ fire)(); void (* /* +0x08 */ impact)(); int /* +0x0C */ max_ammo; int /* +0x10 */ range; int /* +0x14 */ reload_time; int /* +0x18 */ speed; int /* +0x1C */ blast_radius; int /* +0x20 */ flags; int /* +0x24 */ damage; long /* +0x28 */ price; } P4Weapon;
typedef struct { char * /* +0x00 */ name; int /* +0x04 */ weapon_banks; int /* +0x08 */ weight_limit; int /* +0x0C */ min_chassis; int /* +0x10 */ cargo_capacity; int /* +0x14 */ max_damage; int /* +0x18 */ unk_0x18; long /* +0x1C */ price; } Ct06Chassis;
struct chassis_type { char * /* +0x00 */ name; int /* +0x04 */ terrain_limit; int /* +0x08 */ top_speed; long /* +0x0C */ price; };
struct armor_type { char * /* +0x00 */ name; int /* +0x04 */ damage_bonus; int /* +0x08 */ immunity; long /* +0x0C */ price; };
struct fire_control { int /* +0x00 */ accuracy; int /* +0x04 */ target_range; int /* +0x08 */ sight_range; int /* +0x0C */ reliability; long /* +0x10 */ price; char * /* +0x14 */ next_name; };
struct fire_controls { struct fire_control /* +0x00 */ level[4]; int /* +0x60 */ accuracy; int /* +0x64 */ target_range; int /* +0x68 */ sight_range; int /* +0x6C */ reliability; long /* +0x70 */ price; };
struct defense_system { char * /* +0x00 */ name; int /* +0x04 */ timer; int /* +0x08 */ counter; int /* +0x0C */ unk_0x6C; long /* +0x10 */ price; char * /* +0x14 */ next_code; };
struct defense_systems { struct defense_system /* +0x00 */ system[4]; char * /* +0x60 */ name; int /* +0x64 */ timer; int /* +0x68 */ counter; int /* +0x6C */ unk_0x6C; long /* +0x70 */ price; };
struct tank_model { char * /* +0x00 */ name; int /* +0x04 */ hull; int /* +0x08 */ chassis; int /* +0x0C */ fire_control; int /* +0x10 */ armor; int /* +0x14 */ weapons[10]; int /* +0x3C */ systems[10]; long /* +0x64 */ price; int /* +0x68 */ spawn_chance; int /* +0x6C */ kill_score; };
typedef struct { char * /* +0x00 */ name; void (* /* +0x04 */ handler)(); int /* +0x08 */ key_required; int /* +0x0C */ privilege_required; int /* +0x10 */ allowed_status; } P05Command;
typedef struct { char * /* +0x00 */ name; int /* +0x04 */ message; } P05Help;
#pragma option -a1
#pragma option -a4
struct module {
    char /* +0x00 */ descrp[25];
    void (* /* +0x1C */ lonrou)(), (* /* +0x20 */ sttrou)(), (* /* +0x24 */ stsrou)(), (* /* +0x28 */ injrou)(), (* /* +0x2C */ lofrou)();
    void (* /* +0x30 */ huprou)(), (* /* +0x34 */ mcurou)(), (* /* +0x38 */ dlarou)(), (* /* +0x3C */ finrou)();
};
#pragma option -a1
extern void module_logon();
extern void module_input();
extern void module_status();
extern void module_hangup();
extern void module_midnight();
extern void module_delete_user();
extern void module_shutdown();
extern char str_lb_autocannon[];
extern void fire_direct();
extern void impact_not_a_missile();
extern char str_lb_x_autocannon[];
extern char str_gauss_rifle[];
extern char str_laser[];
extern char str_gatling_laser[];
extern char str_pulse_laser[];
extern char str_fusion_gun[];
extern char str_mauler[];
extern char str_lrm[];
extern void launch_missile();
extern void missile_impact();
extern char str_swarm_lrm[];
extern char str_streak_lrm[];
extern char str_fascam_lrm[];
extern char str_inferno_lrm[];
extern char str_lrm_harm[];
extern void launch_antiradar();
extern char str_streak_lrm_harm[];
extern char str_nuclear_warhead[];
extern void nuclear_impact();
extern char nt_pool_410334[];
extern char str_light_medium[];
extern char str_heavy_medium[];
extern char str_heavy[];
extern char str_very_heavy[];
extern char str_super_heavy[];
extern char str_wheels[];
extern char str_tracks[];
extern char str_legs[];
extern char str_air_cushion[];
extern char str_anti_gravity[];
extern char str_standard[];
extern char str_biphase_carbide[];
extern char str_advanced_armor_sloping[];
extern char str_reactive[];
extern char str_reflec[];
extern char str_ferro_fibrous[];
extern char str_endo_steel[];
extern char str_mark_i[];
extern char str_mark_ii[];
extern char str_mark_iii[];
extern char str_artemis_v[];
extern char str_hal_2000[];
extern char str_shi[];
extern char str_shield[];
extern char str_scr[];
extern char str_screen[];
extern char str_ams[];
extern char str_anti_missile_system[];
extern char str_ecm[];
extern char str_electronic_counter_measures[];
extern char str_holo[];
extern char str_hologram_generator[];
extern char str_explorer[];
extern char str_stealth_cruiser[];
extern char str_transport[];
extern char str_heavy_transport[];
extern char str_dueler[];
extern char str_omni_mech[];
extern char str_cybertank[];
extern char str_ogre[];
extern char str_seeker[];
extern char str_hunter_killer[];
extern char str_terminator[];
extern char str_brain[];
extern char str_destroyer[];
extern char str_overlord[];
extern char nt_pool_411050[];
extern void cmd_help();
extern char str_add[];
extern void cmd_add();
extern char str_ams_2[];
extern void cmd_antimissile();
extern char str_bank[];
extern void cmd_bank();
extern char str_build[];
extern void cmd_build();
extern char str_dcr[];
extern void cmd_damage_report();
extern char str_debug[];
extern void cmd_debug();
extern char str_display[];
extern void cmd_display();
extern char str_drop[];
extern void cmd_drop();
extern char str_e[];
extern void cmd_heading();
extern char str_ecm_2[];
extern void cmd_ecm();
extern char str_enc[];
extern void cmd_encrypt();
extern char str_fcr[];
extern void cmd_fire_control_report();
extern char str_fire[];
extern void cmd_fire();
extern char str_give[];
extern void cmd_give();
extern char str_helm[];
extern void cmd_helm();
extern char str_help[];
extern char str_holo_2[];
extern void cmd_hologram();
extern char str_icr[];
extern void cmd_incoming_report();
extern char str_jump[];
extern void cmd_jump();
extern char str_list[];
extern void cmd_list();
extern char str_load[];
extern void cmd_load();
extern char str_lrs[];
extern void cmd_long_range_scan();
extern char str_map[];
extern void cmd_map();
extern char str_n[];
extern char str_name[];
extern void cmd_name();
extern char str_ne[];
extern char str_nw[];
extern char str_quit[];
extern void cmd_quit();
extern char str_remove[];
extern void cmd_remove();
extern char str_repair[];
extern void cmd_repair();
extern char str_rpt[];
extern void cmd_report();
extern char str_scan[];
extern void cmd_scan();
extern char str_scr_2[];
extern void cmd_screen();
extern char str_se[];
extern char str_self[];
extern void cmd_self_destruct();
extern char str_send[];
extern void cmd_send();
extern char str_set[];
extern void cmd_set();
extern char str_shi_2[];
extern void cmd_shield();
extern char str_sight[];
extern void cmd_sight();
extern char str_silence[];
extern void cmd_silence();
extern char str_srs[];
extern void cmd_short_range_scan();
extern char str_sset[];
extern void cmd_sysop_set();
extern char str_survey[];
extern void cmd_survey();
extern char str_sw[];
extern char str_target[];
extern void cmd_target();
extern char str_top[];
extern void cmd_top();
extern char str_velocity[];
extern void cmd_velocity();
extern char str_who[];
extern void cmd_who();
extern char str_x[];
extern char str_1[];
extern char str_2[];
extern char str_3[];
extern char str_4[];
extern char str_5[];
extern char str_6[];
extern char str_7[];
extern char str_8[];
extern char str_9[];
extern char str_10[];
extern char str_11[];
extern char str_12[];
extern char str_13[];
extern char str_14[];
extern char str_16[];
extern char str_17[];
extern char str_18[];
extern char str_19[];
extern char str_20[];
extern char str_21[];
extern char str_23[];
extern char str_24[];
extern char str_26[];
extern char str_27[];
extern char str_28[];
extern char str_29[];
extern char str_30[];
extern char str_31[];
extern char str_32[];
extern char str_33[];
extern char str_34[];
extern char str_35[];
extern char str_36[];
extern char str_37[];
extern char str_38[];
extern char str_39[];
extern char str_40[];
extern char str_41[];
extern char str_42[];
extern char str_50[];
extern char str_51[];
extern char str_52[];
extern char str_53[];
extern char str_54[];
extern char str_55[];
extern char str_56[];
extern char str_57[];
extern char str_58[];
extern char str_59[];
extern char str_60[];
extern char str_61[];
extern char str_62[];
extern char str_63[];
extern char str_64[];
extern char str_65[];
extern char str_66[];
extern char str_67[];
extern char str_68[];
extern char str_add_2[];
extern char str_ams_3[];
extern char str_armor[];
extern char str_bank_2[];
extern char str_bui[];
extern char str_chassis[];
extern char str_dcr_2[];
extern char str_defenses[];
extern char str_dis[];
extern char str_drop_2[];
extern char str_ecm_3[];
extern char str_enc_2[];
extern char str_fcr_2[];
extern char str_fire_2[];
extern char str_general[];
extern char str_give_2[];
extern char str_helm_2[];
extern char str_help_2[];
extern char str_holo_3[];
extern char str_icr_2[];
extern char str_industry[];
extern char str_list_2[];
extern char str_load_2[];
extern char str_lrs_2[];
extern char str_map_2[];
extern char str_movement[];
extern char str_nam[];
extern char str_new[];
extern char str_nuc[];
extern char str_pop[];
extern char str_prov[];
extern char str_quick[];
extern char str_remove_2[];
extern char str_rep[];
extern char str_resource[];
extern char str_rpt_2[];
extern char str_sca[];
extern char str_score[];
extern char str_self_2[];
extern char str_sen[];
extern char str_set_2[];
extern char str_shi_3[];
extern char str_sig[];
extern char str_sil[];
extern char str_srs_2[];
extern char str_stra[];
extern char str_sur[];
extern char str_targ[];
extern char str_terrain[];
extern char str_topics[];
extern char str_top_2[];
extern char ct06_text_09dd[];
extern char str_vel[];
extern char str_weapons[];
extern char str_who_2[];

struct module ct_module = {"", module_logon, module_input, module_status, 0, 0, module_hangup, module_midnight, module_delete_user, module_shutdown};
char ct_midnight_log_file[20] = "INFCTDAY.TXT";
int ct_registered = 0;
int ct_expired = 0;
unsigned char ct_ad_counter = 0;
char nt_pool_40f195[10] = "grasslands";
char ct_title[] = "";
char str_green[] = "\033[32m";
char str_desert[4] = "dese";
char ct_read_mode[] = "rt";
char str_yellow[] = "\033[33m";
char str_forest[] = "forest";
char str_swamps[] = "swamps";
char str_cyan[] = "\033[36m";
char str_brokenlands[] = "brokenlands";
char str_water[] = "water";
char str_blue[] = "\033[34m";
char str_mountains[] = "mountains";
char str_magenta[] = "\033[35m";
char ct_module_file[] = "INFCT.MDF";
char ct_message_file[] = "INFCTMSG.MCV";
char ct_account_file[] = "INFCTUSR.DAT";
char ct_map_file[] = "INFCTMAP.DAT";
char ct_tank_file[] = "INFCTAFV.DAT";
char ct_memory_warning[] = "INFCT *WARNING*";
char ct_memory_detail[] = "LOW MEMORY WARNING";
char ct_write_mode[] = "wt";
char ct_log_error[20] = "INFCT - cannot open ";
char ct_transfer_format[] = "%s";
char ct_start_log1[] = "                 State of the Nations Report    \n";
char ct_start_log2[] = "                          %s             \n";
char ct_start_log3[] = 
    "               -------------------------------- \n"
    "\n";
char ct_start_log4[] = 
    "\n"
    "Military Intelligence\n"
    "\n";
char ct_general_module[] = "INFCT";
char ct_general_userid[] = "*INFCT PARAMETER RECORD*";
char ct_unregistered_warning[] = "CYBERTANK - DEMO VERSION";
char str_cybertank_demo_expired[] = "CYBERTANK -  DEMO EXPIRED";
char ct_version[] = "3.0";
char ct_no_history[] = "\rNothing to report at this time.\r";
char ct_newline[] = "\f";
char ct_no_manual[] = "\rPlayer's Manaul missing. Inform Sysop!\r";
char ct_no_help[] = "WINRPT report not found - inform sysop\r";
char ct_exit_command[] = "x";
char ct_unknown_type[] = "(custom)";
char ct_map_error[] = "map record not found. inform sysop\r";
char ct_midnight_start[] = "INFCT - Begin mcu";
char ct_reset_accounts[] = "INFCT - reset players";
char ct_update_worlds[] = "INFCT - Process prov";
char ct_world_log[] = 
    "\n"
    "Affairs of State\n"
    "\n";
char ct_update_accounts[] = "INFCT - update players";
char ct_account_log[] = 
    "\n"
    "Diplomatic Intelligence\n"
    "\n";
char ct_rank_gained_log[] = 
    "\n"
    "  %s has become a Superpower!\n";
char ct_rank_lost_log[] = 
    "\n"
    "  %s has lost the status of Superpower!\n";
char ct_credit_warning_log[] = 
    "\n"
    "  %s is in default on loans from the Global Bank!\n";
char ct_midnight_done[] = "INFCT - end mcu";
char ct_shortage_log[] = " %s people starved in %s under rule of %s\n";
char ct_unnamed[] = "a province";
char ct_status_log[] = " The people grow restless in %s under rule of %s\n";
char ct_owner_lost_log[] = " The people of %s have revolted against %s!\n";
char ct_purge_log1[] = 
    "\n"
    "***\n"
    "THIS UNREGISTERED VERSION IS RESET ONCE A WEEK\n";
char ct_purge_log2[] = "CONTACT ONE OF THESE COMPANIES TO REGISTER:\n";
char ct_purge_log3[] = "Infinetwork (301) 498-6352\n";
char nt_sender[] = "Sysop";
char nt_recipient[] = "IN:infinet@gcomm.com";
char nt_body[] = "* Expiration Notice *";
char nt_subject[18] = "Cybertank Demo";
P4Weapon ct_weapons[16] = {
    {str_lb_autocannon, fire_direct, impact_not_a_missile, 500, 2, 0, 0, 0, 1, 1, 5000},
    {str_lb_x_autocannon, fire_direct, impact_not_a_missile, 500, 4, 0, 0, 0, 1, 1, 15000},
    {str_gauss_rifle, fire_direct, impact_not_a_missile, 300, 8, 2, 0, 0, 1, 8, 25000},
    {str_laser, fire_direct, impact_not_a_missile, 700, 15, 3, 0, 0, 2, 3, 10000},
    {str_gatling_laser, fire_direct, impact_not_a_missile, 300, 8, 1, 0, 0, 2, 5, 25000},
    {str_pulse_laser, fire_direct, impact_not_a_missile, 200, 20, 5, 0, 0, 2, 15, 55000L},
    {str_fusion_gun, fire_direct, impact_not_a_missile, 10, 6, 5, 0, 0, 4, 20, 75000L},
    {str_mauler, fire_direct, impact_not_a_missile, 5, 3, 20, 0, 0, 8, 50, 95000L},
    {str_lrm, launch_missile, missile_impact, 300, 25, 5, 5, 5, 1, 15, 5000},
    {str_swarm_lrm, launch_missile, missile_impact, 500, 30, 0, 2, 1, 1, 3, 10000},
    {str_streak_lrm, launch_missile, missile_impact, 200, 30, 5, 15, 3, 1, 10, 10000},
    {str_fascam_lrm, launch_missile, missile_impact, 100, 20, 20, 7, 8, 1, 15, 15000},
    {str_inferno_lrm, launch_missile, missile_impact, 200, 30, 5, 5, 10, 8, 20, 95000L},
    {str_lrm_harm, launch_antiradar, missile_impact, 300, 25, 5, 5, 5, 1, 20, 10000},
    {str_streak_lrm_harm, launch_antiradar, missile_impact, 200, 30, 5, 15, 3, 1, 10, 20000},
    {str_nuclear_warhead, launch_missile, nuclear_impact, 0, 60, 20, 1, 50, 20, 250, 1000000L}
};
int weapon_count = 16;
char str_lb_autocannon[] = "LB Autocannon";
char str_lb_x_autocannon[] = "LB-X Autocannon";
char str_gauss_rifle[] = "Gauss Rifle";
char str_laser[] = "Laser";
char str_gatling_laser[] = "Gatling laser";
char str_pulse_laser[] = "Pulse Laser";
char str_fusion_gun[] = "Fusion Gun";
char str_mauler[] = "Mauler";
char str_lrm[] = "LRM";
char str_swarm_lrm[] = "Swarm LRM";
char str_streak_lrm[] = "Streak LRM";
char str_fascam_lrm[] = "FASCAM LRM";
char str_inferno_lrm[] = "Inferno LRM";
char str_lrm_harm[] = "LRM (HARM)";
char str_streak_lrm_harm[] = "Streak LRM (HARM)";
char str_nuclear_warhead[] = "Nuclear Warhead";
char ct_fatal_message[] = "SOMETHING CRAZY";
char map_log_format[] = "  Nuclear blast reported in province %d-%d, %s\n";
char coordinate_format[] = "%d-%d";
char name_format[] = "%s";
char capture_log_format[] = "  Province %s was captured by %s.\n";
char destroy_log_format[] = "  A factory in province %s was destroyed by %s.\n";
char supply1_name[] = "grain";
char supply2_name[] = "oil";
char supply3_name[12] = "minerals";
Ct06Chassis hulls[6] = {
    {nt_pool_410334, 2, 4, 0, 0, 60, 1, 10000},
    {str_light_medium, 2, 5, 0, 0, 75, 1, 15000},
    {str_heavy_medium, 3, 10, 1, 0, 80, 1, 25000},
    {str_heavy, 4, 10, 1, 0, 100, 1, 50000L},
    {str_very_heavy, 5, 10, 3, 0, 150, 1, 100000L},
    {str_super_heavy, 5, 10, 3, 0, 250, 2, 150000L}
};
struct chassis_type armors[5] = {
    {str_wheels, 2, 2, 5000},
    {str_tracks, 3, 2, 10000},
    {str_legs, 4, 1, 25000},
    {str_air_cushion, 5, 4, 75000L},
    {str_anti_gravity, 6, 5, 1000000L}
};
struct armor_type ct_armors[7] = {
    {str_standard, 2, 0, 0},
    {str_biphase_carbide, 2, 0, 10000},
    {str_advanced_armor_sloping, 2, 0, 15000},
    {str_reactive, 2, 1, 55000L},
    {str_reflec, 5, 2, 75000L},
    {str_ferro_fibrous, 2, 8, 55000L},
    {str_endo_steel, 7, 4, 95000L}
};
char *ct_skills = str_mark_i;
struct fire_controls p3_armor = {{{50, 15, 30, 75, 0, str_mark_ii}, {70, 30, 60, 80, 15000, str_mark_iii}, {90, 60, 120, 90, 30000, str_artemis_v}, {95, 100, 300, 90, 100000L, str_hal_2000}}, 100, 1000, 1000, 100, 1000000L};
char *ct_cloak = str_shi;
struct defense_systems p3_weapon_types = {{{str_shield, 0, 0, 0, 10000, str_scr}, {str_screen, 0, 0, 0, 50000L, str_ams}, {str_anti_missile_system, 0, 500, 0, 75000L, str_ecm}, {str_electronic_counter_measures, 0, 0, 0, 45000L, str_holo}}, str_hologram_generator, 25, 10, 0, 95000L};
struct tank_model ct_tank_types[14] = {
    {str_explorer, 1, 2, 0, 1, {3, -1, -1, -1, -1, -1, -1, -1, -1, -1}, {0, 3, -1, -1, -1, -1, -1, -1, -1, -1}, 0, 0, 75},
    {str_stealth_cruiser, 0, 3, 0, 0, {0, 1, -1, -1, -1, -1, -1, -1, -1, -1}, {0, 3, -1, -1, -1, -1, -1, -1, -1, -1}, 150000L, 0, 50},
    {str_transport, 4, 0, 0, 2, {0, -1, -1, -1, -1, -1, -1, -1, -1, -1}, {0, 3, -1, -1, -1, -1, -1, -1, -1, -1}, 185000L, 0, 10},
    {str_heavy_transport, 5, 1, 1, 2, {0, 4, -1, -1, -1, -1, -1, -1, -1, -1}, {0, 3, 2, -1, -1, -1, -1, -1, -1, -1}, 350000L, 0, 25},
    {str_dueler, 1, 3, 2, 2, {4, 10, 2, -1, -1, -1, -1, -1, -1, -1}, {1, 3, 2, -1, -1, -1, -1, -1, -1, -1}, 310000L, 0, 100},
    {str_omni_mech, 3, 2, 2, 3, {1, 2, 3, 8, 14, 9, -1, -1, -1, -1}, {1, 3, 2, -1, -1, -1, -1, -1, -1, -1}, 455000L, 0, 250},
    {str_cybertank, 4, 1, 3, 5, {2, 5, 6, 4, 12, 9, -1, -1, -1, -1}, {1, 3, 2, -1, -1, -1, -1, -1, -1, -1}, 785000L, 0, 500},
    {str_ogre, 5, 1, 4, 6, {2, 5, 6, 7, 14, 12, 9, 10, -1, -1}, {1, 3, 2, -1, -1, -1, -1, -1, -1, -1}, 1850000L, 0, 1000},
    {str_seeker, 3, 0, 2, 1, {1, 2, 3, 8, -1, -1, -1, -1, -1, -1}, {1, 2, -1, -1, -1, -1, -1, -1, -1, -1}, 10000, 35, 50},
    {str_hunter_killer, 3, 1, 2, 2, {1, 2, 4, 8, 9, -1, -1, -1, -1, -1}, {1, 2, -1, -1, -1, -1, -1, -1, -1, -1}, 20000, 75, 100},
    {str_terminator, 4, 2, 3, 3, {2, 5, 5, 6, 12, 14, -1, -1, -1, -1}, {1, 2, -1, -1, -1, -1, -1, -1, -1, -1}, 40000L, 80, 200},
    {str_brain, 4, 3, 4, 4, {2, 5, 5, 7, 6, 12, 14, 8, -1, -1}, {1, 2, 3, -1, -1, -1, -1, -1, -1, -1}, 150000L, 83, 500},
    {str_destroyer, 4, 3, 4, 4, {7, 7, 7, 7, 7, 7, 7, 7, 7, 7}, {1, 2, 3, -1, -1, -1, -1, -1, -1, -1}, 150000L, 84, 500},
    {str_overlord, 5, 4, 4, 6, {2, 10, 7, 6, 14, 5, 5, 12, 12, 14}, {1, 2, 3, -1, -1, -1, -1, -1, -1, -1}, 1000000L, 101, 1000}
};
char nt_pool_410334[] = "light";
char str_light_medium[] = "light medium";
char str_heavy_medium[] = "heavy medium";
char str_heavy[] = "heavy";
char str_very_heavy[] = "very heavy";
char str_super_heavy[] = "super heavy";
char str_wheels[] = "wheels";
char str_tracks[] = "tracks";
char str_legs[] = "legs";
char str_air_cushion[] = "air cushion";
char str_anti_gravity[] = "anti-gravity";
char str_standard[] = "standard";
char str_biphase_carbide[] = "biphase carbide";
char str_advanced_armor_sloping[] = "advanced armor sloping";
char str_reactive[] = "reactive";
char str_reflec[] = "reflec";
char str_ferro_fibrous[] = "ferro-fibrous";
char str_endo_steel[] = "endo-steel";
char str_mark_i[] = "Mark I";
char str_mark_ii[] = "Mark II";
char str_mark_iii[] = "Mark III";
char str_artemis_v[] = "Artemis V";
char str_hal_2000[] = "HAL 2000";
char str_shi[] = "SHI";
char str_shield[] = "Shield";
char str_scr[] = "SCR";
char str_screen[] = "Screen";
char str_ams[] = "AMS";
char str_anti_missile_system[] = "Anti-missile system";
char str_ecm[] = "ECM";
char str_electronic_counter_measures[] = "Electronic Counter Measures";
char str_holo[] = "HOLO";
char str_hologram_generator[] = "Hologram Generator";
char str_explorer[] = "Explorer";
char str_stealth_cruiser[] = "Stealth Cruiser";
char str_transport[] = "Transport";
char str_heavy_transport[] = "Heavy Transport";
char str_dueler[] = "Dueler";
char str_omni_mech[] = "Omni-Mech";
char str_cybertank[] = "Cybertank";
char str_ogre[] = "Ogre";
char str_seeker[] = "SEEKER";
char str_hunter_killer[] = "HUNTER KILLER";
char str_terminator[] = "TERMINATOR";
char str_brain[] = "BRAIN";
char str_destroyer[] = "DESTROYER";
char str_overlord[] = "OVERLORD";
char bad_state[] = "INFCT substate error\n";
char question_word[] = "?";
char help_word[] = "HELP";
char hidden_template_note[33] = "eeeewwwwwwwwww! Aren't we sneaky!";
char newline[] = "\r";
char bad_hull[] = "CYBERTANK. Install hull index %d too big";
char bad_engine[] = "CYBERTANK. Install armor index %d too big";
char bad_armor[] = "CYBERTANK. Install chassis index %d too big";
char bad_weapon[] = "MEGAWAR. Install weapon index %d too big";
char mount_format[] = "(%2d) ";
char empty_format[] = "(empty) ";
char accessory_format[] = "  %4s : %s\r";
char p3_bad_weapon[] = "CYBERTANK. Install defsys index %d too big";
char p3_weapon_format[] = "\r%s installed.\r\r";
char p3_bad_armor[] = "CYBERTANK. Install firecontrol index %d too big";
char p3_empty[] = "MECHANOID";
char p3_name_open[] = " (";
char p3_name_close[4] = ")";
int p3_buffer_index = 0;
char p4_north[] = "N";
char p4_northeast[1] = "N";
char p4_east[] = "E";
char p4_southeast[] = "SE";
char p4_south[] = "S";
char p4_southwest[1] = "S";
char p4_west[] = "W";
char p4_northwest[] = "NW";
char p4_unknown[] = "?";
char p4_combat_line[] = "  %s %s %s in combat.\n";
char p4_province_format[] = "province %d-%d";
char p4_string_format[] = "%s";
char p4_guard_line[] = "  Imperial Guard of %s repulsed an invasion by %s.\n";
char p4_army_line[] = "  Provincial Army of %s defeated raiding forces of %s.\n";
char p4_effortlessly[13] = "effortlessly ";
char p4_defeated[] = "defeated";
char p4_easily[] = "easily defeated";
char p4_handily[] = "handily defeated";
char p4_narrowly[] = "narrowly defeated";
char p4_barely[] = "barely defeated";
char p4_miraculously[] = "miraculously defeated";
char p4_db_error[34] = "db_getprv error. inform sysop\r";
int p05_directions[8] = {0, 45, 90, 135, 180, 225, 270, 315};
int p05_hazard_tick = 0;
char p4_direct_error[] = 
    "\r\r\r\r\rYOU FOUND THE OTHER BUG!\rCAPTURE THIS SCREEN AND SEND IT TO S"
    "YSOP!\r\r";
char p4_dispatch_error[] = "wpnidx=%d usrnum=%d\r\r";
char p4_area_error[] = 
    "\r\r\r\r\rYOU FOUND THE BUG!\rCAPTURE THIS SCREEN AND SEND IT TO SYSOP!\r"
    "\r";
char p4_armor_name[] = "hull";
char p05_error_current[] = "player null";
char p05_error_target[] = "hold targ = %d";
P05Command p05_commands[52] = {
    {nt_pool_411050, cmd_help, 0, 0, 1},
    {str_add, cmd_add, 0, 0, 1},
    {str_ams_2, cmd_antimissile, 0, 0, 0},
    {str_bank, cmd_bank, 1, 0, 1},
    {str_build, cmd_build, 0, 0, 1},
    {str_dcr, cmd_damage_report, 0, 0, 1},
    {str_debug, cmd_debug, 0, 1, 1},
    {str_display, cmd_display, 0, 0, 1},
    {str_drop, cmd_drop, 0, 0, 1},
    {str_e, cmd_heading, 0, 0, 1},
    {str_ecm_2, cmd_ecm, 0, 0, 0},
    {str_enc, cmd_encrypt, 0, 0, 1},
    {str_fcr, cmd_fire_control_report, 0, 0, 1},
    {str_fire, cmd_fire, 0, 0, 0},
    {str_give, cmd_give, 1, 0, 0},
    {str_helm, cmd_helm, 0, 0, 1},
    {str_help, cmd_help, 0, 0, 1},
    {str_holo_2, cmd_hologram, 1, 0, 0},
    {str_icr, cmd_incoming_report, 0, 0, 1},
    {str_jump, cmd_jump, 0, 1, 1},
    {str_list, cmd_list, 0, 0, 1},
    {str_load, cmd_load, 1, 0, 1},
    {str_lrs, cmd_long_range_scan, 0, 0, 1},
    {str_map, cmd_map, 0, 0, 1},
    {str_n, cmd_heading, 0, 0, 1},
    {str_name, cmd_name, 0, 0, 1},
    {str_ne, cmd_heading, 0, 0, 1},
    {str_nw, cmd_heading, 0, 0, 1},
    {str_quit, cmd_quit, 0, 0, 1},
    {str_remove, cmd_remove, 0, 0, 0},
    {str_repair, cmd_repair, 0, 0, 1},
    {str_rpt, cmd_report, 0, 0, 1},
    {str_ams_2 + 2, cmd_heading, 0, 0, 1},
    {str_scan, cmd_scan, 0, 0, 0},
    {str_scr_2, cmd_screen, 0, 0, 0},
    {str_se, cmd_heading, 0, 0, 1},
    {str_self, cmd_self_destruct, 0, 0, 0},
    {str_send, cmd_send, 0, 0, 1},
    {str_set, cmd_set, 0, 0, 1},
    {str_shi_2, cmd_shield, 0, 0, 0},
    {str_sight, cmd_sight, 0, 0, 0},
    {str_silence, cmd_silence, 0, 0, 1},
    {str_srs, cmd_short_range_scan, 0, 0, 1},
    {str_sset, cmd_sysop_set, 0, 0, 1},
    {str_survey, cmd_survey, 0, 0, 1},
    {str_sw, cmd_heading, 0, 0, 1},
    {str_target, cmd_target, 0, 0, 0},
    {str_top, cmd_top, 0, 0, 1},
    {str_velocity, cmd_velocity, 0, 0, 1},
    {str_nw + 1, cmd_heading, 0, 0, 1},
    {str_who, cmd_who, 0, 0, 1},
    {str_x, cmd_quit, 0, 0, 1}
};
P05Help p05_help[113] = {
    {str_1, 323},
    {str_2, 341},
    {str_3, 360},
    {str_4, 336},
    {str_5, 337},
    {str_6, 338},
    {str_7, 347},
    {str_8, 346},
    {str_9, 352},
    {str_10, 351},
    {str_11, 349},
    {str_12, 350},
    {str_13, 353},
    {str_14, 356},
    {str_16, 344},
    {str_17, 374},
    {str_18, 354},
    {str_19, 355},
    {str_20, 348},
    {str_21, 348},
    {str_23, 357},
    {str_24, 358},
    {str_26, 359},
    {str_27, 363},
    {str_28, 364},
    {str_29, 339},
    {str_30, 365},
    {str_31, 371},
    {str_32, 362},
    {str_33, 366},
    {str_34, 340},
    {str_35, 361},
    {str_36, 335},
    {str_37, 372},
    {str_38, 373},
    {str_39, 367},
    {str_40, 368},
    {str_41, 369},
    {str_42, 370},
    {str_50, 321},
    {str_51, 323},
    {str_52, 324},
    {str_53, 322},
    {str_54, 325},
    {str_55, 326},
    {str_56, 327},
    {str_57, 328},
    {str_58, 329},
    {str_59, 330},
    {str_60, 332},
    {str_61, 331},
    {str_62, 333},
    {str_63, 334},
    {str_64, 376},
    {str_65, 377},
    {str_66, 379},
    {str_67, 378},
    {str_68, 380},
    {str_add_2, 369},
    {str_ams_3, 357},
    {str_armor, 376},
    {str_bank_2, 340},
    {str_bui, 372},
    {str_chassis, 377},
    {str_dcr_2, 356},
    {str_defenses, 379},
    {str_dis, 352},
    {str_drop_2, 370},
    {str_ecm_3, 358},
    {str_enc_2, 337},
    {str_fcr_2, 355},
    {str_fire_2, 374},
    {str_general, 321},
    {str_give_2, 339},
    {str_helm_2, 360},
    {str_help_2, 363},
    {str_holo_3, 359},
    {str_icr_2, 353},
    {str_industry, 331},
    {str_list_2, 368},
    {str_load_2, 354},
    {str_lrs_2, 350},
    {str_map_2, 351},
    {str_movement, 323},
    {str_nam, 364},
    {str_new, 329},
    {str_nuc, 327},
    {str_pop, 333},
    {str_prov, 330},
    {str_quick, 328},
    {str_remove_2, 373},
    {str_rep, 367},
    {str_resource, 332},
    {str_rpt_2, 371},
    {str_sca, 347},
    {str_score, 325},
    {str_self_2, 365},
    {str_sen, 336},
    {str_set_2, 335},
    {str_shi_3, 348},
    {str_sig, 346},
    {str_sil, 338},
    {str_srs_2, 349},
    {str_stra, 322},
    {str_sur, 361},
    {str_targ, 344},
    {str_terrain, 324},
    {str_topics, 320},
    {str_top_2, 362},
    {ct06_text_09dd, 334},
    {str_vel, 341},
    {str_weapons, 378},
    {str_who_2, 366}
};
char nt_pool_411050[] = "?";
char str_add[] = "add";
char str_ams_2[] = "ams";
char str_bank[] = "bank";
char str_build[] = "build";
char str_dcr[] = "dcr";
char str_debug[] = "debug";
char str_display[] = "display";
char str_drop[] = "drop";
char str_e[] = "e";
char str_ecm_2[] = "ecm";
char str_enc[] = "enc";
char str_fcr[] = "fcr";
char str_fire[] = "fire";
char str_give[] = "give";
char str_helm[] = "helm";
char str_help[] = "help";
char str_holo_2[] = "holo";
char str_icr[] = "icr";
char str_jump[] = "jump";
char str_list[] = "list";
char str_load[] = "load";
char str_lrs[] = "lrs";
char str_map[] = "map";
char str_n[] = "n";
char str_name[] = "name";
char str_ne[] = "ne";
char str_nw[] = "nw";
char str_quit[] = "quit";
char str_remove[] = "remove";
char str_repair[] = "repair";
char str_rpt[] = "rpt";
char str_scan[] = "scan";
char str_scr_2[] = "scr";
char str_se[] = "se";
char str_self[] = "self";
char str_send[] = "send";
char str_set[] = "set";
char str_shi_2[] = "shi";
char str_sight[] = "sight";
char str_silence[] = "silence";
char str_srs[] = "srs";
char str_sset[] = "sset";
char str_survey[] = "survey";
char str_sw[] = "sw";
char str_target[] = "target";
char str_top[] = "top";
char str_velocity[] = "velocity";
char str_who[] = "who";
char str_x[] = "x";
char str_1[] = "1";
char str_2[] = "2";
char str_3[] = "3";
char str_4[] = "4";
char str_5[] = "5";
char str_6[] = "6";
char str_7[] = "7";
char str_8[] = "8";
char str_9[] = "9";
char str_10[] = "10";
char str_11[] = "11";
char str_12[] = "12";
char str_13[] = "13";
char str_14[] = "14";
char str_16[] = "16";
char str_17[] = "17";
char str_18[] = "18";
char str_19[] = "19";
char str_20[] = "20";
char str_21[] = "21";
char str_23[] = "23";
char str_24[] = "24";
char str_26[] = "26";
char str_27[] = "27";
char str_28[] = "28";
char str_29[] = "29";
char str_30[] = "30";
char str_31[] = "31";
char str_32[] = "32";
char str_33[] = "33";
char str_34[] = "34";
char str_35[] = "35";
char str_36[] = "36";
char str_37[] = "37";
char str_38[] = "38";
char str_39[] = "39";
char str_40[] = "40";
char str_41[] = "41";
char str_42[] = "42";
char str_50[] = "50";
char str_51[] = "51";
char str_52[] = "52";
char str_53[] = "53";
char str_54[] = "54";
char str_55[] = "55";
char str_56[] = "56";
char str_57[] = "57";
char str_58[] = "58";
char str_59[] = "59";
char str_60[] = "60";
char str_61[] = "61";
char str_62[] = "62";
char str_63[] = "63";
char str_64[] = "64";
char str_65[] = "65";
char str_66[] = "66";
char str_67[] = "67";
char str_68[] = "68";
char str_add_2[] = "ADD";
char str_ams_3[2] = "AM";
char ct06_text_08de[] = "S";
char str_armor[] = "ARMOR";
char str_bank_2[] = "BANK";
char str_bui[] = "BUI";
char str_chassis[] = "CHASSIS";
char str_dcr_2[] = "DCR";
char str_defenses[] = "DEFENSES";
char str_dis[] = "DIS";
char str_drop_2[] = "DROP";
char str_ecm_3[] = "ECM";
char str_enc_2[] = "ENC";
char str_fcr_2[] = "FCR";
char str_fire_2[3] = "FIR";
char ct06_text_091c[] = "E";
char str_general[] = "GENERAL";
char str_give_2[] = "GIVE";
char str_helm_2[] = "HELM";
char str_help_2[] = "HELP";
char str_holo_3[] = "HOLO";
char str_icr_2[] = "ICR";
char str_industry[] = "INDUSTRY";
char str_list_2[] = "LIST";
char str_load_2[] = "LOAD";
char str_lrs_2[] = "LRS";
char str_map_2[] = "MAP";
char str_movement[] = "MOVEMENT";
char str_nam[] = "NAM";
char str_new[2] = "NE";
char ct06_text_0968[] = "W";
char str_nuc[] = "NUC";
char str_pop[] = "POP";
char str_prov[] = "PROV";
char str_quick[] = "QUICK";
char str_remove_2[] = "REMOVE";
char str_rep[] = "REP";
char str_resource[] = "RESOURCE";
char str_rpt_2[] = "RPT";
char str_sca[] = "SCA";
char str_score[] = "SCORE";
char str_self_2[] = "SELF";
char str_sen[2] = "SE";
char ct06_text_09a6[] = "N";
char str_set_2[] = "SET";
char str_shi_3[] = "SHI";
char str_sig[] = "SIG";
char str_sil[] = "SIL";
char str_srs_2[] = "SRS";
char str_stra[] = "STRA";
char str_sur[] = "SUR";
char str_targ[] = "TARG";
char str_terrain[] = "TERRAIN";
char str_topics[] = "TOPICS";
char str_top_2[] = "TOP";
char ct06_text_09dd[] = "TROOPS";
char str_vel[] = "VEL";
char str_weapons[] = "WEAPONS";
char str_who_2[] = "WHO";
char p05_word_tank[] = "AFV";
char p05_word_map[] = "PROVINCE";
char p05_word_account[] = "NATION";
char p05_word_balance[] = "ACCOUNT";
char p05_word_deposit[] = "BORROW";
char p05_word_withdraw[] = "REPAY";
char p05_word_list[] = "PROVINCES";
char p05_word_active[] = "Superpower";
char p05_word_inactive[] = "Minor Power";
char p05_word_enable[] = "START";
char p05_word_disable[] = "STOP";
char nt_text_411351[] = "unknown allegiance";
char ct06_text_0a5c[13] = "Turning north";
char text_a69[] = "\r";
char ct06_text_0a6b[] = "Turning south\r";
char ct06_text_0a7a[] = "Turning east\r";
char ct06_text_0a88[] = "Turning west\r";
char ct06_text_0a96[] = "NE";
char ct06_text_0a99[] = "Turning northeast\r";
char ct06_text_0aac[] = "NW";
char ct06_text_0aaf[] = "Turning northwest\r";
char ct06_text_0ac2[] = "SE";
char ct06_text_0ac5[] = "Turning southeast\r";
char ct06_text_0ad8[] = "SW";
char ct06_text_0adb[] = "Turning southwest\r";
char ct06_text_0aee[] = "\263";
char ct06_text_0af0[] = "~~";
char ct06_text_0af3[] = "%c";
char ct06_text_0af6[] = "\033[37m%c";
char ct06_text_0afe[] = "\263\r";
char ct06_text_0b0d[] = "%s";
char ct06_text_0b10[] = "<no one>";
char ct06_text_0b19[] = "Fortified";
char ct06_text_0b23[] = "Open Field";
char ct06_text_0b2e[] = "Strategic";
char ct06_text_0b38[] = "Normal";
char ct06_text_0b3f[] = "poor";
char ct06_text_0b44[] = "adequate";
char ct06_text_0b4d[] = "good";
char ct06_text_0b52[] = "superior";
char ct06_text_0b5b[] = "unknown";
char ct06_text_0b63[] = "Barren";
char ct06_text_0b6a[] = "Insignificant";
char ct06_text_0b78[] = "Sparse";
char ct06_text_0b7f[] = "Light";
char ct06_text_0b85[] = "Moderate";
char ct06_text_0b8e[] = "Heavy";
char ct06_text_0b94[] = "Vast";
char ct06_text_0b99[] = "Immense";
char ct06_text_0ba1[] = "Apocalyptic";
char ct06_text_0bad[] = "RESOURCES";
char ct06_text_0bb7[] = "ZONE";
char ct06_text_0bbc[14] = "Province Zone ";
char ct06_text_0bca[9] = "%d-%d %d-";
char ct06_text_0bd3[] = "%d";
char ct06_text_0bd6[] = "(unknown)";
char str_map_border[] = "\263\n";
char ct06_text_0be3[] = "none";
char ct06_text_0be8[] = "n/a";
char ct06_text_0bec[] = "Heat Buildup: %s  Ammo bins remaining: %d";
char nt_text_411512[] = "light";
char nt_text_411518[] = "moderate";
char nt_text_411521[] = "heavy";
char nt_text_411527[] = "severe";
char ct_critical[] = "critical";
char nt_text_411537[] = "cool";
char nt_text_41153c[] = "normal";
char nt_text_411543[] = "warm";
char nt_text_411548[] = "hot";
char nt_text_41154c[] = "overheated";
char fmt_heading[] = "(turning %s)";
char fmt_slower[] = "(accelerating to %d)";
char fmt_faster[] = "(decelerating to %d)";
char fmt_stopped[] = "(under repair)";
char missing_map[] = "ntf\r";
char token_first_site[] = "CAPITAL";
char free_site_text[] = "0 - your first Capital is Free";
char token_second_site[] = "FACTORY";
char token_amount[] = "TROOPMAX";
char token_farming[] = "FARMING";
char token_refining[] = "REFINING";
char token_mining[] = "MINE";
char token_growth[] = "POPULATION";
char token_tax[] = "TAX";
char token_levy[] = "LEVY";
char token_guard[] = "GUARD";
char token_formation[] = "FORMATION";
char token_attack_mode[] = "ATTACK";
char text_d1f[] = "say wha\r";
char text_d28[] = "debug parms:\r m=mechs\r a=afv\r p=player\r";
char text_d50[] = "%d) %s trgtype=%d target=%d whohitu=%d currhits=%d\r";
char text_d84[] = "PLAYER RECORD:\r";
char text_d94[] = "  userid: %s\r";
char text_da2[] = "  nation: %s\r";
char text_db0[] = "  score:  %s\r";
char text_dbe[] = "  rscore: %s\r";
char text_dcc[] = "  cscore: %s\r";
char text_dda[] = "  cash:   %s\r";
char text_de8[] = "  kills:  %d\r";
char text_df6[] = "  totpop: %d\r";
char text_e04[] = "  flags = %d\r";
char text_e12[] = "  highafvid = %d\r";
char text_e24[] = "AFV RECORD\r";
char text_e30[] = "     id   = %d\r";
char text_e40[] = "     name = %s\r";
char text_e50[] = "     type = %d\r";
char text_e60[] = "     hull = %d\r";
char text_e70[] = "     chassis = %d\r";
char text_e83[] = "     firectl = %d\r";
char text_e96[] = "     armor = %d\r";
char text_ea7[] = "     heading   = %d  heading2b = %d\r";
char text_ecc[] = "     speed     = %d  speed2b   = %d\r";
char text_ef1[] = "     topspd: %d\r";
char text_f02[] = "     maxhits: %d\r";
char text_f14[] = "     curhits: %d\r";
char text_f26[] = "     prow = %d  pcol = %d\r";
char text_f41[] = "     hrow = %d  hcol = %d\r";
char text_f5c[] = "     weapon banks    flags  wpnidx  damage  rof  loadtmr   ammo\r";
char text_f9d[] = "       Bank %d:        %d      %d      %d         %d     %d        %d\r";
char text_fe4[] = "defsys ";
char text_fec[] = " %d: tmr=%d ctr=%d  ";
char text_1001[] = " absafv_x = %d,  abafvs_y = %d\r";
char text_1021[] = "  whohitu = %d\r";
char text_1031[] = "  homing\r";
char text_103b[] = "    %d) wpnidx=%d  whofired=%d  dist2imp=%d\r";
char text_1068[] = "  guided\r";
char text_1072[] = "    %d) wpnidx=%d  dist2imp=%d\r";
char token_limit[] = "PEOPLE";
char token_capacity[] = "AGG";
char token_balance[] = "score";
char token_flag[9] = "super";
/* Recovered uninitialized module data. */
int ct_world_size;
struct ct_session *ct_sessions;
struct ct_session *ct_current;
struct ct_session *ct_other;
int ct_ads_enabled;
int ct_ad_frequency;
int ct_ranking_enabled;
int ct_credit_rate;
long ct_start_credits;
long ct_give_minimum_balance;
long ct_bank_loan_limit;
long ct_bank_total_limit;
int ct_interest;
long ct_credit_limit;
int ct_max_tanks;
int ct_top_player_count;
long ct_rank_threshold;
int ct_extra_sessions;
int ct_hunt_range;
int ct_hunt_minimum_kills;
int ct_hunt_in_packs;
int ct_hunt_gang_up;
int ct_max_factories;
long ct_factory_cost;
long ct_capital_cost;
int ct_shield_absorption;
int ct_screen_absorption;
int ct_ams_intercept_chance;
int ct_production_cost;
int ct_use_color;
int ct_spawn_enabled;
int ct_spawn_x;
int ct_spawn_y;
char *ct_history_file;
char *ct_help_file;
char *ct_manual_file;
void *ct_messages;
FILE *ct_log;
FILE *ct_previous_log[2];
struct btvblk *ct_accounts;
struct btvblk *ct_maps;
struct btvblk *ct_tanks;
char event_text[80];
char ct06_buffer2[80];
int ct_module_number;
FILE *ct_downloads[256];
char ct_transfer[239];
char *ct_module_key;
