/* SEG7.C with literal storage named. */
extern unsigned char nt_text_411351[]; /* Used by cmd_who */
extern unsigned char nt_text_411512[]; /* Used by damage_text */
extern unsigned char nt_text_411518[]; /* Used by damage_text */
extern unsigned char nt_text_411521[]; /* Used by damage_text */
extern unsigned char nt_text_411527[]; /* Used by damage_text */
extern unsigned char nt_text_411537[]; /* Used by heat_text */
extern unsigned char nt_text_41153c[]; /* Used by heat_text */
extern unsigned char nt_text_411543[]; /* Used by heat_text */
extern unsigned char nt_text_411548[]; /* Used by heat_text */
extern unsigned char nt_text_41154c[]; /* Used by heat_text */
extern unsigned char armors[];    /* Armors */
extern unsigned char ct_accounts[]; /* Account database handle */
extern unsigned char ct_armors[]; /* Armors */
extern unsigned char ct_cloak[];  /* Cloak */
extern unsigned char ct_credit_limit[]; /* Credit limit */
extern unsigned char ct_extra_sessions[]; /* Extra sessions */
extern unsigned char ct_interest[]; /* Interest */
extern unsigned char ct_maps[];   /* Province database handle */
extern unsigned char ct_use_color[]; /* Use color */
extern unsigned char ct_capital_cost[]; /* Capital cost */
extern unsigned char ct_factory_cost[]; /* Factory cost */
extern unsigned char ct_max_factories[]; /* Maximum factories */
extern unsigned char ct_top_player_count[]; /* Top player count */
extern unsigned char ct_bank_total_limit[]; /* Bank total limit */
extern unsigned char ct_bank_loan_limit[]; /* Bank loan limit */
extern unsigned char ct_give_minimum_balance[]; /* Give minimum balance */
extern unsigned char ct_other[];  /* Other */
extern unsigned char ct_production_cost[]; /* Production cost */
extern unsigned char ct_rank_threshold[]; /* Rank threshold */
extern unsigned char ct_sessions[]; /* Session table indexed by channel */
extern unsigned char ct_skills[]; /* Skills */
extern unsigned char ct_tank_types[]; /* Tank types */
extern unsigned char ct_tanks[];  /* Tank database handle */
extern unsigned char ct_weapons[]; /* Weapons */
extern unsigned char ct_world_size[]; /* World size */
extern unsigned char event_text[]; /* Shared by attack_troops and destroy_tank */
extern unsigned char hulls[];     /* Hulls */
#include "CODE_ALIASES.H"
#include "IMPORT_ALIASES.H"
/* NT message index shift applied. */
/* NT PORT DRAFT: verify each function before accepting it.
 * DOS provenance: part05.c; see analysis/input-fingerprints.json. */
/* Cybertank part05. Recovered field names describe observed use. */
#include "common.h"
#include "INFCTMSG.H"
#pragma pack(4)
typedef struct { int /* +0x00 */ flags, /* +0x04 */ type, /* +0x08 */ damage, /* +0x0C */ reload_time, /* +0x10 */ load_timer, /* +0x14 */ ammo; } P05Equipment;
typedef union {
    P05Equipment /* +0x00 */ equipment[10]; /* Equipment */
    struct {
        P05Equipment /* +0x00 */ shield, /* +0x18 */ screen; /* Shield, Video memory and cursor settings */
        int /* +0x30 */ ams_flags, /* +0x34 */ ams_kind, /* +0x38 */ ams_damage, /* +0x3C */ ams_timer; /* Ams flags, Ams kind, Ams damage, Ams timer */
        int /* +0x40 */ charge;                     /* anti-missile rounds */
        int /* +0x44 */ ams_heat; /* Ams heat */
        P05Equipment /* +0x48 */ ecm; /* Ecm */
        unsigned /* +0x60 */ flags;                 /* flags of the hologram slot */
        int /* +0x64 */ hologram_kind, /* +0x68 */ hologram_damage; /* Hologram kind, Hologram damage */
        int /* +0x6C */ phase_ticks; /* Phase ticks */
        int /* +0x70 */ recovery_ticks; /* Recovery ticks */
    } /* +0x00 */ phase;
} P05Systems;
typedef struct {
    char /* +0x00 */ userid[30];  /* BBS account identifier */
    short /* +0x1E */ id;         /* Id */
    char /* +0x20 */ name[30];    /* Display name */
    short /* +0x3E */ model, /* +0x40 */ hull, /* +0x42 */ chassis, /* +0x44 */ chassis_damage; /* Model, Hull, Chassis, Chassis damage */
    short /* +0x46 */ fire_control, /* +0x48 */ fire_control_damage, /* +0x4A */ armor; /* Fire control, Fire control damage, Equipped armor */
    short /* +0x4C */ heading, /* +0x4E */ new_heading, /* +0x50 */ top_speed, /* +0x52 */ terrain_limit, /* +0x54 */ speed, /* +0x56 */ new_speed; /* Heading, New heading, Maximum movement speed, Terrain limit, Speed, New speed */
    short /* +0x58 */ prov_row, /* +0x5A */ prov_col, /* +0x5C */ zone_row, /* +0x5E */ zone_col; /* Prov row, Prov col, Zone row, Zone col */
    short /* +0x60 */ max_damage, /* +0x62 */ damage, /* +0x64 */ kills; /* Damage the hull can withstand, Base damage per hit, Kills */
    unsigned short /* +0x66 */ flags; /* Flags */
    P05Equipment /* +0x68 */ weapons[10]; /* Weapons */
    P05Systems /* +0x158 */ systems; /* Systems */
} P05Tank;
typedef struct {
    char /* +0x00 */ userid[30];  /* BBS account identifier */
    long /* +0x20 */ score, /* +0x24 */ ruler_score, /* +0x28 */ combat_score; /* Accumulated points, Ruler score, Combat score */
    long /* +0x2C */ cash;        /* Money carried */
    short /* +0x30 */ kills;      /* Kills */
    long /* +0x34 */ population;  /* Population */
    short /* +0x38 */ flags, /* +0x3A */ last_tank_id; /* Flags, Last tank id */
    char /* +0x3C */ nation[30];  /* Nation */
    long /* +0x5C */ debt, /* +0x60 */ total_borrowed; /* Debt, Total borrowed */
    char /* +0x64 */ unk_0x64[32]; /* Unk 0x64 */
} P05Account;
typedef struct {
    short /* +0x00 */ row, /* +0x02 */ col; /* Vertical map coordinate, Horizontal map coordinate */
    char /* +0x04 */ owner[30], /* +0x22 */ name[30]; /* Owner, Display name */
    unsigned char /* +0x40 */ terrain[450], /* +0x202 */ buildings[450]; /* Terrain, Buildings */
    short /* +0x3C4 */ loyalty, /* +0x3C6 */ education, /* +0x3C8 */ aggression; /* Loyalty, Education, Aggression */
    short /* +0x3CA */ farming_labor, /* +0x3CC */ refining_labor, /* +0x3CE */ mining_labor; /* Farming labor, Refining labor, Mining labor */
    short /* +0x3D0 */ grain_quality, /* +0x3D2 */ oil_quality, /* +0x3D4 */ mineral_quality; /* Grain quality, Oil quality, Mineral quality */
    short /* +0x3D6 */ grain, /* +0x3D8 */ oil, /* +0x3DA */ minerals; /* Grain, Oil, Minerals */
    long /* +0x3DC */ population, /* +0x3E0 */ troops, /* +0x3E4 */ max_troops; /* Population, Troops, Maximum troops */
    short /* +0x3E8 */ growth_rate, /* +0x3EA */ levy_rate, /* +0x3EC */ tax_rate; /* Growth rate, Levy rate, Tax rate */
    short /* +0x3EE */ orders;    /* Orders */
} P05Map;
typedef struct {
    short /* +0x00 */ channel;    /* Channel */
    char /* +0x02 */ letter;      /* Letter */
    unsigned /* +0x04 */ flags;   /* Flags */
    int /* +0x08 */ encrypt_key, /* +0x0C */ target, /* +0x10 */ target_type; /* Encrypt key, Target, Target type */
    int /* +0x14 */ aim_prov_row, /* +0x18 */ aim_prov_col, /* +0x1C */ aim_zone_row, /* +0x20 */ aim_zone_col; /* Aim prov row, Aim prov col, Aim zone row, Aim zone col */
    int /* +0x24 */ last_attacker, /* +0x28 */ self_destruct, /* +0x2C */ combat_timer; /* Last attacker, Self destruct, Combat timer */
    int /* +0x30 */ incoming[10][3], /* +0xA8 */ outgoing[10][6];
    P05Account * /* +0x198 */ account; /* Current player account */
    P05Map * /* +0x19C */ province; /* Current map province */
    P05Tank * /* +0x1A0 */ tank;  /* Active tank record */
} P05User;
typedef struct {
    char /* +0x00 */ other_systems[4][24];          /* the four rows before the hologram */
    char * /* +0x60 */ code, * /* +0x64 */ description; /* Code, */
    int /* +0x68 */ phase_ticks;  /* Phase ticks */
    int /* +0x6C */ recovery_ticks; /* Recovery ticks */
} P05Timing;
#pragma pack()
extern P05User  *  p05_current;   /* P05 current */
extern P05User  *  p05_users;     /* P05 users */
extern P05Timing  p05_timing;     /* P05 timing */
extern long  p05_deposit_limit;   /* P05 deposit limit */
extern long  p05_bank_limit;      /* P05 bank limit */
char  *  format_number(long value);
void  send_to_channel(int channel);
void  damage_component(P05User  *user, int damage);
extern __declspec(dllimport) char  _ctype[]; /* Ctype */
extern __declspec(dllimport) char  *  p05_argv[]; /* P05 argv */
void  destroy_tank(P05User  *user);

extern void  *  p05_messages;     /* P05 messages */
extern int p05_hazard_tick;       /* P05 hazard tick */

#pragma pack(4)
typedef struct {
    char  * /* +0x00 */ name;     /* Display name */
    void ( * /* +0x04 */ handler)(void); /* Handler */
    int /* +0x08 */ key_required; /* Key required */
    int /* +0x0C */ privilege_required; /* Privilege required */
    int /* +0x10 */ allowed_status; /* Allowed status */
} P05Command;
typedef struct {
    char  * /* +0x00 */ name;     /* Display name */
    int /* +0x04 */ message;      /* Message */
} P05Help;
typedef struct {
    long /* +0x00 */ flags;       /* Flags */
    unsigned long /* +0x04 */ tckrst, /* +0x08 */ tckonl; /* Tckrst, Tckonl */
    long /* +0x0C */ baud;        /* Baud */
    int /* +0x10 */ usrcls;       /* Usrcls */
    int * /* +0x14 */ keys;       /* Keys */
    int /* +0x18 */ state, /* +0x1C */ substt, /* +0x20 */ lofstt, /* +0x24 */ usetmr, /* +0x28 */ minut4, /* +0x2C */ countr, /* +0x30 */ pfnacc, /* +0x34 */ nazapc, /* +0x38 */ linlim, /* +0x3C */ lingo, /* +0x40 */ entstt; /* State, Substt, Lofstt, Usetmr, Minut4, Countr, Pfnacc, Nazapc, Linlim, Lingo, Entstt */
    void * /* +0x44 */ cltptr;    /* Cltptr */
    void (* /* +0x48 */ polrou)(void); /* Polrou */
    short /* +0x4C */ crdrat;     /* Crdrat */
} P05Session;
#pragma pack()
extern P05Command p05_commands[]; /* P05 commands */
extern P05Command  *p05_command;  /* P05 command */
extern P05Help p05_help[];        /* P05 help */
extern long  p05_help_value;      /* P05 help value */
extern __declspec(dllimport) P05Session  *  p05_session; /* P05 session */
extern __declspec(dllimport) short p05_module; /* P05 module */
extern void  *  p05_tank_db;      /* P05 tank database */
extern void  *  p05_account_db;   /* P05 account database */
extern int  p05_list_limit;       /* P05 list limit */
int  has_prefix(char  *text, char  *prefix);

extern char p05_word_tank[];      /* Used by cmd_name */
extern char p05_word_map[];       /* Used by cmd_name */
extern char p05_word_account[];   /* Shared by cmd_name and cmd_report */
extern char p05_word_balance[];   /* Used by cmd_bank */
extern char p05_word_deposit[];   /* Used by cmd_bank */
extern char p05_word_withdraw[];  /* Used by cmd_bank */
extern char p05_word_list[];      /* Used by cmd_report */
extern char p05_word_active[];    /* Used by cmd_report */
extern char p05_word_inactive[];  /* Used by cmd_report */
extern char p05_word_enable[];    /* Used by cmd_self_destruct */
extern char p05_word_disable[];   /* Used by cmd_self_destruct */
extern void  *  p05_map_db;       /* P05 map database */
extern long  p05_transfer_minimum; /* P05 transfer minimum */
extern long  p05_deposit_rate;    /* P05 deposit rate */
extern int  p05_rate;             /* P05 rate */
extern __declspec(dllimport) int  p05_other; /* P05 other */
extern __declspec(dllimport) char  *  p05_owner; /* P05 owner */
#define p05_channel usrnum
extern short p05_key[2];          /* P05 key */
int  find_online_user(char  *name);
int  tank_distance(P05Tank  *a, P05Tank  *b);

#pragma pack(4)
typedef struct {
    short /* +0x00 */ row, /* +0x02 */ col; /* Vertical map coordinate, Horizontal map coordinate */
    char /* +0x04 */ owner[30];   /* Owner */
    char /* +0x22 */ name[30];    /* Display name */
    unsigned char /* +0x40 */ terrain[450], /* +0x202 */ buildings[450]; /* Terrain, Buildings */
    short /* +0x3C4 */ loyalty, /* +0x3C6 */ education, /* +0x3C8 */ aggression; /* Loyalty, Education, Aggression */
    short /* +0x3CA */ farming_labor, /* +0x3CC */ refining_labor, /* +0x3CE */ mining_labor; /* Farming labor, Refining labor, Mining labor */
    short /* +0x3D0 */ grain_quality, /* +0x3D2 */ oil_quality, /* +0x3D4 */ mineral_quality; /* Grain quality, Oil quality, Mineral quality */
    short /* +0x3D6 */ grain, /* +0x3D8 */ oil, /* +0x3DA */ minerals; /* Grain, Oil, Minerals */
    long /* +0x3DC */ population; /* Population */
    long /* +0x3E0 */ troops;     /* Troops */
    long /* +0x3E4 */ max_troops; /* Maximum troops */
    short /* +0x3E8 */ growth_rate, /* +0x3EA */ levy_rate, /* +0x3EC */ tax_rate, /* +0x3EE */ orders; /* Growth rate, Levy rate, Tax rate, Orders */
    short /* +0x3F0 */ nukes;     /* Nukes */
    short /* +0x3F2 */ guard_percent; /* Guard percent */
    long /* +0x3F4 */ guard_troops, /* +0x3F8 */ army_troops; /* Guard troops, Army troops */
    char /* +0x3FC */ unk_0x3FC[8]; /* Unk 0x3fc */
} P05Record;
#pragma pack()

extern int  p05_bot_count;        /* P05 bot count */
extern int  p05_friendly_fire;    /* P05 friendly fire */
extern int  p05_minimum_level;    /* P05 minimum level */
extern int  p05_detection_range;  /* P05 detection range */
extern P05User  *  p05_target;    /* P05 target */
extern int p05_directions[8];     /* P05 directions */
extern char p05_error_current[];  /* P05 error current */
extern char p05_error_target[];   /* P05 error target */
#pragma pack(4)
typedef struct {
    char * /* +0x00 */ name;      /* Display name */
    void (* /* +0x04 */ fire)(void); /* Weapon firing callback */
    void (* /* +0x08 */ impact)(int, int, int, int, int, int); /* Handler invoked when the shot lands */
    int /* +0x0C */ max_ammo, /* +0x10 */ range, /* +0x14 */ reload_time, /* +0x18 */ speed, /* +0x1C */ blast_radius, /* +0x20 */ flags, /* +0x24 */ damage;
    long /* +0x28 */ price;       /* Purchase price */
} P05WeaponType;
typedef struct {
    char * /* +0x00 */ name;      /* Display name */
    int /* +0x04 */ accuracy, /* +0x08 */ target_range, /* +0x0C */ sight_range, /* +0x10 */ reliability; /* Accuracy, Target range, Sight range, Reliability */
    long /* +0x14 */ price;       /* Purchase price */
} P05TankClass;
#pragma pack()
extern P05WeaponType  p05_weapon_types[]; /* P05 weapon types */
extern P05TankClass  p05_tank_classes[]; /* P05 tank classes */
int  find_target(void);
int  count_hunters(int channel);
int  tank_bearing(P05Tank  *a, P05Tank  *b);
int  nearest_heading(int bearing);
void  fire_weapon(int slot);

/* Compile-time checks for the recovered 16-bit packed layouts. */

/* Global common-expression optimization follows the observed function code.
 * The driver retains -c -ml -2 -O1 -Z- -W- for the translation unit. */

void   run_hologram(void);
void   count_down_self_destruct(void);
void   mechanoid_tick(void);
void   run_mechanoid(void);
void   ground_forces_tick(void);
void   ground_forces_fire(void);

/* NE 0006:1356. */
#ifdef CT_BUILD_run_hologram
/* Run hologram.
 */
void   run_hologram(void)
{
    if (p05_current->tank->systems.phase.flags & 2) {
        if (--p05_current->tank->systems.phase.phase_ticks <= 0) {
            p05_current->tank->systems.phase.flags &= ~2;
            p05_current->tank->systems.phase.flags |= 8;
            p05_current->tank->systems.phase.recovery_ticks = p05_timing.recovery_ticks;
            prfmsg(HOLORDY);
            prfmsg(HOLOSPNT);
            send_to_channel(usrnum);
        }
    } else if (p05_current->tank->systems.phase.flags & 8) {
        if (--p05_current->tank->systems.phase.recovery_ticks <= 0) {
            p05_current->tank->systems.phase.flags &= ~8;
            p05_current->tank->systems.phase.phase_ticks = p05_timing.phase_ticks;
            prfmsg(TARGIDIR);
            send_to_channel(usrnum);
        }
    }
}
#else
void   run_hologram(void);
#endif

/* NE 0006:145f. */
#ifdef CT_BUILD_count_down_self_destruct
/* Count down self destruct.
 */
void   count_down_self_destruct(void)
{
    if (--p05_current->self_destruct == 0) {
        prfmsg(SELFSTOP);
        send_to_channel(usrnum);
        destroy_tank(p05_current);
    } else {
        prfmsg(SELFNOW, p05_current->self_destruct);
        send_to_channel(usrnum);
    }
}
#else
void   count_down_self_destruct(void);
#endif

/* NE 0006:14d0. */
#ifdef CT_BUILD_mechanoid_tick
/* Mechanoid tick.
 */
void   mechanoid_tick(void)
{
    setmbk(p05_messages);
    p05_current = p05_users + nterms;
    for (usrnum = nterms; usrnum < nterms + p05_bot_count; ++p05_current, ++usrnum) {
        run_mechanoid();
        clrprf();
    }
    rtkick(6, mechanoid_tick);
}
#else
void   mechanoid_tick(void);
#endif

/* NE 0006:1580. */
#ifdef CT_BUILD_run_mechanoid
/* Run mechanoid.
 */
void   run_mechanoid(void)
{
    P05User  *scan;               /* Scan */
    register int j;
    int bearing;                  /* Bearing */
    int distance;                 /* Distance */
    int saved_target;             /* Saved target */
    register int i;

    int kind;                     /* Kind */
    if (find_target() == -1)
        p05_current->target_type = 1;
    if (p05_current->target_type == 1) {
        for (j = 0, scan = p05_users; j < nterms; ++j, ++scan) {
            if ((scan->flags & 1) &&
                tank_distance(p05_current->tank, scan->tank) <= p05_detection_range &&
                scan->account->kills >= p05_minimum_level) {
                if (!(i = count_hunters(j)) || (i && p05_friendly_fire)) {
                    p05_current->target_type = 2;
                    p05_current->target = j;
                    if (find_target() == -1)
                        p05_current->target_type = 1;
                }
            }
        }
    } else if (rand() % 101 < 1) {
        p05_current->target_type = 1;
        p05_current->tank->new_speed = p05_current->tank->top_speed;
        p05_current->tank->new_heading = p05_directions[rand() % 8];
    }
    if (p05_current->target_type == 1) {
        if (rand() % 100 + 1 < 5) {
            p05_current->tank->new_speed = rand() % (p05_current->tank->top_speed + 1);
            p05_current->tank->new_heading = p05_directions[rand() % 8];
        }
    } else if (p05_current->target_type == 2) {
        bearing = tank_bearing(p05_current->tank, p05_target->tank);
        p05_current->tank->new_heading = nearest_heading(bearing);
        p05_current->tank->new_speed = p05_current->tank->top_speed;
    }
    if (find_target() == -1)
        p05_current->target_type = 1;
    if (p05_current->target_type != 1 && p05_current->target <= nterms) {
        distance = tank_distance(p05_current->tank, p05_target->tank);
        for (i = 0; i < 10; ++i)
            if (p05_current->tank->systems.equipment[i].flags & 2)
                p05_current->tank->systems.equipment[i].flags &= ~2;
        for (i = 0; i < 10; ++i) {
            if ((p05_current->tank->weapons[i].flags & 1) &&
                (kind = p05_current->tank->weapons[i].type) != -1 &&
                p05_current->tank->weapons[i].load_timer <= 0 &&
                p05_weapon_types[kind].range >= distance &&
                p05_weapon_types[kind].blast_radius <= distance) {
                ++p05_current->tank->weapons[i].ammo;
                fire_weapon(i);
            }
        }
        if (find_target() == -1)
            p05_current->target_type = 1;
        if (p05_current->target_type != 1 && p05_current->target <= nterms) {
            if (!p05_current)
                catastro(p05_error_current);
            saved_target = p05_current->target;
            if (saved_target < 0 || saved_target >= nterms)
                catastro(p05_error_target, saved_target);
            p05_current->target = tank_bearing(p05_current->tank, p05_target->tank);
            p05_current->target_type = 3;
            for (i = 0; i < 10; ++i) {
                if ((p05_current->tank->weapons[i].flags & 1) &&
                    (kind = p05_current->tank->weapons[i].type) != -1 &&
                    p05_current->tank->weapons[i].load_timer <= 0 &&
                    p05_weapon_types[kind].range >= distance &&
                    p05_weapon_types[kind].blast_radius <= distance) {
                    ++p05_current->tank->weapons[i].ammo;
                    fire_weapon(i);
                }
            }
            p05_current->target_type = 2;
            p05_current->target = saved_target;
            for (i = 0; i < 10; ++i) {
                if (p05_current->tank->systems.equipment[i].flags & 1) {
                    if (i == 2 && p05_current->tank->systems.phase.charge < 100)
                        p05_current->tank->systems.phase.charge = 10000;
                    if (rand() % 101 > p05_tank_classes[p05_current->tank->fire_control].accuracy)
                        p05_current->tank->systems.equipment[i].flags &= ~2;
                    else
                        p05_current->tank->systems.equipment[i].flags |= 2;
                }
            }
        }
    }
}
#else
void   run_mechanoid(void);
#endif

/* NE 0006:1bdd. */
#ifdef CT_BUILD_ground_forces_tick
/* Ground forces tick.
 */
void   ground_forces_tick(void)
{
    int divisor = 2;              /* Divisor */
    setmbk(p05_messages);
    p05_current = p05_users;
    for (usrnum = 0; usrnum < nterms; ++p05_current, ++usrnum) {
        if ((p05_current->flags & 1) &&
            ((p05_current->flags & 32) || (p05_current->flags & 16))) {
            if (p05_current->province->orders & 1) {
                if (++p05_hazard_tick % divisor == 0) ground_forces_fire();
            } else ground_forces_fire();
            clrprf();
        }
    }
    rtkick(8, ground_forces_tick);
}
#else
void   ground_forces_tick(void);
#endif

