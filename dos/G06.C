#include "gcomm.h"
#include "majorbbs.h"
#include "infctmsg.h"
#include "cybtank.h"

int mechanoid_headings[8] = {0, 45, 90, 135, 180, 225, 270, 315};
int ground_fire_count = 0;

/* 6:0000 */
void movement_tick(void)
{
    int i;
    setmbk(infct_messages);
    current_session = sessions;
    for (usrnum = 0; usrnum < nterms + mechanoid_count; current_session++, usrnum++) {
        if (current_session->flags & 1) {
            if (current_session->tank->heading != current_session->tank->new_heading)
                turn_tank();
            if (current_session->tank->speed != current_session->tank->new_speed)
                change_speed();
            for (i = 0; i < current_session->tank->speed; i++)
                move_tank();
            clrprf();
        }
    }
    rtkick(10, movement_tick);
}

/* 6:0137 */
void turn_tank(void)
{
    current_session->tank->heading = current_session->tank->new_heading;
    prfmsg(HEADSET, heading_name(current_session->tank->heading));
    send_to_channel(usrnum);
}

/* 6:019E */
void change_speed(void)
{
    if (current_session->tank->new_speed > current_session->tank->speed)
        current_session->tank->speed++;
    else
        current_session->tank->speed--;
}

/* 6:01F3 */
void move_tank(void)
{
    int row, column, x, y, changed, terrain;
    row = current_session->tank->zone_row;
    column = current_session->tank->zone_col;
    x = current_session->tank->prov_row;
    y = current_session->tank->prov_col;
    switch (current_session->tank->heading) {
    case 0:
        row--;
        break;
    case 45:
        row--;
        column++;
        break;
    case 90:
        column++;
        break;
    case 135:
        column++;
        row++;
        break;
    case 180:
        row++;
        break;
    case 225:
        row++;
        column--;
        break;
    case 270:
        column--;
        break;
    case 315:
        column--;
        row--;
        break;
    default:
        current_session->tank->heading = 0;
        break;
    }
    if (row < 0) {
        row = 14;
        if (--x < 0)
            x = map_size - 1;
    }
    if (row >= 15) {
        row = 0;
        if (++x >= map_size)
            x = 0;
    }
    if (column < 0) {
        column = 29;
        if (--y < 0)
            y = map_size - 1;
    }
    if (column >= 30) {
        column = 0;
        if (++y >= map_size)
            y = 0;
    }
    if (current_session->tank->prov_col != y || current_session->tank->prov_row != x) {
        changed = 1;
        load_province(x, y);
    }
    terrain = current_session->province->terrain[row * 30 + column];
    if (current_session->tank->terrain_limit < terrain) {
        prfmsg(NOTTHERE, terrain_types[terrain].name);
        current_session->tank->speed = 0;
        current_session->tank->new_speed = 0;
        /* The original only sets changed on a map crossing. */
        if (changed)
            load_province(current_session->tank->prov_row, current_session->tank->prov_col);
        send_to_channel(usrnum);
    }
    else {
        if (current_session->tank->prov_col != y || current_session->tank->prov_row != x) {
            prfmsg(ENTPROV, x, y);
            current_session->flags &= ~32;
            current_session->flags &= ~16;
            if (current_session->target_type == 4)
                current_session->target_type = 1;
            if (current_session->target_type == 5)
                current_session->target_type = 1;
            send_to_channel(usrnum);
            clrprf();
            prfmsg(ENTPROVO, current_session->tank->name);
            send_to_others_in_province(x, y);
        }
        current_session->tank->zone_row = row;
        current_session->tank->zone_col = column;
        current_session->tank->prov_row = x;
        current_session->tank->prov_col = y;
    }
}

/* 6:05AC */
void weapons_tick(void)
{
    setmbk(infct_messages);
    current_session = sessions;
    for (usrnum = 0; usrnum < nterms + mechanoid_count; current_session++, usrnum++) {
        if (current_session->flags & 1) {
            reload_weapons();
            advance_outgoing();
            advance_incoming();
            if (current_session->combat_timer > 0)
                current_session->combat_timer--;
            clrprf();
        }
    }
    rtkick(7, weapons_tick);
}

