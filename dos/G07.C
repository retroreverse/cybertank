#include "gcomm.h"
#include "majorbbs.h"
#include "infctmsg.h"
#include "cybtank.h"

Command commands[52] = {{"?", cmd_help, 0, 0, 1}, {"add", cmd_add, 0, 0, 1}, {"ams", cmd_antimissile, 0, 0, 0},
        {"bank", cmd_bank, 1, 0, 1}, {"build", cmd_build, 0, 0, 1}, {"dcr", cmd_damage_report, 0, 0, 1},
        {"debug", cmd_debug, 0, 1, 1}, {"display", cmd_display, 0, 0, 1}, {"drop", cmd_drop, 0, 0, 1},
        {"e", cmd_heading, 0, 0, 1}, {"ecm", cmd_ecm, 0, 0, 0}, {"enc", cmd_encrypt, 0, 0, 1},
        {"fcr", cmd_fire_control_report, 0, 0, 1}, {"fire", cmd_fire, 0, 0, 0}, {"give", cmd_give, 1, 0, 0},
        {"helm", cmd_helm, 0, 0, 1}, {"help", cmd_help, 0, 0, 1}, {"holo", cmd_hologram, 1, 0, 0},
        {"icr", cmd_incoming_report, 0, 0, 1}, {"jump", cmd_jump, 0, 1, 1}, {"list", cmd_list, 0, 0, 1},
        {"load", cmd_load, 1, 0, 1}, {"lrs", cmd_long_range_scan, 0, 0, 1}, {"map", cmd_map, 0, 0, 1},
        {"n", cmd_heading, 0, 0, 1}, {"name", cmd_name, 0, 0, 1}, {"ne", cmd_heading, 0, 0, 1},
        {"nw", cmd_heading, 0, 0, 1}, {"quit", cmd_quit, 0, 0, 1}, {"remove", cmd_remove, 0, 0, 0},
        {"repair", cmd_repair, 0, 0, 1}, {"rpt", cmd_report, 0, 0, 1}, {"s", cmd_heading, 0, 0, 1},
        {"scan", cmd_scan, 0, 0, 0}, {"scr", cmd_screen, 0, 0, 0}, {"se", cmd_heading, 0, 0, 1},
        {"self", cmd_self_destruct, 0, 0, 0}, {"send", cmd_send, 0, 0, 1}, {"set", cmd_set, 0, 0, 1},
        {"shi", cmd_shield, 0, 0, 0}, {"sight", cmd_sight, 0, 0, 0}, {"silence", cmd_silence, 0, 0, 1},
        {"srs", cmd_short_range_scan, 0, 0, 1}, {"sset", cmd_sysop_set, 0, 0, 1}, {"survey", cmd_survey, 0, 0, 1},
        {"sw", cmd_heading, 0, 0, 1}, {"target", cmd_target, 0, 0, 0}, {"top", cmd_top, 0, 0, 1},
        {"velocity", cmd_velocity, 0, 0, 1}, {"w", cmd_heading, 0, 0, 1}, {"who", cmd_who, 0, 0, 1},
        {"x", cmd_quit, 0, 0, 1}};
HelpTopic help_topics[113] = {{"1", HELPMOVE}, {"2", HELPVELO}, {"3", HELPHELM}, {"4", HELPSEND}, {"5", HELPENCR},
        {"6", HELPSILE}, {"7", HELPSCAN}, {"8", HELPSIGH}, {"9", HELPDISP}, {"10", HELPMAP}, {"11", HELPSRS},
        {"12", HELPLRS}, {"13", HELPICR}, {"14", HELPDCR}, {"16", HELPTARG}, {"17", HELPFIRE}, {"18", HELPLOAD},
        {"19", HELPFCR}, {"20", HELPSHI}, {"21", HELPSHI}, {"23", HELPAMS}, {"24", HELPECM}, {"26", HELPHOLO},
        {"27", HELPHELP}, {"28", HELPNAME}, {"29", HELPGIVE}, {"30", HELPSELF}, {"31", HELPRPT}, {"32", HELPTOP},
        {"33", HELPWHO}, {"34", HELPBANK}, {"35", HELPSURV}, {"36", HELPSET}, {"37", HELPBUIL}, {"38", HELPREMV},
        {"39", HELPREPA}, {"40", HELPLIST}, {"41", HELPADD}, {"42", HELPDROP}, {"50", HELPGEN}, {"51", HELPMOVE},
        {"52", HELPTERR}, {"53", HELPSTRA}, {"54", HELPSCOR}, {"55", HELPSUPR}, {"56", HELPNUKE}, {"57", HELPQUIK},
        {"58", HELPNEW}, {"59", HELPPROV}, {"60", HELPRESO}, {"61", HELPINDU}, {"62", HELPPEOP}, {"63", HELPTROP},
        {"64", HELPARMR}, {"65", HELPCHAS}, {"66", HELPDEFS}, {"67", HELPWPNS}, {"68", HELPFCTL}, {"ADD", HELPADD},
        {"AMS", HELPAMS}, {"ARMOR", HELPARMR}, {"BANK", HELPBANK}, {"BUI", HELPBUIL}, {"CHASSIS", HELPCHAS},
        {"DCR", HELPDCR}, {"DEFENSES", HELPDEFS}, {"DIS", HELPDISP}, {"DROP", HELPDROP}, {"ECM", HELPECM},
        {"ENC", HELPENCR}, {"FCR", HELPFCR}, {"FIRE", HELPFIRE}, {"GENERAL", HELPGEN}, {"GIVE", HELPGIVE},
        {"HELM", HELPHELM}, {"HELP", HELPHELP}, {"HOLO", HELPHOLO}, {"ICR", HELPICR}, {"INDUSTRY", HELPINDU},
        {"LIST", HELPLIST}, {"LOAD", HELPLOAD}, {"LRS", HELPLRS}, {"MAP", HELPMAP}, {"MOVEMENT", HELPMOVE},
        {"NAM", HELPNAME}, {"NEW", HELPNEW}, {"NUC", HELPNUKE}, {"POP", HELPPEOP}, {"PROV", HELPPROV},
        {"QUICK", HELPQUIK}, {"REMOVE", HELPREMV}, {"REP", HELPREPA}, {"RESOURCE", HELPRESO}, {"RPT", HELPRPT},
        {"SCA", HELPSCAN}, {"SCORE", HELPSCOR}, {"SELF", HELPSELF}, {"SEN", HELPSEND}, {"SET", HELPSET},
        {"SHI", HELPSHI}, {"SIG", HELPSIGH}, {"SIL", HELPSILE}, {"SRS", HELPSRS}, {"STRA", HELPSTRA},
        {"SUR", HELPSURV}, {"TARG", HELPTARG}, {"TERRAIN", HELPTERR}, {"TOPICS", HELPTOPS}, {"TOP", HELPTOP},
        {"TROOPS", HELPTROP}, {"VEL", HELPVELO}, {"WEAPONS", HELPWPNS}, {"WHO", HELPWHO}};
Command *current_command = 0;
unsigned char map_cells[450] = {0};
int province_key[2] = {0};

/* 7:0000 */
Command *find_command(char *text, Command *table, int count)
{
    int result;
    Command *low;
    Command *middle;
    Command *high;
    int length;
    low = table;
    high = table + (count - 1);
    if ((length = strlen(text)) < 3)
        length = 3;
    while (low <= high) {
        middle = low + (high - low) / 2;
        if ((result = strncmp(text, middle->name, length)) < 0) {
            if (middle == low)
                break;
            high = middle - 1;
        }
        else if (result > 0) {
            if (middle == high)
                break;
            low = middle + 1;
        }
        else {
            return middle;
        }
    }
    return 0;
}

/* 7:0104 */
void game_input(void)
{
    char *text;
    if (margc != 0) {
        text = margv[0];
        while (*text) {
            *text = tolower((unsigned char)*text);
            ++text;
        }
        if ((current_command = find_command(margv[0], commands, 52)) != 0) {
            if (current_command->needs_credits && !hasmkey(3)) {
                prfmsg(NEEDCRED);
                outprf(usrnum);
            }
            else if (current_command->sysop_only && !(usrptr->flags & 0x48L)) {
                prfmsg(SYSONLY);
                outprf(usrnum);
            }
            else if ((sessions[usrnum].tank->flags & 1) && !current_command->allowed_in_factory) {
                prfmsg(NOTINFAC);
                outprf(usrnum);
            }
            else {
                current_command->handler();
            }
        }
        else {
            prfmsg(FORHELP);
            outprf(usrnum);
        }
    }
    else {
        prfmsg(FORHELP);
        outprf(usrnum);
    }
}

/* 7:0219 */
void cmd_help(void)
{
    int i;
    if (margc == 2) {
        for (i = 0; i < 113; ++i) {
            if (has_prefix(margv[1], help_topics[i].name)) {
                if (help_topics[i].message == HELPSUPR)
                    prfmsg(help_topics[i].message, format_number(superpower_population));
                else
                    prfmsg(help_topics[i].message);
                break;
            }
        }
        if (i > 113)
            prfmsg(HELPCMDS);
    }
    else {
        prfmsg(HELPCMDS);
    }
    outprf(usrnum);
}

