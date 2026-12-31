extern unsigned char armors[];
extern unsigned char ct_cloak[];
extern unsigned char ct_current[];
extern unsigned char ct_extra_sessions[];
extern unsigned char ct_messages[];
extern unsigned char ct_ams_intercept_chance[];
extern unsigned char ct_hunt_gang_up[];
extern unsigned char ct_hunt_minimum_kills[];
extern unsigned char ct_hunt_range[];
extern unsigned char ct_other[];
extern unsigned char ct_sessions[];
extern unsigned char ct_skills[];
extern unsigned char ct_weapons[];
extern unsigned char ct_world_size[];
extern unsigned char weapon_count[];
#include "CODE_ALIASES.H"
#include "IMPORT_ALIASES.H"
#define PART04_SEG 6
/* NT message index shift applied. */
/* NT PORT DRAFT: verify each function before accepting it.
 * DOS provenance: part04.c; see analysis/input-fingerprints.json. */
/* Cybertank shard part04. Layout names describe recovered fields.
 * Reproduce with: python build/part04/verify.py
 * Compile subsets: PART04_SEG=5; PART04_SEG=6; and
 * PART04_SEG=5 with PART04_SWITCH_ONLY. See the isolated stage driver for
 * earlier-segment helper definitions needed by Borland local-call selection.
 * Base flags: -c -ml -2 -O1 -Z- -W-; local optimization pragmas below are
 * required by the observed register and switch-selector code generation.
 */
#include "common.h"
#include "INFCTMSG.H"
#ifndef PART04_SEG
#define PART04_SEG 5
#endif
#pragma pack(4)
typedef struct {
    short /* +0x00 */ row, /* +0x02 */ col;
    char /* +0x04 */ owner[30], /* +0x22 */ name[30];
    unsigned char /* +0x40 */ terrain[15][30], /* +0x202 */ buildings[15][30];
} P4Map;
typedef struct { int /* +0x00 */ flags, /* +0x04 */ type, /* +0x08 */ damage, /* +0x0C */ reload_time, /* +0x10 */ load_timer, /* +0x14 */ ammo; } P4Equipment;
typedef struct {
    char /* +0x00 */ userid[30];
    short /* +0x1E */ id;
    char /* +0x20 */ name[30];
    short /* +0x3E */ model, /* +0x40 */ hull, /* +0x42 */ chassis, /* +0x44 */ chassis_damage, /* +0x46 */ fire_control, /* +0x48 */ fire_control_damage, /* +0x4A */ armor;
    short /* +0x4C */ heading, /* +0x4E */ new_heading, /* +0x50 */ top_speed, /* +0x52 */ terrain_limit, /* +0x54 */ speed, /* +0x56 */ new_speed;
    short /* +0x58 */ prov_row, /* +0x5A */ prov_col, /* +0x5C */ zone_row, /* +0x5E */ zone_col;
    short /* +0x60 */ max_damage, /* +0x62 */ damage, /* +0x64 */ kills, /* +0x66 */ flags;
    P4Equipment /* +0x68 */ weapons[10], /* +0x158 */ systems[10];
} P4Position;
typedef struct {
    int /* +0x00 */ type, /* +0x04 */ target, /* +0x08 */ countdown;
} P4Shot;
typedef struct {
    int /* +0x00 */ type, /* +0x04 */ prov_row, /* +0x08 */ prov_col, /* +0x0C */ zone_row, /* +0x10 */ zone_col, /* +0x14 */ countdown;
} P4AreaShot;
typedef struct {
    char /* +0x00 */ userid[30];
    long /* +0x20 */ score, /* +0x24 */ ruler_score, /* +0x28 */ combat_score, /* +0x2C */ cash;
    short /* +0x30 */ kills;
    long /* +0x34 */ population;
    short /* +0x38 */ flags, /* +0x3A */ last_tank_id;
    char /* +0x3C */ nation[1];
} P4Profile;
typedef struct {
    short /* +0x00 */ channel;
    char /* +0x02 */ letter;
    int /* +0x04 */ flags, /* +0x08 */ encrypt_key, /* +0x0C */ target, /* +0x10 */ target_type;
    int /* +0x14 */ aim_prov_row, /* +0x18 */ aim_prov_col, /* +0x1C */ aim_zone_row, /* +0x20 */ aim_zone_col;
    int /* +0x24 */ last_attacker, /* +0x28 */ self_destruct, /* +0x2C */ combat_timer;
    P4Shot /* +0x30 */ incoming[10];
    P4AreaShot /* +0xA8 */ outgoing[10];
    P4Profile * /* +0x198 */ account;
    P4Map * /* +0x19C */ province;
    P4Position * /* +0x1A0 */ tank;
} P4Actor;
typedef struct {
    char * /* +0x00 */ name;
    void (* /* +0x04 */ fire)(void);
    void (* /* +0x08 */ impact)(int, int, int, int, int, int);
    int /* +0x0C */ max_ammo, /* +0x10 */ range, /* +0x14 */ reload_time, /* +0x18 */ speed, /* +0x1C */ blast_radius, /* +0x20 */ flags, /* +0x24 */ damage;
    long /* +0x28 */ price;
} P4Weapon;
typedef struct {
    char * /* +0x00 */ code, * /* +0x04 */ name;
    int /* +0x08 */ timer, /* +0x0C */ counter, /* +0x10 */ unk_0x10;
    long /* +0x14 */ price;
} P4System;
typedef struct { char * /* +0x00 */ name; int /* +0x04 */ terrain_limit, /* +0x08 */ top_speed; long /* +0x0C */ price; } P4Engine;
typedef struct {
    char * /* +0x00 */ name;
    int /* +0x04 */ accuracy, /* +0x08 */ target_range, /* +0x0C */ sight_range, /* +0x10 */ reliability;
    long /* +0x14 */ price;
} P4Drive;
#pragma pack()
extern P4Actor  *  p4_current;
extern char p4_north[];
extern char p4_northeast[];
extern char p4_east[];
extern char p4_southeast[];
extern char p4_south[];
extern char p4_southwest[];
extern char p4_west[];
extern char p4_northwest[];
extern char p4_unknown[];
extern char p4_effortlessly[];
extern char p4_handily[];
extern char p4_defeated[];
extern char p4_narrowly[];
extern char p4_barely[];
extern char p4_easily[];
extern char p4_miraculously[];
extern int  p4_map_height;
extern int  p4_weapon_count;
extern int  p4_deflection;
extern char p4_direct_error[];
extern char p4_area_error[];
extern char p4_dispatch_error[];
void   send_to_others_in_province(int x,int y);
extern int  p4_npcs;
extern P4Actor  *  p4_actors;
extern void  *  p4_messages;
extern P4Weapon  p4_weapons[];
extern P4System  p4_systems[];
#pragma pack(4)
typedef struct {
    unsigned char /* +0x00 */ symbol;
    char * /* +0x04 */ name;
    int /* +0x08 */ cover;
    char * /* +0x0C */ color;
} P4Terrain;
#pragma pack()
extern P4Terrain  p4_terrains[];
#pragma pack(4)
typedef struct {
    char * /* +0x00 */ name;
    int /* +0x04 */ hull, /* +0x08 */ chassis, /* +0x0C */ fire_control, /* +0x10 */ armor;
    int /* +0x14 */ weapons[10], /* +0x3C */ systems[10];
    long /* +0x64 */ price;
    int /* +0x68 */ spawn_chance, /* +0x6C */ kill_score;
} P4Model;
#pragma pack()
extern P4Model  p4_models[];
extern FILE  *  p4_log;
extern void  *  p4_tank_db;
extern char p4_combat_line[];
extern char p4_province_format[];
extern char p4_string_format[];
extern char p4_guard_line[];
extern char p4_army_line[];
extern char  p4_province_buffer[];
extern struct user  *  p4_bbs_users;
void   create_mechanoid(int channel);
char  *   victory_text(int strength,int resistance);
int   load_province(int x,int y);
extern P4Engine  p4_engines[];
extern P4Drive  p4_drives[];
extern int  p4_shield_absorption;
extern int  p4_armor_absorption;
void   destroy_tank(P4Actor  *actor);
void   damage_component(P4Actor  *actor,int damage);
extern void  *  p4_province_db;
extern short p4_key[2];
extern char p4_db_error[];
extern char p4_armor_name[];
void   repair_tank(void);
void   run_antimissile(void);
void   run_hologram(void);
void   count_down_self_destruct(void);
void   repair_tick(void);
void   movement_tick(void);
void   turn_tank(void);
void   change_speed(void);
void   move_tank(void);
void   weapons_tick(void);
void   reload_weapons(void);
void   advance_incoming(void);
void   advance_outgoing(void);
char  *   heading_name(int heading);
int   zone_bearing(int x1,int y1,int x2,int y2);
void   send_to_channel(int channel);
#if PART04_SEG == 5
#if 1
/* 0005:072e */
#ifdef CT_BUILD_tank_bearing
/* Tank bearing.
 * Original address: 0x0040679C.
 */
int   tank_bearing(CtPosition  *a,CtPosition  *b)
{
    int result;
    result=zone_bearing(a->prov_col*30+a->zone_col,
        p4_map_height*15-(a->prov_row*15+a->zone_row),
        b->prov_col*30+b->zone_col,
        p4_map_height*15-(b->prov_row*15+b->zone_row));
    return result;
}
#else
int   tank_bearing(CtPosition  *a,CtPosition  *b);
#endif
/* 0005:07a8: signed bearing from the positive vertical axis. */
#ifdef CT_BUILD_zone_bearing
/* Signed bearing from the positive vertical axis.
 * Original address: 0x00406811.
 */
int   zone_bearing(int x1,int y1,int x2,int y2)
{
    int result;
    int dx=x2-x1,dy=y2-y1;
    double distance,ratio,angle;
    distance=sqrt(pow(dx,2.0)+pow(dy,2.0));
    if(distance==0) return 0;
    ratio=dx/distance;
    angle=asin(ratio)*180.0/3.14159263;
    if(dx>=0 && dy>=0) angle=angle;
    else if(dx>=0 && dy<0) angle=180.0-angle;
    else if(dx<0 && dy>=0) angle=angle;
    else if(dx<0 && dy<0) angle=-(180.0+angle);
    result=angle;
    return result;
}
#else
int   zone_bearing(int x1,int y1,int x2,int y2);
#endif
#endif
#if 1
/* Copy propagation removes the switch selector temporary in this routine. */
/* 0005:08d2 */
#ifdef CT_BUILD_heading_name
/* Heading name.
 * Original address: 0x0040692D.
 */
