/* part01.c - DOS Cybertank routines from init__infct through launch_missile. */

#include <stddef.h>
#include "gcomm.h"
#include "majorbbs.h"
#include "cybtank.h"
#include "../INFCTMSG.H"
/* Recovered Borland C 3.1 source. Original NE addresses identify routines.
 * Compile each CODE subset with -DPART01_SEGMENT=2 or 3. */

extern Terrain far terrain_types[7]; /* Terrain symbols and combat modifiers */

 /* 0009:06ab, stride 0xd9 */
extern int far nterms;            /* Number of terminal slots */
 /* MAJORBBS ordinal 437 */
extern int far usrnum;            /* Current BBS channel number */
 /* MAJORBBS ordinal 628 */
 /* MAJORBBS ordinal 463 */
 /* MAJORBBS ordinal 113 */

/* Opaque data-segment storage; these are declarations, not recovered definitions. */
 /* NE 0009:0000 */
 /* NE 000a:0000 */
 /* NE 000b:0000 */
 /* NE 000c:0000 */
 /* NE 000d:0000 */
 /* NE 000e:0000 */
 /* NE 000f:0000 */
 /* NE 0010:0000 */
 /* NE 0011:0000 */
 /* NE 0012:0000 */
 /* NE 0013:0000 */
 /* NE 0014:0000 */
 /* NE 0015:0000 */
 /* NE 0016:0000 */
 /* NE 0017:0000 */
 /* NE 0018:0000 */
 /* NE 0019:0000 */
/* The larger routines retain global expression reuse in the original.
 * Keep this source pragma with the calibrated command-line flags. */
#pragma option -Og

#ifndef PART01_SEGMENT
#define PART01_SEGMENT 2
#endif
#undef setmem

extern struct usracc far *far usaptr; /* Current caller's account record */

extern struct user far *far usrptr; /* Current channel's session record */

extern int far status;            /* Status */

extern struct btvblk far *account_db; /* Btrieve handle for player accounts */

extern struct btvblk far *province_db; /* Btrieve handle for map provinces */

extern struct btvblk far *tank_db; /* Btrieve handle for tank records */

extern FILE *infct_messages;      /* Game message catalog */

extern FILE *daily_log;           /* Daily activity log stream */

extern struct btvblk far *far genbb; /* Host database control block */

extern FILE *transfer_files[256]; /* Open transfer streams by channel */

extern char transfer_block[240];  /* File transfer buffer */

#if PART01_SEGMENT == 2
#define CT_STORAGE near
#else
#define CT_STORAGE far
#endif
extern Session far *CT_STORAGE current_session;

extern Session far *CT_STORAGE sessions;

extern Session far *CT_STORAGE other_session;

extern int CT_STORAGE mechanoid_count;

extern long starting_cash;        /* Starting cash */

extern double one_percent;        /* One percent */

extern int neutral_zone_enabled;  /* Neutral zone enabled */
extern int neutral_zone_row;      /* Neutral zone row */
extern int neutral_zone_col;      /* Neutral zone col */

extern int CT_STORAGE map_size;

extern char no_province_text[];   /* Used by reset_session */

extern char demo_record_userid[]; /* Demo record userid */
extern char module_id[];          /* Module id */

extern char demo_reset_log[];     /* Demo reset log */
extern char demo_contact_log[];   /* Demo contact log */
extern char demo_publisher_log[]; /* Demo publisher log */
extern char demo_vendor_log[];    /* Demo vendor log */

extern float one_million;         /* One million */
extern float one_quarter;         /* One quarter */
extern float ten;                 /* Ten */

extern double five_percent;       /* Five percent */
extern double fifteen_percent;    /* Fifteen percent */

extern int minerals_per_nuke;     /* Minerals per nuke */

extern char starvation_log[];     /* Starvation log */
extern char unrest_log[];         /* Unrest log */
extern char revolt_log[];         /* Revolt log */
extern char unnamed_province[];   /* Unnamed province */

extern struct module infct_module; /* Module callback table */

extern int module_number;         /* Host-assigned module identifier */
extern int game_credit_rate;      /* Game credit rate */
extern int loan_interest;         /* Loan interest */
extern int max_user_tanks;        /* Maximum user tanks */

extern int registered;            /* Module registration status */
extern int demo_expired;          /* Demo time limit reached */

extern char far *activation_code; /* Module registration text */

extern char far *nation_report_name; /* Nation report name */

extern char far *heroes_file_name; /* Heroes file name */

extern long default_debt;         /* Default debt */
extern long superpower_population; /* Superpower population */

extern long min_balance_to_give;  /* Minimum balance to give */
extern long max_single_loan;      /* Maximum single loan */
extern long max_total_loans;      /* Maximum total loans */
extern long factory_cost;         /* Factory cost */
extern long capital_cost;         /* Capital cost */

extern int top_player_count;      /* Top player count */
extern int hunting_range;         /* Hunting range */
extern int min_kills_hunted;      /* Minimum kills hunted */
extern int allow_hunting_packs;   /* Allow hunting packs */
extern int allow_gang_up;         /* Allow gang up */
extern int max_factories;         /* Maximum factories */
extern int shield_absorption;     /* Shield absorption */
extern int screen_absorption;     /* Screen absorption */
extern int antimissile_percent;   /* Antimissile percent */
extern int color_maps;            /* Color maps label */

