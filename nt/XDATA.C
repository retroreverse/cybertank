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
    char /* +0x00 */ descrp[25];  /* Descrp */
    void (* /* +0x1C */ lonrou)(), (* /* +0x20 */ sttrou)(), (* /* +0x24 */ stsrou)(), (* /* +0x28 */ injrou)(), (* /* +0x2C */ lofrou)(); /* Lonrou */
    void (* /* +0x30 */ huprou)(), (* /* +0x34 */ mcurou)(), (* /* +0x38 */ dlarou)(), (* /* +0x3C */ finrou)(); /* Huprou */
};
#pragma option -a1
extern void module_logon();
extern void module_input();
extern void module_status();
extern void module_hangup();
extern void module_midnight();
extern void module_delete_user();
extern void module_shutdown();
extern char str_lb_autocannon[];  /* Lb autocannon text */
extern void fire_direct();
extern void impact_not_a_missile();
extern char str_lb_x_autocannon[]; /* Lb x autocannon text */
extern char str_gauss_rifle[];    /* Gauss rifle text */
extern char str_laser[];          /* Laser text */
extern char str_gatling_laser[];  /* Gatling laser text */
extern char str_pulse_laser[];    /* Pulse laser text */
extern char str_fusion_gun[];     /* Fusion gun text */
extern char str_mauler[];         /* Mauler text */
extern char str_lrm[];            /* Lrm text */
extern void launch_missile();
extern void missile_impact();
extern char str_swarm_lrm[];      /* Swarm lrm text */
extern char str_streak_lrm[];     /* Streak lrm text */
extern char str_fascam_lrm[];     /* Fascam lrm text */
extern char str_inferno_lrm[];    /* Inferno lrm text */
extern char str_lrm_harm[];       /* Lrm harm text */
extern void launch_antiradar();
extern char str_streak_lrm_harm[]; /* Streak lrm harm text */
extern char str_nuclear_warhead[]; /* Nuclear warhead text */
extern void nuclear_impact();
extern char nt_pool_410334[];     /* Pooled literal at 410334 */
extern char str_light_medium[];   /* Light medium text */
extern char str_heavy_medium[];   /* Heavy medium text */
extern char str_heavy[];          /* Heavy text */
extern char str_very_heavy[];     /* Very heavy text */
extern char str_super_heavy[];    /* Super heavy text */
extern char str_wheels[];         /* Wheels text */
extern char str_tracks[];         /* Tracks text */
extern char str_legs[];           /* Legs text */
extern char str_air_cushion[];    /* Air cushion text */
extern char str_anti_gravity[];   /* Anti gravity text */
extern char str_standard[];       /* Standard text */
extern char str_biphase_carbide[]; /* Biphase carbide text */
extern char str_advanced_armor_sloping[]; /* Advanced armor sloping text */
extern char str_reactive[];       /* Reactive text */
extern char str_reflec[];         /* Reflec text */
extern char str_ferro_fibrous[];  /* Ferro fibrous text */
extern char str_endo_steel[];     /* Endo steel text */
extern char str_mark_i[];         /* Mark i text */
extern char str_mark_ii[];        /* Mark ii text */
extern char str_mark_iii[];       /* Mark iii text */
extern char str_artemis_v[];      /* Artemis v text */
extern char str_hal_2000[];       /* Hal 2000 text */
extern char str_shi[];            /* Shi text */
extern char str_shield[];         /* Shield text */
extern char str_scr[];            /* Screen text */
extern char str_screen[];         /* Screen text */
extern char str_ams[];            /* Ams text */
extern char str_anti_missile_system[]; /* Anti missile system text */
extern char str_ecm[];            /* Ecm text */
extern char str_electronic_counter_measures[]; /* Electronic counter measures text */
extern char str_holo[];           /* Holo text */
extern char str_hologram_generator[]; /* Hologram generator text */
extern char str_explorer[];       /* Explorer text */
extern char str_stealth_cruiser[]; /* Stealth cruiser text */
extern char str_transport[];      /* Transport text */
extern char str_heavy_transport[]; /* Heavy transport text */
extern char str_dueler[];         /* Dueler text */
extern char str_omni_mech[];      /* Omni mech text */
extern char str_cybertank[];      /* Cybertank text */
extern char str_ogre[];           /* Ogre text */
extern char str_seeker[];         /* Seeker text */
extern char str_hunter_killer[];  /* Hunter killer text */
extern char str_terminator[];     /* Terminator text */
extern char str_brain[];          /* Brain text */
extern char str_destroyer[];      /* Destroyer text */
extern char str_overlord[];       /* Overlord text */
extern char nt_pool_411050[];     /* Pooled literal at 411050 */
extern void cmd_help();
extern char str_add[];            /* Add text */
extern void cmd_add();
extern char str_ams_2[];          /* Ams 2 text */
extern void cmd_antimissile();
extern char str_bank[];           /* Bank text */
extern void cmd_bank();
extern char str_build[];          /* Build text */
extern void cmd_build();
extern char str_dcr[];            /* Dcr text */
extern void cmd_damage_report();
extern char str_debug[];          /* Debug text */
extern void cmd_debug();
extern char str_display[];        /* Display text */
extern void cmd_display();
extern char str_drop[];           /* Drop text */
extern void cmd_drop();
extern char str_e[];              /* E text */
extern void cmd_heading();
extern char str_ecm_2[];          /* Ecm 2 text */
extern void cmd_ecm();
extern char str_enc[];            /* Enc text */
extern void cmd_encrypt();
extern char str_fcr[];            /* Fcr text */
extern void cmd_fire_control_report();
extern char str_fire[];           /* Fire text */
extern void cmd_fire();
extern char str_give[];           /* Give text */
extern void cmd_give();
extern char str_helm[];           /* Helm text */
extern void cmd_helm();
extern char str_help[];           /* Help text */
extern char str_holo_2[];         /* Holo 2 text */
extern void cmd_hologram();
extern char str_icr[];            /* Icr text */
extern void cmd_incoming_report();
extern char str_jump[];           /* Jump text */
extern void cmd_jump();
extern char str_list[];           /* List text */
extern void cmd_list();
extern char str_load[];           /* Load text */
extern void cmd_load();
extern char str_lrs[];            /* Lrs text */
extern void cmd_long_range_scan();
extern char str_map[];            /* Map text */
extern void cmd_map();
extern char str_n[];              /* N text */
extern char str_name[];           /* Name text */
extern void cmd_name();
extern char str_ne[];             /* Ne text */
extern char str_nw[];             /* Nw text */
extern char str_quit[];           /* Quit text */
extern void cmd_quit();
extern char str_remove[];         /* Remove text */
extern void cmd_remove();
extern char str_repair[];         /* Repair text */
extern void cmd_repair();
extern char str_rpt[];            /* Rpt text */
extern void cmd_report();
extern char str_scan[];           /* Scan text */
extern void cmd_scan();
extern char str_scr_2[];          /* Screen 2 text */
extern void cmd_screen();
extern char str_se[];             /* Se text */
extern char str_self[];           /* Self text */
extern void cmd_self_destruct();
extern char str_send[];           /* Send text */
extern void cmd_send();
extern char str_set[];            /* Set text */
extern void cmd_set();
extern char str_shi_2[];          /* Shi 2 text */
extern void cmd_shield();
extern char str_sight[];          /* Sight text */
extern void cmd_sight();
extern char str_silence[];        /* Silence text */
extern void cmd_silence();
extern char str_srs[];            /* Srs text */
extern void cmd_short_range_scan();
extern char str_sset[];           /* Sset text */
extern void cmd_sysop_set();
extern char str_survey[];         /* Survey text */
extern void cmd_survey();
extern char str_sw[];             /* Sw text */
extern char str_target[];         /* Target text */
extern void cmd_target();
extern char str_top[];            /* Top text */
extern void cmd_top();
extern char str_velocity[];       /* Velocity text */
extern void cmd_velocity();
extern char str_who[];            /* Who text */
extern void cmd_who();
extern char str_x[];              /* X text */
extern char str_1[];              /* 1 text */
extern char str_2[];              /* 2 text */
extern char str_3[];              /* 3 text */
extern char str_4[];              /* 4 text */
extern char str_5[];              /* 5 text */
extern char str_6[];              /* 6 text */
extern char str_7[];              /* 7 text */
extern char str_8[];              /* 8 text */
extern char str_9[];              /* 9 text */
extern char str_10[];             /* 10 text */
extern char str_11[];             /* 11 text */
extern char str_12[];             /* 12 text */
extern char str_13[];             /* 13 text */
extern char str_14[];             /* 14 text */
extern char str_16[];             /* 16 text */
extern char str_17[];             /* 17 text */
extern char str_18[];             /* 18 text */
extern char str_19[];             /* 19 text */
extern char str_20[];             /* 20 text */
extern char str_21[];             /* 21 text */
extern char str_23[];             /* 23 text */
extern char str_24[];             /* 24 text */
extern char str_26[];             /* 26 text */
extern char str_27[];             /* 27 text */
extern char str_28[];             /* 28 text */
extern char str_29[];             /* 29 text */
extern char str_30[];             /* 30 text */
extern char str_31[];             /* 31 text */
extern char str_32[];             /* 32 text */
extern char str_33[];             /* 33 text */
extern char str_34[];             /* 34 text */
extern char str_35[];             /* 35 text */
extern char str_36[];             /* 36 text */
extern char str_37[];             /* 37 text */
extern char str_38[];             /* 38 text */
extern char str_39[];             /* 39 text */
extern char str_40[];             /* 40 text */
extern char str_41[];             /* 41 text */
extern char str_42[];             /* 42 text */
extern char str_50[];             /* 50 text */
extern char str_51[];             /* 51 text */
extern char str_52[];             /* 52 text */
extern char str_53[];             /* 53 text */
extern char str_54[];             /* 54 text */
extern char str_55[];             /* 55 text */
extern char str_56[];             /* 56 text */
extern char str_57[];             /* 57 text */
extern char str_58[];             /* 58 text */
extern char str_59[];             /* 59 text */
extern char str_60[];             /* 60 text */
extern char str_61[];             /* 61 text */
extern char str_62[];             /* 62 text */
extern char str_63[];             /* 63 text */
extern char str_64[];             /* 64 text */
extern char str_65[];             /* 65 text */
extern char str_66[];             /* 66 text */
extern char str_67[];             /* 67 text */
extern char str_68[];             /* 68 text */
extern char str_add_2[];          /* Add 2 text */
extern char str_ams_3[];          /* Ams 3 text */
extern char str_armor[];          /* Armor text */
extern char str_bank_2[];         /* Bank 2 text */
extern char str_bui[];            /* Bui text */
extern char str_chassis[];        /* Chassis text */
extern char str_dcr_2[];          /* Dcr 2 text */
extern char str_defenses[];       /* Defenses text */
extern char str_dis[];            /* Dis text */
extern char str_drop_2[];         /* Drop 2 text */
extern char str_ecm_3[];          /* Ecm 3 text */
extern char str_enc_2[];          /* Enc 2 text */
extern char str_fcr_2[];          /* Fcr 2 text */
extern char str_fire_2[];         /* Fire 2 text */
extern char str_general[];        /* General text */
extern char str_give_2[];         /* Give 2 text */
extern char str_helm_2[];         /* Helm 2 text */
extern char str_help_2[];         /* Help 2 text */
extern char str_holo_3[];         /* Holo 3 text */
extern char str_icr_2[];          /* Icr 2 text */
extern char str_industry[];       /* Industry text */
extern char str_list_2[];         /* List 2 text */
extern char str_load_2[];         /* Load 2 text */
extern char str_lrs_2[];          /* Lrs 2 text */
extern char str_map_2[];          /* Map 2 text */
extern char str_movement[];       /* Movement text */
extern char str_nam[];            /* Nam text */
extern char str_new[];            /* New text */
extern char str_nuc[];            /* Nuc text */
extern char str_pop[];            /* Pop text */
extern char str_prov[];           /* Prov text */
extern char str_quick[];          /* Quick text */
extern char str_remove_2[];       /* Remove 2 text */
extern char str_rep[];            /* Rep text */
extern char str_resource[];       /* Resource text */
extern char str_rpt_2[];          /* Rpt 2 text */
extern char str_sca[];            /* Sca text */
extern char str_score[];          /* Score text */
extern char str_self_2[];         /* Self 2 text */
extern char str_sen[];            /* Sen text */
extern char str_set_2[];          /* Set 2 text */
extern char str_shi_3[];          /* Shi 3 text */
extern char str_sig[];            /* Sig text */
extern char str_sil[];            /* Sil text */
extern char str_srs_2[];          /* Srs 2 text */
extern char str_stra[];           /* Stra text */
extern char str_sur[];            /* Sur text */
extern char str_targ[];           /* Targ text */
extern char str_terrain[];        /* Terrain text */
extern char str_topics[];         /* Topics text */
extern char str_top_2[];          /* Top 2 text */
extern char ct06_text_09dd[];     /* Text pool offset 0x09DD */
extern char str_vel[];            /* Vel text */
extern char str_weapons[];        /* Weapons text */
extern char str_who_2[];          /* Who 2 text */