char  *   heading_name(int heading)
{
    char  *name;
    switch(heading) {
    case 0:name=p4_north;break;
    case 45:name=p4_northeast;break;
    case 90:name=p4_east;break;
    case 135:name=p4_southeast;break;
    case 180:name=p4_south;break;
    case 225:name=p4_southwest;break;
    case 270:name=p4_west;break;
    case 315:name=p4_northwest;break;
    default:name=p4_unknown;break;
    }
    return name;
}
#else
char  *   heading_name(int heading);
#endif
#endif
#if 1
/* 0005:0976: round signed degrees to the eight compass headings. */
#ifdef CT_BUILD_nearest_heading
/* Round signed degrees to the eight compass headings.
 * Original address: 0x004069A4.
 */
int   nearest_heading(int angle)
{
    if(angle>=0) {
        if(angle<22) return 0;
        else if(angle<67) return 45;
        else if(angle<112) return 90;
        else if(angle<157) return 135;
        else return 180;
    } else {
        if(angle>-22) return 0;
        if(angle>-68) return 315;
        if(angle>-112) return 270;
        if(angle>-158) return 225;
    }
    return 180;
}
#else
int   nearest_heading(int angle);
#endif
/* 0005:09d8 */
#ifdef CT_BUILD_count_buildings
/* Count buildings.
 * Original address: 0x00406A1A.
 */
int   count_buildings(int mask)
{
    int count=0,row,column;
    for(row=0;row<15;row++)
        for(column=0;column<30;column++)
            if(mask & p4_current->province->buildings[row][column]) count++;
    return count;
}
#else
int   count_buildings(int mask);
#endif
/* 0005:0a1f */
#ifdef CT_BUILD_terrain_cover
/* Look up the cover provided by this terrain.
 * Original address: 0x00406A5F.
 */
int terrain_cover(CtActor  *actor)
{
    int terrain,result;
    terrain=actor->province->terrain[actor->tank->zone_row*30+actor->tank->zone_col];
    result=ct_terrain[terrain].cover;
    return result;
}
#else
int terrain_cover(CtActor  *actor);
#endif
/* 0005:0a74 */
#ifdef CT_BUILD_in_neutral_zone
/* Test whether this province is the neutral zone.
 * Original address: 0x00406A9A.
 */
int in_neutral_zone(CtActor  *actor)
{
    if(ct_target_enabled && actor->tank->prov_row==ct_target_x &&
       actor->tank->prov_col==ct_target_y) return 1;
    return 0;
}
#else
int in_neutral_zone(CtActor  *actor);
#endif
/* 0005:0ac4 */
#ifdef CT_BUILD_damage_tank
/* Damage tank.
 * Original address: 0x00406AD8.
 */
void   damage_tank(P4Actor  *actor,int damage,int attacker)
{
    if(actor->channel>nterms && attacker>=0 && attacker<nterms) {
        actor->target=attacker;
        actor->target_type=2;
    }
    if(actor->tank->systems[0].flags&2) {
        if(damage<=p4_shield_absorption) { prfmsg(SCRSOME); send_to_channel(actor->channel); return; }
        prfmsg(SHIALL);
        send_to_channel(actor->channel);
        damage-=p4_shield_absorption;
    }
    if(actor->tank->systems[1].flags&2) {
        if(damage<=p4_armor_absorption) { prfmsg(HESIMUN); send_to_channel(actor->channel); return; }
        prfmsg(SCRALL);
        send_to_channel(actor->channel);
        damage-=p4_armor_absorption;
    }
    actor->tank->damage=actor->tank->damage+damage;
    if(actor->channel!=attacker) actor->last_attacker=attacker;
    if(actor->tank->damage>actor->tank->max_damage) destroy_tank(actor);
    else if(rand()%101<=damage) {
        damage_component(actor,damage);
        send_to_channel(actor->channel);
    }
}
#else
void   damage_tank(P4Actor  *actor,int damage,int attacker);
#endif
/* 0005:0c0f */
#ifdef CT_BUILD_damage_component
/* Damage component.
 * Original address: 0x00406BFE.
 */
void   damage_component(P4Actor  *actor,int damage)
{
    int slot;
    int roll=rand()%101;
    if(roll<30) {
        slot=rand()%10;
        if(actor->tank->weapons[slot].flags&1) {
            actor->tank->weapons[slot].damage+=damage;
            if(actor->tank->weapons[slot].damage>30) {
                actor->tank->weapons[slot].flags=4;
                prfmsg(ADDNOPE,p4_weapons[actor->tank->weapons[slot].type].name);
            } else {
                prfmsg(DCRDEST,p4_weapons[actor->tank->weapons[slot].type].name);
                actor->tank->weapons[slot].flags &= ~2;
            }
        } else prfmsg(DCRDAMG);
    } else if(roll<60) {
        slot=rand()%10;
        if(actor->tank->systems[slot].flags&1) {
            actor->tank->systems[slot].damage+=damage;
            if(actor->tank->systems[slot].damage>30) {
                actor->tank->systems[slot].flags=4;
                prfmsg(ADDNOPE,p4_systems[actor->tank->systems[slot].type].name);
            } else {
                prfmsg(DCRDEST,p4_systems[actor->tank->systems[slot].type].name);
                actor->tank->systems[slot].flags &= ~2;
            }
        } else prfmsg(DCRDAMG);
    } else if(roll<80) {
        prfmsg(DCRDEST,p4_engines[actor->tank->chassis].name);
        actor->tank->chassis_damage=damage;
        actor->tank->speed=0;
        actor->tank->new_speed=0;
        actor->tank->heading=actor->tank->new_heading;
    } else if(roll<90) {
        prfmsg(DCRDEST,p4_drives[actor->tank->fire_control].name);
        actor->tank->fire_control_damage=damage;
        actor->target_type=1;
    } else prfmsg(DCRDAMG);
}
#else
void   damage_component(P4Actor  *actor,int damage);
#endif
/* 0005:0e8f: award the attacker and retire the destroyed tank. */
#ifdef CT_BUILD_destroy_tank
/* Award the attacker and retire the destroyed tank.
 * Original address: 0x00406E6D.
 */
void   destroy_tank(P4Actor  *actor)
{
    P4Actor  *attacker;
    volatile int victim;
    long cash,points;
    register int killer;
    victim=actor->channel;
    killer=actor->last_attacker;
    if(killer>=0 && killer<=nterms+p4_npcs && (p4_actors[killer].flags&1)) {
        attacker=&p4_actors[killer];
        attacker->tank->kills++;
        attacker->account->kills++;
        if(nterms<=victim) points=p4_models[actor->tank->model].kill_score;
        else points=p4_models[actor->tank->model].kill_score+actor->account->score*0.05;
        attacker->account->score+=points;
        attacker->account->combat_score+=points;
        if(nterms<=victim) cash=rand()%p4_models[actor->tank->model].price+p4_models[actor->tank->model].price/2L+1L;
        else {
            cash=actor->account->cash*0.01;
            actor->account->cash-=cash;
            if(actor->account->cash<0) actor->account->cash=0;
        }
        attacker->account->cash+=cash;
        if(nterms>victim && nterms>killer)
            fprintf(p4_log,p4_combat_line,attacker->tank,
                victory_text(attacker->tank->damage,attacker->tank->max_damage),actor->tank);
        prfmsg(WHODIED,(char  *)attacker->tank+32,
            victory_text(attacker->tank->damage,attacker->tank->max_damage),
            (char  *)actor->tank+32);
        send_to_all();
        prfmsg(WASHIT,(char  *)actor->tank+32,l2as(points),l2as(cash));
        send_to_channel(killer);
    } else {
        if(killer==-99) {
            /* Shared province-name scratch buffer. */
            if(actor->province->name[0]==0)
                sprintf(p4_province_buffer,p4_province_format,actor->province->row,actor->province->col);
            else sprintf(p4_province_buffer,p4_string_format,actor->province->name);
            if(actor->province->buildings[actor->tank->zone_row][actor->tank->zone_col]&1)
                fprintf(p4_log,p4_guard_line,p4_province_buffer,
                    actor->account->nation[0]==0?actor->account->userid:actor->account->nation);
            else fprintf(p4_log,p4_army_line,p4_province_buffer,
                    actor->account->nation[0]==0?actor->account->userid:actor->account->nation);
            prfmsg(SALVAGE,(char *)actor->tank+32); send_to_all();
        } else {
            prfmsg(SALVAGE,(char *)actor->tank+32); send_to_all();
        }
    }
    if(actor->channel>=nterms) create_mechanoid(actor->channel);
    else {
        setbtv(p4_tank_db);
        if(obtbtv(NULL,actor->tank,1,5)) delbtv();
        p4_actors[victim].flags &= ~1;
        usroff(victim)->substt=1;
        btupmt(victim,0);
        prfmsg(INTRO);
        outprf(victim);
    }
}
#else
void   destroy_tank(P4Actor  *actor);
#endif
/* 0005:1392 */
#ifdef CT_BUILD_victory_text
/* Victory text.
 * Original address: 0x00407269.
 */
char  *   victory_text(int strength,int resistance)
{
    char  *description;
    int percent=(double)strength/(double)resistance*100.0;
    if(percent<5) description=p4_effortlessly;
    else if(percent<20) description=p4_easily;
    else if(percent<40) description=p4_handily;
    else if(percent<60) description=p4_defeated;
    else if(percent<80) description=p4_narrowly;
    else if(percent<95) description=p4_barely;
    else if(percent<100) description=p4_easily;
    else description=p4_miraculously;
    return description;
}
#else
char  *   victory_text(int strength,int resistance);
#endif
/* 0005:142f */
#ifdef CT_BUILD_load_province
/* Load province.
 * Original address: 0x004072E1.
 */
int   load_province(int x,int y)
{
    int found;
    setbtv(p4_province_db);
    p4_key[0]=x;
    p4_key[1]=y;
    found=obtbtv(p4_current->province,p4_key,0,5);
    if(!found) {
        prf(p4_db_error);
        outprf(usrnum);
    }
    return found;
}
#else
int   load_province(int x,int y);
#endif
#endif
#else
/* 0006:0000 */
#ifdef CT_BUILD_movement_tick
/* Movement tick.
 * Original address: 0x0040734C.
 */
