/* CYBTANK.H: record layouts, variables and functions of Cybertank 2.0 for Worldgroup 3 DOS (INFCT.DLL).
 *
 * Every structure is byte-packed.  The number in front of a member is its offset.  Names come
 * from the text the module prints next to a field (the sysop DEBUG command, INFCTMSG.MSG) and
 * from what the code does with it.  A member or variable called `unused...` is read and written
 * by no function of the DLL.
 */
#ifndef CYBTANK_H
#define CYBTANK_H

#define ZONE_ROWS     15        /* a province is 15 x 30 zones */
#define ZONE_COLS     30

/* ---- catalogs (data segments 9, 10 and 11) ---- */
typedef struct {                /* terrain_types[7]                            */
/* 00 */ unsigned char symbol;  /*   character on the map */
/* 01 */ char *name;
/* 05 */ int cover;             /*   percent added to or taken from a hit */
/* 07 */ char *color;       /*   ANSI sequence */
} Terrain;

typedef struct {                /* weapon_types[16]                            */
/* 00 */ char *name;
/* 04 */ void (*fire)(void);
/* 08 */ void (*impact)(int weapon, int attacker, int prov_row, int prov_col, int zone_row, int zone_col);
/* 0c */ int max_ammo;
/* 0e */ int range;
/* 10 */ int reload_time;
/* 12 */ int speed;             /*   zones a missile covers per tick */
/* 14 */ int blast_radius;
/* 16 */ int flags;             /*   1 reloads (others recharge), 2 energy, 16 nuclear; matched with ArmorType.immunity */
/* 18 */ int damage;
/* 1a */ long price;
} WeaponType;

typedef struct {                /* hull_types[6]                               */
/* 00 */ char *name;
/* 04 */ int weapon_banks;
/* 06 */ int weight_limit;
/* 08 */ int min_chassis;
/* 0a */ int cargo_capacity;
/* 0c */ int max_damage;
/* 0e */ int unused;
/* 10 */ long price;
} HullType;

typedef struct {                /* chassis_types[5]                            */
/* 00 */ char *name;
/* 04 */ int terrain_limit;     /*   highest terrain type it can enter */
/* 06 */ int top_speed;
/* 08 */ long price;
} ChassisType;

typedef struct {                /* armor_types[7]                              */
/* 00 */ char *name;
/* 04 */ int damage_bonus;      /*   added to HullType.max_damage */
/* 06 */ int immunity;          /*   WeaponType.flags that have no effect */
/* 08 */ long price;
} ArmorType;

typedef struct {                /* fire_control_types[5]                       */
/* 00 */ char *name;
/* 04 */ int accuracy;
/* 06 */ int target_range;
/* 08 */ int sight_range;
/* 0a */ int reliability;
/* 0c */ long price;
} FireControlType;

typedef struct {                /* system_types[5]: SHI, SCR, AMS, ECM, HOLO */
/* 00 */ char *code;
/* 04 */ char *name;
/* 08 */ int timer;             /*   what SystemSlot.timer is charged to */
/* 0a */ int counter;           /*   what SystemSlot.counter is charged to */
/* 0c */ int unused;
/* 0e */ long price;
} SystemType;

typedef struct {                /* tank_models[14]: 8 for sale, 6 mechanoids */
/* 00 */ char *name;
/* 04 */ int hull, chassis, fire_control, armor;
/* 0c */ int weapons[10];       /*   catalog numbers, -1 for none */
/* 20 */ int systems[10];
/* 34 */ long price;
/* 38 */ int spawn_chance;
/* 3a */ int kill_score;
} TankModel;

/* ---- records of the three data files ---- */
typedef struct {                /* one weapon bank of a tank */
/* 00 */ int flags;             /*   1 installed, 4 destroyed; 2 is cleared but never tested */
/* 02 */ int type;              /*   index in weapon_types */
/* 04 */ int damage;
/* 06 */ int reload_time;
/* 08 */ int load_timer;
/* 0a */ int ammo;
} WeaponSlot;

typedef struct {                /* one defense system of a tank */
/* 00 */ int flags;             /*   1 installed, 2 active, 4 destroyed, 8 charging */
/* 02 */ int type;              /*   index in system_types */
/* 04 */ int damage;
/* 06 */ int timer;             /*   hologram: ticks left */
/* 08 */ int counter;           /*   AMS: rounds left; hologram: recharge ticks */
/* 0a */ int value;             /*   AMS: heat; hologram: false bearing */
} SystemSlot;

