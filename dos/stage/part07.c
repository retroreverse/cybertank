#include <stddef.h>
#include "gcomm.h"
#include "majorbbs.h"
#include "cybtank.h"
#include "../INFCTMSG.H"
/* Recovered part07 routines. Original NE addresses identify each entry.
 * Compile with -c -ml -2 -O1 -Z- -W-. Define PART07_SEGMENT8 for CODE 8.
 * Local optimizer directives preserve recovered Borland instruction choices.
 * Validation is recorded in build/part07/verification.json; all 24 routines match.
 */

extern int far neutral_zone_col;

extern int far neutral_zone_row;

extern int far neutral_zone_enabled;

 /* 0009:06ab, stride 0xd9 */
extern int far nterms;
 /* MAJORBBS ordinal 437 */
extern int far usrnum;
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
#ifndef PART07_SEGMENT8
char far * far _loadds damage_text(int value)
{
    char far *description;
    if (value < 5) description = "light";
    else if (value < 10) description = "moderate";
    else if (value < 15) description = "heavy";
    else if (value < 20) description = "severe";
    else description = "critical";
    return description;
}
extern char critical_text[];

char far * far _loadds heat_text(int value)
{
    char far *description;
    if (value < 5) description = "cool";
    else if (value < 10) description = "normal";
    else if (value < 15) description = "warm";
    else if (value < 28) description = "hot";
    else if (value < 30) description = critical_text;
    else description = "overheated";
    return description;
}
/* Packed fields are named only where this shard establishes their use. */

extern Terrain far terrain_types[7];

extern char far scratch_text[80];

extern char far scratch_text2[80];

extern int province_key[2];

extern char turning_format[];
extern char accelerating_format[];
extern char decelerating_format[];
extern char under_repair_text[];

extern char province_not_found[];

extern struct btvblk far *far province_db;

extern struct usracc far *far usaptr;

extern Session far *far current_session;

extern char far *far margv[];

extern WeaponType far weapon_types[16];

extern SystemType far system_types[5];

/* Keep repeated array products in the original temporary locations. */
#pragma option -Og
void far _loadds cmd_incoming_report(void)
{
    int type;
    int i;
    int any;
    prfmsg(ICR1);
    i = 0;
    any = 0;
    for (; i < 10; ++i) {
        if ((type = current_session->incoming[i].weapon) > 0) {
            prfmsg(ICR2, weapon_types[type].name,
                   current_session->incoming[i].distance,
                   current_session->incoming[i].distance / weapon_types[type].speed);
            any = 1;
        }
    }
    if (!any) prfmsg(ICR3);
    send_to_channel(usrnum);
}