struct module ct_module = {"", module_logon, module_input, module_status, 0, 0, module_hangup, module_midnight, module_delete_user, module_shutdown}; /* Module */
char ct_midnight_log_file[20] = "INFCTDAY.TXT"; /* Midnight log file */
int ct_registered = 0;            /* Module registration status */
int ct_expired = 0;               /* Expired */
unsigned char ct_ad_counter = 0;  /* Ad counter */
char nt_pool_40f195[10] = "grasslands"; /* Pooled literal at 40f195 */
char ct_title[] = "";             /* Title */
char str_green[] = "\033[32m";    /* Green text */
char str_desert[4] = "dese";      /* Desert text */
char ct_read_mode[] = "rt";       /* Read mode */
char str_yellow[] = "\033[33m";   /* Yellow text */
char str_forest[] = "forest";     /* Forest text */
char str_swamps[] = "swamps";     /* Swamps text */
char str_cyan[] = "\033[36m";     /* Cyan text */
char str_brokenlands[] = "brokenlands"; /* Brokenlands text */
char str_water[] = "water";       /* Water text */
char str_blue[] = "\033[34m";     /* Blue text */
char str_mountains[] = "mountains"; /* Mountains text */
char str_magenta[] = "\033[35m";  /* Magenta text */
char ct_module_file[] = "INFCT.MDF"; /* Module file */
char ct_message_file[] = "INFCTMSG.MCV"; /* Message file */
char ct_account_file[] = "INFCTUSR.DAT"; /* Account file */
char ct_map_file[] = "INFCTMAP.DAT"; /* Map file */
char ct_tank_file[] = "INFCTAFV.DAT"; /* Tank file */
char ct_memory_warning[] = "INFCT *WARNING*"; /* Memory warning */
char ct_memory_detail[] = "LOW MEMORY WARNING"; /* Memory detail */
char ct_write_mode[] = "wt";      /* Write mode */
char ct_log_error[20] = "INFCT - cannot open "; /* Log error */
char ct_transfer_format[] = "%s"; /* Transfer format */
char ct_start_log1[] = "                 State of the Nations Report    \n"; /* Start log1 */
char ct_start_log2[] = "                          %s             \n"; /* Start log2 */
char ct_start_log3[] =            /* Start log3 */
    "               -------------------------------- \n"
    "\n";