/* 7:02DD */
void cmd_quit(void)
{
    if (current_session->combat_timer > 0) {
        prfmsg(CANTX);
    }
    else {
        usrptr->crdrat = mmucrr;
        dfaSetBlk(tank_db);
        dfaGetEQ(0, current_session->tank, 1);
        dfaUpdate(current_session->tank);
        current_session->flags &= ~1;
        current_session->flags &= ~16;
        current_session->flags &= ~32;
        usrptr->substt = 1;
        prfmsg(SHRTMENU);
        btupmt(usrnum, 0);
    }
    outprf(usrnum);
}

/* 7:03E1 */
void cmd_top(void)
{
    Account account;
    int count = 0;
    dfaSetBlk(account_db);
    prfmsg(TOPHEAD);
    if (dfaQueryHI(1)) {
        do {
            dfaAbsRec(&account, 1);
            if (account.score == 0L)
                break;
            if (account.flags & 1)
                prfmsg(TOP2, &account, account.kills, format_number(account.score), account.nation);
            else
                prfmsg(TOP1, &account, account.kills, format_number(account.score), account.nation);
            if (++count >= top_player_count)
                break;
        } while (dfaQueryPR());
    }
    outprf(usrnum);
}

/* 7:04CD */
void cmd_name(void)
{
    if (margc >= 3) {
        if (sameto(margv[1], "AFV")) {
            rstrin();
            strncpy(current_session->tank->name, margv[2], 29);
            current_session->tank->name[29] = 0;
            prfmsg(NAMED1, current_session->tank->name);
        }
        else if (sameto(margv[1], "PROVINCE")) {
            dfaSetBlk(province_db);
            province_key[0] = current_session->tank->prov_row;
            province_key[1] = current_session->tank->prov_col;
            if (dfaAcqEQ(current_session->province, province_key, 0)) {
                if (!strncmp(current_session->province->owner, usaptr->userid, 30)) {
                    rstrin();
                    strncpy(current_session->province->name, margv[2], 29);
                    current_session->province->name[29] = 0;
                    prfmsg(NAMED2, current_session->province->name);
                    dfaUpdate(current_session->province);
                }
                else {
                    prfmsg(BUILNOTU);
                }
            }
        }
        else if (sameto(margv[1], "NATION")) {
            rstrin();
            strncpy(current_session->account->nation, margv[2], 29);
            current_session->account->nation[29] = 0;
            prfmsg(NAMED3, current_session->account->nation);
        }
        else {
            prfmsg(HELPNAME);
        }
    }
    else {
        prfmsg(HELPNAME);
    }
    outprf(usrnum);
}

/* 7:0770 */
void cmd_give(void)
{
    int found;
    Session *recipient;
    long amount;
    if (margc != 3) {
        prfmsg(HELPGIVE);
    }
    else if (!strncmp(margv[2], usaptr->userid, 30)) {
        prfmsg(GIVENOTU);
    }
    else if isalpha ((unsigned char)margv[1][0]) {
        prfmsg(HELPGIVE);
    }
    else {
        amount = atol(margv[1]);
        if (amount < 0L) {
            prfmsg(HELPGIVE);
        }
        else if (current_session->account->cash < amount) {
            prfmsg(GIVENEN);
        }
        else if (current_session->account->cash < min_balance_to_give) {
            prfmsg(GIVEMINB, l2as(min_balance_to_give));
        }
        else {
            rstrin();
            if (!(found = find_online_user(margv[2]))) {
                prfmsg(GIVENTF, margv[2]);
            }
            else if (found != 1) {
                prfmsg(AMBIGUS, margv[2]);
            }
            else {
                recipient = sessions + othusn;
                if (recipient->flags & 1) {
                    current_session->account->cash -= amount;
                    recipient->account->cash += amount;
                    prfmsg(GAVE2, l2as(amount), current_session->account);
                    outprf(othusn);
                    prfmsg(GAVE1, l2as(amount), recipient->account);
                }
                else {
                    prfmsg(GIVENONL, margv[2]);
                }
            }
        }
    }
    outprf(usrnum);
}

/* 7:09D2 */
void cmd_bank(void)
{
    long amount;
    if (margc != 1) {
        if (sameto(margv[1], "ACCOUNT")) {
            prfmsg(BANKACCT, format_number(current_session->account->debt), loan_interest,
                    format_number(current_session->account->total_borrowed), format_number(default_debt));
        }
        else if (sameto(margv[1], "BORROW")) {
            if (margc == 3 && isdigit((unsigned char)margv[2][0])) {
                amount = atol(margv[2]);
                bank_borrow(amount);
            }
            else {
                prfmsg(HELPBANK);
            }
        }
        else if (sameto(margv[1], "REPAY") && margc == 3 && isdigit((unsigned char)margv[2][0])) {
            amount = atol(margv[2]);
            bank_repay(amount);
        }
        else {
            prfmsg(HELPBANK);
        }
    }
    else {
        prfmsg(HELPBANK);
    }
    outprf(usrnum);
}

/* 7:0B8E */
void bank_borrow(long amount)
{
    if (amount <= 0L) {
        prfmsg(HELPBANK);
    }
    else if (amount > max_single_loan) {
        prfmsg(BANKMXB, format_number(max_single_loan));
    }
    else if (current_session->account->total_borrowed >= max_total_loans) {
        prfmsg(BANKTTB, format_number(max_total_loans));
    }
    else {
        current_session->account->cash += amount;
        current_session->account->debt += amount;
        current_session->account->total_borrowed += amount;
        prfmsg(BANKBRWD, format_number(current_session->account->debt));
    }
}

/* 7:0CBB */
void bank_repay(long amount)
{
    if (amount <= 0L) {
        prfmsg(HELPBANK);
    }
    else if (current_session->account->cash < amount) {
        prfmsg(BANKNOTE);
    }
    else {
        current_session->account->debt -= amount;
        current_session->account->cash -= amount;
        if (current_session->account->debt < 0L)
            current_session->account->debt = 0L;
        prfmsg(BANKPAID, format_number(amount), format_number(current_session->account->debt));
    }
}

/* 7:0DBB */
void cmd_report(void)
{
    if (margc == 2) {
        if (sameto(margv[1], "PROVINCES")) {
            list_provinces(usaptr->userid);
        }
        else if (sameto(margv[1], "NATION")) {
            prfmsg(REPORT, current_session->account->nation, format_number(current_session->account->score),
                    format_number(current_session->account->cash), current_session->account->kills,
                    (current_session->account->flags & 1) ? "Superpower" : "Minor Power");
        }
        else {
            prfmsg(HELPRPT);
        }
    }
    else {
        prfmsg(HELPRPT);
    }
    outprf(usrnum);
}

/* 7:0EE9 */
void list_provinces(char *owner)
{
    long total_score = 0L;
    long total_cash = 0L;
    Province record;
    dfaSetBlk(province_db);
    stzcpy(record.owner, owner, 30);
    prfmsg(PVLHEAD, owner);
    if (dfaQueryEQ(record.owner, 1)) {
        do {
            dfaAbsRec(&record, 1);
            if (!sameas(owner, record.owner))
                break;
            prfmsg(PVLDTL, record.row, record.col, format_number(record.population), format_number(record.troops),
                    record.name, record.nukes);
            total_score += record.population;
            total_cash += record.troops;
        } while (dfaQueryNX());
        prfmsg(PVLFOOT, format_number(total_score), format_number(total_cash));
    }
    else {
        prfmsg(PVLNONE);
    }
}

/* 7:102F */
void cmd_self_destruct(void)
{
    int distance;
    int i;
    Session *user;
    if (margc == 2) {
        if (sameas(margv[1], "START")) {
            for (i = 0, user = sessions; i < nterms; ++i, ++user) {
                if (user->flags & 1) {
                    distance = tank_distance(current_session->tank, user->tank);
                    if (distance < 10 && i != usrnum) {
                        prfmsg(SELFOST);
                        outprf(i);
                    }
                }
            }
            clrprf();
            current_session->self_destruct = 10;
            prfmsg(SELFUST, current_session->self_destruct);
        }
        else if (sameas(margv[1], "STOP")) {
            current_session->self_destruct = 0;
            prfmsg(SELFSTOP);
        }
        else {
            prfmsg(HELPSELF);
        }
    }
    else {
        prfmsg(HELPSELF);
    }
    send_to_channel(usrnum);
}

/* 7:117A */
void cmd_send(void)
{
    int i;
    if (margc == 1) {
        prfmsg(HELPSEND);
        send_to_channel(usrnum);
        return;
    }
    if (tolower((unsigned char)margv[1][0]) == 'x') {
        rstrin();
        prfmsg(SENDX, current_session->tank->name, margv[2]);
        for (i = 0; i < nterms; ++i)
            if (i != usrnum && (sessions[i].flags & 1) && sessions[i].encrypt_key == sessions[usrnum].encrypt_key)
                outprf(i);
        clrprf();
        prfmsg(SENTX);
    }
    else {
        current_session->flags &= ~8;
        rstrin();
        prfmsg(SEND, current_session->tank->name, margv[1]);
        for (i = 0; i < nterms; ++i)
            if (i != usrnum && (sessions[i].flags & 1) && !(sessions[i].flags & 8))
                outprf(i);
        clrprf();
        prfmsg(SENT);
    }
    send_to_channel(usrnum);
}