/* 6:0684 */
void reload_weapons(void)
{
    int i;
    for (i = 0; i < 10; i++) {
        if ((current_session->tank->weapons[i].flags & 1) && current_session->tank->weapons[i].load_timer > 0 &&
                --current_session->tank->weapons[i].load_timer == 0) {
            prfmsg(WPNREADY, weapon_types[current_session->tank->weapons[i].type].name, i + 1);
            send_to_channel(usrnum);
        }
        clrprf();
    }
}

/* 6:0741 */
void advance_incoming(void)
{
    int type, slot;
    for (slot = 0; slot < 10; slot++) {
        type = current_session->incoming[slot].weapon;
        if (type > 0) {
            if (type >= weapon_type_count || usrnum < 0 || usrnum >= nterms + mechanoid_count ||
                    current_session->incoming[slot].attacker < 0 ||
                    current_session->incoming[slot].attacker >= nterms + mechanoid_count) {
                prf("\r\r\r\r\rYOU FOUND THE OTHER BUG!\rCAPTURE THIS SCREEN AND SEND IT TO SYSOP!\r\r");
                prf("wpnidx=%d usrnum=%d\r\r", type, usrnum);
                send_to_all();
                return;
            }
            current_session->incoming[slot].distance -= weapon_types[type].speed;
            if (current_session->incoming[slot].distance <= 0) {
                if ((current_session->tank->systems[2].flags & 2) && rand() % 101 < antimissile_percent) {
                    prfmsg(AMSHITIT, weapon_types[type].name);
                    send_to_channel(usrnum);
                    prfmsg(AMSGOTIT, weapon_types[type].name);
                    send_to_channel(current_session->incoming[slot].attacker);
                }
                else {
                    weapon_types[type].impact(type, current_session->incoming[slot].attacker,
                            current_session->tank->prov_row, current_session->tank->prov_col,
                            current_session->tank->zone_row, current_session->tank->zone_col);
                }
                clrprf();
                current_session->incoming[slot].weapon = 0;
            }
            else {
                prfmsg(MISLCLSR, weapon_types[type].name, current_session->incoming[slot].distance);
                send_to_channel(usrnum);
            }
            clrprf();
        }
        else
            clrprf();
    }
}

/* 6:09DB */
void advance_outgoing(void)
{
    int type, slot;
    for (slot = 0; slot < 10; slot++) {
        type = current_session->outgoing[slot].weapon;
        if (type > 0) {
            if (type >= weapon_type_count || usrnum < 0 || usrnum >= nterms + mechanoid_count ||
                    current_session->outgoing[slot].prov_row < 0 || current_session->outgoing[slot].prov_col < 0 ||
                    current_session->outgoing[slot].zone_row < 0 || current_session->outgoing[slot].zone_col < 0) {
                prf("\r\r\r\r\rYOU FOUND THE BUG!\rCAPTURE THIS SCREEN AND SEND IT TO SYSOP!\r\r");
                prf("wpnidx=%d usrnum=%d\r\r", type, usrnum);
                send_to_all();
                return;
            }
            current_session->outgoing[slot].distance -= weapon_types[type].speed;
            if (current_session->outgoing[slot].distance <= 0) {
                weapon_types[type].impact(type, usrnum, current_session->outgoing[slot].prov_row,
                        current_session->outgoing[slot].prov_col, current_session->outgoing[slot].zone_row,
                        current_session->outgoing[slot].zone_col);
                clrprf();
                current_session->outgoing[slot].weapon = 0;
            }
            else if (current_session->outgoing[slot].distance <= 5) {
                prfmsg(MISLCLS, weapon_types[type].name);
                send_to_others_in_province(
                        current_session->outgoing[slot].prov_row, current_session->outgoing[slot].prov_col);
            }
            clrprf();
        }
    }
}