extern char module_file[];        /* Module file */
extern char message_file[];       /* Message file */
extern char account_file[];       /* Account file */
extern char province_file[];      /* Province file */
extern char tank_file[];          /* Tank file */

extern char memory_warning_detail[]; /* Memory warning detail */

extern char empty_text[];         /* Shared by init__infct and module_midnight */
extern char memory_warning[];     /* Memory warning */
extern char daily_log_name[];     /* Filename for the daily activity log */
extern char mode_write_text[];    /* Used by init__infct */
extern char mode_read_text[];     /* Shared by module_input and module_midnight */
extern char log_open_error[];     /* Log open error */

extern char report_title[];       /* Report title */
extern char report_date_format[]; /* Report date format */
extern char report_rule[];        /* Report rule */
extern char report_military[];    /* Report military */

extern char demo_warning[];       /* Demo warning */
extern char expired_warning[];    /* Expired warning */

extern struct sysvbl far sv;      /* Host system variables */

extern FILE *previous_report;     /* Previous report */

extern char midnight_begin_log[]; /* Midnight begin log */
extern char midnight_reset_log[]; /* Midnight reset log */
extern char midnight_provinces_log[]; /* Midnight provinces log */
extern char report_affairs[];     /* Report affairs */

extern char midnight_players_log[]; /* Midnight players log */
extern char report_diplomatic[];  /* Report diplomatic */
extern char superpower_gained_log[]; /* Superpower gained log */
extern char superpower_lost_log[]; /* Superpower lost log */
extern char loan_default_log[];   /* Loan default log */
extern char midnight_end_log[];   /* Midnight end log */

extern int far mmucrr;            /* Host menu context */

extern char far input[];          /* Current line of caller input */

extern char module_version[];     /* Module version */
extern char no_report_text[];     /* Used by module_input */
extern char no_heroes_file_text[]; /* Used by module_input */
extern char clear_screen_text[];  /* Used by module_input */
extern char exit_word[];          /* Used by module_input */

extern unsigned char logon_ad_counter; /* Logon ad counter */

extern int logon_ads;             /* Logon ads */
extern int logon_ad_frequency;    /* Logon ad frequency */
extern int logon_top_players;     /* Logon top players */

extern TankModel far tank_models[14]; /* Tank models */

extern char custom_model_text[];  /* Used by list_user_tanks */

extern char transfer_format[];    /* Transfer format */

extern int far margc;             /* Number of parsed command arguments */

extern int far othusn;            /* Other user's channel number */

extern char far *far margv[]; /* Command arguments supplied by the host */

extern unsigned char far _ctype[]; /* Ctype */

#if PART01_SEGMENT == 3

extern WeaponType weapon_types[16]; /* Weapon types */

extern FireControlType far fire_control_types[5]; /* Fire control types */

extern SystemType far system_types[5]; /* System types */

extern ArmorType far armor_types[7]; /* Armor types */

extern int fire_bank;             /* Fire bank */
extern int fire_type;             /* Fire type */
extern int fire_distance;         /* Fire distance */
extern int fire_bearing;          /* Fire bearing */

#endif

#if PART01_SEGMENT == 2