void   movement_tick(void)
{
    typedef P4Actor  * AliasType_p4_actors;
    typedef P4Actor  * AliasType_p4_current;
    typedef void  * AliasType_p4_messages;
    typedef int AliasType_p4_npcs;

    int i;
    setmbk((*(AliasType_p4_messages *)&ct_messages));
    (*(AliasType_p4_current *)&ct_current)=(*(AliasType_p4_actors *)&ct_sessions);
    for(usrnum=0;usrnum<nterms+(*(AliasType_p4_npcs *)&ct_extra_sessions);(*(AliasType_p4_current *)&ct_current)++,usrnum++) {
        if((*(AliasType_p4_current *)&ct_current)->flags&1) {
            if((*(AliasType_p4_current *)&ct_current)->tank->heading!=(*(AliasType_p4_current *)&ct_current)->tank->new_heading) turn_tank();
            if((*(AliasType_p4_current *)&ct_current)->tank->speed!=(*(AliasType_p4_current *)&ct_current)->tank->new_speed) change_speed();
            for(i=0;i<(*(AliasType_p4_current *)&ct_current)->tank->speed;i++) move_tank();
            clrprf();
        }
    }
    rtkick(10,movement_tick);
}
#else
void   movement_tick(void);
#endif
/* 0006:01e0 */
#ifdef CT_BUILD_turn_tank
/* Turn tank.
 * Original address: 0x0040740F.
 */
void   turn_tank(void)
{
    typedef P4Actor  * AliasType_p4_current;

    (*(AliasType_p4_current *)&ct_current)->tank->heading=(*(AliasType_p4_current *)&ct_current)->tank->new_heading;
    prfmsg(NOTTHERE,heading_name((*(AliasType_p4_current *)&ct_current)->tank->heading));
    send_to_channel(usrnum);
}
#else
void   turn_tank(void);
#endif
/* 0006:056b */
#ifdef CT_BUILD_change_speed
/* Change speed.
 * Original address: 0x0040745E.
 */
void   change_speed(void)
{
    typedef P4Actor  * AliasType_p4_current;

    if((*(AliasType_p4_current *)&ct_current)->tank->new_speed>(*(AliasType_p4_current *)&ct_current)->tank->speed)
        (*(AliasType_p4_current *)&ct_current)->tank->speed++;
    else (*(AliasType_p4_current *)&ct_current)->tank->speed--;
}
#else
void   change_speed(void);
#endif
/* 0006:063f */
#ifdef CT_BUILD_move_tank
/* Move tank.
 * Original address: 0x004074A0.
 */
void   move_tank(void)
{
    typedef P4Actor  * AliasType_p4_current;
    typedef int AliasType_p4_map_height;
    typedef P4Terrain AliasType_p4_terrains;

    int row,column,x,y,changed,terrain;
    row=(*(AliasType_p4_current *)&ct_current)->tank->zone_row;
    column=(*(AliasType_p4_current *)&ct_current)->tank->zone_col;
    x=(*(AliasType_p4_current *)&ct_current)->tank->prov_row;
    y=(*(AliasType_p4_current *)&ct_current)->tank->prov_col;
    switch((*(AliasType_p4_current *)&ct_current)->tank->heading) {
    case 0:row--;break;
    case 45:row--;column++;break;
    case 90:column++;break;
    case 135:column++;row++;break;
    case 180:row++;break;
    case 225:row++;column--;break;
    case 270:column--;break;
    case 315:column--;row--;break;
    default:(*(AliasType_p4_current *)&ct_current)->tank->heading=0;break;
    }
    if(row<0) { row=14; if(--x<0) x=(*(AliasType_p4_map_height *)&ct_world_size)-1; }
    if(row>=15) { row=0; if(++x>=(*(AliasType_p4_map_height *)&ct_world_size)) x=0; }
    if(column<0) { column=29; if(--y<0) y=(*(AliasType_p4_map_height *)&ct_world_size)-1; }
    if(column>=30) { column=0; if(++y>=(*(AliasType_p4_map_height *)&ct_world_size)) y=0; }
    if((*(AliasType_p4_current *)&ct_current)->tank->prov_col!=y || (*(AliasType_p4_current *)&ct_current)->tank->prov_row!=x) {
        changed=1;
        load_province(x,y);
    }
    terrain=(*(AliasType_p4_current *)&ct_current)->province->terrain[row][column];
    if((*(AliasType_p4_current *)&ct_current)->tank->terrain_limit<terrain) {
        prfmsg(MAPERROR,((AliasType_p4_terrains *)&ct_terrain)[terrain].name);
        (*(AliasType_p4_current *)&ct_current)->tank->speed=0;
        (*(AliasType_p4_current *)&ct_current)->tank->new_speed=0;
        /* The original only sets changed on a map crossing. */
        if(changed) load_province((*(AliasType_p4_current *)&ct_current)->tank->prov_row,(*(AliasType_p4_current *)&ct_current)->tank->prov_col);
        send_to_channel(usrnum);
    } else {
        if((*(AliasType_p4_current *)&ct_current)->tank->prov_col!=y || (*(AliasType_p4_current *)&ct_current)->tank->prov_row!=x) {
            prfmsg(ENTPROVO,x,y);
            (*(AliasType_p4_current *)&ct_current)->flags &= ~32;
            (*(AliasType_p4_current *)&ct_current)->flags &= ~16;
            if((*(AliasType_p4_current *)&ct_current)->target_type==4) (*(AliasType_p4_current *)&ct_current)->target_type=1;
            if((*(AliasType_p4_current *)&ct_current)->target_type==5) (*(AliasType_p4_current *)&ct_current)->target_type=1;
            send_to_channel(usrnum);
            clrprf();
            prfmsg(BANKRNG,(char  *)(*(AliasType_p4_current *)&ct_current)->tank+0x20);
            send_to_others_in_province(x,y);
        }
        (*(AliasType_p4_current *)&ct_current)->tank->zone_row=row;
        (*(AliasType_p4_current *)&ct_current)->tank->zone_col=column;
        (*(AliasType_p4_current *)&ct_current)->tank->prov_row=x;
        (*(AliasType_p4_current *)&ct_current)->tank->prov_col=y;
    }
}
#else
void   move_tank(void);
#endif
/* 0006:0125 */
#ifdef CT_BUILD_weapons_tick
/* Weapons tick.
 * Original address: 0x00407753.
 */
void   weapons_tick(void)
{
    typedef P4Actor  * AliasType_p4_actors;
    typedef P4Actor  * AliasType_p4_current;
    typedef void  * AliasType_p4_messages;
    typedef int AliasType_p4_npcs;

    setmbk((*(AliasType_p4_messages *)&ct_messages));
    (*(AliasType_p4_current *)&ct_current)=(*(AliasType_p4_actors *)&ct_sessions);
    for(usrnum=0;usrnum<nterms+(*(AliasType_p4_npcs *)&ct_extra_sessions);(*(AliasType_p4_current *)&ct_current)++,usrnum++) {
        if((*(AliasType_p4_current *)&ct_current)->flags&1) {
            reload_weapons();
            advance_outgoing();
            advance_incoming();
            if((*(AliasType_p4_current *)&ct_current)->combat_timer>0) (*(AliasType_p4_current *)&ct_current)->combat_timer--;
            clrprf();
        }
    }
    rtkick(7,weapons_tick);
}
#else
void   weapons_tick(void);
#endif
/* 0006:0188 */
#ifdef CT_BUILD_reload_weapons
/* Reload weapons.
 * Original address: 0x004077D4.
 */
void   reload_weapons(void)
{
    typedef P4Actor  * AliasType_p4_current;
    typedef P4Weapon AliasType_p4_weapons;

    int i;
    for(i=0;i<10;i++) {
        if(((*(AliasType_p4_current *)&ct_current)->tank->weapons[i].flags&1) &&
           (*(AliasType_p4_current *)&ct_current)->tank->weapons[i].load_timer>0 &&
           --(*(AliasType_p4_current *)&ct_current)->tank->weapons[i].load_timer==0) {
            prfmsg(MISFIRE,((AliasType_p4_weapons *)&ct_weapons)[(*(AliasType_p4_current *)&ct_current)->tank->weapons[i].type].name,i+1);
            send_to_channel(usrnum);
        }
        clrprf();
    }
}
#else
void   reload_weapons(void);
#endif
/* 0006:06ed */
#ifdef CT_BUILD_advance_incoming
/* Advance incoming.
 * Original address: 0x00407853.
 */
void   advance_incoming(void)
{
    typedef P4Actor  * AliasType_p4_current;
    typedef int AliasType_p4_deflection;
    typedef int AliasType_p4_npcs;
    typedef int AliasType_p4_weapon_count;
    typedef P4Weapon AliasType_p4_weapons;

    int type,slot,total;
    for(slot=0;slot<10;slot++) {
        type=(*(AliasType_p4_current *)&ct_current)->incoming[slot].type;
        if(type>0) {
            if(type>=(*(AliasType_p4_weapon_count *)&weapon_count) || usrnum<0 || usrnum>=nterms+(*(AliasType_p4_npcs *)&ct_extra_sessions) ||
               (*(AliasType_p4_current *)&ct_current)->incoming[slot].target<0 || (*(AliasType_p4_current *)&ct_current)->incoming[slot].target>=nterms+(*(AliasType_p4_npcs *)&ct_extra_sessions)) {
                prf(p4_direct_error);
                prf(p4_dispatch_error,type,usrnum);
                send_to_all();
                return;
            }
            (*(AliasType_p4_current *)&ct_current)->incoming[slot].countdown-=((AliasType_p4_weapons *)&ct_weapons)[type].speed;
            if((*(AliasType_p4_current *)&ct_current)->incoming[slot].countdown<=0) {
                if(((*(AliasType_p4_current *)&ct_current)->tank->systems[2].flags&2) && rand()%101<(*(AliasType_p4_deflection *)&ct_ams_intercept_chance)) {
                    prfmsg(AMSGOTIT,((AliasType_p4_weapons *)&ct_weapons)[type].name);
                    send_to_channel(usrnum);
                    prfmsg(AMSEMPTY,((AliasType_p4_weapons *)&ct_weapons)[type].name);
                    send_to_channel((*(AliasType_p4_current *)&ct_current)->incoming[slot].target);
                } else {
                    ((AliasType_p4_weapons *)&ct_weapons)[type].impact(type,(*(AliasType_p4_current *)&ct_current)->incoming[slot].target,
                        (*(AliasType_p4_current *)&ct_current)->tank->prov_row,(*(AliasType_p4_current *)&ct_current)->tank->prov_col,
                        (*(AliasType_p4_current *)&ct_current)->tank->zone_row,(*(AliasType_p4_current *)&ct_current)->tank->zone_col);
                }
                clrprf();
                (*(AliasType_p4_current *)&ct_current)->incoming[slot].type=0;
            } else {
                prfmsg(MISLCLS,((AliasType_p4_weapons *)&ct_weapons)[type].name,(*(AliasType_p4_current *)&ct_current)->incoming[slot].countdown);
                send_to_channel(usrnum);
            }
        }
        clrprf();
    }
}
#else
void   advance_incoming(void);
#endif
/* 0006:095f */
#ifdef CT_BUILD_advance_outgoing
/* Advance outgoing.
 * Original address: 0x00407A1F.
 */
