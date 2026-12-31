/* SEG3.C - NT Cybertank routines from init__infct through attack_resources. */

#include "CODE_ALIASES.H"
#include "IMPORT_ALIASES.H"
#define PART01_SEGMENT 3
/* NT message index shift applied. */
/* NT PORT DRAFT: verify each function before accepting it.
 * DOS provenance: part01.c; see analysis/input-fingerprints.json. */
/* Recovered Borland C 3.1 source. Original NE addresses identify routines.
 * Compile each CODE subset with -DPART01_SEGMENT=2 or 3. */
#include "common.h"
#include "INFCTMSG.H"
/* The larger routines retain global expression reuse in the original.
 * Keep this source pragma with the calibrated command-line flags. (sic). */

#ifndef PART01_SEGMENT
#define PART01_SEGMENT 2
#endif
#undef setmem
#define setmem(p,n,v) memset((p),(v),(n))
extern __declspec(dllimport) struct usracc * ct_usaptr; /* Current caller's account record */
extern __declspec(dllimport) struct user * ct_usrptr; /* Current channel's session record */
extern __declspec(dllimport) int  ct_status; /* Status */
int   read_transfer_block(void);
extern struct btvblk * ct_accounts; /* Account database handle */
extern struct btvblk * ct_maps;   /* Province database handle */
extern struct btvblk * ct_tanks;  /* Tank database handle */
extern FILE * ct_messages;        /* Module message catalog */
extern FILE * ct_log;             /* Activity log stream */
extern __declspec(dllimport) struct btvblk * ct_genbb; /* Host database control block */
extern FILE * ct_downloads[];     /* Downloads */
extern char  ct_transfer[239];    /* Transfer */
#pragma pack(4)
typedef struct {
    char /* +0x00 */ userid[30];  /* BBS account identifier */
    long /* +0x20 */ score;       /* Accumulated points */
    long /* +0x24 */ ruler_score, /* +0x28 */ combat_score; /* Ruler score, Combat score */
    long /* +0x2C */ cash;        /* Money carried */
    short /* +0x30 */ kills;      /* Kills */
    long /* +0x34 */ population;  /* Population */
    short /* +0x38 */ flags, /* +0x3A */ last_tank_id; /* Flags, Last tank id */
    char /* +0x3C */ nation[30];  /* Nation */
    long /* +0x5C */ debt, /* +0x60 */ total_borrowed; /* Debt, Total borrowed */
    char /* +0x64 */ unk_0x64[31]; /* Unk 0x64 */
} CtAccount;
typedef struct { int /* +0x00 */ flags, /* +0x04 */ type, /* +0x08 */ damage, /* +0x0C */ reload_time, /* +0x10 */ load_timer, /* +0x14 */ ammo; } CtWeaponSlot;
typedef struct {
    char /* +0x00 */ userid[30];  /* BBS account identifier */
    short /* +0x1E */ id;         /* Id */
    char /* +0x20 */ name[30];    /* Display name */
    short /* +0x3E */ model, /* +0x40 */ hull, /* +0x42 */ chassis, /* +0x44 */ chassis_damage, /* +0x46 */ fire_control, /* +0x48 */ fire_control_damage, /* +0x4A */ armor; /* Model, Hull, Chassis, Chassis damage, Fire control, Fire control damage, Equipped armor */
    short /* +0x4C */ heading, /* +0x4E */ new_heading, /* +0x50 */ top_speed, /* +0x52 */ terrain_limit, /* +0x54 */ speed, /* +0x56 */ new_speed; /* Heading, New heading, Maximum movement speed, Terrain limit, Speed, New speed */
    short /* +0x58 */ prov_row, /* +0x5A */ prov_col, /* +0x5C */ zone_row, /* +0x5E */ zone_col; /* Prov row, Prov col, Zone row, Zone col */
    short /* +0x60 */ max_damage, /* +0x62 */ damage, /* +0x64 */ kills; /* Damage the hull can withstand, Base damage per hit, Kills */
    short /* +0x66 */ flags;      /* Flags */
    CtWeaponSlot /* +0x68 */ weapons[10]; /* Weapons */
    CtWeaponSlot /* +0x158 */ shield, /* +0x170 */ screen, /* +0x188 */ anti_missile; /* Shield, Video memory and cursor settings, Anti missile */
    unsigned /* +0x1A0 */ ecm_flags;              /* flags of the ECM slot */
    int /* +0x1A4 */ ecm_type, /* +0x1A8 */ ecm_damage, /* +0x1AC */ ecm_timer, /* +0x1B0 */ ecm_counter, /* +0x1B4 */ ecm_value; /* Ecm type, Ecm damage, Ecm timer, Ecm counter, Ecm value */
    CtWeaponSlot /* +0x1B8 */ hologram, /* +0x1D0 */ spare_systems[5]; /* Hologram, Spare systems */
    char /* +0x248 */ unk_0x248[8]; /* Unk 0x248 */
} CtTankRecord;
typedef struct { int /* +0x00 */ weapon, /* +0x04 */ attacker, /* +0x08 */ distance; } CtIncoming;
typedef struct { int /* +0x00 */ weapon, /* +0x04 */ prov_row, /* +0x08 */ prov_col, /* +0x0C */ zone_row, /* +0x10 */ zone_col, /* +0x14 */ distance; } CtOutgoing;
typedef struct {
    short /* +0x00 */ channel;    /* Channel */
    char /* +0x02 */ letter;      /* Letter */
    unsigned /* +0x04 */ flags;   /* Flags */
    int /* +0x08 */ encrypt_key, /* +0x0C */ target, /* +0x10 */ target_type; /* Encrypt key, Target, Target type */
    int /* +0x14 */ aim_prov_row, /* +0x18 */ aim_prov_col, /* +0x1C */ aim_zone_row, /* +0x20 */ aim_zone_col; /* Aim prov row, Aim prov col, Aim zone row, Aim zone col */
    int /* +0x24 */ last_attacker, /* +0x28 */ self_destruct, /* +0x2C */ combat_timer; /* Last attacker, Self destruct, Combat timer */
    CtIncoming /* +0x30 */ incoming[10]; /* Incoming */
    CtOutgoing /* +0xA8 */ outgoing[10]; /* Outgoing */
    CtAccount * /* +0x198 */ account; /* Current player account */
    CtMap * /* +0x19C */ province; /* Current map province */
    CtTankRecord * /* +0x1A0 */ tank; /* Active tank record */
} CtSession;
typedef struct {
    char * /* +0x00 */ name;      /* Display name */
    int /* +0x04 */ hull, /* +0x08 */ chassis, /* +0x0C */ fire_control, /* +0x10 */ armor; /* Hull, Chassis, Fire control, Equipped armor */
    int /* +0x14 */ weapons[10], /* +0x3C */ systems[10]; /* Weapons, Systems */
    long /* +0x64 */ price;       /* Purchase price */
    int /* +0x68 */ spawn_chance, /* +0x6C */ kill_score; /* Spawn chance, Kill score */
} CtTankType;
#pragma pack()
#if PART01_SEGMENT == 2
#else
#endif
extern CtSession  *  ct_current;  /* Current */
extern CtSession  *  ct_sessions; /* Session table indexed by channel */
extern CtSession  *  ct_other;    /* Other */
extern int  ct_extra_sessions;    /* Extra sessions */
extern long  ct_start_credits;    /* Start credits */
extern double ct_percent_scale;   /* Percent scale */
#define ct_percent_scale 0.01
extern int  ct_spawn_enabled, ct_spawn_x, ct_spawn_y; /* Spawn enabled, Spawn x, Spawn y */
extern int  ct_world_size;        /* World size */
extern char  ct_map_error[];      /* Map error */
#pragma pack(4)
typedef struct {
    char /* +0x00 */ userid[30], /* +0x1E */ module[25]; /* BBS account identifier, Module */
    int /* +0x38 */ days_used;    /* Days used */
    char /* +0x3C */ unused_data[52];               /* rest of the 112-byte generic record */
} CtGeneral;
typedef struct {
    short /* +0x00 */ row, /* +0x02 */ col; /* Vertical map coordinate, Horizontal map coordinate */
    char /* +0x04 */ owner[30], /* +0x22 */ name[30]; /* Owner, Display name */
    unsigned char /* +0x40 */ terrain[15][30], /* +0x202 */ buildings[15][30];
    short /* +0x3C4 */ loyalty, /* +0x3C6 */ education, /* +0x3C8 */ aggression; /* Loyalty, Education, Aggression */
    short /* +0x3CA */ farming_labor, /* +0x3CC */ refining_labor, /* +0x3CE */ mining_labor; /* Farming labor, Refining labor, Mining labor */
    short /* +0x3D0 */ grain_quality, /* +0x3D2 */ oil_quality, /* +0x3D4 */ mineral_quality; /* Grain quality, Oil quality, Mineral quality */
    short /* +0x3D6 */ grain, /* +0x3D8 */ oil, /* +0x3DA */ minerals; /* Grain, Oil, Minerals */
    long /* +0x3DC */ population, /* +0x3E0 */ troops, /* +0x3E4 */ max_troops; /* Population, Troops, Maximum troops */
    short /* +0x3E8 */ growth_rate, /* +0x3EA */ levy_rate, /* +0x3EC */ tax_rate, /* +0x3EE */ orders, /* +0x3F0 */ nukes; /* Growth rate, Levy rate, Tax rate, Orders, Nukes */
    short /* +0x3F2 */ guard_percent; /* Guard percent */
    long /* +0x3F4 */ guard_troops, /* +0x3F8 */ army_troops; /* Guard troops, Army troops */
    char /* +0x3FC */ unk_0x3FC[6]; /* Unk 0x3fc */
} CtWorld;
#pragma pack()
extern char  ct_general_userid[], ct_general_module[]; /* General userid, General module */
extern char  ct_purge_log1[], ct_purge_log2[], ct_purge_log3[], ct_purge_log4[]; /* Purge log1, Purge log2, Purge log3, Purge log4 */
short day_of_week(int);
extern float  ct_million, ct_quarter, ct_ten; /* Million, Quarter, Ten */
#define ct_million 1000000.0
#define ct_quarter 0.25
#define ct_ten 10.0
extern double  ct_five_percent, ct_fifteen_percent; /* Five percent, Fifteen percent */
#define ct_five_percent 0.05
#define ct_fifteen_percent 0.15
extern int  ct_production_cost;   /* Production cost */
extern char  ct_shortage_log[], ct_status_log[], ct_owner_lost_log[], ct_unnamed[]; /* Shortage log, Status log, Owner lost log, Unnamed */
char  *  format_number(long);
extern struct module  ct_module;  /* Module */
extern int  ct_module_number, ct_credit_rate, ct_interest, ct_max_tanks; /* Host-assigned module identifier, Credit rate, Interest, Maximum tanks */
extern int  ct_registered, ct_expired; /* Module registration status, Expired */
extern char  * ct_module_key;     /* Module key */
extern char  * ct_history_file;   /* History file */
extern char  * ct_help_file;      /* Help file */
extern long  ct_credit_limit, ct_rank_threshold; /* Credit limit, Rank threshold */
extern long  ct_give_minimum_balance, ct_bank_loan_limit, ct_bank_total_limit, ct_factory_cost, ct_capital_cost; /* Give minimum balance, Bank loan limit, Bank total limit, Factory cost, Capital cost */
extern int  ct_top_player_count, ct_hunt_range, ct_hunt_minimum_kills, ct_hunt_in_packs, ct_hunt_gang_up, ct_max_factories, ct_shield_absorption, ct_screen_absorption, ct_ams_intercept_chance, ct_use_color; /* Ranking, hunting, defense and display options */
extern char  ct_module_file[], ct_message_file[], ct_account_file[], ct_map_file[], ct_tank_file[]; /* Module file, Message file, Account file, Map file, Tank file */
extern char  ct_memory_detail[];  /* Memory detail */
extern char  ct_title[], ct_memory_warning[], ct_log_file[], ct_write_mode[], ct_read_mode[], ct_log_error[]; /* Title, Memory warning, Log file, Write mode, Read mode, Log error */
extern char  ct_start_log1[], ct_start_log2[], ct_start_log3[], ct_start_log4[]; /* Start log1, Start log2, Start log3, Start log4 */
extern char  ct_unregistered_warning[], ct_expired_warning[]; /* Unregistered warning, Expired warning */
extern unsigned char  ct_sv[];    /* Host system variables */
extern FILE * ct_previous_log;    /* Previous log */
void send_nation_report(void);
extern char *ct_manual_file;      /* Manual file */
extern char ct_midnight_log_file[]; /* Midnight log file */
extern char  ct_midnight_start[], ct_reset_accounts[], ct_update_worlds[], ct_world_log[]; /* Midnight start, Reset accounts, Update worlds, World log */
extern char  ct_update_accounts[], ct_account_log[], ct_rank_gained_log[], ct_rank_lost_log[], ct_credit_warning_log[], ct_midnight_done[]; /* Update accounts, Account log, Rank gained log, Rank lost log, Credit warning log, Midnight done */
void   update_province(CtWorld  *);
long   tax_revenue(long, int);
void   count_demo_day(int);
void   create_account(void);
int   count_user_tanks(void);
int   list_user_tanks(void);
void   reset_session(int);
void   cmd_top(void);
void   cmd_map(void);
void   game_input(void);
void   shop_input(void);
extern __declspec(dllimport) short ct_mmucrr; /* Host menu context */
extern __declspec(dllimport) char  ct_input[]; /* Current line of caller input */
extern char ct_no_manual[];       /* No manual */
extern char  ct_version[], ct_no_history[], ct_no_help[], ct_newline[], ct_exit_command[]; /* Version, No history, No help, Newline, Exit command */
void   create_mechanoid(int);
void   movement_tick(void);
void   weapons_tick(void);
void   repair_tick(void);
void   ground_forces_tick(void);
void   mechanoid_tick(void);
int   check_activation(char  *, char  *);
extern unsigned char  ct_ad_counter; /* Ad counter */
extern int  ct_ads_enabled, ct_ad_frequency, ct_ranking_enabled; /* Ads enabled, Ad frequency, Ranking enabled */
extern CtTankType  ct_tank_types[]; /* Tank types */
extern char  ct_unknown_type[];   /* Unknown type */
extern char  ct_transfer_format[]; /* Transfer format */
void   send_to_channel(int channel);
int   tank_distance(CtTankRecord  *, CtTankRecord  *);
int   find_target(void);
void   fire_weapon(int slot);
void   attack_troops(void);
void   attack_resources(void);
extern __declspec(dllimport) int  ct_margc; /* Number of parsed command arguments */
extern __declspec(dllimport) int  ct_othusn; /* Other user's channel number */
extern __declspec(dllimport) char  * ct_margv[]; /* Command arguments supplied by the host */
extern __declspec(dllimport) char  ct_ctype[]; /* Ctype */
#if PART01_SEGMENT == 3
#pragma pack(4)
typedef struct {
    char * /* +0x00 */ name;      /* Display name */
    void (* /* +0x04 */ fire)(void); /* Weapon firing callback */
    void (* /* +0x08 */ impact)(int, int, int, int, int, int); /* Handler invoked when the shot lands */
    int /* +0x0C */ max_ammo, /* +0x10 */ range, /* +0x14 */ reload_time, /* +0x18 */ speed, /* +0x1C */ blast_radius; /* Ammunition capacity, Maximum reach, Delay between shots, Speed, Area affected around the impact point */
    unsigned /* +0x20 */ flags;   /* Flags */
    int /* +0x24 */ damage;       /* Base damage per hit */
    long /* +0x28 */ price;       /* Purchase price */
} CtWeapon;
typedef struct {
    char * /* +0x00 */ name;      /* Display name */
    int /* +0x04 */ accuracy, /* +0x08 */ target_range, /* +0x0C */ sight_range, /* +0x10 */ reliability; /* Accuracy, Target range, Sight range, Reliability */
    long /* +0x14 */ price;       /* Purchase price */
} CtSkill;
typedef struct { char * /* +0x00 */ code; char * /* +0x04 */ name; } CtCloak;
#pragma pack()
extern CtWeapon  ct_weapons[];    /* Weapons */
extern CtSkill  ct_skills[];      /* Skills */
extern CtCloak  ct_cloak;         /* Cloak */
#pragma pack(4)
typedef struct {
    char * /* +0x00 */ name;      /* Display name */
    int /* +0x04 */ damage_bonus; /* Damage bonus */
    unsigned /* +0x08 */ immunity; /* Immunity */
    long /* +0x0C */ price;       /* Purchase price */
} CtArmor;
#pragma pack()
extern CtArmor  ct_armors[];      /* Armors */
int   tank_bearing(CtTankRecord  *, CtTankRecord  *);
int   zone_distance(int, int, int, int);
void   damage_tank(CtSession  *, int, int);
int ct_slot, ct_weapon, ct_distance, ct_bearing; /* Slot, Weapon, Distance, Bearing */
#endif