/* 0002:0000: register the module, read options, and allocate sessions. */
void far _loadds init__infct(void)
{
    unsigned size;                /* Size */
    long memory;                  /* Memory */
    int terminal_count;           /* Terminal count */
    DemoRecord general;           /* General */
    register int i;
    stzcpy(infct_module.descrp, gmdnam(module_file), 25);
    module_number = register_module(&infct_module);
    infct_messages = opnmsg(message_file);
    account_db = opnbtv(account_file, 125);
    province_db = opnbtv(province_file, 1026);
    tank_db = opnbtv(tank_file, 350);
    activation_code = stgopt(ACTVCODE);
    logon_ads = ynopt(ADVERTIZ);
    logon_ad_frequency = numopt(ADVERFRQ, 1, 32767);
    logon_top_players = ynopt(EGOTRIP);
    map_size = numopt(WORLDSZ, 2, 50);
    game_credit_rate = numopt(GAMECCR, 0, 32767);
    starting_cash = lngopt(INITCASH, 0L, 100000000L);
    min_balance_to_give = lngopt(GIVMBAL, 0L, 1000000L);
    max_single_loan = lngopt(BANKMAXB, 0L, 100000000L);
    max_total_loans = lngopt(BANKTOTB, 0L, 100000000L);
    loan_interest = numopt(BANKIRAT, 0, 100);
    default_debt = lngopt(BANKARRS, 0L, 100000000L);
    max_user_tanks = numopt(MAXAFVS, 0, 10);
    top_player_count = numopt(NUMTOP, 0, 32767);
    superpower_population = lngopt(SUPERNUM, 0L, 100000000L);
    mechanoid_count = numopt(NUMCGO, 0, 26);
    hunting_range = numopt(HUNTRANG, 0, 32767);
    min_kills_hunted = numopt(MINKILLS, 0, 500);
    allow_hunting_packs = ynopt(HUNTPACK);
    allow_gang_up = ynopt(GANGUP);
    max_factories = numopt(MAXFACRY, 0, 450);
    factory_cost = lngopt(CASH4FAC, 0L, 100000000L);
    capital_cost = lngopt(CASH4CAP, 0L, 100000000L);
    shield_absorption = numopt(SHIDAM, 0, 32767);
    screen_absorption = numopt(SCRDAM, 0, 32767);
    antimissile_percent = numopt(SHOOTDWN, 0, 100);
    minerals_per_nuke = numopt(MIN4NUKE, 1, 32767);
    color_maps = ynopt(USECOLOR);
    neutral_zone_enabled = ynopt(HAVENZ);
    neutral_zone_row = numopt(NZROW, 0, 9999);
    neutral_zone_col = numopt(NZCOL, 0, 9999);
    nation_report_name = stgopt(WARRPT);
    heroes_file_name = stgopt(35);
    memory = (nterms + mechanoid_count) * (long)sizeof(Session);
    if (memory >= 65000L)
        shocst(memory_warning, memory_warning_detail);
    sessions = alcmem(size = (nterms + mechanoid_count) * sizeof(Session));
    setmem(sessions, size, 0);
    for (i = 0, current_session = sessions;
         i < (terminal_count = nterms) + mechanoid_count; ++i, ++current_session) {
        current_session->tank = alcmem(350);
        setmem(current_session->tank, 350, 0);
        current_session->account = alcmem(125);
        setmem(current_session->account, 125, 0);
        current_session->province = alcmem(1026);
        setmem(current_session->province, 1026, 0);
    }
    for (i = terminal_count; i < nterms + mechanoid_count; ++i)
        create_mechanoid(i);
    prf(empty_text);
    clrprf();
    if ((daily_log = fopen(daily_log_name, mode_write_text)) == NULL)
        catastro(log_open_error, daily_log_name);
    fprintf(daily_log, report_title);
    fprintf(daily_log, report_date_format, ncedat(today()));
    fprintf(daily_log, report_rule);
    fprintf(daily_log, report_military);
    rtkick(3, movement_tick);
    rtkick(6, weapons_tick);
    rtkick(6, repair_tick);
    rtkick(4, ground_forces_tick);
    rtkick(4, mechanoid_tick);
    registered = check_activation(module_id, activation_code);
    usrnum = -1;
    if (!registered) {
        stzcpy(general.userid, demo_record_userid, 30);
        stzcpy(general.module, module_id, 25);
        setbtv(genbb);
        if (obtbtv(&general, &general, 0, 5)) {
            if (general.days_used > 14)
                demo_expired = 1;
        }
        else {
            general.days_used = 0;
            invbtv(&general, 107);
        }
        if ((unsigned char)sv.spare[31] > 20)
            demo_expired = 1;
        if (!registered)
            shocst(demo_warning, empty_text);
        if (demo_expired)
            shocst(expired_warning, empty_text);
    }
}

/* 0002:061b: dispatch menu, tank-selection, and in-game input. */
int far _loadds module_input(void)
{
    setmbk(infct_messages);
    setbtv(account_db);
    current_session = &sessions[usrnum];
    switch (usrptr->substt) {
    case 0:
        if (!(current_session->flags & 2)) {
            if (!obtbtv(current_session->account, usaptr->userid, 0, 5))
                create_account();
            current_session->flags |= 2;
        }
        prfmsg(MENUHEAD, module_version);
        prfmsg(LONGMENU);
        outprf(usrnum);
        usrptr->substt = 1;
        break;
    case 1:
        if (margc == 0) {
            prfmsg(SHRTMENU);
            outprf(usrnum);
            break;
        }
        if (margc != 1)
            break;
        switch (toupper((unsigned char)*margv[0])) {
        case '1':
            if (!hasmkey(3)) {
                prfmsg(GETALIFE);
                prfmsg(SHRTMENU);
                outprf(usrnum);
                break;
            }
            if (demo_expired) {
                prfmsg(NOTREG);
                prfmsg(SHRTMENU);
                outprf(usrnum);
                break;
            }
            if (!list_user_tanks()) {
                prfmsg(GETASHIP);
                prfmsg(SHRTMENU);
                outprf(usrnum);
                break;
            }
            usrptr->substt = 2;
            outprf(usrnum);
            break;
        case '2':
            prfmsg(INTRO);
            prfmsg(SHRTMENU);
            outprf(usrnum);
            break;
        case '3':
            if (count_user_tanks() < max_user_tanks) {
                prfmsg(usrptr->substt = 267);
                prfmsg(CUSTPMT, format_number(current_session->account->cash));
                outprf(usrnum);
                break;
            }
            prfmsg(UMAXAFV, max_user_tanks);
            prfmsg(SHRTMENU);
            outprf(usrnum);
            break;
        case '5':
            cmd_top();
            prfmsg(SHRTMENU);
            outprf(usrnum);
            break;
        case '4':
            if ((transfer_files[usrnum] = fopen(nation_report_name, mode_read_text)) == NULL) {
                prf(no_report_text);
                outprf(usrnum);
                break;
            }
            prf(clear_screen_text);
            usrptr->substt = 4;
            btuinj(usrnum, 240);
            outprf(usrnum);
            break;
        case '6':
            if ((transfer_files[usrnum] = fopen(heroes_file_name, mode_read_text)) == NULL) {
                prf(no_heroes_file_text);
                outprf(usrnum);
                break;
            }
            prf(clear_screen_text);
            usrptr->substt = 5;
            btuinj(usrnum, 240);
            outprf(usrnum);
            break;
        case '?':
            prfmsg(LONGMENU);
            outprf(usrnum);
            break;
        case 'X':
        case 'x':
            btupmt(usrnum, 0);
            prfmsg(GAMEEXIT);
            outprf(usrnum);
            return 0;
        default:
            prfmsg(SHRTMENU);
            outprf(usrnum);
            break;
        }
        break;
    case 2:
        if (margc == 0) {
            list_user_tanks();
            outprf(usrnum);
            break;
        }
        if (sameas(input, exit_word)) {
            usrptr->crdrat = mmucrr;
            usrptr->substt = 1;
            prfmsg(SHRTMENU);
            outprf(usrnum);
            break;
        }
        setbtv(tank_db);
        stzcpy(current_session->tank->userid, usaptr->userid, 30);
        current_session->tank->id = atol(margv[0]);
        if (!obtbtv(current_session->tank, current_session->tank, 1, 5)) {
            prfmsg(PICKWRNG);
            list_user_tanks();
            outprf(usrnum);
            break;
        }
        reset_session(usrnum);
        current_session->flags |= 1;
        usrptr->substt = 3;
        usrptr->crdrat = game_credit_rate;
        prfmsg(ENTRGAME);
        cmd_map();
        prfmsg(ENTRGAM2, current_session->letter, current_session->tank->name);
        prfmsg(FORHELP);
        outprf(usrnum);
        btupmt(usrnum, 46);
        break;
    case 3:
        game_input();
        break;
    case 4:
    case 5:
        fclose(transfer_files[usrnum]);
        usrptr->substt = 1;
        prfmsg(SHRTMENU);
        break;
    default:
        if (sameas(input, exit_word)) {
            usrptr->crdrat = mmucrr;
            prfmsg(SHRTMENU);
            outprf(usrnum);
            current_session->flags &= ~1;
            usrptr->substt = 1;
            btupmt(usrnum, 0);
        }
        else
            shop_input();
        break;
    }
    clrprf();
    return 1;
}