void   advance_outgoing(void)
{
    typedef P4Actor  * AliasType_p4_current;
    typedef int AliasType_p4_npcs;
    typedef int AliasType_p4_weapon_count;
    typedef P4Weapon AliasType_p4_weapons;

    int slot,type;
    for(slot=0;slot<10;slot++) {
        type=(*(AliasType_p4_current *)&ct_current)->outgoing[slot].type;
        if(type>0) {
            if(type>=(*(AliasType_p4_weapon_count *)&weapon_count) || usrnum<0 || usrnum>=nterms+(*(AliasType_p4_npcs *)&ct_extra_sessions) ||
               (*(AliasType_p4_current *)&ct_current)->outgoing[slot].prov_row<0 || (*(AliasType_p4_current *)&ct_current)->outgoing[slot].prov_col<0 ||
               (*(AliasType_p4_current *)&ct_current)->outgoing[slot].zone_row<0 || (*(AliasType_p4_current *)&ct_current)->outgoing[slot].zone_col<0) {
                prf(p4_area_error);
                prf(p4_dispatch_error,type,usrnum);
                send_to_all();
                return;
            }
            (*(AliasType_p4_current *)&ct_current)->outgoing[slot].countdown-=((AliasType_p4_weapons *)&ct_weapons)[type].speed;
            if((*(AliasType_p4_current *)&ct_current)->outgoing[slot].countdown<=0) {
                ((AliasType_p4_weapons *)&ct_weapons)[type].impact(type,usrnum,
                    (*(AliasType_p4_current *)&ct_current)->outgoing[slot].prov_row,(*(AliasType_p4_current *)&ct_current)->outgoing[slot].prov_col,
                    (*(AliasType_p4_current *)&ct_current)->outgoing[slot].zone_row,(*(AliasType_p4_current *)&ct_current)->outgoing[slot].zone_col);
                clrprf();
                (*(AliasType_p4_current *)&ct_current)->outgoing[slot].type=0;
            } else if((*(AliasType_p4_current *)&ct_current)->outgoing[slot].countdown<=5) {
                prfmsg(MISLIMP1,((AliasType_p4_weapons *)&ct_weapons)[type].name);
                send_to_others_in_province((*(AliasType_p4_current *)&ct_current)->outgoing[slot].prov_row,(*(AliasType_p4_current *)&ct_current)->outgoing[slot].prov_col);
            }
            clrprf();
        }
    }
}
#else
void   advance_outgoing(void);
#endif
/* 0006:0b5b */
#ifdef CT_BUILD_repair_tick
/* Repair tick.
 * Original address: 0x00407BAA.
 */
void   repair_tick(void)
{
    typedef P4Actor  * AliasType_p4_actors;
    typedef P4Actor  * AliasType_p4_current;
    typedef void  * AliasType_p4_messages;
    typedef int AliasType_p4_npcs;

    setmbk((*(AliasType_p4_messages *)&ct_messages));
    (*(AliasType_p4_current *)&ct_current)=(*(AliasType_p4_actors *)&ct_sessions);
    for(usrnum=0;usrnum<nterms+(*(AliasType_p4_npcs *)&ct_extra_sessions);(*(AliasType_p4_current *)&ct_current)++,usrnum++) {
        if((*(AliasType_p4_current *)&ct_current)->flags&1) {
            repair_tank();
            if((*(AliasType_p4_current *)&ct_current)->tank->systems[2].flags&1) run_antimissile();
            if((*(AliasType_p4_current *)&ct_current)->tank->systems[4].flags&1) run_hologram();
            if((*(AliasType_p4_current *)&ct_current)->self_destruct>0) count_down_self_destruct();
            clrprf();
        }
    }
    rtkick(7,repair_tick);
}
#else
void   repair_tick(void);
#endif
/* 0006:0c5a: repair and recharge active equipment. */
#ifdef CT_BUILD_repair_tank
/* Repair and recharge active equipment.
 * Original address: 0x00407C4D.
 */
void   repair_tank(void)
{
    typedef P4Actor  * AliasType_p4_current;
    typedef P4Drive AliasType_p4_drives;
    typedef P4Engine AliasType_p4_engines;
    typedef P4System AliasType_p4_systems;
    typedef P4Weapon AliasType_p4_weapons;

    int rate,i;
    int equipment_type;
    if((*(AliasType_p4_current *)&ct_current)->tank->flags&1) rate=10;
    else rate=2;
    for(i=0;i<10;i++) {
        if(((*(AliasType_p4_current *)&ct_current)->tank->systems[i].flags&1) && (*(AliasType_p4_current *)&ct_current)->tank->systems[i].damage>0) {
            (*(AliasType_p4_current *)&ct_current)->tank->systems[i].damage-=rate;
            if((*(AliasType_p4_current *)&ct_current)->tank->systems[i].damage<=0) {
                (*(AliasType_p4_current *)&ct_current)->tank->systems[i].damage=0;
                prfmsg(DCRMINOR,((AliasType_p4_systems *)&ct_cloak)[(*(AliasType_p4_current *)&ct_current)->tank->systems[i].type].name);
                send_to_channel(usrnum);
            }
        }
    }
    for(i=0;i<10;i++) {
        if(((*(AliasType_p4_current *)&ct_current)->tank->weapons[i].flags&1) && (*(AliasType_p4_current *)&ct_current)->tank->weapons[i].damage>0) {
            (*(AliasType_p4_current *)&ct_current)->tank->weapons[i].damage-=rate;
            if((*(AliasType_p4_current *)&ct_current)->tank->weapons[i].damage<=0) {
                (*(AliasType_p4_current *)&ct_current)->tank->weapons[i].damage=0;
                prfmsg(DCRMINOR,((AliasType_p4_weapons *)&ct_weapons)[(*(AliasType_p4_current *)&ct_current)->tank->weapons[i].type].name);
                send_to_channel(usrnum);
            }
        }
    }
    if((*(AliasType_p4_current *)&ct_current)->tank->chassis_damage>0) {
        (*(AliasType_p4_current *)&ct_current)->tank->chassis_damage-=rate;
        if((*(AliasType_p4_current *)&ct_current)->tank->chassis_damage<=0) {
            (*(AliasType_p4_current *)&ct_current)->tank->chassis_damage=0;
            prfmsg(DCRMINOR,((AliasType_p4_engines *)&armors)[(*(AliasType_p4_current *)&ct_current)->tank->chassis].name);
            send_to_channel(usrnum);
        }
    }
    if((*(AliasType_p4_current *)&ct_current)->tank->fire_control_damage>0) {
        (*(AliasType_p4_current *)&ct_current)->tank->fire_control_damage-=rate;
        if((*(AliasType_p4_current *)&ct_current)->tank->fire_control_damage<=0) {
            (*(AliasType_p4_current *)&ct_current)->tank->fire_control_damage=0;
            prfmsg(DCRMINOR,((AliasType_p4_drives *)&ct_skills)[(*(AliasType_p4_current *)&ct_current)->tank->fire_control].name);
            send_to_channel(usrnum);
        }
    }
    if(((*(AliasType_p4_current *)&ct_current)->tank->flags&1) && (*(AliasType_p4_current *)&ct_current)->tank->damage>0) {
        (*(AliasType_p4_current *)&ct_current)->tank->damage-=rate;
        if((*(AliasType_p4_current *)&ct_current)->tank->damage<=0) {
            (*(AliasType_p4_current *)&ct_current)->tank->damage=0;
            prfmsg(DCRMINOR,p4_armor_name);
            send_to_channel(usrnum);
        }
    }
    if((*(AliasType_p4_current *)&ct_current)->tank->flags&1) {
        for(i=0;i<10;i++) {
            if((*(AliasType_p4_current *)&ct_current)->tank->weapons[i].flags&1) {
                equipment_type=(*(AliasType_p4_current *)&ct_current)->tank->weapons[i].type;
                if((*(AliasType_p4_current *)&ct_current)->tank->weapons[i].ammo<((AliasType_p4_weapons *)&ct_weapons)[equipment_type].max_ammo) {
                    (*(AliasType_p4_current *)&ct_current)->tank->weapons[i].ammo+=5;
                    if((*(AliasType_p4_current *)&ct_current)->tank->weapons[i].ammo>=((AliasType_p4_weapons *)&ct_weapons)[equipment_type].max_ammo) {
                        (*(AliasType_p4_current *)&ct_current)->tank->weapons[i].ammo=((AliasType_p4_weapons *)&ct_weapons)[equipment_type].max_ammo;
                        if(((AliasType_p4_weapons *)&ct_weapons)[equipment_type].flags&2)
                        prfmsg(REPLOADA,((AliasType_p4_weapons *)&ct_weapons)[equipment_type].name);
                        else prfmsg(LOADNOTN,((AliasType_p4_weapons *)&ct_weapons)[equipment_type].name);
                    }
                }
            }
        }
        for(i=0;i<10;i++) {
            if((*(AliasType_p4_current *)&ct_current)->tank->systems[i].flags&1) {
                equipment_type=(*(AliasType_p4_current *)&ct_current)->tank->systems[i].type;
                if((*(AliasType_p4_current *)&ct_current)->tank->systems[i].reload_time < ((AliasType_p4_systems *)&ct_cloak)[equipment_type].timer ||
                (*(AliasType_p4_current *)&ct_current)->tank->systems[i].load_timer < ((AliasType_p4_systems *)&ct_cloak)[equipment_type].counter) {
                    (*(AliasType_p4_current *)&ct_current)->tank->systems[i].reload_time=((AliasType_p4_systems *)&ct_cloak)[equipment_type].timer;
                    (*(AliasType_p4_current *)&ct_current)->tank->systems[i].load_timer=((AliasType_p4_systems *)&ct_cloak)[equipment_type].counter;
                    (*(AliasType_p4_current *)&ct_current)->tank->systems[i].flags &= ~4;
                }
            }
        }
    }
}
#else
void   repair_tank(void);
#endif

/* 0006:1201 */
#ifdef CT_BUILD_run_antimissile
/* Run antimissile.
 * Original address: 0x0040808A.
 */