/* NE 0006:1cd5. */
#ifdef CT_BUILD_ground_forces_fire
/* Ground forces fire.
 */
void   ground_forces_fire(void)
{
    int damage;                   /* Base damage per hit */
    int chance;                   /* Chance */
    damage = 4 * ((p05_current->province->orders & 1) ? 2 : 1) *
        (p05_current->province->loyalty == 0 ? 1 : p05_current->province->loyalty) +
        p05_current->province->aggression;
    damage = rand() % damage + 1;
    if (p05_current->province->orders & 2) {
        damage = damage / 2;
        prfmsg(ATKKILLD, damage);
    } else {
        prfmsg(ATKDMG2, damage);
    }
    outprf(usrnum);
    p05_current->tank->damage = p05_current->tank->damage + damage;
    p05_current->last_attacker = -99;
    if (p05_current->tank->damage > p05_current->tank->max_damage) {
        destroy_tank(p05_current);
    } else {
        if (p05_current->province->orders & 2)
            chance = damage * 2;
        else
            chance = damage;
        if (rand() % 101 <= chance) {
            damage_component(p05_current, damage);
            send_to_channel(usrnum);
        }
    }
}
#else
void   ground_forces_fire(void);
#endif


P05Command  *   find_command(char  *text, P05Command  *table, int count);
void   game_input(void);
void   cmd_help(void);
void   cmd_quit(void);
void   cmd_top(void);
void   cmd_name(void);
void   cmd_give(void);
void   cmd_bank(void);
void   bank_borrow(long amount);
void   bank_repay(long amount);
void   cmd_report(void);
void   list_provinces(char  *owner);
void   cmd_self_destruct(void);
void   cmd_send(void);
void   cmd_encrypt(void);
void   cmd_silence(void);
void   cmd_who(void);

/* NE 0007:0000. */
P05Command  *   find_command(char  *text, P05Command  *table, int count);

/* NE 0007:00ff. */
void   game_input(void);

/* NE 0007:0218. */
void   cmd_help(void);

/* NE 0007:02c6. */
void   cmd_quit(void);

/* NE 0007:03c4. */
void   cmd_top(void);

/* NE 0007:04a6. */
void   cmd_name(void);

/* NE 0007:0744. */
void   cmd_give(void);

/* NE 0007:09a6. */
void   cmd_bank(void);

/* NE 0007:0b60. */
void   bank_borrow(long amount);

/* NE 0007:0c89. */
void   bank_repay(long amount);

/* NE 0007:0d85. */
void   cmd_report(void);

/* NE 0007:0eaf. */
void   list_provinces(char  *owner);

/* NE 0007:0fef. */
void   cmd_self_destruct(void);

/* NE 0007:1121. */
void   cmd_send(void);

/* NE 0007:12c2. */
void   cmd_encrypt(void);

/* NE 0007:136c. */
void   cmd_silence(void);

/* NE 0007:139b. */
void   cmd_who(void);




#undef PART01_SEGMENT
#undef PART03_SEGMENT
#undef PART04_SEG
/* NT message index shift applied. */
/* NT PORT DRAFT: verify each function before accepting it.
 * DOS provenance: part06.c; see analysis/input-fingerprints.json. */
/* Cybertank part06: recovered structured C, original NE addresses below. */
#include "common.h"

extern __declspec(dllimport) int  ct06_argc; /* Ct06 argc */
extern __declspec(dllimport) char  *  ct06_argv[]; /* Ct06 argv */
extern __declspec(dllimport) char  ct06_ctype[]; /* Ct06 ctype */
#define margc ct06_argc
#define margv ct06_argv
#undef isalpha
#define isalpha(c) (ct06_ctype[(unsigned char)(c) + 1] & 12)

#pragma pack(4)
typedef struct { unsigned /* +0x00 */ flags; int /* +0x04 */ type, /* +0x08 */ damage, /* +0x0C */ reload_time, /* +0x10 */ load_timer, /* +0x14 */ ammo; } Ct06Slot;
typedef struct {
    char /* +0x00 */ userid[30];  /* BBS account identifier */
    short /* +0x1E */ id;         /* Id */
    char /* +0x20 */ name[30];    /* Display name */
    short /* +0x3E */ model, /* +0x40 */ hull, /* +0x42 */ chassis, /* +0x44 */ chassis_damage, /* +0x46 */ fire_control, /* +0x48 */ fire_control_damage, /* +0x4A */ armor, /* +0x4C */ heading; /* Model, Hull, Chassis, Chassis damage, Fire control, Fire control damage, Equipped armor, Heading */
    short /* +0x4E */ new_heading, /* +0x50 */ top_speed, /* +0x52 */ terrain_limit, /* +0x54 */ speed, /* +0x56 */ new_speed, /* +0x58 */ prov_row, /* +0x5A */ prov_col; /* New heading, Maximum movement speed, Terrain limit, Speed, New speed, Prov row, Prov col */
    short /* +0x5C */ zone_row, /* +0x5E */ zone_col, /* +0x60 */ max_damage, /* +0x62 */ damage, /* +0x64 */ kills; /* Zone row, Zone col, Damage the hull can withstand, Base damage per hit, Kills */
    short /* +0x66 */ flags;      /* Flags */
    Ct06Slot /* +0x68 */ weapons[10]; /* Weapons */
    union {
        Ct06Slot /* +0x00 */ systems[10]; /* Systems */
        struct {
            Ct06Slot /* +0x00 */ shield, /* +0x18 */ screen, /* +0x30 */ anti_missile; /* Shield, Video memory and cursor settings, Anti missile */
            unsigned /* +0x48 */ status;            /* flags of the ECM slot */
            int /* +0x4C */ ecm_type, /* +0x50 */ ecm_busy, /* +0x54 */ ecm_reload_time, /* +0x58 */ ecm_loading, /* +0x5C */ ecm_rounds; /* Ecm type, Ecm busy, Ecm reload time, Ecm loading, Ecm rounds */
            unsigned /* +0x60 */ targeting_flags;   /* flags of the hologram slot */
            int /* +0x64 */ hologram_type, /* +0x68 */ hologram_busy, /* +0x6C */ hologram_timer, /* +0x70 */ hologram_recovery; /* Hologram type, Hologram busy, Hologram timer, Hologram recovery */
            int /* +0x74 */ alternate_facing; /* Alternate facing */
        } /* +0x00 */ state;
    } /* +0x158 */ equipment;
} Ct06Vehicle;
typedef struct {
    short /* +0x00 */ channel;    /* Channel */
    char /* +0x02 */ letter;      /* Letter */
    unsigned /* +0x04 */ flags;   /* Flags */
    int /* +0x08 */ encrypt_key, /* +0x0C */ target, /* +0x10 */ target_type; /* Encrypt key, Target, Target type */
    int /* +0x14 */ aim_prov_row, /* +0x18 */ aim_prov_col, /* +0x1C */ aim_zone_row, /* +0x20 */ aim_zone_col; /* Aim prov row, Aim prov col, Aim zone row, Aim zone col */
    int /* +0x24 */ last_attacker, /* +0x28 */ self_destruct, /* +0x2C */ combat_timer; /* Last attacker, Self destruct, Combat timer */
    int /* +0x30 */ incoming[10][3], /* +0xA8 */ outgoing[10][6];
    long /* +0x198 */ account;    /* Current player account */
    struct Ct06Map * /* +0x19C */ province; /* Current map province */
    Ct06Vehicle * /* +0x1A0 */ tank; /* Active tank record */
} Ct06Player;
typedef struct { char * /* +0x00 */ name; int /* +0x04 */ terrain_limit, /* +0x08 */ top_speed; long /* +0x0C */ price; } Ct06VehicleType;
typedef struct Ct06Map {
    short /* +0x00 */ x, /* +0x02 */ y; /* Horizontal coordinate, Vertical coordinate */
    char /* +0x04 */ owner[30], /* +0x22 */ name[30]; /* Owner, Display name */
    unsigned char /* +0x40 */ cells[450]; /* Cells */
    unsigned char /* +0x202 */ overlays[450]; /* Overlays */
    short /* +0x3C4 */ ratings[12]; /* Ratings */
    long /* +0x3DC */ resources, /* +0x3E0 */ first_population, /* +0x3E4 */ treasury; /* Resources, First population, Treasury */
    short /* +0x3E8 */ production, /* +0x3EA */ consumption, /* +0x3EC */ rate; /* Production, Consumption, Rate */
    short /* +0x3EE */ flags;     /* Flags */
    short /* +0x3F0 */ policy, /* +0x3F2 */ tax; /* Policy, Tax */
    long /* +0x3F4 */ friendly_population, /* +0x3F8 */ second_population; /* Friendly population, Second population */
} Ct06Map;
typedef struct { unsigned char /* +0x00 */ character; char * /* +0x04 */ name; int /* +0x08 */ property; char * /* +0x0C */ color; } Ct06Terrain;
typedef struct {
    char * /* +0x00 */ name;      /* Display name */
    int /* +0x04 */ accuracy, /* +0x08 */ target_range, /* +0x0C */ sight_range, /* +0x10 */ reliability; /* Accuracy, Target range, Sight range, Reliability */
    long /* +0x14 */ price;       /* Purchase price */
} Ct06Weapon;
typedef struct { char * /* +0x00 */ name; int /* +0x04 */ damage_bonus, /* +0x08 */ immunity; long /* +0x0C */ price; } Ct06Armor;
typedef struct {
    char * /* +0x00 */ name;      /* Display name */
    int /* +0x04 */ weapon_banks, /* +0x08 */ weight_limit, /* +0x0C */ min_chassis, /* +0x10 */ cargo_capacity, /* +0x14 */ max_damage;
    int /* +0x18 */ unk_0x18;     /* Unk 0x18 */
    long /* +0x1C */ price;       /* Purchase price */
} Ct06Chassis;
typedef struct {
    char * /* +0x00 */ name;      /* Display name */
    int /* +0x04 */ hull, /* +0x08 */ chassis, /* +0x0C */ fire_control, /* +0x10 */ armor; /* Hull, Chassis, Fire control, Equipped armor */
    int /* +0x14 */ weapons[10], /* +0x3C */ systems[10]; /* Weapons, Systems */
    long /* +0x64 */ price;       /* Purchase price */
    int /* +0x68 */ spawn_chance, /* +0x6C */ kill_score; /* Spawn chance, Kill score */
} Ct06Shield;
typedef struct {
    char * /* +0x00 */ name;      /* Display name */
    void (* /* +0x04 */ fire)(void); /* Weapon firing callback */
    void (* /* +0x08 */ impact)(int, int, int, int, int, int); /* Handler invoked when the shot lands */
    int /* +0x0C */ max_ammo, /* +0x10 */ range, /* +0x14 */ reload_time, /* +0x18 */ speed, /* +0x1C */ blast_radius, /* +0x20 */ flags, /* +0x24 */ damage;
    long /* +0x28 */ price;       /* Purchase price */
} Ct06Gun;
typedef struct {
    char * /* +0x00 */ code, * /* +0x04 */ name; /* Code, */
    int /* +0x08 */ timer, /* +0x0C */ counter, /* +0x10 */ unk_0x10; /* Timer, Counter, Unk 0x10 */
    long /* +0x14 */ price;       /* Purchase price */
} Ct06SystemType;
#pragma pack()
extern Ct06Player  *  ct06_current; /* Ct06 current */
extern Ct06VehicleType  ct06_types[]; /* Ct06 types */
extern Ct06Player  *  ct06_other; /* Ct06 other */
extern Ct06Player  *  ct06_players; /* Ct06 players */
extern Ct06Weapon  ct06_weapons[]; /* Ct06 weapons */
extern Ct06Terrain  ct06_terrain[]; /* Ct06 terrain */
extern int  ct06_extra_players;   /* Ct06 extra players */
extern int  ct06_color;           /* Ct06 color */
extern void  *  ct06_map_file;    /* Ct06 map file */
extern short  ct06_map_x, ct06_map_y; /* Ct06 map x, Ct06 map y */
extern unsigned char  ct06_cells[450]; /* Ct06 cells */
extern Ct06Armor  ct06_armors[];  /* Ct06 armors */
extern Ct06Chassis  ct06_chassis[]; /* Ct06 chassis */
extern Ct06Shield  ct06_shields[]; /* Ct06 shields */
extern Ct06Gun  ct06_guns[];      /* Ct06 guns */
extern Ct06SystemType  ct06_systems[]; /* Ct06 systems */
char  *  damage_text(int value);
char  *  heat_text(int value);
extern __declspec(dllimport) int  ct06_other_number; /* Ct06 other number */
extern __declspec(dllimport) char  *  ct06_account; /* Ct06 account */
extern char  ct06_buffer[80];     /* Ct06 buffer */
extern char  ct06_buffer2[80];    /* Ct06 buffer2 */
extern int  ct06_world_size;      /* Ct06 world size */
extern int  ct06_population_limit; /* Ct06 population limit */
extern float  ct06_percent;       /* Ct06 percent */
#define ct06_percent 100.0F
extern double  ct06_fraction;     /* Ct06 fraction */
#define ct06_fraction 0.01
char  *  format_number(long value);
long  tax_revenue(long value, int rate);
void  send_to_user(char  *account);
void   describe_defenders(void);
char  *   rating_text(int value);
char  *   quantity_text(long value);
void  find_session_by_letter(char  *name);
void   target_tank(void);
void   target_bearing(void);
void   target_zone(void);
void   target_troops(void);
void   target_resources(void);
void  send_to_channel(int channel);
int  nearest_heading(int bearing);
char  *  heading_name(int direction);
void   draw_short_range_scan(int count);
extern char  ct06_text_09a6[];    /* Text pool offset 0x09A6 */
extern char  ct06_text_0a5c[];    /* Text pool offset 0x0A5C */
extern char  ct06_text_08de[];    /* Text pool offset 0x08DE */
extern char  ct06_text_0a6b[];    /* Text pool offset 0x0A6B */
extern char  ct06_text_091c[];    /* Text pool offset 0x091C */
extern char  ct06_text_0a7a[];    /* Text pool offset 0x0A7A */
extern char  ct06_text_0968[];    /* Text pool offset 0x0968 */
extern char  ct06_text_0a88[];    /* Text pool offset 0x0A88 */
extern char  ct06_text_0a96[];    /* Text pool offset 0x0A96 */
extern char  ct06_text_0a99[];    /* Text pool offset 0x0A99 */
extern char  ct06_text_0aac[];    /* Text pool offset 0x0AAC */
extern char  ct06_text_0aaf[];    /* Text pool offset 0x0AAF */
extern char  ct06_text_0ac2[];    /* Text pool offset 0x0AC2 */
extern char  ct06_text_0ac5[];    /* Text pool offset 0x0AC5 */
extern char  ct06_text_0ad8[];    /* Text pool offset 0x0AD8 */
extern char  ct06_text_0adb[];    /* Text pool offset 0x0ADB */
extern char  ct06_text_0b3f[];    /* Text pool offset 0x0B3F */
extern char  ct06_text_0b44[];    /* Text pool offset 0x0B44 */
extern char  ct06_text_0b4d[];    /* Text pool offset 0x0B4D */
extern char  ct06_text_0b52[];    /* Text pool offset 0x0B52 */
extern char  ct06_text_0b5b[];    /* Text pool offset 0x0B5B */
extern char  ct06_text_0b63[];    /* Text pool offset 0x0B63 */
extern char  ct06_text_0b6a[];    /* Text pool offset 0x0B6A */
extern char  ct06_text_0b78[];    /* Text pool offset 0x0B78 */
extern char  ct06_text_0b7f[];    /* Text pool offset 0x0B7F */
extern char  ct06_text_0b85[];    /* Text pool offset 0x0B85 */
extern char  ct06_text_0b8e[];    /* Text pool offset 0x0B8E */
extern char  ct06_text_0b94[];    /* Text pool offset 0x0B94 */
extern char  ct06_text_0b99[];    /* Text pool offset 0x0B99 */
extern char  ct06_text_0ba1[];    /* Text pool offset 0x0BA1 */

extern char  ct06_text_09dd[];    /* Text pool offset 0x09DD */
extern char  ct06_text_0aee[];    /* Text pool offset 0x0AEE */
extern char  ct06_text_0af0[];    /* Text pool offset 0x0AF0 */
extern char  ct06_text_0af3[];    /* Text pool offset 0x0AF3 */
extern char  ct06_text_0af6[];    /* Text pool offset 0x0AF6 */
extern char  ct06_text_0afe[];    /* Text pool offset 0x0AFE */
extern char  ct06_text_0bad[];    /* Text pool offset 0x0BAD */
extern char  ct06_text_0bb7[];    /* Text pool offset 0x0BB7 */
extern char  ct06_text_0bbc[];    /* Text pool offset 0x0BBC */
extern char  ct06_text_0aee[];    /* Text pool offset 0x0AEE */
extern char  ct06_text_0af3[];    /* Text pool offset 0x0AF3 */
extern char  ct06_text_0bca[];    /* Text pool offset 0x0BCA */
extern char  ct06_text_0bd3[];    /* Text pool offset 0x0BD3 */
extern char  ct06_text_0bd6[];    /* Text pool offset 0x0BD6 */
extern char  ct06_text_0be0[];    /* Text pool offset 0x0BE0 */
extern char  ct06_text_0be3[];    /* Text pool offset 0x0BE3 */
extern char  ct06_text_0be8[];    /* Text pool offset 0x0BE8 */
extern char  ct06_text_0bec[];    /* Text pool offset 0x0BEC */
extern char  ct06_text_0b0d[];    /* Text pool offset 0x0B0D */
extern char  ct06_text_0b10[];    /* Text pool offset 0x0B10 */
extern char  ct06_text_0b19[];    /* Text pool offset 0x0B19 */
extern char  ct06_text_0b23[];    /* Text pool offset 0x0B23 */
extern char  ct06_text_0b2e[];    /* Text pool offset 0x0B2E */
extern char  ct06_text_0b38[];    /* Text pool offset 0x0B38 */
/* String declarations above refer to original DGROUP storage (NE segment 14).
 * Define CT06_ONLY to the function ID in build/part06/function_ids.json for
 * isolated compilation. This preserves the original five-byte  call sites;
 * the validation driver applies and checks TLINK's same-segment call rewrite.
 * Local optimization pragmas recover observed expression reuse while the
 * compiler command retains -c -ml -2 -O1 -Z- -W-. (sic). */

void   cmd_velocity(void);
void   cmd_heading(void);
void   cmd_jump(void);
char  *   rating_text(int value);
char  *   percent_text(int value);
char  *   quantity_text(long value);
void   target_bearing(void);
void   cmd_target(void);
void   target_tank(void);
void   cmd_map(void);
void   describe_defenders(void);
void   cmd_long_range_scan(void);
void   cmd_short_range_scan(void);
void   cmd_sight(void);
void   target_zone(void);
void   target_troops(void);
void   target_resources(void);
void   draw_short_range_scan(int scale);
void   cmd_display(void);
void   cmd_fire_control_report(void);
void   cmd_damage_report(void);
void   cmd_scan(void);
void   cmd_survey(void);

/* 0007:1459: set speed after validating the numeric command argument. */
#if !defined(CT06_ONLY) || CT06_ONLY == 1
void   cmd_velocity(void);
#endif

/* 0007:15ce: named compass headings. */
#if !defined(CT06_ONLY) || CT06_ONLY == 2
void   cmd_heading(void);
#endif

/* 0007:1809: set the destination coordinates. */
#if !defined(CT06_ONLY) || CT06_ONLY == 3
void   cmd_jump(void);
#endif

/* 0007:2340: four-level equipment rating (followed by its switch table). */
#if !defined(CT06_ONLY) || CT06_ONLY == 4
char  *   rating_text(int value);
#endif

/* 0007:239a: percentage condition. */
#if !defined(CT06_ONLY) || CT06_ONLY == 5
char  *   percent_text(int value);
#endif

/* 0007:23e5: experience description, using signed long thresholds. */
#if !defined(CT06_ONLY) || CT06_ONLY == 6
char  *   quantity_text(long value);
#endif

/* 0007:278e: queue a relative turn. */
#if !defined(CT06_ONLY) || CT06_ONLY == 7
void   target_bearing(void);
#endif

/* 0007:24c5: dispatch weapon commands. */
#if !defined(CT06_ONLY) || CT06_ONLY == 8
/* Keep expression reuse enabled for this routine. (sic). */
void   cmd_target(void);
#endif

/* 0007:261d: select another player as a weapon target. */
#if !defined(CT06_ONLY) || CT06_ONLY == 9
void   target_tank(void);
#endif

/* 0007:18cc: construct and print the local tactical map. */
#if !defined(CT06_ONLY) || CT06_ONLY == 10
void   cmd_map(void);
#endif

/* 0007:3033: describe population detected at the current map location. */
#if !defined(CT06_ONLY) || CT06_ONLY == 11
void   describe_defenders(void);
#endif

/* 0007:3784: list bearings and distances of active players. */
#if !defined(CT06_ONLY) || CT06_ONLY == 12
void   cmd_long_range_scan(void);
#endif

/* 0007:38ae: validate the requested number of scans. */
#if !defined(CT06_ONLY) || CT06_ONLY == 13
void   cmd_short_range_scan(void);
#endif

/* 0007:31fb: report another player's aiming direction. */
#if !defined(CT06_ONLY) || CT06_ONLY == 14
void   cmd_sight(void);
#endif





/* 0007:27ff: set an explicitly addressed destination for a weapon. */
#if !defined(CT06_ONLY) || CT06_ONLY == 15
void   target_zone(void);
#endif

/* 0007:2a83: change the population policy at a controlled location. */
#if !defined(CT06_ONLY) || CT06_ONLY == 16
void   target_troops(void);
#endif

/* 0007:2d69: change the population policy at a controlled location. */
#if !defined(CT06_ONLY) || CT06_ONLY == 17
void   target_resources(void);
#endif


/* 0007:399c: produce a scaled radar display. */
#if !defined(CT06_ONLY) || CT06_ONLY == 18
void   draw_short_range_scan(int scale);
#undef ct06_text_0aee
#undef ct06_text_0af3
#undef ct06_text_0be0
#endif

/* 0007:3b82: list the current vehicle's installed equipment. */
#if !defined(CT06_ONLY) || CT06_ONLY == 19
/* Keep expression reuse enabled for this routine. (sic). */
void   cmd_display(void);
#endif

/* 0007:3d8b: describe the queued weapon command and mount readiness. */
#if !defined(CT06_ONLY) || CT06_ONLY == 20
/* Keep expression reuse enabled for this routine. (sic). */
void   cmd_fire_control_report(void);
#endif

/* 0007:40fd: report system repair state and hull damage. */
#if !defined(CT06_ONLY) || CT06_ONLY == 21
/* Keep expression reuse enabled for this routine. (sic). */
void   cmd_damage_report(void);
#endif

/* 0007:33bb: inspect a visible player's vehicle. */
#if !defined(CT06_ONLY) || CT06_ONLY == 22
void   cmd_scan(void);
#endif
/* 0007:1c74: show detailed or public information for a map location. */
#if !defined(CT06_ONLY) || CT06_ONLY == 23
void   cmd_survey(void);
#endif


#undef PART01_SEGMENT
#undef PART03_SEGMENT
#undef PART04_SEG
#undef margc
#undef margv
#undef isalpha
/* NT message index shift applied. */
/* NT PORT DRAFT: verify each function before accepting it.
 * DOS provenance: part07.c; see analysis/input-fingerprints.json. */
