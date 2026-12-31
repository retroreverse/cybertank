/* part06.c - DOS Cybertank routines from cmd_velocity through cmd_survey. */

#include <stddef.h>
#include "gcomm.h"
#include "majorbbs.h"
#include "cybtank.h"
/* Cybertank part06: recovered structured C, original NE addresses below. */

extern int far neutral_zone_col;  /* Neutral zone col */

extern int far neutral_zone_row;  /* Neutral zone row */

extern int far neutral_zone_enabled; /* Neutral zone enabled */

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

extern int far margc;             /* Number of parsed command arguments */

extern char far *far margv[]; /* Command arguments supplied by the host */

extern unsigned char far _ctype[]; /* Ctype */

#include <ctype.h>
#include "../INFCTMSG.H"

extern Session far *far current_session; /* Active channel state */

extern ChassisType far chassis_types[5]; /* Chassis types */

extern Session far *far other_session; /* Target channel state */

extern Session far *far sessions; /* Session table indexed by channel */

extern FireControlType far fire_control_types[5]; /* Fire control types */

extern Terrain far terrain_types[7]; /* Terrain symbols and combat modifiers */

extern int far mechanoid_count;   /* Mechanoid count */

extern int far color_maps;        /* Color maps label */

extern struct btvblk far *far province_db; /* Btrieve handle for map provinces */

extern int province_key[2];       /* Province key */

extern unsigned char map_cells[450]; /* Map cells */

extern ArmorType far armor_types[7]; /* Armor types */

extern HullType far hull_types[6]; /* Hull types */

extern TankModel far tank_models[14]; /* Tank models */

extern WeaponType far weapon_types[16]; /* Weapon types */

extern SystemType far system_types[5]; /* System types */

extern int far othusn;            /* Other user's channel number */

extern struct usracc far *far usaptr; /* Current caller's account record */

extern char far scratch_text[80]; /* Shared by attack_troops and destroy_tank */

extern char far scratch_text2[80]; /* Scratch text2 */

extern int far map_size;          /* Map size */

extern int far minerals_per_nuke; /* Minerals per nuke */

extern float hundred_percent;     /* Hundred percent */

extern double percent_fraction;   /* Percent fraction */

extern char word_n[];             /* Word n */

extern char turning_north[];      /* Turning north */

extern char word_s[];             /* Word s */

extern char turning_south[];      /* Turning south */

extern char word_e[];             /* Word e */

extern char turning_east[];       /* Turning east */

extern char word_w[];             /* Word w */

extern char turning_west[];       /* Turning west */

extern char word_ne[];            /* Word ne */

extern char turning_northeast[];  /* Turning northeast */

extern char word_nw[];            /* Word nw */

extern char turning_northwest[];  /* Turning northwest */

extern char word_se[];            /* Word se */

extern char turning_southeast[];  /* Turning southeast */

extern char word_sw[];            /* Word sw */

extern char turning_southwest[];  /* Turning southwest */

extern char rating_poor[];        /* Display label for poor rating */

extern char rating_adequate[];    /* Display label for adequate rating */

extern char rating_good[];        /* Display label for good rating */

extern char rating_superior[];    /* Display label for superior rating */

extern char rating_unknown[];     /* Display label for unknown rating */

extern char quantity_barren[];    /* Quantity barren */

extern char quantity_insignificant[]; /* Quantity insignificant */

extern char quantity_sparse[];    /* Quantity sparse */

extern char quantity_light[];     /* Quantity light */

extern char quantity_moderate[];  /* Quantity moderate */

extern char quantity_heavy[];     /* Quantity heavy */

extern char quantity_vast[];      /* Quantity vast */

extern char quantity_immense[];   /* Quantity immense */

extern char quantity_apocalyptic[]; /* Quantity apocalyptic */

extern char topic_troops[];       /* Help topic for troops */

extern char map_left_border[];    /* Map left border */

extern char map_water[];          /* Map water */

extern char char_format[];        /* Character format */

extern char white_char_format[];  /* White character format */

extern char map_right_border[];   /* Map right border */

extern char word_resources[];     /* Word resources */

extern char word_zone[];          /* Word zone */

extern char target_zone_format[]; /* Target zone format */

extern char zone_format[];        /* Zone format */

extern char bearing_format[];     /* Bearing format */