void   run_antimissile(void)
{
    typedef P4Actor  * AliasType_p4_current;

    if(((*(AliasType_p4_current *)&ct_current)->tank->systems[2].flags&2) &&
       --(*(AliasType_p4_current *)&ct_current)->tank->systems[2].load_timer<=0) {
        prfmsg(AMSCRITL);
        send_to_channel(usrnum);
        (*(AliasType_p4_current *)&ct_current)->tank->systems[2].flags &= ~2;
        (*(AliasType_p4_current *)&ct_current)->tank->systems[2].load_timer=0;
    }
    if((*(AliasType_p4_current *)&ct_current)->tank->systems[2].flags&2) {
        if(++(*(AliasType_p4_current *)&ct_current)->tank->systems[2].ammo>=30) {
            prfmsg(AMS2HOT);
            send_to_channel(usrnum);
            (*(AliasType_p4_current *)&ct_current)->tank->systems[2].flags &= ~2;
            (*(AliasType_p4_current *)&ct_current)->tank->systems[2].ammo+=10;
        } else if((*(AliasType_p4_current *)&ct_current)->tank->systems[2].ammo==28) {
            prfmsg(AMSOVHET);
            send_to_channel(usrnum);
        }
    } else if((*(AliasType_p4_current *)&ct_current)->tank->systems[2].ammo>0)
        (*(AliasType_p4_current *)&ct_current)->tank->systems[2].ammo--;
}
#else
void   run_antimissile(void);
#endif
#endif

#undef PART01_SEGMENT
#undef PART03_SEGMENT
#undef PART04_SEG
/* NT message index shift applied. */
/* NT PORT DRAFT: verify each function before accepting it.
 * DOS provenance: part05.c; see analysis/input-fingerprints.json. */
/* Cybertank part05. Recovered field names describe observed use. */
#include "common.h"
#pragma pack(4)
typedef struct { int /* +0x00 */ flags, /* +0x04 */ type, /* +0x08 */ damage, /* +0x0C */ reload_time, /* +0x10 */ load_timer, /* +0x14 */ ammo; } P05Equipment;
typedef union {
    P05Equipment /* +0x00 */ equipment[10];
    struct {
        P05Equipment /* +0x00 */ shield, /* +0x18 */ screen;
        int /* +0x30 */ ams_flags, /* +0x34 */ ams_kind, /* +0x38 */ ams_damage, /* +0x3C */ ams_timer;
        int /* +0x40 */ charge;                     /* anti-missile rounds */
        int /* +0x44 */ ams_heat;
        P05Equipment /* +0x48 */ ecm;
        unsigned /* +0x60 */ flags;                 /* flags of the hologram slot */
        int /* +0x64 */ hologram_kind, /* +0x68 */ hologram_damage;
        int /* +0x6C */ phase_ticks;
        int /* +0x70 */ recovery_ticks;
    } /* +0x00 */ phase;
} P05Systems;
typedef struct {
    char /* +0x00 */ userid[30];
    short /* +0x1E */ id;
    char /* +0x20 */ name[30];
    short /* +0x3E */ model, /* +0x40 */ hull, /* +0x42 */ chassis, /* +0x44 */ chassis_damage;
    short /* +0x46 */ fire_control, /* +0x48 */ fire_control_damage, /* +0x4A */ armor;
    short /* +0x4C */ heading, /* +0x4E */ new_heading, /* +0x50 */ top_speed, /* +0x52 */ terrain_limit, /* +0x54 */ speed, /* +0x56 */ new_speed;
    short /* +0x58 */ prov_row, /* +0x5A */ prov_col, /* +0x5C */ zone_row, /* +0x5E */ zone_col;
    short /* +0x60 */ max_damage, /* +0x62 */ damage, /* +0x64 */ kills;
    unsigned short /* +0x66 */ flags;
    P05Equipment /* +0x68 */ weapons[10];
    P05Systems /* +0x158 */ systems;
} P05Tank;
typedef struct {
    char /* +0x00 */ userid[30];
    long /* +0x20 */ score, /* +0x24 */ ruler_score, /* +0x28 */ combat_score;
    long /* +0x2C */ cash;
    short /* +0x30 */ kills;
    long /* +0x34 */ population;
    short /* +0x38 */ flags, /* +0x3A */ last_tank_id;
    char /* +0x3C */ nation[30];
    long /* +0x5C */ debt, /* +0x60 */ total_borrowed;
    char /* +0x64 */ unk_0x64[32];
} P05Account;
typedef struct {
    short /* +0x00 */ row, /* +0x02 */ col;
    char /* +0x04 */ owner[30], /* +0x22 */ name[30];
    unsigned char /* +0x40 */ terrain[450], /* +0x202 */ buildings[450];
    short /* +0x3C4 */ loyalty, /* +0x3C6 */ education, /* +0x3C8 */ aggression;
    short /* +0x3CA */ farming_labor, /* +0x3CC */ refining_labor, /* +0x3CE */ mining_labor;
    short /* +0x3D0 */ grain_quality, /* +0x3D2 */ oil_quality, /* +0x3D4 */ mineral_quality;
    short /* +0x3D6 */ grain, /* +0x3D8 */ oil, /* +0x3DA */ minerals;
    long /* +0x3DC */ population, /* +0x3E0 */ troops, /* +0x3E4 */ max_troops;
    short /* +0x3E8 */ growth_rate, /* +0x3EA */ levy_rate, /* +0x3EC */ tax_rate;
    short /* +0x3EE */ orders;
} P05Map;
typedef struct {
    short /* +0x00 */ channel;
    char /* +0x02 */ letter;
    unsigned /* +0x04 */ flags;
    int /* +0x08 */ encrypt_key, /* +0x0C */ target, /* +0x10 */ target_type;
    int /* +0x14 */ aim_prov_row, /* +0x18 */ aim_prov_col, /* +0x1C */ aim_zone_row, /* +0x20 */ aim_zone_col;
    int /* +0x24 */ last_attacker, /* +0x28 */ self_destruct, /* +0x2C */ combat_timer;
    int /* +0x30 */ incoming[10][3], /* +0xA8 */ outgoing[10][6];
    P05Account * /* +0x198 */ account;
    P05Map * /* +0x19C */ province;
    P05Tank * /* +0x1A0 */ tank;
} P05User;
typedef struct {
    char /* +0x00 */ other_systems[4][24];          /* the four rows before the hologram */
    char * /* +0x60 */ code, * /* +0x64 */ description;
    int /* +0x68 */ phase_ticks;
    int /* +0x6C */ recovery_ticks;
} P05Timing;
#pragma pack()
extern P05User  *  p05_current;
extern P05User  *  p05_users;
extern P05Timing  p05_timing;
extern long  p05_deposit_limit;
extern long  p05_bank_limit;
char  *  format_number(long value);
void  send_to_channel(int channel);
extern __declspec(dllimport) char  _ctype[];
extern __declspec(dllimport) char  *  p05_argv[];

extern void  *  p05_messages;
extern int p05_hazard_tick;

#pragma pack(4)
typedef struct {
    char  * /* +0x00 */ name;
    void ( * /* +0x04 */ handler)(void);
    int /* +0x08 */ key_required;
    int /* +0x0C */ privilege_required;
    int /* +0x10 */ allowed_status;
} P05Command;
typedef struct {
    char  * /* +0x00 */ name;
    int /* +0x04 */ message;
} P05Help;
typedef struct {
    long /* +0x00 */ flags;
    unsigned long /* +0x04 */ tckrst, /* +0x08 */ tckonl;
    long /* +0x0C */ baud;
    int /* +0x10 */ usrcls;
    int * /* +0x14 */ keys;
    int /* +0x18 */ state, /* +0x1C */ substt, /* +0x20 */ lofstt, /* +0x24 */ usetmr, /* +0x28 */ minut4, /* +0x2C */ countr, /* +0x30 */ pfnacc, /* +0x34 */ nazapc, /* +0x38 */ linlim, /* +0x3C */ lingo, /* +0x40 */ entstt;
    void * /* +0x44 */ cltptr;
    void (* /* +0x48 */ polrou)(void);
    short /* +0x4C */ crdrat;
} P05Session;
#pragma pack()
extern P05Command p05_commands[];
extern P05Command  *p05_command;
extern P05Help p05_help[];
extern long  p05_help_value;
extern __declspec(dllimport) P05Session  *  p05_session;
extern __declspec(dllimport) short p05_module;
extern void  *  p05_tank_db;
extern void  *  p05_account_db;
extern int  p05_list_limit;
int  has_prefix(char  *text, char  *prefix);

extern char p05_word_tank[];
extern char p05_word_map[];
extern char p05_word_account[];
extern char p05_word_balance[];
extern char p05_word_deposit[];
extern char p05_word_withdraw[];
extern char p05_word_list[];
extern char p05_word_active[];
extern char p05_word_inactive[];
extern char p05_word_enable[];
extern char p05_word_disable[];
extern void  *  p05_map_db;
extern long  p05_transfer_minimum;
extern long  p05_deposit_rate;
extern int  p05_rate;
extern __declspec(dllimport) int  p05_other;
extern __declspec(dllimport) char  *  p05_owner;
#define p05_channel usrnum
extern short p05_key[2];
int  find_online_user(char  *name);
int  tank_distance(P05Tank  *a, P05Tank  *b);

#pragma pack(4)
typedef struct {
    short /* +0x00 */ row, /* +0x02 */ col;
    char /* +0x04 */ owner[30];
    char /* +0x22 */ name[30];
    unsigned char /* +0x40 */ terrain[450], /* +0x202 */ buildings[450];
    short /* +0x3C4 */ loyalty, /* +0x3C6 */ education, /* +0x3C8 */ aggression;
    short /* +0x3CA */ farming_labor, /* +0x3CC */ refining_labor, /* +0x3CE */ mining_labor;
    short /* +0x3D0 */ grain_quality, /* +0x3D2 */ oil_quality, /* +0x3D4 */ mineral_quality;
    short /* +0x3D6 */ grain, /* +0x3D8 */ oil, /* +0x3DA */ minerals;
    long /* +0x3DC */ population;
    long /* +0x3E0 */ troops;
    long /* +0x3E4 */ max_troops;
    short /* +0x3E8 */ growth_rate, /* +0x3EA */ levy_rate, /* +0x3EC */ tax_rate, /* +0x3EE */ orders;
    short /* +0x3F0 */ nukes;
    short /* +0x3F2 */ guard_percent;
    long /* +0x3F4 */ guard_troops, /* +0x3F8 */ army_troops;
    char /* +0x3FC */ unk_0x3FC[8];
} P05Record;
#pragma pack()