/* Recovered part07 routines. Original NE addresses identify each entry.
 * Compile with -c -ml -2 -O1 -Z- -W-. Define PART07_SEGMENT8 for CODE 8.
 * Local optimizer directives preserve recovered Borland instruction choices.
 * Validation is recorded in build/part07/verification.json; all 24 routines match.
 */
#include "common.h"
#ifndef PART07_SEGMENT8
char  *   damage_text(int value);
extern char  ct_critical[];       /* Critical */
char  *   heat_text(int value);
/* Packed fields are named only where this shard establishes their use. */
#pragma pack(4)
typedef struct { int /* +0x00 */ weapon, /* +0x04 */ capacity, /* +0x08 */ quantity; } CtStock;
typedef struct { int /* +0x00 */ flags, /* +0x04 */ type, /* +0x08 */ damage, /* +0x0C */ reload_time, /* +0x10 */ load_timer, /* +0x14 */ value; } CtEquipment;
typedef struct {
    char /* +0x00 */ userid[30];  /* BBS account identifier */
    short /* +0x1E */ id;         /* Id */
    char /* +0x20 */ name[30];    /* Display name */
    short /* +0x3E */ model, /* +0x40 */ hull, /* +0x42 */ chassis, /* +0x44 */ chassis_damage, /* +0x46 */ fire_control, /* +0x48 */ fire_control_damage, /* +0x4A */ armor; /* Model, Hull, Chassis, Chassis damage, Fire control, Fire control damage, Equipped armor */
    short /* +0x4C */ heading, /* +0x4E */ new_heading, /* +0x50 */ top_speed, /* +0x52 */ terrain_limit, /* +0x54 */ speed, /* +0x56 */ new_speed; /* Heading, New heading, Maximum movement speed, Terrain limit, Speed, New speed */
    short /* +0x58 */ prov_row, /* +0x5A */ prov_col, /* +0x5C */ zone_row, /* +0x5E */ zone_col; /* Prov row, Prov col, Zone row, Zone col */
    short /* +0x60 */ max_damage, /* +0x62 */ damage, /* +0x64 */ kills; /* Damage the hull can withstand, Base damage per hit, Kills */
    short /* +0x66 */ flags;      /* Flags */
    CtEquipment /* +0x68 */ weapons[10], /* +0x158 */ systems[10]; /* Weapons, Systems */
} CtVehicle07;
typedef struct {
    short /* +0x00 */ channel;    /* Channel */
    char /* +0x02 */ letter;      /* Letter */
    unsigned /* +0x04 */ flags;   /* Flags */
    int /* +0x08 */ encrypt_key, /* +0x0C */ target, /* +0x10 */ target_type; /* Encrypt key, Target, Target type */
    int /* +0x14 */ aim_prov_row, /* +0x18 */ aim_prov_col, /* +0x1C */ aim_zone_row, /* +0x20 */ aim_zone_col; /* Aim prov row, Aim prov col, Aim zone row, Aim zone col */
    int /* +0x24 */ last_attacker, /* +0x28 */ self_destruct, /* +0x2C */ combat_timer; /* Last attacker, Self destruct, Combat timer */
    CtStock /* +0x30 */ incoming[10]; /* Incoming */
    CtEquipment /* +0xA8 */ outgoing[10]; /* Outgoing */
    struct CtProfile07 * /* +0x198 */ account; /* Current player account */
    struct CtMap07 * /* +0x19C */ province; /* Current map province */
    CtVehicle07 * /* +0x1A0 */ tank; /* Active tank record */
} CtActor07;
typedef struct {
    char * /* +0x00 */ name;      /* Display name */
    void (* /* +0x04 */ fire)(void); /* Weapon firing callback */
    void (* /* +0x08 */ impact)(int, int, int, int, int, int); /* Handler invoked when the shot lands */
    int /* +0x0C */ max_ammo, /* +0x10 */ range, /* +0x14 */ reload_time, /* +0x18 */ speed, /* +0x1C */ blast_radius, /* +0x20 */ flags, /* +0x24 */ damage;
    long /* +0x28 */ price;       /* Purchase price */
} CtStockType;
#pragma pack()
#pragma pack(4)
typedef struct CtMap07 {
    short /* +0x00 */ row, /* +0x02 */ col; /* Vertical map coordinate, Horizontal map coordinate */
    char /* +0x04 */ owner[30];                      /* the owner's User-ID */
    char /* +0x22 */ name[30];    /* Display name */
    unsigned char /* +0x40 */ terrain[450]; /* Terrain */
    unsigned char /* +0x202 */ buildings[450]; /* Buildings */
    short /* +0x3C4 */ loyalty, /* +0x3C6 */ education, /* +0x3C8 */ aggression; /* Loyalty, Education, Aggression */
    short /* +0x3CA */ farming_labor, /* +0x3CC */ refining_labor, /* +0x3CE */ mining_labor; /* Farming labor, Refining labor, Mining labor */
    short /* +0x3D0 */ grain_quality, /* +0x3D2 */ oil_quality, /* +0x3D4 */ mineral_quality; /* Grain quality, Oil quality, Mineral quality */
    short /* +0x3D6 */ grain, /* +0x3D8 */ oil, /* +0x3DA */ minerals; /* Grain, Oil, Minerals */
    long /* +0x3DC */ population; /* Population */
    long /* +0x3E0 */ troops, /* +0x3E4 */ max_troops; /* Troops, Maximum troops */
    short /* +0x3E8 */ growth_rate, /* +0x3EA */ levy_rate, /* +0x3EC */ tax_rate, /* +0x3EE */ orders; /* Growth rate, Levy rate, Tax rate, Orders */
    short /* +0x3F0 */ nukes;     /* Nukes */
    short /* +0x3F2 */ guard_percent; /* Guard percent */
} CtMap07;
typedef struct CtProfile07 {
    char /* +0x00 */ userid[30];  /* BBS account identifier */
    long /* +0x20 */ score, /* +0x24 */ ruler_score, /* +0x28 */ combat_score, /* +0x2C */ cash; /* Accumulated points, Ruler score, Combat score, Money carried */
    short /* +0x30 */ kills;      /* Kills */
    long /* +0x34 */ population;  /* Population */
    short /* +0x38 */ flags, /* +0x3A */ last_tank_id; /* Flags, Last tank id */
    char /* +0x3C */ nation[30];  /* Nation */
    long /* +0x5C */ debt;        /* Debt */
} CtProfile07;
typedef struct {
    unsigned char /* +0x00 */ symbol; /* Symbol */
    char * /* +0x04 */ name;      /* Display name */
    int /* +0x08 */ cover;        /* Cover */
    char * /* +0x0C */ color;     /* Color */
} CtTerrain07;
#pragma pack()
extern CtTerrain07  terrain_types[]; /* Terrain symbols and combat modifiers */
extern char  heading_note[80];    /* Heading note */
extern char  speed_note[80];      /* Speed note */
extern short  map_key[2];         /* Map key */
extern char  fmt_heading[], fmt_slower[], fmt_faster[], fmt_stopped[]; /* Fmt heading, Fmt slower, Fmt faster, Fmt stopped */
extern char  missing_map[];       /* Missing map */
extern void  *  ct_btv;           /* Btv */
extern char  *   heading_name(int heading);
extern __declspec(dllimport) char  *  ct_user_name; /* User name */
extern CtActor07 *ct_current;     /* Current */
typedef CtActor07  * AliasType_current_actor;
extern __declspec(dllimport) char  *  ct_margv[]; /* Command arguments supplied by the host */
extern CtStockType  stock_types[]; /* Stock types */
typedef struct {
    char * /* +0x00 */ code, * /* +0x04 */ name; /* Code, */
    int /* +0x08 */ timer, /* +0x0C */ counter, /* +0x10 */ unk_0x10; /* Timer, Counter, Unk 0x10 */
    long /* +0x14 */ price;       /* Purchase price */
} CtEquipmentType;
extern CtEquipmentType  equipment_types[]; /* Equipment types */

extern void   send_to_channel(int channel);

/* Keep repeated array products in the original temporary locations. (sic). */
void   cmd_incoming_report(void);

void   cmd_helm(void);
void   cmd_repair(void);
void   cmd_load(void);

void   cmd_list(void);

#pragma pack(4)
typedef struct {
    char * /* +0x00 */ name;      /* Display name */
    int /* +0x04 */ weapon_banks, /* +0x08 */ weight_limit, /* +0x0C */ min_chassis, /* +0x10 */ cargo_capacity, /* +0x14 */ max_damage;
    int /* +0x18 */ unk_0x18;     /* Unk 0x18 */
    long /* +0x1C */ price;       /* Purchase price */
} CtDriveType;
typedef struct { char * /* +0x00 */ name; int /* +0x04 */ ratings[2]; long /* +0x0C */ price; } CtArmorType;
typedef struct {
    char * /* +0x00 */ name;      /* Display name */
    int /* +0x04 */ accuracy, /* +0x08 */ target_range, /* +0x0C */ sight_range, /* +0x10 */ reliability; /* Accuracy, Target range, Sight range, Reliability */
    long /* +0x14 */ price;       /* Purchase price */
} CtFuelType;
#pragma pack()
extern CtDriveType  drive_types[]; /* Drive types */
extern CtArmorType  armor_types[]; /* Armor types */
extern CtArmorType  engine_types[]; /* Engine types */
extern CtFuelType  fuel_types[];  /* Fuel types */
extern long  purchase_limit;      /* Purchase limit */
extern char  *   format_number(long value);
extern int   can_buy_weapon(int type);
extern int   can_buy_system(int type);
extern int   can_buy_hull(int type);
extern int   can_buy_armor(int type);
extern int   can_buy_chassis(int type);
extern int   can_buy_fire_control(int type);
extern void   install_weapon(int type, int slot);
extern void   install_system(int type);
extern void   install_hull(int type);
extern void   install_armor(int type);
extern void   install_chassis(int type);
extern void   install_fire_control(int type);
void   cmd_add(void);

void   cmd_drop(void);

extern void   send_to_others_in_province(int x, int y);
/* Preserve the three distinct diagnostic exits in this routine. (sic). */
void   cmd_ecm(void);
void   cmd_antimissile(void);
void   cmd_hologram(void);

void   cmd_shield(void);
void   cmd_screen(void);

#define CURRENT_CELL (ct_current->province->buildings[ct_current->tank->zone_row * 30 + ct_current->tank->zone_col])
extern int   count_buildings(int flags);
extern long  first_site_fee;      /* First site fee */
extern long  second_site_fee;     /* Second site fee */
extern int  site_limit;           /* Site limit */
extern char  token_first_site[], token_second_site[], free_site_text[]; /* Token first site, Token second site, Used by cmd_build */
void   cmd_build(void);

void   cmd_remove(void);
extern char  token_amount[], token_farming[], token_refining[], token_mining[]; /* Token amount, Token farming, Token refining, Token mining */
extern char  token_growth[], token_levy[], token_tax[], token_guard[]; /* Token growth, Token levy, Token tax, Token guard */
extern char  token_formation[], token_attack_mode[]; /* Token formation, Token attack mode */
void   cmd_set(void);

extern char  token_limit[], token_capacity[], token_balance[], token_flag[]; /* Token limit, Token capacity, Token balance, Token flag */
void   cmd_sysop_set(void);

#pragma pack(4)
typedef struct { unsigned long /* +0x00 */ flags; } CtSession07;
#pragma pack()
extern __declspec(dllimport) CtSession07  *  ct_session; /* Session */
extern CtActor07  *  all_actors;  /* All actors */
extern int  robot_count;          /* Robot count */
extern int  map_height;           /* Map height */
extern char  text_a69[];          /* Used by debug_tank */
extern char  text_d1f[];          /* Used by cmd_debug */
extern char  text_d28[];          /* Used by cmd_debug */
extern char  text_d50[];          /* Used by cmd_debug */
extern char  text_d84[];          /* Used by cmd_debug */
extern char  text_d94[];          /* Used by cmd_debug */
extern char  text_da2[];          /* Used by cmd_debug */
extern char  text_db0[];          /* Used by cmd_debug */
extern char  text_dbe[];          /* Used by cmd_debug */
extern char  text_dcc[];          /* Used by cmd_debug */
extern char  text_dda[];          /* Used by cmd_debug */
extern char  text_de8[];          /* Used by cmd_debug */
extern char  text_df6[];          /* Used by cmd_debug */
extern char  text_e04[];          /* Used by cmd_debug */
extern char  text_e12[];          /* Used by cmd_debug */
extern char  text_e24[];          /* Used by debug_tank */
extern char  text_e30[];          /* Used by debug_tank */
extern char  text_e40[];          /* Used by debug_tank */
extern char  text_e50[];          /* Used by debug_tank */
extern char  text_e60[];          /* Used by debug_tank */
extern char  text_e70[];          /* Used by debug_tank */
extern char  text_e83[];          /* Used by debug_tank */
extern char  text_e96[];          /* Used by debug_tank */
extern char  text_ea7[];          /* Used by debug_tank */
extern char  text_ecc[];          /* Used by debug_tank */
extern char  text_ef1[];          /* Used by debug_tank */
extern char  text_f02[];          /* Used by debug_tank */
extern char  text_f14[];          /* Used by debug_tank */
extern char  text_f26[];          /* Used by debug_tank */
extern char  text_f41[];          /* Used by debug_tank */
extern char  text_f5c[];          /* Used by debug_tank */
extern char  text_f9d[];          /* Used by debug_tank */
extern char  text_fe4[];          /* Used by debug_tank */
extern char  text_fec[];          /* Used by debug_tank */
extern char  text_1001[];         /* Used by debug_tank */
extern char  text_1021[];         /* Used by debug_tank */
extern char  text_1031[];         /* Used by debug_tank */
extern char  text_103b[];         /* Used by debug_tank */
extern char  text_1068[];         /* Used by debug_tank */
extern char  text_1072[];         /* Used by debug_tank */
void   debug_tank(void);
void   cmd_debug(void);

void   debug_tank(void);
extern void  *  ct_btv;           /* Btv */
void   select_province_db(void);
#else
#pragma pack(4)
typedef struct {
    char * /* +0x00 */ name;      /* Display name */
    char * /* +0x04 */ description; /* Description */
    unsigned char /* +0x08 */ digits[100]; /* Digits */
} CtPasswordRecord;
#pragma pack()
static CtPasswordRecord  *found;  /* Found */
static char decoded[9];           /* Decoded */
extern CtPasswordRecord  password_records[13]; /* Password records */
char  *   decode_activation(CtPasswordRecord  *record,
                                  unsigned char  *key); /* Keyboard code including extended keys */
CtPasswordRecord  *   find_activation(char  *name,
                                    CtPasswordRecord  *records, int count);
int   check_activation(char  *name, char  *password);
char  *   decode_activation(CtPasswordRecord  *record,
                                  unsigned char  *key); /* Keyboard code including extended keys */
CtPasswordRecord  *   find_activation(char  *name,
                                    CtPasswordRecord  *records, int count);
#endif







#undef PART01_SEGMENT
#undef PART03_SEGMENT
#undef PART04_SEG
#define p05_session ((P05Session *)usrptr)
#define ct_session ((CtSession07 *)usrptr)
#define p05_owner ((char *)usaptr)
#define ct06_account ((char *)usaptr)
#define ct_user_name ((char *)usaptr)
#undef CURRENT_CELL
#undef ct06_fraction
#undef ct06_percent
#undef ct06_text_0aee
#undef ct06_text_0af3
#undef ct06_text_0be0
#undef isalpha
#undef margc
#undef margv
#undef p05_channel
#define p05_channel usrnum
/* Locate the command table entry for the player's input. */
P05Command  *   find_command(char  *text, P05Command  *table, int count)
{
    int result;                   /* Result from strncmp */
    P05Command  *low;             /* Low */
    P05Command  *middle;          /* Middle */
    P05Command  *high;            /* High */
    int length;                   /* Result from strlen */
    low = table;
    high = table + count - 1;
    if ((length = strlen(text)) < 3)
        length = 3;
    while (low <= high) {
        middle = low + (high - low) / 2;
        if ((result = strncmp(text, middle->name, length)) < 0) {
            if (middle == low)
                break;
            high = middle - 1;
        } else if (result > 0) {
            if (middle == high)
                break;
            low = middle + 1;
        } else {
            return middle;
        }
    }
    return 0;
}

#undef CURRENT_CELL
#undef ct06_fraction
#undef ct06_percent
#undef ct06_text_0aee
#undef ct06_text_0af3
#undef ct06_text_0be0
#undef isalpha
#undef margc
#undef margv
#undef p05_channel
#define p05_channel usrnum
/* Game input.
 */
void   game_input(void)
{
    typedef P05User  * AliasType_p05_users;

    char  *text;                  /* Display text */
    if (margc == 0) { prfmsg(HELPCMDS); outprf(usrnum); return; }
    {
        text = p05_argv[0];
        while (*text) {
            *text = tolower((unsigned char)*text);
            ++text;
        }
        if ((p05_command = find_command(p05_argv[0], p05_commands, 52)) != 0) {
            if (p05_command->key_required && !hasmkey(3)) {
                prfmsg(SYSONLY);
                outprf(usrnum);
            } else if (p05_command->privilege_required && !(p05_session->flags & 0x48L)) {
                prfmsg(GAMEEXIT);
                outprf(usrnum);
            } else if (((*(AliasType_p05_users *)&ct_sessions)[usrnum].tank->flags & 1) && !p05_command->allowed_status) {
                prfmsg(WHO1);
                outprf(usrnum);
            } else {
                p05_command->handler();
            }
        } else {
            prfmsg(HELPCMDS);
            outprf(usrnum);
        }
    }
}

#undef CURRENT_CELL
#undef ct06_fraction
#undef ct06_percent
#undef ct06_text_0aee
#undef ct06_text_0af3
#undef ct06_text_0be0
#undef isalpha
#undef margc
#undef margv
#undef p05_channel
#define p05_channel usrnum
/* Show command help.
 */
void   cmd_help(void)
{
    typedef long AliasType_p05_help_value;

    int i;
    if (margc != 2) prfmsg(HELPTOPS);
    else {
        for (i = 0; i < 113; ++i) {
            if (has_prefix(p05_argv[1], p05_help[i].name)) {
                if (p05_help[i].message == 326)
                    prfmsg(p05_help[i].message, format_number((*(AliasType_p05_help_value *)&ct_rank_threshold)));
                else
                    prfmsg(p05_help[i].message);
                break;
            }
        }
        if (i > 113)
            prfmsg(HELPTOPS);
    }
    outprf(usrnum);
}

#undef CURRENT_CELL
#undef ct06_fraction
#undef ct06_percent
#undef ct06_text_0aee
#undef ct06_text_0af3
#undef ct06_text_0be0
#undef isalpha
#undef margc
#undef margv
#undef p05_channel
#define p05_channel usrnum
/* Leave the game when the combat timer permits it.
 */
void   cmd_quit(void)
{
    typedef P05User  * AliasType_p05_current;
    typedef void  * AliasType_p05_tank_db;

    if ((*(AliasType_p05_current *)&ct_current)->combat_timer > 0) {
        prfmsg(INFCTHUP);
    } else {
        p05_session->crdrat = p05_module;
        setbtv((*(AliasType_p05_tank_db *)&ct_tanks));
        getbtv(0, (*(AliasType_p05_current *)&ct_current)->tank, 1, 5);
        updbtv((*(AliasType_p05_current *)&ct_current)->tank);
        (*(AliasType_p05_current *)&ct_current)->flags &= ~1;
        (*(AliasType_p05_current *)&ct_current)->flags &= ~16;
        (*(AliasType_p05_current *)&ct_current)->flags &= ~32;
        p05_session->substt = 1;
        prfmsg(INTRO);
        btupmt(usrnum, 0);
    }
    outprf(usrnum);
}

#undef CURRENT_CELL
#undef ct06_fraction
#undef ct06_percent
#undef ct06_text_0aee
#undef ct06_text_0af3
#undef ct06_text_0be0
#undef isalpha
#undef margc
#undef margv
#undef p05_channel
#define p05_channel usrnum
/* List the leading accounts.
 */
void   cmd_top(void)
{
    typedef void  * AliasType_p05_account_db;
    typedef int AliasType_p05_list_limit;

    P05Account account;           /* Current player account */
    int count = 0;                /* Count */
    setbtv((*(AliasType_p05_account_db *)&ct_accounts));
    prfmsg(TOP1);
    if (qrybtv(0, 1, 63)) {
        do {
            gabbtv(&account, absbtv(), 1);
            if (account.score == 0L)
                break;
            if (account.flags & 1)
                prfmsg(ENTRGAME, &account, account.kills, format_number(account.score), account.nation);
            else
                prfmsg(TOP2, &account, account.kills, format_number(account.score), account.nation);
            if (++count >= (*(AliasType_p05_list_limit *)&ct_top_player_count))
                break;
        } while (qnpbtv(57));
    }
    outprf(usrnum);
}

#undef CURRENT_CELL
#undef ct06_fraction
#undef ct06_percent
#undef ct06_text_0aee
#undef ct06_text_0af3
#undef ct06_text_0be0
#undef isalpha
#undef margc
#undef margv
#undef p05_channel
#define p05_channel usrnum
/* Name the selected tank, province or nation.
 */
void   cmd_name(void)
{
    typedef P05User  * AliasType_p05_current;
    typedef void  * AliasType_p05_map_db;

    register P05User **current = &(*(AliasType_p05_current *)&ct_current); /* Current */
    if (margc < 3) { prfmsg(HELPSELF); }
    else {
        if (sameto(p05_argv[1], p05_word_tank)) {
            rstrin();
            strncpy((*current)->tank->name, p05_argv[2], 29);
            (*current)->tank->name[29] = 0;
            prfmsg(NAMED2, (*current)->tank->name);
        } else if (sameto(p05_argv[1], p05_word_map)) {
            setbtv((*(AliasType_p05_map_db *)&ct_maps));
            p05_key[0] = (*current)->tank->prov_row;
            p05_key[1] = (*current)->tank->prov_col;
            if (obtbtv((*current)->province, p05_key, 0, 5)) {
                if (!strncmp((char  *)(*current)->province + 4, p05_owner, 30)) {
                    rstrin();
                    strncpy((char  *)(*current)->province + 34, p05_argv[2], 29);
                    *((char  *)(*current)->province + 63) = 0;
                    prfmsg(NAMED3, (char  *)(*current)->province + 34);
                    updbtv((*current)->province);
                } else {
                    prfmsg(BUILALR1);
                }
            }
        } else if (sameto(p05_argv[1], p05_word_account)) {
            rstrin();
            strncpy((*current)->account->nation, p05_argv[2], 29);
            (*current)->account->nation[29] = 0;
            prfmsg(82, (*current)->account->nation);
        } else {
            prfmsg(HELPSELF);
        }
    }
    outprf(usrnum);
}

#undef CURRENT_CELL
#undef ct06_fraction
#undef ct06_percent
#undef ct06_text_0aee
#undef ct06_text_0af3
#undef ct06_text_0be0
#undef isalpha
#undef margc
#undef margv
#undef p05_channel
#define p05_channel usrnum
/* Transfer cash to another account.
 */