/* 0002:0d0f: count the current user's saved tanks. */
int far _loadds count_user_tanks(void)
{
    int count = 0;                /* Count */
    setbtv(tank_db);
    stzcpy(current_session->tank->userid, usaptr->userid, 30);
    current_session->tank->id = 0;
    if (qrybtv(current_session->tank, 0, 55)) {
        do {
            gabbtv(current_session->tank, absbtv(), 0);
            if (!sameas(usaptr->userid, current_session->tank->userid))
                break;
            ++count;
        } while (qnpbtv(56));
    }
    return count;
}

/* 0002:0dd6: list the current user's saved tanks. */
int far _loadds list_user_tanks(void)
{
    int count = 0;                /* Count */
    setbtv(tank_db);
    stzcpy(current_session->tank->userid, usaptr->userid, 30);
    current_session->tank->id = 0;
    if (qrybtv(current_session->tank, 0, 55)) {
        do {
            gabbtv(current_session->tank, absbtv(), 0);
            if (!sameas(usaptr->userid, current_session->tank->userid))
                break;
            ++count;
            if (count == 1)
                prfmsg(PICKHEAD);
            prfmsg(PICKLIST, current_session->tank->id, current_session->tank->name,
                   current_session->tank->prov_row == -1 ? 0 : current_session->tank->prov_row,
                   current_session->tank->prov_col == -1 ? 0 : current_session->tank->prov_col,
                   current_session->tank->model == -1 ? custom_model_text :
                       tank_models[current_session->tank->model].name);
        } while (qnpbtv(56));
        prfmsg(PICKFOOT);
    }
    return count;
}

/* 0002:0f60: display rotating announcements and the top five accounts. */
int far _loadds module_logon(void)
{
    Account account;              /* Current player account */
    int count = 0;                /* Count */
    if (logon_ads || logon_top_players) {
        setmbk(infct_messages);
        if (logon_ads && ++logon_ad_counter % logon_ad_frequency == 0) {
            logon_ad_counter = 0;
            prfmsg(rand() % 2 + 37);
            outprf(usrnum);
        }
        if (logon_top_players) {
            prfmsg(LOGONTP1);
            setbtv(account_db);
            if (qrybtv(NULL, 1, 63)) {
                do {
                    gabbtv(&account, absbtv(), 1);
                    if (!account.score)
                        break;
                    prfmsg(LOGONTP2, &account);
                } while (++count < 5 && qnpbtv(57));
            }
            prfmsg(LOGONTP3);
            outprf(usrnum);
        }
    }
    return 0;
}

/* 0002:1067: initialize a new account record. */
void far _loadds create_account(void)
{
    setmem(current_session->account, 125, 0);
    current_session->flags = 0;
    stzcpy(current_session->account->userid, usaptr->userid, 30);
    current_session->account->cash = starting_cash;
    current_session->account->score = 0;
    current_session->account->kills = 0;
    current_session->account->flags = 0;
    current_session->account->last_tank_id = 0;
    current_session->account->debt = 0;
    current_session->account->total_borrowed = 0;
    insbtv(current_session->account);
}