/* 6:0BEC */
void repair_tick(void)
{
    setmbk(infct_messages);
    current_session = sessions;
    for (usrnum = 0; usrnum < nterms + mechanoid_count; current_session++, usrnum++) {
        if (current_session->flags & 1) {
            repair_tank();
            if (current_session->tank->systems[2].flags & 1)
                run_antimissile();
            if (current_session->tank->systems[4].flags & 1)
                run_hologram();
            if (current_session->self_destruct > 0)
                count_down_self_destruct();
            clrprf();
        }
    }
    rtkick(7, repair_tick);
}

/* 6:0CEF */
void repair_tank(void)
{
    int i;
    int equipment_type;
    int rate;
    if (current_session->tank->flags & 1)
        rate = 10;
    else
        rate = 2;
    for (i = 0; i < 10; i++) {
        if ((current_session->tank->systems[i].flags & 1) && current_session->tank->systems[i].damage > 0) {
            current_session->tank->systems[i].damage -= rate;
            if (current_session->tank->systems[i].damage <= 0) {
                current_session->tank->systems[i].damage = 0;
                prfmsg(DCRDONE, system_types[current_session->tank->systems[i].type].name);
                send_to_channel(usrnum);
            }
        }
    }
    for (i = 0; i < 10; i++) {
        if ((current_session->tank->weapons[i].flags & 1) && current_session->tank->weapons[i].damage > 0) {
            current_session->tank->weapons[i].damage -= rate;
            if (current_session->tank->weapons[i].damage <= 0) {
                current_session->tank->weapons[i].damage = 0;
                prfmsg(DCRDONE, weapon_types[current_session->tank->weapons[i].type].name);
                send_to_channel(usrnum);
            }
        }
    }
    if (current_session->tank->chassis_damage > 0) {
        current_session->tank->chassis_damage -= rate;
        if (current_session->tank->chassis_damage <= 0) {
            current_session->tank->chassis_damage = 0;
            prfmsg(DCRDONE, chassis_types[current_session->tank->chassis].name);
            send_to_channel(usrnum);
        }
    }
    if (current_session->tank->fire_control_damage > 0) {
        current_session->tank->fire_control_damage -= rate;
        if (current_session->tank->fire_control_damage <= 0) {
            current_session->tank->fire_control_damage = 0;
            prfmsg(DCRDONE, fire_control_types[current_session->tank->fire_control].name);
            send_to_channel(usrnum);
        }
    }
    if ((current_session->tank->flags & 1) && current_session->tank->damage > 0) {
        current_session->tank->damage -= rate;
        if (current_session->tank->damage <= 0) {
            current_session->tank->damage = 0;
            prfmsg(DCRDONE, "hull");
            send_to_channel(usrnum);
        }
    }
    if (current_session->tank->flags & 1) {
        for (i = 0; i < 10; i++) {
            if (current_session->tank->weapons[i].flags & 1) {
                equipment_type = current_session->tank->weapons[i].type;
                if (current_session->tank->weapons[i].ammo < weapon_types[equipment_type].max_ammo) {
                    current_session->tank->weapons[i].ammo += 5;
                    if (current_session->tank->weapons[i].ammo >= weapon_types[equipment_type].max_ammo) {
                        current_session->tank->weapons[i].ammo = weapon_types[equipment_type].max_ammo;
                        if (weapon_types[equipment_type].flags & 2)
                            prfmsg(REPLOADE, weapon_types[equipment_type].name);
                        else
                            prfmsg(REPLOADA, weapon_types[equipment_type].name);
                    }
                }
            }
        }
        for (i = 0; i < 10; i++) {
            if (current_session->tank->systems[i].flags & 1) {
                equipment_type = current_session->tank->systems[i].type;
                if (current_session->tank->systems[i].timer < system_types[equipment_type].timer ||
                        current_session->tank->systems[i].counter < system_types[equipment_type].counter) {
                    current_session->tank->systems[i].timer = system_types[equipment_type].timer;
                    current_session->tank->systems[i].counter = system_types[equipment_type].counter;
                    current_session->tank->systems[i].flags &= ~4;
                }
            }
        }
    }
}