void   cmd_give(void)
{
    typedef P05User  * AliasType_p05_current;
    typedef long AliasType_p05_transfer_minimum;
    typedef P05User  * AliasType_p05_users;

    int found;                    /* Found */
    P05User  *recipient;          /* Recipient */
    long amount;                  /* Result from atol */
    if (margc != 3) {
        prfmsg(HELPBANK); outprf(usrnum); return;
    } else if (!strncmp(p05_argv[2], p05_owner, 30)) {
        prfmsg(GIVENONL); outprf(usrnum); return;
    } else if (_ctype[(unsigned char)p05_argv[1][0] + 1] & 12) {
        prfmsg(HELPBANK); outprf(usrnum); return;
    } else {
        amount = atol(p05_argv[1]);
        if (amount < 0L) {
            prfmsg(HELPBANK); outprf(usrnum); return;
        } else if ((*(AliasType_p05_current *)&ct_current)->account->cash < amount) {
            prfmsg(GAVE1); outprf(usrnum); return;
        } else if ((*(AliasType_p05_current *)&ct_current)->account->cash < (*(AliasType_p05_transfer_minimum *)&ct_give_minimum_balance)) {
            prfmsg(GIVENEN, l2as((*(AliasType_p05_transfer_minimum *)&ct_give_minimum_balance))); outprf(usrnum); return;
        } else {
            rstrin();
            if (!(found = find_online_user(p05_argv[2]))) {
                prfmsg(AMBIGUS, p05_argv[2]); outprf(usrnum); return;
            } else if (found != 1) {
                prfmsg(GIVEMINB, p05_argv[2]); outprf(usrnum); return;
            } else {
                recipient = (*(AliasType_p05_users *)&ct_sessions) + p05_other;
                if (recipient->flags & 1) {
                    (*(AliasType_p05_current *)&ct_current)->account->cash -= amount;
                    recipient->account->cash += amount;
                    prfmsg(ATKNOTU, l2as(amount), (*(AliasType_p05_current *)&ct_current)->account);
                    outprf(p05_other);
                    prfmsg(GAVE2, l2as(amount), recipient->account);
                } else {
                    prfmsg(GIVENTF, p05_argv[2]);
                }
            }
        }
    }
    outprf(usrnum);
}

#undef CURRENT_CELL
#undef ct06_fraction
#undef ct06_percent
#undef ct06_text_0aee
#undef ct06_text_0af3
#undef ct06_text_0be0
#undef isalpha
#undef margc
#undef margv
#undef p05_channel
#define p05_channel usrnum
/* Show the bank balance or dispatch a loan request.
 */
void   cmd_bank(void)
{
    typedef P05User  * AliasType_p05_current;
    typedef long AliasType_p05_deposit_rate;
    typedef int AliasType_p05_rate;

    long amount;                  /* Result from atol */
    if (margc == 1) { prfmsg(HELPVELO); }
    else {
        if (sameto(p05_argv[1], p05_word_balance)) {
            prfmsg(BANKMXB, format_number((*(AliasType_p05_current *)&ct_current)->account->debt), (*(AliasType_p05_rate *)&ct_interest),
                format_number((*(AliasType_p05_current *)&ct_current)->account->total_borrowed), format_number((*(AliasType_p05_deposit_rate *)&ct_credit_limit)));
        } else if (sameto(p05_argv[1], p05_word_deposit)) {
            if (margc == 3 && (_ctype[(unsigned char)p05_argv[2][0] + 1] & 2)) {
                amount = atol(p05_argv[2]);
                bank_borrow(amount);
            } else {
                prfmsg(HELPVELO);
            }
        } else if (sameto(p05_argv[1], p05_word_withdraw)) {
            if (margc == 3 && (_ctype[(unsigned char)p05_argv[2][0] + 1] & 2)) {
                amount = atol(p05_argv[2]); bank_repay(amount);
            } else prfmsg(HELPVELO);
        } else {
            prfmsg(HELPVELO);
        }
    }
    outprf(usrnum);
}

#undef CURRENT_CELL
#undef ct06_fraction
#undef ct06_percent
#undef ct06_text_0aee
#undef ct06_text_0af3
#undef ct06_text_0be0
#undef isalpha
#undef margc
#undef margv
#undef p05_channel
#define p05_channel usrnum
/* Bank borrow.
 */
void   bank_borrow(long amount)
{
    typedef long AliasType_p05_bank_limit;
    typedef P05User  * AliasType_p05_current;
    typedef long AliasType_p05_deposit_limit;

    if (amount <= 0L) {
        prfmsg(HELPVELO);
    } else if (amount > (*(AliasType_p05_deposit_limit *)&ct_bank_loan_limit)) {
        prfmsg(BANKTTB, format_number((*(AliasType_p05_deposit_limit *)&ct_bank_loan_limit)));
    } else if ((*(AliasType_p05_current *)&ct_current)->account->total_borrowed >= (*(AliasType_p05_bank_limit *)&ct_bank_total_limit)) {
        prfmsg(BANKBRWD, format_number((*(AliasType_p05_bank_limit *)&ct_bank_total_limit)));
    } else {
        (*(AliasType_p05_current *)&ct_current)->account->cash += amount;
        (*(AliasType_p05_current *)&ct_current)->account->debt += amount;
        (*(AliasType_p05_current *)&ct_current)->account->total_borrowed += amount;
        prfmsg(BANKPAID, format_number((*(AliasType_p05_current *)&ct_current)->account->debt));
    }
}

#undef CURRENT_CELL
#undef ct06_fraction
#undef ct06_percent
#undef ct06_text_0aee
#undef ct06_text_0af3
#undef ct06_text_0be0
#undef isalpha
#undef margc
#undef margv
#undef p05_channel
#define p05_channel usrnum
/* Bank repay.
 */
void   bank_repay(long amount)
{
    typedef P05User  * AliasType_p05_current;

    if (amount <= 0L) {
        prfmsg(HELPVELO);
    } else if ((*(AliasType_p05_current *)&ct_current)->account->cash < amount) {
        prfmsg(BANKUOWE);
    } else {
        (*(AliasType_p05_current *)&ct_current)->account->debt -= amount;
        (*(AliasType_p05_current *)&ct_current)->account->cash -= amount;
        if ((*(AliasType_p05_current *)&ct_current)->account->debt < 0L)
            (*(AliasType_p05_current *)&ct_current)->account->debt = 0L;
        prfmsg(BANKNOTE, format_number(amount), format_number((*(AliasType_p05_current *)&ct_current)->account->debt));
    }
}

#undef CURRENT_CELL
#undef ct06_fraction
#undef ct06_percent
#undef ct06_text_0aee
#undef ct06_text_0af3
#undef ct06_text_0be0
#undef isalpha
#undef margc
#undef margv
#undef p05_channel
#define p05_channel usrnum
/* Download a saved report.
 */
void   cmd_report(void)
{
    typedef P05User  * AliasType_p05_current;

    if (margc == 2) {
        if (sameto(p05_argv[1], p05_word_list)) {
            list_provinces(p05_owner);
        } else if (sameto(p05_argv[1], p05_word_account)) {
            prfmsg(BANKACCT, (*(AliasType_p05_current *)&ct_current)->account->nation,
                format_number((*(AliasType_p05_current *)&ct_current)->account->score),
                format_number((*(AliasType_p05_current *)&ct_current)->account->cash), (*(AliasType_p05_current *)&ct_current)->account->kills,
                ((*(AliasType_p05_current *)&ct_current)->account->flags & 1) ? p05_word_active : p05_word_inactive);
        } else {
            prfmsg(HELPBUIL);
        }
    } else {
        prfmsg(HELPBUIL);
    }
    outprf(usrnum);
}

#undef CURRENT_CELL
#undef ct06_fraction
#undef ct06_percent
#undef ct06_text_0aee
#undef ct06_text_0af3
#undef ct06_text_0be0
#undef isalpha
#undef margc
#undef margv
#undef p05_channel
#define p05_channel usrnum
/* List provinces.
 */
void   list_provinces(char  *owner)
{
    typedef void  * AliasType_p05_map_db;

    long total_score = 0L;        /* Total score */
    long total_cash = 0L;         /* Total cash */
    P05Record record;             /* Record */
    setbtv((*(AliasType_p05_map_db *)&ct_maps));
    stzcpy(record.owner, owner, 30);
    prfmsg(PVLDTL, owner);
    if (qrybtv(record.owner, 1, 55)) {
        do {
            gabbtv(&record, absbtv(), 1);
            if (!sameas(owner, record.owner))
                break;
            prfmsg(PVLNONE, record.row, record.col, format_number(record.population), format_number(record.troops),
                record.name, record.nukes);
            total_score += record.population;
            total_cash += record.troops;
        } while (qnpbtv(56));
        prfmsg(STKORCUS, format_number(total_score), format_number(total_cash));
    } else {
        prfmsg(PVLFOOT);
    }
}

#undef CURRENT_CELL
#undef ct06_fraction
#undef ct06_percent
#undef ct06_text_0aee
#undef ct06_text_0af3
#undef ct06_text_0be0
#undef isalpha
#undef margc
#undef margv
#undef p05_channel
#define p05_channel usrnum
/* Start or cancel the self destruct countdown.
 */
void   cmd_self_destruct(void)
{
    typedef P05User  * AliasType_p05_current;
    typedef P05User  * AliasType_p05_users;

    int distance;                 /* Result from tank_distance */
    P05User  *user;               /* Host user record */
    int i;
    if (margc != 2) { prfmsg(HELPWHO); send_to_channel(usrnum); return; }
    {
        if (sameas(p05_argv[1], p05_word_enable)) {
            for (i = 0, user = (*(AliasType_p05_users *)&ct_sessions); i < nterms; ++i, ++user) {
                if (user->flags & 1) {
                    distance = tank_distance((*(AliasType_p05_current *)&ct_current)->tank, user->tank);
                    if (distance < 10 && i != usrnum) {
                        prfmsg(SELFTICK);
                        outprf(i);
                    }
                }
            }
            clrprf();
            (*(AliasType_p05_current *)&ct_current)->self_destruct = 10;
            prfmsg(SELFOST, (*(AliasType_p05_current *)&ct_current)->self_destruct);
        } else if (sameas(p05_argv[1], p05_word_disable)) {
            (*(AliasType_p05_current *)&ct_current)->self_destruct = 0;
            prfmsg(SCANECMU);
        } else {
            prfmsg(HELPWHO);
        }
    
        send_to_channel(usrnum);
        return;
    }
    
}

#undef CURRENT_CELL
#undef ct06_fraction
#undef ct06_percent
#undef ct06_text_0aee
#undef ct06_text_0af3
#undef ct06_text_0be0
#undef isalpha
#undef margc
#undef margv
#undef p05_channel
#define p05_channel usrnum
/* Send a radio message.
 */
void   cmd_send(void)
{
    typedef P05User  * AliasType_p05_current;
    typedef P05User  * AliasType_p05_users;

    int i;
    if (margc == 1) {
        prfmsg(HELPENCR); send_to_channel(usrnum); return;
    } else if (tolower((unsigned char)p05_argv[1][0]) == 'x') {
        rstrin();
        prfmsg(SENTX, (*(AliasType_p05_current *)&ct_current)->tank->name, p05_argv[2]);
        for (i = 0; i < nterms; ++i)
            if (i != p05_channel && ((*(AliasType_p05_users *)&ct_sessions)[i].flags & 1) && (*(AliasType_p05_users *)&ct_sessions)[i].encrypt_key == (*(AliasType_p05_users *)&ct_sessions)[usrnum].encrypt_key)
                outprf(i);
        clrprf();
        prfmsg(ENCRCUR);
    } else {
        (*(AliasType_p05_current *)&ct_current)->flags &= ~8;
        rstrin();
        prfmsg(SENT, (*(AliasType_p05_current *)&ct_current)->tank->name, p05_argv[1]);
        for (i = 0; i < nterms; ++i)
            if (i != p05_channel && ((*(AliasType_p05_users *)&ct_sessions)[i].flags & 1) && !((*(AliasType_p05_users *)&ct_sessions)[i].flags & 8))
                outprf(i);
        clrprf();
        prfmsg(SENDX);
    }
    send_to_channel(usrnum);
}

#undef CURRENT_CELL
#undef ct06_fraction
#undef ct06_percent
#undef ct06_text_0aee
#undef ct06_text_0af3
#undef ct06_text_0be0
#undef isalpha
#undef margc
#undef margv
#undef p05_channel
#define p05_channel usrnum
/* Set the radio encryption key.
 */
void   cmd_encrypt(void)
{
    typedef P05User  * AliasType_p05_current;

    if (margc == 1) {
        prfmsg(ENCRNEW, (*(AliasType_p05_current *)&ct_current)->encrypt_key);
    
        send_to_channel(usrnum);
        return;
    } else if (margc != 2 || (_ctype[(unsigned char)p05_argv[1][0] + 1] & 12)) {
        prfmsg(HELPSILE);
    
        send_to_channel(usrnum);
        return;
    } else {
        (*(AliasType_p05_current *)&ct_current)->encrypt_key = atol(p05_argv[1]);
        prfmsg(SILENT, (*(AliasType_p05_current *)&ct_current)->encrypt_key);
    
        send_to_channel(usrnum);
        return;
    }
    
}

#undef CURRENT_CELL
#undef ct06_fraction
#undef ct06_percent
#undef ct06_text_0aee
#undef ct06_text_0af3
#undef ct06_text_0be0
#undef isalpha
#undef margc
#undef margv
#undef p05_channel
#define p05_channel usrnum
/* Toggle radio silence.
 */
void   cmd_silence(void)
{
    typedef P05User  * AliasType_p05_current;

    (*(AliasType_p05_current *)&ct_current)->flags |= 8;
    prfmsg(DISPAFV);
    send_to_channel(usrnum);
}

#undef CURRENT_CELL
#undef ct06_fraction
#undef ct06_percent
#undef ct06_text_0aee
#undef ct06_text_0af3
#undef ct06_text_0be0
#undef isalpha
#undef margc
#undef margv
#undef p05_channel
#define p05_channel usrnum
/* List the players in the game.
 */
void   cmd_who(void)
{
    typedef P05User  * AliasType_p05_users;

    register int i;
    if (margc != 1) {
        prfmsg(HELPREPA);
    
        send_to_channel(usrnum);
        return;
    } else {
        for (i = 0; i < nterms; ++i) {

            if ((*(AliasType_p05_users *)&ct_sessions)[i].flags & 1)
                prfmsg(FORHELP, (*(AliasType_p05_users *)&ct_sessions)[i].account,
                    (*(AliasType_p05_users *)&ct_sessions)[i].account->nation[0] == 0 ? (char *)nt_text_411351 : (*(AliasType_p05_users *)&ct_sessions)[i].account->nation);
        }
    
        send_to_channel(usrnum);
        return;
    }
    
}

#undef CURRENT_CELL
#undef ct06_fraction
#undef ct06_percent
#undef ct06_text_0aee
#undef ct06_text_0af3
#undef ct06_text_0be0
#undef isalpha
#undef margc
#undef margv
#undef p05_channel
#define margc ct06_argc
#define margv ct06_argv
#define isalpha(c) (ct06_ctype[(unsigned char)(c) + 1] & 12)
#define ct06_percent 100.0F
#define ct06_fraction 0.01
/* Set the requested tank speed.
 */
void   cmd_velocity(void)
{
    typedef Ct06Player  * AliasType_ct06_current;
    typedef Ct06VehicleType AliasType_ct06_types;

    int speed;                    /* Shared by create_mechanoid and damage_component */
    if (margc != 2 || isalpha(*margv[1]) || (speed = atol(margv[1])) < 0)
        { prfmsg(HELPJUMP); send_to_channel(usrnum); return; }
    else if ((*(AliasType_ct06_current *)&ct_current)->tank->chassis_damage > 0)
        { prfmsg(FIREDAMG, ((AliasType_ct06_types *)&armors)[(*(AliasType_ct06_current *)&ct_current)->tank->chassis].name); send_to_channel(usrnum); return; }
    else if (((AliasType_ct06_types *)&armors)[(*(AliasType_ct06_current *)&ct_current)->tank->chassis].top_speed < speed)
        { prfmsg(VELOSET, ((AliasType_ct06_types *)&armors)[(*(AliasType_ct06_current *)&ct_current)->tank->chassis].top_speed); send_to_channel(usrnum); return; }
    else {
        if ((*(AliasType_ct06_current *)&ct_current)->tank->flags & 1)
            (*(AliasType_ct06_current *)&ct_current)->tank->flags &= ~1;
        (*(AliasType_ct06_current *)&ct_current)->tank->new_speed = atol(margv[1]);
        prfmsg(HEADSET, (*(AliasType_ct06_current *)&ct_current)->tank->new_speed);
    
        send_to_channel(usrnum);
        return;
    }
    
}

#undef CURRENT_CELL
#undef ct06_fraction
#undef ct06_percent
#undef ct06_text_0aee
#undef ct06_text_0af3
#undef ct06_text_0be0
#undef isalpha
#undef margc
#undef margv
#undef p05_channel
#define margc ct06_argc
#define margv ct06_argv
#define isalpha(c) (ct06_ctype[(unsigned char)(c) + 1] & 12)
#define ct06_percent 100.0F
#define ct06_fraction 0.01
extern char nt_pool_411050[];     /* Pooled literal at 411050 */
#define ct06_text_0adb (nt_pool_411050 + 915)
#define ct06_text_0ad8 (nt_pool_411050 + 912)
#define ct06_text_0ac5 (nt_pool_411050 + 893)
#define ct06_text_0ac2 (nt_pool_411050 + 890)
#define ct06_text_0aaf (nt_pool_411050 + 871)
#define ct06_text_0aac (nt_pool_411050 + 868)
#define ct06_text_0a99 (nt_pool_411050 + 849)
#define ct06_text_0a96 (nt_pool_411050 + 846)
#define ct06_text_0a88 (nt_pool_411050 + 832)
#define ct06_text_0968 (nt_pool_411050 + 544)
#define ct06_text_0a7a (nt_pool_411050 + 818)
#define ct06_text_091c (nt_pool_411050 + 468)
#define ct06_text_0a6b (nt_pool_411050 + 803)
#define ct06_text_08de (nt_pool_411050 + 406)
#define ct06_text_0a5c (nt_pool_411050 + 788)
#define ct06_text_09a6 (nt_pool_411050 + 606)
/* Set the requested tank heading.
 */
void   cmd_heading(void)
{
    typedef Ct06Player  * AliasType_ct06_current;
    typedef Ct06VehicleType AliasType_ct06_types;

    if ((*(AliasType_ct06_current *)&ct_current)->tank->chassis_damage > 0)
        { prfmsg(FIREDAMG, ((AliasType_ct06_types *)&armors)[(*(AliasType_ct06_current *)&ct_current)->tank->chassis].name); send_to_channel(usrnum); return; }
    else if (sameas(margv[0], ct06_text_09a6)) {
        (*(AliasType_ct06_current *)&ct_current)->tank->new_heading = 0;
        prf(ct06_text_0a5c);
    } else if (sameas(margv[0], ct06_text_08de)) {
        (*(AliasType_ct06_current *)&ct_current)->tank->new_heading = 180;
        prf(ct06_text_0a6b);
    } else if (sameas(margv[0], ct06_text_091c)) {
        (*(AliasType_ct06_current *)&ct_current)->tank->new_heading = 90;
        prf(ct06_text_0a7a);
    } else if (sameas(margv[0], ct06_text_0968)) {
        (*(AliasType_ct06_current *)&ct_current)->tank->new_heading = 270;
        prf(ct06_text_0a88);
    } else if (sameas(margv[0], ct06_text_0a96)) {
        (*(AliasType_ct06_current *)&ct_current)->tank->new_heading = 45;
        prf(ct06_text_0a99);
    } else if (sameas(margv[0], ct06_text_0aac)) {
        (*(AliasType_ct06_current *)&ct_current)->tank->new_heading = 315;
        prf(ct06_text_0aaf);
    } else if (sameas(margv[0], ct06_text_0ac2)) {
        (*(AliasType_ct06_current *)&ct_current)->tank->new_heading = 135;
        prf(ct06_text_0ac5);
    } else if (sameas(margv[0], ct06_text_0ad8)) {
        (*(AliasType_ct06_current *)&ct_current)->tank->new_heading = 225;
        prf(ct06_text_0adb);
    }
    send_to_channel(usrnum);
}
#undef ct06_text_0adb
#undef ct06_text_0ad8
#undef ct06_text_0ac5
#undef ct06_text_0ac2
#undef ct06_text_0aaf
#undef ct06_text_0aac
#undef ct06_text_0a99
#undef ct06_text_0a96
#undef ct06_text_0a88
#undef ct06_text_0968
#undef ct06_text_0a7a
#undef ct06_text_091c
#undef ct06_text_0a6b
#undef ct06_text_08de
#undef ct06_text_0a5c
#undef ct06_text_09a6


#undef CURRENT_CELL
#undef ct06_fraction
#undef ct06_percent
#undef ct06_text_0aee
#undef ct06_text_0af3
#undef ct06_text_0be0
#undef isalpha
#undef margc
#undef margv
#undef p05_channel
#define margc ct06_argc
#define margv ct06_argv
#define isalpha(c) (ct06_ctype[(unsigned char)(c) + 1] & 12)
#define ct06_percent 100.0F
#define ct06_fraction 0.01
/* Move the map display to another province.
 */
void   cmd_jump(void)
{
    typedef Ct06Player  * AliasType_ct06_current;

    if (margc != 3 || isalpha(*margv[1]) || isalpha(*margv[2]))
        { prfmsg(JUMPED); send_to_channel(usrnum); return; }
    else {
        (*(AliasType_ct06_current *)&ct_current)->tank->prov_row = atol(margv[1]);
        (*(AliasType_ct06_current *)&ct_current)->tank->prov_col = atol(margv[2]);
        prfmsg(HELPTARG);
    
        send_to_channel(usrnum);
        return;
    }
    
}

#undef CURRENT_CELL
#undef ct06_fraction
#undef ct06_percent
#undef ct06_text_0aee
#undef ct06_text_0af3
#undef ct06_text_0be0
#undef isalpha
#undef margc
#undef margv
#undef p05_channel
#define margc ct06_argc
#define margv ct06_argv
#define isalpha(c) (ct06_ctype[(unsigned char)(c) + 1] & 12)
#define ct06_percent 100.0F
#define ct06_fraction 0.01
/* Draw the province map.
 */
void   cmd_map(void)
{
    typedef int AliasType_ct06_color;
    typedef Ct06Player  * AliasType_ct06_current;
    typedef int AliasType_ct06_extra_players;
    typedef void  * AliasType_ct06_map_file;
    typedef short AliasType_ct06_map_x;
    typedef Ct06Player  * AliasType_ct06_players;
    typedef Ct06Terrain AliasType_ct06_terrain;

    int column, row, i;           /* Column, Vertical map coordinate */
    volatile int previous;        /* Previous */
    int old;                      /* Old */
    int terrain;                  /* Terrain */
    Ct06Player **current = &(*(AliasType_ct06_current *)&ct_current); /* Current */
    Ct06Player *player;           /* Player */
    setbtv((*(AliasType_ct06_map_file *)&ct_maps));
    (*(AliasType_ct06_map_x *)&p05_key) = (*current)->tank->prov_row;
    ct06_map_y = (*current)->tank->prov_col;
    if (!obtbtv((*current)->province, &(*(AliasType_ct06_map_x *)&p05_key), 0, 5)) {
        prfmsg(ENTPROV);
        return;
    }
    for (row = 0; row < 15; ++row) {
        column = 0;
        do {
            ct06_cells[row * 30 + column] = (*current)->province->cells[row * 30 + column];
            ++column;
        } while (column < 30);
    }
    for (row = 0; row < 15; ++row) {
        column = 0;
        do {
            if ((*current)->province->overlays[row * 30 + column] & 1)
                ct06_cells[row * 30 + column] = '@';
            else if ((*current)->province->overlays[row * 30 + column] & 2)
                ct06_cells[row * 30 + column] = '#';
            ++column;
        } while (column < 30);
    }
    for (i = 0, player = (*(AliasType_ct06_players *)&ct_sessions); i < nterms + (*(AliasType_ct06_extra_players *)&ct_extra_sessions); ++i, ++player)
        if ((player->flags & 1) && !(player->tank->flags & 1) &&
            (*current)->tank->prov_row == player->tank->prov_row &&
            (*current)->tank->prov_col == player->tank->prov_col)
            ct06_cells[player->tank->zone_row * 30 + player->tank->zone_col] = player->letter;
    prfmsg(BOXTOP, (*current)->province->x, (*current)->province->y);
    prfmsg(BOXBOT);
    if ((*(AliasType_ct06_color *)&ct_use_color)) {
        for (previous = old = -1, row = 0; row < 15; ++row) {
            prf(ct06_text_0aee);
            for (column = 0; column < 30; ++column) {
                terrain = ct06_cells[row * 30 + column];
                if (terrain < 7) {
                    old = previous;
                    previous = terrain;
                    if (old != previous) prf(((AliasType_ct06_terrain *)&ct_terrain)[terrain].color);
                    if (((AliasType_ct06_terrain *)&ct_terrain)[terrain].character == '~')
                        prf(ct06_text_0af0);
                    else
                        prf(ct06_text_0af3, ((AliasType_ct06_terrain *)&ct_terrain)[terrain].character);
                } else {
                    prf(ct06_text_0af6, ct06_cells[row * 30 + column]);
                    previous = -1;
                }
            }
            prf(ct06_text_0afe);
        }
    } else {
        for (row = 0; row < 15; ++row) {
            prf(ct06_text_0aee);
            for (column = 0; column < 30; ++column) {
                terrain = ct06_cells[row * 30 + column];
                if (terrain < 7) {
                    if (((AliasType_ct06_terrain *)&ct_terrain)[terrain].character == '~')
                        prf(ct06_text_0af0);
                    else
                        prf(ct06_text_0af3, ((AliasType_ct06_terrain *)&ct_terrain)[terrain].character);
                } else
                    prf(ct06_text_0af3, ct06_cells[row * 30 + column]);
            }
            prf(ct06_text_0afe);
        }
    }
    prfmsg(NAMED1);
    send_to_channel(usrnum);
}