extern int  p05_bot_count;
extern int  p05_friendly_fire;
extern int  p05_minimum_level;
extern int  p05_detection_range;
extern P05User  *  p05_target;
extern int p05_directions[8];
extern char p05_error_current[];
extern char p05_error_target[];
#pragma pack(4)
typedef struct {
    char * /* +0x00 */ name;
    void (* /* +0x04 */ fire)(void);
    void (* /* +0x08 */ impact)(int, int, int, int, int, int);
    int /* +0x0C */ max_ammo, /* +0x10 */ range, /* +0x14 */ reload_time, /* +0x18 */ speed, /* +0x1C */ blast_radius, /* +0x20 */ flags, /* +0x24 */ damage;
    long /* +0x28 */ price;
} P05WeaponType;
typedef struct {
    char * /* +0x00 */ name;
    int /* +0x04 */ accuracy, /* +0x08 */ target_range, /* +0x0C */ sight_range, /* +0x10 */ reliability;
    long /* +0x14 */ price;
} P05TankClass;
#pragma pack()
extern P05WeaponType  p05_weapon_types[];
extern P05TankClass  p05_tank_classes[];
int  find_target(void);
int  count_hunters(int channel);
int  tank_bearing(P05Tank  *a, P05Tank  *b);
int  nearest_heading(int bearing);
void  fire_weapon(int slot);

/* Compile-time checks for the recovered 16-bit packed layouts. */

/* Global common-expression optimization follows the observed function code.
 * The driver retains -c -ml -2 -O1 -Z- -W- for the translation unit. */

void   run_hologram(void);
void   count_down_self_destruct(void);
void   mechanoid_tick(void);
void   run_mechanoid(void);
void   ground_forces_tick(void);
void   ground_forces_fire(void);

/* NE 0006:1356. */
#ifdef CT_BUILD_run_hologram
/* Run hologram.
 * Original address: 0x004081A1.
 */
void   run_hologram(void)
{
    typedef P05User  * AliasType_p05_current;
    typedef P05Timing AliasType_p05_timing;

    if ((*(AliasType_p05_current *)&ct_current)->tank->systems.phase.flags & 2) {
        if (--(*(AliasType_p05_current *)&ct_current)->tank->systems.phase.phase_ticks <= 0) {
            (*(AliasType_p05_current *)&ct_current)->tank->systems.phase.flags &= ~2;
            (*(AliasType_p05_current *)&ct_current)->tank->systems.phase.flags |= 8;
            (*(AliasType_p05_current *)&ct_current)->tank->systems.phase.recovery_ticks = (*(AliasType_p05_timing *)&ct_cloak).recovery_ticks;
            prfmsg(HOLORDY);
            prfmsg(HOLOSPNT);
            send_to_channel(usrnum);
        }
    } else if ((*(AliasType_p05_current *)&ct_current)->tank->systems.phase.flags & 8) {
        if (--(*(AliasType_p05_current *)&ct_current)->tank->systems.phase.recovery_ticks <= 0) {
            (*(AliasType_p05_current *)&ct_current)->tank->systems.phase.flags &= ~8;
            (*(AliasType_p05_current *)&ct_current)->tank->systems.phase.phase_ticks = (*(AliasType_p05_timing *)&ct_cloak).phase_ticks;
            prfmsg(TARGIDIR);
            send_to_channel(usrnum);
        }
    }
}
#else
void   run_hologram(void);
#endif

/* NE 0006:145f. */
#ifdef CT_BUILD_count_down_self_destruct
/* Count down self destruct.
 * Original address: 0x004082A7.
 */
void   count_down_self_destruct(void)
{
    typedef P05User  * AliasType_p05_current;

    if (--(*(AliasType_p05_current *)&ct_current)->self_destruct == 0) {
        prfmsg(SELFSTOP);
        send_to_channel(usrnum);
        destroy_tank((*(AliasType_p05_current *)&ct_current));
    } else {
        prfmsg(SELFNOW, (*(AliasType_p05_current *)&ct_current)->self_destruct);
        send_to_channel(usrnum);
    }
}
#else
void   count_down_self_destruct(void);
#endif

/* NE 0006:14d0. */
#ifdef CT_BUILD_mechanoid_tick
/* Mechanoid tick.
 * Original address: 0x004082F5.
 */
void   mechanoid_tick(void)
{
    typedef int AliasType_p05_bot_count;
    typedef P05User  * AliasType_p05_current;
    typedef void  * AliasType_p05_messages;
    typedef P05User  * AliasType_p05_users;

    setmbk((*(AliasType_p05_messages *)&ct_messages));
    (*(AliasType_p05_current *)&ct_current) = (*(AliasType_p05_users *)&ct_sessions) + nterms;
    for (usrnum = nterms; usrnum < nterms + (*(AliasType_p05_bot_count *)&ct_extra_sessions); ++(*(AliasType_p05_current *)&ct_current), ++usrnum) {
        run_mechanoid();
        clrprf();
    }
    rtkick(6, mechanoid_tick);
}
#else
void   mechanoid_tick(void);
#endif

/* NE 0006:1580. */
#ifdef CT_BUILD_run_mechanoid
/* Run mechanoid.
 * Original address: 0x00408367.
 */
void   run_mechanoid(void)
{
    typedef P05User  * AliasType_p05_current;
    typedef int AliasType_p05_detection_range;
    typedef int AliasType_p05_friendly_fire;
    typedef int AliasType_p05_minimum_level;
    typedef P05TankClass AliasType_p05_tank_classes;
    typedef P05User  * AliasType_p05_target;
    typedef P05User  * AliasType_p05_users;
    typedef P05WeaponType AliasType_p05_weapon_types;

    P05User  *scan;
    register int j;
    int bearing;
    int distance;
    int saved_target;
    register int i;

    int kind;
    if (find_target() == -1)
        (*(AliasType_p05_current *)&ct_current)->target_type = 1;
    if ((*(AliasType_p05_current *)&ct_current)->target_type == 1) {
        for (j = 0, scan = (*(AliasType_p05_users *)&ct_sessions); j < nterms; ++j, ++scan) {
            if ((scan->flags & 1) &&
                tank_distance((*(AliasType_p05_current *)&ct_current)->tank, scan->tank) <= (*(AliasType_p05_detection_range *)&ct_hunt_range) &&
                scan->account->kills >= (*(AliasType_p05_minimum_level *)&ct_hunt_minimum_kills)) {
                if (!(i = count_hunters(j)) || (i && (*(AliasType_p05_friendly_fire *)&ct_hunt_gang_up))) {
                    (*(AliasType_p05_current *)&ct_current)->target_type = 2;
                    (*(AliasType_p05_current *)&ct_current)->target = j;
                    if (find_target() == -1)
                        (*(AliasType_p05_current *)&ct_current)->target_type = 1;
                }
            }
        }
    } else if (rand() % 101 < 1) {
        (*(AliasType_p05_current *)&ct_current)->target_type = 1;
        (*(AliasType_p05_current *)&ct_current)->tank->new_speed = (*(AliasType_p05_current *)&ct_current)->tank->top_speed;
        (*(AliasType_p05_current *)&ct_current)->tank->new_heading = p05_directions[rand() % 8];
    }
    if ((*(AliasType_p05_current *)&ct_current)->target_type == 1) {
        if (rand() % 100 + 1 < 5) {
            (*(AliasType_p05_current *)&ct_current)->tank->new_speed = rand() % ((*(AliasType_p05_current *)&ct_current)->tank->top_speed + 1);
            (*(AliasType_p05_current *)&ct_current)->tank->new_heading = p05_directions[rand() % 8];
        }
    } else if ((*(AliasType_p05_current *)&ct_current)->target_type == 2) {
        bearing = tank_bearing((*(AliasType_p05_current *)&ct_current)->tank, (*(AliasType_p05_target *)&ct_other)->tank);
        (*(AliasType_p05_current *)&ct_current)->tank->new_heading = nearest_heading(bearing);
        (*(AliasType_p05_current *)&ct_current)->tank->new_speed = (*(AliasType_p05_current *)&ct_current)->tank->top_speed;
    }
    if (find_target() == -1)
        (*(AliasType_p05_current *)&ct_current)->target_type = 1;
    if ((*(AliasType_p05_current *)&ct_current)->target_type != 1 && (*(AliasType_p05_current *)&ct_current)->target <= nterms) {
        distance = tank_distance((*(AliasType_p05_current *)&ct_current)->tank, (*(AliasType_p05_target *)&ct_other)->tank);
        for (i = 0; i < 10; ++i)
            if ((*(AliasType_p05_current *)&ct_current)->tank->systems.equipment[i].flags & 2)
                (*(AliasType_p05_current *)&ct_current)->tank->systems.equipment[i].flags &= ~2;
        for (i = 0; i < 10; ++i) {
            if (((*(AliasType_p05_current *)&ct_current)->tank->weapons[i].flags & 1) &&
                (kind = (*(AliasType_p05_current *)&ct_current)->tank->weapons[i].type) != -1 &&
                (*(AliasType_p05_current *)&ct_current)->tank->weapons[i].load_timer <= 0 &&
                ((AliasType_p05_weapon_types *)&ct_weapons)[kind].range >= distance &&
                ((AliasType_p05_weapon_types *)&ct_weapons)[kind].blast_radius <= distance) {
                ++(*(AliasType_p05_current *)&ct_current)->tank->weapons[i].ammo;
                fire_weapon(i);
            }
        }
        if (find_target() == -1)
            (*(AliasType_p05_current *)&ct_current)->target_type = 1;
        if ((*(AliasType_p05_current *)&ct_current)->target_type != 1 && (*(AliasType_p05_current *)&ct_current)->target <= nterms) {
            if (!(*(AliasType_p05_current *)&ct_current))
                catastro(p05_error_current);
            saved_target = (*(AliasType_p05_current *)&ct_current)->target;
            if (saved_target < 0 || saved_target >= nterms)
                catastro(p05_error_target, saved_target);
            (*(AliasType_p05_current *)&ct_current)->target = tank_bearing((*(AliasType_p05_current *)&ct_current)->tank, (*(AliasType_p05_target *)&ct_other)->tank);
            (*(AliasType_p05_current *)&ct_current)->target_type = 3;
            for (i = 0; i < 10; ++i) {
                if (((*(AliasType_p05_current *)&ct_current)->tank->weapons[i].flags & 1) &&
                    (kind = (*(AliasType_p05_current *)&ct_current)->tank->weapons[i].type) != -1 &&
                    (*(AliasType_p05_current *)&ct_current)->tank->weapons[i].load_timer <= 0 &&
                    ((AliasType_p05_weapon_types *)&ct_weapons)[kind].range >= distance &&
                    ((AliasType_p05_weapon_types *)&ct_weapons)[kind].blast_radius <= distance) {
                    ++(*(AliasType_p05_current *)&ct_current)->tank->weapons[i].ammo;
                    fire_weapon(i);
                }
            }
            (*(AliasType_p05_current *)&ct_current)->target_type = 2;
            (*(AliasType_p05_current *)&ct_current)->target = saved_target;
            for (i = 0; i < 10; ++i) {
                if ((*(AliasType_p05_current *)&ct_current)->tank->systems.equipment[i].flags & 1) {
                    if (i == 2 && (*(AliasType_p05_current *)&ct_current)->tank->systems.phase.charge < 100)
                        (*(AliasType_p05_current *)&ct_current)->tank->systems.phase.charge = 10000;
                    if (rand() % 101 > ((AliasType_p05_tank_classes *)&ct_skills)[(*(AliasType_p05_current *)&ct_current)->tank->fire_control].accuracy)
                        (*(AliasType_p05_current *)&ct_current)->tank->systems.equipment[i].flags &= ~2;
                    else
                        (*(AliasType_p05_current *)&ct_current)->tank->systems.equipment[i].flags |= 2;
                }
            }
        }
    }
}
#else
void   run_mechanoid(void);
#endif