extern char unknown_model_text[]; /* Shared by cmd_scan and cmd_display */

extern char scan_right_border[];  /* Scan right border */

extern char no_target_text[];     /* Used by cmd_fire_control_report */

extern char no_cover_text[];      /* Used by cmd_fire_control_report */

extern char antimissile_format[]; /* Antimissile format */

extern char troops_format[];      /* Troops format */

extern char no_owner_text[];      /* Used by cmd_survey */

extern char fortified_text[];     /* Used by cmd_survey */

extern char open_field_text[];    /* Used by cmd_survey */

extern char strategic_text[];     /* Used by cmd_survey */

extern char normal_attack_text[]; /* Used by cmd_survey */

/* String declarations above refer to original DGROUP storage (NE segment 14).
 * Define CT06_ONLY to the function ID in build/part06/function_ids.json for
 * isolated compilation. This preserves the original five-byte far call sites;
 * the validation driver applies and checks TLINK's same-segment call rewrite.
 * Local optimization pragmas recover observed expression reuse while the
 * compiler command retains -c -ml -2 -O1 -Z- -W-.
 */

/* 0007:1459: set speed after validating the numeric command argument. */
#if !defined(CT06_ONLY) || CT06_ONLY == 1
/* Handle the VELOCITY command. */
void far _loadds cmd_velocity(void)
{
    int speed;                    /* Shared by create_mechanoid and damage_component */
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
#endif

/* 0007:15ce: named compass headings. */
#if !defined(CT06_ONLY) || CT06_ONLY == 2
/* Handle the HEADING command. */
void far _loadds cmd_heading(void)
{
    if (current_session->tank->chassis_damage > 0)
        prfmsg(CHASDAMG, chassis_types[current_session->tank->chassis].name);
    else if (sameas(margv[0], word_n)) {
        current_session->tank->new_heading = 0;
        prf(turning_north);
    } else if (sameas(margv[0], word_s)) {
        current_session->tank->new_heading = 180;
        prf(turning_south);
    } else if (sameas(margv[0], word_e)) {
        current_session->tank->new_heading = 90;
        prf(turning_east);
    } else if (sameas(margv[0], word_w)) {
        current_session->tank->new_heading = 270;
        prf(turning_west);
    } else if (sameas(margv[0], word_ne)) {
        current_session->tank->new_heading = 45;
        prf(turning_northeast);
    } else if (sameas(margv[0], word_nw)) {
        current_session->tank->new_heading = 315;
        prf(turning_northwest);
    } else if (sameas(margv[0], word_se)) {
        current_session->tank->new_heading = 135;
        prf(turning_southeast);
    } else if (sameas(margv[0], word_sw)) {
        current_session->tank->new_heading = 225;
        prf(turning_southwest);
    }
    send_to_channel(usrnum);
}
#endif

/* 0007:1809: set the destination coordinates. */
#if !defined(CT06_ONLY) || CT06_ONLY == 3
/* Handle the JUMP command. */
void far _loadds cmd_jump(void)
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
#endif

/* 0007:2340: four-level equipment rating (followed by its switch table). */
#if !defined(CT06_ONLY) || CT06_ONLY == 4
/* Choose the description for a rating. */
char far * far _loadds rating_text(int value)
{
    char far *description;        /* Description */
    switch (value) {
    case 0: description = rating_poor; break;
    case 1: description = rating_adequate; break;
    case 2: description = rating_good; break;
    case 3: description = rating_superior; break;
    default: description = rating_unknown; break;
    }
    return description;
}
#endif

/* 0007:239a: percentage condition. */
#if !defined(CT06_ONLY) || CT06_ONLY == 5
/* Choose the description for a percentage. */
char far * far _loadds percent_text(int value)
{
    char far *description;        /* Description */
    if (value < 26) description = rating_poor;
    else if (value < 51) description = rating_adequate;
    else if (value < 76) description = rating_good;
    else description = rating_superior;
    return description;
}
#endif

/* 0007:23e5: experience description, using signed long thresholds. */
#if !defined(CT06_ONLY) || CT06_ONLY == 6
/* Choose the description for a quantity. */
char far * far _loadds quantity_text(long value)
{
    char far *description;        /* Description */
    if (value == 0L) description = quantity_barren;
    else if (value < 1000L) description = quantity_insignificant;
    else if (value < 10000L) description = quantity_sparse;
    else if (value < 50000L) description = quantity_light;
    else if (value < 100000L) description = quantity_moderate;
    else if (value < 500000L) description = quantity_heavy;
    else if (value < 1000000L) description = quantity_vast;
    else if (value < 10000000L) description = quantity_immense;
    else description = quantity_apocalyptic;
    return description;
}
#endif

/* 0007:278e: queue a relative turn. */
#if !defined(CT06_ONLY) || CT06_ONLY == 7
/* Aim the weapons along a bearing. */
void far _loadds target_bearing(void)
{
    int turn;                     /* Result from atol */
    if ((turn = atol(margv[1])) < -180 || turn > 180)
        prfmsg(TARGIDIR);
    else {
        current_session->target_type = 3;
        current_session->target = turn;
        prfmsg(TARGSETD, turn);
    }
    send_to_channel(usrnum);
}
#endif

/* 0007:24c5: dispatch weapon commands. */
#if !defined(CT06_ONLY) || CT06_ONLY == 8
/* Keep expression reuse enabled for this routine. */
#pragma option -O2 -Os -Z-
/* Handle the TARGET command. */
void far _loadds cmd_target(void)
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
    } else if (sameas(margv[1], topic_troops))
        target_troops();
    else if (sameas(margv[1], word_resources))
        target_resources();
    else if (sameas(margv[1], word_zone))
        target_zone();
    else
        target_tank();
}
#endif