#if PART01_SEGMENT == 2

/* 0002:0000: register the module, read options, and allocate sessions. */
#ifdef CT_BUILD_init__infct
extern char nt_pool_40f195[];     /* Pooled literal at 40f195 */
#define ct_general_userid (nt_pool_40f195 + 388)
#define ct_general_module (nt_pool_40f195 + 382)
#define ct_memory_warning (nt_pool_40f195 + 152)
#define ct_module_file (nt_pool_40f195 + 90)
#define ct_message_file (nt_pool_40f195 + 100)
#define ct_account_file (nt_pool_40f195 + 113)
#define ct_map_file (nt_pool_40f195 + 126)
#define ct_tank_file (nt_pool_40f195 + 139)
#define ct_log_file (nt_pool_40f195 + -29)
#define ct_write_mode (nt_pool_40f195 + 187)
#define ct_log_error (nt_pool_40f195 + 190)
#define ct_start_log1 (nt_pool_40f195 + 213)
#define ct_start_log2 (nt_pool_40f195 + 263)
#define ct_start_log3 (nt_pool_40f195 + 306)
#define ct_start_log4 (nt_pool_40f195 + 357)
#define ct_unregistered_warning (nt_pool_40f195 + 413)
#define ct_memory_detail (nt_pool_40f195 + 168)
#define ct_title (nt_pool_40f195 + 10)
#define ct_expired_warning (nt_pool_40f195 + 438)
/* Register the module, read options, and allocate sessions.
 */
void   init__infct(void)
{
    unsigned size;                /* Size */
    long memory;                  /* Memory */
    int terminal_count;           /* Terminal count */
    CtGeneral general;            /* General */
    register int i;
    stzcpy(ct_module.descrp, gmdnam(ct_module_file), 25);
    ct_module_number = register_module(&ct_module);
    ct_messages = opnmsg(ct_message_file);
    ct_accounts = opnbtv(ct_account_file, 132);
    ct_maps = opnbtv(ct_map_file, 1028);
    ct_tanks = opnbtv(ct_tank_file, 592);
    ct_module_key = stgopt(ACTVCODE);
    ct_ads_enabled = ynopt(ADVERTIZ);
    ct_ad_frequency = numopt(ADVERFRQ, 1, 32767);
    ct_ranking_enabled = ynopt(EGOTRIP);
    ct_world_size = numopt(WORLDSZ, 2, 50);
    ct_credit_rate = numopt(GAMECCR, 0, 32767);
    ct_start_credits = lngopt(INITCASH, 0L, 100000000L);
    ct_give_minimum_balance = lngopt(GIVMBAL, 0L, 1000000L);
    ct_bank_loan_limit = lngopt(BANKMAXB, 0L, 100000000L);
    ct_bank_total_limit = lngopt(BANKTOTB, 0L, 100000000L);
    ct_interest = numopt(BANKIRAT, 0, 100);
    ct_credit_limit = lngopt(BANKARRS, 0L, 100000000L);
    ct_max_tanks = numopt(MAXAFVS, 0, 10);
    ct_top_player_count = numopt(NUMTOP, 0, 32767);
    ct_rank_threshold = lngopt(SUPERNUM, 0L, 100000000L);
    ct_extra_sessions = numopt(NUMCGO, 0, 26);
    ct_hunt_range = numopt(HUNTRANG, 0, 32767);
    ct_hunt_minimum_kills = numopt(MINKILLS, 0, 500);
    ct_hunt_in_packs = ynopt(HUNTPACK);
    ct_hunt_gang_up = ynopt(GANGUP);
    ct_max_factories = numopt(MAXFACRY, 0, 450);
    ct_factory_cost = lngopt(CASH4FAC, 0L, 100000000L);
    ct_capital_cost = lngopt(CASH4CAP, 0L, 100000000L);
    ct_shield_absorption = numopt(SHIDAM, 0, 32767);
    ct_screen_absorption = numopt(SCRDAM, 0, 32767);
    ct_ams_intercept_chance = numopt(SHOOTDWN, 0, 100);
    ct_production_cost = numopt(MIN4NUKE, 1, 32767);
    ct_use_color = ynopt(USECOLOR);
    ct_spawn_enabled = ynopt(HAVENZ);
    ct_spawn_x = numopt(NZROW, 0, 9999);
    ct_spawn_y = numopt(NZCOL, 0, 9999);
    ct_history_file = stgopt(WARRPT);
    ct_help_file = stgopt(35);
    ct_manual_file = stgopt(36);
    memory = (nterms + ct_extra_sessions) * (long)sizeof(CtSession);
    if (memory >= 65000L)
        shocst(ct_memory_warning, ct_memory_detail);
    ct_sessions = alcmem(size = (nterms + ct_extra_sessions) * sizeof(CtSession));
    setmem(ct_sessions, size, 0);
    for (i = 0, ct_current = ct_sessions;
         i < nterms + ct_extra_sessions; ++i, ++ct_current) {
        ct_current->tank = alcmem(592);
        setmem(ct_current->tank, 592, 0);
        ct_current->account = alcmem(132);
        setmem(ct_current->account, 132, 0);
        ct_current->province = alcmem(1028);
        setmem(ct_current->province, 1028, 0);
    }
    for (i = nterms; i < nterms + ct_extra_sessions; ++i)
        create_mechanoid(i);
    prf(ct_title);
    clrprf();
    if ((ct_log = fopen(ct_midnight_log_file, ct_write_mode)) == NULL)
        catastro(ct_log_error, ct_midnight_log_file);
    fprintf(ct_log, ct_start_log1);
    fprintf(ct_log, ct_start_log2, ncedat(today()));
    fprintf(ct_log, ct_start_log3);
    fprintf(ct_log, ct_start_log4);
    rtkick(3, movement_tick);
    rtkick(6, weapons_tick);
    rtkick(6, repair_tick);
    rtkick(4, ground_forces_tick);
    rtkick(4, mechanoid_tick);
    ct_registered = check_activation(ct_general_module, ct_module_key);
    usrnum = -1;
    if (!ct_registered) {
        stzcpy(general.userid, ct_general_userid, 30);
        stzcpy(general.module, ct_general_module, 25);
        setbtv(ct_genbb);
        if (obtbtv(&general, &general, 0, 5)) {
            if (general.days_used > 21)
                ct_expired = 1;
        }
        else {
            general.days_used = 0;
            invbtv(&general, 112);
            count_demo_day(1);
        }
        if (!ct_registered)
            shocst(ct_unregistered_warning, ct_title);
        if (ct_expired)
            shocst(ct_expired_warning, ct_title);
    }
}
#undef ct_general_userid
#undef ct_general_module
#undef ct_memory_warning
#undef ct_module_file
#undef ct_message_file
#undef ct_account_file
#undef ct_map_file
#undef ct_tank_file
#undef ct_log_file
#undef ct_write_mode
#undef ct_log_error
#undef ct_start_log1
#undef ct_start_log2
#undef ct_start_log3
#undef ct_start_log4
#undef ct_unregistered_warning
#undef ct_memory_detail
#undef ct_title
#undef ct_expired_warning

#else
void   init__infct(void);
#endif

/* 0002:061b: dispatch menu, tank-selection, and in-game input. */
#ifdef CT_BUILD_module_input
/* Dispatch menu, tank-selection, and in-game input.
 */