char ct_start_log4[] =            /* Start log4 */
    "\n"
    "Military Intelligence\n"
    "\n";
char ct_general_module[] = "INFCT"; /* General module */
char ct_general_userid[] = "*INFCT PARAMETER RECORD*"; /* General userid */
char ct_unregistered_warning[] = "CYBERTANK - DEMO VERSION"; /* Unregistered warning */
char str_cybertank_demo_expired[] = "CYBERTANK -  DEMO EXPIRED"; /* Cybertank demo expired text */
char ct_version[] = "3.0";        /* Version */
char ct_no_history[] = "\rNothing to report at this time.\r"; /* No history */
char ct_newline[] = "\f";         /* Newline */
char ct_no_manual[] = "\rPlayer's Manaul missing. Inform Sysop!\r"; /* No manual */
char ct_no_help[] = "WINRPT report not found - inform sysop\r"; /* No help */
char ct_exit_command[] = "x";     /* Exit command */
char ct_unknown_type[] = "(custom)"; /* Unknown type */
char ct_map_error[] = "map record not found. inform sysop\r"; /* Map error */
char ct_midnight_start[] = "INFCT - Begin mcu"; /* Midnight start */
char ct_reset_accounts[] = "INFCT - reset players"; /* Reset accounts */
char ct_update_worlds[] = "INFCT - Process prov"; /* Update worlds */
char ct_world_log[] =             /* World log */
    "\n"
    "Affairs of State\n"
    "\n";
char ct_update_accounts[] = "INFCT - update players"; /* Update accounts */
char ct_account_log[] =           /* Account log */
    "\n"
    "Diplomatic Intelligence\n"
    "\n";
char ct_rank_gained_log[] =       /* Rank gained log */
    "\n"
    "  %s has become a Superpower!\n";
char ct_rank_lost_log[] =         /* Rank lost log */
    "\n"
    "  %s has lost the status of Superpower!\n";
char ct_credit_warning_log[] =    /* Credit warning log */
    "\n"
    "  %s is in default on loans from the Global Bank!\n";
char ct_midnight_done[] = "INFCT - end mcu"; /* Midnight done */
char ct_shortage_log[] = " %s people starved in %s under rule of %s\n"; /* Shortage log */
char ct_unnamed[] = "a province"; /* Unnamed */
char ct_status_log[] = " The people grow restless in %s under rule of %s\n"; /* Status log */
char ct_owner_lost_log[] = " The people of %s have revolted against %s!\n"; /* Owner lost log */
char ct_purge_log1[] =            /* Purge log1 */
    "\n"
    "***\n"
    "THIS UNREGISTERED VERSION IS RESET ONCE A WEEK\n";
