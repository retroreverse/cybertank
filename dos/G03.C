#include "gcomm.h"
#include "majorbbs.h"
#include "infctmsg.h"
#include "cybtank.h"

WeaponType weapon_types[16] = {{"LB Autocannon", fire_direct, impact_not_a_missile, 500, 2, 0, 0, 0, 1, 1, 5000},
        {"LB-X Autocannon", fire_direct, impact_not_a_missile, 500, 4, 0, 0, 0, 1, 1, 15000},
        {"Gauss Rifle", fire_direct, impact_not_a_missile, 300, 8, 2, 0, 0, 1, 8, 25000},
        {"Laser", fire_direct, impact_not_a_missile, 700, 15, 3, 0, 0, 2, 3, 10000},
        {"Gatling laser", fire_direct, impact_not_a_missile, 300, 8, 1, 0, 0, 2, 5, 25000},
        {"Pulse Laser", fire_direct, impact_not_a_missile, 200, 20, 5, 0, 0, 2, 15, 55000L},
        {"Fusion Gun", fire_direct, impact_not_a_missile, 10, 6, 5, 0, 0, 4, 20, 75000L},
        {"Mauler", fire_direct, impact_not_a_missile, 5, 3, 20, 0, 0, 8, 50, 95000L},
        {"LRM", launch_missile, missile_impact, 300, 25, 5, 5, 5, 1, 15, 5000},
        {"Swarm LRM", launch_missile, missile_impact, 500, 30, 0, 2, 1, 1, 3, 10000},
        {"Streak LRM", launch_missile, missile_impact, 200, 30, 5, 15, 3, 1, 10, 10000},
        {"FASCAM LRM", launch_missile, missile_impact, 100, 20, 20, 7, 8, 1, 15, 15000},
        {"Inferno LRM", launch_missile, missile_impact, 200, 30, 5, 5, 10, 8, 20, 95000L},
        {"LRM (HARM)", launch_antiradar, missile_impact, 300, 25, 5, 5, 5, 1, 20, 10000},
        {"Streak LRM (HARM)", launch_antiradar, missile_impact, 200, 30, 5, 15, 3, 1, 10, 20000},
        {"Nuclear Warhead", launch_missile, nuclear_impact, 0, 60, 20, 1, 50, 20, 250, 1000000L}};
int weapon_type_count = 16;
int fire_bank = 0;
int fire_type = 0;
int fire_distance = 0;
int fire_bearing = 0;
int attack_key[2] = {0};

/* 3:0000 */
void impact_not_a_missile(void)
{
    catastro("SOMETHING CRAZY");
}

/* 3:0018 */
void cmd_fire(void)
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

/* 3:0098 */
void fire_weapon(int slot)
{
    fire_bank = slot;
    if (fire_bank < 0 || fire_bank >= 10) {
        prfmsg(BANKRNG, 10);
        send_to_channel(usrnum);
        return;
    }
    if ((fire_type = current_session->tank->weapons[fire_bank].type) < 0) {
        prfmsg(BANKEMTY);
        send_to_channel(usrnum);
        return;
    }
    if (!(current_session->tank->weapons[fire_bank].flags & 1)) {
        prfmsg(BANKEMTY);
        send_to_channel(usrnum);
        return;
    }
    if (current_session->tank->weapons[fire_bank].load_timer > 0) {
        if (weapon_types[fire_type].flags & 1)
            prfmsg(BANKRELO);
        else
            prfmsg(BANKRECH);
        send_to_channel(usrnum);
        return;
    }
    if (current_session->target_type == 1) {
        prfmsg(NOTARGET);
        send_to_channel(usrnum);
        return;
    }
    if (current_session->tank->systems[3].flags & 2) {
        prfmsg(TARGECMU);
        send_to_channel(usrnum);
        return;
    }
    if (current_session->tank->systems[0].flags & 2) {
        current_session->tank->systems[0].flags &= ~2;
        prfmsg(SYSOFF, system_types[0].name);
        send_to_channel(usrnum);
    }
    if (rand() % 101 > fire_control_types[current_session->tank->fire_control].reliability) {
        --current_session->tank->weapons[fire_bank].ammo;
        prfmsg(MISFIRE);
        send_to_channel(usrnum);
        return;
    }
    if (current_session->target_type == 2) {
        if (find_target() == -1) {
            prfmsg(NOTHERE);
            send_to_channel(usrnum);
            return;
        }
        if (other_session->tank->systems[3].flags & 2) {
            prfmsg(TARGECMO, other_session->tank->name);
            send_to_channel(usrnum);
            return;
        }
        if (in_neutral_zone(current_session)) {
            prfmsg(YOUINNZ);
            send_to_channel(usrnum);
            return;
        }
        if (in_neutral_zone(other_session) && othusn < nterms) {
            prfmsg(HESINNZ);
            send_to_channel(usrnum);
            return;
        }
        fire_distance = tank_distance(current_session->tank, other_session->tank);
        if (fire_control_types[current_session->tank->fire_control].target_range < fire_distance) {
            prfmsg(TARGEOSR);
            send_to_channel(usrnum);
            return;
        }
        if (weapon_types[fire_type].range < fire_distance) {
            prfmsg(TARGEOWR);
            send_to_channel(usrnum);
            return;
        }
    }
    if (current_session->tank->weapons[fire_bank].ammo <= 0) {
        if (weapon_types[fire_type].flags & 2)
            prfmsg(NOMORLIF);
        else
            prfmsg(NOAMMO);
        send_to_channel(usrnum);
        return;
    }
    --current_session->tank->weapons[fire_bank].ammo;
    if (current_session->target_type == 2 && current_session->target >= nterms &&
            current_session->target < nterms + mechanoid_count) {
        other_session->target = usrnum;
        other_session->target_type = 2;
    }
    current_session->tank->weapons[fire_bank].load_timer = current_session->tank->weapons[fire_bank].reload_time;
    if (current_session->target_type == 4)
        attack_troops();
    else if (current_session->target_type == 5)
        attack_resources();
    else
        weapon_types[fire_type].fire();
}