/* 0002:1154: reset transient session state and place the tank on a map. */
void far _loadds reset_session(int channel)
{
    short map_key[2];             /* Map key */
    Session far *session;         /* Session */
    int row, column, found;       /* Vertical map coordinate, Column, Found */
    session = &sessions[channel];
    /* The session keeps the base array's selector. */
    ((Session far *)MK_FP(FP_SEG(sessions), FP_OFF(session)))->letter = channel + 'A';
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
    if (current_session->tank->prov_row == -1) {
        if (neutral_zone_enabled) {
            current_session->tank->prov_row = neutral_zone_row;
            current_session->tank->prov_col = neutral_zone_col;
        }
        else {
            current_session->tank->prov_row = rand() % map_size;
            current_session->tank->prov_col = rand() % map_size;
        }
    }
    setbtv(province_db);
    map_key[0] = current_session->tank->prov_row;
    map_key[1] = current_session->tank->prov_col;
    if (!obtbtv(current_session->province, map_key, 0, 5)) {
        prf(no_province_text);
        current_session->tank->prov_row = 0;
        current_session->tank->prov_col = 0;
    }
    else if (current_session->tank->zone_row == -1) {
        found = 0;
        for (row = 7; row < 15 && !found; ++row)
            for (column = 15; column < 30 && !found; ++column)
                if (current_session->province->terrain[row * 30 + column] == 0) {
                    current_session->tank->zone_row = row;
                    current_session->tank->zone_col = column;
                    found = 1;
                }
        if (!found)
            for (row = 7; row > 0 && !found; --row)
                for (column = 15; column > 0 && !found; --column)
                    if (current_session->province->terrain[row * 30 + column] == 0) {
                        current_session->tank->zone_row = row;
                        current_session->tank->zone_col = column;
                        found = 1;
                    }
        if (found)
            return;
    }
    else
        return;
    current_session->tank->zone_row = 0;
    current_session->tank->zone_col = 0;
}

/* 0002:1416: persist the account as the user leaves the module. */
void far _loadds module_hangup(void)
{
    current_session = &sessions[usrnum];
    if (current_session->flags & 2) {
        setmbk(infct_messages);
        if (usrptr->substt == 4)
            fclose(transfer_files[usrnum]);
        if (usrptr->substt == 5)
            fclose(transfer_files[usrnum]);
        if ((current_session->flags & 1) && current_session->combat_timer > 0) {
            setbtv(tank_db);
            if (obtbtv(NULL, current_session->tank, 1, 5))
                delbtv();
        }
        setbtv(account_db);
        getbtv(NULL, usaptr->userid, 0, 5);
        updbtv(current_session->account);
        current_session->flags = 0;
    }
}

/* 0002:1555: delete the account record selected by its key. */
void far _loadds module_delete_user(char far *key)
{
    setbtv(account_db);
    if (obtbtv(NULL, key, 0, 5))
        delbtv();
}

/* 0002:1590: run midnight accounting and rebuild the activity log. */
void far _loadds module_midnight(void)
{
    float interest;               /* Interest */
    Province world;               /* World */
    Account account;              /* Current player account */
    usrnum = -1;
    shocst(midnight_begin_log, empty_text);
    shocst(midnight_reset_log, empty_text);
    setbtv(account_db);
    if (qrybtv(NULL, 0, 62)) {
        do {
            gabbtv(&account, absbtv(), 0);
            account.score = 0L;
            account.ruler_score = 0L;
            account.population = 0L;
            updbtv(&account);
        } while (qnpbtv(56));
    }
    shocst(midnight_provinces_log, empty_text);
    fprintf(daily_log, report_affairs);
    setbtv(province_db);
    if (qrybtv(NULL, 0, 62)) {
        do {
            gabbtv(&world, absbtv(), 0);
            if (world.owner[0]) {
                update_province(&world);
                updbtv(&world);
                if (world.owner[0]) {
                    setbtv(account_db);
                    stzcpy(account.userid, world.owner, 30);
                    if (qrybtv(&account, 0, 55)) {
                        gabbtv(&account, absbtv(), 0);
                        account.cash += tax_revenue(world.population, world.tax_rate);
                        account.population += world.population;
                        account.ruler_score += (world.population / 100L) * world.loyalty;
                        updbtv(&account);
                    }
                    setbtv(province_db);
                }
            }
        } while (qnpbtv(56));
    }
    shocst(midnight_players_log, empty_text);
    interest = loan_interest * one_percent;
    fprintf(daily_log, report_diplomatic);
    setbtv(account_db);
    if (qrybtv(NULL, 0, 62)) {
        do {
            gabbtv(&account, absbtv(), 0);
            if (account.population >= superpower_population) {
                if (!(account.flags & 1))
                    fprintf(daily_log, superpower_gained_log, &account);
                account.flags |= 1;
            }
            else {
                if (account.flags & 1)
                    fprintf(daily_log, superpower_lost_log, &account);
                account.flags &= ~1;
            }
            account.score = account.ruler_score + account.combat_score;
            account.debt = account.debt + account.debt * interest;
            if (account.debt >= default_debt)
                fprintf(daily_log, loan_default_log, &account);
            updbtv(&account);
            gabbtv(&account, absbtv(), 0);
        } while (qnpbtv(56));
    }
    if (day_of_week(today()) != 5) {
        if ((previous_report = fopen(nation_report_name, mode_read_text)) != NULL) {
            while (!feof(previous_report))
                fputc(fgetc(previous_report), daily_log);
            fclose(previous_report);
        }
    }
    if (!registered)
        count_demo_day();
    fclose(daily_log);
    unlink(nation_report_name);
    rename(daily_log_name, nation_report_name);
    ++sv.spare[31];
    shocst(midnight_end_log, empty_text);
}