char ct_purge_log2[] = "CONTACT ONE OF THESE COMPANIES TO REGISTER:\n"; /* Purge log2 */
char ct_purge_log3[] = "Infinetwork (301) 498-6352\n"; /* Purge log3 */
char nt_sender[] = "Sysop";       /* Nt sender */
char nt_recipient[] = "IN:infinet@gcomm.com"; /* Nt recipient */
char nt_body[] = "* Expiration Notice *"; /* Nt body */
char nt_subject[18] = "Cybertank Demo"; /* Nt subject */
P4Weapon ct_weapons[16] = {       /* Weapons */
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
int weapon_count = 16;            /* Weapon count */
char str_lb_autocannon[] = "LB Autocannon"; /* Lb autocannon text */
char str_lb_x_autocannon[] = "LB-X Autocannon"; /* Lb x autocannon text */
char str_gauss_rifle[] = "Gauss Rifle"; /* Gauss rifle text */
char str_laser[] = "Laser";       /* Laser text */
char str_gatling_laser[] = "Gatling laser"; /* Gatling laser text */
char str_pulse_laser[] = "Pulse Laser"; /* Pulse laser text */
char str_fusion_gun[] = "Fusion Gun"; /* Fusion gun text */
char str_mauler[] = "Mauler";     /* Mauler text */
char str_lrm[] = "LRM";           /* Lrm text */
char str_swarm_lrm[] = "Swarm LRM"; /* Swarm lrm text */
char str_streak_lrm[] = "Streak LRM"; /* Streak lrm text */
char str_fascam_lrm[] = "FASCAM LRM"; /* Fascam lrm text */
char str_inferno_lrm[] = "Inferno LRM"; /* Inferno lrm text */
char str_lrm_harm[] = "LRM (HARM)"; /* Lrm harm text */
char str_streak_lrm_harm[] = "Streak LRM (HARM)"; /* Streak lrm harm text */
char str_nuclear_warhead[] = "Nuclear Warhead"; /* Nuclear warhead text */
char ct_fatal_message[] = "SOMETHING CRAZY"; /* Fatal message */
char map_log_format[] = "  Nuclear blast reported in province %d-%d, %s\n"; /* Map log format */
char coordinate_format[] = "%d-%d"; /* Coordinate format */
char name_format[] = "%s";        /* Name format */
char capture_log_format[] = "  Province %s was captured by %s.\n"; /* Capture log format */
char destroy_log_format[] = "  A factory in province %s was destroyed by %s.\n"; /* Destroy log format */
char supply1_name[] = "grain";    /* Supply1 name */
char supply2_name[] = "oil";      /* Supply2 name */
char supply3_name[12] = "minerals"; /* Supply3 name */
Ct06Chassis hulls[6] = {          /* Hulls */
    {nt_pool_410334, 2, 4, 0, 0, 60, 1, 10000},
    {str_light_medium, 2, 5, 0, 0, 75, 1, 15000},
    {str_heavy_medium, 3, 10, 1, 0, 80, 1, 25000},
    {str_heavy, 4, 10, 1, 0, 100, 1, 50000L},
    {str_very_heavy, 5, 10, 3, 0, 150, 1, 100000L},
    {str_super_heavy, 5, 10, 3, 0, 250, 2, 150000L}
};
struct chassis_type armors[5] = { /* Armors */
    {str_wheels, 2, 2, 5000},
    {str_tracks, 3, 2, 10000},
    {str_legs, 4, 1, 25000},
    {str_air_cushion, 5, 4, 75000L},
    {str_anti_gravity, 6, 5, 1000000L}
};
struct armor_type ct_armors[7] = { /* Armors */
    {str_standard, 2, 0, 0},
    {str_biphase_carbide, 2, 0, 10000},
    {str_advanced_armor_sloping, 2, 0, 15000},
    {str_reactive, 2, 1, 55000L},
    {str_reflec, 5, 2, 75000L},
    {str_ferro_fibrous, 2, 8, 55000L},
    {str_endo_steel, 7, 4, 95000L}
};
char *ct_skills = str_mark_i;     /* Skills */
struct fire_controls p3_armor = {{{50, 15, 30, 75, 0, str_mark_ii}, {70, 30, 60, 80, 15000, str_mark_iii}, {90, 60, 120, 90, 30000, str_artemis_v}, {95, 100, 300, 90, 100000L, str_hal_2000}}, 100, 1000, 1000, 100, 1000000L}; /* P3 armor */
char *ct_cloak = str_shi;         /* Cloak */
struct defense_systems p3_weapon_types = {{{str_shield, 0, 0, 0, 10000, str_scr}, {str_screen, 0, 0, 0, 50000L, str_ams}, {str_anti_missile_system, 0, 500, 0, 75000L, str_ecm}, {str_electronic_counter_measures, 0, 0, 0, 45000L, str_holo}}, str_hologram_generator, 25, 10, 0, 95000L}; /* P3 weapon types */
struct tank_model ct_tank_types[14] = { /* Tank types */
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
char nt_pool_410334[] = "light";  /* Pooled literal at 410334 */
char str_light_medium[] = "light medium"; /* Light medium text */
char str_heavy_medium[] = "heavy medium"; /* Heavy medium text */
char str_heavy[] = "heavy";       /* Heavy text */
char str_very_heavy[] = "very heavy"; /* Very heavy text */
char str_super_heavy[] = "super heavy"; /* Super heavy text */
char str_wheels[] = "wheels";     /* Wheels text */
char str_tracks[] = "tracks";     /* Tracks text */
char str_legs[] = "legs";         /* Legs text */
char str_air_cushion[] = "air cushion"; /* Air cushion text */
char str_anti_gravity[] = "anti-gravity"; /* Anti gravity text */
char str_standard[] = "standard"; /* Standard text */
char str_biphase_carbide[] = "biphase carbide"; /* Biphase carbide text */
char str_advanced_armor_sloping[] = "advanced armor sloping"; /* Advanced armor sloping text */
char str_reactive[] = "reactive"; /* Reactive text */
char str_reflec[] = "reflec";     /* Reflec text */
char str_ferro_fibrous[] = "ferro-fibrous"; /* Ferro fibrous text */
char str_endo_steel[] = "endo-steel"; /* Endo steel text */
char str_mark_i[] = "Mark I";     /* Mark i text */
char str_mark_ii[] = "Mark II";   /* Mark ii text */
char str_mark_iii[] = "Mark III"; /* Mark iii text */
char str_artemis_v[] = "Artemis V"; /* Artemis v text */
char str_hal_2000[] = "HAL 2000"; /* Hal 2000 text */
char str_shi[] = "SHI";           /* Shi text */
char str_shield[] = "Shield";     /* Shield text */
char str_scr[] = "SCR";           /* Screen text */
char str_screen[] = "Screen";     /* Screen text */
char str_ams[] = "AMS";           /* Ams text */
char str_anti_missile_system[] = "Anti-missile system"; /* Anti missile system text */
char str_ecm[] = "ECM";           /* Ecm text */
char str_electronic_counter_measures[] = "Electronic Counter Measures"; /* Electronic counter measures text */
char str_holo[] = "HOLO";         /* Holo text */
char str_hologram_generator[] = "Hologram Generator"; /* Hologram generator text */
char str_explorer[] = "Explorer"; /* Explorer text */
char str_stealth_cruiser[] = "Stealth Cruiser"; /* Stealth cruiser text */
char str_transport[] = "Transport"; /* Transport text */
char str_heavy_transport[] = "Heavy Transport"; /* Heavy transport text */
char str_dueler[] = "Dueler";     /* Dueler text */
char str_omni_mech[] = "Omni-Mech"; /* Omni mech text */
char str_cybertank[] = "Cybertank"; /* Cybertank text */
char str_ogre[] = "Ogre";         /* Ogre text */
char str_seeker[] = "SEEKER";     /* Seeker text */
char str_hunter_killer[] = "HUNTER KILLER"; /* Hunter killer text */
char str_terminator[] = "TERMINATOR"; /* Terminator text */
char str_brain[] = "BRAIN";       /* Brain text */
char str_destroyer[] = "DESTROYER"; /* Destroyer text */
char str_overlord[] = "OVERLORD"; /* Overlord text */
char bad_state[] = "INFCT substate error\n"; /* Bad state */
char question_word[] = "?";       /* Shared by shop_hull and shop_armor */
char help_word[] = "HELP";        /* Shared by shop_model and shop_hull */
char hidden_template_note[33] = "eeeewwwwwwwwww! Aren't we sneaky!"; /* Hidden template note */
char newline[] = "\r";            /* Newline */
char bad_hull[] = "CYBERTANK. Install hull index %d too big"; /* Bad hull */
char bad_engine[] = "CYBERTANK. Install armor index %d too big"; /* Bad engine */
char bad_armor[] = "CYBERTANK. Install chassis index %d too big"; /* Bad armor */
char bad_weapon[] = "MEGAWAR. Install weapon index %d too big"; /* Bad weapon */
char mount_format[] = "(%2d) ";   /* Mount format */
char empty_format[] = "(empty) "; /* Empty format */
char accessory_format[] = "  %4s : %s\r"; /* Accessory format */
char p3_bad_weapon[] = "CYBERTANK. Install defsys index %d too big"; /* P3 bad weapon */
char p3_weapon_format[] = "\r%s installed.\r\r"; /* P3 weapon format */
char p3_bad_armor[] = "CYBERTANK. Install firecontrol index %d too big"; /* P3 bad armor */
char p3_empty[] = "MECHANOID";    /* P3 empty */
char p3_name_open[] = " (";       /* P3 name open */
char p3_name_close[4] = ")";      /* P3 name close */
int p3_buffer_index = 0;          /* Used by format_number */
char p4_north[] = "N";            /* P4 north */
char p4_northeast[1] = "N";       /* P4 northeast */
char p4_east[] = "E";             /* P4 east */
char p4_southeast[] = "SE";       /* P4 southeast */
char p4_south[] = "S";            /* P4 south */
char p4_southwest[1] = "S";       /* P4 southwest */
char p4_west[] = "W";             /* P4 west */
char p4_northwest[] = "NW";       /* P4 northwest */
char p4_unknown[] = "?";          /* P4 unknown */
char p4_combat_line[] = "  %s %s %s in combat.\n"; /* P4 combat line */
char p4_province_format[] = "province %d-%d"; /* P4 province format */
char p4_string_format[] = "%s";   /* P4 string format */
char p4_guard_line[] = "  Imperial Guard of %s repulsed an invasion by %s.\n"; /* P4 guard line */
char p4_army_line[] = "  Provincial Army of %s defeated raiding forces of %s.\n"; /* P4 army line */
char p4_effortlessly[13] = "effortlessly "; /* P4 effortlessly */
char p4_defeated[] = "defeated";  /* P4 defeated */
char p4_easily[] = "easily defeated"; /* P4 easily */
char p4_handily[] = "handily defeated"; /* P4 handily */
char p4_narrowly[] = "narrowly defeated"; /* P4 narrowly */
char p4_barely[] = "barely defeated"; /* P4 barely */
char p4_miraculously[] = "miraculously defeated"; /* P4 miraculously */
char p4_db_error[34] = "db_getprv error. inform sysop\r"; /* P4 database error */
int p05_directions[8] = {0, 45, 90, 135, 180, 225, 270, 315}; /* P05 directions */
int p05_hazard_tick = 0;          /* P05 hazard tick */
char p4_direct_error[] =          /* P4 direct error */
    "\r\r\r\r\rYOU FOUND THE OTHER BUG!\rCAPTURE THIS SCREEN AND SEND IT TO S"
    "YSOP!\r\r";
char p4_dispatch_error[] = "wpnidx=%d usrnum=%d\r\r"; /* P4 dispatch error */
char p4_area_error[] =            /* P4 area error */
    "\r\r\r\r\rYOU FOUND THE BUG!\rCAPTURE THIS SCREEN AND SEND IT TO SYSOP!\r"
    "\r";
char p4_armor_name[] = "hull";    /* P4 armor name */
char p05_error_current[] = "player null"; /* P05 error current */
char p05_error_target[] = "hold targ = %d"; /* P05 error target */
P05Command p05_commands[52] = {   /* P05 commands */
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
P05Help p05_help[113] = {         /* P05 help */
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
char nt_pool_411050[] = "?";      /* Pooled literal at 411050 */
char str_add[] = "add";           /* Add text */
char str_ams_2[] = "ams";         /* Ams 2 text */
char str_bank[] = "bank";         /* Bank text */
char str_build[] = "build";       /* Build text */
char str_dcr[] = "dcr";           /* Dcr text */
char str_debug[] = "debug";       /* Debug text */
char str_display[] = "display";   /* Display text */
char str_drop[] = "drop";         /* Drop text */
char str_e[] = "e";               /* E text */
char str_ecm_2[] = "ecm";         /* Ecm 2 text */
char str_enc[] = "enc";           /* Enc text */
char str_fcr[] = "fcr";           /* Fcr text */
char str_fire[] = "fire";         /* Fire text */
char str_give[] = "give";         /* Give text */
char str_helm[] = "helm";         /* Helm text */
char str_help[] = "help";         /* Help text */
char str_holo_2[] = "holo";       /* Holo 2 text */
char str_icr[] = "icr";           /* Icr text */
char str_jump[] = "jump";         /* Jump text */
char str_list[] = "list";         /* List text */
char str_load[] = "load";         /* Load text */
char str_lrs[] = "lrs";           /* Lrs text */
char str_map[] = "map";           /* Map text */
char str_n[] = "n";               /* N text */
char str_name[] = "name";         /* Name text */
char str_ne[] = "ne";             /* Ne text */
char str_nw[] = "nw";             /* Nw text */
char str_quit[] = "quit";         /* Quit text */
char str_remove[] = "remove";     /* Remove text */
char str_repair[] = "repair";     /* Repair text */
char str_rpt[] = "rpt";           /* Rpt text */
char str_scan[] = "scan";         /* Scan text */
char str_scr_2[] = "scr";         /* Screen 2 text */
char str_se[] = "se";             /* Se text */
char str_self[] = "self";         /* Self text */
char str_send[] = "send";         /* Send text */
char str_set[] = "set";           /* Set text */
char str_shi_2[] = "shi";         /* Shi 2 text */
char str_sight[] = "sight";       /* Sight text */
char str_silence[] = "silence";   /* Silence text */
char str_srs[] = "srs";           /* Srs text */
char str_sset[] = "sset";         /* Sset text */
char str_survey[] = "survey";     /* Survey text */
char str_sw[] = "sw";             /* Sw text */
char str_target[] = "target";     /* Target text */
char str_top[] = "top";           /* Top text */
char str_velocity[] = "velocity"; /* Velocity text */
char str_who[] = "who";           /* Who text */
char str_x[] = "x";               /* X text */
char str_1[] = "1";               /* 1 text */
char str_2[] = "2";               /* 2 text */
char str_3[] = "3";               /* 3 text */
char str_4[] = "4";               /* 4 text */
char str_5[] = "5";               /* 5 text */
char str_6[] = "6";               /* 6 text */
char str_7[] = "7";               /* 7 text */
char str_8[] = "8";               /* 8 text */
char str_9[] = "9";               /* 9 text */
char str_10[] = "10";             /* 10 text */
char str_11[] = "11";             /* 11 text */
char str_12[] = "12";             /* 12 text */
char str_13[] = "13";             /* 13 text */
char str_14[] = "14";             /* 14 text */
char str_16[] = "16";             /* 16 text */
char str_17[] = "17";             /* 17 text */
char str_18[] = "18";             /* 18 text */
char str_19[] = "19";             /* 19 text */
char str_20[] = "20";             /* 20 text */
char str_21[] = "21";             /* 21 text */
char str_23[] = "23";             /* 23 text */
char str_24[] = "24";             /* 24 text */
char str_26[] = "26";             /* 26 text */
char str_27[] = "27";             /* 27 text */
char str_28[] = "28";             /* 28 text */
char str_29[] = "29";             /* 29 text */
char str_30[] = "30";             /* 30 text */
char str_31[] = "31";             /* 31 text */
char str_32[] = "32";             /* 32 text */
char str_33[] = "33";             /* 33 text */
char str_34[] = "34";             /* 34 text */
char str_35[] = "35";             /* 35 text */
char str_36[] = "36";             /* 36 text */
char str_37[] = "37";             /* 37 text */
char str_38[] = "38";             /* 38 text */
char str_39[] = "39";             /* 39 text */
char str_40[] = "40";             /* 40 text */
char str_41[] = "41";             /* 41 text */
char str_42[] = "42";             /* 42 text */
char str_50[] = "50";             /* 50 text */
char str_51[] = "51";             /* 51 text */
char str_52[] = "52";             /* 52 text */
char str_53[] = "53";             /* 53 text */
char str_54[] = "54";             /* 54 text */
char str_55[] = "55";             /* 55 text */
char str_56[] = "56";             /* 56 text */
char str_57[] = "57";             /* 57 text */
char str_58[] = "58";             /* 58 text */
char str_59[] = "59";             /* 59 text */
char str_60[] = "60";             /* 60 text */
char str_61[] = "61";             /* 61 text */
char str_62[] = "62";             /* 62 text */
char str_63[] = "63";             /* 63 text */
char str_64[] = "64";             /* 64 text */
char str_65[] = "65";             /* 65 text */
char str_66[] = "66";             /* 66 text */
char str_67[] = "67";             /* 67 text */
char str_68[] = "68";             /* 68 text */
char str_add_2[] = "ADD";         /* Add 2 text */
char str_ams_3[2] = "AM";         /* Ams 3 text */
char ct06_text_08de[] = "S";      /* Text pool offset 0x08DE */
char str_armor[] = "ARMOR";       /* Armor text */
char str_bank_2[] = "BANK";       /* Bank 2 text */
char str_bui[] = "BUI";           /* Bui text */
char str_chassis[] = "CHASSIS";   /* Chassis text */
char str_dcr_2[] = "DCR";         /* Dcr 2 text */
char str_defenses[] = "DEFENSES"; /* Defenses text */
char str_dis[] = "DIS";           /* Dis text */
char str_drop_2[] = "DROP";       /* Drop 2 text */
char str_ecm_3[] = "ECM";         /* Ecm 3 text */
char str_enc_2[] = "ENC";         /* Enc 2 text */
char str_fcr_2[] = "FCR";         /* Fcr 2 text */
char str_fire_2[3] = "FIR";       /* Fire 2 text */
char ct06_text_091c[] = "E";      /* Text pool offset 0x091C */
char str_general[] = "GENERAL";   /* General text */
char str_give_2[] = "GIVE";       /* Give 2 text */
char str_helm_2[] = "HELM";       /* Helm 2 text */
char str_help_2[] = "HELP";       /* Help 2 text */
char str_holo_3[] = "HOLO";       /* Holo 3 text */
char str_icr_2[] = "ICR";         /* Icr 2 text */
char str_industry[] = "INDUSTRY"; /* Industry text */
char str_list_2[] = "LIST";       /* List 2 text */
char str_load_2[] = "LOAD";       /* Load 2 text */
char str_lrs_2[] = "LRS";         /* Lrs 2 text */
char str_map_2[] = "MAP";         /* Map 2 text */
char str_movement[] = "MOVEMENT"; /* Movement text */
char str_nam[] = "NAM";           /* Nam text */
char str_new[2] = "NE";           /* New text */
char ct06_text_0968[] = "W";      /* Text pool offset 0x0968 */
char str_nuc[] = "NUC";           /* Nuc text */
char str_pop[] = "POP";           /* Pop text */
char str_prov[] = "PROV";         /* Prov text */
char str_quick[] = "QUICK";       /* Quick text */
char str_remove_2[] = "REMOVE";   /* Remove 2 text */
char str_rep[] = "REP";           /* Rep text */
char str_resource[] = "RESOURCE"; /* Resource text */
char str_rpt_2[] = "RPT";         /* Rpt 2 text */
char str_sca[] = "SCA";           /* Sca text */
char str_score[] = "SCORE";       /* Score text */
char str_self_2[] = "SELF";       /* Self 2 text */
char str_sen[2] = "SE";           /* Sen text */
char ct06_text_09a6[] = "N";      /* Text pool offset 0x09A6 */
char str_set_2[] = "SET";         /* Set 2 text */
char str_shi_3[] = "SHI";         /* Shi 3 text */
char str_sig[] = "SIG";           /* Sig text */
char str_sil[] = "SIL";           /* Sil text */
char str_srs_2[] = "SRS";         /* Srs 2 text */
char str_stra[] = "STRA";         /* Stra text */
char str_sur[] = "SUR";           /* Sur text */
char str_targ[] = "TARG";         /* Targ text */
char str_terrain[] = "TERRAIN";   /* Terrain text */
char str_topics[] = "TOPICS";     /* Topics text */
char str_top_2[] = "TOP";         /* Top 2 text */
char ct06_text_09dd[] = "TROOPS"; /* Text pool offset 0x09DD */
char str_vel[] = "VEL";           /* Vel text */
char str_weapons[] = "WEAPONS";   /* Weapons text */
char str_who_2[] = "WHO";         /* Who 2 text */
char p05_word_tank[] = "AFV";     /* Used by cmd_name */
char p05_word_map[] = "PROVINCE"; /* Used by cmd_name */
char p05_word_account[] = "NATION"; /* Shared by cmd_name and cmd_report */
char p05_word_balance[] = "ACCOUNT"; /* Used by cmd_bank */
char p05_word_deposit[] = "BORROW"; /* Used by cmd_bank */
char p05_word_withdraw[] = "REPAY"; /* Used by cmd_bank */
char p05_word_list[] = "PROVINCES"; /* Used by cmd_report */
char p05_word_active[] = "Superpower"; /* Used by cmd_report */
char p05_word_inactive[] = "Minor Power"; /* Used by cmd_report */
char p05_word_enable[] = "START"; /* Used by cmd_self_destruct */
char p05_word_disable[] = "STOP"; /* Used by cmd_self_destruct */
char nt_text_411351[] = "unknown allegiance"; /* Used by cmd_who */
char ct06_text_0a5c[13] = "Turning north"; /* Text pool offset 0x0A5C */
char text_a69[] = "\r";           /* Used by debug_tank */
char ct06_text_0a6b[] = "Turning south\r"; /* Text pool offset 0x0A6B */
char ct06_text_0a7a[] = "Turning east\r"; /* Text pool offset 0x0A7A */
char ct06_text_0a88[] = "Turning west\r"; /* Text pool offset 0x0A88 */
char ct06_text_0a96[] = "NE";     /* Text pool offset 0x0A96 */
char ct06_text_0a99[] = "Turning northeast\r"; /* Text pool offset 0x0A99 */
char ct06_text_0aac[] = "NW";     /* Text pool offset 0x0AAC */
char ct06_text_0aaf[] = "Turning northwest\r"; /* Text pool offset 0x0AAF */
char ct06_text_0ac2[] = "SE";     /* Text pool offset 0x0AC2 */
char ct06_text_0ac5[] = "Turning southeast\r"; /* Text pool offset 0x0AC5 */
char ct06_text_0ad8[] = "SW";     /* Text pool offset 0x0AD8 */
char ct06_text_0adb[] = "Turning southwest\r"; /* Text pool offset 0x0ADB */
char ct06_text_0aee[] = "\263";   /* Text pool offset 0x0AEE */
char ct06_text_0af0[] = "~~";     /* Text pool offset 0x0AF0 */
char ct06_text_0af3[] = "%c";     /* Text pool offset 0x0AF3 */
char ct06_text_0af6[] = "\033[37m%c"; /* Text pool offset 0x0AF6 */
char ct06_text_0afe[] = "\263\r"; /* Text pool offset 0x0AFE */
char ct06_text_0b0d[] = "%s";     /* Text pool offset 0x0B0D */
char ct06_text_0b10[] = "<no one>"; /* Text pool offset 0x0B10 */
char ct06_text_0b19[] = "Fortified"; /* Text pool offset 0x0B19 */
char ct06_text_0b23[] = "Open Field"; /* Text pool offset 0x0B23 */
char ct06_text_0b2e[] = "Strategic"; /* Text pool offset 0x0B2E */
char ct06_text_0b38[] = "Normal"; /* Text pool offset 0x0B38 */
char ct06_text_0b3f[] = "poor";   /* Text pool offset 0x0B3F */
char ct06_text_0b44[] = "adequate"; /* Text pool offset 0x0B44 */
char ct06_text_0b4d[] = "good";   /* Text pool offset 0x0B4D */
char ct06_text_0b52[] = "superior"; /* Text pool offset 0x0B52 */
char ct06_text_0b5b[] = "unknown"; /* Text pool offset 0x0B5B */
char ct06_text_0b63[] = "Barren"; /* Text pool offset 0x0B63 */
char ct06_text_0b6a[] = "Insignificant"; /* Text pool offset 0x0B6A */
char ct06_text_0b78[] = "Sparse"; /* Text pool offset 0x0B78 */
char ct06_text_0b7f[] = "Light";  /* Text pool offset 0x0B7F */
char ct06_text_0b85[] = "Moderate"; /* Text pool offset 0x0B85 */
char ct06_text_0b8e[] = "Heavy";  /* Text pool offset 0x0B8E */
char ct06_text_0b94[] = "Vast";   /* Text pool offset 0x0B94 */
char ct06_text_0b99[] = "Immense"; /* Text pool offset 0x0B99 */
char ct06_text_0ba1[] = "Apocalyptic"; /* Text pool offset 0x0BA1 */
char ct06_text_0bad[] = "RESOURCES"; /* Text pool offset 0x0BAD */
char ct06_text_0bb7[] = "ZONE";   /* Text pool offset 0x0BB7 */
char ct06_text_0bbc[14] = "Province Zone "; /* Text pool offset 0x0BBC */
char ct06_text_0bca[9] = "%d-%d %d-"; /* Text pool offset 0x0BCA */
char ct06_text_0bd3[] = "%d";     /* Text pool offset 0x0BD3 */
char ct06_text_0bd6[] = "(unknown)"; /* Text pool offset 0x0BD6 */
char str_map_border[] = "\263\n"; /* Map border text */
char ct06_text_0be3[] = "none";   /* Text pool offset 0x0BE3 */
char ct06_text_0be8[] = "n/a";    /* Text pool offset 0x0BE8 */
char ct06_text_0bec[] = "Heat Buildup: %s  Ammo bins remaining: %d"; /* Text pool offset 0x0BEC */
char nt_text_411512[] = "light";  /* Used by damage_text */
char nt_text_411518[] = "moderate"; /* Used by damage_text */
char nt_text_411521[] = "heavy";  /* Used by damage_text */
char nt_text_411527[] = "severe"; /* Used by damage_text */
char ct_critical[] = "critical";  /* Critical */
char nt_text_411537[] = "cool";   /* Used by heat_text */
char nt_text_41153c[] = "normal"; /* Used by heat_text */
char nt_text_411543[] = "warm";   /* Used by heat_text */
char nt_text_411548[] = "hot";    /* Used by heat_text */
char nt_text_41154c[] = "overheated"; /* Used by heat_text */
char fmt_heading[] = "(turning %s)"; /* Fmt heading */
char fmt_slower[] = "(accelerating to %d)"; /* Fmt slower */
char fmt_faster[] = "(decelerating to %d)"; /* Fmt faster */
char fmt_stopped[] = "(under repair)"; /* Fmt stopped */
char missing_map[] = "ntf\r";     /* Missing map */
char token_first_site[] = "CAPITAL"; /* Token first site */
char free_site_text[] = "0 - your first Capital is Free"; /* Used by cmd_build */
char token_second_site[] = "FACTORY"; /* Token second site */
char token_amount[] = "TROOPMAX"; /* Token amount */
char token_farming[] = "FARMING"; /* Token farming */
char token_refining[] = "REFINING"; /* Token refining */
char token_mining[] = "MINE";     /* Token mining */
char token_growth[] = "POPULATION"; /* Token growth */
char token_tax[] = "TAX";         /* Token tax */
char token_levy[] = "LEVY";       /* Token levy */
char token_guard[] = "GUARD";     /* Token guard */
char token_formation[] = "FORMATION"; /* Token formation */
char token_attack_mode[] = "ATTACK"; /* Token attack mode */
char text_d1f[] = "say wha\r";    /* Used by cmd_debug */
char text_d28[] = "debug parms:\r m=mechs\r a=afv\r p=player\r"; /* Used by cmd_debug */
char text_d50[] = "%d) %s trgtype=%d target=%d whohitu=%d currhits=%d\r"; /* Used by cmd_debug */
char text_d84[] = "PLAYER RECORD:\r"; /* Used by cmd_debug */
char text_d94[] = "  userid: %s\r"; /* Used by cmd_debug */
char text_da2[] = "  nation: %s\r"; /* Used by cmd_debug */
char text_db0[] = "  score:  %s\r"; /* Used by cmd_debug */
char text_dbe[] = "  rscore: %s\r"; /* Used by cmd_debug */
char text_dcc[] = "  cscore: %s\r"; /* Used by cmd_debug */
char text_dda[] = "  cash:   %s\r"; /* Used by cmd_debug */
char text_de8[] = "  kills:  %d\r"; /* Used by cmd_debug */
char text_df6[] = "  totpop: %d\r"; /* Used by cmd_debug */
char text_e04[] = "  flags = %d\r"; /* Used by cmd_debug */
char text_e12[] = "  highafvid = %d\r"; /* Used by cmd_debug */
char text_e24[] = "AFV RECORD\r"; /* Used by debug_tank */
char text_e30[] = "     id   = %d\r"; /* Used by debug_tank */
char text_e40[] = "     name = %s\r"; /* Used by debug_tank */
char text_e50[] = "     type = %d\r"; /* Used by debug_tank */
char text_e60[] = "     hull = %d\r"; /* Used by debug_tank */
char text_e70[] = "     chassis = %d\r"; /* Used by debug_tank */
char text_e83[] = "     firectl = %d\r"; /* Used by debug_tank */
char text_e96[] = "     armor = %d\r"; /* Used by debug_tank */
char text_ea7[] = "     heading   = %d  heading2b = %d\r"; /* Used by debug_tank */
char text_ecc[] = "     speed     = %d  speed2b   = %d\r"; /* Used by debug_tank */
char text_ef1[] = "     topspd: %d\r"; /* Used by debug_tank */
char text_f02[] = "     maxhits: %d\r"; /* Used by debug_tank */
char text_f14[] = "     curhits: %d\r"; /* Used by debug_tank */
char text_f26[] = "     prow = %d  pcol = %d\r"; /* Used by debug_tank */
char text_f41[] = "     hrow = %d  hcol = %d\r"; /* Used by debug_tank */
char text_f5c[] = "     weapon banks    flags  wpnidx  damage  rof  loadtmr   ammo\r"; /* Used by debug_tank */
char text_f9d[] = "       Bank %d:        %d      %d      %d         %d     %d        %d\r"; /* Used by debug_tank */
char text_fe4[] = "defsys ";      /* Used by debug_tank */
char text_fec[] = " %d: tmr=%d ctr=%d  "; /* Used by debug_tank */
char text_1001[] = " absafv_x = %d,  abafvs_y = %d\r"; /* Used by debug_tank */
char text_1021[] = "  whohitu = %d\r"; /* Used by debug_tank */
char text_1031[] = "  homing\r";  /* Used by debug_tank */
char text_103b[] = "    %d) wpnidx=%d  whofired=%d  dist2imp=%d\r"; /* Used by debug_tank */
char text_1068[] = "  guided\r";  /* Used by debug_tank */
char text_1072[] = "    %d) wpnidx=%d  dist2imp=%d\r"; /* Used by debug_tank */
char token_limit[] = "PEOPLE";    /* Token limit */
char token_capacity[] = "AGG";    /* Token capacity */
char token_balance[] = "score";   /* Token balance */
char token_flag[9] = "super";     /* Token flag */
/* Recovered uninitialized module data. */
int ct_world_size;                /* World size */
struct ct_session *ct_sessions;   /* Session table indexed by channel */
struct ct_session *ct_current;    /* Current */
struct ct_session *ct_other;      /* Other */
int ct_ads_enabled;               /* Ads enabled */
int ct_ad_frequency;              /* Ad frequency */
int ct_ranking_enabled;           /* Ranking enabled */
int ct_credit_rate;               /* Credit rate */
long ct_start_credits;            /* Start credits */
long ct_give_minimum_balance;     /* Give minimum balance */
long ct_bank_loan_limit;          /* Bank loan limit */
long ct_bank_total_limit;         /* Bank total limit */
int ct_interest;                  /* Interest */
long ct_credit_limit;             /* Credit limit */
int ct_max_tanks;                 /* Maximum tanks */
int ct_top_player_count;          /* Top player count */
long ct_rank_threshold;           /* Rank threshold */
int ct_extra_sessions;            /* Extra sessions */
int ct_hunt_range;                /* Hunt range */
int ct_hunt_minimum_kills;        /* Hunt minimum kills */
int ct_hunt_in_packs;             /* Hunt in packs */
int ct_hunt_gang_up;              /* Hunt gang up */
int ct_max_factories;             /* Maximum factories */
long ct_factory_cost;             /* Factory cost */
long ct_capital_cost;             /* Capital cost */
int ct_shield_absorption;         /* Shield absorption */
int ct_screen_absorption;         /* Screen absorption */
int ct_ams_intercept_chance;      /* Ams intercept chance */
int ct_production_cost;           /* Production cost */
int ct_use_color;                 /* Use color */
int ct_spawn_enabled;             /* Spawn enabled */
int ct_spawn_x;                   /* Spawn x */
int ct_spawn_y;                   /* Spawn y */
char *ct_history_file;            /* History file */
char *ct_help_file;               /* Help file */
char *ct_manual_file;             /* Manual file */
void *ct_messages;                /* Module message catalog */
FILE *ct_log;                     /* Activity log stream */
FILE *ct_previous_log[2];         /* Previous log */
struct btvblk *ct_accounts;       /* Account database handle */
struct btvblk *ct_maps;           /* Province database handle */
struct btvblk *ct_tanks;          /* Tank database handle */
char event_text[80];              /* Shared by attack_troops and destroy_tank */
char ct06_buffer2[80];            /* Ct06 buffer2 */
int ct_module_number;             /* Host-assigned module identifier */
FILE *ct_downloads[256];          /* Downloads */
char ct_transfer[239];            /* Transfer */
char *ct_module_key;              /* Module key */