typedef struct {                /* INFCTAFV.DAT */
/* 00 */ char userid[30];
/* 1e */ int id;
/* 20 */ char name[30];
/* 3e */ int model;             /*   index in tank_models, -1 for custom */
/* 40 */ int hull;
/* 42 */ int chassis, chassis_damage;
/* 46 */ int fire_control, fire_control_damage;
/* 4a */ int armor;
/* 4c */ int heading, new_heading;
/* 50 */ int top_speed;
/* 52 */ int terrain_limit;
/* 54 */ int speed, new_speed;
/* 58 */ int prov_row, prov_col;
/* 5c */ int zone_row, zone_col;
/* 60 */ int max_damage, damage;
/* 64 */ int kills;
/* 66 */ int flags;             /*   1 in a factory */
/* 68 */ WeaponSlot weapons[10];
/* e0 */ SystemSlot systems[10];
/*158 */ char unused[6];
} Tank;

typedef struct {                /* INFCTUSR.DAT */
/* 00 */ char userid[30];
/* 1e */ long score;            /*   ruler_score + combat_score */
/* 22 */ long ruler_score;
/* 26 */ long combat_score;
/* 2a */ long cash;
/* 2e */ int kills;
/* 30 */ long population;       /*   of all provinces */
/* 34 */ int flags;             /*   1 superpower, 2 has had the free capital */
/* 36 */ int last_tank_id;
/* 38 */ char nation[30];
/* 56 */ long debt;
/* 5a */ long total_borrowed;
/* 5e */ char unused[31];
} Account;

typedef struct {                /* INFCTMAP.DAT */
/* 00 */ int row, col;
/* 04 */ char owner[30];
/* 22 */ char name[30];
/* 40 */ unsigned char terrain[ZONE_ROWS * ZONE_COLS];
/*202 */ unsigned char buildings[ZONE_ROWS * ZONE_COLS];   /* 1 capital, 2 factory */
/*3c4 */ int loyalty, education, aggression;               /* 0 to 3 */
/*3ca */ int farming_labor, refining_labor, mining_labor;  /* percent */
/*3d0 */ int grain_quality, oil_quality, mineral_quality;  /* 0 to 3 */
/*3d6 */ int grain, oil, minerals;
/*3dc */ long population;
/*3e0 */ long troops, max_troops;
/*3e8 */ int growth_rate, levy_rate, tax_rate;
/*3ee */ int orders;            /*   1 fortified formation, 2 strategic attack */
/*3f0 */ int nukes;
/*3f2 */ int guard_percent;     /*   share of the troops in the Imperial Guard */
/*3f4 */ long guard_troops, army_troops;
/*3fc */ char unused[6];
} Province;

typedef struct {                /* demo counter in the BBS's generic database */
/* 00 */ char userid[30];
/* 1e */ char module[25];
/* 37 */ int days_used;
/* 39 */ char unused[50];
} DemoRecord;

/* ---- one player or mechanoid in the game ---- */
typedef struct { int weapon, attacker, distance; } IncomingMissile;
typedef struct { int weapon, prov_row, prov_col, zone_row, zone_col, distance; } OutgoingMissile;

typedef struct {
/* 00 */ int channel;
/* 02 */ unsigned char letter;  /*   on the map */
/* 03 */ int flags;             /*   1 in the game, 2 account read, 8 radio silence, 16 firing on resources, 32 on troops */
/* 05 */ int encrypt_key;
/* 07 */ int target;            /*   session number, or a bearing */
/* 09 */ int target_type;       /*   1 none, 2 tank, 3 bearing, 4 troops, 5 resources, 6 zone */
/* 0b */ int aim_prov_row, aim_prov_col, aim_zone_row, aim_zone_col;
/* 13 */ int last_attacker;     /*   -99 for ground troops */
/* 15 */ int self_destruct;     /*   ticks left */
/* 17 */ int combat_timer;      /*   cannot quit until it has run out */
/* 19 */ IncomingMissile incoming[10];
/* 55 */ OutgoingMissile outgoing[10];
/* cd */ Account *account;
/* d1 */ Province *province;
/* d5 */ Tank *tank;
} Session;

/* ---- command and activation tables ---- */
typedef struct {
/* 00 */ char *name;
/* 04 */ void (*handler)(void);
/* 08 */ int needs_credits;
/* 0a */ int sysop_only;
/* 0c */ int allowed_in_factory;
} Command;

typedef struct {
/* 00 */ char *name;
/* 04 */ int message;           /*   number in INFCTMSG.MSG */
} HelpTopic;

typedef struct {
/* 00 */ char *name;
/* 04 */ char *description;
/* 08 */ char matrix[10][10];
} ActivationRecord;

