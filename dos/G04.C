#include "gcomm.h"
#include "majorbbs.h"
#include "infctmsg.h"
#include "cybtank.h"

HullType hull_types[6] = {{"light", 2, 4, 0, 0, 60, 1, 10000}, {"light medium", 2, 5, 0, 0, 75, 1, 15000},
        {"heavy medium", 3, 10, 1, 0, 80, 1, 25000}, {"heavy", 4, 10, 1, 0, 100, 1, 50000L},
        {"very heavy", 5, 10, 3, 0, 150, 1, 100000L}, {"super heavy", 5, 10, 3, 0, 250, 2, 150000L}};
ChassisType chassis_types[5] = {{"wheels", 2, 2, 5000}, {"tracks", 3, 2, 10000}, {"legs", 4, 1, 25000},
        {"air cushion", 5, 4, 75000L}, {"anti-gravity", 6, 5, 1000000L}};
ArmorType armor_types[7] = {{"standard", 2, 0, 0}, {"biphase carbide", 2, 0, 10000},
        {"advanced armor sloping", 2, 0, 15000}, {"reactive", 2, 1, 55000L}, {"reflec", 5, 2, 75000L},
        {"ferro-fibrous", 2, 8, 55000L}, {"endo-steel", 7, 4, 95000L}};
FireControlType fire_control_types[5] = {{"Mark I", 50, 15, 30, 75, 0}, {"Mark II", 70, 30, 60, 80, 15000},
        {"Mark III", 90, 60, 120, 90, 30000}, {"Artemis V", 95, 100, 300, 90, 100000L},
        {"HAL 2000", 100, 1000, 1000, 100, 1000000L}};
SystemType system_types[5] = {{"SHI", "Shield", 0, 0, 0, 10000}, {"SCR", "Screen", 0, 0, 0, 50000L},
        {"AMS", "Anti-missile system", 0, 500, 0, 75000L}, {"ECM", "Electronic Counter Measures", 0, 0, 0, 45000L},
        {"HOLO", "Hologram Generator", 25, 10, 0, 95000L}};
TankModel tank_models[14] = {{"Explorer", 1, 2, 0, 1, {3, -1, -1, -1, -1, -1, -1, -1, -1, -1},
                                     {0, 3, -1, -1, -1, -1, -1, -1, -1, -1}, 0, 0, 75},
        {"Stealth Cruiser", 0, 3, 0, 0, {0, 1, -1, -1, -1, -1, -1, -1, -1, -1},
                {0, 3, -1, -1, -1, -1, -1, -1, -1, -1}, 150000L, 0, 50},
        {"Transport", 4, 0, 0, 2, {0, -1, -1, -1, -1, -1, -1, -1, -1, -1}, {0, 3, -1, -1, -1, -1, -1, -1, -1, -1},
                185000L, 0, 10},
        {"Heavy Transport", 5, 1, 1, 2, {0, 4, -1, -1, -1, -1, -1, -1, -1, -1}, {0, 3, 2, -1, -1, -1, -1, -1, -1, -1},
                350000L, 0, 25},
        {"Dueler", 1, 3, 2, 2, {4, 10, 2, -1, -1, -1, -1, -1, -1, -1}, {1, 3, 2, -1, -1, -1, -1, -1, -1, -1}, 310000L,
                0, 100},
        {"Omni-Mech", 3, 2, 2, 3, {1, 2, 3, 8, 14, 9, -1, -1, -1, -1}, {1, 3, 2, -1, -1, -1, -1, -1, -1, -1}, 455000L,
                0, 250},
        {"Cybertank", 4, 1, 3, 5, {2, 5, 6, 4, 12, 9, -1, -1, -1, -1}, {1, 3, 2, -1, -1, -1, -1, -1, -1, -1}, 785000L,
                0, 500},
        {"Ogre", 5, 1, 4, 6, {2, 5, 6, 7, 14, 12, 9, 10, -1, -1}, {1, 3, 2, -1, -1, -1, -1, -1, -1, -1}, 1850000L, 0,
                1000},
        {"SEEKER", 3, 0, 2, 1, {1, 2, 3, 8, -1, -1, -1, -1, -1, -1}, {1, 2, -1, -1, -1, -1, -1, -1, -1, -1}, 10000,
                35, 50},
        {"HUNTER KILLER", 3, 1, 2, 2, {1, 2, 4, 8, 9, -1, -1, -1, -1, -1}, {1, 2, -1, -1, -1, -1, -1, -1, -1, -1},
                20000, 75, 100},
        {"TERMINATOR", 4, 2, 3, 3, {2, 5, 5, 6, 12, 14, -1, -1, -1, -1}, {1, 2, -1, -1, -1, -1, -1, -1, -1, -1},
                40000L, 80, 200},
        {"BRAIN", 4, 3, 4, 4, {2, 5, 5, 7, 6, 12, 14, 8, -1, -1}, {1, 2, 3, -1, -1, -1, -1, -1, -1, -1}, 150000L, 83,
                500},
        {"DESTROYER", 4, 3, 4, 4, {7, 7, 7, 7, 7, 7, 7, 7, 7, 7}, {1, 2, 3, -1, -1, -1, -1, -1, -1, -1}, 150000L, 84,
                500},
        {"OVERLORD", 5, 4, 4, 6, {2, 10, 7, 6, 14, 5, 5, 12, 12, 14}, {1, 2, 3, -1, -1, -1, -1, -1, -1, -1}, 1000000L,
                101, 1000}};