/* 0007:261d: select another player as a weapon target. */
#if !defined(CT06_ONLY) || CT06_ONLY == 9
/* Select another tank as the weapon target. */
void far _loadds target_tank(void)
{
    int distance;                 /* Result from tank_distance */
    find_session_by_letter(margv[1]);
    if (othusn == -1)
        prfmsg(NOTHERE);
    else if (othusn == usrnum)
        prfmsg(TARGNOTU);
    else if (other_session->tank->systems[3].flags & 2)
        prfmsg(TARGECMO, other_session->tank->name);
    else if (rand() % 101 > fire_control_types[current_session->tank->fire_control].accuracy)
        prfmsg(TARGFAIL);
    else {
        distance = tank_distance(current_session->tank, other_session->tank);
        if (fire_control_types[current_session->tank->fire_control].target_range < distance)
            prfmsg(TARGEOSR);
        else {
            current_session->target_type = 2;
            current_session->target = othusn;
            prfmsg(TARGSETA, margv[1]);
        }
    }
    send_to_channel(usrnum);
}
#endif

/* 0007:18cc: construct and print the local tactical map. */
#if !defined(CT06_ONLY) || CT06_ONLY == 10
#pragma option -Og
/* Handle the MAP command. */
void far _loadds cmd_map(void)
{
    int column, row, i;           /* Column, Vertical map coordinate */
    int previous, old, terrain;   /* Previous, Old, Terrain */
    Session far *player;          /* Player */
    setbtv(province_db);
    province_key[0] = current_session->tank->prov_row;
    province_key[1] = current_session->tank->prov_col;
    if (!obtbtv(current_session->province, province_key, 0, 5)) {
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
            prf(map_left_border);
            for (column = 0; column < 30; ++column) {
                terrain = map_cells[row * 30 + column];
                if (terrain < 7) {
                    old = previous;
                    previous = terrain;
                    if (terrain != old) prf(terrain_types[terrain].color);
                    if (terrain_types[terrain].symbol == '~')
                        prf(map_water);
                    else
                        prf(char_format, terrain_types[terrain].symbol);
                } else {
                    prf(white_char_format, map_cells[row * 30 + column]);
                    previous = -1;
                }
            }
            prf(map_right_border);
        }
    } else {
        for (row = 0; row < 15; ++row) {
            prf(map_left_border);
            for (column = 0; column < 30; ++column) {
                terrain = map_cells[row * 30 + column];
                if (terrain < 7) {
                    if (terrain_types[terrain].symbol == '~')
                        prf(map_water);
                    else
                        prf(char_format, terrain_types[terrain].symbol);
                } else
                    prf(char_format, map_cells[row * 30 + column]);
            }
            prf(map_right_border);
        }
    }
    prfmsg(BOXBOT);
    send_to_channel(usrnum);
}
#endif