#undef CURRENT_CELL
#undef ct06_fraction
#undef ct06_percent
#undef ct06_text_0aee
#undef ct06_text_0af3
#undef ct06_text_0be0
#undef isalpha
#undef margc
#undef margv
#undef p05_channel
#define margc ct06_argc
#define margv ct06_argv
#define isalpha(c) (ct06_ctype[(unsigned char)(c) + 1] & 12)
#define ct06_percent 100.0F
#define ct06_fraction 0.01
/* Report a province and its economy.
 */
void   cmd_survey(void)
{
    typedef char AliasType_ct06_buffer;
    typedef Ct06Player  * AliasType_ct06_current;
    typedef void  * AliasType_ct06_map_file;
    typedef short AliasType_ct06_map_x;
    typedef int AliasType_ct06_population_limit;

    int relation, percentage;     /* Result from strncmp, Percentage */
    long friendly, other;         /* Friendly, Other */
    setbtv((*(AliasType_ct06_map_file *)&ct_maps));
    (*(AliasType_ct06_map_x *)&p05_key) = (*(AliasType_ct06_current *)&ct_current)->tank->prov_row;
    ct06_map_y = (*(AliasType_ct06_current *)&ct_current)->tank->prov_col;
    if (!obtbtv((*(AliasType_ct06_current *)&ct_current)->province, &(*(AliasType_ct06_map_x *)&p05_key), 0, 5)) {
        prfmsg(ENTPROV);
        return;
    }
    relation = strncmp((*(AliasType_ct06_current *)&ct_current)->province->owner, ct06_account, 30);
    if (relation == 0) {
        percentage = (double)(*(AliasType_ct06_current *)&ct_current)->province->ratings[11] / (*(AliasType_ct06_population_limit *)&ct_production_cost) * ct06_percent;
        friendly = (*(AliasType_ct06_current *)&ct_current)->province->first_population -
            ((*(AliasType_ct06_current *)&ct_current)->province->tax * ct06_fraction * (*(AliasType_ct06_current *)&ct_current)->province->first_population);
        sprintf(((AliasType_ct06_buffer *)&event_text), ct06_text_0b0d, format_number(friendly));
        other = (*(AliasType_ct06_current *)&ct_current)->province->first_population - friendly;
        sprintf(ct06_buffer2, ct06_text_0b0d, format_number(other));
        prfmsg(SURVEY2, (*(AliasType_ct06_current *)&ct_current)->province->x, (*(AliasType_ct06_current *)&ct_current)->province->y, (*(AliasType_ct06_current *)&ct_current)->province->name,
            (*(AliasType_ct06_current *)&ct_current)->province->owner[0] == 0 ? ct06_text_0b10 : (*(AliasType_ct06_current *)&ct_current)->province->owner,
            format_number((*(AliasType_ct06_current *)&ct_current)->province->resources), format_number((*(AliasType_ct06_current *)&ct_current)->province->first_population),
            format_number((*(AliasType_ct06_current *)&ct_current)->province->treasury), (*(AliasType_ct06_current *)&ct_current)->province->production,
            (*(AliasType_ct06_current *)&ct_current)->province->consumption, (*(AliasType_ct06_current *)&ct_current)->province->rate,
            format_number(tax_revenue((*(AliasType_ct06_current *)&ct_current)->province->resources, (*(AliasType_ct06_current *)&ct_current)->province->rate)),
            (*(AliasType_ct06_current *)&ct_current)->province->policy, percentage, (*(AliasType_ct06_current *)&ct_current)->province->tax, ct06_buffer2,
            (*(AliasType_ct06_current *)&ct_current)->province->flags & 1 ? ct06_text_0b19 : ct06_text_0b23,
            100 - (*(AliasType_ct06_current *)&ct_current)->province->tax, ((AliasType_ct06_buffer *)&event_text),
            (*(AliasType_ct06_current *)&ct_current)->province->flags & 2 ? ct06_text_0b2e : ct06_text_0b38,
            rating_text((*(AliasType_ct06_current *)&ct_current)->province->ratings[0]), (*(AliasType_ct06_current *)&ct_current)->province->ratings[3],
            rating_text((*(AliasType_ct06_current *)&ct_current)->province->ratings[6]), (*(AliasType_ct06_current *)&ct_current)->province->ratings[9],
            rating_text((*(AliasType_ct06_current *)&ct_current)->province->ratings[1]), (*(AliasType_ct06_current *)&ct_current)->province->ratings[4],
            rating_text((*(AliasType_ct06_current *)&ct_current)->province->ratings[7]), (*(AliasType_ct06_current *)&ct_current)->province->ratings[10],
            rating_text((*(AliasType_ct06_current *)&ct_current)->province->ratings[2]), (*(AliasType_ct06_current *)&ct_current)->province->ratings[5],
            rating_text((*(AliasType_ct06_current *)&ct_current)->province->ratings[8]), (*(AliasType_ct06_current *)&ct_current)->province->ratings[11]);
    } else {
        prfmsg(BUILDCAP, (*(AliasType_ct06_current *)&ct_current)->province->x, (*(AliasType_ct06_current *)&ct_current)->province->y, (*(AliasType_ct06_current *)&ct_current)->province->name,
            (*(AliasType_ct06_current *)&ct_current)->province->owner[0] == 0 ? ct06_text_0b10 : (*(AliasType_ct06_current *)&ct_current)->province->owner,
            quantity_text((*(AliasType_ct06_current *)&ct_current)->province->resources), quantity_text((*(AliasType_ct06_current *)&ct_current)->province->first_population),
            rating_text((*(AliasType_ct06_current *)&ct_current)->province->ratings[0]), percent_text((*(AliasType_ct06_current *)&ct_current)->province->ratings[3]),
            rating_text((*(AliasType_ct06_current *)&ct_current)->province->ratings[6]),
            rating_text((*(AliasType_ct06_current *)&ct_current)->province->ratings[1]), percent_text((*(AliasType_ct06_current *)&ct_current)->province->ratings[4]),
            rating_text((*(AliasType_ct06_current *)&ct_current)->province->ratings[7]),
            rating_text((*(AliasType_ct06_current *)&ct_current)->province->ratings[2]), percent_text((*(AliasType_ct06_current *)&ct_current)->province->ratings[5]),
            rating_text((*(AliasType_ct06_current *)&ct_current)->province->ratings[8]));
    }
    send_to_channel(usrnum);
}

#undef CURRENT_CELL
#undef ct06_fraction
#undef ct06_percent
#undef ct06_text_0aee
#undef ct06_text_0af3
#undef ct06_text_0be0
#undef isalpha
#undef margc
#undef margv
#undef p05_channel
#define margc ct06_argc
#define margv ct06_argv
#define isalpha(c) (ct06_ctype[(unsigned char)(c) + 1] & 12)
#define ct06_percent 100.0F
#define ct06_fraction 0.01
/* Four-level equipment rating (followed by its switch table).
 */
char  *   rating_text(int value)
{
    char  *description;           /* Description */
    switch (value) {
    case 0: description = ct06_text_0b3f; break;
    case 1: description = ct06_text_0b44; break;
    case 2: description = ct06_text_0b4d; break;
    case 3: description = ct06_text_0b52; break;
    default: description = ct06_text_0b5b; break;
    }
    return description;
}

#undef CURRENT_CELL
#undef ct06_fraction
#undef ct06_percent
#undef ct06_text_0aee
#undef ct06_text_0af3
#undef ct06_text_0be0
#undef isalpha
#undef margc
#undef margv
#undef p05_channel
#define margc ct06_argc
#define margv ct06_argv
#define isalpha(c) (ct06_ctype[(unsigned char)(c) + 1] & 12)
#define ct06_percent 100.0F
#define ct06_fraction 0.01
/* Describe a percentage using the four province ratings.
 */
char  *   percent_text(int value)
{
    char  *description;           /* Description */
    if (value < 26) description = ct06_text_0b3f;
    else if (value < 51) description = ct06_text_0b44;
    else if (value < 76) description = ct06_text_0b4d;
    else description = ct06_text_0b52;
    return description;
}

#undef CURRENT_CELL
#undef ct06_fraction
#undef ct06_percent
#undef ct06_text_0aee
#undef ct06_text_0af3
#undef ct06_text_0be0
#undef isalpha
#undef margc
#undef margv
#undef p05_channel
#define margc ct06_argc
#define margv ct06_argv
#define isalpha(c) (ct06_ctype[(unsigned char)(c) + 1] & 12)
#define ct06_percent 100.0F
#define ct06_fraction 0.01
/* Experience description, using signed long thresholds.
 */
char  *   quantity_text(long value)
{
    char  *description;           /* Description */
    if (value == 0L) description = ct06_text_0b63;
    else if (value < 1000L) description = ct06_text_0b6a;
    else if (value < 10000L) description = ct06_text_0b78;
    else if (value < 50000L) description = ct06_text_0b7f;
    else if (value < 100000L) description = ct06_text_0b85;
    else if (value < 500000L) description = ct06_text_0b8e;
    else if (value < 1000000L) description = ct06_text_0b94;
    else if (value < 10000000L) description = ct06_text_0b99;
    else description = ct06_text_0ba1;
    return description;
}

#undef CURRENT_CELL
#undef ct06_fraction
#undef ct06_percent
#undef ct06_text_0aee
#undef ct06_text_0af3
#undef ct06_text_0be0
#undef isalpha
#undef margc
#undef margv
#undef p05_channel
#define margc ct06_argc
#define margv ct06_argv
#define isalpha(c) (ct06_ctype[(unsigned char)(c) + 1] & 12)
#define ct06_percent 100.0F
#define ct06_fraction 0.01
/* Select a tank, bearing, zone or ground target.
 */
void   cmd_target(void)
{
    typedef Ct06Player  * AliasType_ct06_current;
    typedef Ct06Weapon AliasType_ct06_weapons;

    if (margc == 1) {
        prfmsg(HELPTRG2);
        send_to_channel(usrnum);
        return;
    }
    (*(AliasType_ct06_current *)&ct_current)->target_type = 1;
    if ((*(AliasType_ct06_current *)&ct_current)->tank->fire_control_damage > 0) {
        prfmsg(ECMON, ((AliasType_ct06_weapons *)&ct_skills)[(*(AliasType_ct06_current *)&ct_current)->tank->fire_control].name);
        send_to_channel(usrnum);
        return;
    }
    if (ct06_ctype[(unsigned char)margv[1][0] + 1] & 2 || margv[1][0] == '-')
        target_bearing();
    else if ((*(AliasType_ct06_current *)&ct_current)->tank->equipment.state.status & 2) {
        prfmsg(TARGECMO);
        send_to_channel(usrnum);
    } else if (sameas(margv[1], ct06_text_09dd))
        target_troops();
    else if (sameas(margv[1], ct06_text_0bad))
        target_resources();
    else if (sameas(margv[1], ct06_text_0bb7))
        target_zone();
    else
        target_tank();
}

#undef CURRENT_CELL
#undef ct06_fraction
#undef ct06_percent
#undef ct06_text_0aee
#undef ct06_text_0af3
#undef ct06_text_0be0
#undef isalpha
#undef margc
#undef margv
#undef p05_channel
#define margc ct06_argc
#define margv ct06_argv
#define isalpha(c) (ct06_ctype[(unsigned char)(c) + 1] & 12)
#define ct06_percent 100.0F
#define ct06_fraction 0.01
/* Select another player as a weapon target.
 */
void   target_tank(void)
{
    typedef Ct06Player  * AliasType_ct06_current;
    typedef Ct06Player  * AliasType_ct06_other;
    typedef Ct06Weapon AliasType_ct06_weapons;

    int distance;                 /* Result from tank_distance */
    find_session_by_letter(margv[1]);
    if (ct06_other_number == -1)
        { prfmsg(TARGECMU); send_to_channel(usrnum); return; }
    else if (ct06_other_number == usrnum)
        { prfmsg(HARMLOST); send_to_channel(usrnum); return; }
    else if ((*(AliasType_ct06_other *)&ct_other)->tank->equipment.state.status & 2)
        { prfmsg(TARGEOSR, (char  *)(*(AliasType_ct06_other *)&ct_other)->tank + 0x20); send_to_channel(usrnum); return; }
    else if (rand() % 101 > ((AliasType_ct06_weapons *)&ct_skills)[(*(AliasType_ct06_current *)&ct_current)->tank->fire_control].accuracy)
        { prfmsg(TARGEOWR); send_to_channel(usrnum); return; }
    else {
        distance = tank_distance((*(AliasType_ct06_current *)&ct_current)->tank, (*(AliasType_ct06_other *)&ct_other)->tank);
        if (((AliasType_ct06_weapons *)&ct_skills)[(*(AliasType_ct06_current *)&ct_current)->tank->fire_control].target_range < distance)
            { prfmsg(TARGFAIL); send_to_channel(usrnum); return; }
        else {
            (*(AliasType_ct06_current *)&ct_current)->target_type = 2;
            (*(AliasType_ct06_current *)&ct_current)->target = ct06_other_number;
            prfmsg(NOTHERE, margv[1]);
        
        send_to_channel(usrnum);
        return;
    }
    
        
    }
    
}

#undef CURRENT_CELL
#undef ct06_fraction
#undef ct06_percent
#undef ct06_text_0aee
#undef ct06_text_0af3
#undef ct06_text_0be0
#undef isalpha
#undef margc
#undef margv
#undef p05_channel
#define margc ct06_argc
#define margv ct06_argv
#define isalpha(c) (ct06_ctype[(unsigned char)(c) + 1] & 12)
#define ct06_percent 100.0F
#define ct06_fraction 0.01
/* Queue a relative turn.
 */
void   target_bearing(void)
{
    typedef Ct06Player  * AliasType_ct06_current;

    int turn;                     /* Result from atol */
    if ((turn = atol(margv[1])) < -180 || turn > 180)
        prfmsg(TARGSETD);
    else {
        (*(AliasType_ct06_current *)&ct_current)->target_type = 3;
        (*(AliasType_ct06_current *)&ct_current)->target = turn;
        prfmsg(TRGINVZN, (*(AliasType_ct06_current *)&ct_current)->target);
    }
    send_to_channel(usrnum);
}

#undef CURRENT_CELL
#undef ct06_fraction
#undef ct06_percent
#undef ct06_text_0aee
#undef ct06_text_0af3
#undef ct06_text_0be0
#undef isalpha
#undef margc
#undef margv
#undef p05_channel
#define margc ct06_argc
#define margv ct06_argv
#define isalpha(c) (ct06_ctype[(unsigned char)(c) + 1] & 12)
#define ct06_percent 100.0F
#define ct06_fraction 0.01
/* Set an explicitly addressed destination for a weapon.
 */
void   target_zone(void)
{
    typedef char AliasType_ct06_buffer;
    typedef Ct06Player  * AliasType_ct06_current;
    typedef int AliasType_ct06_world_size;

    if (margc != 6) {
        prfmsg(HELPSIGH);
        send_to_channel(usrnum);
        return;
    }
    if ((ct06_ctype[(unsigned char)*margv[2] + 1] & 2) &&
        (ct06_ctype[(unsigned char)*margv[3] + 1] & 2) &&
        (ct06_ctype[(unsigned char)*margv[4] + 1] & 2) &&
        (ct06_ctype[(unsigned char)*margv[5] + 1] & 2)) {
        (*(AliasType_ct06_current *)&ct_current)->aim_prov_row = atol(margv[2]);
        (*(AliasType_ct06_current *)&ct_current)->aim_prov_col = atol(margv[3]);
        (*(AliasType_ct06_current *)&ct_current)->aim_zone_row = atol(margv[4]);
        (*(AliasType_ct06_current *)&ct_current)->aim_zone_col = atol(margv[5]);
    } else {
        prfmsg(HELPSIGH);
        send_to_channel(usrnum);
        return;
    }
    if ((*(AliasType_ct06_current *)&ct_current)->aim_prov_row < 0 || (*(AliasType_ct06_current *)&ct_current)->aim_prov_row >= (*(AliasType_ct06_world_size *)&ct_world_size) ||
        (*(AliasType_ct06_current *)&ct_current)->aim_prov_col < 0 || (*(AliasType_ct06_current *)&ct_current)->aim_prov_col >= (*(AliasType_ct06_world_size *)&ct_world_size) ||
        (*(AliasType_ct06_current *)&ct_current)->aim_zone_row < 0 || (*(AliasType_ct06_current *)&ct_current)->aim_zone_row >= 15 ||
        (*(AliasType_ct06_current *)&ct_current)->aim_zone_col < 0 || (*(AliasType_ct06_current *)&ct_current)->aim_zone_col >= 30)
        { prfmsg(TARGSETA, (*(AliasType_ct06_world_size *)&ct_world_size) - 1, (*(AliasType_ct06_world_size *)&ct_world_size) - 1, 14, 29); send_to_channel(usrnum); return; }
    else {
        (*(AliasType_ct06_current *)&ct_current)->target_type = 6;
        (*(AliasType_ct06_current *)&ct_current)->target = 0;
        sprintf(((AliasType_ct06_buffer *)&event_text), ct06_text_0bbc, (*(AliasType_ct06_current *)&ct_current)->aim_prov_row, (*(AliasType_ct06_current *)&ct_current)->aim_prov_col,
                (*(AliasType_ct06_current *)&ct_current)->aim_zone_row, (*(AliasType_ct06_current *)&ct_current)->aim_zone_col);
        prfmsg(NOTHERE, ((AliasType_ct06_buffer *)&event_text));
    
        send_to_channel(usrnum);
        return;
    }
    
}

#undef CURRENT_CELL
#undef ct06_fraction
#undef ct06_percent
#undef ct06_text_0aee
#undef ct06_text_0af3
#undef ct06_text_0be0
#undef isalpha
#undef margc
#undef margv
#undef p05_channel
#define margc ct06_argc
#define margv ct06_argv
#define isalpha(c) (ct06_ctype[(unsigned char)(c) + 1] & 12)
#define ct06_percent 100.0F
#define ct06_fraction 0.01
/* Change the population policy at a controlled location.
 */
void   target_troops(void)
{
    typedef Ct06Player  * AliasType_ct06_current;
    typedef void  * AliasType_ct06_map_file;
    typedef short AliasType_ct06_map_x;

    if (!strncmp((*(AliasType_ct06_current *)&ct_current)->province->owner, ct06_account, 30)) {
        prfmsg(ATKNTHER);
        send_to_channel(usrnum);
        return;
    }
    if (((*(AliasType_ct06_current *)&ct_current)->province->overlays[(*(AliasType_ct06_current *)&ct_current)->tank->zone_row * 30 + (*(AliasType_ct06_current *)&ct_current)->tank->zone_col] & 1) ||
        ((*(AliasType_ct06_current *)&ct_current)->province->overlays[(*(AliasType_ct06_current *)&ct_current)->tank->zone_row * 30 + (*(AliasType_ct06_current *)&ct_current)->tank->zone_col] & 2)) {
        (*(AliasType_ct06_current *)&ct_current)->target_type = 4;
        (*(AliasType_ct06_current *)&ct_current)->flags |= 0x20;
        (*(AliasType_ct06_current *)&ct_current)->flags &= ~0x10;
        setbtv((*(AliasType_ct06_map_file *)&ct_maps));
        (*(AliasType_ct06_map_x *)&p05_key) = (*(AliasType_ct06_current *)&ct_current)->tank->prov_row;
        ct06_map_y = (*(AliasType_ct06_current *)&ct_current)->tank->prov_col;
        obtbtv((*(AliasType_ct06_current *)&ct_current)->province, &(*(AliasType_ct06_map_x *)&p05_key), 0, 5);
        (*(AliasType_ct06_current *)&ct_current)->province->second_population = (*(AliasType_ct06_current *)&ct_current)->province->first_population -
            ((*(AliasType_ct06_current *)&ct_current)->province->tax * ct06_fraction * (*(AliasType_ct06_current *)&ct_current)->province->first_population);
        (*(AliasType_ct06_current *)&ct_current)->province->friendly_population = (*(AliasType_ct06_current *)&ct_current)->province->first_population - (*(AliasType_ct06_current *)&ct_current)->province->second_population;
        prfmsg(ATKTRG2);
        describe_defenders();
        send_to_channel(usrnum);
        updbtv((*(AliasType_ct06_current *)&ct_current)->province);
        prfmsg(SURVEY1, (*(AliasType_ct06_current *)&ct_current)->province->x, (*(AliasType_ct06_current *)&ct_current)->province->y);
        send_to_user((*(AliasType_ct06_current *)&ct_current)->province->owner);
    } else {
        prfmsg(ATKNTNOW);
        send_to_channel(usrnum);
    }
}

#undef CURRENT_CELL
#undef ct06_fraction
#undef ct06_percent
#undef ct06_text_0aee
#undef ct06_text_0af3
#undef ct06_text_0be0
#undef isalpha
#undef margc
#undef margv
#undef p05_channel
#define margc ct06_argc
#define margv ct06_argv
#define isalpha(c) (ct06_ctype[(unsigned char)(c) + 1] & 12)
#define ct06_percent 100.0F
#define ct06_fraction 0.01
/* Change the population policy at a controlled location.
 */