/* 4:0000 */
void shop_input(void)
{
    if (margc == 0 && usrptr->substt != WPNLIST) {
        prfmsg(usrptr->substt);
        if (usrptr->substt == AFVNAME) {
        }
        else {
            shop_prompt();
        }
    }
    else {
        switch (usrptr->substt) {
        case STKORCUS:
            shop_start();
            break;
        case AFVSTOCK:
            shop_model();
            break;
        case HULL:
            shop_hull();
            break;
        case ARMOR:
            shop_armor();
            break;
        case CHASSIS:
            shop_chassis();
            break;
        case WPNLIST:
            shop_weapon();
            break;
        case DEFSYS:
            shop_system();
            break;
        case FIRECNTL:
            shop_fire_control();
            break;
        case AFVNAME:
            shop_tank_name();
            break;
        default:
            prf("INFCT substate error\n");
            usrptr->substt = 0;
            break;
        }
    }
    outprf(usrnum);
}

/* 4:0116 */
void shop_start(void)
{
    int slot;
    switch (toupper((unsigned char)*margv[0])) {
    case '1':
        memset(current_session->tank, 0, 350);
        for (slot = 0; slot < 10; ++slot)
            current_session->tank->weapons[slot].flags = 0;
        prfmsg(usrptr->substt = AFVSTOCK);
        break;
    case '2':
        if (current_session->account->debt >= default_debt)
            prfmsg(BANKUOWE, format_number(default_debt));
        else {
            memset(current_session->tank, 0, 350);
            current_session->tank->model = -1;
            for (slot = 0; slot < 10; ++slot)
                current_session->tank->weapons[slot].flags = 0;
            prfmsg(CUSTBLD);
            prfmsg(usrptr->substt = HULL);
        }
        break;
    default:
        prfmsg(STKORCUS);
    }
    shop_prompt();
}

/* 4:0271 */
void shop_model(void)
{
    int item, slot;
    if (margc == 1 && sameas(margv[0], "?")) {
        shop_message(usrptr->substt, -1);
        return;
    }
    if (margc == 2 && sameas(margv[0], "HELP")) {
        if (isalpha((unsigned char)*margv[1]) || (item = (int)atol(margv[1])) > 8 || item <= 0)
            shop_message(INVNUM, 8);
        else
            shop_message(AFVSTOCK + item, -1);
        return;
    }
    item = -1;
    if (isalpha((unsigned char)*margv[0]) || (item = (int)atol(margv[0])) > 8 || item <= 0) {
        if ((usrptr->flags & 64L) && item <= 14 && item > 8) {
            prf("eeeewwwwwwwwww! Aren't we sneaky!\r");
            outprf(usrnum);
        }
        else {
            shop_message(INVNUM, 8);
            return;
        }
    }
    --item;
    if (tank_models[item].price > current_session->account->cash) {
        shop_message(NOTENUF, -1);
        return;
    }
    if (current_session->account->debt >= default_debt && tank_models[item].price > 0L) {
        prfmsg(BANKUOWE, format_number(default_debt));
        shop_prompt();
        return;
    }
    current_session->account->cash -= tank_models[item].price;
    current_session->tank->model = item;
    install_hull(tank_models[item].hull);
    install_armor(tank_models[item].armor);
    install_chassis(tank_models[item].chassis);
    install_fire_control(tank_models[item].fire_control);
    for (slot = 0; slot < 10; ++slot)
        if (tank_models[item].weapons[slot] > -1)
            install_weapon(tank_models[item].weapons[slot], slot);
    for (slot = 0; slot < 10; ++slot)
        if (tank_models[item].systems[slot] > -1)
            install_system(tank_models[item].systems[slot]);
    clrprf();
    prfmsg(usrptr->substt = AFVNAME);
}