/* 0007:3033: describe population detected at the current map location. */
#if !defined(CT06_ONLY) || CT06_ONLY == 11
/* Describe defenders. */
void far _loadds describe_defenders(void)
{
    long population;              /* Population */
    if (current_session->province->buildings[current_session->tank->zone_row * 30 + current_session->tank->zone_col] & 1)
        population = current_session->province->troops;
    else
        population = current_session->province->army_troops;
    if (current_session->province->orders & 1) {
        if (population == 0L) prfmsg(ATKFRT1);
        else if (population < 1000L) prfmsg(ATKFRT2);
        else if (population < 10000L) prfmsg(ATKFRT3);
        else if (population < 50000L) prfmsg(ATKFRT4);
        else if (population < 100000L) prfmsg(ATKFRT5);
        else if (population < 500000L) prfmsg(ATKFRT6);
        else if (population < 1000000L) prfmsg(ATKFRT7);
        else prfmsg(ATKFRT8);
    } else {
        if (population == 0L) prfmsg(ATKFLD1);
        else if (population < 1000L) prfmsg(ATKFLD2);
        else if (population < 10000L) prfmsg(ATKFLD3);
        else if (population < 50000L) prfmsg(ATKFLD4);
        else if (population < 100000L) prfmsg(ATKFLD5);
        else if (population < 500000L) prfmsg(ATKFLD6);
        else if (population < 1000000L) prfmsg(ATKFLD7);
        else prfmsg(ATKFLD8);
    }
}
#endif

/* 0007:3784: list bearings and distances of active players. */
#if !defined(CT06_ONLY) || CT06_ONLY == 12
/* Handle the LONG RANGE SCAN command. */
void far _loadds cmd_long_range_scan(void)
{
    int i;
    Session far *player;          /* Player */
    int distance, bearing;        /* Result from tank_distance, Result from tank_bearing */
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
#endif

/* 0007:38ae: validate the requested number of scans. */
#if !defined(CT06_ONLY) || CT06_ONLY == 13
/* Handle the SHORT RANGE SCAN command. */
void far _loadds cmd_short_range_scan(void)
{
    int count;                    /* Result from atol */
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
    } else count = 1;
    if (current_session->tank->fire_control_damage > 0)
        prfmsg(FIREDAMG, fire_control_types[current_session->tank->fire_control].name);
    else {
        prfmsg(SRSHEAD, count);
        draw_short_range_scan(count);
    }
    send_to_channel(usrnum);
}
#endif

/* 0007:31fb: report another player's aiming direction. */
#if !defined(CT06_ONLY) || CT06_ONLY == 14
/* Handle the SIGHT command. */
void far _loadds cmd_sight(void)
{
    int bearing, distance;        /* Result from tank_bearing, Result from tank_distance */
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
        prfmsg(102, other_session->tank->systems[4].value, other_session->tank->speed,
               heading_name(other_session->tank->heading));
    else
        prfmsg(102, bearing, other_session->tank->speed,
               heading_name(other_session->tank->heading));
    send_to_channel(usrnum);
}
#endif

/* 0007:27ff: set an explicitly addressed destination for a weapon. */
#if !defined(CT06_ONLY) || CT06_ONLY == 15
#pragma option -Og
/* Aim the weapons at a zone. */
void far _loadds target_zone(void)
{
    if (margc != 6) {
        prfmsg(HELPTRG2);
        send_to_channel(usrnum);
        return;
    }
    if (isdigit((unsigned char)*margv[2]) &&
        isdigit((unsigned char)*margv[3]) &&
        isdigit((unsigned char)*margv[4]) &&
        isdigit((unsigned char)*margv[5])) {
        current_session->aim_prov_row = atol(margv[2]);
        current_session->aim_prov_col = atol(margv[3]);
        current_session->aim_zone_row = atol(margv[4]);
        current_session->aim_zone_col = atol(margv[5]);
    } else {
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
        sprintf(scratch_text, target_zone_format, current_session->aim_prov_row, current_session->aim_prov_col,
                current_session->aim_zone_row, current_session->aim_zone_col);
        prfmsg(TARGSETA, scratch_text);
    }
    send_to_channel(usrnum);
}
#endif

