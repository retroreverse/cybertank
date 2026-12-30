#include "gcomm.h"
#include "majorbbs.h"
#include "infctmsg.h"
#include "cybtank.h"

char number_texts[4][15] = {0};
int number_text_index = 0;
int load_key[2] = {0};

/* 5:0000 */
int has_prefix(char *prefix, char *text)
{
    return !strnicmp(prefix, text, strlen(prefix));
}

/* 5:0038 */
void send_to_all(void)
{
    int i;
    for (i = 0; i < nterms; ++i)
        if (sessions[i].flags & 1)
            outprf(i);
    clrprf();
}

/* 5:008A */
void send_to_others(void)
{
    int i;
    for (i = 0; i < nterms; ++i)
        if (i != usrnum && (sessions[i].flags & 1))
            outprf(i);
    clrprf();
}

/* 5:00EA */
void send_to_channel(int channel)
{
    if (channel >= 0 && channel < nterms && (sessions[channel].flags & 1))
        outprf(channel);
    clrprf();
}

/* 5:0133 */
void send_to_user(char *name)
{
    int i;
    for (i = 0; i < nterms; ++i) {
        if ((sessions[i].flags & 1) && sameas(sessions[i].account->userid, name))
            outprf(i);
    }
    clrprf();
}

/* 5:01B1 */
void send_to_province(int x, int y)
{
    int i;
    Session *user;
    for (i = 0, user = sessions; i < nterms; ++i, ++user) {
        if ((sessions[i].flags & 1) && sessions[i].tank->prov_row == x && sessions[i].tank->prov_col == y)
            outprf(i);
    }
    clrprf();
}

/* 5:0252 */
void send_to_others_in_province(int x, int y)
{
    int i;
    Session *user;
    for (i = 0, user = sessions; i < nterms; ++i, ++user) {
        if (i != usrnum && (sessions[i].flags & 1) && sessions[i].tank->prov_row == x &&
                sessions[i].tank->prov_col == y)
            outprf(i);
    }
    clrprf();
}

/* 5:0310 */
int find_online_user(char *name)
{
    int count = 0, found;
    for (othusn = 0; othusn < nterms; ++othusn) {
        othusp = usroff(othusn);
        othuap = uacoff(othusn);
        if (othusp->usrcls >= 4 && othusn != usrnum && (sessions[othusn].flags & 1) && sameto(name, othuap->userid)) {
            found = othusn;
            ++count;
            if (sameas(name, othuap->userid))
                break;
        }
    }
    if (count == 1) {
        othusn = found;
        othusp = usroff(othusn);
        othuap = uacoff(othusn);
    }
    return count;
}

/* 5:0480 */
char *format_number(long value)
{
    char *text, *src, *dst;
    int length, groups, i;
    number_text_index = (number_text_index + 1) & 3;
    text = l2as(value);
    src = text;
    dst = number_texts[number_text_index];
    length = strlen(text);
    if (*text == '-') {
        *dst++ = *src++;
        --length;
    }
    groups = (length - 1) / 3;
    length = (length + 2) % 3 + 1;
    while (length--)
        *dst++ = *src++;
    while (groups--) {
        *dst++ = ',';
        for (i = 0; i < 3; ++i)
            *dst++ = *src++;
    }
    *dst = 0;
    return number_texts[number_text_index];
}

/* 5:056D */
int find_session_by_letter(char *letter)
{
    register int i;
    for (i = 0; i < nterms + mechanoid_count; ++i) {
        if ((sessions[i].flags & 1) && sessions[i].letter == *letter) {
            othusn = i;
            other_session = &sessions[othusn];
            return othusn;
        }
    }
    other_session = 0;
    return othusn = -1;
}

/* 5:0630 */
int count_hunters(int team)
{
    int count = 0, i;
    for (i = nterms; i < nterms + mechanoid_count; ++i) {
        if (sessions[i].target_type == 2 && sessions[i].target == team)
            ++count;
    }
    return count;
}

/* 5:0698 */
int tank_distance(Tank *a, Tank *b)
{
    int result;
    result = zone_distance(a->prov_col * 30 + a->zone_col, map_size * 15 - (a->prov_row * 15 + a->zone_row),
            b->prov_col * 30 + b->zone_col, map_size * 15 - (b->prov_row * 15 + b->zone_row));
    return result;
}

/* 5:071D */
int zone_distance(int x1, int y1, int x2, int y2)
{
    return sqrt(pow(x2 - x1, 2.0) + pow(y2 - y1, 2.0));
}

/* 5:07A7 */
int tank_bearing(Tank *a, Tank *b)
{
    int result;
    result = zone_bearing(a->prov_col * 30 + a->zone_col, map_size * 15 - (a->prov_row * 15 + a->zone_row),
            b->prov_col * 30 + b->zone_col, map_size * 15 - (b->prov_row * 15 + b->zone_row));
    return result;
}