/* NE 0006:1bdd. */
#ifdef CT_BUILD_ground_forces_tick
/* Ground forces tick.
 * Original address: 0x004087DA.
 */
void   ground_forces_tick(void)
{
    typedef P05User  * AliasType_p05_current;
    typedef void  * AliasType_p05_messages;
    typedef P05User  * AliasType_p05_users;

    int divisor = 2;
    setmbk((*(AliasType_p05_messages *)&ct_messages));
    (*(AliasType_p05_current *)&ct_current) = (*(AliasType_p05_users *)&ct_sessions);
    for (usrnum = 0; usrnum < nterms; ++(*(AliasType_p05_current *)&ct_current), ++usrnum) {
        if (((*(AliasType_p05_current *)&ct_current)->flags & 1) &&
            (((*(AliasType_p05_current *)&ct_current)->flags & 32) || ((*(AliasType_p05_current *)&ct_current)->flags & 16))) {
            if ((*(AliasType_p05_current *)&ct_current)->province->orders & 1) {
                if (++p05_hazard_tick % divisor == 0) ground_forces_fire();
            } else ground_forces_fire();
            clrprf();
        }
    }
    rtkick(8, ground_forces_tick);
}
#else
void   ground_forces_tick(void);
#endif

/* NE 0006:1cd5. */
#ifdef CT_BUILD_ground_forces_fire
/* Ground forces fire.
 * Original address: 0x0040887E.
 */
void   ground_forces_fire(void)
{
    typedef P05User  * AliasType_p05_current;

    int damage;
    int chance;
    damage = 4 * (((*(AliasType_p05_current *)&ct_current)->province->orders & 1) ? 2 : 1) *
        ((*(AliasType_p05_current *)&ct_current)->province->loyalty == 0 ? 1 : (*(AliasType_p05_current *)&ct_current)->province->loyalty) +
        (*(AliasType_p05_current *)&ct_current)->province->aggression;
    damage = rand() % damage + 1;
    if ((*(AliasType_p05_current *)&ct_current)->province->orders & 2) {
        damage = damage / 2;
        prfmsg(ATKKILLD, damage);
    } else {
        prfmsg(ATKDMG2, damage);
    }
    outprf(usrnum);
    (*(AliasType_p05_current *)&ct_current)->tank->damage = (*(AliasType_p05_current *)&ct_current)->tank->damage + damage;
    (*(AliasType_p05_current *)&ct_current)->last_attacker = -99;
    if ((*(AliasType_p05_current *)&ct_current)->tank->damage > (*(AliasType_p05_current *)&ct_current)->tank->max_damage) {
        destroy_tank((*(AliasType_p05_current *)&ct_current));
    } else {
        if ((*(AliasType_p05_current *)&ct_current)->province->orders & 2)
            chance = damage * 2;
        else
            chance = damage;
        if (rand() % 101 <= chance) {
            damage_component((*(AliasType_p05_current *)&ct_current), damage);
            send_to_channel(usrnum);
        }
    }
}
#else
void   ground_forces_fire(void);
#endif


P05Command  *   find_command(char  *text, P05Command  *table, int count);
void   game_input(void);
void   cmd_help(void);
void   cmd_quit(void);
void   cmd_top(void);
void   cmd_name(void);
void   cmd_give(void);
void   cmd_bank(void);
void   bank_borrow(long amount);
void   bank_repay(long amount);
void   cmd_report(void);
void   list_provinces(char  *owner);
void   cmd_self_destruct(void);
void   cmd_send(void);
void   cmd_encrypt(void);
void   cmd_silence(void);
void   cmd_who(void);

/* NE 0007:0000. */
#ifdef CT_BUILD_find_command
P05Command  *   find_command(char  *text, P05Command  *table, int count)
{
    int result;
    P05Command  *low;
    P05Command  *middle;
    P05Command  *high;
    int length;
    low = table;
    high = table + count - 1;
    if ((length = strlen(text)) < 3)
        length = 3;
    while (low <= high) {
        middle = low + (high - low) / 2;
        if ((result = strncmp(text, middle->name, length)) < 0) {
            if (middle == low)
                break;
            high = middle - 1;
        } else if (result > 0) {
            if (middle == high)
                break;
            low = middle + 1;
        } else {
            return middle;
        }
    }
    return 0;
}
#else
P05Command  *   find_command(char  *text, P05Command  *table, int count);
#endif

/* NE 0007:00ff. */
#ifdef CT_BUILD_game_input
/* Game input.
 * Original address: 0x00408A41.
 */
void   game_input(void)
{
    char  *text;
    if (margc == 0) { prfmsg(HELPCMDS); outprf(usrnum); return; }
    {
        text = p05_argv[0];
        while (*text) {
            *text = tolower((unsigned char)*text);
            ++text;
        }
        if ((p05_command = find_command(p05_argv[0], p05_commands, 52)) != 0) {
            if (p05_command->key_required && !hasmkey(3)) {
                prfmsg(SYSONLY);
                outprf(usrnum);
            } else if (p05_command->privilege_required && !(p05_session->flags & 0x48L)) {
                prfmsg(GAMEEXIT);
                outprf(usrnum);
            } else if ((p05_users[usrnum].tank->flags & 1) && !p05_command->allowed_status) {
                prfmsg(WHO1);
                outprf(usrnum);
            } else {
                p05_command->handler();
            }
        } else {
            prfmsg(HELPCMDS);
            outprf(usrnum);
        }
    }
}
#else
void   game_input(void);
#endif

/* NE 0007:0218. */
#ifdef CT_BUILD_cmd_help
/* Show command help.
 * Original address: 0x00408B75.
 */
void   cmd_help(void)
{
    int i;
    if (margc != 2) prfmsg(HELPTOPS);
    else {
        for (i = 0; i < 113; ++i) {
            if (has_prefix(p05_argv[1], p05_help[i].name)) {
                if (p05_help[i].message == 326)
                    prfmsg(p05_help[i].message, format_number(p05_help_value));
                else
                    prfmsg(p05_help[i].message);
                break;
            }
        }
        if (i > 113)
            prfmsg(HELPTOPS);
    }
    outprf(usrnum);
}
#else
void   cmd_help(void);
#endif

/* NE 0007:02c6. */
#ifdef CT_BUILD_cmd_quit
/* Leave the game when the combat timer permits it.
 * Original address: 0x00408C04.
 */
void   cmd_quit(void)
{
    if (p05_current->combat_timer > 0) {
        prfmsg(INFCTHUP);
    } else {
        p05_session->crdrat = p05_module;
        setbtv(p05_tank_db);
        getbtv(0, p05_current->tank, 1, 5);
        updbtv(p05_current->tank);
        p05_current->flags &= ~1;
        p05_current->flags &= ~16;
        p05_current->flags &= ~32;
        p05_session->substt = 1;
        prfmsg(INTRO);
        btupmt(usrnum, 0);
    }
    outprf(usrnum);
}
#else
void   cmd_quit(void);
#endif

/* NE 0007:03c4. */
#ifdef CT_BUILD_cmd_top
/* List the leading accounts.
 * Original address: 0x00408CB2.
 */
void   cmd_top(void)
{
    P05Account account;
    int count = 0;
    setbtv(p05_account_db);
    prfmsg(TOP1);
    if (qrybtv(0, 1, 63)) {
        do {
            gabbtv(&account, absbtv(), 1);
            if (account.score == 0L)
                break;
            if (account.flags & 1)
                prfmsg(ENTRGAME, &account, account.kills, format_number(account.score), account.nation);
            else
                prfmsg(TOP2, &account, account.kills, format_number(account.score), account.nation);
            if (++count >= p05_list_limit)
                break;
        } while (qnpbtv(57));
    }
    outprf(usrnum);
}
#else
void   cmd_top(void);
#endif

/* NE 0007:04a6. */
#ifdef CT_BUILD_cmd_name
/* Name the selected tank, province or nation.
 * Original address: 0x00408D85.
 */
void   cmd_name(void)
{
    register P05User **current = &p05_current;
    if (margc < 3) { prfmsg(HELPSELF); }
    else {
        if (sameto(p05_argv[1], p05_word_tank)) {
            rstrin();
            strncpy((*current)->tank->name, p05_argv[2], 29);
            (*current)->tank->name[29] = 0;
            prfmsg(NAMED2, (*current)->tank->name);
        } else if (sameto(p05_argv[1], p05_word_map)) {
            setbtv(p05_map_db);
            p05_key[0] = (*current)->tank->prov_row;
            p05_key[1] = (*current)->tank->prov_col;
            if (obtbtv((*current)->province, p05_key, 0, 5)) {
                if (!strncmp((char  *)(*current)->province + 4, p05_owner, 30)) {
                    rstrin();
                    strncpy((char  *)(*current)->province + 34, p05_argv[2], 29);
                    *((char  *)(*current)->province + 63) = 0;
                    prfmsg(NAMED3, (char  *)(*current)->province + 34);
                    updbtv((*current)->province);
                } else {
                    prfmsg(BUILALR1);
                }
            }
        } else if (sameto(p05_argv[1], p05_word_account)) {
            rstrin();
            strncpy((*current)->account->nation, p05_argv[2], 29);
            (*current)->account->nation[29] = 0;
            prfmsg(82, (*current)->account->nation);
        } else {
            prfmsg(HELPSELF);
        }
    }
    outprf(usrnum);
}
#else
void   cmd_name(void);
#endif

/* NE 0007:0744. */
#ifdef CT_BUILD_cmd_give
/* Transfer cash to another account.
 * Original address: 0x00408F7F.
 */