short module_input(void)
{
    setmbk(ct_messages);
    setbtv(ct_accounts);
    ct_current = &ct_sessions[usrnum];
    switch (ct_usrptr->substt) {
    case 0:
        if (!(ct_current->flags & 2)) {
            if (!obtbtv(ct_current->account, ct_usaptr->userid, 0, 5))
                create_account();
            ct_current->flags |= 2;
        }
        prfmsg(LONGMENU, ct_version);
        prfmsg(SHRTMENU);
        outprf(usrnum);
        ct_usrptr->substt = 1;
        break;
    case 1:
        if (ct_margc == 0) {
            prfmsg(INTRO);
            outprf(usrnum);
            break;
        }
        if (ct_margc != 1)
            break;
        switch (toupper((unsigned char)*ct_margv[0])) {
        case '1':
            if (!hasmkey(3)) {
                prfmsg(NOTREG);
                prfmsg(INTRO);
                outprf(usrnum);
                break;
            }
            if (ct_expired) {
                prfmsg(GETASHIP);
                prfmsg(INTRO);
                outprf(usrnum);
                break;
            }
            if (!list_user_tanks()) {
                prfmsg(NEEDCRED);
                prfmsg(INTRO);
                outprf(usrnum);
                break;
            }
            ct_usrptr->substt = 2;
            outprf(usrnum);
            break;
        case '2':
            prfmsg(PICKHEAD);
            prfmsg(INTRO);
            outprf(usrnum);
            break;
        case '3':
            if (count_user_tanks() < ct_max_tanks) {
                prfmsg(ct_usrptr->substt = 268);
                prfmsg(INVNUM, format_number(ct_current->account->cash));
                outprf(usrnum);
                break;
            }
            prfmsg(YOUINNZ, ct_max_tanks);
            prfmsg(INTRO);
            outprf(usrnum);
            break;
        case '5':
            cmd_top();
            prfmsg(INTRO);
            outprf(usrnum);
            break;
        case '4':
            if ((ct_downloads[usrnum] = fopen(ct_history_file, ct_read_mode)) == NULL) {
                prf(ct_no_history);
                outprf(usrnum);
                break;
            }
            prf(ct_newline);
            ct_usrptr->substt = 4;
            btuinj(usrnum, 240);
            outprf(usrnum);
            break;
        case '6':
            if ((ct_downloads[usrnum] = fopen(ct_manual_file, ct_read_mode)) == NULL) {
                prf(ct_no_manual);
                outprf(usrnum);
                break;
            }
            prf(ct_newline);
            ct_usrptr->substt = 6;
            btuinj(usrnum, 240);
            outprf(usrnum);
            break;
        case '7':
            if ((ct_downloads[usrnum] = fopen(ct_help_file, ct_read_mode)) == NULL) {
                prf(ct_no_help);
                outprf(usrnum);
                break;
            }
            prf(ct_newline);
            ct_usrptr->substt = 5;
            btuinj(usrnum, 240);
            outprf(usrnum);
            break;
        case '?':
            prfmsg(SHRTMENU);
            outprf(usrnum);
            break;
        case 'X':
        case 'x':
            btupmt(usrnum, 0);
            prfmsg(CANTX);
            outprf(usrnum);
            return 0;
        default:
            prfmsg(INTRO);
            outprf(usrnum);
            break;
        }
        break;
    case 2:
        if (ct_margc == 0) {
            list_user_tanks();
            outprf(usrnum);
            break;
        }
        if (sameas(ct_input, ct_exit_command)) {
            ct_usrptr->crdrat = ct_mmucrr;
            ct_usrptr->substt = 1;
            prfmsg(INTRO);
            outprf(usrnum);
            break;
        }
        setbtv(ct_tanks);
        stzcpy(ct_current->tank->userid, ct_usaptr->userid, 30);
        ct_current->tank->id = atol(ct_margv[0]);
        if (!obtbtv(ct_current->tank, ct_current->tank, 1, 5)) {
            prfmsg(TOPHEAD);
            list_user_tanks();
            outprf(usrnum);
            break;
        }
        reset_session(usrnum);
        ct_current->flags |= 1;
        ct_usrptr->substt = 3;
        ct_usrptr->crdrat = ct_credit_rate;
        prfmsg(ENTRGAM2);
        cmd_map();
        prfmsg(VELOMAX, (unsigned char)ct_current->letter, ct_current->tank->name);
        prfmsg(HELPCMDS);
        outprf(usrnum);
        btupmt(usrnum, 46);
        break;
    case 3:
        game_input();
        break;
    case 4:
    case 5:
    case 6:
        fclose(ct_downloads[usrnum]);
        ct_usrptr->substt = 1;
        prfmsg(INTRO);
        break;
    default:
        if (sameas(ct_input, ct_exit_command)) {
            ct_usrptr->crdrat = ct_mmucrr;
            prfmsg(INTRO);
            outprf(usrnum);
            ct_current->flags &= ~1;
            ct_usrptr->substt = 1;
            btupmt(usrnum, 0);
        }
        else
            shop_input();
        break;
    }
    clrprf();
    return 1;
}
#else
short module_input(void);
#endif

/* 0002:0d0f: count the current user's saved tanks. */
#ifdef CT_BUILD_count_user_tanks
/* Count the current user's saved tanks.
 */
int   count_user_tanks(void)
{
    int count = 0;                /* Count */
    setbtv(ct_tanks);
    stzcpy(ct_current->tank->userid, ct_usaptr->userid, 30);
    ct_current->tank->id = 0;
    if (qrybtv(ct_current->tank, 0, 55)) {
        do {
            gabbtv(ct_current->tank, absbtv(), 0);
            if (!sameas(ct_usaptr->userid, ct_current->tank->userid))
                break;
            ++count;
        } while (qnpbtv(56));
    }
    return count;
}
#else
int   count_user_tanks(void);
#endif

/* 0002:0dd6: list the current user's saved tanks. */
#ifdef CT_BUILD_list_user_tanks
/* List the current user's saved tanks.
 */
int   list_user_tanks(void)
{
    int count = 0;                /* Count */
    setbtv(ct_tanks);
    stzcpy(ct_current->tank->userid, ct_usaptr->userid, 30);
    ct_current->tank->id = 0;
    if (qrybtv(ct_current->tank, 0, 55)) {
        do {
            gabbtv(ct_current->tank, absbtv(), 0);
            if (!sameas(ct_usaptr->userid, ct_current->tank->userid))
                break;
            ++count;
            if (count == 1)
                prfmsg(PICKLIST);
            prfmsg(PICKFOOT, ct_current->tank->id, ct_current->tank->name,
                   ct_current->tank->prov_row == -1 ? 0 : ct_current->tank->prov_row,
                   ct_current->tank->prov_col == -1 ? 0 : ct_current->tank->prov_col,
                   ct_current->tank->model == -1 ? ct_unknown_type :
                       ct_tank_types[ct_current->tank->model].name);
        } while (qnpbtv(56));
        prfmsg(PICKWRNG);
    }
    return count;
}
#else
int   list_user_tanks(void);
#endif

/* 0002:0f60: display rotating announcements and the top five accounts. */
#ifdef CT_BUILD_module_logon
/* Display rotating announcements and the top five accounts.
 */
int   module_logon(void)
{
    CtAccount account;            /* Current player account */
    int count = 0;                /* Count */
    if (ct_ads_enabled || ct_ranking_enabled) {
        setmbk(ct_messages);
        if (ct_ads_enabled && ++ct_ad_counter % ct_ad_frequency == 0) {
            ct_ad_counter = 0;
            prfmsg(rand() % 2 + 38);
            outprf(usrnum);
        }
        if (ct_ranking_enabled) {
            prfmsg(LOGONTP2);
            setbtv(ct_accounts);
            if (qrybtv(NULL, 1, 63)) {
                do {
                    gabbtv(&account, absbtv(), 1);
                    if (!account.score)
                        break;
                    prfmsg(LOGONTP3, &account);
                } while (++count < 5 && qnpbtv(57));
            }
            prfmsg(MENUHEAD);
            outprf(usrnum);
        }
    }
    return 0;
}
#else
int   module_logon(void);
#endif

/* 0002:1067: initialize a new account record. */
#ifdef CT_BUILD_create_account
/* Initialize a new account record.
 */
void   create_account(void)
{
    setmem(ct_current->account, 132, 0);
    ct_current->flags = 0;
    stzcpy(ct_current->account->userid, ct_usaptr->userid, 30);
    ct_current->account->cash = ct_start_credits;
    ct_current->account->score = 0;
    ct_current->account->kills = 0;
    ct_current->account->flags = 0;
    ct_current->account->last_tank_id = 0;
    ct_current->account->debt = 0;
    ct_current->account->total_borrowed = 0;
    insbtv(ct_current->account);
}
#else
void   create_account(void);
#endif

/* 0002:1154: reset transient session state and place the tank on a map. */
#ifdef CT_BUILD_reset_session
/* Reset transient session state and place the tank on a map.
 */
void   reset_session(int channel)
{
    short map_key[2];             /* Map key */
    CtSession  *session;          /* Session */
    int row, column, found;       /* Vertical map coordinate, Column, Found */
    session = &ct_sessions[channel];
    /* The session keeps the base array's selector. (sic). */
    session->letter = channel + 'A';
    session->flags &= ~8;
    session->flags &= ~16;
    session->flags &= ~32;
    session->target_type = 1;
    session->self_destruct = 0;
    session->combat_timer = 0;
    session->last_attacker = -1;
    session->channel = channel;
    for (row = 0; row < 10; ++row) {
        session->incoming[row].weapon = 0;
        session->incoming[row].attacker = 0;
        session->incoming[row].distance = 0;
    }
    for (row = 0; row < 10; ++row) {
        session->outgoing[row].weapon = 0;
        session->outgoing[row].prov_row = 0;
        session->outgoing[row].prov_col = 0;
        session->outgoing[row].zone_row = 0;
        session->outgoing[row].zone_col = 0;
        session->outgoing[row].distance = 0;
    }
    if (ct_current->tank->prov_row == -1) {
        if (ct_spawn_enabled) {
            ct_current->tank->prov_row = ct_spawn_x;
            ct_current->tank->prov_col = ct_spawn_y;
        }
        else {
            ct_current->tank->prov_row = rand() % ct_world_size;
            ct_current->tank->prov_col = rand() % ct_world_size;
        }
    }
    setbtv(ct_maps);
    map_key[0] = ct_current->tank->prov_row;
    map_key[1] = ct_current->tank->prov_col;
    if (!obtbtv(ct_current->province, map_key, 0, 5)) {
        prf(ct_map_error);
        ct_current->tank->prov_row = 0;
        ct_current->tank->prov_col = 0;
        ct_current->tank->zone_row = 0;
        ct_current->tank->zone_col = 0;
        return;
    }
    else if (ct_current->tank->zone_row == -1) {
        found = 0;
        for (row = 7; row < 15 && !found; ++row)
            for (column = 15; column < 30 && !found; ++column)
                if (ct_current->province->terrain[row * 30 + column] == 0) {
                    ct_current->tank->zone_row = row;
                    ct_current->tank->zone_col = column;
                    found = 1;
                }
        if (!found)
            for (row = 7; row > 0 && !found; --row)
                for (column = 15; column > 0 && !found; --column)
                    if (ct_current->province->terrain[row * 30 + column] == 0) {
                        ct_current->tank->zone_row = row;
                        ct_current->tank->zone_col = column;
                        found = 1;
                    }
        if (!found) {
            ct_current->tank->zone_row = 0;
            ct_current->tank->zone_col = 0;
        }
    }
}
#else
void   reset_session(int channel);
#endif

/* 0002:1416: persist the account as the user leaves the module. */
#ifdef CT_BUILD_module_hangup
/* Persist the account as the user leaves the module.
 */
void   module_hangup(void)
{
    ct_current = &ct_sessions[usrnum];
    if (ct_current->flags & 2) {
        setmbk(ct_messages);
        if (ct_usrptr->substt == 4)
            fclose(ct_downloads[usrnum]);
        if (ct_usrptr->substt == 5)
            fclose(ct_downloads[usrnum]);
        if (ct_usrptr->substt == 6)
            fclose(ct_downloads[usrnum]);
        if ((ct_current->flags & 1) && ct_current->combat_timer > 0) {
            setbtv(ct_tanks);
            if (obtbtv(NULL, ct_current->tank, 1, 5))
                delbtv();
        }
        setbtv(ct_accounts);
        getbtv(NULL, ct_usaptr->userid, 0, 5);
        updbtv(ct_current->account);
        ct_current->flags = 0;
    }
}
#else
void   module_hangup(void);
#endif

/* 0002:1555: delete the account record selected by its key. */
#ifdef CT_BUILD_module_delete_user
/* Delete the account record selected by its key.
 */
void   module_delete_user(char  *key)
{
    setbtv(ct_accounts);
    if (obtbtv(NULL, key, 0, 5))
        delbtv();
}
#else
void   module_delete_user(char  *key);
#endif

/* 0002:1590: run midnight accounting and rebuild the activity log. */
#ifdef CT_BUILD_module_midnight
extern char nt_pool_40f195[];     /* Pooled literal at 40f195 */
#define ct_log_file (nt_pool_40f195 + -29)
#define ct_read_mode (nt_pool_40f195 + 21)
#define ct_midnight_start (nt_pool_40f195 + 632)
#define ct_reset_accounts (nt_pool_40f195 + 650)
#define ct_update_worlds (nt_pool_40f195 + 672)
#define ct_world_log (nt_pool_40f195 + 693)
#define ct_update_accounts (nt_pool_40f195 + 713)
#define ct_account_log (nt_pool_40f195 + 736)
#define ct_rank_gained_log (nt_pool_40f195 + 763)
#define ct_rank_lost_log (nt_pool_40f195 + 795)
#define ct_credit_warning_log (nt_pool_40f195 + 837)
#define ct_midnight_done (nt_pool_40f195 + 889)
#define ct_title (nt_pool_40f195 + 10)
/* Run midnight accounting and rebuild the activity log.
 */