/* 5:082C */
int zone_bearing(int x1, int y1, int x2, int y2)
{
    int dx = x2 - x1, dy = y2 - y1;
    int result;
    double distance, ratio, angle;
    distance = sqrt(pow(dx, 2.0) + pow(dy, 2.0));
    if (distance == 0)
        return 0;
    ratio = dx / distance;
    angle = asin(ratio) * 180.0 / 3.14159263;
    if (dx >= 0 && dy >= 0)
        angle = angle;
    else if (dx >= 0 && dy < 0)
        angle = 180.0 - angle;
    else if (dx < 0 && dy >= 0)
        angle = angle;
    else if (dx < 0 && dy < 0)
        angle = -(180.0 + angle);
    result = angle;
    return result;
}

/* 5:0979 */
char *heading_name(int heading)
{
    char *name;
    switch (heading) {
    case 0:
        name = "N";
        break;
    case 45:
        name = "NE";
        break;
    case 90:
        name = "E";
        break;
    case 135:
        name = "SE";
        break;
    case 180:
        name = "S";
        break;
    case 225:
        name = "SW";
        break;
    case 270:
        name = "W";
        break;
    case 315:
        name = "NW";
        break;
    default:
        name = "?";
        break;
    }
    return name;
}

/* 5:0A27 */
int nearest_heading(int angle)
{
    if (angle >= 0) {
        if (angle < 22)
            return 0;
        else if (angle < 67)
            return 45;
        else if (angle < 112)
            return 90;
        else if (angle < 157)
            return 135;
        else
            return 180;
    }
    else {
        if (angle > -22)
            return 0;
        if (angle > -68)
            return 315;
        if (angle > -112)
            return 270;
        if (angle > -158)
            return 225;
    }
    return 180;
}

/* 5:0A84 */
int count_buildings(int mask)
{
    int count = 0, row, column;
    for (row = 0; row < 15; row++)
        for (column = 0; column < 30; column++)
            if (mask & current_session->province->buildings[row * 30 + column])
                count++;
    return count;
}

/* 5:0ACD */
short terrain_cover(Session *actor)
{
    short terrain, result;
    terrain = actor->province->terrain[actor->tank->zone_row * 30 + actor->tank->zone_col];
    result = terrain_types[terrain].cover;
    return result;
}

/* 5:0B1F */
short in_neutral_zone(Session *actor)
{
    if (neutral_zone_enabled && actor->tank->prov_row == neutral_zone_row &&
            actor->tank->prov_col == neutral_zone_col)
        return 1;
    return 0;
}

/* 5:0B6C */
void damage_tank(Session *actor, int damage, int attacker)
{
    if (actor->channel > nterms && attacker >= 0 && attacker < nterms) {
        actor->target = attacker;
        actor->target_type = 2;
    }
    if (actor->tank->systems[0].flags & 2) {
        if (damage <= shield_absorption) {
            prfmsg(SHIALL);
            goto flush;
        }
        prfmsg(SHISOME);
        send_to_channel(actor->channel);
        damage -= shield_absorption;
    }
    if (actor->tank->systems[1].flags & 2) {
        if (damage <= screen_absorption) {
            prfmsg(SCRALL);
            goto flush;
        }
        prfmsg(SCRSOME);
        send_to_channel(actor->channel);
        damage -= screen_absorption;
    }
    actor->tank->damage = actor->tank->damage + damage;
    if (actor->channel != attacker)
        actor->last_attacker = attacker;
    if (actor->tank->damage > actor->tank->max_damage)
        destroy_tank(actor);
    else if (rand() % 101 <= damage) {
        damage_component(actor, damage);
    flush:
        send_to_channel(actor->channel);
    }
}

