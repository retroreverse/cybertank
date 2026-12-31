/* CYBTANK.H: the record layouts of Cybertank (INFCT.DLL).
 *
 * Every structure is byte-packed.  The number in front of a member is its offset.  Names come
 * from the text the module prints next to a field (the sysop DEBUG command, INFCTMSG.MSG) and
 * from what the code does with it.  A member called `unused...` is read and written by no
 * function of the DLL.  gen/canon.py maps the shards' own partial layouts onto these.
 */
#ifndef CYBTANK_H
#define CYBTANK_H

#define ZONE_ROWS     15        /* a province is 15 x 30 zones                 */
#define ZONE_COLS     30

/* ---- catalogs (data segments 9, 10 and 11) ---- */
typedef struct {                /* terrain_types[7]                            */
/* +0x00 */ unsigned char symbol;  /*   character on the map                      */
/* +0x01 */ char far *name;       /* Display name */
/* +0x05 */ int cover;             /*   percent added to or taken from a hit      */
/* +0x07 */ char far *color;       /*   ANSI sequence                             */
} Terrain;

typedef struct {                /* weapon_types[16]                            */
/* +0x00 */ char far *name;       /* Display name */
/* +0x04 */ void (far *fire)(void); /* Weapon firing callback */
/* +0x08 */ void (far *impact)(int weapon, int attacker, int prov_row, int prov_col, int zone_row, int zone_col); /* Handler invoked when the shot lands */
/* +0x0C */ int max_ammo;         /* Ammunition capacity */
/* +0x0E */ int range;            /* Maximum reach */
/* +0x10 */ int reload_time;      /* Delay between shots */
/* +0x12 */ int speed;             /*   zones a missile covers per tick           */
/* +0x14 */ int blast_radius;     /* Area affected around the impact point */
/* +0x16 */ int flags;             /*   1 reloads (others recharge), 2 energy, 16 nuclear; matched with ArmorType.immunity */
/* +0x18 */ int damage;           /* Base damage per hit */
/* +0x1A */ long price;           /* Purchase price */
} WeaponType;

typedef struct {                /* hull_types[6]                               */
/* +0x00 */ char far *name;       /* Display name */
/* +0x04 */ int weapon_banks;     /* Number of weapon mounting slots */
/* +0x06 */ int weight_limit;     /* Maximum supported load */
/* +0x08 */ int min_chassis;      /* Lightest acceptable chassis */
/* +0x0A */ int cargo_capacity;   /* Maximum cargo load */
/* +0x0C */ int max_damage;       /* Damage the hull can withstand */
/* +0x0E */ int unused;           /* Reserved record space */
/* +0x10 */ long price;           /* Purchase price */
} HullType;

typedef struct {                /* chassis_types[5]                            */
/* +0x00 */ char far *name;       /* Display name */
/* +0x04 */ int terrain_limit;     /*   highest terrain type it can enter         */
/* +0x06 */ int top_speed;        /* Maximum movement speed */
/* +0x08 */ long price;           /* Purchase price */
} ChassisType;

typedef struct {                /* armor_types[7]                              */
/* +0x00 */ char far *name;       /* Display name */
/* +0x04 */ int damage_bonus;      /*   added to HullType.max_damage              */
/* +0x06 */ int immunity;          /*   WeaponType.flags that have no effect      */
/* +0x08 */ long price;           /* Purchase price */
} ArmorType;

typedef struct {                /* fire_control_types[5]                       */
/* +0x00 */ char far *name;       /* Display name */
/* +0x04 */ int accuracy;         /* Accuracy */
/* +0x06 */ int target_range;     /* Target range */
/* +0x08 */ int sight_range;      /* Sight range */
/* +0x0A */ int reliability;      /* Reliability */
/* +0x0C */ long price;           /* Purchase price */
} FireControlType;

typedef struct {                /* system_types[5]: SHI, SCR, AMS, ECM, HOLO   */
/* +0x00 */ char far *code;       /* Code */
/* +0x04 */ char far *name;       /* Display name */
/* +0x08 */ int timer;             /*   what SystemSlot.timer is charged to       */
/* +0x0A */ int counter;           /*   what SystemSlot.counter is charged to     */
/* +0x0C */ int unused;           /* Reserved record space */
/* +0x0E */ long price;           /* Purchase price */
} SystemType;