/* 7:1344 */
void cmd_encrypt(void)
{
    if (margc == 1) {
        prfmsg(ENCRCUR, current_session->encrypt_key);
    }
    else if (margc != 2 || isalpha((unsigned char)margv[1][0])) {
        prfmsg(HELPENCR);
    }
    else {
        current_session->encrypt_key = atol(margv[1]);
        prfmsg(ENCRNEW, current_session->encrypt_key);
    }
    send_to_channel(usrnum);
}

/* 7:13F2 */
void cmd_silence(void)
{
    current_session->flags |= 8;
    prfmsg(SILENT);
    send_to_channel(usrnum);
}

/* 7:1425 */
void cmd_who(void)
{
    register int i;
    if (margc != 1) {
        prfmsg(HELPWHO);
    }
    else {
        for (i = 0; i < nterms; ++i) {
            if (sessions[i].flags & 1)
                prfmsg(WHO1, sessions[i].account,
                        sessions[i].account->nation[0] == 0 ? "unknown allegiance" : sessions[i].account->nation);
        }
    }
    send_to_channel(usrnum);
}

/* 7:14F2 */
void cmd_velocity(void)
{
    int speed;
    if (margc != 2 || isalpha((unsigned char)*margv[1]) || (speed = atol(margv[1])) < 0)
        prfmsg(HELPVELO);
    else if (current_session->tank->chassis_damage > 0)
        prfmsg(CHASDAMG, chassis_types[current_session->tank->chassis].name);
    else if (chassis_types[current_session->tank->chassis].top_speed < speed)
        prfmsg(VELOMAX, chassis_types[current_session->tank->chassis].top_speed);
    else {
        if (current_session->tank->flags & 1)
            current_session->tank->flags &= ~1;
        current_session->tank->new_speed = atol(margv[1]);
        prfmsg(VELOSET, current_session->tank->new_speed);
    }
    send_to_channel(usrnum);
}

/* 7:166B */
void cmd_heading(void)
{
    if (current_session->tank->chassis_damage > 0)
        prfmsg(CHASDAMG, chassis_types[current_session->tank->chassis].name);
    else if (sameas(margv[0], "N")) {
        current_session->tank->new_heading = 0;
        prf("Turning north\r");
    }
    else if (sameas(margv[0], "S")) {
        current_session->tank->new_heading = 180;
        prf("Turning south\r");
    }
    else if (sameas(margv[0], "E")) {
        current_session->tank->new_heading = 90;
        prf("Turning east\r");
    }
    else if (sameas(margv[0], "W")) {
        current_session->tank->new_heading = 270;
        prf("Turning west\r");
    }
    else if (sameas(margv[0], "NE")) {
        current_session->tank->new_heading = 45;
        prf("Turning northeast\r");
    }
    else if (sameas(margv[0], "NW")) {
        current_session->tank->new_heading = 315;
        prf("Turning northwest\r");
    }
    else if (sameas(margv[0], "SE")) {
        current_session->tank->new_heading = 135;
        prf("Turning southeast\r");
    }
    else if (sameas(margv[0], "SW")) {
        current_session->tank->new_heading = 225;
        prf("Turning southwest\r");
    }
    send_to_channel(usrnum);
}

/* 7:18AA */
void cmd_jump(void)
{
    if (margc != 3 || isalpha((unsigned char)*margv[1]) || isalpha((unsigned char)*margv[2]))
        prfmsg(HELPJUMP);
    else {
        current_session->tank->prov_row = atol(margv[1]);
        current_session->tank->prov_col = atol(margv[2]);
        prfmsg(JUMPED);
    }
    send_to_channel(usrnum);
}

/* 7:1971 */
void cmd_map(void)
{
    int row, column, i;
    int previous, old, terrain;
    Session *player;
    dfaSetBlk(province_db);
    province_key[0] = current_session->tank->prov_row;
    province_key[1] = current_session->tank->prov_col;
    if (!dfaAcqEQ(current_session->province, province_key, 0)) {
        prfmsg(MAPERROR);
        return;
    }
    row = 0;
    do {
        column = 0;
        do {
            map_cells[row * 30 + column] = current_session->province->terrain[row * 30 + column];
            ++column;
        } while (column < 30);
        ++row;
    } while (row < 15);
    row = 0;
    do {
        column = 0;
        do {
            if (current_session->province->buildings[row * 30 + column] & 1)
                map_cells[row * 30 + column] = '@';
            else if (current_session->province->buildings[row * 30 + column] & 2)
                map_cells[row * 30 + column] = '#';
            ++column;
        } while (column < 30);
        ++row;
    } while (row < 15);
    for (i = 0, player = sessions; i < nterms + mechanoid_count; ++i, ++player)
        if ((player->flags & 1) && !(player->tank->flags & 1) &&
                current_session->tank->prov_row == player->tank->prov_row &&
                current_session->tank->prov_col == player->tank->prov_col)
            map_cells[player->tank->zone_row * 30 + player->tank->zone_col] = player->letter;
    prfmsg(MAPHEAD, current_session->province->row, current_session->province->col);
    prfmsg(BOXTOP);
    if (color_maps) {
        for (previous = old = -1, row = 0; row < 15; ++row) {
            prf("\263");
            for (column = 0; column < 30; ++column) {
                terrain = map_cells[row * 30 + column];
                if (terrain < 7) {
                    old = previous;
                    previous = terrain;
                    if (previous != old)
                        prf(terrain_types[terrain].color);
                    if (terrain_types[terrain].symbol == '~')
                        prf("~~");
                    else
                        prf("%c", terrain_types[terrain].symbol);
                }
                else {
                    prf("\033[37m%c", map_cells[row * 30 + column]);
                    previous = -1;
                }
            }
            prf("\263\r");
        }
    }
    else {
        for (row = 0; row < 15; ++row) {
            prf("\263");
            for (column = 0; column < 30; ++column) {
                terrain = map_cells[row * 30 + column];
                if (terrain < 7) {
                    if (terrain_types[terrain].symbol == '~')
                        prf("~~");
                    else
                        prf("%c", terrain_types[terrain].symbol);
                }
                else
                    prf("%c", map_cells[row * 30 + column]);
            }
            prf("\263\r");
        }
    }
    prfmsg(BOXBOT);
    send_to_channel(usrnum);
}

/* 7:1D5A */
void cmd_survey(void)
{
    int relation, percentage;
    long friendly, other;
    dfaSetBlk(province_db);
    province_key[0] = current_session->tank->prov_row;
    province_key[1] = current_session->tank->prov_col;
    if (!dfaAcqEQ(current_session->province, province_key, 0)) {
        prfmsg(MAPERROR);
        return;
    }
    relation = strncmp(current_session->province->owner, usaptr->userid, 30);
    if (relation == 0) {
        percentage = (double)current_session->province->minerals / minerals_per_nuke * 100.0;
        friendly = current_session->province->troops -
                   (current_session->province->guard_percent * 0.01 * current_session->province->troops);
        sprintf(scratch_text, "%s", format_number(friendly));
        other = current_session->province->troops - friendly;
        sprintf(scratch_text2, "%s", format_number(other));
        prfmsg(SURVEY1, current_session->province->row, current_session->province->col,
                current_session->province->name,
                current_session->province->owner[0] == 0 ? "<no one>" : current_session->province->owner,
                format_number(current_session->province->population),
                format_number(current_session->province->troops),
                format_number(current_session->province->max_troops), current_session->province->growth_rate,
                current_session->province->levy_rate, current_session->province->tax_rate,
                format_number(
                        tax_revenue(current_session->province->population, current_session->province->tax_rate)),
                current_session->province->nukes, percentage, current_session->province->guard_percent, scratch_text2,
                current_session->province->orders & 1 ? "Fortified" : "Open Field",
                100 - current_session->province->guard_percent, scratch_text,
                current_session->province->orders & 2 ? "Strategic" : "Normal",
                rating_text(current_session->province->loyalty), current_session->province->farming_labor,
                rating_text(current_session->province->grain_quality), current_session->province->grain,
                rating_text(current_session->province->education), current_session->province->refining_labor,
                rating_text(current_session->province->oil_quality), current_session->province->oil,
                rating_text(current_session->province->aggression), current_session->province->mining_labor,
                rating_text(current_session->province->mineral_quality), current_session->province->minerals);
    }
    else {
        prfmsg(SURVEY2, current_session->province->row, current_session->province->col,
                current_session->province->name,
                current_session->province->owner[0] == 0 ? "<no one>" : current_session->province->owner,
                quantity_text(current_session->province->population),
                quantity_text(current_session->province->troops), rating_text(current_session->province->loyalty),
                percent_text(current_session->province->farming_labor),
                rating_text(current_session->province->grain_quality),
                rating_text(current_session->province->education),
                percent_text(current_session->province->refining_labor),
                rating_text(current_session->province->oil_quality),
                rating_text(current_session->province->aggression),
                percent_text(current_session->province->mining_labor),
                rating_text(current_session->province->mineral_quality));
    }
    send_to_channel(usrnum);
}

/* 7:242C */
char *rating_text(int value)
{
    char *description;
    switch (value) {
    case 0:
        description = "poor";
        break;
    case 1:
        description = "adequate";
        break;
    case 2:
        description = "good";
        break;
    case 3:
        description = "superior";
        break;
    default:
        description = "unknown";
        break;
    }
    return description;
}