void   cmd_give(void)
{
    int found;
    P05User  *recipient;
    long amount;
    if (margc != 3) {
        prfmsg(HELPBANK); outprf(usrnum); return;
    } else if (!strncmp(p05_argv[2], p05_owner, 30)) {
        prfmsg(GIVENONL); outprf(usrnum); return;
    } else if (_ctype[(unsigned char)p05_argv[1][0] + 1] & 12) {
        prfmsg(HELPBANK); outprf(usrnum); return;
    } else {
        amount = atol(p05_argv[1]);
        if (amount < 0L) {
            prfmsg(HELPBANK); outprf(usrnum); return;
        } else if (p05_current->account->cash < amount) {
            prfmsg(GAVE1); outprf(usrnum); return;
        } else if (p05_current->account->cash < p05_transfer_minimum) {
            prfmsg(GIVENEN, l2as(p05_transfer_minimum)); outprf(usrnum); return;
        } else {
            rstrin();
            if (!(found = find_online_user(p05_argv[2]))) {
                prfmsg(AMBIGUS, p05_argv[2]); outprf(usrnum); return;
            } else if (found != 1) {
                prfmsg(GIVEMINB, p05_argv[2]); outprf(usrnum); return;
            } else {
                recipient = p05_users + p05_other;
                if (recipient->flags & 1) {
                    p05_current->account->cash -= amount;
                    recipient->account->cash += amount;
                    prfmsg(ATKNOTU, l2as(amount), p05_current->account);
                    outprf(p05_other);
                    prfmsg(GAVE2, l2as(amount), recipient->account);
                } else {
                    prfmsg(GIVENTF, p05_argv[2]);
                }
            }
        }
    }
    outprf(usrnum);
}
#else
void   cmd_give(void);
#endif

/* NE 0007:09a6. */
#ifdef CT_BUILD_cmd_bank
/* Show the bank balance or dispatch a loan request.
 * Original address: 0x004091BB.
 */
void   cmd_bank(void)
{
    long amount;
    if (margc == 1) { prfmsg(HELPVELO); }
    else {
        if (sameto(p05_argv[1], p05_word_balance)) {
            prfmsg(BANKMXB, format_number(p05_current->account->debt), p05_rate,
                format_number(p05_current->account->total_borrowed), format_number(p05_deposit_rate));
        } else if (sameto(p05_argv[1], p05_word_deposit)) {
            if (margc == 3 && (_ctype[(unsigned char)p05_argv[2][0] + 1] & 2)) {
                amount = atol(p05_argv[2]);
                bank_borrow(amount);
            } else {
                prfmsg(HELPVELO);
            }
        } else if (sameto(p05_argv[1], p05_word_withdraw)) {
            if (margc == 3 && (_ctype[(unsigned char)p05_argv[2][0] + 1] & 2)) {
                amount = atol(p05_argv[2]); bank_repay(amount);
            } else prfmsg(HELPVELO);
        } else {
            prfmsg(HELPVELO);
        }
    }
    outprf(usrnum);
}
#else
void   cmd_bank(void);
#endif

/* NE 0007:0b60. */
#ifdef CT_BUILD_bank_borrow
/* Bank borrow.
 * Original address: 0x0040931E.
 */
void   bank_borrow(long amount)
{
    if (amount <= 0L) {
        prfmsg(HELPVELO);
    } else if (amount > p05_deposit_limit) {
        prfmsg(BANKTTB, format_number(p05_deposit_limit));
    } else if (p05_current->account->total_borrowed >= p05_bank_limit) {
        prfmsg(BANKBRWD, format_number(p05_bank_limit));
    } else {
        p05_current->account->cash += amount;
        p05_current->account->debt += amount;
        p05_current->account->total_borrowed += amount;
        prfmsg(BANKPAID, format_number(p05_current->account->debt));
    }
}
#else
void   bank_borrow(long amount);
#endif

/* NE 0007:0c89. */
#ifdef CT_BUILD_bank_repay
/* Bank repay.
 * Original address: 0x004093D4.
 */
void   bank_repay(long amount)
{
    if (amount <= 0L) {
        prfmsg(HELPVELO);
    } else if (p05_current->account->cash < amount) {
        prfmsg(BANKUOWE);
    } else {
        p05_current->account->debt -= amount;
        p05_current->account->cash -= amount;
        if (p05_current->account->debt < 0L)
            p05_current->account->debt = 0L;
        prfmsg(BANKNOTE, format_number(amount), format_number(p05_current->account->debt));
    }
}
#else
void   bank_repay(long amount);
#endif

/* NE 0007:0d85. */
#ifdef CT_BUILD_cmd_report
/* Download a saved report.
 * Original address: 0x00409473.
 */
void   cmd_report(void)
{
    if (margc == 2) {
        if (sameto(p05_argv[1], p05_word_list)) {
            list_provinces(p05_owner);
        } else if (sameto(p05_argv[1], p05_word_account)) {
            prfmsg(BANKACCT, p05_current->account->nation,
                format_number(p05_current->account->score),
                format_number(p05_current->account->cash), p05_current->account->kills,
                (p05_current->account->flags & 1) ? p05_word_active : p05_word_inactive);
        } else {
            prfmsg(HELPBUIL);
        }
    } else {
        prfmsg(HELPBUIL);
    }
    outprf(usrnum);
}
#else
void   cmd_report(void);
#endif

/* NE 0007:0eaf. */
#ifdef CT_BUILD_list_provinces
/* List provinces.
 * Original address: 0x00409567.
 */
void   list_provinces(char  *owner)
{
    long total_score = 0L;
    long total_cash = 0L;
    P05Record record;
    setbtv(p05_map_db);
    stzcpy(record.owner, owner, 30);
    prfmsg(PVLDTL, owner);
    if (qrybtv(record.owner, 1, 55)) {
        do {
            gabbtv(&record, absbtv(), 1);
            if (!sameas(owner, record.owner))
                break;
            prfmsg(PVLNONE, record.row, record.col, format_number(record.population), format_number(record.troops),
                record.name, record.nukes);
            total_score += record.population;
            total_cash += record.troops;
        } while (qnpbtv(56));
        prfmsg(STKORCUS, format_number(total_score), format_number(total_cash));
    } else {
        prfmsg(PVLFOOT);
    }
}
#else
void   list_provinces(char  *owner);
#endif

/* NE 0007:0fef. */
#ifdef CT_BUILD_cmd_self_destruct
/* Start or cancel the self destruct countdown.
 * Original address: 0x00409671.
 */
void   cmd_self_destruct(void)
{
    int distance;
    P05User  *user;
    int i;
    if (margc != 2) { prfmsg(HELPWHO); send_to_channel(usrnum); return; }
    {
        if (sameas(p05_argv[1], p05_word_enable)) {
            for (i = 0, user = p05_users; i < nterms; ++i, ++user) {
                if (user->flags & 1) {
                    distance = tank_distance(p05_current->tank, user->tank);
                    if (distance < 10 && i != usrnum) {
                        prfmsg(SELFTICK);
                        outprf(i);
                    }
                }
            }
            clrprf();
            p05_current->self_destruct = 10;
            prfmsg(SELFOST, p05_current->self_destruct);
        } else if (sameas(p05_argv[1], p05_word_disable)) {
            p05_current->self_destruct = 0;
            prfmsg(SCANECMU);
        } else {
            prfmsg(HELPWHO);
        }
    
        send_to_channel(usrnum);
        return;
    }
    
}
#else
void   cmd_self_destruct(void);
#endif

/* NE 0007:1121. */
#ifdef CT_BUILD_cmd_send
/* Send a radio message.
 * Original address: 0x0040977D.
 */
void   cmd_send(void)
{
    int i;
    if (margc == 1) {
        prfmsg(HELPENCR); send_to_channel(usrnum); return;
    } else if (tolower((unsigned char)p05_argv[1][0]) == 'x') {
        rstrin();
        prfmsg(SENTX, p05_current->tank->name, p05_argv[2]);
        for (i = 0; i < nterms; ++i)
            if (i != p05_channel && (p05_users[i].flags & 1) && p05_users[i].encrypt_key == p05_users[usrnum].encrypt_key)
                outprf(i);
        clrprf();
        prfmsg(ENCRCUR);
    } else {
        p05_current->flags &= ~8;
        rstrin();
        prfmsg(SENT, p05_current->tank->name, p05_argv[1]);
        for (i = 0; i < nterms; ++i)
            if (i != p05_channel && (p05_users[i].flags & 1) && !(p05_users[i].flags & 8))
                outprf(i);
        clrprf();
        prfmsg(SENDX);
    }
    send_to_channel(usrnum);
}
#else
void   cmd_send(void);
#endif

/* NE 0007:12c2. */
#ifdef CT_BUILD_cmd_encrypt
/* Set the radio encryption key.
 * Original address: 0x004098BB.
 */
void   cmd_encrypt(void)
{
    if (margc == 1) {
        prfmsg(ENCRNEW, p05_current->encrypt_key);
    
        send_to_channel(usrnum);
        return;
    } else if (margc != 2 || (_ctype[(unsigned char)p05_argv[1][0] + 1] & 12)) {
        prfmsg(HELPSILE);
    
        send_to_channel(usrnum);
        return;
    } else {
        p05_current->encrypt_key = atol(p05_argv[1]);
        prfmsg(SILENT, p05_current->encrypt_key);
    
        send_to_channel(usrnum);
        return;
    }
    
}
#else
void   cmd_encrypt(void);
#endif

/* NE 0007:136c. */
#ifdef CT_BUILD_cmd_silence
/* Toggle radio silence.
 * Original address: 0x0040995D.
 */
void   cmd_silence(void)
{
    p05_current->flags |= 8;
    prfmsg(DISPAFV);
    send_to_channel(usrnum);
}
#else
void   cmd_silence(void);
#endif

/* NE 0007:139b. */
#ifdef CT_BUILD_cmd_who
/* List the players in the game.
 * Original address: 0x0040997D.
 */
void   cmd_who(void)
{
    register int i;
    if (margc != 1) {
        prfmsg(HELPREPA);
    
        send_to_channel(usrnum);
        return;
    } else {
        for (i = 0; i < nterms; ++i) {

            if (p05_users[i].flags & 1)
                prfmsg(FORHELP, p05_users[i].account,
                    p05_users[i].account->nation[0] == 0 ? "unknown allegiance" : p05_users[i].account->nation);
        }
    
        send_to_channel(usrnum);
        return;
    }
    
}
#else
void   cmd_who(void);
#endif




#undef PART01_SEGMENT
#undef PART03_SEGMENT
#undef PART04_SEG
