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
/* +0x01 */ char far *name;
/* +0x05 */ int cover;             /*   percent added to or taken from a hit      */
/* +0x07 */ char far *color;       /*   ANSI sequence                             */
} Terrain;

typedef struct {                /* weapon_types[16]                            */
/* +0x00 */ char far *name;
/* +0x04 */ void (far *fire)(void);
/* +0x08 */ void (far *impact)(int weapon, int attacker, int prov_row, int prov_col, int zone_row, int zone_col);
/* +0x0C */ int max_ammo;
/* +0x0E */ int range;
/* +0x10 */ int reload_time;
/* +0x12 */ int speed;             /*   zones a missile covers per tick           */
/* +0x14 */ int blast_radius;
/* +0x16 */ int flags;             /*   1 reloads (others recharge), 2 energy, 16 nuclear; matched with ArmorType.immunity */
/* +0x18 */ int damage;
/* +0x1A */ long price;
} WeaponType;

typedef struct {                /* hull_types[6]                               */
/* +0x00 */ char far *name;
/* +0x04 */ int weapon_banks;
/* +0x06 */ int weight_limit;
/* +0x08 */ int min_chassis;
/* +0x0A */ int cargo_capacity;
/* +0x0C */ int max_damage;
/* +0x0E */ int unused;
/* +0x10 */ long price;
} HullType;

typedef struct {                /* chassis_types[5]                            */
/* +0x00 */ char far *name;
/* +0x04 */ int terrain_limit;     /*   highest terrain type it can enter         */
/* +0x06 */ int top_speed;
/* +0x08 */ long price;
} ChassisType;

typedef struct {                /* armor_types[7]                              */
/* +0x00 */ char far *name;
/* +0x04 */ int damage_bonus;      /*   added to HullType.max_damage              */
/* +0x06 */ int immunity;          /*   WeaponType.flags that have no effect      */
/* +0x08 */ long price;
} ArmorType;

typedef struct {                /* fire_control_types[5]                       */
/* +0x00 */ char far *name;
/* +0x04 */ int accuracy;
/* +0x06 */ int target_range;
/* +0x08 */ int sight_range;
/* +0x0A */ int reliability;
/* +0x0C */ long price;
} FireControlType;

typedef struct {                /* system_types[5]: SHI, SCR, AMS, ECM, HOLO   */
/* +0x00 */ char far *code;
/* +0x04 */ char far *name;
/* +0x08 */ int timer;             /*   what SystemSlot.timer is charged to       */
/* +0x0A */ int counter;           /*   what SystemSlot.counter is charged to     */
/* +0x0C */ int unused;
/* +0x0E */ long price;
} SystemType;

typedef struct {                /* tank_models[14]: 8 for sale, 6 mechanoids   */
/* +0x00 */ char far *name;
/* +0x04 */ int hull, chassis, fire_control, armor;
/* +0x0C */ int weapons[10];       /*   catalog numbers, -1 for none              */
/* +0x20 */ int systems[10];
/* +0x34 */ long price;
/* +0x38 */ int spawn_chance;
/* +0x3A */ int kill_score;
} TankModel;

/* ---- records of the three data files ---- */
typedef struct {                /* one weapon bank of a tank                   */
/* +0x00 */ int flags;             /*   1 installed, 4 destroyed; 2 is cleared but never tested */
/* +0x02 */ int type;              /*   index in weapon_types                     */
/* +0x04 */ int damage;
/* +0x06 */ int reload_time;
/* +0x08 */ int load_timer;
/* +0x0A */ int ammo;
} WeaponSlot;

typedef struct {                /* one defense system of a tank                */
/* +0x00 */ int flags;             /*   1 installed, 2 active, 4 destroyed, 8 charging */
/* +0x02 */ int type;              /*   index in system_types                     */
/* +0x04 */ int damage;
/* +0x06 */ int timer;             /*   hologram: ticks left                      */
/* +0x08 */ int counter;           /*   AMS: rounds left; hologram: recharge ticks */
/* +0x0A */ int value;             /*   AMS: heat; hologram: false bearing        */
} SystemSlot;

typedef struct {                /* INFCTAFV.DAT                                */
/* +0x00 */ char userid[30];
/* +0x1E */ int id;
/* +0x20 */ char name[30];
/* +0x3E */ int model;             /*   index in tank_models, -1 for custom       */
/* +0x40 */ int hull;
/* +0x42 */ int chassis, chassis_damage;
/* +0x46 */ int fire_control, fire_control_damage;
/* +0x4A */ int armor;
/* +0x4C */ int heading, new_heading;
/* +0x50 */ int top_speed;
/* +0x52 */ int terrain_limit;
/* +0x54 */ int speed, new_speed;
/* +0x58 */ int prov_row, prov_col;
/* +0x5C */ int zone_row, zone_col;
/* +0x60 */ int max_damage, damage;
/* +0x64 */ int kills;
/* +0x66 */ int flags;             /*   1 in a factory                            */
/* +0x68 */ WeaponSlot weapons[10];
/* +0xE0 */ SystemSlot systems[10];
/* +0x158 */ char unused[6];
} Tank;