/* 7:248A */
char *percent_text(int value)
{
    char *description;
    if (value < 26)
        description = "poor";
    else if (value < 51)
        description = "adequate";
    else if (value < 76)
        description = "good";
    else
        description = "superior";
    return description;
}

/* 7:24D9 */
char *quantity_text(long value)
{
    char *description;
    if (value == 0L)
        description = "Barren";
    else if (value < 1000L)
        description = "Insignificant";
    else if (value < 10000L)
        description = "Sparse";
    else if (value < 50000L)
        description = "Light";
    else if (value < 100000L)
        description = "Moderate";
    else if (value < 500000L)
        description = "Heavy";
    else if (value < 1000000L)
        description = "Vast";
    else if (value < 10000000L)
        description = "Immense";
    else
        description = "Apocalyptic";
    return description;
}

/* 7:25BD */
void cmd_target(void)
{
    if (margc == 1) {
        prfmsg(HELPTARG);
        send_to_channel(usrnum);
        return;
    }
    current_session->target_type = 1;
    if (current_session->tank->fire_control_damage > 0) {
        prfmsg(FIREDAMG, fire_control_types[current_session->tank->fire_control].name);
        send_to_channel(usrnum);
        return;
    }
    if (isdigit((unsigned char)margv[1][0]) || margv[1][0] == '-')
        target_bearing();
    else if (current_session->tank->systems[3].flags & 2) {
        prfmsg(TARGECMU);
        send_to_channel(usrnum);
    }
    else if (sameas(margv[1], "TROOPS"))
        target_troops();
    else if (sameas(margv[1], "RESOURCES"))
        target_resources();
    else if (sameas(margv[1], "ZONE"))
        target_zone();
    else
        target_tank();
}

/* 7:2718 */
void target_tank(void)
{
    int distance;
    find_session_by_letter(margv[1]);
    if (othusn == -1) {
        prfmsg(NOTHERE);
        send_to_channel(usrnum);
        return;
    }
    if (othusn == usrnum) {
        prfmsg(TARGNOTU);
        send_to_channel(usrnum);
        return;
    }
    if (other_session->tank->systems[3].flags & 2) {
        prfmsg(TARGECMO, other_session->tank->name);
        send_to_channel(usrnum);
        return;
    }
    if (rand() % 101 > fire_control_types[current_session->tank->fire_control].accuracy) {
        prfmsg(TARGFAIL);
        send_to_channel(usrnum);
        return;
    }
    distance = tank_distance(current_session->tank, other_session->tank);
    if (fire_control_types[current_session->tank->fire_control].target_range < distance) {
        prfmsg(TARGEOSR);
        send_to_channel(usrnum);
        return;
    }
    current_session->target_type = 2;
    current_session->target = othusn;
    prfmsg(TARGSETA, margv[1]);
    send_to_channel(usrnum);
}

/* 7:288C */
void target_bearing(void)
{
    int turn;
    if ((turn = atol(margv[1])) < -180 || turn > 180)
        prfmsg(TARGIDIR);
    else {
        current_session->target_type = 3;
        current_session->target = turn;
        prfmsg(TARGSETD, current_session->target);
    }
    send_to_channel(usrnum);
}

/* 7:290E */
void target_zone(void)
{
    if (margc != 6) {
        prfmsg(HELPTRG2);
        send_to_channel(usrnum);
        return;
    }
    if (isdigit((unsigned char)*margv[2]) && isdigit((unsigned char)*margv[3]) && isdigit((unsigned char)*margv[4]) &&
            isdigit((unsigned char)*margv[5])) {
        current_session->aim_prov_row = atol(margv[2]);
        current_session->aim_prov_col = atol(margv[3]);
        current_session->aim_zone_row = atol(margv[4]);
        current_session->aim_zone_col = atol(margv[5]);
    }
    else {
        prfmsg(HELPTRG2);
        send_to_channel(usrnum);
        return;
    }
    if (current_session->aim_prov_row < 0 || current_session->aim_prov_row >= map_size ||
            current_session->aim_prov_col < 0 || current_session->aim_prov_col >= map_size ||
            current_session->aim_zone_row < 0 || current_session->aim_zone_row >= 15 ||
            current_session->aim_zone_col < 0 || current_session->aim_zone_col >= 30)
        prfmsg(TRGINVZN, map_size - 1, map_size - 1, 14, 29);
    else {
        current_session->target_type = 6;
        current_session->target = 0;
        sprintf(scratch_text, "Province Zone %d-%d %d-%d", current_session->aim_prov_row,
                current_session->aim_prov_col, current_session->aim_zone_row, current_session->aim_zone_col);
        prfmsg(TARGSETA, scratch_text);
    }
    send_to_channel(usrnum);
}

/* 7:2B9F */
void target_troops(void)
{
    if (!strncmp(current_session->province->owner, usaptr->userid, 30)) {
        prfmsg(ATKNOTU);
        send_to_channel(usrnum);
        return;
    }
    if ((current_session->province
                        ->buildings[current_session->tank->zone_row * 30 + current_session->tank->zone_col] &
                1) ||
            (current_session->province
                            ->buildings[current_session->tank->zone_row * 30 + current_session->tank->zone_col] &
                    2)) {
        current_session->target_type = 4;
        current_session->flags |= 0x20;
        current_session->flags &= ~0x10;
        dfaSetBlk(province_db);
        province_key[0] = current_session->tank->prov_row;
        province_key[1] = current_session->tank->prov_col;
        dfaAcqEQ(current_session->province, province_key, 0);
        current_session->province->army_troops =
                current_session->province->troops -
                (current_session->province->guard_percent * 0.01 * current_session->province->troops);
        current_session->province->guard_troops =
                current_session->province->troops - current_session->province->army_troops;
        prfmsg(ATKTRG1);
        describe_defenders();
        send_to_channel(usrnum);
        dfaUpdate(current_session->province);
        prfmsg(ATKHELP, current_session->province->row, current_session->province->col);
        send_to_user(current_session->province->owner);
    }
    else {
        prfmsg(ATKNTHER);
        send_to_channel(usrnum);
    }
}

/* 7:2E8B */
void target_resources(void)
{
    if (!strncmp(current_session->province->owner, usaptr->userid, 30)) {
        prfmsg(ATKNOTU);
        send_to_channel(usrnum);
        return;
    }
    if ((current_session->province
                        ->buildings[current_session->tank->zone_row * 30 + current_session->tank->zone_col] &
                1) ||
            (current_session->province
                            ->buildings[current_session->tank->zone_row * 30 + current_session->tank->zone_col] &
                    2)) {
        current_session->target_type = 5;
        current_session->flags &= ~0x20;
        current_session->flags |= 0x10;
        dfaSetBlk(province_db);
        province_key[0] = current_session->tank->prov_row;
        province_key[1] = current_session->tank->prov_col;
        dfaAcqEQ(current_session->province, province_key, 0);
        current_session->province->army_troops =
                current_session->province->troops -
                (current_session->province->guard_percent * 0.01 * current_session->province->troops);
        current_session->province->guard_troops =
                current_session->province->troops - current_session->province->army_troops;
        prfmsg(ATKTRG2);
        describe_defenders();
        send_to_channel(usrnum);
        prfmsg(ATKHELP, current_session->province->row, current_session->province->col);
        send_to_user(current_session->province->owner);
    }
    else {
        prfmsg(ATKNTHER);
        send_to_channel(usrnum);
    }
}

/* 7:315B */
void describe_defenders(void)
{
    long population;
    if (current_session->province->buildings[current_session->tank->zone_row * 30 + current_session->tank->zone_col] &
            1)
        population = current_session->province->troops;
    else
        population = current_session->province->army_troops;
    if (current_session->province->orders & 1) {
        if (population == 0L)
            prfmsg(ATKFRT1);
        else if (population < 1000L)
            prfmsg(ATKFRT2);
        else if (population < 10000L)
            prfmsg(ATKFRT3);
        else if (population < 50000L)
            prfmsg(ATKFRT4);
        else if (population < 100000L)
            prfmsg(ATKFRT5);
        else if (population < 500000L)
            prfmsg(ATKFRT6);
        else if (population < 1000000L)
            prfmsg(ATKFRT7);
        else
            prfmsg(ATKFRT8);
    }
    else {
        if (population == 0L)
            prfmsg(ATKFLD1);
        else if (population < 1000L)
            prfmsg(ATKFLD2);
        else if (population < 10000L)
            prfmsg(ATKFLD3);
        else if (population < 50000L)
            prfmsg(ATKFLD4);
        else if (population < 100000L)
            prfmsg(ATKFLD5);
        else if (population < 500000L)
            prfmsg(ATKFLD6);
        else if (population < 1000000L)
            prfmsg(ATKFLD7);
        else
            prfmsg(ATKFLD8);
    }
}