typedef struct {                /* tank_models[14]: 8 for sale, 6 mechanoids   */
/* +0x00 */ char far *name;       /* Display name */
/* +0x04 */ int hull, chassis, fire_control, armor; /* Hull, Chassis, Fire control, Equipped armor */
/* +0x0C */ int weapons[10];       /*   catalog numbers, -1 for none              */
/* +0x20 */ int systems[10];      /* Systems */
/* +0x34 */ long price;           /* Purchase price */
/* +0x38 */ int spawn_chance;     /* Spawn chance */
/* +0x3A */ int kill_score;       /* Kill score */
} TankModel;

/* ---- records of the three data files ---- */
typedef struct {                /* one weapon bank of a tank                   */
/* +0x00 */ int flags;             /*   1 installed, 4 destroyed; 2 is cleared but never tested */
/* +0x02 */ int type;              /*   index in weapon_types                     */
/* +0x04 */ int damage;           /* Base damage per hit */
/* +0x06 */ int reload_time;      /* Delay between shots */
/* +0x08 */ int load_timer;       /* Load timer */
/* +0x0A */ int ammo;             /* Ammo */
} WeaponSlot;

typedef struct {                /* one defense system of a tank                */
/* +0x00 */ int flags;             /*   1 installed, 2 active, 4 destroyed, 8 charging */
/* +0x02 */ int type;              /*   index in system_types                     */
/* +0x04 */ int damage;           /* Base damage per hit */
/* +0x06 */ int timer;             /*   hologram: ticks left                      */
/* +0x08 */ int counter;           /*   AMS: rounds left; hologram: recharge ticks */
/* +0x0A */ int value;             /*   AMS: heat; hologram: false bearing        */
} SystemSlot;

typedef struct {                /* INFCTAFV.DAT                                */
/* +0x00 */ char userid[30];      /* BBS account identifier */
/* +0x1E */ int id;               /* Id */
/* +0x20 */ char name[30];        /* Display name */
/* +0x3E */ int model;             /*   index in tank_models, -1 for custom       */
/* +0x40 */ int hull;             /* Hull */
/* +0x42 */ int chassis, chassis_damage; /* Chassis, Chassis damage */
/* +0x46 */ int fire_control, fire_control_damage; /* Fire control, Fire control damage */
/* +0x4A */ int armor;            /* Equipped armor */
/* +0x4C */ int heading, new_heading; /* Heading, New heading */
/* +0x50 */ int top_speed;        /* Maximum movement speed */
/* +0x52 */ int terrain_limit;    /* Terrain limit */
/* +0x54 */ int speed, new_speed; /* Speed, New speed */
/* +0x58 */ int prov_row, prov_col; /* Prov row, Prov col */
/* +0x5C */ int zone_row, zone_col; /* Zone row, Zone col */
/* +0x60 */ int max_damage, damage; /* Damage the hull can withstand, Base damage per hit */
/* +0x64 */ int kills;            /* Kills */
/* +0x66 */ int flags;             /*   1 in a factory                            */
/* +0x68 */ WeaponSlot weapons[10]; /* Weapons */
/* +0xE0 */ SystemSlot systems[10]; /* Systems */
/* +0x158 */ char unused[6];      /* Reserved record space */
} Tank;

typedef struct {                /* INFCTUSR.DAT                                */
/* +0x00 */ char userid[30];      /* BBS account identifier */
/* +0x1E */ long score;            /*   ruler_score + combat_score                */
/* +0x22 */ long ruler_score;     /* Ruler score */
/* +0x26 */ long combat_score;    /* Combat score */
/* +0x2A */ long cash;            /* Money carried */
/* +0x2E */ int kills;            /* Kills */
/* +0x30 */ long population;       /*   of all provinces                          */
/* +0x34 */ int flags;             /*   1 superpower, 2 has had the free capital  */
/* +0x36 */ int last_tank_id;     /* Last tank id */
/* +0x38 */ char nation[30];      /* Nation */
/* +0x56 */ long debt;            /* Debt */
/* +0x5A */ long total_borrowed;  /* Total borrowed */
/* +0x5E */ char unused[31];      /* Reserved record space */
} Account;