/* 3:0484 */
int find_target(void)
{
    int target = current_session->target;
    if (current_session->target_type == 2 && target >= 0 && target < nterms + mechanoid_count &&
            (sessions[target].flags & 1) && !(sessions[target].tank->flags & 1)) {
        other_session = &sessions[target];
        return othusn = target;
    }
    other_session = NULL;
    return othusn = -1;
}

/* 3:055A */
void fire_direct(void)
{
    int i;
    Session *target;
    if (current_session->target_type == 2) {
        if (armor_types[other_session->tank->armor].immunity & weapon_types[fire_type].flags) {
            prfmsg(HESIMUN, weapon_types[fire_type].name, other_session->tank->name);
            send_to_channel(usrnum);
            prfmsg(YOURIMUN, current_session->tank->name, weapon_types[fire_type].name);
            send_to_channel(othusn);
        }
        else if (fire_control_types[current_session->tank->fire_control].accuracy + terrain_cover(other_session) >=
                 rand() % 101) {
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
            if (i != usrnum && (sessions[i].flags & 1) && !in_neutral_zone(target)) {
                fire_distance = tank_distance(current_session->tank, target->tank);
                fire_bearing = tank_bearing(current_session->tank, target->tank);
                if (fire_control_types[current_session->tank->fire_control].target_range >= fire_distance &&
                        weapon_types[fire_type].range >= fire_distance && current_session->target == fire_bearing) {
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
        }
    }
    else if (current_session->target_type == 6) {
        prfmsg(NOBAL4Z);
        send_to_channel(usrnum);
    }
}

/* 3:0A4A */
void launch_missile(void)
{
    int i;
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
                prfmsg(LAUNCH2, weapon_types[fire_type].name, current_session->tank->name);
                send_to_channel(othusn);
                return;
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
                        map_size * 15 - (current_session->aim_prov_row * 15 + current_session->aim_zone_row),
                        current_session->tank->prov_col * 30 + current_session->tank->zone_col,
                        map_size * 15 - (current_session->tank->prov_row * 15 + current_session->tank->zone_row));
                prfmsg(LAUNCH1, weapon_types[fire_type].name);
                send_to_channel(usrnum);
                if (weapon_types[fire_type].flags & 16) {
                    prfmsg(LAUNCH3, weapon_types[fire_type].name, current_session->tank->name);
                    send_to_others();
                    return;
                }
                prfmsg(LAUNCH2, weapon_types[fire_type].name, current_session->tank->name);
                send_to_channel(othusn);
                return;
            }
        prfmsg(TOOMUC2);
        send_to_channel(usrnum);
    }
}

/* 3:0DD0 */
void missile_impact(int item, int owner, int sx, int sy, int row, int column)
{
    int distance, channel, x, y;
    Session *p;
    x = sy * 30 + column;
    y = map_size * 15 - (sx * 15 + row);
    for (channel = 0, p = sessions; channel < nterms + mechanoid_count; ++channel, ++p) {
        if (p->flags & 1) {
            distance = zone_distance(x, y, p->tank->prov_col * 30 + p->tank->zone_col,
                    map_size * 15 - (p->tank->prov_row * 15 + p->tank->zone_row));
            if (weapon_types[item].blast_radius >= distance) {
                prfmsg(MISLIMP2, weapon_types[item].name, weapon_types[item].damage, p->tank->name);
                send_to_channel(owner);
                if (distance == 0)
                    prfmsg(MISLIMP3, weapon_types[item].name, sessions[owner].tank->name, weapon_types[item].damage);
                else
                    prfmsg(MISLIMP4, weapon_types[item].damage, weapon_types[item].name);
                send_to_channel(channel);
                damage_tank(p, weapon_types[item].damage, owner);
            }
            clrprf();
        }
    }
}