/* 0002:1a03: update a map's economy, shortages, and owner state. */
void far _loadds update_province(Province far *world)
{
    long investment;              /* Investment */
    float funds, capacity, excess; /* Funds, Capacity, Excess */
    long lost;                    /* Lost */
    float fraction;               /* Fraction */
    int old_status;               /* Old status */
    int chance, row, column;      /* Chance, Vertical map coordinate, Column */
    world->grain += world->farming_labor * one_percent * world->grain_quality + world->grain_quality;
    world->oil += world->refining_labor * one_percent * world->oil_quality + world->oil_quality;
    world->minerals += world->mining_labor * one_percent * world->mineral_quality + world->mineral_quality;
    world->population += world->growth_rate * one_percent * world->population;
    if (world->population < 1000L)
        world->population = rand() % 10000 + 1;
    if (world->levy_rate > 0 && world->troops < world->max_troops) {
        investment = world->levy_rate * one_percent * world->population;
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
    if (funds > one_million) {
        world->grain -= funds / one_million;
        if (world->grain < 0)
            world->grain = 0;
        if (funds > capacity) {
            excess = funds - capacity;
            world->troops -= excess * 0.25;
            if (world->troops < 0L)
                world->troops = 0L;
            world->population = world->population - (excess - excess * 0.25);
            if (world->population < 0L)
                world->population = 2L;
            fraction = excess / funds;
            if (fraction > five_percent) {
                lost = excess;
                fprintf(daily_log, starvation_log, format_number(lost),
                        world->name[0] == 0 ? unnamed_province : world->name, world->owner);
                if (fraction < fifteen_percent)
                    --world->loyalty;
                else if (fraction < one_quarter)
                    world->loyalty -= 2;
                else
                    world->loyalty -= 3;
            }
            if (world->loyalty < 0)
                world->loyalty = 0;
        }
    }
    if (world->loyalty < old_status)
        fprintf(daily_log, unrest_log, world->name[0] == 0 ? unnamed_province : world->name, world->owner);
    if (world->loyalty == 3)
        chance = 0;
    else if (world->loyalty == 2)
        chance = 0;
    else if (world->loyalty == 1)
        chance = 10;
    else if (world->loyalty == 0)
        chance = 20;
    if (world->aggression != 0)
        chance *= world->aggression;
    if (excess > one_million)
        chance += excess / one_million * ten;
    if (rand() % 101 < chance) {
        fprintf(daily_log, revolt_log, world->name[0] == 0 ? unnamed_province : world->name, world->owner);
        setmem(world->owner, 30, 0);
        world->troops = 0L;
        world->nukes = 0;
        for (row = 0; row < 15; ++row)
            for (column = 0; column < 30; ++column) {
                if (world->buildings[row * 30 + column] & 1)
                    world->buildings[row * 30 + column] &= ~1;
                if (world->buildings[row * 30 + column] & 2)
                    world->buildings[row * 30 + column] &= ~2;
            }
    }
    else if (world->minerals > 0 && world->minerals >= minerals_per_nuke) {
        world->minerals = 0;
        ++world->nukes;
    }
}

/* 0002:20fc: scale a signed amount by a percentage. */
long far _loadds tax_revenue(long amount, int percentage)
{
    long result;                  /* Result */
    result = percentage * one_percent * amount / 2.0;
    return result;
}

/* 0002:2141: weekday number in the BBS date representation. */
int far _loadds day_of_week(int date)
{
    return cofdat(date) % 7;
}

/* 0002:215e: close module resources. */
void far _loadds module_shutdown(void)
{
    clsmsg(infct_messages);
    clsbtv(account_db);
    clsbtv(province_db);
    clsbtv(tank_db);
    fclose(daily_log);
}

/* 0002:21b6: continue buffered file output on BBS cycle events. */
void far _loadds module_status(void)
{
    setmbk(infct_messages);
    if (status == 240) {
        if (btuoba(usrnum) < 1776)
            btuinj(usrnum, 240);
        else switch (usrptr->substt) {
        case 4:
        case 5:
            if (read_transfer_block()) {
                prf(transfer_format, transfer_block);
                outprf(usrnum);
                btuinj(usrnum, 240);
            }
            else {
                prf(transfer_format, transfer_block);
                fclose(transfer_files[usrnum]);
                usrptr->substt = 1;
                prfmsg(SHRTMENU);
                outprf(usrnum);
            }
        }
    }
    else
        dfsthn();
}

/* 0002:22ae: fetch the next block of a user's download. */
int far _loadds read_transfer_block(void)
{
    int i;
    register int character;       /* Result from fgetc */
    setmem(transfer_block, 239, 0);
    for (i = 0; i < 239; ++i) {
        if ((character = fgetc(transfer_files[usrnum])) == EOF) {
            transfer_block[i] = 0;
            return 0;
        }
        transfer_block[i] = character;
    }
    return 1;
}

/* 0002:2306: maintain the general BBS record and purge records on Friday. */
void far _loadds count_demo_day(void)
{
    Account account;              /* Current player account */
    DemoRecord general;           /* General */
    stzcpy(general.userid, demo_record_userid, 30);
    stzcpy(general.module, module_id, 25);
    setbtv(genbb);
    if (obtbtv(&general, &general, 0, 5)) {
        ++general.days_used;
        upvbtv(&general, 107);
    }
    if (day_of_week(today()) == 5) {
        fprintf(daily_log, demo_reset_log);
        fprintf(daily_log, demo_contact_log);
        fprintf(daily_log, demo_publisher_log);
        fprintf(daily_log, demo_vendor_log);
        setbtv(account_db);
        if (qrybtv(NULL, 0, 62)) {
            do {
                gabbtv(&account, absbtv(), 0);
                delbtv();
            } while (qnpbtv(56));
        }
        setbtv(tank_db);
        if (qrybtv(NULL, 0, 62)) {
            do {
                gabbtv(NULL, absbtv(), 0);
                delbtv();
            } while (qnpbtv(56));
        }
    }
}
#else
extern char impact_error[];       /* Impact error */

/* 0003:0000: fatal module error. */
void far _loadds impact_not_a_missile(void)
{
    catastro(impact_error);
}

/* 0003:0014: parse a weapon slot supplied on the command line. */
void far _loadds cmd_fire(void)
{
    if (margc == 1 || isalpha((unsigned char)*margv[1])) {
        prfmsg(HELPFIRE);
        send_to_channel(usrnum);
    }
    else {
        current_session->combat_timer = 10;
        fire_weapon((int)atol(margv[1]) - 1);
    }
}

/* 0003:0090: validate a weapon and dispatch its firing routine. */
void far _loadds fire_weapon(int slot)
{
    fire_bank = slot;
    if (slot < 0 || slot >= 10) {
        prfmsg(BANKRNG, 10);
failed:
        send_to_channel(usrnum);
        return;
    }
    {
        if ((fire_type = current_session->tank->weapons[fire_bank].type) < 0)
            prfmsg(BANKEMTY);
        else if (!(current_session->tank->weapons[fire_bank].flags & 1))
            prfmsg(BANKEMTY);
        else if (current_session->tank->weapons[fire_bank].load_timer > 0) {
            if (weapon_types[fire_type].flags & 1)
                prfmsg(BANKRELO);
            else
                prfmsg(BANKRECH);
        }
        else if (current_session->target_type == 1)
            prfmsg(NOTARGET);
        else if (current_session->tank->systems[3].flags & 2)
            prfmsg(TARGECMU);
        else {
            if (current_session->tank->systems[0].flags & 2) {
                current_session->tank->systems[0].flags &= ~2;
                prfmsg(SYSOFF, system_types[0].name);
                send_to_channel(usrnum);
            }
            if (rand() % 101 > fire_control_types[current_session->tank->fire_control].reliability) {
                --current_session->tank->weapons[fire_bank].ammo;
                prfmsg(MISFIRE);
            }
            else {
                if (current_session->target_type == 2) {
                    if (find_target() == -1) {
                        prfmsg(NOTHERE);
                        goto failed;
                    }
                    if (other_session->tank->systems[3].flags & 2) {
                        prfmsg(TARGECMO, other_session->tank->name);
                        goto failed;
                    }
                    if (in_neutral_zone(current_session)) {
                        prfmsg(YOUINNZ);
                        goto failed;
                    }
                    if (in_neutral_zone(other_session) && othusn < nterms) {
                        prfmsg(HESINNZ);
                        goto failed;
                    }
                    fire_distance = tank_distance(current_session->tank, other_session->tank);
                    if (fire_control_types[current_session->tank->fire_control].target_range < fire_distance) {
                        prfmsg(TARGEOSR);
                        goto failed;
                    }
                    if (weapon_types[fire_type].range < fire_distance) {
                        prfmsg(TARGEOWR);
                        goto failed;
                    }
                }
                if (current_session->tank->weapons[fire_bank].ammo <= 0) {
                    if (weapon_types[fire_type].flags & 2)
                        prfmsg(NOMORLIF);
                    else
                        prfmsg(NOAMMO);
                }
                else {
                    --current_session->tank->weapons[fire_bank].ammo;
                    if (current_session->target_type == 2 && current_session->target >= nterms &&
                        current_session->target < nterms + mechanoid_count) {
                        other_session->target = usrnum;
                        other_session->target_type = 2;
                    }
                    current_session->tank->weapons[fire_bank].load_timer =
                        current_session->tank->weapons[fire_bank].reload_time;
                    if (current_session->target_type == 4)
                        attack_troops();
                    else if (current_session->target_type == 5)
                        attack_resources();
                    else
                        weapon_types[fire_type].fire();
                    return;
                }
            }
        }
        goto failed;
    }
}

/* 0003:0473: validate and select the target session. */
int far _loadds find_target(void)
{
    int result;                   /* Result */
    int target = current_session->target; /* Target */
    if (current_session->target_type == 2 && target >= 0 &&
        target < nterms + mechanoid_count &&
        (sessions[target].flags & 1) &&
        !(sessions[target].tank->flags & 1)) {
        other_session = &sessions[target];
        result = othusn = target;

    }
    else {
        other_session = NULL;
        result = othusn = -1;
    }
    return result;
}

/* 0003:0533: resolve a direct attack against one target or a bearing. */
void far _loadds fire_direct(void)
{
    Session far *target;          /* Target */
    int i;
    if (current_session->target_type == 2) {
        if (armor_types[other_session->tank->armor].immunity & weapon_types[fire_type].flags) {
            prfmsg(HESIMUN, weapon_types[fire_type].name, other_session->tank->name);
            send_to_channel(usrnum);
            prfmsg(YOURIMUN, current_session->tank->name, weapon_types[fire_type].name);
            send_to_channel(othusn);
        }
        else if (fire_control_types[current_session->tank->fire_control].accuracy +
                 terrain_cover(other_session) >= rand() % 101) {
            prfmsg(HITHIM, other_session->tank->name, weapon_types[fire_type].damage);
            send_to_channel(usrnum);
            prfmsg(HITYOU, current_session->tank->name, weapon_types[fire_type].name);
            send_to_channel(othusn);
            damage_tank(other_session, weapon_types[fire_type].damage, usrnum);
        }
        else {
            prfmsg(MISSDHIM);
            send_to_channel(usrnum);
            prfmsg(MISSDYOU, current_session->tank->name, weapon_types[fire_type].name);
            send_to_channel(othusn);
        }
    }
    else if (current_session->target_type == 3) {
        prfmsg(FIRED1, weapon_types[fire_type].name, current_session->target);
        send_to_channel(usrnum);
        target = sessions;
        for (i = 0; i < nterms + mechanoid_count; ++target, ++i) {
            if (i == usrnum || !(sessions[i].flags & 1) ||
                in_neutral_zone(target))
                continue;
            fire_distance = tank_distance(current_session->tank, target->tank);
            fire_bearing = tank_bearing(current_session->tank, target->tank);
            if (fire_control_types[current_session->tank->fire_control].target_range < fire_distance ||
                weapon_types[fire_type].range < fire_distance ||
                current_session->target != fire_bearing)
                continue;
            if (armor_types[target->tank->armor].immunity & weapon_types[fire_type].flags) {
                prfmsg(HESIMUN, weapon_types[fire_type].name, target->tank->name);
                send_to_channel(usrnum);
                prfmsg(YOURIMUN, current_session->tank->name, weapon_types[fire_type].name);
                send_to_channel(i);
            }
            else {
                prfmsg(HITHIM, target->tank->name, weapon_types[fire_type].damage);
                send_to_channel(usrnum);
                prfmsg(HITYOU, current_session->tank->name, weapon_types[fire_type].name);
                send_to_channel(i);
                damage_tank(target, weapon_types[fire_type].damage, usrnum);
            }
        }
    }
    else if (current_session->target_type == 6) {
        prfmsg(NOBAL4Z);
        send_to_channel(usrnum);
    }
}

/* 0003:0a05: queue a projectile against a session or a map coordinate. */
void far _loadds launch_missile(void)
{
    int i, map_height;            /* Map height */
    if (current_session->target_type == 2) {
        for (i = 0; i < 10; ++i)
            if (other_session->incoming[i].weapon == 0) {
                other_session->incoming[i].weapon = fire_type;
                other_session->incoming[i].attacker = usrnum;
                other_session->incoming[i].distance = tank_distance(current_session->tank, other_session->tank);
                prfmsg(LAUNCH1, weapon_types[fire_type].name);
                send_to_channel(usrnum);
                if (weapon_types[fire_type].flags & 16) {
                    prfmsg(LAUNCH3, weapon_types[fire_type].name, current_session->tank->name);
                    send_to_others();
                    return;
                }
                else {
                    prfmsg(LAUNCH2, weapon_types[fire_type].name, current_session->tank->name);
                    send_to_channel(othusn);
                    return;
                }
            }
        prfmsg(TOOMUCH);
        send_to_channel(usrnum);
    }
    else if (current_session->target_type == 3) {
        prfmsg(NOTARG2);
        send_to_channel(usrnum);
    }
    else if (current_session->target_type == 6) {
        for (i = 0; i < 10; ++i)
            if (current_session->outgoing[i].weapon == 0) {
                current_session->outgoing[i].weapon = fire_type;
                current_session->outgoing[i].prov_row = current_session->aim_prov_row;
                current_session->outgoing[i].prov_col = current_session->aim_prov_col;
                current_session->outgoing[i].zone_row = current_session->aim_zone_row;
                current_session->outgoing[i].zone_col = current_session->aim_zone_col;
                current_session->outgoing[i].distance = zone_distance(
                    current_session->aim_prov_col * 30 + current_session->aim_zone_col,
                    map_height -
                        (current_session->aim_prov_row * 15 + current_session->aim_zone_row),
                    current_session->tank->prov_col * 30 + current_session->tank->zone_col,
                    (map_height = map_size * 15) - (current_session->tank->prov_row * 15 + current_session->tank->zone_row));
                prfmsg(LAUNCH1, weapon_types[fire_type].name);
                send_to_channel(usrnum);
                if (weapon_types[fire_type].flags & 16) {
                    prfmsg(LAUNCH3, weapon_types[fire_type].name, current_session->tank->name);
                    send_to_others();
                    return;
                }
                else {
                    prfmsg(LAUNCH2, weapon_types[fire_type].name, current_session->tank->name);
                    send_to_channel(othusn);
                    return;
                }
            }
        prfmsg(TOOMUC2);
        send_to_channel(usrnum);
    }
}

#endif