/* 4:057C */
void shop_hull(void)
{
    int item;
    if (sameas(margv[0], "HELP") || sameas(margv[0], "?"))
        shop_message(HELPHULL, -1);
    else if (isalpha((unsigned char)*margv[0]))
        shop_message(INVNUM, 6);
    else {
        item = (int)atol(margv[0]) - 1;
        if (can_buy_hull(item)) {
            current_session->account->cash -= hull_types[item].price;
            install_hull(item);
            prfmsg(usrptr->substt = ARMOR);
        }
        shop_prompt();
    }
}

/* 4:0672 */
int can_buy_hull(int item)
{
    if (item >= 6 || item < 0) {
        prfmsg(INVNUM, 6);
        return 0;
    }
    if (hull_types[item].price > current_session->account->cash) {
        prfmsg(NOTENUF);
        return 0;
    }
    return 1;
}

/* 4:06D7 */
void install_hull(int item)
{
    if (item >= 6)
        catastro("CYBERTANK. Install hull index %d too big", item);
    current_session->tank->hull = item;
    current_session->tank->max_damage = hull_types[item].max_damage;
    current_session->tank->damage = 0;
}

/* 4:0744 */
void shop_armor(void)
{
    int item;
    if (sameas(margv[0], "HELP") || sameas(margv[0], "?"))
        shop_message(HELPARMR, -1);
    else if (isalpha((unsigned char)*margv[0]))
        shop_message(INVNUM, 7);
    else {
        item = (int)atol(margv[0]) - 1;
        if (can_buy_armor(item)) {
            current_session->account->cash -= armor_types[item].price;
            install_armor(item);
            prfmsg(usrptr->substt = CHASSIS);
        }
        shop_prompt();
    }
}

/* 4:083A */
int can_buy_armor(int item)
{
    if (item >= 7 || item < 0) {
        prfmsg(INVNUM, 7);
        return 0;
    }
    if (armor_types[item].price > current_session->account->cash) {
        prfmsg(NOTENUF);
        return 0;
    }
    return 1;
}

/* 4:089F */
void install_armor(int item)
{
    if (item >= 7)
        catastro("CYBERTANK. Install armor index %d too big", item);
    current_session->tank->armor = item;
    current_session->tank->max_damage = current_session->tank->max_damage + armor_types[item].damage_bonus;
}

/* 4:090A */
void shop_chassis(void)
{
    int item;
    if (sameas(margv[0], "HELP") || sameas(margv[0], "?"))
        shop_message(HELPCHAS, -1);
    else if (isalpha((unsigned char)*margv[0]))
        shop_message(INVNUM, 5);
    else {
        item = (int)atol(margv[0]) - 1;
        if (can_buy_chassis(item)) {
            current_session->account->cash -= chassis_types[item].price;
            install_chassis(item);
            prfmsg(usrptr->substt = WPNLIST);
            show_weapon_banks();
        }
        shop_prompt();
    }
}

/* 4:0A05 */
int can_buy_chassis(int item)
{
    if (item >= 5 || item < 0) {
        prfmsg(INVNUM, 5);
        return 0;
    }
    if (chassis_types[item].price > current_session->account->cash) {
        prfmsg(NOTENUF);
        return 0;
    }
    if (hull_types[current_session->tank->hull].min_chassis > item) {
        prfmsg(CHASREQ, chassis_types[hull_types[current_session->tank->hull].min_chassis].name,
                hull_types[current_session->tank->hull].name);
        return 0;
    }
    return 1;
}

/* 4:0AD7 */
void install_chassis(int item)
{
    if (item >= 5)
        catastro("CYBERTANK. Install chassis index %d too big", item);
    current_session->tank->chassis = item;
    current_session->tank->top_speed = chassis_types[item].top_speed;
    current_session->tank->terrain_limit = chassis_types[item].terrain_limit;
}

/* 4:0B4D */
void shop_weapon(void)
{
    int item, slot;
    if (margc == 0) {
        prfmsg(usrptr->substt);
        show_weapon_banks();
    }
    else if (sameas(margv[0], "HELP") || sameas(margv[0], "?")) {
        shop_message(HELPWPNS, -1);
        return;
    }
    else if (toupper((unsigned char)*margv[0]) == 'D')
        prfmsg(usrptr->substt = DEFSYS);
    else if (isalpha((unsigned char)*margv[0])) {
        shop_message(INVNUM, weapon_type_count);
        return;
    }
    else {
        item = (int)atol(margv[0]) - 1;
        if (can_buy_weapon(item)) {
            for (slot = 0; slot < 10; ++slot)
                if (!(current_session->tank->weapons[slot].flags & 1))
                    break;
            current_session->account->cash -= weapon_types[item].price;
            install_weapon(item, slot);
            show_weapon_banks();
        }
    }
    shop_prompt();
}