void   target_resources(void)
{
    typedef Ct06Player  * AliasType_ct06_current;
    typedef void  * AliasType_ct06_map_file;
    typedef short AliasType_ct06_map_x;

    if (!strncmp((*(AliasType_ct06_current *)&ct_current)->province->owner, ct06_account, 30)) {
        prfmsg(ATKNTHER);
        send_to_channel(usrnum);
        return;
    }
    if (((*(AliasType_ct06_current *)&ct_current)->province->overlays[(*(AliasType_ct06_current *)&ct_current)->tank->zone_row * 30 + (*(AliasType_ct06_current *)&ct_current)->tank->zone_col] & 1) ||
        ((*(AliasType_ct06_current *)&ct_current)->province->overlays[(*(AliasType_ct06_current *)&ct_current)->tank->zone_row * 30 + (*(AliasType_ct06_current *)&ct_current)->tank->zone_col] & 2)) {
        (*(AliasType_ct06_current *)&ct_current)->target_type = 5;
        (*(AliasType_ct06_current *)&ct_current)->flags &= ~0x20;
        (*(AliasType_ct06_current *)&ct_current)->flags |= 0x10;
        setbtv((*(AliasType_ct06_map_file *)&ct_maps));
        (*(AliasType_ct06_map_x *)&p05_key) = (*(AliasType_ct06_current *)&ct_current)->tank->prov_row;
        ct06_map_y = (*(AliasType_ct06_current *)&ct_current)->tank->prov_col;
        obtbtv((*(AliasType_ct06_current *)&ct_current)->province, &(*(AliasType_ct06_map_x *)&p05_key), 0, 5);
        (*(AliasType_ct06_current *)&ct_current)->province->second_population = (*(AliasType_ct06_current *)&ct_current)->province->first_population -
            ((*(AliasType_ct06_current *)&ct_current)->province->tax * ct06_fraction * (*(AliasType_ct06_current *)&ct_current)->province->first_population);
        (*(AliasType_ct06_current *)&ct_current)->province->friendly_population = (*(AliasType_ct06_current *)&ct_current)->province->first_population - (*(AliasType_ct06_current *)&ct_current)->province->second_population;
        prfmsg(ATKFRT1);
        describe_defenders();
        send_to_channel(usrnum);
        prfmsg(SURVEY1, (*(AliasType_ct06_current *)&ct_current)->province->x, (*(AliasType_ct06_current *)&ct_current)->province->y);
        send_to_user((*(AliasType_ct06_current *)&ct_current)->province->owner);
    } else {
        prfmsg(ATKNTNOW);
        send_to_channel(usrnum);
    }
}

#undef CURRENT_CELL
#undef ct06_fraction
#undef ct06_percent
#undef ct06_text_0aee
#undef ct06_text_0af3
#undef ct06_text_0be0
#undef isalpha
#undef margc
#undef margv
#undef p05_channel
#define margc ct06_argc
#define margv ct06_argv
#define isalpha(c) (ct06_ctype[(unsigned char)(c) + 1] & 12)
#define ct06_percent 100.0F
#define ct06_fraction 0.01
/* Describe population detected at the current map location.
 */
void   describe_defenders(void)
{
    typedef Ct06Player  * AliasType_ct06_current;

    long population;              /* Population */
    if ((*(AliasType_ct06_current *)&ct_current)->province->overlays[(*(AliasType_ct06_current *)&ct_current)->tank->zone_row * 30 + (*(AliasType_ct06_current *)&ct_current)->tank->zone_col] & 1)
        population = (*(AliasType_ct06_current *)&ct_current)->province->first_population;
    else
        population = (*(AliasType_ct06_current *)&ct_current)->province->second_population;
    if ((*(AliasType_ct06_current *)&ct_current)->province->flags & 1) {
        if (population == 0L) prfmsg(ATKFRT2);
        else if (population < 1000L) prfmsg(ATKFRT3);
        else if (population < 10000L) prfmsg(ATKFRT4);
        else if (population < 50000L) prfmsg(ATKFRT5);
        else if (population < 100000L) prfmsg(ATKFRT6);
        else if (population < 500000L) prfmsg(ATKFRT7);
        else if (population < 1000000L) prfmsg(ATKFRT8);
        else if (population < 10000000L) prfmsg(ATKFLD1);
        else prfmsg(ATKFLD1);
    } else {
        if (population == 0L) prfmsg(ATKFLD2);
        else if (population < 1000L) prfmsg(ATKFLD3);
        else if (population < 10000L) prfmsg(ATKFLD4);
        else if (population < 50000L) prfmsg(ATKFLD5);
        else if (population < 100000L) prfmsg(ATKFLD6);
        else if (population < 500000L) prfmsg(ATKFLD7);
        else if (population < 1000000L) prfmsg(ATKFLD8);
        else if (population < 10000000L) prfmsg(ATKDMG1);
        else prfmsg(ATKDMG1);
    }
}

#undef CURRENT_CELL
#undef ct06_fraction
#undef ct06_percent
#undef ct06_text_0aee
#undef ct06_text_0af3
#undef ct06_text_0be0
#undef isalpha
#undef margc
#undef margv
#undef p05_channel
#define margc ct06_argc
#define margv ct06_argv
#define isalpha(c) (ct06_ctype[(unsigned char)(c) + 1] & 12)
#define ct06_percent 100.0F
#define ct06_fraction 0.01
/* Report the current line of sight.
 */
void   cmd_sight(void)
{
    typedef Ct06Player  * AliasType_ct06_current;
    typedef Ct06Player  * AliasType_ct06_other;
    typedef Ct06Weapon AliasType_ct06_weapons;

    int bearing, distance;        /* Result from tank_bearing, Result from tank_distance */
    if (margc != 2 || !isalpha(*margv[1])) {
        prfmsg(HELPSCAN);
        send_to_channel(usrnum);
        return;
    }
    find_session_by_letter(margv[1]);
    if (ct06_other_number < 0) { prfmsg(TARGECMU); send_to_channel(usrnum); return; }
    if ((*(AliasType_ct06_other *)&ct_other)->tank->flags & 1) {
        prfmsg(TARGECMU);
        send_to_channel(usrnum);
        return;
    }
    distance = tank_distance((*(AliasType_ct06_current *)&ct_current)->tank, (*(AliasType_ct06_other *)&ct_other)->tank);
    bearing = tank_bearing((*(AliasType_ct06_current *)&ct_current)->tank, (*(AliasType_ct06_other *)&ct_other)->tank);
    if (((AliasType_ct06_weapons *)&ct_skills)[(*(AliasType_ct06_current *)&ct_current)->tank->fire_control].sight_range < distance) {
        prfmsg(TARGFAIL);
    } else if ((*(AliasType_ct06_other *)&ct_other)->tank->equipment.state.targeting_flags & 2)
        prfmsg(103, (*(AliasType_ct06_other *)&ct_other)->tank->equipment.state.alternate_facing, (*(AliasType_ct06_other *)&ct_other)->tank->speed,
               heading_name((*(AliasType_ct06_other *)&ct_other)->tank->heading));
    else
        prfmsg(103, bearing, (*(AliasType_ct06_other *)&ct_other)->tank->speed,
               heading_name((*(AliasType_ct06_other *)&ct_other)->tank->heading));
    send_to_channel(usrnum);
}

#undef CURRENT_CELL
#undef ct06_fraction
#undef ct06_percent
#undef ct06_text_0aee
#undef ct06_text_0af3
#undef ct06_text_0be0
#undef isalpha
#undef margc
#undef margv
#undef p05_channel
#define margc ct06_argc
#define margv ct06_argv
#define isalpha(c) (ct06_ctype[(unsigned char)(c) + 1] & 12)
#define ct06_percent 100.0F
#define ct06_fraction 0.01
/* Dispatch a short or long range scan.
 */
void   cmd_scan(void)
{
    typedef Ct06Armor AliasType_ct06_armors;
    typedef Ct06Chassis AliasType_ct06_chassis;
    typedef Ct06Player  * AliasType_ct06_current;
    typedef Ct06Player  * AliasType_ct06_other;
    typedef Ct06Shield AliasType_ct06_shields;
    typedef Ct06VehicleType AliasType_ct06_types;
    typedef Ct06Weapon AliasType_ct06_weapons;

    int distance, bearing, damage; /* Distance, Bearing, Base damage per hit */
    if (margc != 2 || !isalpha(*margv[1])) {
        prfmsg(HELPSHI); send_to_channel(usrnum); return;
    }
    if ((*(AliasType_ct06_current *)&ct_current)->tank->fire_control_damage > 0) {
        prfmsg(ECMON, ((AliasType_ct06_weapons *)&ct_skills)[(*(AliasType_ct06_current *)&ct_current)->tank->fire_control].name);
        send_to_channel(usrnum); return;
    }
    if ((*(AliasType_ct06_current *)&ct_current)->tank->equipment.state.status & 2) {
        prfmsg(SCANECMO); send_to_channel(usrnum); return;
    }
    find_session_by_letter(margv[1]);
    if (ct06_other_number < 0 || ((*(AliasType_ct06_other *)&ct_other)->tank->flags & 1)) { prfmsg(TARGECMU); send_to_channel(usrnum); return; }
    if ((*(AliasType_ct06_other *)&ct_other)->tank->flags & 1) {
        prfmsg(TARGECMU); send_to_channel(usrnum); return;
    }
    if ((*(AliasType_ct06_other *)&ct_other)->tank->equipment.state.status & 2) {
        prfmsg(97, (*(AliasType_ct06_other *)&ct_other)->tank->name); send_to_channel(usrnum); return;
    }
    if ((*(AliasType_ct06_other *)&ct_other)->tank->equipment.state.targeting_flags & 2) {
        (*(AliasType_ct06_other *)&ct_other)->tank->equipment.state.targeting_flags &= ~2;
        prfmsg(HOLOSPNT); send_to_channel(ct06_other_number);
    }
    distance = tank_distance((*(AliasType_ct06_current *)&ct_current)->tank, (*(AliasType_ct06_other *)&ct_other)->tank);
    bearing = tank_bearing((*(AliasType_ct06_current *)&ct_current)->tank, (*(AliasType_ct06_other *)&ct_other)->tank);
    if (((AliasType_ct06_weapons *)&ct_skills)[(*(AliasType_ct06_current *)&ct_current)->tank->fire_control].target_range < distance) {
        prfmsg(TARGFAIL);
    } else {
    prfmsg(LRSHEAD, (*(AliasType_ct06_current *)&ct_current)->tank->name);
    send_to_channel(ct06_other_number);
    clrprf();
    damage = (double)(*(AliasType_ct06_other *)&ct_other)->tank->damage / (double)(*(AliasType_ct06_other *)&ct_other)->tank->max_damage * ct06_percent;
    prfmsg(SCANNED, (*(AliasType_ct06_other *)&ct_other)->tank->name, (*(AliasType_ct06_other *)&ct_other)->account, (*(AliasType_ct06_other *)&ct_other)->tank->kills,
           (*(AliasType_ct06_other *)&ct_other)->tank->model == -1 ? ct06_text_0bd6 : ((AliasType_ct06_shields *)&ct_tank_types)[(*(AliasType_ct06_other *)&ct_other)->tank->model].name,
           bearing, ((AliasType_ct06_chassis *)&hulls)[(*(AliasType_ct06_other *)&ct_other)->tank->hull].name, (*(AliasType_ct06_other *)&ct_other)->tank->speed,
           ((AliasType_ct06_armors *)&ct_armors)[(*(AliasType_ct06_other *)&ct_other)->tank->armor].name,
           heading_name((*(AliasType_ct06_other *)&ct_other)->tank->heading), ((AliasType_ct06_types *)&armors)[(*(AliasType_ct06_other *)&ct_other)->tank->chassis].name,
           distance, damage);
    }
    send_to_channel(usrnum);
}

#undef CURRENT_CELL
#undef ct06_fraction
#undef ct06_percent
#undef ct06_text_0aee
#undef ct06_text_0af3
#undef ct06_text_0be0
#undef isalpha
#undef margc
#undef margv
#undef p05_channel
#define margc ct06_argc
#define margv ct06_argv
#define isalpha(c) (ct06_ctype[(unsigned char)(c) + 1] & 12)
#define ct06_percent 100.0F
#define ct06_fraction 0.01
/* Scan the neighboring provinces.
 */
void   cmd_long_range_scan(void)
{
    typedef Ct06Player  * AliasType_ct06_current;
    typedef int AliasType_ct06_extra_players;
    typedef Ct06Player  * AliasType_ct06_players;
    typedef Ct06Weapon AliasType_ct06_weapons;

    int i;
    Ct06Player  *player;          /* Player */
    int distance, bearing;        /* Result from tank_distance, Result from tank_bearing */
    if ((*(AliasType_ct06_current *)&ct_current)->tank->fire_control_damage > 0)
        { prfmsg(ECMON, ((AliasType_ct06_weapons *)&ct_skills)[(*(AliasType_ct06_current *)&ct_current)->tank->fire_control].name); send_to_channel(usrnum); return; }
    else {
        prfmsg(SRSHEAD);
        for (i = 0, player = (*(AliasType_ct06_players *)&ct_sessions); i < nterms + (*(AliasType_ct06_extra_players *)&ct_extra_sessions); ++i, ++player)
            if (player->flags & 1) {
                distance = tank_distance((*(AliasType_ct06_current *)&ct_current)->tank, player->tank);
                bearing = tank_bearing((*(AliasType_ct06_current *)&ct_current)->tank, player->tank);
                prfmsg(102, heading_name(nearest_heading(bearing)), distance);
            }
    }
    send_to_channel(usrnum);
}

#undef CURRENT_CELL
#undef ct06_fraction
#undef ct06_percent
#undef ct06_text_0aee
#undef ct06_text_0af3
#undef ct06_text_0be0
#undef isalpha
#undef margc
#undef margv
#undef p05_channel
#define margc ct06_argc
#define margv ct06_argv
#define isalpha(c) (ct06_ctype[(unsigned char)(c) + 1] & 12)
#define ct06_percent 100.0F
#define ct06_fraction 0.01
/* Scan the current province.
 */
void   cmd_short_range_scan(void)
{
    typedef Ct06Player  * AliasType_ct06_current;
    typedef Ct06Weapon AliasType_ct06_weapons;

    int count;                    /* Result from atol */
    if (margc > 1) {
        if (margc != 2 || !(ct06_ctype[(unsigned char)*margv[1] + 1] & 2)) {
            prfmsg(HELPLRS);
            send_to_channel(usrnum);
            return;
        }
        if ((count = atol(margv[1])) <= 0 || count > 10) {
            prfmsg(NOTENUF, 10);
            send_to_channel(usrnum);
            return;
        }
    } else count = 1;
    if ((*(AliasType_ct06_current *)&ct_current)->tank->fire_control_damage > 0)
        { prfmsg(ECMON, ((AliasType_ct06_weapons *)&ct_skills)[(*(AliasType_ct06_current *)&ct_current)->tank->fire_control].name); send_to_channel(usrnum); return; }
    else {
        prfmsg(LRSLINE, count);
        draw_short_range_scan(count);
    
        send_to_channel(usrnum);
        return;
    }
    
}

#undef CURRENT_CELL
#undef ct06_fraction
#undef ct06_percent
#undef ct06_text_0aee
#undef ct06_text_0af3
#undef ct06_text_0be0
#undef isalpha
#undef margc
#undef margv
#undef p05_channel
#define margc ct06_argc
#define margv ct06_argv
#define isalpha(c) (ct06_ctype[(unsigned char)(c) + 1] & 12)
#define ct06_percent 100.0F
#define ct06_fraction 0.01
extern char nt_pool_411050[];     /* Pooled literal at 411050 */
#define ct06_text_0aee (pool + 0x3a6)
#define ct06_text_0af3 (pool + 0x3ab)
#define ct06_text_0be0 (pool + 0x48c)
/* Produce a scaled radar display.
 */
void   draw_short_range_scan(int scale)
{
    typedef Ct06Player  * AliasType_ct06_current;
    typedef int AliasType_ct06_extra_players;
    typedef Ct06Player  * AliasType_ct06_players;

    int column;                   /* Column */
    int row;                      /* Vertical map coordinate */
    register char *pool = nt_pool_411050; /* Pool */
    Ct06Player *player;           /* Player */
    int width, height, delta_x;   /* Horizontal extent, Vertical extent, Delta x */
    int x_step, origin_x;         /* X step, Origin x */
    volatile int delta_y;         /* Delta y */
    int y_step;                   /* Y step */
    volatile int map_row;         /* Map row */
    int origin_y;                 /* Origin y */
    unsigned char cells[450];     /* Cells */
    row = 0;
    do {
        column = 0;
        do {
            cells[row * 30 + column] = ' ';
            ++column;
        } while (column < 30);
        ++row;
    } while (row < 15);
    width = scale * 15;
    height = scale * 7;
    x_step = width / 15;
    y_step = height / 7;
    origin_x = (*(AliasType_ct06_current *)&ct_current)->tank->prov_col * 30 + (*(AliasType_ct06_current *)&ct_current)->tank->zone_col;
    origin_y = (*(AliasType_ct06_current *)&ct_current)->tank->prov_row * 15 + (*(AliasType_ct06_current *)&ct_current)->tank->zone_row;
    for (column = 0, player = (*(AliasType_ct06_players *)&ct_sessions); column < nterms + (*(AliasType_ct06_extra_players *)&ct_extra_sessions); ++column, ++player) {
        if (player->flags & 1) {
            delta_x = player->tank->prov_col * 30 + player->tank->zone_col - origin_x;
            delta_y = player->tank->prov_row * 15 + player->tank->zone_row - origin_y;
            row = delta_x / x_step + 15;
            map_row = delta_y / y_step + 7;
            if (row < 30 && row > 0 && map_row < 15 && map_row > 0 && !(player->tank->flags & 1))
                cells[map_row * 30 + row] = player->letter;
        }
    }
    prfmsg(BOXBOT);
    row = 0;
    do {
        prf(ct06_text_0aee);
        column = 0;
        do {
            prf(ct06_text_0af3, cells[row * 30 + column]);
            ++column;
        } while (column < 30);
        prf(ct06_text_0be0);
        ++row;
    } while (row < 15);
    prfmsg(NAMED1);
}

#undef CURRENT_CELL
#undef ct06_fraction
#undef ct06_percent
#undef ct06_text_0aee
#undef ct06_text_0af3
#undef ct06_text_0be0
#undef isalpha
#undef margc
#undef margv
#undef p05_channel
#define margc ct06_argc
#define margv ct06_argv
#define isalpha(c) (ct06_ctype[(unsigned char)(c) + 1] & 12)
#define ct06_percent 100.0F
#define ct06_fraction 0.01
/* Choose the map display mode.
 */
void   cmd_display(void)
{
    typedef Ct06Armor AliasType_ct06_armors;
    typedef Ct06Chassis AliasType_ct06_chassis;
    typedef Ct06Player  * AliasType_ct06_current;
    typedef Ct06Gun AliasType_ct06_guns;
    typedef Ct06Shield AliasType_ct06_shields;
    typedef Ct06SystemType AliasType_ct06_systems;
    typedef Ct06VehicleType AliasType_ct06_types;
    typedef Ct06Weapon AliasType_ct06_weapons;

    int i;
    prfmsg(DISPWPNH, (*(AliasType_ct06_current *)&ct_current)->tank->name, (*(AliasType_ct06_current *)&ct_current)->account, (*(AliasType_ct06_current *)&ct_current)->tank->kills,
           (*(AliasType_ct06_current *)&ct_current)->tank->model == -1 ? ct06_text_0bd6 : ((AliasType_ct06_shields *)&ct_tank_types)[(*(AliasType_ct06_current *)&ct_current)->tank->model].name,
           ((AliasType_ct06_chassis *)&hulls)[(*(AliasType_ct06_current *)&ct_current)->tank->hull].name,
           ((AliasType_ct06_armors *)&ct_armors)[(*(AliasType_ct06_current *)&ct_current)->tank->armor].name,
           ((AliasType_ct06_types *)&armors)[(*(AliasType_ct06_current *)&ct_current)->tank->chassis].name,
           ((AliasType_ct06_weapons *)&ct_skills)[(*(AliasType_ct06_current *)&ct_current)->tank->fire_control].name);
    prfmsg(DISPWPN);
    i = 0;
    do {
        if ((*(AliasType_ct06_current *)&ct_current)->tank->weapons[i].flags & 1)
            prfmsg(DISPDEFH, i + 1, ((AliasType_ct06_guns *)&ct_weapons)[(*(AliasType_ct06_current *)&ct_current)->tank->weapons[i].type].name);
        ++i;
    } while (i < 10);
    prfmsg(DISPDEF);
    i = 0;
    do {
        if ((*(AliasType_ct06_current *)&ct_current)->tank->equipment.systems[i].flags & 1)
            prfmsg(SYSNOTIN, ((AliasType_ct06_systems *)&ct_cloak)[i].code, ((AliasType_ct06_systems *)&ct_cloak)[i].name);
        ++i;
    } while (i < 10);
    send_to_channel(usrnum);
}

#undef CURRENT_CELL
#undef ct06_fraction
#undef ct06_percent
#undef ct06_text_0aee
#undef ct06_text_0af3
#undef ct06_text_0be0
#undef isalpha
#undef margc
#undef margv
#undef p05_channel
#define margc ct06_argc
#define margv ct06_argv
#define isalpha(c) (ct06_ctype[(unsigned char)(c) + 1] & 12)
#define ct06_percent 100.0F
#define ct06_fraction 0.01
/* Report the weapons and current firing solution.
 */
void   cmd_fire_control_report(void)
{
    typedef char AliasType_ct06_buffer;
    typedef Ct06Player  * AliasType_ct06_current;
    typedef Ct06Gun AliasType_ct06_guns;
    typedef Ct06Player  * AliasType_ct06_other;
    typedef Ct06Player  * AliasType_ct06_players;
    typedef Ct06Terrain AliasType_ct06_terrain;

    int i, terrain;               /* Terrain */
    Ct06Gun *guns = ((AliasType_ct06_guns *)&ct_weapons); /* Guns */
    setmem(((AliasType_ct06_buffer *)&event_text), 80, 0);
    if ((*(AliasType_ct06_current *)&ct_current)->target_type == 1) {
        sprintf(((AliasType_ct06_buffer *)&event_text), ct06_text_0be3);
        prfmsg(FCR1B, ((AliasType_ct06_buffer *)&event_text), ct06_text_0be8, 0);
    } else if ((*(AliasType_ct06_current *)&ct_current)->target_type == 2) {
        (*(AliasType_ct06_other *)&ct_other) = (*(AliasType_ct06_players *)&ct_sessions) + (*(AliasType_ct06_current *)&ct_current)->target;
        terrain = (*(AliasType_ct06_other *)&ct_other)->province->cells[(*(AliasType_ct06_other *)&ct_other)->tank->zone_row * 30 + (*(AliasType_ct06_other *)&ct_other)->tank->zone_col];
        sprintf(((AliasType_ct06_buffer *)&event_text), ct06_text_0af3, (unsigned char)(*(AliasType_ct06_other *)&ct_other)->letter);
        prfmsg(FCR1B, ((AliasType_ct06_buffer *)&event_text), ((AliasType_ct06_terrain *)&ct_terrain)[terrain].name,
               terrain_cover((CtActor  *)(*(AliasType_ct06_other *)&ct_other)));
    } else if ((*(AliasType_ct06_current *)&ct_current)->target_type == 3) {
        sprintf(((AliasType_ct06_buffer *)&event_text), ct06_text_0bd3, (*(AliasType_ct06_current *)&ct_current)->target);
        prfmsg(FCR1C, ((AliasType_ct06_buffer *)&event_text));
    } else if ((*(AliasType_ct06_current *)&ct_current)->target_type == 6) {
        sprintf(((AliasType_ct06_buffer *)&event_text), ct06_text_0bca, (*(AliasType_ct06_current *)&ct_current)->aim_prov_row, (*(AliasType_ct06_current *)&ct_current)->aim_prov_col,
                (*(AliasType_ct06_current *)&ct_current)->aim_zone_row, (*(AliasType_ct06_current *)&ct_current)->aim_zone_col);
        prfmsg(FCR2A, ((AliasType_ct06_buffer *)&event_text));
    }
    i = 0;
    do {
        if ((*(AliasType_ct06_current *)&ct_current)->tank->weapons[i].flags & 1) {
            if ((*(AliasType_ct06_current *)&ct_current)->tank->weapons[i].damage > 0)
                prfmsg(FCR2B, i + 1, guns[(*(AliasType_ct06_current *)&ct_current)->tank->weapons[i].type].name);
            else if ((*(AliasType_ct06_current *)&ct_current)->tank->weapons[i].load_timer > 0)
                prfmsg(FCR2C, i + 1, guns[(*(AliasType_ct06_current *)&ct_current)->tank->weapons[i].type].name,
                       (*(AliasType_ct06_current *)&ct_current)->tank->weapons[i].ammo);
            else
                prfmsg(FCR2D, i + 1, guns[(*(AliasType_ct06_current *)&ct_current)->tank->weapons[i].type].name,
                       (*(AliasType_ct06_current *)&ct_current)->tank->weapons[i].ammo);
        }
        if ((*(AliasType_ct06_current *)&ct_current)->tank->weapons[i].flags & 4)
            prfmsg(DCRHEAD, i + 1, (*(AliasType_ct06_current *)&ct_current)->tank->weapons[i].ammo);
        ++i;
    } while (i < 10);
    send_to_channel(usrnum);
}