/* the sizes the module gives the BBS, or steps through its tables with */
typedef char sizeof_terrain[sizeof(Terrain) == 11 ? 1 : -1];
typedef char sizeof_weapon_type[sizeof(WeaponType) == 30 ? 1 : -1];
typedef char sizeof_hull_type[sizeof(HullType) == 20 ? 1 : -1];
typedef char sizeof_chassis_type[sizeof(ChassisType) == 12 ? 1 : -1];
typedef char sizeof_armor_type[sizeof(ArmorType) == 12 ? 1 : -1];
typedef char sizeof_fire_control[sizeof(FireControlType) == 16 ? 1 : -1];
typedef char sizeof_system_type[sizeof(SystemType) == 18 ? 1 : -1];
typedef char sizeof_tank_model[sizeof(TankModel) == 60 ? 1 : -1];
typedef char sizeof_tank[sizeof(Tank) == 350 ? 1 : -1];
typedef char sizeof_account[sizeof(Account) == 125 ? 1 : -1];
typedef char sizeof_province[sizeof(Province) == 1026 ? 1 : -1];
typedef char sizeof_demo_record[sizeof(DemoRecord) == 107 ? 1 : -1];
typedef char sizeof_session[sizeof(Session) == 0xd9 ? 1 : -1];
typedef char sizeof_command[sizeof(Command) == 14 ? 1 : -1];
typedef char sizeof_activation[sizeof(ActivationRecord) == 108 ? 1 : -1];

/* ---- variables ---- */
/* G02.C */
extern Terrain terrain_types[7];
extern struct module infct_module;
extern char daily_log_name[20];
extern int registered;
extern int demo_expired;
extern unsigned char logon_ad_counter;
extern char *activation_code;
extern char transfer_block[240];
extern FILE *transfer_files[256];
extern int module_number;
extern char scratch_text2[80];
extern char scratch_text[80];
extern DFAFILE *tank_db;
extern DFAFILE *province_db;
extern DFAFILE *account_db;
extern FILE *previous_report;
extern FILE *daily_log;
extern HMCVFILE infct_messages;
extern char *docs_file_name;
extern char *heroes_file_name;
extern char *nation_report_name;
extern int neutral_zone_col;
extern int neutral_zone_row;
extern int neutral_zone_enabled;
extern int color_maps;
extern int minerals_per_nuke;
extern int antimissile_percent;
extern int screen_absorption;
extern int shield_absorption;
extern long capital_cost;
extern long factory_cost;
extern int max_factories;
extern int allow_gang_up;
extern int allow_hunting_packs;
extern int min_kills_hunted;
extern int hunting_range;
extern int mechanoid_count;
extern long superpower_population;
extern int top_player_count;
extern int max_user_tanks;
extern long default_debt;
extern int loan_interest;
extern long max_total_loans;
extern long max_single_loan;
extern long min_balance_to_give;
extern long starting_cash;
extern int game_credit_rate;
extern int logon_top_players;
extern int logon_ad_frequency;
extern int logon_ads;
extern Session *other_session;
extern Session *current_session;
extern Session *sessions;
extern int map_size;
/* G03.C */
extern WeaponType weapon_types[16];
extern int weapon_type_count;
extern int attack_key[2];
extern int fire_bearing;
extern int fire_distance;
extern int fire_type;
extern int fire_bank;
/* G04.C */
extern HullType hull_types[6];
extern ChassisType chassis_types[5];
extern ArmorType armor_types[7];
extern FireControlType fire_control_types[5];
extern SystemType system_types[5];
extern TankModel tank_models[14];
/* G05.C */
extern char number_texts[4][15];
extern int number_text_index;
extern int load_key[2];
/* G06.C */
extern int mechanoid_headings[8];
extern int ground_fire_count;
/* G07.C */
extern Command commands[52];
extern HelpTopic help_topics[113];
extern int province_key[2];
extern unsigned char map_cells[450];
extern Command *current_command;
/* G08.C */
extern ActivationRecord activation_records[21];
extern char decoded_activation[9];
extern ActivationRecord empty_record;
extern ActivationRecord *found_record;

/* ---- G02.C ---- */
void EXPORT init__infct(void);
int module_input(void);
int count_user_tanks(void);
int list_user_tanks(void);
int module_logon(void);
void create_account(void);
void reset_session(int channel);
void module_hangup(void);
void module_delete_user(char *key);
void module_midnight(void);
void update_province(Province *world);
long tax_revenue(long amount, int percentage);
int day_of_week(int date);
void module_shutdown(void);
void module_status(void);
int read_transfer_block(void);
void count_demo_day(int reset_now);
void send_expiration_notice(void);