void   module_midnight(void)
{
    float interest;               /* Interest */
    CtWorld world;                /* World */
    CtAccount account;            /* Current player account */
    usrnum = -1;
    shocst(ct_midnight_start, ct_title);
    shocst(ct_reset_accounts, ct_title);
    setbtv(ct_accounts);
    if (qrybtv(NULL, 0, 62)) {
        do {
            gabbtv(&account, absbtv(), 0);
            account.score = 0L;
            account.ruler_score = 0L;
            account.population = 0L;
            updbtv(&account);
        } while (qnpbtv(56));
    }
    shocst(ct_update_worlds, ct_title);
    fprintf(ct_log, ct_world_log);
    setbtv(ct_maps);
    if (qrybtv(NULL, 0, 62)) {
        do {
            gabbtv(&world, absbtv(), 0);
            if (world.owner[0]) {
                update_province(&world);
                updbtv(&world);
                if (world.owner[0]) {
                    setbtv(ct_accounts);
                    stzcpy(account.userid, world.owner, 30);
                    if (qrybtv(&account, 0, 55)) {
                        gabbtv(&account, absbtv(), 0);
                        account.cash += tax_revenue(world.population, world.tax_rate);
                        account.population += world.population;
                        account.ruler_score += (world.population / 100L) * world.loyalty;
                        updbtv(&account);
                    }
                    setbtv(ct_maps);
                }
            }
        } while (qnpbtv(56));
    }
    shocst(ct_update_accounts, ct_title);
    interest = ct_interest * ct_percent_scale;
    fprintf(ct_log, ct_account_log);
    setbtv(ct_accounts);
    if (qrybtv(NULL, 0, 62)) {
        do {
            gabbtv(&account, absbtv(), 0);
            if (account.population >= ct_rank_threshold) {
                if (!(account.flags & 1))
                    fprintf(ct_log, ct_rank_gained_log, &account);
                account.flags |= 1;
            }
            else {
                if (account.flags & 1)
                    fprintf(ct_log, ct_rank_lost_log, &account);
                account.flags &= ~1;
            }
            account.score = account.ruler_score + account.combat_score;
            account.debt = account.debt + account.debt * interest;
            if (account.debt >= ct_credit_limit)
                fprintf(ct_log, ct_credit_warning_log, &account);
            updbtv(&account);
            gabbtv(&account, absbtv(), 0);
        } while (qnpbtv(56));
    }
    if (day_of_week(today()) != 5) {
        if ((ct_previous_log = fopen(ct_history_file, ct_read_mode)) != NULL) {
            while (!feof(ct_previous_log))
                fputc(fgetc(ct_previous_log), ct_log);
            fclose(ct_previous_log);
        }
    }
    if (!ct_registered)
        count_demo_day(0);
    fclose(ct_log);
    unlink(ct_history_file);
    rename(ct_midnight_log_file, ct_history_file);
    shocst(ct_midnight_done, ct_title);
}
#undef ct_title

#undef ct_log_file
#undef ct_read_mode
#undef ct_midnight_start
#undef ct_reset_accounts
#undef ct_update_worlds
#undef ct_world_log
#undef ct_update_accounts
#undef ct_account_log
#undef ct_rank_gained_log
#undef ct_rank_lost_log
#undef ct_credit_warning_log
#undef ct_midnight_done

#else
void   module_midnight(void);
#endif

/* 0002:1a03: update a map's economy, shortages, and owner state. */
#ifdef CT_BUILD_update_province
/* Update a map's economy, shortages, and owner state.
 */
void   update_province(CtWorld  *world)
{
    long investment;              /* Investment */
    float funds, capacity, excess; /* Funds, Capacity, Excess */
    long lost;                    /* Lost */
    float fraction;               /* Fraction */
    int old_status;               /* Old status */
    int chance, row, column;      /* Chance, Vertical map coordinate, Column */
    world->grain += world->farming_labor * ct_percent_scale * world->grain_quality + world->grain_quality;
    world->oil += world->refining_labor * ct_percent_scale * world->oil_quality + world->oil_quality;
    world->minerals += world->mining_labor * ct_percent_scale * world->mineral_quality + world->mineral_quality;
    world->population += world->growth_rate * ct_percent_scale * world->population;
    if (world->population < 1000L)
        world->population = rand() % 10000 + 1;
    if (world->levy_rate > 0 && world->troops < world->max_troops) {
        investment = world->levy_rate * ct_percent_scale * world->population;
        if (world->troops + investment > world->max_troops)
            investment = world->max_troops - world->troops;
        world->troops += investment;
        world->population -= investment;
    }
    old_status = world->loyalty;
    if (world->tax_rate < 20)
        world->loyalty = 3;
    else if (world->tax_rate < 40)
        world->loyalty = 2;
    else if (world->tax_rate < 50)
        world->loyalty = 1;
    else
        world->loyalty = 0;
    excess = 0;
    funds = world->population + world->troops;
    capacity = world->grain * 1000000L;
    if (funds > ct_million) {
        world->grain -= funds / ct_million;
        if (world->grain < 0)
            world->grain = 0;
        if (funds > capacity) {
            excess = funds - capacity;
            world->troops -= 0.25 * excess;
            if (world->troops < 0L)
                world->troops = 0L;
            world->population = world->population - (excess - 0.25 * excess);
            if (world->population < 0L)
                world->population = 2L;
            fraction = excess / funds;
            if (fraction > ct_five_percent) {
                lost = excess;
                fprintf(ct_log, ct_shortage_log, format_number(lost),
                        world->name[0] == 0 ? ct_unnamed : world->name, world->owner);
                if (fraction < ct_fifteen_percent)
                    --world->loyalty;
                else if (fraction < ct_quarter)
                    world->loyalty -= 2;
                else
                    world->loyalty -= 3;
            }
            if (world->loyalty < 0)
                world->loyalty = 0;
        }
    }
    if (world->loyalty < old_status)
        fprintf(ct_log, ct_status_log, world->name[0] == 0 ? ct_unnamed : world->name, world->owner);
    if (world->loyalty == 3)
        chance = 0;
    else if (world->loyalty == 2)
        chance = 0;
    else if (world->loyalty == 1)
        chance = 10;
    else if (world->loyalty == 0)
        chance = 20;
    if (world->aggression != 0)
        chance = chance * world->aggression;
    if (excess > ct_million)
        chance += excess / ct_million * ct_ten;
    if (rand() % 101 < chance) {
        fprintf(ct_log, ct_owner_lost_log, world->name[0] == 0 ? ct_unnamed : world->name, world->owner);
        setmem(world->owner, 30, 0);
        world->troops = 0L;
        world->nukes = 0;
        for (row = 0; row < 15; ++row)
            for (column = 0; column < 30; ++column) {
                if (world->buildings[row][column] & 1)
                    world->buildings[row][column] &= ~1;
                if (world->buildings[row][column] & 2)
                    world->buildings[row][column] &= ~2;
            }
    }
    else if (world->minerals > 0 && world->minerals >= ct_production_cost) {
        world->minerals = 0;
        ++world->nukes;
    }
}
#else
void   update_province(CtWorld  *world);
#endif

/* 0002:20fc: scale a signed amount by a percentage. */
#ifdef CT_BUILD_tax_revenue
/* Scale a signed amount by a percentage.
 */
long   tax_revenue(long amount, int percentage)
{
    long result;                  /* Result */
    result = percentage * ct_percent_scale * amount / 2.0;
    return result;
}
#else
long   tax_revenue(long amount, int percentage);
#endif

/* 0002:2141: weekday number in the BBS date representation. */
#ifdef CT_BUILD_day_of_week
/* Weekday number in the BBS date representation.
 */
short day_of_week(int date)
{
    return cofdat(date) % 7;
}
#else
short day_of_week(int date);
#endif

/* 0002:215e: close module resources. */
#ifdef CT_BUILD_module_shutdown
/* Close module resources.
 */
void   module_shutdown(void)
{
    clsmsg(ct_messages);
    clsbtv(ct_accounts);
    clsbtv(ct_maps);
    clsbtv(ct_tanks);
    fclose(ct_log);
}
#else
void   module_shutdown(void);
#endif

/* 0002:21b6: continue buffered file output on BBS cycle events. */
#ifdef CT_BUILD_module_status
/* Continue buffered file output on BBS cycle events.
 */
void   module_status(void)
{
    setmbk(ct_messages);
    if (ct_status == 240) {
        if (btuoba(usrnum) < 1776)
            btuinj(usrnum, 240);
        else switch (ct_usrptr->substt) {
        case 4:
        case 5:
        case 6:
            if (read_transfer_block()) {
                prf(ct_transfer_format, ct_transfer);
                outprf(usrnum);
            }
            else {
                prf(ct_transfer_format, ct_transfer);
                fclose(ct_downloads[usrnum]);
                ct_usrptr->substt = 1;
                prfmsg(INTRO);
                outprf(usrnum);
                return;
            }
            btuinj(usrnum, 240);
        }
    }
    else
        dfsthn();
}
#else
void   module_status(void);
#endif

/* 0002:22ae: fetch the next block of a user's download. */
#ifdef CT_BUILD_read_transfer_block
/* Fetch the next block of a user's download.
 */
int   read_transfer_block(void)
{
    int i;
    register int character;       /* Result from fgetc */
    setmem(ct_transfer, 239, 0);
    for (i = 0; i < 239; ++i) {
        if ((character = fgetc(ct_downloads[usrnum])) == EOF) {
            ct_transfer[i] = 0;
            return 0;
        }
        ct_transfer[i] = character;
    }
    return 1;
}
#else
int   read_transfer_block(void);
#endif

/* 0002:2306: maintain the general BBS record and purge records on Friday. */
#ifdef CT_BUILD_count_demo_day
/* Maintain the general BBS record and purge records on Friday.
 */
void   count_demo_day(int force)
{
    CtAccount account;            /* Current player account */
    CtGeneral general;            /* General */
    stzcpy(general.userid, ct_general_userid, 30);
    stzcpy(general.module, ct_general_module, 25);
    setbtv(ct_genbb);
    if (obtbtv(&general, &general, 0, 5)) {
        ++general.days_used;
        upvbtv(&general, 112);
    }
    if (day_of_week(today()) == 5 || force) {
        fprintf(ct_log, ct_purge_log1);
        fprintf(ct_log, ct_purge_log2);
        fprintf(ct_log, ct_purge_log3);
        setmbk(ct_messages);
        send_nation_report();
    }
    if (day_of_week(today()) == 5 || force) {
        setbtv(ct_accounts);
        if (qrybtv(NULL, 0, 62)) {
            do {
                gabbtv(&account, absbtv(), 0);
                delbtv();
            } while (qnpbtv(56));
        }
        setbtv(ct_tanks);
        if (qrybtv(NULL, 0, 62)) {
            do {
                gabbtv(NULL, absbtv(), 0);
                delbtv();
            } while (qnpbtv(56));
        }
    }
}
#else
void   count_demo_day(int);
#endif
#else
extern char  ct_fatal_message[];  /* Fatal message */
/* 0003:0000: fatal module error. */
#ifdef CT_BUILD_impact_not_a_missile
/* Fatal module error.
 */
void   impact_not_a_missile(void)
{
    catastro(ct_fatal_message);
}
#else
void   impact_not_a_missile(void);
#endif

/* 0003:0014: parse a weapon slot supplied on the command line. */
#ifdef CT_BUILD_cmd_fire
/* Parse a weapon slot supplied on the command line.
 */
void   cmd_fire(void)
{
    if (ct_margc == 1 || (ct_ctype[(unsigned char)*ct_margv[1] + 1] & 12)) {
        prfmsg(HELPHULL);
        send_to_channel(usrnum);
    }
    else {
        ct_current->combat_timer = 10;
        fire_weapon((int)atol(ct_margv[1]) - 1);
    }
}
#else
void   cmd_fire(void);
#endif

/* 0003:0090: validate a weapon and dispatch its firing routine. */
#ifdef CT_BUILD_fire_weapon
/* Validate a weapon and dispatch its firing routine.
 */