/* 7:3327 */
void cmd_sight(void)
{
    int bearing, distance;
    if (margc != 2 || !isalpha((unsigned char)*margv[1])) {
        prfmsg(HELPSIGH);
        send_to_channel(usrnum);
        return;
    }
    find_session_by_letter(margv[1]);
    if (othusn < 0 || (other_session->tank->flags & 1)) {
        prfmsg(NOTHERE);
        send_to_channel(usrnum);
        return;
    }
    distance = tank_distance(current_session->tank, other_session->tank);
    bearing = tank_bearing(current_session->tank, other_session->tank);
    if (fire_control_types[current_session->tank->fire_control].sight_range < distance) {
        prfmsg(TARGEOSR);
        send_to_channel(usrnum);
        return;
    }
    if (other_session->tank->systems[4].flags & 2)
        prfmsg(SIGHT, other_session->tank->systems[4].value, other_session->tank->speed,
                heading_name(other_session->tank->heading));
    else
        prfmsg(SIGHT, bearing, other_session->tank->speed, heading_name(other_session->tank->heading));
    send_to_channel(usrnum);
}

/* 7:34EC */
void cmd_scan(void)
{
    int distance, bearing, damage;
    if (margc != 2 || !isalpha((unsigned char)*margv[1])) {
        prfmsg(HELPSCAN);
        send_to_channel(usrnum);
        return;
    }
    if (current_session->tank->fire_control_damage > 0) {
        prfmsg(FIREDAMG, fire_control_types[current_session->tank->fire_control].name);
        send_to_channel(usrnum);
        return;
    }
    if (current_session->tank->systems[3].flags & 2) {
        prfmsg(SCANECMU);
        send_to_channel(usrnum);
        return;
    }
    find_session_by_letter(margv[1]);
    if (othusn < 0 || (other_session->tank->flags & 1)) {
        prfmsg(NOTHERE);
        send_to_channel(usrnum);
        return;
    }
    if (other_session->tank->flags & 1) {
        prfmsg(NOTHERE);
        send_to_channel(usrnum);
        return;
    }
    if (other_session->tank->systems[3].flags & 2) {
        prfmsg(SCANECMO, other_session->tank->name);
        send_to_channel(usrnum);
        return;
    }
    if (other_session->tank->systems[4].flags & 2) {
        other_session->tank->systems[4].flags &= ~2;
        prfmsg(HOLOGONE);
        send_to_channel(othusn);
    }
    distance = tank_distance(current_session->tank, other_session->tank);
    bearing = tank_bearing(current_session->tank, other_session->tank);
    if (fire_control_types[current_session->tank->fire_control].target_range < distance) {
        prfmsg(TARGEOSR);
        send_to_channel(usrnum);
        return;
    }
    prfmsg(SCANNED, current_session->tank->name);
    send_to_channel(othusn);
    clrprf();
    damage = (double)other_session->tank->damage / other_session->tank->max_damage * 100.0;
    prfmsg(SCAN, other_session->tank->name, other_session->account, other_session->tank->kills,
            other_session->tank->model == -1 ? "(unknown)" : tank_models[other_session->tank->model].name, bearing,
            hull_types[other_session->tank->hull].name, other_session->tank->speed,
            armor_types[other_session->tank->armor].name, heading_name(other_session->tank->heading),
            chassis_types[other_session->tank->chassis].name, distance, damage);
    send_to_channel(usrnum);
}

/* 7:38DC */
void cmd_long_range_scan(void)
{
    int i;
    Session *player;
    int distance, bearing;
    if (current_session->tank->fire_control_damage > 0)
        prfmsg(FIREDAMG, fire_control_types[current_session->tank->fire_control].name);
    else {
        prfmsg(LRSHEAD);
        for (i = 0, player = sessions; i < nterms + mechanoid_count; ++i, ++player)
            if (player->flags & 1) {
                distance = tank_distance(current_session->tank, player->tank);
                bearing = tank_bearing(current_session->tank, player->tank);
                prfmsg(LRSLINE, heading_name(nearest_heading(bearing)), distance);
            }
    }
    send_to_channel(usrnum);
}

/* 7:3A0E */
void cmd_short_range_scan(void)
{
    int count;
    if (margc > 1) {
        if (margc != 2 || !isdigit((unsigned char)*margv[1])) {
            prfmsg(HELPSRS);
            send_to_channel(usrnum);
            return;
        }
        if ((count = atol(margv[1])) <= 0 || count > 10) {
            prfmsg(INVNUM, 10);
            send_to_channel(usrnum);
            return;
        }
    }
    else
        count = 1;
    if (current_session->tank->fire_control_damage > 0)
        prfmsg(FIREDAMG, fire_control_types[current_session->tank->fire_control].name);
    else {
        prfmsg(SRSHEAD, count);
        draw_short_range_scan(count);
    }
    send_to_channel(usrnum);
}

/* 7:3B0B */
void draw_short_range_scan(int scale)
{
    int i;
    Session *player;
    int width, delta_x, x_step, cell_x, origin_x;
    int row, column;
    int height, delta_y, y_step, cell_y, origin_y;
    unsigned char cells[450];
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
    origin_x = current_session->tank->prov_col * 30 + current_session->tank->zone_col;
    origin_y = current_session->tank->prov_row * 15 + current_session->tank->zone_row;
    for (i = 0, player = sessions; i < nterms + mechanoid_count; ++i, ++player) {
        if (player->flags & 1) {
            delta_x = player->tank->prov_col * 30 + player->tank->zone_col - origin_x;
            delta_y = player->tank->prov_row * 15 + player->tank->zone_row - origin_y;
            cell_x = delta_x / x_step + 15;
            cell_y = delta_y / y_step + 7;
            if (cell_x < 30 && cell_x > 0 && cell_y < 15 && cell_y > 0 && !(player->tank->flags & 1))
                cells[cell_y * 30 + cell_x] = player->letter;
        }
    }
    prfmsg(BOXTOP);
    row = 0;
    do {
        prf("\263");
        column = 0;
        do {
            prf("%c", cells[row * 30 + column]);
            ++column;
        } while (column < 30);
        prf("\263\n");
        ++row;
    } while (row < 15);
    prfmsg(BOXBOT);
}

/* 7:3D12 */
void cmd_display(void)
{
    int i;
    prfmsg(DISPAFV, current_session->tank->name, current_session->account, current_session->tank->kills,
            current_session->tank->model == -1 ? "(unknown)" : tank_models[current_session->tank->model].name,
            hull_types[current_session->tank->hull].name, armor_types[current_session->tank->armor].name,
            chassis_types[current_session->tank->chassis].name,
            fire_control_types[current_session->tank->fire_control].name);
    prfmsg(DISPWPNH);
    i = 0;
    do {
        if (current_session->tank->weapons[i].flags & 1)
            prfmsg(DISPWPN, i + 1, weapon_types[current_session->tank->weapons[i].type].name);
        ++i;
    } while (i < 10);
    prfmsg(DISPDEFH);
    i = 0;
    do {
        if (current_session->tank->systems[i].flags & 1)
            prfmsg(DISPDEF, system_types[i].code, system_types[i].name);
        ++i;
    } while (i < 10);
    send_to_channel(usrnum);
}

/* 7:3F2D */
void cmd_fire_control_report(void)
{
    int i, terrain;
    memset(scratch_text, 0, 80);
    if (current_session->target_type == 1) {
        sprintf(scratch_text, "none");
        prfmsg(FCR1A, scratch_text, "n/a", 0);
    }
    else if (current_session->target_type == 2) {
        other_session = sessions + current_session->target;
        terrain =
                other_session->province->terrain[other_session->tank->zone_row * 30 + other_session->tank->zone_col];
        sprintf(scratch_text, "%c", other_session->letter);
        prfmsg(FCR1A, scratch_text, terrain_types[terrain].name, terrain_cover(other_session));
    }
    else if (current_session->target_type == 3) {
        sprintf(scratch_text, "%d", current_session->target);
        prfmsg(FCR1B, scratch_text);
    }
    else if (current_session->target_type == 6) {
        sprintf(scratch_text, "%d-%d %d-%d", current_session->aim_prov_row, current_session->aim_prov_col,
                current_session->aim_zone_row, current_session->aim_zone_col);
        prfmsg(FCR1C, scratch_text);
    }
    i = 0;
    do {
        if (current_session->tank->weapons[i].flags & 1) {
            if (current_session->tank->weapons[i].damage > 0)
                prfmsg(FCR2A, i + 1, weapon_types[current_session->tank->weapons[i].type].name);
            else if (current_session->tank->weapons[i].load_timer > 0)
                prfmsg(FCR2B, i + 1, weapon_types[current_session->tank->weapons[i].type].name,
                        current_session->tank->weapons[i].ammo);
            else
                prfmsg(FCR2C, i + 1, weapon_types[current_session->tank->weapons[i].type].name,
                        current_session->tank->weapons[i].ammo);
        }
        if (current_session->tank->weapons[i].flags & 4)
            prfmsg(FCR2D, i + 1, current_session->tank->weapons[i].ammo);
        ++i;
    } while (i < 10);
    send_to_channel(usrnum);
}