#undef CURRENT_CELL
#undef ct06_fraction
#undef ct06_percent
#undef ct06_text_0aee
#undef ct06_text_0af3
#undef ct06_text_0be0
#undef isalpha
#undef margc
#undef margv
#undef p05_channel
#define margc ct06_argc
#define margv ct06_argv
#define isalpha(c) (ct06_ctype[(unsigned char)(c) + 1] & 12)
#define ct06_percent 100.0F
#define ct06_fraction 0.01
/* Report damage to the tank and its equipment.
 */
void   cmd_damage_report(void)
{
    typedef char AliasType_ct06_buffer;
    typedef Ct06Player  * AliasType_ct06_current;
    typedef Ct06SystemType AliasType_ct06_systems;
    typedef Ct06VehicleType AliasType_ct06_types;
    typedef Ct06Weapon AliasType_ct06_weapons;

    int i, damage;                /* Base damage per hit */
    char *buffer = ((AliasType_ct06_buffer *)&event_text); /* Working data buffer */
    prfmsg(DCRHULL);
    prfmsg(DCROK);
    i = 0;
    do {
        if ((*(AliasType_ct06_current *)&ct_current)->tank->equipment.systems[i].flags & 1) {
            setmem(buffer, 80, 0);
            if (i == 2)
                sprintf(buffer, ct06_text_0bec,
                        heat_text((*(AliasType_ct06_current *)&ct_current)->tank->equipment.systems[i].ammo),
                        (*(AliasType_ct06_current *)&ct_current)->tank->equipment.systems[i].load_timer);
            if ((*(AliasType_ct06_current *)&ct_current)->tank->equipment.systems[i].damage > 0)
                prfmsg(DCRACTV, ((AliasType_ct06_systems *)&ct_cloak)[i].code,
                       damage_text((*(AliasType_ct06_current *)&ct_current)->tank->equipment.systems[i].damage),
                       (*(AliasType_ct06_current *)&ct_current)->tank->equipment.systems[i].damage);
            else if ((*(AliasType_ct06_current *)&ct_current)->tank->equipment.systems[i].flags & 2)
                prfmsg(DCRREADY, ((AliasType_ct06_systems *)&ct_cloak)[i].code, buffer);
            else if ((*(AliasType_ct06_current *)&ct_current)->tank->equipment.systems[i].flags & 8)
                prfmsg(DCRDONE, ((AliasType_ct06_systems *)&ct_cloak)[i].code, buffer);
            else
                prfmsg(DCRDES, ((AliasType_ct06_systems *)&ct_cloak)[i].code, buffer);
        }
        if ((*(AliasType_ct06_current *)&ct_current)->tank->equipment.systems[i].flags & 4)
            prfmsg(DCRCHG, ((AliasType_ct06_systems *)&ct_cloak)[i].code);
        ++i;
    } while (i < 10);
    if ((*(AliasType_ct06_current *)&ct_current)->tank->fire_control_damage > 0)
        prfmsg(DCRDMGD, ((AliasType_ct06_weapons *)&ct_skills)[(*(AliasType_ct06_current *)&ct_current)->tank->fire_control].name,
               damage_text((*(AliasType_ct06_current *)&ct_current)->tank->fire_control_damage), (*(AliasType_ct06_current *)&ct_current)->tank->fire_control_damage);
    else
        prfmsg(DCRNOTOK, ((AliasType_ct06_weapons *)&ct_skills)[(*(AliasType_ct06_current *)&ct_current)->tank->fire_control].name);
    if ((*(AliasType_ct06_current *)&ct_current)->tank->chassis_damage > 0)
        prfmsg(DCRDMGD, ((AliasType_ct06_types *)&armors)[(*(AliasType_ct06_current *)&ct_current)->tank->chassis].name,
               damage_text((*(AliasType_ct06_current *)&ct_current)->tank->chassis_damage), (*(AliasType_ct06_current *)&ct_current)->tank->chassis_damage);
    else
        prfmsg(DCRNOTOK, ((AliasType_ct06_types *)&armors)[(*(AliasType_ct06_current *)&ct_current)->tank->chassis].name);
    damage = (double)(*(AliasType_ct06_current *)&ct_current)->tank->damage / (double)(*(AliasType_ct06_current *)&ct_current)->tank->max_damage * ct06_percent;
    prfmsg(DCRHEAD1, 100 - damage);
    send_to_channel(usrnum);
}

#undef CURRENT_CELL
#undef ct06_fraction
#undef ct06_percent
#undef ct06_text_0aee
#undef ct06_text_0af3
#undef ct06_text_0be0
#undef isalpha
#undef margc
#undef margv
#undef p05_channel
/* Damage text.
 */
char  *   damage_text(int value)
{
    char  *description;           /* Description */
    if (value < 5) description = (char *)nt_text_411512;
    else if (value < 10) description = (char *)nt_text_411518;
    else if (value < 15) description = (char *)nt_text_411521;
    else if (value < 20) description = (char *)nt_text_411527;
    else description = (char *)ct_critical;
    return description;
}

#undef CURRENT_CELL
#undef ct06_fraction
#undef ct06_percent
#undef ct06_text_0aee
#undef ct06_text_0af3
#undef ct06_text_0be0
#undef isalpha
#undef margc
#undef margv
#undef p05_channel
/* Heat text.
 */
char  *   heat_text(int value)
{
    char  *description;           /* Description */
    if (value < 5) description = (char *)nt_text_411537;
    else if (value < 10) description = (char *)nt_text_41153c;
    else if (value < 15) description = (char *)nt_text_411543;
    else if (value < 28) description = (char *)nt_text_411548;
    else if (value < 30) description = ct_critical;
    else description = (char *)nt_text_41154c;
    return description;
}

#undef CURRENT_CELL
#undef ct06_fraction
#undef ct06_percent
#undef ct06_text_0aee
#undef ct06_text_0af3
#undef ct06_text_0be0
#undef isalpha
#undef margc
#undef margv
#undef p05_channel
/* Report incoming missiles.
 */
void   cmd_incoming_report(void)
{
    typedef CtActor07  * AliasType_current_actor;
    typedef CtStockType AliasType_stock_types;

    int type;                     /* Type */
    int i;
    int any;                      /* Any */
    prfmsg(ICR2);
    i = 0;
    any = 0;
    for (; i < 10; ++i) {
        if ((type = ct_current->incoming[i].weapon) > 0) {
            prfmsg(ICR3, ((AliasType_stock_types *)&ct_weapons)[type].name,
                   ct_current->incoming[i].quantity,
                   ct_current->incoming[i].quantity / ((AliasType_stock_types *)&ct_weapons)[type].speed);
            any = 1;
        }
    }
    if (!any) prfmsg(SHISOME);
    send_to_channel(usrnum);
}

#undef CURRENT_CELL
#undef ct06_fraction
#undef ct06_percent
#undef ct06_text_0aee
#undef ct06_text_0af3
#undef ct06_text_0be0
#undef isalpha
#undef margc
#undef margv
#undef p05_channel
/* Report the tank heading, speed and position.
 */
void   cmd_helm(void)
{
    typedef CtActor07  * AliasType_current_actor;
    typedef char AliasType_heading_note;
    typedef char AliasType_speed_note;
    typedef CtTerrain07 AliasType_terrain_types;

    unsigned char terrain;        /* Terrain */
    setmem(((AliasType_heading_note *)&event_text), 80, 0);
    setmem(((AliasType_speed_note *)&ct06_buffer2), 80, 0);
    if (ct_current->tank->heading != ct_current->tank->new_heading)
        sprintf(((AliasType_heading_note *)&event_text), fmt_heading, heading_name(ct_current->tank->new_heading));
    if (ct_current->tank->speed < ct_current->tank->new_speed)
        sprintf(((AliasType_speed_note *)&ct06_buffer2), fmt_slower, ct_current->tank->new_speed);
    else if (ct_current->tank->speed > ct_current->tank->new_speed)
        sprintf(((AliasType_speed_note *)&ct06_buffer2), fmt_faster, ct_current->tank->new_speed);
    else if (ct_current->tank->flags & 1)
        sprintf(((AliasType_speed_note *)&ct06_buffer2), fmt_stopped);
    terrain = ct_current->province->terrain[ct_current->tank->zone_row * 30 + ct_current->tank->zone_col];
    prfmsg(104, heading_name(ct_current->tank->heading), ((AliasType_heading_note *)&event_text),
           ct_current->tank->speed, ((AliasType_speed_note *)&ct06_buffer2),
           ct_current->tank->prov_row, ct_current->tank->prov_col,
           ct_current->tank->zone_row, ct_current->tank->zone_col,
           ((AliasType_terrain_types *)&ct_terrain)[terrain].name, terrain_cover((CtActor  *)ct_current));
    send_to_channel(usrnum);
}

#undef CURRENT_CELL
#undef ct06_fraction
#undef ct06_percent
#undef ct06_text_0aee
#undef ct06_text_0af3
#undef ct06_text_0be0
#undef isalpha
#undef margc
#undef margv
#undef p05_channel
/* Start repairs on damaged equipment.
 */
void   cmd_repair(void)
{
    typedef CtActor07  * AliasType_current_actor;

    int i;
    if (strncmp(ct_current->province->owner, ct_user_name, 30)) { prfmsg(BUILALR1); send_to_channel(usrnum); return; }
    else if (ct_current->tank->speed > 0 || ct_current->tank->new_speed > 0)
        { prfmsg(REPNONO); send_to_channel(usrnum); return; }
    else if (ct_current->combat_timer > 0) { prfmsg(REPBEGN); send_to_channel(usrnum); return; }
    else if ((ct_current->province->buildings[ct_current->tank->zone_row * 30 + ct_current->tank->zone_col] & 2) ||
             (ct_current->province->buildings[ct_current->tank->zone_row * 30 + ct_current->tank->zone_col] & 1)) {
        for (i = 0; i < 10; ++i)
            if (ct_current->tank->systems[i].flags & 2)
                ct_current->tank->systems[i].flags &= ~2;
        ct_current->tank->flags |= 1;
        prfmsg(REPLOADE);
    
    } else prfmsg(INVPCT1);
    send_to_channel(usrnum);
    
}

#undef CURRENT_CELL
#undef ct06_fraction
#undef ct06_percent
#undef ct06_text_0aee
#undef ct06_text_0af3
#undef ct06_text_0be0
#undef isalpha
#undef margc
#undef margv
#undef p05_channel
/* Load or recharge a weapon bank.
 */
void   cmd_load(void)
{
    typedef void  * AliasType_ct_btv;
    typedef CtActor07  * AliasType_current_actor;
    typedef short AliasType_map_key;
    typedef CtStockType AliasType_stock_types;

    int type;                     /* Type */
    int slot;                     /* Result from atoi */
    if (margc != 3 || (_ctype[(unsigned char)ct_margv[2][0] + 1] & 12)) { prfmsg(HELPFCR); send_to_channel(usrnum); return; }
    else if (!(ct_current->tank->flags & 1)) { prfmsg(DROPPED); send_to_channel(usrnum); return; }
    else {
        slot = atoi(ct_margv[2]) - 1;
        if (slot < 0 || slot >= 10) { prfmsg(BANKEMTY, 10); send_to_channel(usrnum); return; }
        else if ((type = ct_current->tank->weapons[slot].type) < 0) { prfmsg(BANKRELO); send_to_channel(usrnum); return; }
        else if (!(ct_current->tank->weapons[slot].flags & 1)) { prfmsg(BANKRELO); send_to_channel(usrnum); return; }
        else if (!(((AliasType_stock_types *)&ct_weapons)[type].flags & 16)) { prfmsg(LOADNONK); send_to_channel(usrnum); return; }
        else if (!(ct_current->account->flags & 1)) { prfmsg(LOADNUKE); send_to_channel(usrnum); return; }
        else {
            setbtv((*(AliasType_ct_btv *)&ct_maps));
            ((AliasType_map_key *)&p05_key)[0] = ct_current->tank->prov_row;
            ((AliasType_map_key *)&p05_key)[1] = ct_current->tank->prov_col;
            if (!obtbtv(ct_current->province, ((AliasType_map_key *)&p05_key), 0, 5)) { prf(missing_map); send_to_channel(usrnum); return; }
            else if (ct_current->province->nukes <= 0) { prfmsg(LOADLOSS); send_to_channel(usrnum); return; }
            else {
                ++ct_current->tank->weapons[slot].value;
                --ct_current->province->nukes;
                updbtv(ct_current->province);
                prfmsg(ICR1);
            }
        
        send_to_channel(usrnum);
        return;
    }
    
        
    }
    
}

#undef CURRENT_CELL
#undef ct06_fraction
#undef ct06_percent
#undef ct06_text_0aee
#undef ct06_text_0af3
#undef ct06_text_0be0
#undef isalpha
#undef margc
#undef margv
#undef p05_channel
/* List equipment available in the factory.
 */
void   cmd_list(void)
{
    if (margc != 2) { prfmsg(HELPADD); send_to_channel(usrnum); return; }
    else {
        switch (tolower((unsigned char)ct_margv[1][0])) {
        case 'w': prfmsg(WPNLIST2); break;
        case 'd': prfmsg(DEFSYS2); break;
        case 'h': prfmsg(HULL2); break;
        case 'a': prfmsg(ARMOR2); break;
        case 'c': prfmsg(CHASSIS2); break;
        case 'f': prfmsg(FIRECNT2); break;
        default: prfmsg(HELPADD); break;
        }
    
        send_to_channel(usrnum);
        return;
    }
    
}

#undef CURRENT_CELL
#undef ct06_fraction
#undef ct06_percent
#undef ct06_text_0aee
#undef ct06_text_0af3
#undef ct06_text_0be0
#undef isalpha
#undef margc
#undef margv
#undef p05_channel
/* Buy and fit equipment in the factory.
 */
void   cmd_add(void)
{
    typedef CtArmorType AliasType_armor_types;
    typedef CtActor07  * AliasType_current_actor;
    typedef CtDriveType AliasType_drive_types;
    typedef CtArmorType AliasType_engine_types;
    typedef CtEquipmentType AliasType_equipment_types;
    typedef CtFuelType AliasType_fuel_types;
    typedef long AliasType_purchase_limit;
    typedef CtStockType AliasType_stock_types;

    int type;                     /* Result from atoi */
    int slot;                     /* Slot */
    if (margc != 3 || (_ctype[(unsigned char)ct_margv[2][0] + 1] & 12)) { prfmsg(HELPDROP); send_to_channel(usrnum); return; }
    else if (!(ct_current->tank->flags & 1)) { prfmsg(DROPPED); send_to_channel(usrnum); return; }
    else if (ct_current->account->debt >= (*(AliasType_purchase_limit *)&ct_credit_limit))
        { prfmsg(SELFUST, format_number((*(AliasType_purchase_limit *)&ct_credit_limit))); send_to_channel(usrnum); return; }
    else {
        type = atoi(ct_margv[2]) - 1;
        switch (tolower((unsigned char)ct_margv[1][0])) {
        case 'w':
            if (can_buy_weapon(type)) {
                for (slot = 0; slot < 10; ++slot)
                    if (!(ct_current->tank->weapons[slot].flags & 1)) break;
                ct_current->account->cash -= ((AliasType_stock_types *)&ct_weapons)[type].price;
                install_weapon(type, slot);
            }
            break;
        case 'd':
            if (can_buy_system(type)) {
                ct_current->account->cash -= ((AliasType_equipment_types *)&ct_cloak)[type].price;
                install_system(type);
            }
            break;
        case 'h':
            if (can_buy_hull(type)) {
                ct_current->account->cash -= ((AliasType_drive_types *)&hulls)[type].price;
                install_hull(type);
            }
            break;
        case 'a':
            prfmsg(ARMOR2);
            if (can_buy_armor(type)) {
                ct_current->account->cash -= ((AliasType_armor_types *)&ct_armors)[type].price;
                install_armor(type);
            }
            break;
        case 'c':
            prfmsg(CHASSIS2);
            if (can_buy_chassis(type)) {
                ct_current->account->cash -= ((AliasType_engine_types *)&armors)[type].price;
                install_chassis(type);
            }
            break;
        case 'f':
            prfmsg(FIRECNT2);
            if (can_buy_fire_control(type)) {
                ct_current->account->cash -= ((AliasType_fuel_types *)&ct_skills)[type].price;
                install_fire_control(type);
            }
            break;
        default: prfmsg(HELPDROP); break;
        }
    
        send_to_channel(usrnum);
        return;
    }
    
}

#undef CURRENT_CELL
#undef ct06_fraction
#undef ct06_percent
#undef ct06_text_0aee
#undef ct06_text_0af3
#undef ct06_text_0be0
#undef isalpha
#undef margc
#undef margv
#undef p05_channel
/* Remove fitted equipment.
 */
void   cmd_drop(void)
{
    typedef CtActor07  * AliasType_current_actor;

    int slot;                     /* Result from atoi */
    if (margc != 2 || (_ctype[(unsigned char)ct_margv[1][0] + 1] & 12))
        { prfmsg(HELPRPT); send_to_channel(usrnum); return; }
    else if (!(ct_current->tank->flags & 1)) {
        prfmsg(DROPPED);
    
        send_to_channel(usrnum);
        return;
    } else {
        slot = atoi(ct_margv[1]) - 1;
        if (slot < 0 || slot >= 10) { prfmsg(BANKEMTY, 10); send_to_channel(usrnum); return; }
        else if (ct_current->tank->weapons[slot].flags & 1) {
            ct_current->tank->weapons[slot].flags &= ~1;
            prfmsg(NOTDROP, slot + 1);
        } else prfmsg(REPNOPE, slot + 1);
    
        send_to_channel(usrnum);
        return;
    }
    
}

#undef CURRENT_CELL
#undef ct06_fraction
#undef ct06_percent
#undef ct06_text_0aee
#undef ct06_text_0af3
#undef ct06_text_0be0
#undef isalpha
#undef margc
#undef margv
#undef p05_channel
#define CURRENT_CELL (ct_current->province->buildings[ct_current->tank->zone_row * 30 + ct_current->tank->zone_col])
/* Build a capital or factory in this zone.
 */
void   cmd_build(void)
{
    typedef void  * AliasType_ct_btv;
    typedef CtActor07  * AliasType_current_actor;
    typedef long AliasType_first_site_fee;
    typedef short AliasType_map_key;
    typedef long AliasType_second_site_fee;
    typedef int AliasType_site_limit;

    setbtv((*(AliasType_ct_btv *)&ct_maps));
    ((AliasType_map_key *)&p05_key)[0] = ct_current->tank->prov_row;
    ((AliasType_map_key *)&p05_key)[1] = ct_current->tank->prov_col;
    if (!obtbtv(ct_current->province, ((AliasType_map_key *)&p05_key), 0, 5)) { prfmsg(ENTPROV); send_to_channel(usrnum); return; }
    else if (margc != 2) { prfmsg(HELPREMV); send_to_channel(usrnum); return; }
    else if (in_neutral_zone((CtActor  *)ct_current)) { prfmsg(DISMCAP); send_to_channel(usrnum); return; }
    else if (sameas(ct_margv[1], token_first_site)) {
        if (ct_current->province->owner[0] == 0 || !strncmp(ct_current->province->owner, ct_user_name, 30)) {
            if (!count_buildings(1)) {
                if (CURRENT_CELL & 2) prfmsg(BUILALR2);
                else if (ct_current->account->cash >= (*(AliasType_first_site_fee *)&ct_capital_cost) || !(ct_current->account->flags & 2)) {
                    CURRENT_CELL |= 1;
                    stzcpy(ct_current->province->owner, ct_user_name, 30);
                    updbtv(ct_current->province);
                    if (!(ct_current->account->flags & 2)) {
                        prfmsg(BUILDFAC, free_site_text);
                        ct_current->account->flags |= 2;
                    } else {
                        prfmsg(BUILDFAC, format_number((*(AliasType_first_site_fee *)&ct_capital_cost)));
                        ct_current->account->cash -= (*(AliasType_first_site_fee *)&ct_capital_cost);
                    }
                } else prfmsg(BLDNOTNZ, format_number((*(AliasType_first_site_fee *)&ct_capital_cost)));
            } else prfmsg(BLDNOTEN);
        } else prfmsg(BUILALR1);
    } else if (sameas(ct_margv[1], token_second_site)) {
        if (!strcmp(ct_current->province->owner, ct_user_name)) {
            if (count_buildings(2) < (*(AliasType_site_limit *)&ct_max_factories)) {
                if ((CURRENT_CELL & 2) || (CURRENT_CELL & 1)) prfmsg(BUILALR2);
                else if (ct_current->account->cash > (*(AliasType_second_site_fee *)&ct_factory_cost)) {
                    CURRENT_CELL |= 2;
                    updbtv(ct_current->province);
                    prfmsg(BUILDMAX, format_number((*(AliasType_second_site_fee *)&ct_factory_cost)));
                    ct_current->account->cash -= (*(AliasType_second_site_fee *)&ct_factory_cost);
                } else prfmsg(BLDNOTNZ, format_number((*(AliasType_second_site_fee *)&ct_factory_cost)));
            } else prfmsg(BUILNOTU, (*(AliasType_site_limit *)&ct_max_factories));
        } else prfmsg(BUILALR1);
    } else prfmsg(HELPREMV);
    send_to_channel(usrnum);
    
}

#undef CURRENT_CELL
#undef ct06_fraction
#undef ct06_percent
#undef ct06_text_0aee
#undef ct06_text_0af3
#undef ct06_text_0be0
#undef isalpha
#undef margc
#undef margv
#undef p05_channel
#define CURRENT_CELL (ct_current->province->buildings[ct_current->tank->zone_row * 30 + ct_current->tank->zone_col])
/* Remove the capital or factory in this zone.
 */
void   cmd_remove(void)
{
    typedef void  * AliasType_ct_btv;
    typedef CtActor07  * AliasType_current_actor;
    typedef short AliasType_map_key;

    setbtv((*(AliasType_ct_btv *)&ct_maps));
    ((AliasType_map_key *)&p05_key)[0] = ct_current->tank->prov_row;
    ((AliasType_map_key *)&p05_key)[1] = ct_current->tank->prov_col;
    if (!obtbtv(ct_current->province, ((AliasType_map_key *)&p05_key), 0, 5)) { prfmsg(ENTPROV); send_to_channel(usrnum); return; }
    else if (strncmp(ct_current->province->owner, ct_user_name, 30)) { prfmsg(BUILALR1); send_to_channel(usrnum); return; }
    else if (CURRENT_CELL & 1) {
        CURRENT_CELL &= ~1;
        setmem(ct_current->province->owner, 30, 0);
        updbtv(ct_current->province);
        prfmsg(DISMFAC);
    } else if (CURRENT_CELL & 2) {
        CURRENT_CELL &= ~2;
        updbtv(ct_current->province);
        prfmsg(DISMNOT);
    } else prfmsg(INVPCT1);
    send_to_channel(usrnum);
    
}