void   fire_weapon(int slot)
{
    ct_slot = slot;
    if (ct_slot < 0 || ct_slot >= 10) {
        prfmsg(BANKEMTY, 10);
        send_to_channel(usrnum);
        return;
    }
    {
        if ((ct_weapon = ct_current->tank->weapons[ct_slot].type) < 0)
            { prfmsg(BANKRELO); send_to_channel(usrnum); return; }
        else if (!(ct_current->tank->weapons[ct_slot].flags & 1))
            { prfmsg(BANKRELO); send_to_channel(usrnum); return; }
        else if (ct_current->tank->weapons[ct_slot].load_timer > 0) {
            if (ct_weapons[ct_weapon].flags & 1)
                prfmsg(BANKRECH);
            else
                prfmsg(WPNREADY);
            send_to_channel(usrnum); return;
        }
        else if (ct_current->target_type == 1)
            { prfmsg(NOTARG2); send_to_channel(usrnum); return; }
        else if ((*(unsigned *)((char *)ct_current->tank + 0x1a0)) & 2)
            { prfmsg(TARGECMO); send_to_channel(usrnum); return; }
        else {
            if ((*(unsigned *)((char *)ct_current->tank + 0x158)) & 2) {
                (*(unsigned *)((char *)ct_current->tank + 0x158)) &= ~2;
                prfmsg(SYSCHARG, ct_cloak.name);
                send_to_channel(usrnum);
            }
            if (rand() % 101 > ct_skills[ct_current->tank->fire_control].reliability) {
                --ct_current->tank->weapons[ct_slot].ammo;
                prfmsg(NOAMMO); send_to_channel(usrnum); return;
            }
            else {
                if (ct_current->target_type == 2) {
                    if (find_target() == -1) {
                        prfmsg(TARGECMU);
                        send_to_channel(usrnum); return;
                    }
                    if ((*(unsigned *)((char *)ct_other->tank + 0x1a0)) & 2) {
                        prfmsg(TARGEOSR, ct_other->tank->name);
                        send_to_channel(usrnum); return;
                    }
                    if (in_neutral_zone((CtActor  *)ct_current)) {
                        prfmsg(HESINNZ);
                        send_to_channel(usrnum); return;
                    }
                    if (in_neutral_zone((CtActor  *)ct_other) && ct_othusn < nterms) {
                        prfmsg(NOTINFAC);
                        send_to_channel(usrnum); return;
                    }
                    ct_distance = tank_distance(ct_current->tank, ct_other->tank);
                    if (ct_skills[ct_current->tank->fire_control].target_range < ct_distance) {
                        prfmsg(TARGFAIL);
                        send_to_channel(usrnum); return;
                    }
                    if (ct_weapons[ct_weapon].range < ct_distance) {
                        prfmsg(TARGNOTU);
                        send_to_channel(usrnum); return;
                    }
                }
                if (ct_current->tank->weapons[ct_slot].ammo <= 0) {
                    if (ct_weapons[ct_weapon].flags & 2)
                        prfmsg(NOTARGET);
                    else
                        prfmsg(NOMORLIF);
                    send_to_channel(usrnum); return;
                }
                else {
                    --ct_current->tank->weapons[ct_slot].ammo;
                    if (ct_current->target_type == 2 && ct_current->target >= nterms &&
                        ct_current->target < nterms + ct_extra_sessions) {
                        ct_other->target = usrnum;
                        ct_other->target_type = 2;
                    }
                    ct_current->tank->weapons[ct_slot].load_timer =
                        ct_current->tank->weapons[ct_slot].reload_time;
                    if (ct_current->target_type == 4)
                        attack_troops();
                    else if (ct_current->target_type == 5)
                        attack_resources();
                    else
                        ct_weapons[ct_weapon].fire();
                    return;
                }
            }
        }
    }
}
#else
void   fire_weapon(int slot);
#endif

/* 0003:0473: validate and select the target session. */
#ifdef CT_BUILD_find_target
/* Validate and select the target session.
 */
int   find_target(void)
{
    int result;                   /* Result */
    int target = ct_current->target; /* Target */
    if (ct_current->target_type == 2 && target >= 0 &&
        target < nterms + ct_extra_sessions &&
        (ct_sessions[target].flags & 1) &&
        !(ct_sessions[target].tank->flags & 1)) {
        ct_other = &ct_sessions[target];
        result = ct_othusn = target;
        return result;

    }
    else {
        ct_other = NULL;
        result = ct_othusn = -1;
    }
    return result;
}
#else
int   find_target(void);
#endif

/* 0003:0533: resolve a direct attack against one target or a bearing. */
#ifdef CT_BUILD_fire_direct
/* Resolve a direct attack against one target or a bearing.
 */
void   fire_direct(void)
{
    CtSession  *target;           /* Target */
    int i;
    if (ct_current->target_type == 2) {
        if (ct_armors[ct_other->tank->armor].immunity & ct_weapons[ct_weapon].flags) {
            prfmsg(YOURIMUN, ct_weapons[ct_weapon].name, ct_other->tank->name);
            send_to_channel(usrnum);
            prfmsg(TOOMUCH, ct_current->tank->name, ct_weapons[ct_weapon].name);
            send_to_channel(ct_othusn);
        }
        else if (ct_skills[ct_current->tank->fire_control].accuracy +
                 terrain_cover((CtActor  *)ct_other) >= rand() % 101) {
            prfmsg(HITYOU, ct_other->tank->name, ct_weapons[ct_weapon].damage);
            send_to_channel(usrnum);
            prfmsg(WHODUNIT, ct_current->tank->name, ct_weapons[ct_weapon].name);
            send_to_channel(ct_othusn);
            damage_tank(ct_other, ct_weapons[ct_weapon].damage, usrnum);
        }
        else {
            prfmsg(MISSDYOU);
            send_to_channel(usrnum);
            prfmsg(MISLCLSR, ct_current->tank->name, ct_weapons[ct_weapon].name);
            send_to_channel(ct_othusn);
        }
    }
    else if (ct_current->target_type == 3) {
        prfmsg(LAUNCH1, ct_weapons[ct_weapon].name, ct_current->target);
        send_to_channel(usrnum);
        target = ct_sessions;
        for (i = 0; i < nterms + ct_extra_sessions; ++target, ++i) {
            if (i == usrnum || !(ct_sessions[i].flags & 1) ||
                in_neutral_zone((CtActor  *)target))
                continue;
            ct_distance = tank_distance(ct_current->tank, target->tank);
            ct_bearing = tank_bearing(ct_current->tank, target->tank);
            if (ct_skills[ct_current->tank->fire_control].target_range < ct_distance ||
                ct_weapons[ct_weapon].range < ct_distance ||
                ct_current->target != ct_bearing)
                continue;
            if (ct_armors[target->tank->armor].immunity & ct_weapons[ct_weapon].flags) {
                prfmsg(YOURIMUN, ct_weapons[ct_weapon].name, target->tank->name);
                send_to_channel(usrnum);
                prfmsg(TOOMUCH, ct_current->tank->name, ct_weapons[ct_weapon].name);
                send_to_channel(i);
            }
            else {
                prfmsg(HITYOU, target->tank->name, ct_weapons[ct_weapon].damage);
                send_to_channel(usrnum);
                prfmsg(WHODUNIT, ct_current->tank->name, ct_weapons[ct_weapon].name);
                send_to_channel(i);
                damage_tank(target, ct_weapons[ct_weapon].damage, usrnum);
            }
        }
    }
    else if (ct_current->target_type == 6) {
        prfmsg(HITHIM);
        send_to_channel(usrnum);
    }
}
#else
void   fire_direct(void);
#endif

/* 0003:0a05: queue a projectile against a session or a map coordinate. */
#ifdef CT_BUILD_launch_missile
/* Queue a projectile against a session or a map coordinate.
 */
void   launch_missile(void)
{
    int i;
    if (ct_current->target_type == 2) {
        for (i = 0; i < 10; ++i)
            if (ct_other->incoming[i].weapon == 0) {
                ct_other->incoming[i].weapon = ct_weapon;
                ct_other->incoming[i].attacker = usrnum;
                ct_other->incoming[i].distance = tank_distance(ct_current->tank, ct_other->tank);
                prfmsg(LAUNCH2, ct_weapons[ct_weapon].name);
                send_to_channel(usrnum);
                if (ct_weapons[ct_weapon].flags & 16) {
                    prfmsg(MAPHEAD, ct_weapons[ct_weapon].name, ct_current->tank->name);
                    send_to_others();
                    return;
                }
                else {
                    prfmsg(LAUNCH3, ct_weapons[ct_weapon].name, ct_current->tank->name);
                    send_to_channel(ct_othusn);
                    return;
                }
            }
        prfmsg(TOOMUC2);
        send_to_channel(usrnum);
    }
    else if (ct_current->target_type == 3) {
        prfmsg(FIRED1);
        send_to_channel(usrnum);
    }
    else if (ct_current->target_type == 6) {
        for (i = 0; i < 10; ++i)
            if (ct_current->outgoing[i].weapon == 0) {
                ct_current->outgoing[i].weapon = ct_weapon;
                ct_current->outgoing[i].prov_row = ct_current->aim_prov_row;
                ct_current->outgoing[i].prov_col = ct_current->aim_prov_col;
                ct_current->outgoing[i].zone_row = ct_current->aim_zone_row;
                ct_current->outgoing[i].zone_col = ct_current->aim_zone_col;
                ct_current->outgoing[i].distance = zone_distance(
                    ct_current->aim_prov_col * 30 + ct_current->aim_zone_col,
                    ct_world_size * 15 -
                        (ct_current->aim_prov_row * 15 + ct_current->aim_zone_row),
                    ct_current->tank->prov_col * 30 + ct_current->tank->zone_col,
                    (ct_world_size * 15) - (ct_current->tank->prov_row * 15 + ct_current->tank->zone_row));
                prfmsg(LAUNCH2, ct_weapons[ct_weapon].name);
                send_to_channel(usrnum);
                if (ct_weapons[ct_weapon].flags & 16) {
                    prfmsg(MAPHEAD, ct_weapons[ct_weapon].name, ct_current->tank->name);
                    send_to_others();
                    return;
                }
                else {
                    prfmsg(LAUNCH3, ct_weapons[ct_weapon].name, ct_current->tank->name);
                    send_to_channel(ct_othusn);
                    return;
                }
            }
        prfmsg(NOBAL4Z);
        send_to_channel(usrnum);
    }
}
#else
void   launch_missile(void);
#endif

#endif

#undef PART01_SEGMENT
#undef PART03_SEGMENT
#undef PART04_SEG
/* NT message index shift applied. */
/* NT PORT DRAFT: verify each function before accepting it.
 * DOS provenance: part02.c; see analysis/input-fingerprints.json. */
/* Cybertank INFCT.DLL, part02: 23 recovered / functions.
 * Build each function independently with build/part02/build.py. The original
 * CODE/DGROUP assignments and linked addresses are in part02_map.json.
 * Borland global expression reuse is needed in addition to the calibrated
 * size flags; reassert -Z- after -Og to retain the observed register reloads.
 * The dispatcher uses structured C with function-local optimizer settings. No raw
 * instruction bytes, copied machine-code bodies, or post-build patches are used. (sic). */
#define margc ct_sdk_margc
#define margv ct_sdk_margv
#define usrptr ct_sdk_usrptr
#include "common.h"
#undef margc
#undef margv
#undef usrptr
extern __declspec(dllimport) int  margc; /* Number of parsed command arguments */
extern __declspec(dllimport) char  *  margv[]; /* Command arguments supplied by the host */
extern __declspec(dllimport) struct user  *  usrptr; /* Current channel's session record */