/* ---- G03.C ---- */
void impact_not_a_missile(void);
void cmd_fire(void);
void fire_weapon(int slot);
int find_target(void);
void fire_direct(void);
void launch_missile(void);
void missile_impact(int item,int owner,int sx,int sy,int row,int column);
void nuclear_impact(int item,int owner,int sx,int sy,int row,int column);
void devastate_zone(int sx,int sy,int row,int column);
void launch_antiradar(void);
void attack_troops(void);
void attack_resources(void);

/* ---- G04.C ---- */
void shop_input(void);
void shop_start(void);
void shop_model(void);
void shop_hull(void);
int can_buy_hull(int item);
void install_hull(int item);
void shop_armor(void);
int can_buy_armor(int item);
void install_armor(int item);
void shop_chassis(void);
int can_buy_chassis(int item);
void install_chassis(int item);
void shop_weapon(void);
int can_buy_weapon(int item);
void install_weapon(register int item, int slot);
void show_weapon_banks(void);
void shop_system(void);
int can_buy_system(int weapon);
void install_system(int weapon);
void shop_fire_control(void);
int can_buy_fire_control(int armor);
void install_fire_control(int armor);
void shop_tank_name(void);
void save_new_tank(void);
void create_mechanoid(int channel);
void shop_message(int message,int value);
void shop_prompt(void);

/* ---- G05.C ---- */
int has_prefix(char *prefix, char *text);
void send_to_all(void);
void send_to_others(void);
void send_to_channel(int channel);
void send_to_user(char *name);
void send_to_province(int x, int y);
void send_to_others_in_province(int x, int y);
int find_online_user(char *name);
char * format_number(long value);
int find_session_by_letter(char *letter);
int count_hunters(int team);
int tank_distance(Tank *a, Tank *b);
int zone_distance(int x1,int y1,int x2,int y2);
int tank_bearing(Tank *a,Tank *b);
int zone_bearing(int x1,int y1,int x2,int y2);
char * heading_name(int heading);
int nearest_heading(int angle);
int count_buildings(int mask);
short terrain_cover(Session *actor);
short in_neutral_zone(Session *actor);
void damage_tank(Session *actor,int damage,int attacker);
void damage_component(Session *actor,int damage);
void destroy_tank(Session *actor);
char * victory_text(int strength,int resistance);
int load_province(int x,int y);

/* ---- G06.C ---- */
void movement_tick(void);
void turn_tank(void);
void change_speed(void);
void move_tank(void);
void weapons_tick(void);
void reload_weapons(void);
void advance_incoming(void);
void advance_outgoing(void);
void repair_tick(void);
void repair_tank(void);
void run_antimissile(void);
void run_hologram(void);
void count_down_self_destruct(void);
void mechanoid_tick(void);
void run_mechanoid(void);
void ground_forces_tick(void);
void ground_forces_fire(void);

/* ---- G07.C ---- */
Command * find_command(char *text, Command *table, int count);
void game_input(void);
void cmd_help(void);
void cmd_quit(void);
void cmd_top(void);
void cmd_name(void);
void cmd_give(void);
void cmd_bank(void);
void bank_borrow(long amount);
void bank_repay(long amount);
void cmd_report(void);
void list_provinces(char *owner);
void cmd_self_destruct(void);
void cmd_send(void);
void cmd_encrypt(void);
void cmd_silence(void);
void cmd_who(void);
void cmd_velocity(void);
void cmd_heading(void);
void cmd_jump(void);
void cmd_map(void);
void cmd_survey(void);
char * rating_text(int value);
char * percent_text(int value);
char * quantity_text(long value);
void cmd_target(void);
void target_tank(void);
void target_bearing(void);
void target_zone(void);
void target_troops(void);
void target_resources(void);
void describe_defenders(void);
void cmd_sight(void);
void cmd_scan(void);
void cmd_long_range_scan(void);
void cmd_short_range_scan(void);
void draw_short_range_scan(int scale);
void cmd_display(void);
void cmd_fire_control_report(void);
void cmd_damage_report(void);
char * damage_text(int value);
char * heat_text(int value);
void cmd_incoming_report(void);
void cmd_helm(void);
void cmd_repair(void);
void cmd_load(void);
void cmd_list(void);
void cmd_add(void);
void cmd_drop(void);
void cmd_build(void);
void cmd_remove(void);
void cmd_set(void);
void cmd_ecm(void);
void cmd_antimissile(void);
void cmd_hologram(void);
void cmd_shield(void);
void cmd_screen(void);
void cmd_debug(void);
void debug_tank(void);
void select_province_db(void);
void cmd_sysop_set(void);

/* ---- G08.C ---- */
int check_activation(char *name, char *password);
char * decode_activation(ActivationRecord *record, unsigned char *key);
ActivationRecord * find_activation(char *name, ActivationRecord *records, int count);
#endif
