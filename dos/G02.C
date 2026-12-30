#include "gcomm.h"
#include "majorbbs.h"
#include "gme.h"
#include "infctmsg.h"
#include "cybtank.h"

Terrain terrain_types[7] = {{32, "grasslands", 0, "\033[32m"}, {46, "desert", 10, "\033[33m"},
        {42, "forest", -10, "\033[32m"}, {34, "swamps", 0, "\033[36m"}, {45, "brokenlands", 0, "\033[33m"},
        {126, "water", -20, "\033[34m"}, {94, "mountains", -5, "\033[35m"}};
struct module infct_module = {"", module_logon, module_input, module_status, 0, 0, module_hangup, module_midnight,
        module_delete_user, module_shutdown};
char daily_log_name[20] = "INFCTDAY.TXT";
int registered = 0;
int demo_expired = 0;
unsigned char logon_ad_counter = 0;
int map_size = 0;
Session *sessions = 0;
Session *current_session = 0;
Session *other_session = 0;
int logon_ads = 0;
int logon_ad_frequency = 0;
int logon_top_players = 0;
int game_credit_rate = 0;
long starting_cash = 0;
long min_balance_to_give = 0;
long max_single_loan = 0;
long max_total_loans = 0;
int loan_interest = 0;
long default_debt = 0;
int max_user_tanks = 0;
int top_player_count = 0;
long superpower_population = 0;
int mechanoid_count = 0;
int hunting_range = 0;
int min_kills_hunted = 0;
int allow_hunting_packs = 0;
int allow_gang_up = 0;
int max_factories = 0;
long factory_cost = 0;
long capital_cost = 0;
int shield_absorption = 0;
int screen_absorption = 0;
int antimissile_percent = 0;
int minerals_per_nuke = 0;
int color_maps = 0;
int neutral_zone_enabled = 0;
int neutral_zone_row = 0;
int neutral_zone_col = 0;
char *nation_report_name = 0;
char *heroes_file_name = 0;
char *docs_file_name = 0;
HMCVFILE infct_messages = 0;
FILE *daily_log = 0;
FILE *previous_report = 0;
FILE *unused_report = 0;
DFAFILE *account_db = 0;
DFAFILE *province_db = 0;
DFAFILE *tank_db = 0;
char scratch_text[80] = {0};
char scratch_text2[80] = {0};
int module_number = 0;
FILE *transfer_files[256] = {0};
char transfer_block[240] = {0};
char *activation_code = 0;

/* 2:0000 */
void EXPORT init__infct(void)
{
    unsigned size;
    int i;
    long memory;
    int terminal_count;
    DemoRecord general;
    stzcpy(infct_module.descrp, gmdnam("INFCT.MDF"), 25);
    module_number = register_module(&infct_module);
    infct_messages = opnmsg("INFCTMSG.MCV");
    account_db = dfaOpen("INFCTUSR.DAT", 125, NULL);
    province_db = dfaOpen("INFCTMAP.DAT", 1026, NULL);
    tank_db = dfaOpen("INFCTAFV.DAT", 350, NULL);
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
    heroes_file_name = stgopt(WINRPT);
    docs_file_name = stgopt(DOCRPT);
    memory = (nterms + mechanoid_count) * (long)sizeof(Session);
    if (memory >= 65000L)
        shocst("INFCT *WARNING*", "LOW MEMORY WARNING");
    sessions = alcmem(size = (nterms + mechanoid_count) * sizeof(Session));
    memset(sessions, 0, size);
    for (i = 0, current_session = sessions; i < (terminal_count = nterms) + mechanoid_count; ++i, ++current_session) {
        current_session->tank = alcmem(350);
        memset(current_session->tank, 0, 350);
        current_session->account = alcmem(125);
        memset(current_session->account, 0, 125);
        current_session->province = alcmem(1026);
        memset(current_session->province, 0, 1026);
    }
    for (i = terminal_count; i < nterms + mechanoid_count; ++i)
        create_mechanoid(i);
    prf("");
    clrprf();
    if ((daily_log = fopen(daily_log_name, "wt")) == NULL)
        catastro("INFCT - cannot open %s", daily_log_name);
    fprintf(daily_log, "                 State of the Nations Report    \n");
    fprintf(daily_log, "                          %s             \n", ncedat(today()));
    fprintf(daily_log, "               -------------------------------- \n\n");
    fprintf(daily_log, "\nMilitary Intelligence\n\n");
    rtkick(3, movement_tick);
    rtkick(6, weapons_tick);
    rtkick(6, repair_tick);
    rtkick(4, ground_forces_tick);
    rtkick(4, mechanoid_tick);
    registered = check_activation("INFCT", activation_code);
    usrnum = -1;
    if (!registered) {
        stzcpy(general.userid, "*INFCT PARAMETER RECORD*", 30);
        stzcpy(general.module, "INFCT", 25);
        dfaSetBlk(genbb);
        if (dfaAcqEQ(&general, &general, 0)) {
            if (general.days_used > 21)
                demo_expired = 1;
        }
        else {
            general.days_used = 0;
            dfaInsertV(&general, 107);
            count_demo_day(1);
        }
        if (!registered)
            shocst("CYBERTANK - DEMO VERSION", "");
        if (demo_expired)
            shocst("CYBERTANK -  DEMO EXPIRED", "");
    }
}