/* Local ABI recovered from segment 4 references. All layouts are packed. */
#pragma pack(4)
typedef struct {
    char * /* +0x00 */ name;      /* Display name */
    int /* +0x04 */ weapon_banks, /* +0x08 */ weight_limit, /* +0x0C */ min_chassis, /* +0x10 */ cargo_capacity, /* +0x14 */ max_damage;
    int /* +0x18 */ unk_0x18;     /* Unk 0x18 */
    long /* +0x1C */ price;       /* Purchase price */
} Hull;
typedef struct { char  * /* +0x00 */ name; int /* +0x04 */ value; int /* +0x08 */ capacity; long /* +0x0C */ price; } Armor;
typedef struct { char * /* +0x00 */ name; int /* +0x04 */ damage_bonus; int /* +0x08 */ immunity; long /* +0x0C */ price; } Engine;
typedef struct {
    char * /* +0x00 */ name;      /* Display name */
    void (* /* +0x04 */ fire)(void); /* Weapon firing callback */
    void (* /* +0x08 */ impact)(int, int, int, int, int, int); /* Handler invoked when the shot lands */
    int /* +0x0C */ max_ammo, /* +0x10 */ range, /* +0x14 */ reload_time, /* +0x18 */ speed, /* +0x1C */ blast_radius, /* +0x20 */ flags, /* +0x24 */ damage;
    long /* +0x28 */ price;       /* Purchase price */
} Weapon;
typedef struct { int /* +0x00 */ flags, /* +0x04 */ type, /* +0x08 */ damage, /* +0x0C */ reload_time, /* +0x10 */ load_timer, /* +0x14 */ ammo; } Mount;
typedef struct {
    char /* +0x00 */ userid[30];  /* BBS account identifier */
    short /* +0x1E */ id;         /* Id */
    char /* +0x20 */ name[30];    /* Display name */
    short /* +0x3E */ model, /* +0x40 */ hull, /* +0x42 */ chassis, /* +0x44 */ chassis_damage, /* +0x46 */ fire_control, /* +0x48 */ fire_control_damage, /* +0x4A */ armor; /* Model, Hull, Chassis, Chassis damage, Fire control, Fire control damage, Equipped armor */
    short /* +0x4C */ heading, /* +0x4E */ new_heading, /* +0x50 */ top_speed, /* +0x52 */ terrain_limit, /* +0x54 */ speed, /* +0x56 */ new_speed; /* Heading, New heading, Maximum movement speed, Terrain limit, Speed, New speed */
    short /* +0x58 */ prov_row, /* +0x5A */ prov_col, /* +0x5C */ zone_row, /* +0x5E */ zone_col; /* Prov row, Prov col, Zone row, Zone col */
    short /* +0x60 */ max_damage, /* +0x62 */ damage, /* +0x64 */ kills; /* Damage the hull can withstand, Base damage per hit, Kills */
    short /* +0x66 */ flags;      /* Flags */
    Mount /* +0x68 */ mounts[10], /* +0x158 */ systems[10]; /* Mounts, Systems */
    char /* +0x248 */ unk_0x248[8]; /* Unk 0x248 */
} Vehicle;
typedef struct {
    char /* +0x00 */ userid[30];  /* BBS account identifier */
    long /* +0x20 */ score, /* +0x24 */ ruler_score, /* +0x28 */ combat_score; /* Accumulated points, Ruler score, Combat score */
    long /* +0x2C */ cash;        /* Money carried */
    short /* +0x30 */ kills;      /* Kills */
    long /* +0x34 */ population;  /* Population */
    short /* +0x38 */ flags, /* +0x3A */ last_tank_id; /* Flags, Last tank id */
    char /* +0x3C */ nation[30];  /* Nation */
    long /* +0x5C */ debt;        /* Debt */
} Account;
typedef struct { int /* +0x00 */ weapon, /* +0x04 */ owner, /* +0x08 */ distance; } Incoming;
typedef struct {
    short /* +0x00 */ row, /* +0x02 */ col; /* Vertical map coordinate, Horizontal map coordinate */
    char /* +0x04 */ owner[30], /* +0x22 */ name[30]; /* Owner, Display name */
    unsigned char /* +0x40 */ terrain[450], /* +0x202 */ buildings[450]; /* Terrain, Buildings */
    short /* +0x3C4 */ loyalty, /* +0x3C6 */ education, /* +0x3C8 */ aggression; /* Loyalty, Education, Aggression */
    short /* +0x3CA */ farming_labor, /* +0x3CC */ refining_labor, /* +0x3CE */ mining_labor; /* Farming labor, Refining labor, Mining labor */
    short /* +0x3D0 */ grain_quality, /* +0x3D2 */ oil_quality, /* +0x3D4 */ mineral_quality; /* Grain quality, Oil quality, Mineral quality */
    short /* +0x3D6 */ grain, /* +0x3D8 */ oil, /* +0x3DA */ minerals; /* Grain, Oil, Minerals */
    long /* +0x3DC */ population, /* +0x3E0 */ troops, /* +0x3E4 */ max_troops; /* Population, Troops, Maximum troops */
    short /* +0x3E8 */ growth_rate, /* +0x3EA */ levy_rate, /* +0x3EC */ tax_rate, /* +0x3EE */ orders, /* +0x3F0 */ nukes, /* +0x3F2 */ guard_percent; /* Growth rate, Levy rate, Tax rate, Orders, Nukes, Guard percent */
    long /* +0x3F4 */ guard_troops, /* +0x3F8 */ army_troops; /* Guard troops, Army troops */
    char /* +0x3FC */ unk_0x3FC[8]; /* Unk 0x3fc */
} Sector;
typedef struct {
    short /* +0x00 */ channel;    /* Channel */
    char /* +0x02 */ letter;      /* Letter */
    int /* +0x04 */ flags, /* +0x08 */ encrypt_key, /* +0x0C */ target, /* +0x10 */ target_type; /* Flags, Encrypt key, Target, Target type */
    int /* +0x14 */ aim_prov_row, /* +0x18 */ aim_prov_col, /* +0x1C */ aim_zone_row, /* +0x20 */ aim_zone_col; /* Aim prov row, Aim prov col, Aim zone row, Aim zone col */
    int /* +0x24 */ last_attacker, /* +0x28 */ self_destruct, /* +0x2C */ combat_timer; /* Last attacker, Self destruct, Combat timer */
    Incoming /* +0x30 */ incoming[10]; /* Incoming */
    int /* +0xA8 */ outgoing[60]; /* Outgoing */
    Account * /* +0x198 */ account; /* Current player account */
    Sector * /* +0x19C */ province; /* Current map province */
    Vehicle * /* +0x1A0 */ tank;  /* Active tank record */
} Player;
#pragma pack()
extern Hull  hulls[];                  /* 000b:0000 */
extern Armor  armors[];                /* 000b:0078 */
extern Engine  engines[];             /* 000b:00b4 */
extern Weapon  weapons[];              /* 000a:0000 */
extern int  weapon_count;              /* 000a:01e0 */
extern Player  *  current_player;    /* 0009:06a7 */
extern char  bad_hull[], bad_engine[], bad_armor[], bad_weapon[]; /* Bad hull, Bad engine, Bad armor, Bad weapon */
extern char  help_word[], question_word[], mount_format[], empty_format[], newline[]; /* Shop prompts and bank display formats */

#ifdef CT_BUILD_can_buy_hull
/* Can buy hull.
 */
int   can_buy_hull(int item)
{
    if (item >= 6 || item < 0) { prfmsg(NOTENUF, 6); return 0; }
    if (hulls[item].price > current_player->account->cash) {
        prfmsg(BANKSFUL); return 0;
    }
    return 1;
}
#else
int   can_buy_hull(int item);
#endif
#ifdef CT_BUILD_install_hull
/* Install hull.
 */
void   install_hull(int item)
{
    if (item >= 6) catastro(bad_hull, item);
    current_player->tank->hull = item;
    current_player->tank->max_damage = hulls[item].max_damage;
    current_player->tank->damage = 0;
}
#else
void   install_hull(int item);
#endif
#ifdef CT_BUILD_can_buy_armor
/* Can buy armor.
 */
int   can_buy_armor(int item)
{
    if (item >= 7 || item < 0) { prfmsg(NOTENUF, 7); return 0; }
    if (engines[item].price > current_player->account->cash) {
        prfmsg(BANKSFUL); return 0;
    }
    return 1;
}
#else
int   can_buy_armor(int item);
#endif
#ifdef CT_BUILD_install_armor
/* Install armor.
 */
void   install_armor(int item)
{
    if (item >= 7) catastro(bad_engine, item);
    current_player->tank->armor = item;
    current_player->tank->max_damage = current_player->tank->max_damage + engines[item].damage_bonus;
}
#else
void   install_armor(int item);
#endif
#ifdef CT_BUILD_can_buy_chassis
/* Can buy chassis.
 */
int   can_buy_chassis(int item)
{
    if (item >= 5 || item < 0) { prfmsg(NOTENUF, 5); return 0; }
    if (armors[item].price > current_player->account->cash) {
        prfmsg(BANKSFUL); return 0;
    }
    if (hulls[current_player->tank->hull].min_chassis > item) {
        prfmsg(WPNLIST, armors[hulls[current_player->tank->hull].min_chassis].name,
               hulls[current_player->tank->hull].name);
        return 0;
    }
    return 1;
}
#else
int   can_buy_chassis(int item);
#endif
#ifdef CT_BUILD_install_chassis
/* Install chassis.
 */
void   install_chassis(int item)
{
    if (item >= 5) catastro(bad_armor, item);
    current_player->tank->chassis = item;
    current_player->tank->top_speed = armors[item].capacity;
    current_player->tank->terrain_limit = armors[item].value;
}
#else
void   install_chassis(int item);
#endif
#ifdef CT_BUILD_can_buy_weapon
/* Can buy weapon.
 */
int   can_buy_weapon(int item)
{
    int slot;                     /* Slot */
    if (item >= weapon_count || item < 0) { prfmsg(NOTENUF, weapon_count); return 0; }
    if (weapons[item].price > current_player->account->cash) {
        prfmsg(BANKSFUL); return 0;
    }
    for (slot = 0; slot < 10; ++slot)
        if (!(current_player->tank->mounts[slot].flags & 1)) break;
    if (slot >= 10 || slot >= hulls[current_player->tank->hull].weapon_banks) {
        prfmsg(BANKINST); return 0;
    }
    return 1;
}
#else
int   can_buy_weapon(int item);
#endif
#ifdef CT_BUILD_install_weapon
/* Install weapon.
 */
void   install_weapon(register int item, int slot)
{
    if (item >= weapon_count) catastro(bad_weapon, item);
    current_player->tank->mounts[slot].flags |= 1;
    current_player->tank->mounts[slot].type = item;
    current_player->tank->mounts[slot].reload_time = weapons[item].reload_time;
    current_player->tank->mounts[slot].ammo = weapons[item].max_ammo;
    current_player->tank->mounts[slot].damage = 0;
    current_player->tank->mounts[slot].load_timer = 0;
    prfmsg(BANKSARE, weapons[item].name, slot + 1);
}
#else
void   install_weapon(register int item, int slot);
#endif
#ifdef CT_BUILD_show_weapon_banks
extern char nt_pool_410334[];     /* Pooled literal at 410334 */
#define mount_format (nt_pool_410334 + 711)
#define empty_format (nt_pool_410334 + 718)
#define newline (nt_pool_410334 + 541)
/* List the weapons fitted to this hull.
 */
void   show_weapon_banks(void)
{
    int slot;                     /* Slot */
    prfmsg(DEFNONE);
    for (slot = 0; slot < hulls[current_player->tank->hull].weapon_banks; ++slot) {
        if (current_player->tank->mounts[slot].flags & 1)
            prf(mount_format, current_player->tank->mounts[slot].type + 1);
        else prf(empty_format);
    }
    prf(newline);
}
#undef mount_format
#undef empty_format
#undef newline

#else
void   show_weapon_banks(void);
#endif

/* Segment-local command dispatch and purchase flows. */
void   shop_message(int message,int argument);
void   shop_prompt(void);
void   shop_weapon(void);
void   shop_start(void);
void   shop_model(void);
void   shop_hull(void);
void   shop_armor(void);
void   shop_chassis(void);
void   shop_system(void);
void   shop_fire_control(void);
void   shop_tank_name(void);
extern char  bad_state[];         /* Bad state */
void   install_system(int item);
int   can_buy_system(int item);
void   install_fire_control(int item);
char  *   format_number(long value);
extern long  purchase_limit;      /* Purchase limit */
extern char  hidden_template_note[], accessory_format[]; /* Hidden template note, Accessory format */
#pragma pack(4)
typedef struct {
    char * /* +0x00 */ code, * /* +0x04 */ name; /* Code, */
    int /* +0x08 */ timer, /* +0x0C */ counter, /* +0x10 */ unk_0x10; /* Timer, Counter, Unk 0x10 */
    long /* +0x14 */ price;       /* Purchase price */
} Accessory;
typedef struct {
    char * /* +0x00 */ name;      /* Display name */
    int /* +0x04 */ hull, /* +0x08 */ chassis, /* +0x0C */ fire_control, /* +0x10 */ armor; /* Hull, Chassis, Fire control, Equipped armor */
    int /* +0x14 */ weapons[10], /* +0x3C */ systems[10]; /* Weapons, Systems */
    long /* +0x64 */ price;       /* Purchase price */
    int /* +0x68 */ spawn_chance, /* +0x6C */ kill_score; /* Spawn chance, Kill score */
} Preset;
#pragma pack()
extern Accessory  accessories[]; /* 000b:0158 */
extern Preset  presets[];       /* 000b:01b0 */

/* Keep the recovered record offsets under BCC32 (sic). */

#ifdef CT_BUILD_shop_input
/* Dispatch the current tank outfitting prompt.
 */