/* 3:0F8D */
void nuclear_impact(int item, int owner, int sx, int sy, int row, int column)
{
    int distance, channel, x, y;
    Session *p;
    x = sy * 30 + column;
    y = map_size * 15 - (sx * 15 + row);
    prfmsg(NUKEIMP, sx, sy);
    send_to_all();
    for (channel = 0, p = sessions; channel < nterms + mechanoid_count; ++channel, ++p) {
        if (p->flags & 1) {
            distance = zone_distance(x, y, p->tank->prov_col * 30 + p->tank->zone_col,
                    map_size * 15 - (p->tank->prov_row * 15 + p->tank->zone_row));
            if (weapon_types[item].blast_radius >= distance) {
                prfmsg(MISLIMP2, weapon_types[item].name, weapon_types[item].damage, p->tank->name);
                send_to_channel(owner);
                if (distance == 0)
                    prfmsg(MISLIMP3, weapon_types[item].name, sessions[owner].tank->name, weapon_types[item].damage);
                else
                    prfmsg(MISLIMP4, weapon_types[item].damage, weapon_types[item].name);
                send_to_channel(channel);
                damage_tank(p, weapon_types[item].damage, owner);
            }
            clrprf();
        }
    }
    devastate_zone(sx, sy, row, column);
}

/* 3:1174 */
void devastate_zone(int sx, int sy, int row, int column)
{
    Province sector;
    dfaSetBlk(province_db);
    sector.row = sx;
    sector.col = sy;
    if (dfaAcqEQ(&sector, &sector, 0)) {
        sector.terrain[(row) * 30 + (column)] = 1;
        if (column - 1 >= 0)
            sector.terrain[row * 30 + column - 1] = 1;
        if (column + 1 < 30)
            sector.terrain[row * 30 + column + 1] = 1;
        if (row - 1 >= 0) {
            sector.terrain[row * 30 + column - 30] = 1;
            if (column - 1 >= 0)
                sector.terrain[row * 30 + column - 31] = 1;
            if (column + 1 < 30)
                sector.terrain[row * 30 + column - 29] = 1;
        }
        if (row + 1 < 15) {
            sector.terrain[row * 30 + column + 30] = 1;
            if (column - 1 >= 0)
                sector.terrain[row * 30 + column + 29] = 1;
            if (column + 1 < 30)
                sector.terrain[row * 30 + column + 31] = 1;
        }
        dfaUpdate(&sector);
        fprintf(daily_log, "  Nuclear blast reported in province %d-%d, %s\n", sx, sy, sector.name);
    }
}

/* 3:12E1 */
void launch_antiradar(void)
{
    int slot, channel;
    Session *p;
    slot = 0;
    for (channel = 0, p = sessions; channel < nterms + mechanoid_count; ++channel, ++p) {
        if ((p->tank->systems[3].flags & 2) && channel != usrnum &&
                tank_distance(current_session->tank, p->tank) <= weapon_types[fire_type].range) {
            slot = 1;
            break;
        }
    }
    if (!slot)
        prfmsg(HARMLOST);
    else {
        for (slot = 0; slot < 10; ++slot) {
            if (p->incoming[slot].weapon == 0) {
                p->incoming[slot].weapon = fire_type;
                p->incoming[slot].attacker = usrnum;
                p->incoming[slot].distance = tank_distance(current_session->tank, p->tank);
                prfmsg(LAUNCH1, weapon_types[fire_type].name);
                send_to_channel(usrnum);
                prfmsg(LAUNCH2, weapon_types[fire_type].name, current_session->tank->name);
                send_to_channel(channel);
                return;
            }
        }
        prfmsg(TOOMUCH);
    }
    send_to_channel(usrnum);
}