/* 5:0CCA */
void damage_component(Session *actor, int damage)
{
    int slot;
    int roll = rand() % 101;
    if (roll < 30) {
        slot = rand() % 10;
        if (actor->tank->weapons[slot].flags & 1) {
            actor->tank->weapons[slot].damage += damage;
            if (actor->tank->weapons[slot].damage > 30) {
                actor->tank->weapons[slot].flags = 4;
                prfmsg(DCRDEST, weapon_types[actor->tank->weapons[slot].type].name);
            }
            else {
                prfmsg(DCRDAMG, weapon_types[actor->tank->weapons[slot].type].name);
                actor->tank->weapons[slot].flags &= ~2;
            }
        }
        else
            prfmsg(DCRMINOR);
    }
    else if (roll < 60) {
        slot = rand() % 10;
        if (actor->tank->systems[slot].flags & 1) {
            actor->tank->systems[slot].damage += damage;
            if (actor->tank->systems[slot].damage > 30) {
                actor->tank->systems[slot].flags = 4;
                prfmsg(DCRDEST, system_types[actor->tank->systems[slot].type].name);
            }
            else {
                prfmsg(DCRDAMG, system_types[actor->tank->systems[slot].type].name);
                actor->tank->systems[slot].flags &= ~2;
            }
        }
        else
            prfmsg(DCRMINOR);
    }
    else if (roll < 80) {
        prfmsg(DCRDAMG, chassis_types[actor->tank->chassis].name);
        actor->tank->chassis_damage = damage;
        actor->tank->speed = 0;
        actor->tank->new_speed = 0;
        actor->tank->heading = actor->tank->new_heading;
    }
    else if (roll < 90) {
        prfmsg(DCRDAMG, fire_control_types[actor->tank->fire_control].name);
        actor->tank->fire_control_damage = damage;
        actor->target_type = 1;
    }
    else
        prfmsg(DCRMINOR);
}

/* 5:0F7C */
void destroy_tank(Session *actor)
{
    int killer, victim;
    Session *attacker;
    long cash, points;
    victim = actor->channel;
    killer = actor->last_attacker;
    if (killer >= 0 && killer <= nterms + mechanoid_count && (sessions[killer].flags & 1)) {
        attacker = &sessions[killer];
        attacker->tank->kills++;
        attacker->account->kills++;
        if (victim >= nterms)
            points = tank_models[actor->tank->model].kill_score;
        else
            points = tank_models[actor->tank->model].kill_score + actor->account->score * 0.05;
        attacker->account->score += points;
        attacker->account->combat_score += points;
        if (victim >= nterms)
            cash = rand() % tank_models[actor->tank->model].price + tank_models[actor->tank->model].price / 2L + 1L;
        else {
            cash = actor->account->cash * 0.01;
            actor->account->cash -= cash;
            if (actor->account->cash < 0)
                actor->account->cash = 0;
        }
        attacker->account->cash += cash;
        if (nterms > victim && nterms > killer)
            fprintf(daily_log, "  %s %s %s in combat.\n", attacker->tank,
                    victory_text(attacker->tank->damage, attacker->tank->max_damage), actor->tank);
        prfmsg(WHODUNIT, attacker->tank->name, victory_text(attacker->tank->damage, attacker->tank->max_damage),
                actor->tank->name);
        send_to_all();
        prfmsg(SALVAGE, actor->tank->name, l2as(points), l2as(cash));
        send_to_channel(killer);
    }
    else {
        if (killer == -99) {
            /* Shared province-name scratch buffer. */
            if (actor->province->name[0] == 0)
                sprintf(scratch_text, "province %d-%d", actor->province->row, actor->province->col);
            else
                sprintf(scratch_text, "%s", actor->province->name);
            if (actor->province->buildings[actor->tank->zone_row * 30 + actor->tank->zone_col] & 1)
                fprintf(daily_log, "  Imperial Guard of %s repulsed an invasion by %s.\n", scratch_text,
                        actor->account->nation[0] == 0 ? actor->account->userid : actor->account->nation);
            else
                fprintf(daily_log, "  Provincial Army of %s defeated raiding forces of %s.\n", scratch_text,
                        actor->account->nation[0] == 0 ? actor->account->userid : actor->account->nation);
        }
        prfmsg(WHODIED, actor->tank->name);
        send_to_all();
    }
    if (actor->channel >= nterms)
        create_mechanoid(actor->channel);
    else {
        dfaSetBlk(tank_db);
        if (dfaAcqEQ(NULL, actor->tank, 1))
            dfaDelete();
        sessions[victim].flags &= ~1;
        usroff(victim)->substt = 1;
        btupmt(victim, 0);
        prfmsg(SHRTMENU);
        outprf(victim);
    }
}

/* 5:149B */
char *victory_text(int strength, int resistance)
{
    char *description;
    int percent = (double)strength / (double)resistance * 100.0;
    if (percent < 5)
        description = "effortlessly defeated";
    else if (percent < 20)
        description = "easily defeated";
    else if (percent < 40)
        description = "handily defeated";
    else if (percent < 60)
        description = "defeated";
    else if (percent < 80)
        description = "narrowly defeated";
    else if (percent < 95)
        description = "barely defeated";
    else if (percent < 100)
        description = "easily defeated";
    else
        description = "miraculously defeated";
    return description;
}

/* 5:153C */
int load_province(int x, int y)
{
    int found;
    dfaSetBlk(province_db);
    load_key[0] = x;
    load_key[1] = y;
    found = dfaAcqEQ(current_session->province, load_key, 0);
    if (!found) {
        prf("db_getprv error. inform sysop\r");
        outprf(usrnum);
    }
    return found;
}