/* 7:42AD */
void cmd_damage_report(void)
{
    int i, damage;
    prfmsg(DCRHEAD);
    prfmsg(DCRHEAD2);
    i = 0;
    do {
        if (current_session->tank->systems[i].flags & 1) {
            memset(scratch_text, 0, 80);
            if (i == 2)
                sprintf(scratch_text, "Heat Buildup: %s  Ammo bins remaining: %d",
                        heat_text(current_session->tank->systems[i].value),
                        current_session->tank->systems[i].counter);
            if (current_session->tank->systems[i].damage > 0)
                prfmsg(DCRDMGD, system_types[i].code, damage_text(current_session->tank->systems[i].damage),
                        current_session->tank->systems[i].damage);
            else if (current_session->tank->systems[i].flags & 2)
                prfmsg(DCRACTV, system_types[i].code, scratch_text);
            else if (current_session->tank->systems[i].flags & 8)
                prfmsg(DCRCHG, system_types[i].code, scratch_text);
            else
                prfmsg(DCRREADY, system_types[i].code, scratch_text);
        }
        if (current_session->tank->systems[i].flags & 4)
            prfmsg(DCRDES, system_types[i].code);
        ++i;
    } while (i < 10);
    if (current_session->tank->fire_control_damage > 0)
        prfmsg(DCRNOTOK, fire_control_types[current_session->tank->fire_control].name,
                damage_text(current_session->tank->fire_control_damage), current_session->tank->fire_control_damage);
    else
        prfmsg(DCROK, fire_control_types[current_session->tank->fire_control].name);
    if (current_session->tank->chassis_damage > 0)
        prfmsg(DCRNOTOK, chassis_types[current_session->tank->chassis].name,
                damage_text(current_session->tank->chassis_damage), current_session->tank->chassis_damage);
    else
        prfmsg(DCROK, chassis_types[current_session->tank->chassis].name);
    damage = (double)current_session->tank->damage / current_session->tank->max_damage * 100.0;
    prfmsg(DCRHULL, 100 - damage);
    send_to_channel(usrnum);
}

/* 7:466E */
char *damage_text(int value)
{
    char *description;
    if (value < 5)
        description = "light";
    else if (value < 10)
        description = "moderate";
    else if (value < 15)
        description = "heavy";
    else if (value < 20)
        description = "severe";
    else
        description = "critical";
    return description;
}

/* 7:46CC */
char *heat_text(int value)
{
    char *description;
    if (value < 5)
        description = "cool";
    else if (value < 10)
        description = "normal";
    else if (value < 15)
        description = "warm";
    else if (value < 28)
        description = "hot";
    else if (value < 30)
        description = "critical";
    else
        description = "overheated";
    return description;
}

/* 7:4739 */
void cmd_incoming_report(void)
{
    int i;
    int type;
    int any;
    prfmsg(ICR1);
    for (i = 0, any = 0; i < 10; ++i) {
        if ((type = current_session->incoming[i].weapon) > 0) {
            prfmsg(ICR2, weapon_types[type].name, current_session->incoming[i].distance,
                    current_session->incoming[i].distance / weapon_types[type].speed);
            any = 1;
        }
    }
    if (!any)
        prfmsg(ICR3);
    send_to_channel(usrnum);
}

/* 7:47FE */
void cmd_helm(void)
{
    unsigned char terrain;
    memset(scratch_text, 0, 80);
    memset(scratch_text2, 0, 80);
    if (current_session->tank->heading != current_session->tank->new_heading)
        sprintf(scratch_text, "(turning %s)", heading_name(current_session->tank->new_heading));
    if (current_session->tank->speed < current_session->tank->new_speed)
        sprintf(scratch_text2, "(accelerating to %d)", current_session->tank->new_speed);
    else if (current_session->tank->speed > current_session->tank->new_speed)
        sprintf(scratch_text2, "(decelerating to %d)", current_session->tank->new_speed);
    else if (current_session->tank->flags & 1)
        sprintf(scratch_text2, "(under repair)");
    terrain = current_session->province
                      ->terrain[current_session->tank->zone_row * 30 + current_session->tank->zone_col];
    prfmsg(HELM, heading_name(current_session->tank->heading), scratch_text, current_session->tank->speed,
            scratch_text2, current_session->tank->prov_row, current_session->tank->prov_col,
            current_session->tank->zone_row, current_session->tank->zone_col, terrain_types[terrain].name,
            terrain_cover(current_session));
    send_to_channel(usrnum);
}

/* 7:4A57 */
void cmd_repair(void)
{
    int i;
    if (strncmp(current_session->province->owner, usaptr->userid, 30))
        prfmsg(BUILNOTU);
    else if (current_session->tank->speed > 0 || current_session->tank->new_speed > 0)
        prfmsg(REPNOPE);
    else if (current_session->combat_timer > 0)
        prfmsg(REPNONO);
    else if ((current_session->province
                             ->buildings[current_session->tank->zone_row * 30 + current_session->tank->zone_col] &
                     2) ||
             (current_session->province
                             ->buildings[current_session->tank->zone_row * 30 + current_session->tank->zone_col] &
                     1)) {
        for (i = 0; i < 10; ++i)
            if (current_session->tank->systems[i].flags & 2)
                current_session->tank->systems[i].flags &= ~2;
        current_session->tank->flags |= 1;
        prfmsg(REPBEGN);
    }
    else
        prfmsg(DISMNOT);
    send_to_channel(usrnum);
}

/* 7:4BEC */
void cmd_load(void)
{
    int type;
    int slot;
    if (margc != 3 || isalpha((unsigned char)margv[2][0]))
        prfmsg(HELPLOAD);
    else if (!(current_session->tank->flags & 1))
        prfmsg(ADDNOPE);
    else {
        slot = atoi(margv[2]) - 1;
        if (slot < 0 || slot >= 10)
            prfmsg(BANKRNG, 10);
        else if ((type = current_session->tank->weapons[slot].type) < 0 ||
                 !(current_session->tank->weapons[slot].flags & 1))
            prfmsg(BANKEMTY);
        else if (!(weapon_types[type].flags & 16))
            prfmsg(LOADNOTN);
        else if (!(current_session->account->flags & 1))
            prfmsg(LOADLOSS);
        else {
            dfaSetBlk(province_db);
            province_key[0] = current_session->tank->prov_row;
            province_key[1] = current_session->tank->prov_col;
            if (!dfaAcqEQ(current_session->province, province_key, 0))
                prf("ntf\r");
            else if (current_session->province->nukes <= 0)
                prfmsg(LOADNONK);
            else {
                ++current_session->tank->weapons[slot].ammo;
                --current_session->province->nukes;
                dfaUpdate(current_session->province);
                prfmsg(LOADNUKE);
            }
        }
    }
    send_to_channel(usrnum);
}

/* 7:4DF4 */
void cmd_list(void)
{
    if (margc != 2)
        prfmsg(HELPLIST);
    else {
        switch (tolower((unsigned char)margv[1][0])) {
        case 'w':
            prfmsg(WPNLIST);
            break;
        case 'd':
            prfmsg(DEFSYS);
            break;
        case 'h':
            prfmsg(HULL);
            break;
        case 'a':
            prfmsg(ARMOR);
            break;
        case 'c':
            prfmsg(CHASSIS);
            break;
        case 'f':
            prfmsg(FIRECNTL);
            break;
        default:
            prfmsg(HELPLIST);
            break;
        }
    }
    send_to_channel(usrnum);
}

/* 7:4E95 */
void cmd_add(void)
{
    int type;
    int slot;
    if (margc != 3 || isalpha((unsigned char)margv[2][0]))
        prfmsg(HELPADD);
    else if (!(current_session->tank->flags & 1))
        prfmsg(ADDNOPE);
    else if (current_session->account->debt >= default_debt)
        prfmsg(BANKUOWE, format_number(default_debt));
    else {
        type = atoi(margv[2]) - 1;
        switch (tolower((unsigned char)margv[1][0])) {
        case 'w':
            if (can_buy_weapon(type)) {
                for (slot = 0; slot < 10; ++slot)
                    if (!(current_session->tank->weapons[slot].flags & 1))
                        break;
                current_session->account->cash -= weapon_types[type].price;
                install_weapon(type, slot);
            }
            break;
        case 'd':
            if (can_buy_system(type)) {
                current_session->account->cash -= system_types[type].price;
                install_system(type);
            }
            break;
        case 'h':
            if (can_buy_hull(type)) {
                current_session->account->cash -= hull_types[type].price;
                install_hull(type);
            }
            break;
        case 'a':
            prfmsg(ARMOR);
            if (can_buy_armor(type)) {
                current_session->account->cash -= armor_types[type].price;
                install_armor(type);
            }
            break;
        case 'c':
            prfmsg(CHASSIS);
            if (can_buy_chassis(type)) {
                current_session->account->cash -= chassis_types[type].price;
                install_chassis(type);
            }
            break;
        case 'f':
            prfmsg(FIRECNTL);
            if (can_buy_fire_control(type)) {
                current_session->account->cash -= fire_control_types[type].price;
                install_fire_control(type);
            }
            break;
        default:
            prfmsg(HELPADD);
        }
    }
    send_to_channel(usrnum);
}

/* 7:51B1 */
void cmd_drop(void)
{
    int slot;
    if (margc != 2 || isalpha((unsigned char)margv[1][0]))
        prfmsg(HELPDROP);
    else if (!(current_session->tank->flags & 1)) {
        prfmsg(ADDNOPE);
    }
    else {
        slot = atoi(margv[1]) - 1;
        if (slot < 0 || slot >= 10)
            prfmsg(BANKRNG, 10);
        else if (current_session->tank->weapons[slot].flags & 1) {
            current_session->tank->weapons[slot].flags &= ~1;
            prfmsg(DROPPED, slot + 1);
        }
        else
            prfmsg(NOTDROP, slot + 1);
    }
    send_to_channel(usrnum);
}