void far _loadds cmd_helm(void)
{
    unsigned char terrain;
    setmem(scratch_text, 80, 0);
    setmem(scratch_text2, 80, 0);
    if (current_session->tank->heading != current_session->tank->new_heading)
        sprintf(scratch_text, turning_format, heading_name(current_session->tank->new_heading));
    if (current_session->tank->speed < current_session->tank->new_speed)
        sprintf(scratch_text2, accelerating_format, current_session->tank->new_speed);
    else if (current_session->tank->speed > current_session->tank->new_speed)
        sprintf(scratch_text2, decelerating_format, current_session->tank->new_speed);
    else if (current_session->tank->flags & 1)
        sprintf(scratch_text2, under_repair_text);
    terrain = current_session->province->terrain[current_session->tank->zone_row * 30 + current_session->tank->zone_col];
    prfmsg(103, heading_name(current_session->tank->heading), scratch_text,
           current_session->tank->speed, scratch_text2,
           current_session->tank->prov_row, current_session->tank->prov_col,
           current_session->tank->zone_row, current_session->tank->zone_col,
           terrain_types[terrain].name, terrain_cover(current_session));
    send_to_channel(usrnum);
}
void far _loadds cmd_repair(void)
{
    int i;
    if (strncmp(current_session->province->owner, usaptr->userid, 30)) prfmsg(BUILNOTU);
    else if (current_session->tank->speed > 0 || current_session->tank->new_speed > 0)
        prfmsg(REPNOPE);
    else if (current_session->combat_timer > 0) prfmsg(REPNONO);
    else if ((current_session->province->buildings[current_session->tank->zone_row * 30 + current_session->tank->zone_col] & 2) ||
             (current_session->province->buildings[current_session->tank->zone_row * 30 + current_session->tank->zone_col] & 1)) {
        for (i = 0; i < 10; ++i)
            if (current_session->tank->systems[i].flags & 2)
                current_session->tank->systems[i].flags &= ~2;
        current_session->tank->flags |= 1;
        prfmsg(REPBEGN);
    } else prfmsg(DISMNOT);
    send_to_channel(usrnum);
}
void far _loadds cmd_load(void)
{
    int type;
    int slot;
    if (margc != 3 || isalpha((unsigned char)margv[2][0])) prfmsg(HELPLOAD);
    else if (!(current_session->tank->flags & 1)) prfmsg(ADDNOPE);
    else {
        slot = atoi(margv[2]) - 1;
        if (slot < 0 || slot >= 10) prfmsg(BANKRNG, 10);
        else if ((type = current_session->tank->weapons[slot].type) < 0 ||
                 !(current_session->tank->weapons[slot].flags & 1)) prfmsg(BANKEMTY);
        else if (!(weapon_types[type].flags & 16)) prfmsg(LOADNOTN);
        else if (!(current_session->account->flags & 1)) prfmsg(LOADLOSS);
        else {
            setbtv(province_db);
            province_key[0] = current_session->tank->prov_row;
            province_key[1] = current_session->tank->prov_col;
            if (!obtbtv(current_session->province, province_key, 0, 5)) prf(province_not_found);
            else if (current_session->province->nukes <= 0) prfmsg(LOADNONK);
            else {
                ++current_session->tank->weapons[slot].ammo;
                --current_session->province->nukes;
                updbtv(current_session->province);
                prfmsg(LOADNUKE);
            }
        }
    }
    send_to_channel(usrnum);
}

void far _loadds cmd_list(void)
{
    if (margc != 2) prfmsg(HELPLIST);
    else {
        switch (tolower((unsigned char)margv[1][0])) {
        case 'w': prfmsg(WPNLIST); break;
        case 'd': prfmsg(DEFSYS); break;
        case 'h': prfmsg(HULL); break;
        case 'a': prfmsg(279); break;
        case 'c': prfmsg(281); break;
        case 'f': prfmsg(FIRECNTL); break;
        default: prfmsg(HELPLIST); break;
        }
    }
    send_to_channel(usrnum);
}

extern HullType far hull_types[6];

extern ArmorType far armor_types[7];

extern ChassisType far chassis_types[5];

extern FireControlType far fire_control_types[5];

extern long far default_debt;