/* 6:12E5 */
void run_antimissile(void)
{
    if ((current_session->tank->systems[2].flags & 2) && --current_session->tank->systems[2].counter <= 0) {
        prfmsg(AMSEMPTY);
        send_to_channel(usrnum);
        current_session->tank->systems[2].flags &= ~2;
        current_session->tank->systems[2].counter = 0;
    }
    if (current_session->tank->systems[2].flags & 2) {
        if (++current_session->tank->systems[2].value >= 30) {
            prfmsg(AMSOVHET);
            send_to_channel(usrnum);
            current_session->tank->systems[2].flags &= ~2;
            current_session->tank->systems[2].value += 10;
        }
        else if (current_session->tank->systems[2].value == 28) {
            prfmsg(AMSCRITL);
            send_to_channel(usrnum);
        }
    }
    else if (current_session->tank->systems[2].value > 0)
        current_session->tank->systems[2].value--;
}

/* 6:143E */
void run_hologram(void)
{
    if (current_session->tank->systems[4].flags & 2) {
        if (--current_session->tank->systems[4].timer <= 0) {
            current_session->tank->systems[4].flags &= ~2;
            current_session->tank->systems[4].flags |= 8;
            current_session->tank->systems[4].counter = system_types[4].counter;
            prfmsg(HOLOSPNT);
            prfmsg(HOLOGONE);
            send_to_channel(usrnum);
        }
    }
    else if (current_session->tank->systems[4].flags & 8) {
        if (--current_session->tank->systems[4].counter <= 0) {
            current_session->tank->systems[4].flags &= ~8;
            current_session->tank->systems[4].timer = system_types[4].timer;
            prfmsg(HOLORDY);
            send_to_channel(usrnum);
        }
    }
}

/* 6:154C */
void count_down_self_destruct(void)
{
    if (--current_session->self_destruct == 0) {
        prfmsg(SELFNOW);
        send_to_channel(usrnum);
        destroy_tank(current_session);
    }
    else {
        prfmsg(SELFTICK, current_session->self_destruct);
        send_to_channel(usrnum);
    }
}

/* 6:15C1 */
void mechanoid_tick(void)
{
    setmbk(infct_messages);
    current_session = sessions + nterms;
    for (usrnum = nterms; usrnum < nterms + mechanoid_count; ++current_session, ++usrnum) {
        run_mechanoid();
        clrprf();
    }
    rtkick(6, mechanoid_tick);
}