void   shop_input(void)
{
    if (margc == 0 && usrptr->substt != 285) {
        prfmsg(usrptr->substt);
        if (usrptr->substt == 291) {
        } else {
            shop_prompt();
        }
    
        outprf(usrnum);
        return;
    } else {
        switch (usrptr->substt) {
        case 268: shop_start(); break;
        case 292: shop_model(); break;
        case 278: shop_hull(); break;
        case 280: shop_armor(); break;
        case 282: shop_chassis(); break;
        case 285: shop_weapon(); break;
        case 287: shop_system(); break;
        case 289: shop_fire_control(); break;
        case 291: shop_tank_name(); break;
        default: prf(bad_state); usrptr->substt=0; break;
        }
    
        outprf(usrnum);
        return;
    }
    
}
#else
void   shop_input(void);
#endif

#ifdef CT_BUILD_shop_hull
/* Choose the hull for this tank.
 */
void   shop_hull(void)
{
    int item;                     /* Item */
    if (sameas(margv[0], help_word) || sameas(margv[0], question_word))
        shop_message(375,-1);
    else if (isalpha((unsigned char)*margv[0])) shop_message(270,6);
    else {
        item = (int)atol(margv[0]) - 1;
        if (can_buy_hull(item)) {
            current_player->account->cash -= hulls[item].price;
            install_hull(item);
            prfmsg(usrptr->substt = 280);
        }
        shop_prompt();
    }
}
#else
void   shop_hull(void);
#endif
#ifdef CT_BUILD_shop_armor
/* Choose the armor for this hull.
 */
void   shop_armor(void)
{
    int item;                     /* Item */
    if (sameas(margv[0], help_word) || sameas(margv[0], question_word))
        shop_message(376,-1);
    else if (isalpha((unsigned char)*margv[0])) shop_message(270,7);
    else {
        item = (int)atol(margv[0]) - 1;
        if (can_buy_armor(item)) {
            current_player->account->cash -= engines[item].price;
            install_armor(item);
            prfmsg(usrptr->substt = 282);
        }
        shop_prompt();
    }
}
#else
void   shop_armor(void);
#endif
#ifdef CT_BUILD_shop_chassis
/* Choose the chassis for this tank.
 */
void   shop_chassis(void)
{
    int item;                     /* Item */
    if (sameas(margv[0], help_word) || sameas(margv[0], question_word))
        shop_message(377,-1);
    else if (isalpha((unsigned char)*margv[0])) shop_message(270,5);
    else {
        item = (int)atol(margv[0]) - 1;
        if (can_buy_chassis(item)) {
            current_player->account->cash -= armors[item].price;
            install_chassis(item);
            prfmsg(usrptr->substt = 285);
            show_weapon_banks();
        }
        shop_prompt();
    }
}
#else
void   shop_chassis(void);
#endif
#ifdef CT_BUILD_shop_weapon
/* Choose a weapon and its bank.
 */
void   shop_weapon(void)
{
    int item, slot;               /* Item, Slot */
    if (margc == 0) { prfmsg(usrptr->substt); show_weapon_banks(); shop_prompt(); return; }
    else if (sameas(margv[0], help_word) || sameas(margv[0], question_word)) {
        shop_message(378,-1); return;
    } else if (toupper((unsigned char)*margv[0]) == 'D') { prfmsg(usrptr->substt = 287); shop_prompt(); return; }
    else if (isalpha((unsigned char)*margv[0])) { shop_message(270,weapon_count); return; }
    else {
        item = (int)atol(margv[0]) - 1;
        if (can_buy_weapon(item)) {
            for (slot=0; slot<10; ++slot)
                if (!(current_player->tank->mounts[slot].flags & 1)) break;
            current_player->account->cash -= weapons[item].price;
            install_weapon(item,slot);
            show_weapon_banks();
        }
    }
    shop_prompt();
}
#else
void   shop_weapon(void);
#endif
#ifdef CT_BUILD_shop_start
/* Start outfitting a tank.
 */
void   shop_start(void)
{
    int slot;                     /* Slot */
    switch (toupper((unsigned char)*margv[0])) {
    case '1':
        setmem(current_player->tank,592,0);
        for(slot=0;slot<10;++slot) current_player->tank->mounts[slot].flags=0;
        prfmsg(usrptr->substt = 292);
        shop_prompt(); return;
    case '2':
        if (current_player->account->debt >= purchase_limit) {
            prfmsg(SELFUST,format_number(purchase_limit)); shop_prompt(); return;
        }
        else {
            setmem(current_player->tank,592,0);
            current_player->tank->model = -1;
            for(slot=0;slot<10;++slot) current_player->tank->mounts[slot].flags=0;
            prfmsg(HULL);
            prfmsg(usrptr->substt = 278);
        }
        shop_prompt(); return;
    default: prfmsg(CUSTPMT); break;
    }
    shop_prompt();
}
#else
void   shop_start(void);
#endif
#ifdef CT_BUILD_shop_model
/* Choose a stock tank model or a custom build.
 */
void   shop_model(void)
{
    int item, slot;               /* Item, Slot */
    if (margc == 1 && sameas(margv[0],question_word)) {
        shop_message(usrptr->substt,-1); return;
    }
    if (margc == 2 && sameas(margv[0],help_word)) {
        if (isalpha((unsigned char)*margv[1]) || (item=(int)atol(margv[1]))>8 || item<=0)
            shop_message(270,8);
        else shop_message(292+item,-1);
        return;
    }
    item=-1;
    if (isalpha((unsigned char)*margv[0]) || (item=(int)atol(margv[0]))>8 || item<=0) {
        if ((usrptr->flags & 64L) && item<=14 && item>8) {
            prf(hidden_template_note); outprf(usrnum);
        } else { shop_message(270,8); return; }
    }
    --item;
    if (presets[item].price > current_player->account->cash) {
        shop_message(271,-1); return;
    }
    if (current_player->account->debt >= purchase_limit && presets[item].price>0L) {
        prfmsg(SELFUST,format_number(purchase_limit)); shop_prompt(); return;
    }
    current_player->account->cash -= presets[item].price;
    current_player->tank->model=item;
    install_hull(presets[item].hull);
    install_armor(presets[item].armor);
    install_chassis(presets[item].chassis);
    install_fire_control(presets[item].fire_control);
    for(slot=0;slot<10;++slot)
        if(presets[item].weapons[slot]>-1) install_weapon(presets[item].weapons[slot],slot);
    for(slot=0;slot<10;++slot)
        if(presets[item].systems[slot]>-1) install_system(presets[item].systems[slot]);
    clrprf();
    prfmsg(usrptr->substt=291);
}
#else
void   shop_model(void);
#endif
#ifdef CT_BUILD_shop_system
/* Choose a defense system.
 */
void   shop_system(void)
{
    int item, count;              /* Item, Count */
    if(sameas(margv[0],help_word) || sameas(margv[0],question_word)) shop_message(379,-1);
    else if(toupper((unsigned char)*margv[0])=='D') {
        prfmsg(usrptr->substt=289); shop_prompt();
    } else if(toupper((unsigned char)*margv[0])=='V') {
        count=0;
        for(item=0;item<10;++item)
            if(current_player->tank->systems[item].flags & 1) {
                prf(accessory_format,accessories[item].code,accessories[item].name);
                ++count;
            }
        if(!count) prfmsg(DEFALRDY);
        shop_prompt();
    } else if(isalpha((unsigned char)*margv[0])) shop_message(270,5);
    else {
        item=(int)atol(margv[0])-1;
        if(can_buy_system(item)) {
            current_player->account->cash-=accessories[item].price;
            install_system(item);
        }
        shop_prompt();
    }
}
#else
void   shop_system(void);
#endif

/* Segment 3 uses the segment 10 local weapon catalog and map key. */
extern Weapon  local_weapons[];   /* Local weapons */
extern int  selected_weapon;      /* Selected weapon */
extern short sector_key[2];       /* Sector key */
extern int  world_height;         /* World height */
extern int  extra_players;        /* Extra players */
extern Player  *  players;        /* Players */
extern void  *  sector_btv;       /* Sector btv */
extern FILE  *  event_log;        /* Event log */
extern char  event_text[];        /* Shared by attack_troops and destroy_tank */
extern char  map_log_format[], coordinate_format[], name_format[]; /* Map log format, Coordinate format, Name format */
extern char  capture_log_format[], destroy_log_format[]; /* Capture log format, Destroy log format */
extern char  supply1_name[], supply2_name[], supply3_name[]; /* Supply1 name, Supply2 name, Supply3 name */
int   zone_distance(int x1,int y1,int x2,int y2);
void   send_to_channel(int channel);
void   send_to_user(char  *owner);
void   devastate_zone(int sx,int sy,int row,int column);

#ifdef CT_BUILD_missile_impact
/* Missile impact.
 */
void   missile_impact(int item,int owner,int sx,int sy,int row,int column)
{
    typedef int AliasType_extra_players;
    typedef Weapon AliasType_local_weapons;
    typedef Player  * AliasType_players;
    typedef int AliasType_world_height;

    int distance, channel, x, y;  /* Result from zone_distance, Channel */
    Player  *p;
    x=sy*30+column;
    y=(*(AliasType_world_height *)&ct_world_size)*15-(sx*15+row);
    for(channel=0,p=(*(AliasType_players *)&ct_sessions);channel<nterms+(*(AliasType_extra_players *)&ct_extra_sessions);++channel,++p) {
        if(p->flags & 1) {
            distance=zone_distance(x,y,p->tank->prov_col*30+p->tank->zone_col,
                                (*(AliasType_world_height *)&ct_world_size)*15-(p->tank->prov_row*15+p->tank->zone_row));
            if(((AliasType_local_weapons *)&ct_weapons)[item].blast_radius >= distance) {
                prfmsg(MISLIMP3,((AliasType_local_weapons *)&ct_weapons)[item].name,((AliasType_local_weapons *)&ct_weapons)[item].damage,
                       (char  *)p->tank+32);
                send_to_channel(owner);
                if(distance==0)
                    prfmsg(MISLIMP4,((AliasType_local_weapons *)&ct_weapons)[item].name,(char  *)(*(AliasType_players *)&ct_sessions)[owner].tank+0x20,
                           ((AliasType_local_weapons *)&ct_weapons)[item].damage);
                else prfmsg(NUKEIMP,((AliasType_local_weapons *)&ct_weapons)[item].damage,((AliasType_local_weapons *)&ct_weapons)[item].name);
                send_to_channel(channel);
                damage_tank(p,((AliasType_local_weapons *)&ct_weapons)[item].damage,owner);
            }
            clrprf();
        }
    }
}
#else
void   missile_impact(int item,int owner,int sx,int sy,int row,int column);
#endif

#ifdef CT_BUILD_nuclear_impact
/* Nuclear impact.
 */
void   nuclear_impact(int item,int owner,int sx,int sy,int row,int column)
{
    typedef int AliasType_extra_players;
    typedef Weapon AliasType_local_weapons;
    typedef Player  * AliasType_players;
    typedef int AliasType_world_height;

    int distance, channel, x, y;  /* Result from zone_distance, Channel */
    Player  *p;
    x=sy*30+column;
    y=(*(AliasType_world_height *)&ct_world_size)*15-(sx*15+row);
    prfmsg(AMSHITIT,sx,sy);
    send_to_all();
    for(channel=0,p=(*(AliasType_players *)&ct_sessions);channel<nterms+(*(AliasType_extra_players *)&ct_extra_sessions);++channel,++p) {
        if(p->flags & 1) {
            distance=zone_distance(x,y,p->tank->prov_col*30+p->tank->zone_col,
                                (*(AliasType_world_height *)&ct_world_size)*15-(p->tank->prov_row*15+p->tank->zone_row));
            if(((AliasType_local_weapons *)&ct_weapons)[item].blast_radius >= distance) {
                prfmsg(MISLIMP3,((AliasType_local_weapons *)&ct_weapons)[item].name,((AliasType_local_weapons *)&ct_weapons)[item].damage,
                       (char  *)p->tank+32);
                send_to_channel(owner);
                if(distance==0)
                    prfmsg(MISLIMP4,((AliasType_local_weapons *)&ct_weapons)[item].name,(char  *)(*(AliasType_players *)&ct_sessions)[owner].tank+0x20,
                           ((AliasType_local_weapons *)&ct_weapons)[item].damage);
                else prfmsg(NUKEIMP,((AliasType_local_weapons *)&ct_weapons)[item].damage,((AliasType_local_weapons *)&ct_weapons)[item].name);
                send_to_channel(channel);
                damage_tank(p,((AliasType_local_weapons *)&ct_weapons)[item].damage,owner);
            }
            clrprf();
        }
    }
    devastate_zone(sx,sy,row,column);
}
#else
void   nuclear_impact(int item,int owner,int sx,int sy,int row,int column);
#endif

#ifdef CT_BUILD_devastate_zone
/* Devastate zone.
 */