/* 4:0CC3 */
int can_buy_weapon(int item)
{
    int slot;
    if (item >= weapon_type_count || item < 0) {
        prfmsg(INVNUM, weapon_type_count);
        return 0;
    }
    if (weapon_types[item].price > current_session->account->cash) {
        prfmsg(NOTENUF);
        return 0;
    }
    for (slot = 0; slot < 10; ++slot)
        if (!(current_session->tank->weapons[slot].flags & 1))
            break;
    if (slot >= 10 || slot >= hull_types[current_session->tank->hull].weapon_banks) {
        prfmsg(BANKSFUL);
        return 0;
    }
    return 1;
}

/* 4:0D91 */
void install_weapon(register int item, int slot)
{
    if (item >= weapon_type_count)
        catastro("MEGAWAR. Install weapon index %d too big", item);
    current_session->tank->weapons[slot].flags |= 1;
    current_session->tank->weapons[slot].type = item;
    current_session->tank->weapons[slot].reload_time = weapon_types[item].reload_time;
    current_session->tank->weapons[slot].ammo = weapon_types[item].max_ammo;
    current_session->tank->weapons[slot].damage = 0;
    current_session->tank->weapons[slot].load_timer = 0;
    prfmsg(BANKINST, weapon_types[item].name, slot + 1);
}

/* 4:0E8F */
void show_weapon_banks(void)
{
    int slot;
    prfmsg(BANKSARE);
    for (slot = 0; slot < hull_types[current_session->tank->hull].weapon_banks; ++slot) {
        if (current_session->tank->weapons[slot].flags & 1)
            prf("(%2d) ", current_session->tank->weapons[slot].type + 1);
        else
            prf("(empty) ");
    }
    prf("\r");
}

/* 4:0F32 */
void shop_system(void)
{
    int item;
    if (sameas(margv[0], "HELP") || sameas(margv[0], "?"))
        shop_message(HELPDEFS, -1);
    else if (toupper((unsigned char)*margv[0]) == 'D') {
        prfmsg(usrptr->substt = FIRECNTL);
        shop_prompt();
    }
    else if (toupper((unsigned char)*margv[0]) == 'V') {
        int count = 0;
        for (item = 0; item < 10; ++item)
            if (current_session->tank->systems[item].flags & 1) {
                prf("  %4s : %s\r", system_types[item].code, system_types[item].name);
                ++count;
            }
        if (!count)
            prfmsg(DEFNONE);
        shop_prompt();
    }
    else if (isalpha((unsigned char)*margv[0]))
        shop_message(INVNUM, 5);
    else {
        item = (int)atol(margv[0]) - 1;
        if (can_buy_system(item)) {
            current_session->account->cash -= system_types[item].price;
            install_system(item);
        }
        shop_prompt();
    }
}

/* 4:10CE */
int can_buy_system(int weapon)
{
    if (weapon >= 5 || weapon < 0) {
        prfmsg(INVNUM, 5);
        return 0;
    }
    if (system_types[weapon].price > current_session->account->cash) {
        prfmsg(NOTENUF);
        return 0;
    }
    if (current_session->tank->systems[weapon].flags & 1) {
        prfmsg(DEFALRDY);
        return 0;
    }
    return 1;
}

/* 4:115D */
void install_system(int weapon)
{
    if (weapon >= 5)
        catastro("CYBERTANK. Install defsys index %d too big", weapon);
    current_session->tank->systems[weapon].flags = 1;
    current_session->tank->systems[weapon].type = weapon;
    current_session->tank->systems[weapon].timer = system_types[weapon].timer;
    current_session->tank->systems[weapon].counter = system_types[weapon].counter;
    current_session->tank->systems[weapon].damage = 0;
    prf("\r%s installed.\r\r", system_types[weapon].name);
}

/* 4:1227 */
void shop_fire_control(void)
{
    int armor;
    if (sameas(margv[0], "HELP") || sameas(margv[0], "?"))
        shop_message(HELPFCTL, -1);
    else if (isalpha((unsigned char)*margv[0]))
        shop_message(INVNUM, 5);
    else {
        armor = atol(margv[0]) - 1;
        if (can_buy_fire_control(armor)) {
            current_session->account->cash -= fire_control_types[armor].price;
            install_fire_control(armor);
            prfmsg(usrptr->substt = AFVNAME);
        }
        else
            shop_prompt();
    }
}