void far _loadds cmd_add(void)
{
    int type;
    int slot;
    if (margc != 3 || isalpha((unsigned char)margv[2][0])) prfmsg(HELPADD);
    else if (!(current_session->tank->flags & 1)) prfmsg(ADDNOPE);
    else if (current_session->account->debt >= default_debt)
        prfmsg(BANKUOWE, format_number(default_debt));
    else {
        type = atoi(margv[2]) - 1;
        switch (tolower((unsigned char)margv[1][0])) {
        case 'w':
            if (can_buy_weapon(type)) {
                for (slot = 0; slot < 10; ++slot)
                    if (!(current_session->tank->weapons[slot].flags & 1)) break;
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
            prfmsg(279);
            if (can_buy_armor(type)) {
                current_session->account->cash -= armor_types[type].price;
                install_armor(type);
            }
            break;
        case 'c':
            prfmsg(281);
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
        default: prfmsg(HELPADD); break;
        }
    }
    send_to_channel(usrnum);
}

void far _loadds cmd_drop(void)
{
    int slot;
    if (margc != 2 || isalpha((unsigned char)margv[1][0]))
        prfmsg(HELPDROP);
    else if (!(current_session->tank->flags & 1)) {
        prfmsg(ADDNOPE);
    } else {
        slot = atoi(margv[1]) - 1;
        if (slot < 0 || slot >= 10) prfmsg(BANKRNG, 10);
        else if (current_session->tank->weapons[slot].flags & 1) {
            current_session->tank->weapons[slot].flags &= ~1;
            prfmsg(DROPPED, slot + 1);
        } else prfmsg(NOTDROP, slot + 1);
    }
    send_to_channel(usrnum);
}

/* Preserve the three distinct diagnostic exits in this routine. */
#pragma option -Od
void far _loadds cmd_ecm(void)
{
    if (!(current_session->tank->systems[3].flags & 1)) {
        prfmsg(SYSNOTIN); send_to_channel(usrnum);
    } else if (current_session->tank->systems[3].flags & 4) {
        prfmsg(SYSDESTD); send_to_channel(usrnum);
    } else if (current_session->tank->systems[3].damage > 0) {
        prfmsg(SYSDAMGD); send_to_channel(usrnum);
    } else {
        if (current_session->tank->systems[3].flags & 2) {
            current_session->tank->systems[3].flags &= ~2;
            prfmsg(SYSOFF, system_types[3].name);
            send_to_channel(usrnum);
            prfmsg(ECMOFF);
        } else {
            current_session->tank->systems[3].flags |= 2;
            prfmsg(SYSON, system_types[3].name);
            if (current_session->tank->systems[4].flags & 2) {
                current_session->tank->systems[4].flags &= ~2;
                prfmsg(HOLOGONE);
            }
            send_to_channel(usrnum);
            prfmsg(ECMON);
        }
        send_to_others_in_province(current_session->tank->prov_row,
                         current_session->tank->prov_col);
    }
}
#pragma option -O1
#pragma option -Z-
#pragma option -Og
void far _loadds cmd_antimissile(void)
{
    if (!(current_session->tank->systems[2].flags & 1)) prfmsg(SYSNOTIN);
    else if (current_session->tank->systems[2].flags & 4) prfmsg(SYSDESTD);
    else if (current_session->tank->systems[2].damage > 0) prfmsg(SYSDAMGD);
    else if (current_session->tank->systems[2].value >= 30) prfmsg(AMS2HOT);
    else if (current_session->tank->systems[2].flags & 2) {
        current_session->tank->systems[2].flags &= ~2;
        prfmsg(SYSOFF, system_types[2].name);
    } else {
        current_session->tank->systems[2].flags |= 2;
        prfmsg(SYSON, system_types[2].name);
    }
    send_to_channel(usrnum);
}
void far _loadds cmd_hologram(void)
{
    if (!(current_session->tank->systems[4].flags & 1)) prfmsg(SYSNOTIN);
    else if (current_session->tank->systems[4].flags & 4) prfmsg(SYSDESTD);
    else if (current_session->tank->systems[4].flags & 8) prfmsg(SYSCHARG);
    else if (current_session->tank->systems[4].damage > 0) prfmsg(SYSDAMGD);
    else if (current_session->tank->systems[4].flags & 2) {
        current_session->tank->systems[4].flags &= ~2;
        prfmsg(SYSOFF, system_types[4].name);
    } else if (current_session->tank->systems[3].flags & 2) prfmsg(HOLOGONE);
    else {
        current_session->tank->systems[4].flags |= 2;
        current_session->tank->systems[4].value = rand() % 361;
        prfmsg(SYSON, system_types[4].name);
    }
    send_to_channel(usrnum);
}

void far _loadds cmd_shield(void)
{
    if (!(current_session->tank->systems[0].flags & 1)) prfmsg(SYSNOTIN);
    else if (current_session->tank->systems[0].flags & 4) prfmsg(SYSDESTD);
    else if (current_session->tank->systems[0].damage > 0) prfmsg(SYSDAMGD);
    else if (current_session->tank->systems[0].flags & 2) {
        current_session->tank->systems[0].flags &= ~2;
        prfmsg(SYSOFF, system_types[0].name);
    } else {
        current_session->tank->systems[0].flags |= 2;
        prfmsg(SYSON, system_types[0].name);
    }
    send_to_channel(usrnum);
}
void far _loadds cmd_screen(void)
{
    if (!(current_session->tank->systems[1].flags & 1)) prfmsg(SYSNOTIN);
    else if (current_session->tank->systems[1].flags & 4) prfmsg(SYSDESTD);
    else if (current_session->tank->systems[1].damage > 0) prfmsg(SYSDAMGD);
    else if (current_session->tank->systems[1].flags & 2) {
        current_session->tank->systems[1].flags &= ~2;
        prfmsg(SYSOFF, system_types[1].name);
    } else {
        current_session->tank->systems[1].flags |= 2;
        prfmsg(SYSON, system_types[1].name);
    }
    send_to_channel(usrnum);
}

#define CURRENT_CELL (current_session->province->buildings[current_session->tank->zone_row * 30 + current_session->tank->zone_col])

extern long far capital_cost;

extern long far factory_cost;

extern int far max_factories;

extern char word_capital[];
extern char word_factory[];
extern char free_capital_text[];

void far _loadds cmd_build(void)
{
    setbtv(province_db);
    province_key[0] = current_session->tank->prov_row;
    province_key[1] = current_session->tank->prov_col;
    if (!obtbtv(current_session->province, province_key, 0, 5)) prfmsg(MAPERROR);
    else if (margc != 2) prfmsg(HELPBUIL);
    else if (in_neutral_zone(current_session)) prfmsg(BLDNOTNZ);
    else if (sameas(margv[1], word_capital)) {
        if (current_session->province->owner[0] == 0 || !strncmp(current_session->province->owner, usaptr->userid, 30)) {
            if (!count_buildings(1)) {
                if (CURRENT_CELL & 2) {
                occupied_site:
                    prfmsg(BUILALR1);
                } else if (current_session->account->cash >= capital_cost || !(current_session->account->flags & 2)) {
                    CURRENT_CELL |= 1;
                    stzcpy(current_session->province->owner, usaptr->userid, 30);
                    updbtv(current_session->province);
                    if (!(current_session->account->flags & 2)) {
                        prfmsg(BUILDCAP, free_capital_text);
                        current_session->account->flags |= 2;
                    } else {
                        prfmsg(BUILDCAP, format_number(capital_cost));
                        current_session->account->cash -= capital_cost;
                    }
                } else prfmsg(BLDNOTEN, format_number(capital_cost));
            } else prfmsg(BUILALR2);
        } else prfmsg(BUILNOTU);
    } else if (sameas(margv[1], word_factory)) {
        if (!strcmp(current_session->province->owner, usaptr->userid)) {
            if (count_buildings(2) < max_factories) {
                if ((CURRENT_CELL & 2) || (CURRENT_CELL & 1)) goto occupied_site;
                else if (current_session->account->cash > factory_cost) {
                    CURRENT_CELL |= 2;
                    updbtv(current_session->province);
                    prfmsg(BUILDFAC, format_number(factory_cost));
                    current_session->account->cash -= factory_cost;
                } else prfmsg(BLDNOTEN, format_number(factory_cost));
            } else prfmsg(BUILDMAX, max_factories);
        } else prfmsg(BUILNOTU);
    } else prfmsg(HELPBUIL);
    send_to_channel(usrnum);
}

void far _loadds cmd_remove(void)
{
    setbtv(province_db);
    province_key[0] = current_session->tank->prov_row;
    province_key[1] = current_session->tank->prov_col;
    if (!obtbtv(current_session->province, province_key, 0, 5)) prfmsg(MAPERROR);
    else if (strncmp(current_session->province->owner, usaptr->userid, 30)) prfmsg(BUILNOTU);
    else if (CURRENT_CELL & 1) {
        CURRENT_CELL &= ~1;
        setmem(current_session->province->owner, 30, 0);
        updbtv(current_session->province);
        prfmsg(DISMCAP);
    } else if (CURRENT_CELL & 2) {
        CURRENT_CELL &= ~2;
        updbtv(current_session->province);
        prfmsg(DISMFAC);
    } else prfmsg(DISMNOT);
    send_to_channel(usrnum);
}
extern char word_troopmax[];
extern char word_farming[];
extern char word_refining[];
extern char word_mine[];

extern char word_population[];
extern char word_levy[];
extern char word_tax[];
extern char word_guard[];

extern char word_formation[];
extern char word_attack[];

void far _loadds cmd_set(void)
{
    long amount;
    int value;
    setbtv(province_db);
    province_key[0] = current_session->tank->prov_row;
    province_key[1] = current_session->tank->prov_col;
    do {
    if (!obtbtv(current_session->province, province_key, 0, 5)) prfmsg(MAPERROR);
    else if (margc != 3 || !isdigit((unsigned char)margv[2][0])) prfmsg(HELPSET);
    else if (strncmp(current_session->province->owner, usaptr->userid, 30)) prfmsg(BUILNOTU);
    else {
        if (sameto(margv[1], word_troopmax)) {
            amount = atol(margv[2]);
            if (amount < 0) { prfmsg(HELPSET); break; }
        } else {
            value = atoi(margv[2]);
            if (value < 0 || value > 100) { prfmsg(INVNUM, 100); break; }
        }
        if (sameto(margv[1], word_farming)) {
            if (current_session->province->refining_labor + current_session->province->mining_labor + value > 100)
                { prfmsg(INVPCT1); break; }
            else { current_session->province->farming_labor = value; }
        } else if (sameto(margv[1], word_refining)) {
            if (current_session->province->farming_labor + current_session->province->mining_labor + value > 100)
                { prfmsg(INVPCT1); break; }
            else { current_session->province->refining_labor = value; }
        } else if (sameto(margv[1], word_mine)) {
            if (current_session->province->farming_labor + current_session->province->refining_labor + value > 100)
                { prfmsg(INVPCT1); break; }
            else { current_session->province->mining_labor = value; }
        } else if (sameto(margv[1], word_population)) {
            current_session->province->growth_rate = value;
        } else if (sameto(margv[1], word_tax)) {
            current_session->province->tax_rate = value;
        } else if (sameto(margv[1], word_levy)) {
            current_session->province->levy_rate = value;
        } else if (sameto(margv[1], word_troopmax)) {
            current_session->province->max_troops = amount;
        } else if (sameto(margv[1], word_guard)) {
            current_session->province->guard_percent = value;
        } else if (sameto(margv[1], word_formation)) {
            if (value == 1) { current_session->province->orders |= 1; }
            else if (value == 2) { current_session->province->orders &= ~1; }
            else { prfmsg(INVNUM, 2); break; }
        } else if (sameto(margv[1], word_attack)) {
            if (value == 1) { current_session->province->orders &= ~2; }
            else if (value == 2) { current_session->province->orders |= 2; }
            else { prfmsg(INVNUM, 2); break; }
        } else { prfmsg(HELPSET); break; }
        updbtv(current_session->province);
        prfmsg(SETDONE);
    }
    } while (0);
    send_to_channel(usrnum);
}

extern char word_people[];
extern char word_agg[];
extern char word_score[];
extern char word_super[];

void far _loadds cmd_sysop_set(void)
{
    int value;
    long amount;
    setbtv(province_db);
    province_key[0] = current_session->tank->prov_row;
    province_key[1] = current_session->tank->prov_col;
    do {
        if (!obtbtv(current_session->province, province_key, 0, 5)) {
            prfmsg(MAPERROR); break;
        }
        if (sameas(margv[1], word_people)) {
            if (margc != 3 || !isdigit((unsigned char)margv[2][0])) {
                prfmsg(HELPSET); break;
            }
            amount = atol(margv[2]);
            current_session->province->population = amount;
            updbtv(current_session->province);
        }
        if (sameas(margv[1], word_agg)) {
            if (margc != 3 || !isdigit((unsigned char)margv[2][0])) {
                prfmsg(HELPSET); break;
            }
            value = atoi(margv[2]);
            current_session->province->aggression = value;
            updbtv(current_session->province);
        }
        if (sameas(margv[1], word_score)) {
            if (margc != 3 || !isdigit((unsigned char)margv[2][0])) {
                prfmsg(HELPSET); break;
            }
            amount = atol(margv[2]);
            current_session->account->score = amount;
        }
        if (sameas(margv[1], word_super)) {
            if (margc != 2) { prfmsg(HELPSET); break; }
            current_session->account->flags |= 1;
        }
        prfmsg(SETDONE);
    } while (0);
    send_to_channel(usrnum);
}

extern struct user far *far usrptr;

extern Session far *far sessions;

extern int far mechanoid_count;

extern int far map_size;

extern char line_end[];

extern char debug_refused[];

extern char debug_usage[];

extern char debug_mechanoid[];

extern char debug_player_head[];

extern char debug_userid[];

extern char debug_nation[];

extern char debug_score[];

extern char debug_ruler_score[];

extern char debug_combat_score[];

extern char debug_cash[];

extern char debug_kills[];

extern char debug_population[];

extern char debug_flags[];

extern char debug_last_tank_id[];

extern char debug_tank_head[];

extern char debug_tank_id[];

extern char debug_tank_name[];

extern char debug_tank_model[];

extern char debug_tank_hull[];

extern char debug_tank_chassis[];

extern char debug_tank_fire_control[];

extern char debug_tank_armor[];

extern char debug_tank_heading[];

extern char debug_tank_speed[];

extern char debug_tank_top_speed[];

extern char debug_tank_max_damage[];

extern char debug_tank_damage[];

extern char debug_tank_province[];

extern char debug_tank_zone[];

extern char debug_weapons_head[];

extern char debug_weapon[];

extern char debug_systems_head[];

extern char debug_system[];

extern char debug_position[];

extern char debug_last_attacker[];

extern char debug_incoming_head[];

extern char debug_incoming[];

extern char debug_outgoing_head[];

extern char debug_outgoing[];

void far _loadds cmd_debug(void)
{
    int i;
    if (!(usrptr->flags & 0x40L)) {
    prf(debug_refused);
    } else if (margc == 1) {
    prf(debug_usage);
    } else if (tolower((unsigned char)margv[1][0]) == 'm') {
        for (i = nterms; i < nterms + mechanoid_count; ++i) {
    prf(debug_mechanoid, i, sessions[i].tank->name, sessions[i].target_type, sessions[i].target, sessions[i].last_attacker, sessions[i].tank->damage);
        }
    } else if (tolower((unsigned char)margv[1][0]) == 'a') {
        debug_tank();
    } else if (tolower((unsigned char)margv[1][0]) == 'p') {
    prf(debug_player_head);
    prf(debug_userid, current_session->account);
    prf(debug_nation, current_session->account->nation);
    prf(debug_score, l2as(current_session->account->score));
    prf(debug_ruler_score, l2as(current_session->account->ruler_score));
    prf(debug_combat_score, l2as(current_session->account->combat_score));
    prf(debug_cash, l2as(current_session->account->cash));
    prf(debug_kills, current_session->account->kills);
    prf(debug_population, current_session->account->population);
    prf(debug_flags, current_session->account->flags);
    prf(debug_last_tank_id, current_session->account->last_tank_id);
    } else return;
    send_to_channel(usrnum);
}

void far _loadds debug_tank(void)
{
    int i;
    prf(debug_tank_head);
    prf(debug_tank_id, current_session->tank->id);
    prf(debug_tank_name, current_session->tank->name);
    prf(debug_tank_model, current_session->tank->model);
    prf(debug_tank_hull, current_session->tank->hull);
    prf(debug_tank_chassis, current_session->tank->chassis);
    prf(debug_tank_fire_control, current_session->tank->fire_control);
    prf(debug_tank_armor, current_session->tank->armor);
    prf(debug_tank_heading, current_session->tank->heading, current_session->tank->new_heading);
    prf(debug_tank_speed, current_session->tank->speed, current_session->tank->new_speed);
    prf(debug_tank_top_speed, current_session->tank->top_speed);
    prf(debug_tank_max_damage, current_session->tank->max_damage);
    prf(debug_tank_damage, current_session->tank->damage);
    prf(debug_tank_province, current_session->tank->prov_row, current_session->tank->prov_col);
    prf(debug_tank_zone, current_session->tank->zone_row, current_session->tank->zone_col);
    prf(debug_weapons_head);
    for (i = 0; i < 10; ++i) {
    prf(debug_weapon, i, current_session->tank->weapons[i].flags, current_session->tank->weapons[i].type, current_session->tank->weapons[i].damage, current_session->tank->weapons[i].reload_time, current_session->tank->weapons[i].load_timer, current_session->tank->weapons[i].ammo);
    }
    prf(debug_systems_head);
    for (i = 0; i < 10; ++i) {
    prf(debug_system, i, current_session->tank->systems[i].timer, current_session->tank->systems[i].counter);
    }
    prf(line_end);
    prf(debug_position, current_session->tank->prov_col * 30 + current_session->tank->zone_col, map_size * 15 - (current_session->tank->prov_row * 15 + current_session->tank->zone_row));
    prf(line_end);
    prf(debug_last_attacker, current_session->last_attacker);
    prf(debug_incoming_head);
    for (i = 0; i < 10; ++i) {
    prf(debug_incoming, i, current_session->incoming[i].weapon, current_session->incoming[i].attacker, current_session->incoming[i].distance);
    }
    prf(debug_outgoing_head);
    for (i = 0; i < 10; ++i) {
    prf(debug_outgoing, i, current_session->outgoing[i].weapon, current_session->outgoing[i].distance);
    }
}

void far _loadds select_province_db(void)
{
    setbtv(province_db);
}
#else

extern ActivationRecord far *found_record;

extern char decoded_activation[9];

extern ActivationRecord activation_records[12];

int far _loadds check_activation(char far *name, char far *password)
{
    if ((found_record = find_activation(name, activation_records, 12)) != 0 &&
        strnicmp(password, decode_activation(found_record, (unsigned char far *)bturno), 8) == 0)
        return 1;
    return 0;
}
char far * far _loadds decode_activation(ActivationRecord far *record,
                                  unsigned char far *key)
{
    int digit;
    int row;
    int i;
    row = key[7] - '0';
    for (i = 0; i < 8; ++i) {
        digit = key[i] - '0';
        decoded_activation[i] = record->matrix[row][digit];
    }
    decoded_activation[8] = 0;
    return decoded_activation;
}
ActivationRecord far * far _loadds find_activation(char far *name,
                                    ActivationRecord far *records, int count)
{
    int order;
    ActivationRecord far *low;
    ActivationRecord far *middle;
    ActivationRecord far *high;
    low = records;
    high = records + (count - 1);
    while (low <= high) {
        middle = low + (high - low) / 2;
        if ((order = strcmp(name, middle->name)) < 0) {
            if (middle == low) break;
            high = middle - 1;
        } else if (order > 0) {
            if (middle == high) break;
            low = middle + 1;
        } else return middle;
    }
    return 0;
}
#endif