/* 7:529D */
void cmd_build(void)
{
    dfaSetBlk(province_db);
    province_key[0] = current_session->tank->prov_row;
    province_key[1] = current_session->tank->prov_col;
    if (!dfaAcqEQ(current_session->province, province_key, 0))
        prfmsg(MAPERROR);
    else if (margc != 2)
        prfmsg(HELPBUIL);
    else if (in_neutral_zone(current_session))
        prfmsg(BLDNOTNZ);
    else if (sameas(margv[1], "CAPITAL")) {
        if (current_session->province->owner[0] == 0 ||
                !strncmp(current_session->province->owner, usaptr->userid, 30)) {
            if (!count_buildings(1)) {
                if (current_session->province
                                ->buildings[current_session->tank->zone_row * 30 + current_session->tank->zone_col] &
                        2) {
                    prfmsg(BUILALR1);
                }
                else if (current_session->account->cash >= capital_cost || !(current_session->account->flags & 2)) {
                    current_session->province
                            ->buildings[current_session->tank->zone_row * 30 + current_session->tank->zone_col] |= 1;
                    stzcpy(current_session->province->owner, usaptr->userid, 30);
                    dfaUpdate(current_session->province);
                    if (!(current_session->account->flags & 2)) {
                        prfmsg(BUILDCAP, "0 - your first Capital is Free");
                        current_session->account->flags |= 2;
                    }
                    else {
                        prfmsg(BUILDCAP, format_number(capital_cost));
                        current_session->account->cash -= capital_cost;
                    }
                }
                else
                    prfmsg(BLDNOTEN, format_number(capital_cost));
            }
            else
                prfmsg(BUILALR2);
        }
        else
            prfmsg(BUILNOTU);
    }
    else if (sameas(margv[1], "FACTORY")) {
        if (!strcmp(current_session->province->owner, usaptr->userid)) {
            if (count_buildings(2) < max_factories) {
                if ((current_session->province->buildings[current_session->tank->zone_row * 30 +
                                                          current_session->tank->zone_col] &
                            2) ||
                        (current_session->province->buildings[current_session->tank->zone_row * 30 +
                                                              current_session->tank->zone_col] &
                                1))
                    prfmsg(BUILALR1);
                else if (current_session->account->cash > factory_cost) {
                    current_session->province
                            ->buildings[current_session->tank->zone_row * 30 + current_session->tank->zone_col] |= 2;
                    dfaUpdate(current_session->province);
                    prfmsg(BUILDFAC, format_number(factory_cost));
                    current_session->account->cash -= factory_cost;
                }
                else
                    prfmsg(BLDNOTEN, format_number(factory_cost));
            }
            else
                prfmsg(BUILDMAX, max_factories);
        }
        else
            prfmsg(BUILNOTU);
    }
    else
        prfmsg(HELPBUIL);
    send_to_channel(usrnum);
}

/* 7:57C0 */
void cmd_remove(void)
{
    dfaSetBlk(province_db);
    province_key[0] = current_session->tank->prov_row;
    province_key[1] = current_session->tank->prov_col;
    if (!dfaAcqEQ(current_session->province, province_key, 0))
        prfmsg(MAPERROR);
    else if (strncmp(current_session->province->owner, usaptr->userid, 30))
        prfmsg(BUILNOTU);
    else if (current_session->province
                     ->buildings[current_session->tank->zone_row * 30 + current_session->tank->zone_col] &
             1) {
        current_session->province
                ->buildings[current_session->tank->zone_row * 30 + current_session->tank->zone_col] &= ~1;
        memset(current_session->province->owner, 0, 30);
        dfaUpdate(current_session->province);
        prfmsg(DISMCAP);
    }
    else if (current_session->province
                     ->buildings[current_session->tank->zone_row * 30 + current_session->tank->zone_col] &
             2) {
        current_session->province
                ->buildings[current_session->tank->zone_row * 30 + current_session->tank->zone_col] &= ~2;
        dfaUpdate(current_session->province);
        prfmsg(DISMFAC);
    }
    else
        prfmsg(DISMNOT);
    send_to_channel(usrnum);
}

/* 7:5A10 */
void cmd_set(void)
{
    int value;
    long amount;
    dfaSetBlk(province_db);
    province_key[0] = current_session->tank->prov_row;
    province_key[1] = current_session->tank->prov_col;
    do {
        if (!dfaAcqEQ(current_session->province, province_key, 0))
            prfmsg(MAPERROR);
        else if (margc != 3 || !isdigit((unsigned char)margv[2][0]))
            prfmsg(HELPSET);
        else if (strncmp(current_session->province->owner, usaptr->userid, 30))
            prfmsg(BUILNOTU);
        else {
            if (sameto(margv[1], "TROOPMAX")) {
                amount = atol(margv[2]);
                if (amount < 0) {
                    prfmsg(HELPSET);
                    break;
                }
            }
            else {
                value = atoi(margv[2]);
                if (value < 0 || value > 100) {
                    prfmsg(INVNUM, 100);
                    break;
                }
            }
            if (sameto(margv[1], "FARMING")) {
                if (current_session->province->refining_labor + current_session->province->mining_labor + value >
                        100) {
                    prfmsg(INVPCT1);
                    break;
                }
                else {
                    current_session->province->farming_labor = value;
                }
            }
            else if (sameto(margv[1], "REFINING")) {
                if (current_session->province->farming_labor + current_session->province->mining_labor + value >
                        100) {
                    prfmsg(INVPCT1);
                    break;
                }
                else {
                    current_session->province->refining_labor = value;
                }
            }
            else if (sameto(margv[1], "MINE")) {
                if (current_session->province->farming_labor + current_session->province->refining_labor + value >
                        100) {
                    prfmsg(INVPCT1);
                    break;
                }
                else {
                    current_session->province->mining_labor = value;
                }
            }
            else if (sameto(margv[1], "POPULATION")) {
                current_session->province->growth_rate = value;
            }
            else if (sameto(margv[1], "TAX")) {
                current_session->province->tax_rate = value;
            }
            else if (sameto(margv[1], "LEVY")) {
                current_session->province->levy_rate = value;
            }
            else if (sameto(margv[1], "TROOPMAX")) {
                current_session->province->max_troops = amount;
            }
            else if (sameto(margv[1], "GUARD")) {
                current_session->province->guard_percent = value;
            }
            else if (sameto(margv[1], "FORMATION")) {
                if (value == 1) {
                    current_session->province->orders |= 1;
                }
                else if (value == 2) {
                    current_session->province->orders &= ~1;
                }
                else {
                    prfmsg(INVNUM, 2);
                    break;
                }
            }
            else if (sameto(margv[1], "ATTACK")) {
                if (value == 1) {
                    current_session->province->orders &= ~2;
                }
                else if (value == 2) {
                    current_session->province->orders |= 2;
                }
                else {
                    prfmsg(INVNUM, 2);
                    break;
                }
            }
            else {
                prfmsg(HELPSET);
                break;
            }
            dfaUpdate(current_session->province);
            prfmsg(SETDONE);
        }
    } while (0);
    send_to_channel(usrnum);
}

/* 7:5EE3 */
void cmd_ecm(void)
{
    if (!(current_session->tank->systems[3].flags & 1)) {
        prfmsg(SYSNOTIN);
        send_to_channel(usrnum);
    }
    else if (current_session->tank->systems[3].flags & 4) {
        prfmsg(SYSDESTD);
        send_to_channel(usrnum);
    }
    else if (current_session->tank->systems[3].damage > 0) {
        prfmsg(SYSDAMGD);
        send_to_channel(usrnum);
    }
    else {
        if (current_session->tank->systems[3].flags & 2) {
            current_session->tank->systems[3].flags &= ~2;
            prfmsg(SYSOFF, system_types[3].name);
            send_to_channel(usrnum);
            prfmsg(ECMOFF);
            send_to_others_in_province(current_session->tank->prov_row, current_session->tank->prov_col);
        }
        else {
            current_session->tank->systems[3].flags |= 2;
            prfmsg(SYSON, system_types[3].name);
            if (current_session->tank->systems[4].flags & 2) {
                current_session->tank->systems[4].flags &= ~2;
                prfmsg(HOLOGONE);
            }
            send_to_channel(usrnum);
            prfmsg(ECMON);
            send_to_others_in_province(current_session->tank->prov_row, current_session->tank->prov_col);
        }
    }
}

/* 7:608A */
void cmd_antimissile(void)
{
    if (!(current_session->tank->systems[2].flags & 1)) {
        prfmsg(SYSNOTIN);
        send_to_channel(usrnum);
        return;
    }
    if (current_session->tank->systems[2].flags & 4) {
        prfmsg(SYSDESTD);
        send_to_channel(usrnum);
        return;
    }
    if (current_session->tank->systems[2].damage > 0) {
        prfmsg(SYSDAMGD);
        send_to_channel(usrnum);
        return;
    }
    if (current_session->tank->systems[2].value >= 30) {
        prfmsg(AMS2HOT);
        send_to_channel(usrnum);
        return;
    }
    if (current_session->tank->systems[2].flags & 2) {
        current_session->tank->systems[2].flags &= ~2;
        prfmsg(SYSOFF, system_types[2].name);
    }
    else {
        current_session->tank->systems[2].flags |= 2;
        prfmsg(SYSON, system_types[2].name);
    }
    send_to_channel(usrnum);
}