/* 0007:2a83: change the population policy at a controlled location. */
#if !defined(CT06_ONLY) || CT06_ONLY == 16
/* Select the province troops as the weapon target. */
void far _loadds target_troops(void)
{
    if (!strncmp(current_session->province->owner, usaptr->userid, 30)) {
        prfmsg(ATKNOTU);
        send_to_channel(usrnum);
        return;
    }
    if ((current_session->province->buildings[current_session->tank->zone_row * 30 + current_session->tank->zone_col] & 1) ||
        (current_session->province->buildings[current_session->tank->zone_row * 30 + current_session->tank->zone_col] & 2)) {
        current_session->target_type = 4;
        current_session->flags |= 0x20;
        current_session->flags &= ~0x10;
        setbtv(province_db);
        province_key[0] = current_session->tank->prov_row;
        province_key[1] = current_session->tank->prov_col;
        obtbtv(current_session->province, province_key, 0, 5);
        current_session->province->army_troops = current_session->province->troops -
            (current_session->province->guard_percent * percent_fraction * current_session->province->troops);
        current_session->province->guard_troops = current_session->province->troops - current_session->province->army_troops;
        prfmsg(ATKTRG1);
        describe_defenders();
        send_to_channel(usrnum);
        updbtv(current_session->province);
        prfmsg(ATKHELP, current_session->province->row, current_session->province->col);
        send_to_user(current_session->province->owner);
    } else {
        prfmsg(ATKNTHER);
        send_to_channel(usrnum);
    }
}
#endif

/* 0007:2d69: change the population policy at a controlled location. */
#if !defined(CT06_ONLY) || CT06_ONLY == 17
/* Select province resources as the weapon target. */
void far _loadds target_resources(void)
{
    if (!strncmp(current_session->province->owner, usaptr->userid, 30)) {
        prfmsg(ATKNOTU);
        send_to_channel(usrnum);
        return;
    }
    if ((current_session->province->buildings[current_session->tank->zone_row * 30 + current_session->tank->zone_col] & 1) ||
        (current_session->province->buildings[current_session->tank->zone_row * 30 + current_session->tank->zone_col] & 2)) {
        current_session->target_type = 5;
        current_session->flags &= ~0x20;
        current_session->flags |= 0x10;
        setbtv(province_db);
        province_key[0] = current_session->tank->prov_row;
        province_key[1] = current_session->tank->prov_col;
        obtbtv(current_session->province, province_key, 0, 5);
        current_session->province->army_troops = current_session->province->troops -
            (current_session->province->guard_percent * percent_fraction * current_session->province->troops);
        current_session->province->guard_troops = current_session->province->troops - current_session->province->army_troops;
        prfmsg(ATKTRG2);
        describe_defenders();
        send_to_channel(usrnum);
        prfmsg(ATKHELP, current_session->province->row, current_session->province->col);
        send_to_user(current_session->province->owner);
    } else {
        prfmsg(ATKNTHER);
        send_to_channel(usrnum);
    }
}
#endif

/* 0007:399c: produce a scaled radar display. */
#if !defined(CT06_ONLY) || CT06_ONLY == 18
/* Draw short range scan. */
void far _loadds draw_short_range_scan(int scale)
{
    int row, column, i;           /* Vertical map coordinate, Column */
    Session far *player;          /* Player */
    int width, delta_x, x_step, origin_x; /* Horizontal extent, Delta x, X step, Origin x */
    int height, delta_y, y_step, origin_y; /* Vertical extent, Delta y, Y step, Origin y */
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
    origin_x = current_session->tank->prov_col * 30 + current_session->tank->zone_col;
    origin_y = current_session->tank->prov_row * 15 + current_session->tank->zone_row;
    for (i = 0, player = sessions; i < nterms + mechanoid_count; ++i, ++player) {
        if (player->flags & 1) {
            delta_x = player->tank->prov_col * 30 + player->tank->zone_col - origin_x;
            delta_y = player->tank->prov_row * 15 + player->tank->zone_row - origin_y;
            row = delta_x / x_step + 15;
            scale = delta_y / y_step + 7;
            if (row < 30 && row > 0 && scale < 15 && scale > 0 && !(player->tank->flags & 1))
                cells[scale * 30 + row] = player->letter;
        }
    }
    prfmsg(BOXTOP);
    row = 0;
    do {
        prf(map_left_border);
        column = 0;
        do {
            prf(char_format, cells[row * 30 + column]);
            ++column;
        } while (column < 30);
        prf(scan_right_border);
        ++row;
    } while (row < 15);
    prfmsg(BOXBOT);
}
#endif