/* 2:063D */
int module_input(void)
{
    setmbk(infct_messages);
    dfaSetBlk(account_db);
    current_session = &sessions[usrnum];
    switch (usrptr->substt) {
    case 0:
        if (!(current_session->flags & 2)) {
            if (!dfaAcqEQ(current_session->account, usaptr->userid, 0))
                create_account();
            current_session->flags |= 2;
        }
        prfmsg(MENUHEAD, "3.0");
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
                prfmsg(usrptr->substt = STKORCUS);
                prfmsg(CUSTPMT, format_number(current_session->account->cash));
                outprf(usrnum);
            }
            else {
                prfmsg(UMAXAFV, max_user_tanks);
                prfmsg(SHRTMENU);
                outprf(usrnum);
            }
            break;
        case '5':
            cmd_top();
            prfmsg(SHRTMENU);
            outprf(usrnum);
            break;
        case '4':
            if ((transfer_files[usrnum] = fopen(nation_report_name, "rt")) == NULL) {
                prf("\rNothing to report at this time.\r");
                outprf(usrnum);
                break;
            }
            prf("\f");
            usrptr->substt = 4;
            btuinj(usrnum, 240);
            outprf(usrnum);
            break;
        case '6':
            if ((transfer_files[usrnum] = fopen(docs_file_name, "rt")) == NULL) {
                prf("\rPlayer's Manaul missing. Inform Sysop!\r");
                outprf(usrnum);
                break;
            }
            prf("\f");
            usrptr->substt = 6;
            btuinj(usrnum, 240);
            outprf(usrnum);
            break;
        case '7':
            if ((transfer_files[usrnum] = fopen(heroes_file_name, "rt")) == NULL) {
                prf("WINRPT report not found - inform sysop\r");
                outprf(usrnum);
                break;
            }
            prf("\f");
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
        if (sameas(input, "x")) {
            usrptr->crdrat = mmucrr;
            usrptr->substt = 1;
            prfmsg(SHRTMENU);
            outprf(usrnum);
            break;
        }
        dfaSetBlk(tank_db);
        stzcpy(current_session->tank->userid, usaptr->userid, 30);
        current_session->tank->id = atol(margv[0]);
        if (!dfaAcqEQ(current_session->tank, current_session->tank, 1)) {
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
    case 6:
        fclose(transfer_files[usrnum]);
        usrptr->substt = 1;
        prfmsg(SHRTMENU);
        break;
    default:
        if (sameas(input, "x")) {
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

/* 2:0DBF */
int count_user_tanks(void)
{
    int count = 0;
    dfaSetBlk(tank_db);
    stzcpy(current_session->tank->userid, usaptr->userid, 30);
    current_session->tank->id = 0;
    if (dfaQueryEQ(current_session->tank, 0)) {
        do {
            dfaAbsRec(current_session->tank, 0);
            if (!sameas(usaptr->userid, current_session->tank->userid))
                break;
            ++count;
        } while (dfaQueryNX());
    }
    return count;
}

/* 2:0E95 */
int list_user_tanks(void)
{
    int count = 0;
    dfaSetBlk(tank_db);
    stzcpy(current_session->tank->userid, usaptr->userid, 30);
    current_session->tank->id = 0;
    if (dfaQueryEQ(current_session->tank, 0)) {
        do {
            dfaAbsRec(current_session->tank, 0);
            if (!sameas(usaptr->userid, current_session->tank->userid))
                break;
            ++count;
            if (count == 1)
                prfmsg(PICKHEAD);
            prfmsg(PICKLIST, current_session->tank->id, current_session->tank->name,
                    current_session->tank->prov_row == -1 ? 0 : current_session->tank->prov_row,
                    current_session->tank->prov_col == -1 ? 0 : current_session->tank->prov_col,
                    current_session->tank->model == -1 ? "(custom)" : tank_models[current_session->tank->model].name);
        } while (dfaQueryNX());
        prfmsg(PICKFOOT);
    }
    return count;
}

/* 2:102F */
int module_logon(void)
{
    Account account;
    int count = 0;
    if (logon_ads || logon_top_players) {
        setmbk(infct_messages);
        if (logon_ads && ++logon_ad_counter % logon_ad_frequency == 0) {
            logon_ad_counter = 0;
            prfmsg(rand() % 2 + LOGON1);
            outprf(usrnum);
        }
        if (logon_top_players) {
            prfmsg(LOGONTP1);
            dfaSetBlk(account_db);
            if (dfaQueryHI(1)) {
                do {
                    dfaAbsRec(&account, 1);
                    if (!account.score)
                        break;
                    prfmsg(LOGONTP2, &account);
                } while (++count < 5 && dfaQueryPR());
            }
            prfmsg(LOGONTP3);
            outprf(usrnum);
        }
    }
    return 0;
}

/* 2:1140 */
void create_account(void)
{
    memset(current_session->account, 0, 125);
    current_session->flags = 0;
    stzcpy(current_session->account->userid, usaptr->userid, 30);
    current_session->account->cash = starting_cash;
    current_session->account->score = 0;
    current_session->account->kills = 0;
    current_session->account->flags = 0;
    current_session->account->last_tank_id = 0;
    current_session->account->debt = 0;
    current_session->account->total_borrowed = 0;
    dfaInsert(current_session->account);
}

/* 2:1231 */
void reset_session(int channel)
{
    int row, column, found;
    short map_key[2];
    Session *session;
    session = &sessions[channel];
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
    dfaSetBlk(province_db);
    map_key[0] = current_session->tank->prov_row;
    map_key[1] = current_session->tank->prov_col;
    if (!dfaAcqEQ(current_session->province, map_key, 0)) {
        prf("map record not found. inform sysop\r");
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

/* 2:1506 */
void module_hangup(void)
{
    current_session = &sessions[usrnum];
    if (current_session->flags & 2) {
        setmbk(infct_messages);
        if (usrptr->substt == 4)
            fclose(transfer_files[usrnum]);
        if (usrptr->substt == 5)
            fclose(transfer_files[usrnum]);
        if (usrptr->substt == 6)
            fclose(transfer_files[usrnum]);
        if ((current_session->flags & 1) && current_session->combat_timer > 0) {
            dfaSetBlk(tank_db);
            if (dfaAcqEQ(NULL, current_session->tank, 1))
                dfaDelete();
        }
        dfaSetBlk(account_db);
        dfaGetEQ(NULL, usaptr->userid, 0);
        dfaUpdate(current_session->account);
        current_session->flags = 0;
    }
}

/* 2:167B */
void module_delete_user(char *key)
{
    dfaSetBlk(account_db);
    if (dfaAcqEQ(NULL, key, 0))
        dfaDelete();
}

/* 2:16BC */
void module_midnight(void)
{
    float interest;
    Province world;
    Account account;
    usrnum = -1;
    shocst("INFCT - Begin mcu", "");
    shocst("INFCT - reset players", "");
    dfaSetBlk(account_db);
    if (dfaQueryLO(0)) {
        do {
            dfaAbsRec(&account, 0);
            account.score = 0L;
            account.ruler_score = 0L;
            account.population = 0L;
            dfaUpdate(&account);
        } while (dfaQueryNX());
    }
    shocst("INFCT - Process prov", "");
    fprintf(daily_log, "\nAffairs of State\n\n");
    dfaSetBlk(province_db);
    if (dfaQueryLO(0)) {
        do {
            dfaAbsRec(&world, 0);
            if (world.owner[0]) {
                update_province(&world);
                dfaUpdate(&world);
                if (world.owner[0]) {
                    dfaSetBlk(account_db);
                    stzcpy(account.userid, world.owner, 30);
                    if (dfaQueryEQ(&account, 0)) {
                        dfaAbsRec(&account, 0);
                        account.cash += tax_revenue(world.population, world.tax_rate);
                        account.population += world.population;
                        account.ruler_score += (world.population / 100L) * world.loyalty;
                        dfaUpdate(&account);
                    }
                    dfaSetBlk(province_db);
                }
            }
        } while (dfaQueryNX());
    }
    shocst("INFCT - update players", "");
    interest = loan_interest * 0.01;
    fprintf(daily_log, "\nDiplomatic Intelligence\n\n");
    dfaSetBlk(account_db);
    if (dfaQueryLO(0)) {
        do {
            dfaAbsRec(&account, 0);
            if (account.population >= superpower_population) {
                if (!(account.flags & 1))
                    fprintf(daily_log, "\n  %s has become a Superpower!\n", &account);
                account.flags |= 1;
            }
            else {
                if (account.flags & 1)
                    fprintf(daily_log, "\n  %s has lost the status of Superpower!\n", &account);
                account.flags &= ~1;
            }
            account.score = account.ruler_score + account.combat_score;
            account.debt = account.debt + account.debt * interest;
            if (account.debt >= default_debt)
                fprintf(daily_log, "\n  %s is in default on loans from the Global Bank!\n", &account);
            dfaUpdate(&account);
            dfaAbsRec(&account, 0);
        } while (dfaQueryNX());
    }
    if (day_of_week(today()) != 5) {
        if ((previous_report = fopen(nation_report_name, "rt")) != NULL) {
            while (!feof(previous_report))
                fputc(fgetc(previous_report), daily_log);
            fclose(previous_report);
        }
    }
    if (!registered)
        count_demo_day(0);
    fclose(daily_log);
    unlink(nation_report_name);
    rename(daily_log_name, nation_report_name);
    shocst("INFCT - end mcu", "");
}

/* 2:1B2C */
void update_province(Province *world)
{
    long investment;
    float funds, capacity, excess;
    long lost;
    float fraction;
    int old_status;
    int chance, row, column;
    world->grain += world->farming_labor * 0.01 * world->grain_quality + world->grain_quality;
    world->oil += world->refining_labor * 0.01 * world->oil_quality + world->oil_quality;
    world->minerals += world->mining_labor * 0.01 * world->mineral_quality + world->mineral_quality;
    world->population += world->growth_rate * 0.01 * world->population;
    if (world->population < 1000L)
        world->population = rand() % 10000 + 1;
    if (world->levy_rate > 0 && world->troops < world->max_troops) {
        investment = world->levy_rate * 0.01 * world->population;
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
    if (funds > 1000000.0) {
        world->grain -= funds / 1000000.0;
        if (world->grain < 0)
            world->grain = 0;
        if (funds > capacity) {
            excess = funds - capacity;
            world->troops -= excess * 0.25;
            if (world->troops < 0L)
                world->troops = 0L;
            world->population = world->population - ((double)excess - excess * 0.25);
            if (world->population < 0L)
                world->population = 2L;
            fraction = excess / funds;
            if (fraction > 0.05) {
                lost = excess;
                fprintf(daily_log, " %s people starved in %s under rule of %s\n", format_number(lost),
                        world->name[0] == 0 ? "a province" : world->name, world->owner);
                if (fraction < 0.15)
                    --world->loyalty;
                else if (fraction < 0.25)
                    world->loyalty -= 2;
                else
                    world->loyalty -= 3;
            }
            if (world->loyalty < 0)
                world->loyalty = 0;
        }
    }
    if (world->loyalty < old_status)
        fprintf(daily_log, " The people grow restless in %s under rule of %s\n",
                world->name[0] == 0 ? "a province" : world->name, world->owner);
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
    if (excess > 1000000.0)
        chance += excess / 1000000.0 * 10.0;
    if (rand() % 101 < chance) {
        fprintf(daily_log, " The people of %s have revolted against %s!\n",
                world->name[0] == 0 ? "a province" : world->name, world->owner);
        memset(world->owner, 0, 30);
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

/* 2:2249 */
long tax_revenue(long amount, int percentage)
{
    long result;
    result = percentage * 0.01 * amount / 2.0;
    return result;
}

/* 2:2292 */
int day_of_week(int date)
{
    return cofdat(date) % 7;
}

/* 2:22B4 */
void module_shutdown(void)
{
    clsmsg(infct_messages);
    dfaClose(account_db);
    dfaClose(province_db);
    dfaClose(tank_db);
    fclose(daily_log);
}

/* 2:2310 */
void module_status(void)
{
    setmbk(infct_messages);
    if (status == 240) {
        if (btuoba(usrnum) >= 1776) {
            switch (usrptr->substt) {
            case 4:
            case 5:
            case 6:
                if (read_transfer_block()) {
                    prf("%s", transfer_block);
                    outprf(usrnum);
                    break;
                }
                prf("%s", transfer_block);
                fclose(transfer_files[usrnum]);
                usrptr->substt = 1;
                prfmsg(SHRTMENU);
                outprf(usrnum);
            default:
                return;
            }
        }
        btuinj(usrnum, 240);
    }
    else
        dfsthn();
}

/* 2:2413 */
int read_transfer_block(void)
{
    int i;
    register int character;
    memset(transfer_block, 0, 239);
    for (i = 0; i < 239; ++i) {
        if ((character = fgetc(transfer_files[usrnum])) == EOF) {
            transfer_block[i] = 0;
            return 0;
        }
        transfer_block[i] = character;
    }
    return 1;
}

/* 2:247E */
void count_demo_day(int reset_now)
{
    Account account;
    DemoRecord general;
    stzcpy(general.userid, "*INFCT PARAMETER RECORD*", 30);
    stzcpy(general.module, "INFCT", 25);
    dfaSetBlk(genbb);
    if (dfaAcqEQ(&general, &general, 0)) {
        ++general.days_used;
        dfaUpdateV(&general, 107);
    }
    if (day_of_week(today()) == 5 || reset_now) {
        fprintf(daily_log, "\n***\nTHIS UNREGISTERED VERSION IS RESET ONCE A WEEK\n");
        fprintf(daily_log, "CONTACT ONE OF THESE COMPANIES TO REGISTER:\n");
        fprintf(daily_log, "Infinetwork (301) 498-6352\n");
        setmbk(infct_messages);
        send_expiration_notice();
    }
    if (day_of_week(today()) == 5 || reset_now) {
        dfaSetBlk(account_db);
        if (dfaQueryLO(0)) {
            do {
                dfaAbsRec(&account, 0);
                dfaDelete();
            } while (dfaQueryNX());
        }
        dfaSetBlk(tank_db);
        if (dfaQueryLO(0)) {
            do {
                dfaAbsRec(NULL, 0);
                dfaDelete();
            } while (dfaQueryNX());
        }
    }
}

/* 2:2619 */
void send_expiration_notice(void)
{
    struct message notice;
    clrprf();
    prfmsg(NOTREG);
    memset(&notice, 0, sizeof(struct message));
    notice.forum = EMLID;
    strcpy(notice.to, "Sysop");
    strcpy(notice.from, "IN:infinet@gcomm.com");
    strcpy(notice.history, "* Expiration Notice *");
    strcpy(notice.topic, "Cybertank Demo");
    simpsnd(&notice, prfbuf, NULL);
    clrprf();
}