/* 7:6189 */
void cmd_hologram(void)
{
    if (!(current_session->tank->systems[4].flags & 1)) {
        prfmsg(SYSNOTIN);
        send_to_channel(usrnum);
        return;
    }
    if (current_session->tank->systems[4].flags & 4) {
        prfmsg(SYSDESTD);
        send_to_channel(usrnum);
        return;
    }
    if (current_session->tank->systems[4].flags & 8) {
        prfmsg(SYSCHARG);
        send_to_channel(usrnum);
        return;
    }
    if (current_session->tank->systems[4].damage > 0) {
        prfmsg(SYSDAMGD);
        send_to_channel(usrnum);
        return;
    }
    if (current_session->tank->systems[4].flags & 2) {
        current_session->tank->systems[4].flags &= ~2;
        prfmsg(SYSOFF, system_types[4].name);
    }
    else {
        if (current_session->tank->systems[3].flags & 2) {
            prfmsg(HOLOGONE);
            send_to_channel(usrnum);
            return;
        }
        current_session->tank->systems[4].flags |= 2;
        current_session->tank->systems[4].value = rand() % 361;
        prfmsg(SYSON, system_types[4].name);
    }
    send_to_channel(usrnum);
}

/* 7:62C5 */
void cmd_shield(void)
{
    if (!(current_session->tank->systems[0].flags & 1)) {
        prfmsg(SYSNOTIN);
        send_to_channel(usrnum);
        return;
    }
    if (current_session->tank->systems[0].flags & 4) {
        prfmsg(SYSDESTD);
        send_to_channel(usrnum);
        return;
    }
    if (current_session->tank->systems[0].damage > 0) {
        prfmsg(SYSDAMGD);
        send_to_channel(usrnum);
        return;
    }
    if (current_session->tank->systems[0].flags & 2) {
        current_session->tank->systems[0].flags &= ~2;
        prfmsg(SYSOFF, system_types[0].name);
    }
    else {
        current_session->tank->systems[0].flags |= 2;
        prfmsg(SYSON, system_types[0].name);
    }
    send_to_channel(usrnum);
}

/* 7:63A8 */
void cmd_screen(void)
{
    if (!(current_session->tank->systems[1].flags & 1)) {
        prfmsg(SYSNOTIN);
        send_to_channel(usrnum);
        return;
    }
    if (current_session->tank->systems[1].flags & 4) {
        prfmsg(SYSDESTD);
        send_to_channel(usrnum);
        return;
    }
    if (current_session->tank->systems[1].damage > 0) {
        prfmsg(SYSDAMGD);
        send_to_channel(usrnum);
        return;
    }
    if (current_session->tank->systems[1].flags & 2) {
        current_session->tank->systems[1].flags &= ~2;
        prfmsg(SYSOFF, system_types[1].name);
    }
    else {
        current_session->tank->systems[1].flags |= 2;
        prfmsg(SYSON, system_types[1].name);
    }
    send_to_channel(usrnum);
}

/* 7:648B */
void cmd_debug(void)
{
    int i;
    if (!(usrptr->flags & 0x40L)) {
        prf("say wha\r");
    }
    else if (margc == 1) {
        prf("debug parms:\r m=mechs\r a=afv\r p=player\r");
    }
    else if (tolower((unsigned char)margv[1][0]) == 'm') {
        for (i = nterms; i < nterms + mechanoid_count; ++i) {
            prf("%d) %s trgtype=%d target=%d whohitu=%d currhits=%d\r", i, sessions[i].tank->name,
                    sessions[i].target_type, sessions[i].target, sessions[i].last_attacker, sessions[i].tank->damage);
        }
    }
    else if (tolower((unsigned char)margv[1][0]) == 'a') {
        debug_tank();
    }
    else if (tolower((unsigned char)margv[1][0]) == 'p') {
        prf("PLAYER RECORD:\r");
        prf("  userid: %s\r", current_session->account);
        prf("  nation: %s\r", current_session->account->nation);
        prf("  score:  %s\r", l2as(current_session->account->score));
        prf("  rscore: %s\r", l2as(current_session->account->ruler_score));
        prf("  cscore: %s\r", l2as(current_session->account->combat_score));
        prf("  cash:   %s\r", l2as(current_session->account->cash));
        prf("  kills:  %d\r", current_session->account->kills);
        prf("  totpop: %d\r", current_session->account->population);
        prf("  flags = %d\r", current_session->account->flags);
        prf("  highafvid = %d\r", current_session->account->last_tank_id);
    }
    else
        return;
    send_to_channel(usrnum);
}

/* 7:6768 */
void debug_tank(void)
{
    int i;
    prf("AFV RECORD\r");
    prf("     id   = %d\r", current_session->tank->id);
    prf("     name = %s\r", current_session->tank->name);
    prf("     type = %d\r", current_session->tank->model);
    prf("     hull = %d\r", current_session->tank->hull);
    prf("     chassis = %d\r", current_session->tank->chassis);
    prf("     firectl = %d\r", current_session->tank->fire_control);
    prf("     armor = %d\r", current_session->tank->armor);
    prf("     heading   = %d  heading2b = %d\r", current_session->tank->heading, current_session->tank->new_heading);
    prf("     speed     = %d  speed2b   = %d\r", current_session->tank->speed, current_session->tank->new_speed);
    prf("     topspd: %d\r", current_session->tank->top_speed);
    prf("     maxhits: %d\r", current_session->tank->max_damage);
    prf("     curhits: %d\r", current_session->tank->damage);
    prf("     prow = %d  pcol = %d\r", current_session->tank->prov_row, current_session->tank->prov_col);
    prf("     hrow = %d  hcol = %d\r", current_session->tank->zone_row, current_session->tank->zone_col);
    prf("     weapon banks    flags  wpnidx  damage  rof  loadtmr   ammo\r");
    for (i = 0; i < 10; ++i) {
        prf("       Bank %d:        %d      %d      %d         %d     %d        %d\r", i,
                current_session->tank->weapons[i].flags, current_session->tank->weapons[i].type,
                current_session->tank->weapons[i].damage, current_session->tank->weapons[i].reload_time,
                current_session->tank->weapons[i].load_timer, current_session->tank->weapons[i].ammo);
    }
    prf("defsys ");
    for (i = 0; i < 10; ++i) {
        prf(" %d: tmr=%d ctr=%d  ", i, current_session->tank->systems[i].timer,
                current_session->tank->systems[i].counter);
    }
    prf("\r");
    prf(" absafv_x = %d,  abafvs_y = %d\r", current_session->tank->prov_col * 30 + current_session->tank->zone_col,
            map_size * 15 - (current_session->tank->prov_row * 15 + current_session->tank->zone_row));
    prf("\r");
    prf("  whohitu = %d\r", current_session->last_attacker);
    prf("  homing\r");
    for (i = 0; i < 10; ++i) {
        prf("    %d) wpnidx=%d  whofired=%d  dist2imp=%d\r", i, current_session->incoming[i].weapon,
                current_session->incoming[i].attacker, current_session->incoming[i].distance);
    }
    prf("  guided\r");
    for (i = 0; i < 10; ++i) {
        prf("    %d) wpnidx=%d  dist2imp=%d\r", i, current_session->outgoing[i].weapon,
                current_session->outgoing[i].distance);
    }
}

/* 7:6BEA */
void select_province_db(void)
{
    dfaSetBlk(province_db);
}

/* 7:6C0D */
void cmd_sysop_set(void)
{
    int value;
    long amount;
    dfaSetBlk(province_db);
    province_key[0] = current_session->tank->prov_row;
    province_key[1] = current_session->tank->prov_col;
    do {
        if (!dfaAcqEQ(current_session->province, province_key, 0)) {
            prfmsg(MAPERROR);
            break;
        }
        if (sameas(margv[1], "PEOPLE")) {
            if (margc != 3 || !isdigit((unsigned char)margv[2][0])) {
                prfmsg(HELPSET);
                break;
            }
            amount = atol(margv[2]);
            current_session->province->population = amount;
            dfaUpdate(current_session->province);
        }
        if (sameas(margv[1], "AGG")) {
            if (margc != 3 || !isdigit((unsigned char)margv[2][0])) {
                prfmsg(HELPSET);
                break;
            }
            value = atoi(margv[2]);
            current_session->province->aggression = value;
            dfaUpdate(current_session->province);
        }
        if (sameas(margv[1], "score")) {
            if (margc != 3 || !isdigit((unsigned char)margv[2][0])) {
                prfmsg(HELPSET);
                break;
            }
            amount = atol(margv[2]);
            current_session->account->score = amount;
        }
        if (sameas(margv[1], "super")) {
            if (margc != 2) {
                prfmsg(HELPSET);
                break;
            }
            current_session->account->flags |= 1;
        }
        prfmsg(SETDONE);
    } while (0);
    send_to_channel(usrnum);
}