typedef struct {                /* INFCTUSR.DAT                                */
/* +0x00 */ char userid[30];
/* +0x1E */ long score;            /*   ruler_score + combat_score                */
/* +0x22 */ long ruler_score;
/* +0x26 */ long combat_score;
/* +0x2A */ long cash;
/* +0x2E */ int kills;
/* +0x30 */ long population;       /*   of all provinces                          */
/* +0x34 */ int flags;             /*   1 superpower, 2 has had the free capital  */
/* +0x36 */ int last_tank_id;
/* +0x38 */ char nation[30];
/* +0x56 */ long debt;
/* +0x5A */ long total_borrowed;
/* +0x5E */ char unused[31];
} Account;

typedef struct {                /* INFCTMAP.DAT                                */
/* +0x00 */ int row, col;
/* +0x04 */ char owner[30];
/* +0x22 */ char name[30];
/* +0x40 */ unsigned char terrain[ZONE_ROWS * ZONE_COLS];
/* +0x202 */ unsigned char buildings[ZONE_ROWS * ZONE_COLS];   /* 1 capital, 2 factory */
/* +0x3C4 */ int loyalty, education, aggression;               /* 0 to 3 */
/* +0x3CA */ int farming_labor, refining_labor, mining_labor;  /* percent */
/* +0x3D0 */ int grain_quality, oil_quality, mineral_quality;  /* 0 to 3 */
/* +0x3D6 */ int grain, oil, minerals;
/* +0x3DC */ long population;
/* +0x3E0 */ long troops, max_troops;
/* +0x3E8 */ int growth_rate, levy_rate, tax_rate;
/* +0x3EE */ int orders;            /*   1 fortified formation, 2 strategic attack */
/* +0x3F0 */ int nukes;
/* +0x3F2 */ int guard_percent;     /*   share of the troops in the Imperial Guard */
/* +0x3F4 */ long guard_troops, army_troops;
/* +0x3FC */ char unused[6];
} Province;

typedef struct {                /* demo counter in the BBS's generic database  */
/* +0x00 */ char userid[30];
/* +0x1E */ char module[25];
/* +0x37 */ int days_used;
/* +0x39 */ char unused[50];
} DemoRecord;

/* ---- one player or mechanoid in the game ---- */
typedef struct { int weapon, attacker, distance; } IncomingMissile;
typedef struct { int weapon, prov_row, prov_col, zone_row, zone_col, distance; } OutgoingMissile;

typedef struct {
/* +0x00 */ int channel;
/* +0x02 */ unsigned char letter;  /*   on the map                                */
/* +0x03 */ int flags;             /*   1 in the game, 2 account read, 8 radio silence, 16 firing on resources, 32 on troops */
/* +0x05 */ int encrypt_key;
/* +0x07 */ int target;            /*   session number, or a bearing              */
/* +0x09 */ int target_type;       /*   1 none, 2 tank, 3 bearing, 4 troops, 5 resources, 6 zone */
/* +0x0B */ int aim_prov_row, aim_prov_col, aim_zone_row, aim_zone_col;
/* +0x13 */ int last_attacker;     /*   -99 for ground troops                     */
/* +0x15 */ int self_destruct;     /*   ticks left                                */
/* +0x17 */ int combat_timer;      /*   cannot quit until it has run out          */
/* +0x19 */ IncomingMissile incoming[10];
/* +0x55 */ OutgoingMissile outgoing[10];
/* +0xCD */ Account far *account;
/* +0xD1 */ Province far *province;
/* +0xD5 */ Tank far *tank;
} Session;

/* ---- command and activation tables ---- */
typedef struct {
/* +0x00 */ char far *name;
/* +0x04 */ void (far *handler)(void);
/* +0x08 */ int needs_credits;
/* +0x0A */ int sysop_only;
/* +0x0C */ int allowed_in_factory;
} Command;

typedef struct {
/* +0x00 */ char far *name;
/* +0x04 */ int message;           /*   number in INFCTMSG.MSG                    */
} HelpTopic;

typedef struct {
/* +0x00 */ char far *name;
/* +0x04 */ char far *description;
/* +0x08 */ char matrix[10][10];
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

/* @PROTOTYPES@ */
#endif