/* 4:131F */
int can_buy_fire_control(int armor)
{
    if (armor >= 5 || armor < 0) {
        prfmsg(INVNUM, 5);
        return 0;
    }
    if (fire_control_types[armor].price > current_session->account->cash) {
        prfmsg(NOTENUF);
        return 0;
    }
    return 1;
}

/* 4:1384 */
void install_fire_control(int armor)
{
    if (armor >= 5)
        catastro("CYBERTANK. Install firecontrol index %d too big", armor);
    current_session->tank->fire_control = armor;
}

/* 4:13BF */
void shop_tank_name(void)
{
    rstrin();
    strncpy(current_session->tank->name, margv[0], 29);
    save_new_tank();
    prfmsg(THANKYOU);
    usrptr->substt = 1;
    prfmsg(SHRTMENU);
}

/* 4:1427 */
void save_new_tank(void)
{
    dfaSetBlk(tank_db);
    stzcpy(current_session->tank->userid, usaptr->userid, 30);
    current_session->tank->flags = 0;
    ++current_session->account->last_tank_id;
    current_session->tank->id = current_session->account->last_tank_id;
    current_session->tank->prov_row = current_session->tank->prov_col = -1;
    current_session->tank->zone_row = current_session->tank->zone_col = -1;
    dfaInsert(current_session->tank);
    dfaSetBlk(account_db);
    dfaGetEQ(NULL, usaptr->userid, 0);
    dfaUpdate(current_session->account);
}

/* 4:1587 */
void create_mechanoid(int channel)
{
    int i, chassis;
    int chance;
    Session *saved;
    saved = current_session;
    current_session = sessions + channel;
    current_session->channel = channel;
    if (channel >= nterms)
        current_session->letter = channel - nterms + 'a';
    else
        current_session->letter = channel + 'A';
    current_session->flags = 0;
    current_session->flags |= 1;
    current_session->target = 0;
    current_session->target_type = 1;
    current_session->last_attacker = -1;
    current_session->self_destruct = 0;
    for (i = 0; i < 10; ++i) {
        current_session->incoming[i].weapon = 0;
        current_session->incoming[i].attacker = 0;
        current_session->incoming[i].distance = 0;
    }
    stzcpy(current_session->account->userid, "MECHANOID", 30);
    current_session->account->cash = starting_cash;
    current_session->account->score = 0L;
    current_session->account->kills = 0;
    current_session->account->flags = 0;
    current_session->province->row = current_session->tank->prov_row = rand() % map_size;
    current_session->province->col = current_session->tank->prov_col = rand() % map_size;
    current_session->tank->zone_row = rand() % 15;
    current_session->tank->zone_col = rand() % 30;
    stzcpy(current_session->tank->userid, "MECHANOID", 30);
    current_session->tank->flags = 0;
    current_session->tank->heading = 90;
    current_session->tank->new_heading = 90;
    current_session->tank->kills = 0;
    current_session->tank->speed = 1;
    current_session->tank->new_speed = 1;
    chance = rand() % 101;
    for (i = 8; i < 14; ++i)
        if (chance <= tank_models[i].spawn_chance)
            break;
    if (i >= 14)
        i = 8;
    chassis = current_session->tank->model = i;
    memset(current_session->tank->name, 0, 29);
    strncpy(current_session->tank->name, tank_models[chassis].name, 29);
    strcat(current_session->tank->name, " (");
    current_session->tank->name[strlen(current_session->tank->name)] = current_session->letter;
    strcat(current_session->tank->name, ")");
    install_hull(tank_models[chassis].hull);
    install_armor(tank_models[chassis].armor);
    install_chassis(tank_models[chassis].chassis);
    install_fire_control(tank_models[chassis].fire_control);
    for (i = 0; i < 10; ++i)
        if (tank_models[chassis].weapons[i] > -1)
            install_weapon(tank_models[chassis].weapons[i], i);
    for (i = 0; i < 10; ++i)
        if (tank_models[chassis].systems[i] > -1)
            install_system(tank_models[chassis].systems[i]);
    current_session->tank->terrain_limit = 9;
    current_session = saved;
}

/* 4:1AB2 */
void shop_message(int message, int value)
{
    if (message == -1)
        prfmsg(message);
    else
        prfmsg(message, value);
    shop_prompt();
}

/* 4:1AE4 */
void shop_prompt(void)
{
    if (usrptr->substt >= HULL && usrptr->substt <= FIRECNTL)
        prfmsg(usrptr->substt + 1);
    prfmsg(CUSTPMT, format_number(current_session->account->cash));
}