#undef CURRENT_CELL
#undef ct06_fraction
#undef ct06_percent
#undef ct06_text_0aee
#undef ct06_text_0af3
#undef ct06_text_0be0
#undef isalpha
#undef margc
#undef margv
#undef p05_channel
#define CURRENT_CELL (ct_current->province->buildings[ct_current->tank->zone_row * 30 + ct_current->tank->zone_col])
/* Set province production, taxation and troop orders.
 */
void   cmd_set(void)
{
    typedef void  * AliasType_ct_btv;
    typedef CtActor07  * AliasType_current_actor;
    typedef short AliasType_map_key;

    long amount;                  /* Result from atol */
    int value;                    /* Result from atoi */
    setbtv((*(AliasType_ct_btv *)&ct_maps));
    ((AliasType_map_key *)&p05_key)[0] = ct_current->tank->prov_row;
    ((AliasType_map_key *)&p05_key)[1] = ct_current->tank->prov_col;
    do {
    if (!obtbtv(ct_current->province, ((AliasType_map_key *)&p05_key), 0, 5)) { prfmsg(ENTPROV); send_to_channel(usrnum); return; }
    else if (margc != 3 || !((unsigned char)_ctype[(unsigned char)ct_margv[2][0] + 1] & 2)) { prfmsg(HELPSEND); send_to_channel(usrnum); return; }
    else if (strncmp(ct_current->province->owner, ct_user_name, 30)) { prfmsg(BUILALR1); send_to_channel(usrnum); return; }
    else {
        if (sameto(ct_margv[1], token_amount)) {
            amount = atol(ct_margv[2]);
            if (amount < 0) { prfmsg(HELPSEND); send_to_channel(usrnum); return; }
        } else {
            value = atoi(ct_margv[2]);
            if (value < 0 || value > 100) { prfmsg(NOTENUF, 100); send_to_channel(usrnum); return; }
        }
        if (sameto(ct_margv[1], token_farming)) {
            if (ct_current->province->refining_labor + ct_current->province->mining_labor + value > 100)
                { prfmsg(SETDONE); send_to_channel(usrnum); return; }
            else { ct_current->province->farming_labor = value; }
        } else if (sameto(ct_margv[1], token_refining)) {
            if (ct_current->province->farming_labor + ct_current->province->mining_labor + value > 100)
                { prfmsg(SETDONE); send_to_channel(usrnum); return; }
            else { ct_current->province->refining_labor = value; }
        } else if (sameto(ct_margv[1], token_mining)) {
            if (ct_current->province->farming_labor + ct_current->province->refining_labor + value > 100)
                { prfmsg(SETDONE); send_to_channel(usrnum); return; }
            else { ct_current->province->mining_labor = value; }
        } else if (sameto(ct_margv[1], token_growth)) {
            ct_current->province->growth_rate = value;
        } else if (sameto(ct_margv[1], token_tax)) {
            ct_current->province->tax_rate = value;
        } else if (sameto(ct_margv[1], token_levy)) {
            ct_current->province->levy_rate = value;
        } else if (sameto(ct_margv[1], token_amount)) {
            ct_current->province->max_troops = amount;
        } else if (sameto(ct_margv[1], token_guard)) {
            ct_current->province->guard_percent = value;
        } else if (sameto(ct_margv[1], token_formation)) {
            if (value == 1) { ct_current->province->orders |= 1; }
            else if (value == 2) { ct_current->province->orders &= ~1; }
            else { prfmsg(NOTENUF, 2); send_to_channel(usrnum); return; }
        } else if (sameto(ct_margv[1], token_attack_mode)) {
            if (value == 1) { ct_current->province->orders &= ~2; }
            else if (value == 2) { ct_current->province->orders |= 2; }
            else { prfmsg(NOTENUF, 2); send_to_channel(usrnum); return; }
        } else { prfmsg(HELPSEND); send_to_channel(usrnum); return; }
        updbtv(ct_current->province);
        prfmsg(PVLHEAD);
    }
    } while (0);
    send_to_channel(usrnum);
}

#undef CURRENT_CELL
#undef ct06_fraction
#undef ct06_percent
#undef ct06_text_0aee
#undef ct06_text_0af3
#undef ct06_text_0be0
#undef isalpha
#undef margc
#undef margv
#undef p05_channel
/* Control electronic countermeasures.
 */
void   cmd_ecm(void)
{
    typedef CtActor07  * AliasType_current_actor;
    typedef CtEquipmentType AliasType_equipment_types;

    if (!(ct_current->tank->systems[3].flags & 1)) {
        prfmsg(SYSDAMGD); send_to_channel(usrnum);
    } else if (ct_current->tank->systems[3].flags & 4) {
        prfmsg(SYSON); send_to_channel(usrnum);
    } else if (ct_current->tank->systems[3].damage > 0) {
        prfmsg(SYSDESTD); send_to_channel(usrnum);
    } else {
        if (ct_current->tank->systems[3].flags & 2) {
            ct_current->tank->systems[3].flags &= ~2;
            prfmsg(SYSCHARG, ((AliasType_equipment_types *)&ct_cloak)[3].name);
            send_to_channel(usrnum);
            prfmsg(HOLOGONE);
            send_to_others_in_province(ct_current->tank->prov_row, ct_current->tank->prov_col);
            return;
        } else {
            ct_current->tank->systems[3].flags |= 2;
            prfmsg(SYSOFF, ((AliasType_equipment_types *)&ct_cloak)[3].name);
            if (ct_current->tank->systems[4].flags & 2) {
                ct_current->tank->systems[4].flags &= ~2;
                prfmsg(HOLOSPNT);
            }
            send_to_channel(usrnum);
            prfmsg(ECMOFF);
        }
        send_to_others_in_province(ct_current->tank->prov_row,
                         ct_current->tank->prov_col);
    }
}

#undef CURRENT_CELL
#undef ct06_fraction
#undef ct06_percent
#undef ct06_text_0aee
#undef ct06_text_0af3
#undef ct06_text_0be0
#undef isalpha
#undef margc
#undef margv
#undef p05_channel
/* Control the anti-missile system.
 */
void   cmd_antimissile(void)
{
    typedef CtActor07  * AliasType_current_actor;
    typedef CtEquipmentType AliasType_equipment_types;

    if (!(ct_current->tank->systems[2].flags & 1)) { prfmsg(SYSDAMGD); send_to_channel(usrnum); return; }
    else if (ct_current->tank->systems[2].flags & 4) { prfmsg(SYSON); send_to_channel(usrnum); return; }
    else if (ct_current->tank->systems[2].damage > 0) { prfmsg(SYSDESTD); send_to_channel(usrnum); return; }
    else if (ct_current->tank->systems[2].value >= 30) { prfmsg(GIVENOTU); send_to_channel(usrnum); return; }
    else if (ct_current->tank->systems[2].flags & 2) {
        ct_current->tank->systems[2].flags &= ~2;
        prfmsg(SYSCHARG, ((AliasType_equipment_types *)&ct_cloak)[2].name);
    
        send_to_channel(usrnum);
        return;
    } else {
        ct_current->tank->systems[2].flags |= 2;
        prfmsg(SYSOFF, ((AliasType_equipment_types *)&ct_cloak)[2].name);
    
        send_to_channel(usrnum);
        return;
    }
    
}

#undef CURRENT_CELL
#undef ct06_fraction
#undef ct06_percent
#undef ct06_text_0aee
#undef ct06_text_0af3
#undef ct06_text_0be0
#undef isalpha
#undef margc
#undef margv
#undef p05_channel
/* Control the hologram system.
 */
void   cmd_hologram(void)
{
    typedef CtActor07  * AliasType_current_actor;
    typedef CtEquipmentType AliasType_equipment_types;

    if (!(ct_current->tank->systems[4].flags & 1)) { prfmsg(SYSDAMGD); send_to_channel(usrnum); return; }
    else if (ct_current->tank->systems[4].flags & 4) { prfmsg(SYSON); send_to_channel(usrnum); return; }
    else if (ct_current->tank->systems[4].flags & 8) { prfmsg(CHASDAMG); send_to_channel(usrnum); return; }
    else if (ct_current->tank->systems[4].damage > 0) { prfmsg(SYSDESTD); send_to_channel(usrnum); return; }
    else if (ct_current->tank->systems[4].flags & 2) {
        ct_current->tank->systems[4].flags &= ~2;
        prfmsg(SYSCHARG, ((AliasType_equipment_types *)&ct_cloak)[4].name);
    
        send_to_channel(usrnum);
        return;
    } else if (ct_current->tank->systems[3].flags & 2) { prfmsg(HOLOSPNT); send_to_channel(usrnum); return; }
    else {
        ct_current->tank->systems[4].flags |= 2;
        ct_current->tank->systems[4].value = rand() % 361;
        prfmsg(SYSOFF, ((AliasType_equipment_types *)&ct_cloak)[4].name);
    
        send_to_channel(usrnum);
        return;
    }
    
}

#undef CURRENT_CELL
#undef ct06_fraction
#undef ct06_percent
#undef ct06_text_0aee
#undef ct06_text_0af3
#undef ct06_text_0be0
#undef isalpha
#undef margc
#undef margv
#undef p05_channel
/* Control the shield.
 */
void   cmd_shield(void)
{
    typedef CtActor07  * AliasType_current_actor;
    typedef CtEquipmentType AliasType_equipment_types;

    if (!(ct_current->tank->systems[0].flags & 1)) { prfmsg(SYSDAMGD); send_to_channel(usrnum); return; }
    else if (ct_current->tank->systems[0].flags & 4) { prfmsg(SYSON); send_to_channel(usrnum); return; }
    else if (ct_current->tank->systems[0].damage > 0) { prfmsg(SYSDESTD); send_to_channel(usrnum); return; }
    else if (ct_current->tank->systems[0].flags & 2) {
        ct_current->tank->systems[0].flags &= ~2;
        prfmsg(SYSCHARG, ((AliasType_equipment_types *)&ct_cloak)[0].name);
    
        send_to_channel(usrnum);
        return;
    } else {
        ct_current->tank->systems[0].flags |= 2;
        prfmsg(SYSOFF, ((AliasType_equipment_types *)&ct_cloak)[0].name);
    
        send_to_channel(usrnum);
        return;
    }
    
}

#undef CURRENT_CELL
#undef ct06_fraction
#undef ct06_percent
#undef ct06_text_0aee
#undef ct06_text_0af3
#undef ct06_text_0be0
#undef isalpha
#undef margc
#undef margv
#undef p05_channel
/* Control the defensive screen.
 */
void   cmd_screen(void)
{
    typedef CtActor07  * AliasType_current_actor;
    typedef CtEquipmentType AliasType_equipment_types;

    if (!(ct_current->tank->systems[1].flags & 1)) { prfmsg(SYSDAMGD); send_to_channel(usrnum); return; }
    else if (ct_current->tank->systems[1].flags & 4) { prfmsg(SYSON); send_to_channel(usrnum); return; }
    else if (ct_current->tank->systems[1].damage > 0) { prfmsg(SYSDESTD); send_to_channel(usrnum); return; }
    else if (ct_current->tank->systems[1].flags & 2) {
        ct_current->tank->systems[1].flags &= ~2;
        prfmsg(SYSCHARG, ((AliasType_equipment_types *)&ct_cloak)[1].name);
    
        send_to_channel(usrnum);
        return;
    } else {
        ct_current->tank->systems[1].flags |= 2;
        prfmsg(SYSOFF, ((AliasType_equipment_types *)&ct_cloak)[1].name);
    
        send_to_channel(usrnum);
        return;
    }
    
}

#undef CURRENT_CELL
#undef ct06_fraction
#undef ct06_percent
#undef ct06_text_0aee
#undef ct06_text_0af3
#undef ct06_text_0be0
#undef isalpha
#undef margc
#undef margv
#undef p05_channel
#define CURRENT_CELL (ct_current->province->buildings[ct_current->tank->zone_row * 30 + ct_current->tank->zone_col])
extern char nt_pool_411050[];     /* Pooled literal at 411050 */
#define text_d1f (nt_pool_411050 + 1483)
#define text_d28 (nt_pool_411050 + 1492)
#define text_d50 (nt_pool_411050 + 1532)
#define text_d84 (nt_pool_411050 + 1584)
#define text_d94 (nt_pool_411050 + 1600)
#define text_da2 (nt_pool_411050 + 1614)
#define text_db0 (nt_pool_411050 + 1628)
#define text_dbe (nt_pool_411050 + 1642)
#define text_dcc (nt_pool_411050 + 1656)
#define text_dda (nt_pool_411050 + 1670)
#define text_de8 (nt_pool_411050 + 1684)
#define text_df6 (nt_pool_411050 + 1698)
#define text_e04 (nt_pool_411050 + 1712)
#define text_e12 (nt_pool_411050 + 1726)
/* Dispatch the sysop record dump.
 */
void   cmd_debug(void)
{
    typedef CtActor07  * AliasType_all_actors;
    typedef CtActor07  * AliasType_current_actor;
    typedef int AliasType_robot_count;

    int i;
    if (!(ct_session->flags & 0x40L)) {
    prf(text_d1f); send_to_channel(usrnum); return;
    } else if (margc == 1) {
    prf(text_d28); send_to_channel(usrnum); return;
    } else if (tolower((unsigned char)ct_margv[1][0]) == 'm') {
        for (i = nterms; i < nterms + (*(AliasType_robot_count *)&ct_extra_sessions); ++i) {
    prf(text_d50, i, (*(AliasType_all_actors *)&ct_sessions)[i].tank->name, (*(AliasType_all_actors *)&ct_sessions)[i].target_type, (*(AliasType_all_actors *)&ct_sessions)[i].target, (*(AliasType_all_actors *)&ct_sessions)[i].last_attacker, (*(AliasType_all_actors *)&ct_sessions)[i].tank->damage);
        }
        send_to_channel(usrnum); return;
    } else if (tolower((unsigned char)ct_margv[1][0]) == 'a') {
        debug_tank(); send_to_channel(usrnum); return;
    } else if (tolower((unsigned char)ct_margv[1][0]) == 'p') {
    prf(text_d84);
    prf(text_d94, ct_current->account);
    prf(text_da2, ct_current->account->nation);
    prf(text_db0, l2as(ct_current->account->score));
    prf(text_dbe, l2as(ct_current->account->ruler_score));
    prf(text_dcc, l2as(ct_current->account->combat_score));
    prf(text_dda, l2as(ct_current->account->cash));
    prf(text_de8, ct_current->account->kills);
    prf(text_df6, ct_current->account->population);
    prf(text_e04, ct_current->account->flags);
    prf(text_e12, ct_current->account->last_tank_id);
    } else return;
    send_to_channel(usrnum);
}
#undef text_d1f
#undef text_d28
#undef text_d50
#undef text_d84
#undef text_d94
#undef text_da2
#undef text_db0
#undef text_dbe
#undef text_dcc
#undef text_dda
#undef text_de8
#undef text_df6
#undef text_e04
#undef text_e12


#undef CURRENT_CELL
#undef ct06_fraction
#undef ct06_percent
#undef ct06_text_0aee
#undef ct06_text_0af3
#undef ct06_text_0be0
#undef isalpha
#undef margc
#undef margv
#undef p05_channel
#define CURRENT_CELL (ct_current->province->buildings[ct_current->tank->zone_row * 30 + ct_current->tank->zone_col])
extern char nt_text14[];          /* Nt text14 */
typedef char AliasType_nt_text14;
#define text_e24 (((AliasType_nt_text14 *)&nt_pool_411050) + 0x6d0)
#define text_e30 (((AliasType_nt_text14 *)&nt_pool_411050) + 0x6dc)
#define text_e40 (((AliasType_nt_text14 *)&nt_pool_411050) + 0x6ec)
#define text_e50 (((AliasType_nt_text14 *)&nt_pool_411050) + 0x6fc)
#define text_e60 (((AliasType_nt_text14 *)&nt_pool_411050) + 0x70c)
#define text_e70 (((AliasType_nt_text14 *)&nt_pool_411050) + 0x71c)
#define text_e83 (((AliasType_nt_text14 *)&nt_pool_411050) + 0x72f)
#define text_e96 (((AliasType_nt_text14 *)&nt_pool_411050) + 0x742)
#define text_ea7 (((AliasType_nt_text14 *)&nt_pool_411050) + 0x753)
#define text_ecc (((AliasType_nt_text14 *)&nt_pool_411050) + 0x778)
#define text_ef1 (((AliasType_nt_text14 *)&nt_pool_411050) + 0x79d)
#define text_f02 (((AliasType_nt_text14 *)&nt_pool_411050) + 0x7ae)
#define text_f14 (((AliasType_nt_text14 *)&nt_pool_411050) + 0x7c0)
#define text_f26 (((AliasType_nt_text14 *)&nt_pool_411050) + 0x7d2)
#define text_f41 (((AliasType_nt_text14 *)&nt_pool_411050) + 0x7ed)
#define text_f5c (((AliasType_nt_text14 *)&nt_pool_411050) + 0x808)
#define text_f9d (((AliasType_nt_text14 *)&nt_pool_411050) + 0x849)
#define text_fe4 (((AliasType_nt_text14 *)&nt_pool_411050) + 0x890)
#define text_fec (((AliasType_nt_text14 *)&nt_pool_411050) + 0x898)
#define text_1001 (((AliasType_nt_text14 *)&nt_pool_411050) + 0x8ad)
#define text_1021 (((AliasType_nt_text14 *)&nt_pool_411050) + 0x8cd)
#define text_1031 (((AliasType_nt_text14 *)&nt_pool_411050) + 0x8dd)
#define text_103b (((AliasType_nt_text14 *)&nt_pool_411050) + 0x8e7)
#define text_1068 (((AliasType_nt_text14 *)&nt_pool_411050) + 0x914)
#define text_1072 (((AliasType_nt_text14 *)&nt_pool_411050) + 0x91e)
#define text_a69 (((AliasType_nt_text14 *)&nt_pool_411050) + 0x321)
/* Debug tank.
 */
void   debug_tank(void)
{
    typedef CtActor07  * AliasType_current_actor;
    typedef int AliasType_map_height;

    int i;
    prf(text_e24);
    prf(text_e30, ct_current->tank->id);
    prf(text_e40, ct_current->tank->name);
    prf(text_e50, ct_current->tank->model);
    prf(text_e60, ct_current->tank->hull);
    prf(text_e70, ct_current->tank->chassis);
    prf(text_e83, ct_current->tank->fire_control);
    prf(text_e96, ct_current->tank->armor);
    prf(text_ea7, ct_current->tank->heading, ct_current->tank->new_heading);
    prf(text_ecc, ct_current->tank->speed, ct_current->tank->new_speed);
    prf(text_ef1, ct_current->tank->top_speed);
    prf(text_f02, ct_current->tank->max_damage);
    prf(text_f14, ct_current->tank->damage);
    prf(text_f26, ct_current->tank->prov_row, ct_current->tank->prov_col);
    prf(text_f41, ct_current->tank->zone_row, ct_current->tank->zone_col);
    prf(text_f5c);
    for (i = 0; i < 10; ++i) {
    prf(text_f9d, i, ct_current->tank->weapons[i].flags, ct_current->tank->weapons[i].type, ct_current->tank->weapons[i].damage, ct_current->tank->weapons[i].reload_time, ct_current->tank->weapons[i].load_timer, ct_current->tank->weapons[i].value);
    }
    prf(text_fe4);
    for (i = 0; i < 10; ++i) {
    prf(text_fec, i, ct_current->tank->systems[i].reload_time, ct_current->tank->systems[i].load_timer);
    }
    prf(text_a69);
    prf(text_1001, ct_current->tank->prov_col * 30 + ct_current->tank->zone_col, (*(AliasType_map_height *)&ct_world_size) * 15 - (ct_current->tank->prov_row * 15 + ct_current->tank->zone_row));
    prf(text_a69);
    prf(text_1021, ct_current->last_attacker);
    prf(text_1031);
    for (i = 0; i < 10; ++i) {
    prf(text_103b, i, ct_current->incoming[i].weapon, ct_current->incoming[i].capacity, ct_current->incoming[i].quantity);
    }
    prf(text_1068);
    for (i = 0; i < 10; ++i) {
    prf(text_1072, i, ct_current->outgoing[i].flags, ct_current->outgoing[i].value);
    }
}
#undef text_e24
#undef text_e30
#undef text_e40
#undef text_e50
#undef text_e60
#undef text_e70
#undef text_e83
#undef text_e96
#undef text_ea7
#undef text_ecc
#undef text_ef1
#undef text_f02
#undef text_f14
#undef text_f26
#undef text_f41
#undef text_f5c
#undef text_f9d
#undef text_fe4
#undef text_fec
#undef text_1001
#undef text_1021
#undef text_1031
#undef text_103b
#undef text_1068
#undef text_1072
#undef text_a69


#undef CURRENT_CELL
#undef ct06_fraction
#undef ct06_percent
#undef ct06_text_0aee
#undef ct06_text_0af3
#undef ct06_text_0be0
#undef isalpha
#undef margc
#undef margv
#undef p05_channel
#define CURRENT_CELL (ct_current->province->buildings[ct_current->tank->zone_row * 30 + ct_current->tank->zone_col])
/* Make the province file the active Btrieve database. */
void select_province_db(void) {
    typedef void  * AliasType_ct_btv;
 setbtv((*(AliasType_ct_btv *)&ct_maps)); }

#undef CURRENT_CELL
#undef ct06_fraction
#undef ct06_percent
#undef ct06_text_0aee
#undef ct06_text_0af3
#undef ct06_text_0be0
#undef isalpha
#undef margc
#undef margv
#undef p05_channel
#define CURRENT_CELL (ct_current->province->buildings[ct_current->tank->zone_row * 30 + ct_current->tank->zone_col])
/* Apply a sysop province setting.
 */
void   cmd_sysop_set(void)
{
    typedef void  * AliasType_ct_btv;
    typedef CtActor07  * AliasType_current_actor;
    typedef short AliasType_map_key;

    int value;                    /* Value */
    long amount;                  /* Result from atol */
    setbtv((*(AliasType_ct_btv *)&ct_maps));
    ((AliasType_map_key *)&p05_key)[0] = ct_current->tank->prov_row;
    ((AliasType_map_key *)&p05_key)[1] = ct_current->tank->prov_col;
    do {
        if (!obtbtv(ct_current->province, ((AliasType_map_key *)&p05_key), 0, 5)) {
            prfmsg(ENTPROV); send_to_channel(usrnum); return;
        }
        if (sameas(ct_margv[1], token_limit)) {
            if (margc != 3 || !((unsigned char)_ctype[(unsigned char)ct_margv[2][0] + 1] & 2)) {
                prfmsg(HELPSEND); send_to_channel(usrnum); return;
            }
            amount = atol(ct_margv[2]);
            ct_current->province->population = amount;
            updbtv(ct_current->province);
        }
        if (sameas(ct_margv[1], token_capacity)) {
            if (margc != 3 || !((unsigned char)_ctype[(unsigned char)ct_margv[2][0] + 1] & 2)) {
                prfmsg(HELPSEND); send_to_channel(usrnum); return;
            }
            value = atoi(ct_margv[2]);
            ct_current->province->aggression = value;
            updbtv(ct_current->province);
        }
        if (sameas(ct_margv[1], token_balance)) {
            if (margc != 3 || !((unsigned char)_ctype[(unsigned char)ct_margv[2][0] + 1] & 2)) {
                prfmsg(HELPSEND); send_to_channel(usrnum); return;
            }
            amount = atol(ct_margv[2]);
            ct_current->account->score = amount;
        }
        if (sameas(ct_margv[1], token_flag)) {
            if (margc != 2) { prfmsg(HELPSEND); send_to_channel(usrnum); return; }
            ct_current->account->flags |= 1;
        }
        prfmsg(PVLHEAD);
    } while (0);
    send_to_channel(usrnum);
}