void   devastate_zone(int sx,int sy,int row,int column)
{
    typedef FILE  * AliasType_event_log;
    typedef void  * AliasType_sector_btv;

    Sector sector;                /* Sector */
    setbtv((*(AliasType_sector_btv *)&ct_maps));
    sector.row=sx; sector.col=sy;
    if(obtbtv(&sector,&sector,0,5)) {
        sector.terrain[(row)*30+(column)]=1;
        if(column-1>=0) sector.terrain[row*30+column-1]=1;
        if(column+1<30) sector.terrain[row*30+column+1]=1;
        if(row-1>=0) {
            sector.terrain[row*30+column-30]=1;
            if(column-1>=0) sector.terrain[row*30+column-31]=1;
            if(column+1<30) sector.terrain[row*30+column-29]=1;
        }
        if(row+1<15) {
            sector.terrain[row*30+column+30]=1;
            if(column-1>=0) sector.terrain[row*30+column+29]=1;
            if(column+1<30) sector.terrain[row*30+column+31]=1;
        }
        updbtv(&sector);
        fprintf((*(AliasType_event_log *)&ct_log),map_log_format,sx,sy,sector.name);
    }
}
#else
void   devastate_zone(int sx,int sy,int row,int column);
#endif
#ifdef CT_BUILD_launch_antiradar
/* Launch antiradar.
 */
void   launch_antiradar(void)
{
    typedef Player  * AliasType_current_player;
    typedef int AliasType_extra_players;
    typedef Weapon AliasType_local_weapons;
    typedef Player  * AliasType_players;
    typedef int AliasType_selected_weapon;

    int slot, channel;            /* Slot, Channel */
    Player  *p;
    slot=0;
    for(channel=0,p=(*(AliasType_players *)&ct_sessions);channel<nterms+(*(AliasType_extra_players *)&ct_extra_sessions);++channel,++p) {
        if((((int  *)((char  *)p->tank+0x1a0))[0] & 2) && channel!=usrnum &&
           tank_distance((*(AliasType_current_player *)&ct_current)->tank,p->tank)<=((AliasType_local_weapons *)&ct_weapons)[(*(AliasType_selected_weapon *)&ct_weapon)].range) {
            slot=1; break;
        }
    }
    if(!slot) { prfmsg(FCR1A); send_to_channel(usrnum); return; }
    else {
        for(slot=0;slot<10;++slot) {
            if(p->incoming[slot].weapon==0) {
                p->incoming[slot].weapon=(*(AliasType_selected_weapon *)&ct_weapon);
                p->incoming[slot].owner=usrnum;
                p->incoming[slot].distance=tank_distance((*(AliasType_current_player *)&ct_current)->tank,p->tank);
                prfmsg(LAUNCH2,((AliasType_local_weapons *)&ct_weapons)[(*(AliasType_selected_weapon *)&ct_weapon)].name);
                send_to_channel(usrnum);
                prfmsg(LAUNCH3,((AliasType_local_weapons *)&ct_weapons)[(*(AliasType_selected_weapon *)&ct_weapon)].name,(char  *)(*(AliasType_current_player *)&ct_current)->tank+0x20);
                send_to_channel(channel);
                return;
            }
        }
        prfmsg(TOOMUC2);
    }
    send_to_channel(usrnum);
}
#else
void   launch_antiradar(void);
#endif
#ifdef CT_BUILD_attack_troops
/* Attack troops.
 */
void   attack_troops(void)
{
    typedef Player  * AliasType_current_player;
    typedef FILE  * AliasType_event_log;
    typedef Weapon AliasType_local_weapons;
    typedef void  * AliasType_sector_btv;
    typedef int AliasType_selected_weapon;

    long damage;                  /* Base damage per hit */
    setbtv((*(AliasType_sector_btv *)&ct_maps));
    sector_key[0]=(*(AliasType_current_player *)&ct_current)->tank->prov_row;
    sector_key[1]=(*(AliasType_current_player *)&ct_current)->tank->prov_col;
    obtbtv((*(AliasType_current_player *)&ct_current)->province,sector_key,0,5);
    if((*(AliasType_current_player *)&ct_current)->province->buildings[(*(AliasType_current_player *)&ct_current)->tank->zone_row*30+(*(AliasType_current_player *)&ct_current)->tank->zone_col] & 1) {
        damage=rand()%((AliasType_local_weapons *)&ct_weapons)[(*(AliasType_selected_weapon *)&ct_weapon)].damage*10+10;
        if((*(AliasType_current_player *)&ct_current)->province->army_troops>0L) {
            prfmsg(ATKRMIS,l2as(damage));
            (*(AliasType_current_player *)&ct_current)->province->army_troops-=damage;
            if((*(AliasType_current_player *)&ct_current)->province->army_troops<=0L) (*(AliasType_current_player *)&ct_current)->province->army_troops=0L;
            (*(AliasType_current_player *)&ct_current)->province->troops=(*(AliasType_current_player *)&ct_current)->province->army_troops+(*(AliasType_current_player *)&ct_current)->province->guard_troops;
            send_to_channel(usrnum);
        } else {
            prfmsg(ATKRMIS,l2as(damage));
            send_to_channel(usrnum);
            (*(AliasType_current_player *)&ct_current)->province->guard_troops-=damage;
            if((*(AliasType_current_player *)&ct_current)->province->guard_troops<=0L) (*(AliasType_current_player *)&ct_current)->province->guard_troops=0L;
            (*(AliasType_current_player *)&ct_current)->province->troops=(*(AliasType_current_player *)&ct_current)->province->army_troops+(*(AliasType_current_player *)&ct_current)->province->guard_troops;
            if((*(AliasType_current_player *)&ct_current)->province->guard_troops<=0L) {
                (*(AliasType_current_player *)&ct_current)->province->guard_troops=0L;
                (*(AliasType_current_player *)&ct_current)->flags &= ~16;
                (*(AliasType_current_player *)&ct_current)->flags &= ~32;
                (*(AliasType_current_player *)&ct_current)->target_type=1;
                (*(AliasType_current_player *)&ct_current)->province->buildings[(*(AliasType_current_player *)&ct_current)->tank->zone_row*30+(*(AliasType_current_player *)&ct_current)->tank->zone_col] &= ~1;
                prfmsg(ATKLOST2);
                send_to_channel(usrnum);
                if((*(AliasType_current_player *)&ct_current)->province->name[0]==0)
                    sprintf(event_text,coordinate_format,(*(AliasType_current_player *)&ct_current)->province->row,(*(AliasType_current_player *)&ct_current)->province->col);
                else sprintf(event_text,name_format,(*(AliasType_current_player *)&ct_current)->province->name);
                fprintf((*(AliasType_event_log *)&ct_log),capture_log_format,event_text,
                        (*(AliasType_current_player *)&ct_current)->account->nation[0]==0 ? (*(AliasType_current_player *)&ct_current)->account->userid : (*(AliasType_current_player *)&ct_current)->account->nation);
                prfmsg(ATKHELP,(*(AliasType_current_player *)&ct_current)->province->name,(*(AliasType_current_player *)&ct_current)->tank->prov_row,(*(AliasType_current_player *)&ct_current)->tank->prov_col);
                send_to_user((*(AliasType_current_player *)&ct_current)->province->owner);
                setmem((*(AliasType_current_player *)&ct_current)->province->owner,30,0);
            }
        }
        updbtv((*(AliasType_current_player *)&ct_current)->province);
    } else if((*(AliasType_current_player *)&ct_current)->province->buildings[(*(AliasType_current_player *)&ct_current)->tank->zone_row*30+(*(AliasType_current_player *)&ct_current)->tank->zone_col] & 2) {
        damage=rand()%((AliasType_local_weapons *)&ct_weapons)[(*(AliasType_selected_weapon *)&ct_weapon)].damage*10+10;
        (*(AliasType_current_player *)&ct_current)->province->army_troops-=damage;
        if((*(AliasType_current_player *)&ct_current)->province->army_troops<=0L) (*(AliasType_current_player *)&ct_current)->province->army_troops=0L;
        (*(AliasType_current_player *)&ct_current)->province->troops=(*(AliasType_current_player *)&ct_current)->province->army_troops+(*(AliasType_current_player *)&ct_current)->province->guard_troops;
        prfmsg(ATKRMIS,l2as(damage));
        send_to_channel(usrnum);
        if((*(AliasType_current_player *)&ct_current)->province->army_troops<=0L) {
            (*(AliasType_current_player *)&ct_current)->province->army_troops=0L;
            (*(AliasType_current_player *)&ct_current)->flags &= ~16;
            (*(AliasType_current_player *)&ct_current)->flags &= ~32;
            (*(AliasType_current_player *)&ct_current)->target_type=1;
            (*(AliasType_current_player *)&ct_current)->province->buildings[(*(AliasType_current_player *)&ct_current)->tank->zone_row*30+(*(AliasType_current_player *)&ct_current)->tank->zone_col] &= ~2;
            prfmsg(ATKLOST1);
            send_to_channel(usrnum);
            if((*(AliasType_current_player *)&ct_current)->province->name[0]==0)
                sprintf(event_text,coordinate_format,(*(AliasType_current_player *)&ct_current)->province->row,(*(AliasType_current_player *)&ct_current)->province->col);
            else sprintf(event_text,name_format,(*(AliasType_current_player *)&ct_current)->province->name);
            fprintf((*(AliasType_event_log *)&ct_log),destroy_log_format,event_text,
                    (*(AliasType_current_player *)&ct_current)->account->nation[0]==0 ? (*(AliasType_current_player *)&ct_current)->account->userid : (*(AliasType_current_player *)&ct_current)->account->nation);
            prfmsg(ATKWON2,(*(AliasType_current_player *)&ct_current)->tank->prov_row,(*(AliasType_current_player *)&ct_current)->tank->prov_col);
            send_to_user((*(AliasType_current_player *)&ct_current)->province->owner);
        }
        updbtv((*(AliasType_current_player *)&ct_current)->province);
    } else { prfmsg(ATKTRG1); send_to_channel(usrnum); }
}
#else
void   attack_troops(void);
#endif
#ifdef CT_BUILD_attack_resources
/* Attack resources.
 */
void   attack_resources(void)
{
    typedef Player  * AliasType_current_player;
    typedef Weapon AliasType_local_weapons;
    typedef void  * AliasType_sector_btv;
    typedef int AliasType_selected_weapon;

    int chance, selection;        /* Chance, Selection */
    setbtv((*(AliasType_sector_btv *)&ct_maps));
    sector_key[0]=(*(AliasType_current_player *)&ct_current)->tank->prov_row;
    sector_key[1]=(*(AliasType_current_player *)&ct_current)->tank->prov_col;
    obtbtv((*(AliasType_current_player *)&ct_current)->province,sector_key,0,5);
    if(((*(AliasType_current_player *)&ct_current)->province->buildings[(*(AliasType_current_player *)&ct_current)->tank->zone_row*30+(*(AliasType_current_player *)&ct_current)->tank->zone_col] & 1) ||
       ((*(AliasType_current_player *)&ct_current)->province->buildings[(*(AliasType_current_player *)&ct_current)->tank->zone_row*30+(*(AliasType_current_player *)&ct_current)->tank->zone_col] & 2)) {
        chance=((AliasType_local_weapons *)&ct_weapons)[(*(AliasType_selected_weapon *)&ct_weapon)].damage;
        if(rand()%100+1<chance) {
            /* Transient selector occupies AX on the exclusive branch paths. */
            selection=rand()%3+1;
            if(selection==1) {
                if((*(AliasType_current_player *)&ct_current)->province->grain>0) {
                    --(*(AliasType_current_player *)&ct_current)->province->grain; prfmsg(ATKRKIL2,supply1_name);
                } else prfmsg(ATKWON1,supply1_name);
            } else if(selection==2) {
                if((*(AliasType_current_player *)&ct_current)->province->oil>0) {
                    --(*(AliasType_current_player *)&ct_current)->province->oil; prfmsg(ATKRKIL2,supply2_name);
                } else prfmsg(ATKWON1,supply2_name);
            } else {
                if((*(AliasType_current_player *)&ct_current)->province->minerals>0) {
                    --(*(AliasType_current_player *)&ct_current)->province->minerals; prfmsg(ATKRKIL2,supply3_name);
                } else prfmsg(ATKWON1,supply3_name);
            }
            updbtv((*(AliasType_current_player *)&ct_current)->province);
        } else prfmsg(ATKRKIL1);
    } else prfmsg(ATKTRG1);
    send_to_channel(usrnum);
}
#else
void   attack_resources(void);
#endif

#undef PART01_SEGMENT
#undef PART03_SEGMENT
#undef PART04_SEG