typedef struct {                /* INFCTMAP.DAT                                */
/* +0x00 */ int row, col;         /* Vertical map coordinate, Horizontal map coordinate */
/* +0x04 */ char owner[30];       /* Owner */
/* +0x22 */ char name[30];        /* Display name */
/* +0x40 */ unsigned char terrain[ZONE_ROWS * ZONE_COLS]; /* Terrain */
/* +0x202 */ unsigned char buildings[ZONE_ROWS * ZONE_COLS];   /* 1 capital, 2 factory */
/* +0x3C4 */ int loyalty, education, aggression;               /* 0 to 3 */
/* +0x3CA */ int farming_labor, refining_labor, mining_labor;  /* percent */
/* +0x3D0 */ int grain_quality, oil_quality, mineral_quality;  /* 0 to 3 */
/* +0x3D6 */ int grain, oil, minerals; /* Grain, Oil, Minerals */
/* +0x3DC */ long population;     /* Population */
/* +0x3E0 */ long troops, max_troops; /* Troops, Maximum troops */
/* +0x3E8 */ int growth_rate, levy_rate, tax_rate; /* Growth rate, Levy rate, Tax rate */
/* +0x3EE */ int orders;            /*   1 fortified formation, 2 strategic attack */
/* +0x3F0 */ int nukes;           /* Nukes */
/* +0x3F2 */ int guard_percent;     /*   share of the troops in the Imperial Guard */
/* +0x3F4 */ long guard_troops, army_troops; /* Guard troops, Army troops */
/* +0x3FC */ char unused[6];      /* Reserved record space */
} Province;

typedef struct {                /* demo counter in the BBS's generic database  */
/* +0x00 */ char userid[30];      /* BBS account identifier */
/* +0x1E */ char module[25];      /* Module */
/* +0x37 */ int days_used;        /* Days used */
/* +0x39 */ char unused[50];      /* Reserved record space */
} DemoRecord;

/* ---- one player or mechanoid in the game ---- */
typedef struct { int weapon, attacker, distance; /* Weapon, Attacker, Distance */ } IncomingMissile;
typedef struct { int weapon, prov_row, prov_col, zone_row, zone_col, distance; /* Weapon, Prov row, Prov col, Zone row, Zone col, Distance */ } OutgoingMissile;

typedef struct {
/* +0x00 */ int channel;          /* Channel */
/* +0x02 */ unsigned char letter;  /*   on the map                                */
/* +0x03 */ int flags;             /*   1 in the game, 2 account read, 8 radio silence, 16 firing on resources, 32 on troops */
/* +0x05 */ int encrypt_key;      /* Encrypt key */
/* +0x07 */ int target;            /*   session number, or a bearing              */
/* +0x09 */ int target_type;       /*   1 none, 2 tank, 3 bearing, 4 troops, 5 resources, 6 zone */
/* +0x0B */ int aim_prov_row, aim_prov_col, aim_zone_row, aim_zone_col; /* Aim prov row, Aim prov col, Aim zone row, Aim zone col */
/* +0x13 */ int last_attacker;     /*   -99 for ground troops                     */
/* +0x15 */ int self_destruct;     /*   ticks left                                */
/* +0x17 */ int combat_timer;      /*   cannot quit until it has run out          */
/* +0x19 */ IncomingMissile incoming[10]; /* Incoming */
/* +0x55 */ OutgoingMissile outgoing[10]; /* Outgoing */
/* +0xCD */ Account far *account; /* Current player account */
/* +0xD1 */ Province far *province; /* Current map province */
/* +0xD5 */ Tank far *tank;       /* Active tank record */
} Session;