/* 3:149A */
void attack_troops(void)
{
    long damage;
    dfaSetBlk(province_db);
    attack_key[0] = current_session->tank->prov_row;
    attack_key[1] = current_session->tank->prov_col;
    dfaAcqEQ(current_session->province, attack_key, 0);
    if (current_session->province->buildings[current_session->tank->zone_row * 30 + current_session->tank->zone_col] &
            1) {
        damage = (rand() % weapon_types[fire_type].damage + 1) * 10;
        if (current_session->province->army_troops > 0L) {
            prfmsg(ATKKILLD, l2as(damage));
            current_session->province->army_troops -= damage;
            if (current_session->province->army_troops <= 0L)
                current_session->province->army_troops = 0L;
            current_session->province->troops =
                    current_session->province->army_troops + current_session->province->guard_troops;
            send_to_channel(usrnum);
            dfaUpdate(current_session->province);
        }
        else {
            prfmsg(ATKKILLD, l2as(damage));
            send_to_channel(usrnum);
            current_session->province->guard_troops -= damage;
            if (current_session->province->guard_troops <= 0L)
                current_session->province->guard_troops = 0L;
            current_session->province->troops =
                    current_session->province->army_troops + current_session->province->guard_troops;
            if (current_session->province->guard_troops <= 0L) {
                current_session->province->guard_troops = 0L;
                current_session->flags &= ~16;
                current_session->flags &= ~32;
                current_session->target_type = 1;
                current_session->province
                        ->buildings[current_session->tank->zone_row * 30 + current_session->tank->zone_col] &= ~1;
                prfmsg(ATKWON2);
                send_to_channel(usrnum);
                if (current_session->province->name[0] == 0)
                    sprintf(scratch_text, "%d-%d", current_session->province->row, current_session->province->col);
                else
                    sprintf(scratch_text, "%s", current_session->province->name);
                fprintf(daily_log, "  Province %s was captured by %s.\n", scratch_text,
                        current_session->account->nation[0] == 0 ? current_session->account->userid
                                                                 : current_session->account->nation);
                prfmsg(ATKLOST2, current_session->province->name, current_session->tank->prov_row,
                        current_session->tank->prov_col);
                send_to_user(current_session->province->owner);
                memset(current_session->province->owner, 0, 30);
            }
            dfaUpdate(current_session->province);
        }
    }
    else if (current_session->province
                     ->buildings[current_session->tank->zone_row * 30 + current_session->tank->zone_col] &
             2) {
        damage = (rand() % weapon_types[fire_type].damage + 1) * 10;
        current_session->province->army_troops -= damage;
        if (current_session->province->army_troops <= 0L)
            current_session->province->army_troops = 0L;
        current_session->province->troops =
                current_session->province->army_troops + current_session->province->guard_troops;
        prfmsg(ATKKILLD, l2as(damage));
        send_to_channel(usrnum);
        if (current_session->province->army_troops <= 0L) {
            current_session->province->army_troops = 0L;
            current_session->flags &= ~16;
            current_session->flags &= ~32;
            current_session->target_type = 1;
            current_session->province
                    ->buildings[current_session->tank->zone_row * 30 + current_session->tank->zone_col] &= ~2;
            prfmsg(ATKWON1);
            send_to_channel(usrnum);
            if (current_session->province->name[0] == 0)
                sprintf(scratch_text, "%d-%d", current_session->province->row, current_session->province->col);
            else
                sprintf(scratch_text, "%s", current_session->province->name);
            fprintf(daily_log, "  A factory in province %s was destroyed by %s.\n", scratch_text,
                    current_session->account->nation[0] == 0 ? current_session->account->userid
                                                             : current_session->account->nation);
            prfmsg(ATKLOST1, current_session->tank->prov_row, current_session->tank->prov_col);
            send_to_user(current_session->province->owner);
            dfaUpdate(current_session->province);
            return;
        }
        dfaUpdate(current_session->province);
    }
    else {
        prfmsg(ATKNTNOW);
        send_to_channel(usrnum);
    }
}

/* 3:1CDD */
void attack_resources(void)
{
    int chance, kind;
    dfaSetBlk(province_db);
    attack_key[0] = current_session->tank->prov_row;
    attack_key[1] = current_session->tank->prov_col;
    dfaAcqEQ(current_session->province, attack_key, 0);
    if ((current_session->province
                        ->buildings[current_session->tank->zone_row * 30 + current_session->tank->zone_col] &
                1) ||
            (current_session->province
                            ->buildings[current_session->tank->zone_row * 30 + current_session->tank->zone_col] &
                    2)) {
        chance = weapon_types[fire_type].damage;
        if (rand() % 100 + 1 < chance) {
            kind = rand() % 3 + 1;
            if (kind == 1) {
                if (current_session->province->grain > 0) {
                    --current_session->province->grain;
                    prfmsg(ATKRKIL1, "grain");
                }
                else
                    prfmsg(ATKRKIL2, "grain");
            }
            else if (kind == 2) {
                if (current_session->province->oil > 0) {
                    --current_session->province->oil;
                    prfmsg(ATKRKIL1, "oil");
                }
                else
                    prfmsg(ATKRKIL2, "oil");
            }
            else {
                if (current_session->province->minerals > 0) {
                    --current_session->province->minerals;
                    prfmsg(ATKRKIL1, "minerals");
                }
                else
                    prfmsg(ATKRKIL2, "minerals");
            }
            dfaUpdate(current_session->province);
        }
        else
            prfmsg(ATKRMIS);
    }
    else
        prfmsg(ATKNTNOW);
    send_to_channel(usrnum);
}