/* 0007:3b82: list the current vehicle's installed equipment. */
#if !defined(CT06_ONLY) || CT06_ONLY == 19
/* Keep expression reuse enabled for this routine. */
#pragma option -O2 -Os -Z-
/* Handle the DISPLAY command. */
void far _loadds cmd_display(void)
{
    int i;
    prfmsg(DISPAFV, current_session->tank->name, current_session->account, current_session->tank->kills,
           current_session->tank->model == -1 ? unknown_model_text : tank_models[current_session->tank->model].name,
           hull_types[current_session->tank->hull].name,
           armor_types[current_session->tank->armor].name,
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
#endif

/* 0007:3d8b: describe the queued weapon command and mount readiness. */
#if !defined(CT06_ONLY) || CT06_ONLY == 20
/* Keep expression reuse enabled for this routine. */
#pragma option -O2 -Os -Z-
/* Handle the FIRE CONTROL REPORT command. */
void far _loadds cmd_fire_control_report(void)
{
    int i, terrain;               /* Terrain */
    setmem(scratch_text, 80, 0);
    if (current_session->target_type == 1) {
        sprintf(scratch_text, no_target_text);
        prfmsg(FCR1A, scratch_text, no_cover_text, 0);
    } else if (current_session->target_type == 2) {
        other_session = sessions + current_session->target;
        terrain = other_session->province->terrain[other_session->tank->zone_row * 30 + other_session->tank->zone_col];
        sprintf(scratch_text, char_format, other_session->letter);
        prfmsg(FCR1A, scratch_text, terrain_types[terrain].name,
               terrain_cover(other_session));
    } else if (current_session->target_type == 3) {
        sprintf(scratch_text, bearing_format, current_session->target);
        prfmsg(FCR1B, scratch_text);
    } else if (current_session->target_type == 6) {
        sprintf(scratch_text, zone_format, current_session->aim_prov_row, current_session->aim_prov_col,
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
#endif

/* 0007:40fd: report system repair state and hull damage. */
#if !defined(CT06_ONLY) || CT06_ONLY == 21
/* Keep expression reuse enabled for this routine. */
#pragma option -O2 -Os -Z-
/* Handle the DAMAGE REPORT command. */
void far _loadds cmd_damage_report(void)
{
    int i, damage;                /* Base damage per hit */
    prfmsg(DCRHEAD);
    prfmsg(DCRHEAD2);
    i = 0;
    do {
        if (current_session->tank->systems[i].flags & 1) {
            setmem(scratch_text, 80, 0);
            if (i == 2)
                sprintf(scratch_text, antimissile_format,
                        heat_text(current_session->tank->systems[i].value),
                        current_session->tank->systems[i].counter);
            if (current_session->tank->systems[i].damage > 0)
                prfmsg(DCRDMGD, system_types[i].code,
                       damage_text(current_session->tank->systems[i].damage),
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
    damage = (double)current_session->tank->damage / current_session->tank->max_damage * hundred_percent;
    prfmsg(DCRHULL, 100 - damage);
    send_to_channel(usrnum);
}
#endif

/* 0007:33bb: inspect a visible player's vehicle. */
#if !defined(CT06_ONLY) || CT06_ONLY == 22
/* Handle the SCAN command. */
void far _loadds cmd_scan(void)
{
    int distance, bearing, damage; /* Distance, Bearing, Base damage per hit */
    if (margc != 2 || !isalpha((unsigned char)*margv[1])) {
        prfmsg(HELPSCAN); send_to_channel(usrnum); return;
    }
    if (current_session->tank->fire_control_damage > 0) {
        prfmsg(FIREDAMG, fire_control_types[current_session->tank->fire_control].name);
        send_to_channel(usrnum); return;
    }
    if (current_session->tank->systems[3].flags & 2) {
        prfmsg(SCANECMU); send_to_channel(usrnum); return;
    }
    find_session_by_letter(margv[1]);
    if (othusn < 0 || (other_session->tank->flags & 1) || (other_session->tank->flags & 1)) {
        prfmsg(NOTHERE); send_to_channel(usrnum); return;
    }
    if (other_session->tank->systems[3].flags & 2) {
        prfmsg(SCANECMO, other_session->tank->name); send_to_channel(usrnum); return;
    }
    if (other_session->tank->systems[4].flags & 2) {
        other_session->tank->systems[4].flags &= ~2;
        prfmsg(HOLOGONE); send_to_channel(othusn);
    }
    distance = tank_distance(current_session->tank, other_session->tank);
    bearing = tank_bearing(current_session->tank, other_session->tank);
    if (fire_control_types[current_session->tank->fire_control].target_range < distance) {
        prfmsg(TARGEOSR); send_to_channel(usrnum); return;
    }
    prfmsg(SCANNED, current_session->tank->name);
    send_to_channel(othusn);
    clrprf();
    damage = (double)other_session->tank->damage / other_session->tank->max_damage * hundred_percent;
    prfmsg(97, other_session->tank->name, other_session->account, other_session->tank->kills,
           other_session->tank->model == -1 ? unknown_model_text : tank_models[other_session->tank->model].name,
           bearing, hull_types[other_session->tank->hull].name, other_session->tank->speed,
           armor_types[other_session->tank->armor].name,
           heading_name(other_session->tank->heading), chassis_types[other_session->tank->chassis].name,
           distance, damage);
    send_to_channel(usrnum);
}
#endif
/* 0007:1c74: show detailed or public information for a map location. */
#if !defined(CT06_ONLY) || CT06_ONLY == 23
/* Handle the SURVEY command. */
void far _loadds cmd_survey(void)
{
    int relation, percentage;     /* Result from strncmp, Percentage */
    long friendly, other;         /* Friendly, Other */
    setbtv(province_db);
    province_key[0] = current_session->tank->prov_row;
    province_key[1] = current_session->tank->prov_col;
    if (!obtbtv(current_session->province, province_key, 0, 5)) {
        prfmsg(MAPERROR);
        return;
    }
    relation = strncmp(current_session->province->owner, usaptr->userid, 30);
    if (relation == 0) {
        percentage = (double)current_session->province->minerals / minerals_per_nuke * hundred_percent;
        friendly = current_session->province->troops -
            (current_session->province->guard_percent * percent_fraction * current_session->province->troops);
        sprintf(scratch_text, troops_format, format_number(friendly));
        other = current_session->province->troops - friendly;
        sprintf(scratch_text2, troops_format, format_number(other));
        prfmsg(SURVEY1, current_session->province->row, current_session->province->col, current_session->province->name,
            current_session->province->owner[0] == 0 ? no_owner_text : current_session->province->owner,
            format_number(current_session->province->population), format_number(current_session->province->troops),
            format_number(current_session->province->max_troops), current_session->province->growth_rate,
            current_session->province->levy_rate, current_session->province->tax_rate,
            format_number(tax_revenue(current_session->province->population, current_session->province->tax_rate)),
            current_session->province->nukes, percentage, current_session->province->guard_percent, scratch_text2,
            current_session->province->orders & 1 ? fortified_text : open_field_text,
            100 - current_session->province->guard_percent, scratch_text,
            current_session->province->orders & 2 ? strategic_text : normal_attack_text,
            rating_text(current_session->province->loyalty), current_session->province->farming_labor,
            rating_text(current_session->province->grain_quality), current_session->province->grain,
            rating_text(current_session->province->education), current_session->province->refining_labor,
            rating_text(current_session->province->oil_quality), current_session->province->oil,
            rating_text(current_session->province->aggression), current_session->province->mining_labor,
            rating_text(current_session->province->mineral_quality), current_session->province->minerals);
    } else {
        prfmsg(SURVEY2, current_session->province->row, current_session->province->col, current_session->province->name,
            current_session->province->owner[0] == 0 ? no_owner_text : current_session->province->owner,
            quantity_text(current_session->province->population), quantity_text(current_session->province->troops),
            rating_text(current_session->province->loyalty), percent_text(current_session->province->farming_labor),
            rating_text(current_session->province->grain_quality),
            rating_text(current_session->province->education), percent_text(current_session->province->refining_labor),
            rating_text(current_session->province->oil_quality),
            rating_text(current_session->province->aggression), percent_text(current_session->province->mining_labor),
            rating_text(current_session->province->mineral_quality));
    }
    send_to_channel(usrnum);
}
#endif