/* ---- command and activation tables ---- */
typedef struct {
/* +0x00 */ char far *name;       /* Display name */
/* +0x04 */ void (far *handler)(void); /* Handler */
/* +0x08 */ int needs_credits;    /* Needs credits */
/* +0x0A */ int sysop_only;       /* Sysop only */
/* +0x0C */ int allowed_in_factory; /* Allowed in factory */
} Command;

typedef struct {
/* +0x00 */ char far *name;       /* Display name */
/* +0x04 */ int message;           /*   number in INFCTMSG.MSG                    */
} HelpTopic;

typedef struct {
/* +0x00 */ char far *name;       /* Display name */
/* +0x04 */ char far *description; /* Description */
/* +0x08 */ char matrix[10][10];  /* Matrix */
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

/* ---- G02.C ---- */
void far _loadds init__infct(void);
int far _loadds module_input(void);
int far _loadds count_user_tanks(void);
int far _loadds list_user_tanks(void);
int far _loadds module_logon(void);
void far _loadds create_account(void);
void far _loadds reset_session(int channel);
void far _loadds module_hangup(void);
void far _loadds module_delete_user(char far *key);
void far _loadds module_midnight(void);
void far _loadds update_province(Province far *world);
long far _loadds tax_revenue(long amount, int percentage);
int far _loadds day_of_week(int date);
void far _loadds module_shutdown(void);
void far _loadds module_status(void);
int far _loadds read_transfer_block(void);
void far _loadds count_demo_day(void);

/* ---- G03.C ---- */
void far _loadds impact_not_a_missile(void);
void far _loadds cmd_fire(void);
void far _loadds fire_weapon(int slot);
int far _loadds find_target(void);
void far _loadds fire_direct(void);
void far _loadds launch_missile(void);
void far _loadds missile_impact(int item,int owner,int sx,int sy,int row,int column);
void far _loadds nuclear_impact(int item,int owner,int sx,int sy,int row,int column);
void far _loadds devastate_zone(int sx,int sy,int row,int column);
void far _loadds launch_antiradar(void);
void far _loadds attack_troops(void);
void far _loadds attack_resources(void);

/* ---- G04.C ---- */
void far _loadds shop_input(void);
void far _loadds shop_start(void);
void far _loadds shop_model(void);
void far _loadds shop_hull(void);
int far _loadds can_buy_hull(int item);
void far _loadds install_hull(int item);
void far _loadds shop_armor(void);
int far _loadds can_buy_armor(int item);
void far _loadds install_armor(int item);
void far _loadds shop_chassis(void);
int far _loadds can_buy_chassis(int item);
void far _loadds install_chassis(int item);
void far _loadds shop_weapon(void);
int far _loadds can_buy_weapon(int item);
void far _loadds install_weapon(register int item, int slot);
void far _loadds show_weapon_banks(void);
void far _loadds shop_system(void);
int far _loadds can_buy_system(int weapon);
void far _loadds install_system(int weapon);
void far _loadds shop_fire_control(void);
int far _loadds can_buy_fire_control(int armor);
void far _loadds install_fire_control(int armor);
void far _loadds shop_tank_name(void);
void far _loadds save_new_tank(void);
void far _loadds create_mechanoid(int channel);
void far _loadds shop_message(int message,...);
void far _loadds shop_prompt(void);

/* ---- G05.C ---- */
int far _loadds has_prefix(char far *prefix, char far *text);
void far _loadds send_to_all(void);
void far _loadds send_to_others(void);
void far _loadds send_to_channel(int channel);
void far _loadds send_to_user(char far *name);
void far _loadds send_to_province(int x, int y);
void far _loadds send_to_others_in_province(int x, int y);
int far _loadds find_online_user(char far *name);
char far * far _loadds format_number(long value);
int far _loadds find_session_by_letter(char far *letter);
int far _loadds count_hunters(int team);
int far _loadds tank_distance(Tank far *a, Tank far *b);
int far _loadds zone_distance(int x1,int y1,int x2,int y2);
int far _loadds tank_bearing(Tank far *a,Tank far *b);
int far _loadds zone_bearing(int x1,int y1,int x2,int y2);
char far * far _loadds heading_name(int heading);
int far _loadds nearest_heading(int angle);
int far _loadds count_buildings(int mask);
short far _loadds terrain_cover(Session far *actor);
short far _loadds in_neutral_zone(Session far *actor);
void far _loadds damage_tank(Session far *actor,int damage,int attacker);
void far _loadds damage_component(Session far *actor,int damage);
void far _loadds destroy_tank(Session far *actor);
char far * far _loadds victory_text(int strength,int resistance);
int far _loadds load_province(int x,int y);

/* ---- G06.C ---- */
void far _loadds movement_tick(void);
void far _loadds turn_tank(void);
void far _loadds change_speed(void);
void far _loadds move_tank(void);
void far _loadds weapons_tick(void);
void far _loadds reload_weapons(void);
void far _loadds advance_incoming(void);
void far _loadds advance_outgoing(void);
void far _loadds repair_tick(void);
void far _loadds repair_tank(void);
void far _loadds run_antimissile(void);
void far _loadds run_hologram(void);
void far _loadds count_down_self_destruct(void);
void far _loadds mechanoid_tick(void);
void far _loadds run_mechanoid(void);
void far _loadds ground_forces_tick(void);
void far _loadds ground_forces_fire(void);

/* ---- G07.C ---- */
Command far * far _loadds find_command(char far *text, Command far *table, int count);
void far _loadds game_input(void);
void far _loadds cmd_help(void);
void far _loadds cmd_quit(void);
void far _loadds cmd_top(void);
void far _loadds cmd_name(void);
void far _loadds cmd_give(void);
void far _loadds cmd_bank(void);
void far _loadds bank_borrow(long amount);
void far _loadds bank_repay(long amount);
void far _loadds cmd_report(void);
void far _loadds list_provinces(char far *owner);
void far _loadds cmd_self_destruct(void);
void far _loadds cmd_send(void);
void far _loadds cmd_encrypt(void);
void far _loadds cmd_silence(void);
void far _loadds cmd_who(void);
void far _loadds cmd_velocity(void);
void far _loadds cmd_heading(void);
void far _loadds cmd_jump(void);
void far _loadds cmd_map(void);
void far _loadds cmd_survey(void);
char far * far _loadds rating_text(int value);
char far * far _loadds percent_text(int value);
char far * far _loadds quantity_text(long value);
void far _loadds cmd_target(void);
void far _loadds target_tank(void);
void far _loadds target_bearing(void);
void far _loadds target_zone(void);
void far _loadds target_troops(void);
void far _loadds target_resources(void);
void far _loadds describe_defenders(void);
void far _loadds cmd_sight(void);
void far _loadds cmd_scan(void);
void far _loadds cmd_long_range_scan(void);
void far _loadds cmd_short_range_scan(void);
void far _loadds draw_short_range_scan(int scale);
void far _loadds cmd_display(void);
void far _loadds cmd_fire_control_report(void);
void far _loadds cmd_damage_report(void);
char far * far _loadds damage_text(int value);
char far * far _loadds heat_text(int value);
void far _loadds cmd_incoming_report(void);
void far _loadds cmd_helm(void);
void far _loadds cmd_repair(void);
void far _loadds cmd_load(void);
void far _loadds cmd_list(void);
void far _loadds cmd_add(void);
void far _loadds cmd_drop(void);
void far _loadds cmd_build(void);
void far _loadds cmd_remove(void);
void far _loadds cmd_set(void);
void far _loadds cmd_ecm(void);
void far _loadds cmd_antimissile(void);
void far _loadds cmd_hologram(void);
void far _loadds cmd_shield(void);
void far _loadds cmd_screen(void);
void far _loadds cmd_debug(void);
void far _loadds debug_tank(void);
void far _loadds select_province_db(void);
void far _loadds cmd_sysop_set(void);

/* ---- G08.C ---- */
int far _loadds check_activation(char far *name, char far *password);
char far * far _loadds decode_activation(ActivationRecord far *record, unsigned char far *key);
ActivationRecord far * far _loadds find_activation(char far *name, ActivationRecord far *records, int count);
#endif