/* 6:1675 */
void run_mechanoid(void)
{
    int j;
    Session *scan;
    int bearing;
    int distance;
    int i;
    int saved_target;
    int kind;
    if (find_target() == -1)
        current_session->target_type = 1;
    if (current_session->target_type == 1) {
        for (j = 0, scan = sessions; j < nterms; ++j, ++scan) {
            if ((scan->flags & 1) && tank_distance(current_session->tank, scan->tank) <= hunting_range &&
                    scan->account->kills >= min_kills_hunted) {
                if (!(i = count_hunters(j)) || (i && allow_gang_up)) {
                    current_session->target_type = 2;
                    current_session->target = j;
                    if (find_target() == -1)
                        current_session->target_type = 1;
                }
            }
        }
    }
    else if (rand() % 101 < 1) {
        current_session->target_type = 1;
        current_session->tank->new_speed = current_session->tank->top_speed;
        current_session->tank->new_heading = mechanoid_headings[rand() % 8];
    }
    if (current_session->target_type == 1) {
        if (rand() % 100 + 1 < 5) {
            current_session->tank->new_speed = rand() % (current_session->tank->top_speed + 1);
            current_session->tank->new_heading = mechanoid_headings[rand() % 8];
        }
    }
    else if (current_session->target_type == 2) {
        bearing = tank_bearing(current_session->tank, other_session->tank);
        current_session->tank->new_heading = nearest_heading(bearing);
        current_session->tank->new_speed = current_session->tank->top_speed;
    }
    if (find_target() == -1)
        current_session->target_type = 1;
    if (current_session->target_type != 1 && current_session->target <= nterms) {
        distance = tank_distance(current_session->tank, other_session->tank);
        for (i = 0; i < 10; ++i)
            if (current_session->tank->systems[i].flags & 2)
                current_session->tank->systems[i].flags &= ~2;
        for (i = 0; i < 10; ++i) {
            if ((current_session->tank->weapons[i].flags & 1) &&
                    (kind = current_session->tank->weapons[i].type) != -1 &&
                    current_session->tank->weapons[i].load_timer <= 0 && weapon_types[kind].range >= distance &&
                    weapon_types[kind].blast_radius <= distance) {
                ++current_session->tank->weapons[i].ammo;
                fire_weapon(i);
            }
        }
        if (find_target() == -1)
            current_session->target_type = 1;
        if (current_session->target_type != 1 && current_session->target <= nterms) {
            if (!current_session)
                catastro("player null");
            saved_target = current_session->target;
            if (saved_target < 0 || saved_target >= nterms)
                catastro("hold targ = %d", saved_target);
            current_session->target = tank_bearing(current_session->tank, other_session->tank);
            current_session->target_type = 3;
            for (i = 0; i < 10; ++i) {
                if ((current_session->tank->weapons[i].flags & 1) &&
                        (kind = current_session->tank->weapons[i].type) != -1 &&
                        current_session->tank->weapons[i].load_timer <= 0 && weapon_types[kind].range >= distance &&
                        weapon_types[kind].blast_radius <= distance) {
                    ++current_session->tank->weapons[i].ammo;
                    fire_weapon(i);
                }
            }
            current_session->target_type = 2;
            current_session->target = saved_target;
            for (i = 0; i < 10; ++i) {
                if (current_session->tank->systems[i].flags & 1) {
                    if (i == 2 && current_session->tank->systems[2].counter < 100)
                        current_session->tank->systems[2].counter = 10000;
                    if (rand() % 101 > fire_control_types[current_session->tank->fire_control].accuracy)
                        current_session->tank->systems[i].flags &= ~2;
                    else
                        current_session->tank->systems[i].flags |= 2;
                }
            }
        }
    }
}

/* 6:1D0A */
void ground_forces_tick(void)
{
    int divisor = 2;
    setmbk(infct_messages);
    current_session = sessions;
    for (usrnum = 0; usrnum < nterms; ++current_session, ++usrnum) {
        if ((current_session->flags & 1) && ((current_session->flags & 32) || (current_session->flags & 16))) {
            if (!(current_session->province->orders & 1) || ++ground_fire_count % divisor == 0)
                ground_forces_fire();
            clrprf();
        }
    }
    rtkick(8, ground_forces_tick);
}

/* 6:1E06 */
void ground_forces_fire(void)
{
    int chance;
    int damage;
    damage = 4 * ((current_session->province->orders & 1) ? 2 : 1) *
                     (current_session->province->loyalty == 0 ? 1 : current_session->province->loyalty) +
             current_session->province->aggression;
    damage = rand() % damage + 1;
    if (current_session->province->orders & 2) {
        damage /= 2;
        prfmsg(ATKDMG2, damage);
    }
    else {
        prfmsg(ATKDMG1, damage);
    }
    outprf(usrnum);
    current_session->tank->damage = current_session->tank->damage + damage;
    current_session->last_attacker = -99;
    if (current_session->tank->damage > current_session->tank->max_damage) {
        destroy_tank(current_session);
    }
    else {
        if (current_session->province->orders & 2)
            chance = damage * 2;
        else
            chance = damage;
        if (rand() % 101 <= chance) {
            damage_component(current_session, damage);
            send_to_channel(usrnum);
        }
    }
}
