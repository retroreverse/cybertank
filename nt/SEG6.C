/* SEG6.C - NT Cybertank routines from tank_bearing through cmd_who. */

extern unsigned char armors[];    /* Armors */
extern unsigned char ct_cloak[];  /* Cloak */
extern unsigned char ct_current[]; /* Current */
extern unsigned char ct_extra_sessions[]; /* Extra sessions */
extern unsigned char ct_messages[]; /* Module message catalog */
extern unsigned char ct_ams_intercept_chance[]; /* Ams intercept chance */
extern unsigned char ct_hunt_gang_up[]; /* Hunt gang up */
extern unsigned char ct_hunt_minimum_kills[]; /* Hunt minimum kills */
extern unsigned char ct_hunt_range[]; /* Hunt range */
extern unsigned char ct_other[];  /* Other */
extern unsigned char ct_sessions[]; /* Session table indexed by channel */
extern unsigned char ct_skills[]; /* Skills */
extern unsigned char ct_weapons[]; /* Weapons */
extern unsigned char ct_world_size[]; /* World size */
extern unsigned char weapon_count[]; /* Weapon count */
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
    short /* +0x00 */ row, /* +0x02 */ col; /* Vertical map coordinate, Horizontal map coordinate */
    char /* +0x04 */ owner[30], /* +0x22 */ name[30]; /* Owner, Display name */
    unsigned char /* +0x40 */ terrain[15][30], /* +0x202 */ buildings[15][30];
} P4Map;
typedef struct { int /* +0x00 */ flags, /* +0x04 */ type, /* +0x08 */ damage, /* +0x0C */ reload_time, /* +0x10 */ load_timer, /* +0x14 */ ammo; } P4Equipment;
typedef struct {
    char /* +0x00 */ userid[30];  /* BBS account identifier */
    short /* +0x1E */ id;         /* Id */
    char /* +0x20 */ name[30];    /* Display name */
    short /* +0x3E */ model, /* +0x40 */ hull, /* +0x42 */ chassis, /* +0x44 */ chassis_damage, /* +0x46 */ fire_control, /* +0x48 */ fire_control_damage, /* +0x4A */ armor; /* Model, Hull, Chassis, Chassis damage, Fire control, Fire control damage, Equipped armor */
    short /* +0x4C */ heading, /* +0x4E */ new_heading, /* +0x50 */ top_speed, /* +0x52 */ terrain_limit, /* +0x54 */ speed, /* +0x56 */ new_speed; /* Heading, New heading, Maximum movement speed, Terrain limit, Speed, New speed */
    short /* +0x58 */ prov_row, /* +0x5A */ prov_col, /* +0x5C */ zone_row, /* +0x5E */ zone_col; /* Prov row, Prov col, Zone row, Zone col */
    short /* +0x60 */ max_damage, /* +0x62 */ damage, /* +0x64 */ kills, /* +0x66 */ flags; /* Damage the hull can withstand, Base damage per hit, Kills, Flags */
    P4Equipment /* +0x68 */ weapons[10], /* +0x158 */ systems[10]; /* Weapons, Systems */
} P4Position;
typedef struct {
    int /* +0x00 */ type, /* +0x04 */ target, /* +0x08 */ countdown; /* Type, Target, Countdown */
} P4Shot;
typedef struct {
    int /* +0x00 */ type, /* +0x04 */ prov_row, /* +0x08 */ prov_col, /* +0x0C */ zone_row, /* +0x10 */ zone_col, /* +0x14 */ countdown; /* Type, Prov row, Prov col, Zone row, Zone col, Countdown */
} P4AreaShot;
typedef struct {
    char /* +0x00 */ userid[30];  /* BBS account identifier */
    long /* +0x20 */ score, /* +0x24 */ ruler_score, /* +0x28 */ combat_score, /* +0x2C */ cash; /* Accumulated points, Ruler score, Combat score, Money carried */
    short /* +0x30 */ kills;      /* Kills */
    long /* +0x34 */ population;  /* Population */
    short /* +0x38 */ flags, /* +0x3A */ last_tank_id; /* Flags, Last tank id */
    char /* +0x3C */ nation[1];   /* Nation */
} P4Profile;
typedef struct {
    short /* +0x00 */ channel;    /* Channel */
    char /* +0x02 */ letter;      /* Letter */
    int /* +0x04 */ flags, /* +0x08 */ encrypt_key, /* +0x0C */ target, /* +0x10 */ target_type; /* Flags, Encrypt key, Target, Target type */
    int /* +0x14 */ aim_prov_row, /* +0x18 */ aim_prov_col, /* +0x1C */ aim_zone_row, /* +0x20 */ aim_zone_col; /* Aim prov row, Aim prov col, Aim zone row, Aim zone col */
    int /* +0x24 */ last_attacker, /* +0x28 */ self_destruct, /* +0x2C */ combat_timer; /* Last attacker, Self destruct, Combat timer */
    P4Shot /* +0x30 */ incoming[10]; /* Incoming */
    P4AreaShot /* +0xA8 */ outgoing[10]; /* Outgoing */
    P4Profile * /* +0x198 */ account; /* Current player account */
    P4Map * /* +0x19C */ province; /* Current map province */
    P4Position * /* +0x1A0 */ tank; /* Active tank record */
} P4Actor;
typedef struct {
    char * /* +0x00 */ name;      /* Display name */
    void (* /* +0x04 */ fire)(void); /* Weapon firing callback */
    void (* /* +0x08 */ impact)(int, int, int, int, int, int); /* Handler invoked when the shot lands */
    int /* +0x0C */ max_ammo, /* +0x10 */ range, /* +0x14 */ reload_time, /* +0x18 */ speed, /* +0x1C */ blast_radius, /* +0x20 */ flags, /* +0x24 */ damage;
    long /* +0x28 */ price;       /* Purchase price */
} P4Weapon;
typedef struct {
    char * /* +0x00 */ code, * /* +0x04 */ name; /* Code, */
    int /* +0x08 */ timer, /* +0x0C */ counter, /* +0x10 */ unk_0x10; /* Timer, Counter, Unk 0x10 */
    long /* +0x14 */ price;       /* Purchase price */
} P4System;
typedef struct { char * /* +0x00 */ name; int /* +0x04 */ terrain_limit, /* +0x08 */ top_speed; long /* +0x0C */ price; } P4Engine;
typedef struct {
    char * /* +0x00 */ name;      /* Display name */
    int /* +0x04 */ accuracy, /* +0x08 */ target_range, /* +0x0C */ sight_range, /* +0x10 */ reliability; /* Accuracy, Target range, Sight range, Reliability */
    long /* +0x14 */ price;       /* Purchase price */
} P4Drive;
#pragma pack()
extern P4Actor  *  p4_current;    /* P4 current */
extern char p4_north[];           /* P4 north */
extern char p4_northeast[];       /* P4 northeast */
extern char p4_east[];            /* P4 east */
extern char p4_southeast[];       /* P4 southeast */
extern char p4_south[];           /* P4 south */
extern char p4_southwest[];       /* P4 southwest */
extern char p4_west[];            /* P4 west */
extern char p4_northwest[];       /* P4 northwest */
extern char p4_unknown[];         /* P4 unknown */
extern char p4_effortlessly[];    /* P4 effortlessly */
extern char p4_handily[];         /* P4 handily */
extern char p4_defeated[];        /* P4 defeated */
extern char p4_narrowly[];        /* P4 narrowly */
extern char p4_barely[];          /* P4 barely */
extern char p4_easily[];          /* P4 easily */
extern char p4_miraculously[];    /* P4 miraculously */
extern int  p4_map_height;        /* P4 map height */
extern int  p4_weapon_count;      /* P4 weapon count */
extern int  p4_deflection;        /* P4 deflection */
extern char p4_direct_error[];    /* P4 direct error */
extern char p4_area_error[];      /* P4 area error */
extern char p4_dispatch_error[];  /* P4 dispatch error */
void   send_to_others_in_province(int x,int y);
extern int  p4_npcs;              /* P4 npcs */
extern P4Actor  *  p4_actors;     /* P4 actors */
extern void  *  p4_messages;      /* P4 messages */
extern P4Weapon  p4_weapons[];    /* P4 weapons */
extern P4System  p4_systems[];    /* P4 systems */
#pragma pack(4)
typedef struct {
    unsigned char /* +0x00 */ symbol; /* Symbol */
    char * /* +0x04 */ name;      /* Display name */
    int /* +0x08 */ cover;        /* Cover */
    char * /* +0x0C */ color;     /* Color */
} P4Terrain;
#pragma pack()
extern P4Terrain  p4_terrains[];  /* P4 terrains */
#pragma pack(4)
typedef struct {
    char * /* +0x00 */ name;      /* Display name */
    int /* +0x04 */ hull, /* +0x08 */ chassis, /* +0x0C */ fire_control, /* +0x10 */ armor; /* Hull, Chassis, Fire control, Equipped armor */
    int /* +0x14 */ weapons[10], /* +0x3C */ systems[10]; /* Weapons, Systems */
    long /* +0x64 */ price;       /* Purchase price */
    int /* +0x68 */ spawn_chance, /* +0x6C */ kill_score; /* Spawn chance, Kill score */
} P4Model;
#pragma pack()
extern P4Model  p4_models[];      /* P4 models */
extern FILE  *  p4_log;           /* P4 log */
extern void  *  p4_tank_db;       /* P4 tank database */
extern char p4_combat_line[];     /* P4 combat line */
extern char p4_province_format[]; /* P4 province format */
extern char p4_string_format[];   /* P4 string format */
extern char p4_guard_line[];      /* P4 guard line */
extern char p4_army_line[];       /* P4 army line */
extern char  p4_province_buffer[]; /* Used by destroy_tank */
extern struct user  *  p4_bbs_users; /* P4 BBS users */
void   create_mechanoid(int channel);
char  *   victory_text(int strength,int resistance);
int   load_province(int x,int y);
extern P4Engine  p4_engines[];    /* P4 engines */
extern P4Drive  p4_drives[];      /* P4 drives */
extern int  p4_shield_absorption; /* P4 shield absorption */
extern int  p4_armor_absorption;  /* P4 armor absorption */
void   destroy_tank(P4Actor  *actor);
void   damage_component(P4Actor  *actor,int damage);
extern void  *  p4_province_db;   /* P4 province database */
extern short p4_key[2];           /* P4 key */
extern char p4_db_error[];        /* P4 database error */
extern char p4_armor_name[];      /* P4 armor name */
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
 */
int   tank_bearing(CtPosition  *a,CtPosition  *b)
{
    int result;                   /* Result from zone_bearing */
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
 */
int   zone_bearing(int x1,int y1,int x2,int y2)
{
    int result;                   /* Result */
    int dx=x2-x1,dy=y2-y1;        /* Dx */
    double distance,ratio,angle;  /* Result from sqrt, Ratio, Result from asin */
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
 */
char  *   heading_name(int heading)
{
    char  *name;                  /* Display name */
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
 */
int   count_buildings(int mask)
{
    int count=0,row,column;       /* Count */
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
 */
int terrain_cover(CtActor  *actor)
{
    int terrain,result;           /* Terrain, Result */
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
 */
void   damage_component(P4Actor  *actor,int damage)
{
    int slot;                     /* Result from rand */
    int roll=rand()%101;          /* Roll */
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
 */
void   destroy_tank(P4Actor  *actor)
{
    P4Actor  *attacker;           /* Attacker */
    volatile int victim;          /* Victim */
    long cash,points;             /* Money carried, Points */
    register int killer;          /* Killer */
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
 */
char  *   victory_text(int strength,int resistance)
{
    char  *description;           /* Description */
    int percent=(double)strength/(double)resistance*100.0; /* Percent */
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
 */
int   load_province(int x,int y)
{
    int found;                    /* Result from obtbtv */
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
 */
void   move_tank(void)
{
    typedef P4Actor  * AliasType_p4_current;
    typedef int AliasType_p4_map_height;
    typedef P4Terrain AliasType_p4_terrains;

    int row,column,x,y,changed,terrain; /* Vertical map coordinate, Column, Changed, Terrain */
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
 */
void   advance_incoming(void)
{
    typedef P4Actor  * AliasType_p4_current;
    typedef int AliasType_p4_deflection;
    typedef int AliasType_p4_npcs;
    typedef int AliasType_p4_weapon_count;
    typedef P4Weapon AliasType_p4_weapons;

    int type,slot,total;          /* Type, Slot, Total */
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
 */
void   advance_outgoing(void)
{
    typedef P4Actor  * AliasType_p4_current;
    typedef int AliasType_p4_npcs;
    typedef int AliasType_p4_weapon_count;
    typedef P4Weapon AliasType_p4_weapons;

    int slot,type;                /* Slot, Type */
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
 */
void   repair_tank(void)
{
    typedef P4Actor  * AliasType_p4_current;
    typedef P4Drive AliasType_p4_drives;
    typedef P4Engine AliasType_p4_engines;
    typedef P4System AliasType_p4_systems;
    typedef P4Weapon AliasType_p4_weapons;

    int rate,i;                   /* Rate */
    int equipment_type;           /* Equipment type */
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
    P05Equipment /* +0x00 */ equipment[10]; /* Equipment */
    struct {
        P05Equipment /* +0x00 */ shield, /* +0x18 */ screen; /* Shield, Video memory and cursor settings */
        int /* +0x30 */ ams_flags, /* +0x34 */ ams_kind, /* +0x38 */ ams_damage, /* +0x3C */ ams_timer; /* Ams flags, Ams kind, Ams damage, Ams timer */
        int /* +0x40 */ charge;                     /* anti-missile rounds */
        int /* +0x44 */ ams_heat; /* Ams heat */
        P05Equipment /* +0x48 */ ecm; /* Ecm */
        unsigned /* +0x60 */ flags;                 /* flags of the hologram slot */
        int /* +0x64 */ hologram_kind, /* +0x68 */ hologram_damage; /* Hologram kind, Hologram damage */
        int /* +0x6C */ phase_ticks; /* Phase ticks */
        int /* +0x70 */ recovery_ticks; /* Recovery ticks */
    } /* +0x00 */ phase;
} P05Systems;
typedef struct {
    char /* +0x00 */ userid[30];  /* BBS account identifier */
    short /* +0x1E */ id;         /* Id */
    char /* +0x20 */ name[30];    /* Display name */
    short /* +0x3E */ model, /* +0x40 */ hull, /* +0x42 */ chassis, /* +0x44 */ chassis_damage; /* Model, Hull, Chassis, Chassis damage */
    short /* +0x46 */ fire_control, /* +0x48 */ fire_control_damage, /* +0x4A */ armor; /* Fire control, Fire control damage, Equipped armor */
    short /* +0x4C */ heading, /* +0x4E */ new_heading, /* +0x50 */ top_speed, /* +0x52 */ terrain_limit, /* +0x54 */ speed, /* +0x56 */ new_speed; /* Heading, New heading, Maximum movement speed, Terrain limit, Speed, New speed */
    short /* +0x58 */ prov_row, /* +0x5A */ prov_col, /* +0x5C */ zone_row, /* +0x5E */ zone_col; /* Prov row, Prov col, Zone row, Zone col */
    short /* +0x60 */ max_damage, /* +0x62 */ damage, /* +0x64 */ kills; /* Damage the hull can withstand, Base damage per hit, Kills */
    unsigned short /* +0x66 */ flags; /* Flags */
    P05Equipment /* +0x68 */ weapons[10]; /* Weapons */
    P05Systems /* +0x158 */ systems; /* Systems */
} P05Tank;
typedef struct {
    char /* +0x00 */ userid[30];  /* BBS account identifier */
    long /* +0x20 */ score, /* +0x24 */ ruler_score, /* +0x28 */ combat_score; /* Accumulated points, Ruler score, Combat score */
    long /* +0x2C */ cash;        /* Money carried */
    short /* +0x30 */ kills;      /* Kills */
    long /* +0x34 */ population;  /* Population */
    short /* +0x38 */ flags, /* +0x3A */ last_tank_id; /* Flags, Last tank id */
    char /* +0x3C */ nation[30];  /* Nation */
    long /* +0x5C */ debt, /* +0x60 */ total_borrowed; /* Debt, Total borrowed */
    char /* +0x64 */ unk_0x64[32]; /* Unk 0x64 */
} P05Account;
typedef struct {
    short /* +0x00 */ row, /* +0x02 */ col; /* Vertical map coordinate, Horizontal map coordinate */
    char /* +0x04 */ owner[30], /* +0x22 */ name[30]; /* Owner, Display name */
    unsigned char /* +0x40 */ terrain[450], /* +0x202 */ buildings[450]; /* Terrain, Buildings */
    short /* +0x3C4 */ loyalty, /* +0x3C6 */ education, /* +0x3C8 */ aggression; /* Loyalty, Education, Aggression */
    short /* +0x3CA */ farming_labor, /* +0x3CC */ refining_labor, /* +0x3CE */ mining_labor; /* Farming labor, Refining labor, Mining labor */
    short /* +0x3D0 */ grain_quality, /* +0x3D2 */ oil_quality, /* +0x3D4 */ mineral_quality; /* Grain quality, Oil quality, Mineral quality */
    short /* +0x3D6 */ grain, /* +0x3D8 */ oil, /* +0x3DA */ minerals; /* Grain, Oil, Minerals */
    long /* +0x3DC */ population, /* +0x3E0 */ troops, /* +0x3E4 */ max_troops; /* Population, Troops, Maximum troops */
    short /* +0x3E8 */ growth_rate, /* +0x3EA */ levy_rate, /* +0x3EC */ tax_rate; /* Growth rate, Levy rate, Tax rate */
    short /* +0x3EE */ orders;    /* Orders */
} P05Map;
typedef struct {
    short /* +0x00 */ channel;    /* Channel */
    char /* +0x02 */ letter;      /* Letter */
    unsigned /* +0x04 */ flags;   /* Flags */
    int /* +0x08 */ encrypt_key, /* +0x0C */ target, /* +0x10 */ target_type; /* Encrypt key, Target, Target type */
    int /* +0x14 */ aim_prov_row, /* +0x18 */ aim_prov_col, /* +0x1C */ aim_zone_row, /* +0x20 */ aim_zone_col; /* Aim prov row, Aim prov col, Aim zone row, Aim zone col */
    int /* +0x24 */ last_attacker, /* +0x28 */ self_destruct, /* +0x2C */ combat_timer; /* Last attacker, Self destruct, Combat timer */
    int /* +0x30 */ incoming[10][3], /* +0xA8 */ outgoing[10][6];
    P05Account * /* +0x198 */ account; /* Current player account */
    P05Map * /* +0x19C */ province; /* Current map province */
    P05Tank * /* +0x1A0 */ tank;  /* Active tank record */
} P05User;
typedef struct {
    char /* +0x00 */ other_systems[4][24];          /* the four rows before the hologram */
    char * /* +0x60 */ code, * /* +0x64 */ description; /* Code, */
    int /* +0x68 */ phase_ticks;  /* Phase ticks */
    int /* +0x6C */ recovery_ticks; /* Recovery ticks */
} P05Timing;
#pragma pack()
extern P05User  *  p05_current;   /* P05 current */
extern P05User  *  p05_users;     /* P05 users */
extern P05Timing  p05_timing;     /* P05 timing */
extern long  p05_deposit_limit;   /* P05 deposit limit */
extern long  p05_bank_limit;      /* P05 bank limit */
char  *  format_number(long value);
void  send_to_channel(int channel);
extern __declspec(dllimport) char  _ctype[]; /* Ctype */
extern __declspec(dllimport) char  *  p05_argv[]; /* P05 argv */

extern void  *  p05_messages;     /* P05 messages */
extern int p05_hazard_tick;       /* P05 hazard tick */

#pragma pack(4)
typedef struct {
    char  * /* +0x00 */ name;     /* Display name */
    void ( * /* +0x04 */ handler)(void); /* Handler */
    int /* +0x08 */ key_required; /* Key required */
    int /* +0x0C */ privilege_required; /* Privilege required */
    int /* +0x10 */ allowed_status; /* Allowed status */
} P05Command;
typedef struct {
    char  * /* +0x00 */ name;     /* Display name */
    int /* +0x04 */ message;      /* Message */
} P05Help;
typedef struct {
    long /* +0x00 */ flags;       /* Flags */
    unsigned long /* +0x04 */ tckrst, /* +0x08 */ tckonl; /* Tckrst, Tckonl */
    long /* +0x0C */ baud;        /* Baud */
    int /* +0x10 */ usrcls;       /* Usrcls */
    int * /* +0x14 */ keys;       /* Keys */
    int /* +0x18 */ state, /* +0x1C */ substt, /* +0x20 */ lofstt, /* +0x24 */ usetmr, /* +0x28 */ minut4, /* +0x2C */ countr, /* +0x30 */ pfnacc, /* +0x34 */ nazapc, /* +0x38 */ linlim, /* +0x3C */ lingo, /* +0x40 */ entstt; /* State, Substt, Lofstt, Usetmr, Minut4, Countr, Pfnacc, Nazapc, Linlim, Lingo, Entstt */
    void * /* +0x44 */ cltptr;    /* Cltptr */
    void (* /* +0x48 */ polrou)(void); /* Polrou */
    short /* +0x4C */ crdrat;     /* Crdrat */
} P05Session;
#pragma pack()
extern P05Command p05_commands[]; /* P05 commands */
extern P05Command  *p05_command;  /* P05 command */
extern P05Help p05_help[];        /* P05 help */
extern long  p05_help_value;      /* P05 help value */
extern __declspec(dllimport) P05Session  *  p05_session; /* P05 session */
extern __declspec(dllimport) short p05_module; /* P05 module */
extern void  *  p05_tank_db;      /* P05 tank database */
extern void  *  p05_account_db;   /* P05 account database */
extern int  p05_list_limit;       /* P05 list limit */
int  has_prefix(char  *text, char  *prefix);

extern char p05_word_tank[];      /* Used by cmd_name */
extern char p05_word_map[];       /* Used by cmd_name */
extern char p05_word_account[];   /* Shared by cmd_name and cmd_report */
extern char p05_word_balance[];   /* Used by cmd_bank */
extern char p05_word_deposit[];   /* Used by cmd_bank */
extern char p05_word_withdraw[];  /* Used by cmd_bank */
extern char p05_word_list[];      /* Used by cmd_report */
extern char p05_word_active[];    /* Used by cmd_report */
extern char p05_word_inactive[];  /* Used by cmd_report */
extern char p05_word_enable[];    /* Used by cmd_self_destruct */
extern char p05_word_disable[];   /* Used by cmd_self_destruct */
extern void  *  p05_map_db;       /* P05 map database */
extern long  p05_transfer_minimum; /* P05 transfer minimum */
extern long  p05_deposit_rate;    /* P05 deposit rate */
extern int  p05_rate;             /* P05 rate */
extern __declspec(dllimport) int  p05_other; /* P05 other */
extern __declspec(dllimport) char  *  p05_owner; /* P05 owner */
#define p05_channel usrnum
extern short p05_key[2];          /* P05 key */
int  find_online_user(char  *name);
int  tank_distance(P05Tank  *a, P05Tank  *b);

#pragma pack(4)
typedef struct {
    short /* +0x00 */ row, /* +0x02 */ col; /* Vertical map coordinate, Horizontal map coordinate */
    char /* +0x04 */ owner[30];   /* Owner */
    char /* +0x22 */ name[30];    /* Display name */
    unsigned char /* +0x40 */ terrain[450], /* +0x202 */ buildings[450]; /* Terrain, Buildings */
    short /* +0x3C4 */ loyalty, /* +0x3C6 */ education, /* +0x3C8 */ aggression; /* Loyalty, Education, Aggression */
    short /* +0x3CA */ farming_labor, /* +0x3CC */ refining_labor, /* +0x3CE */ mining_labor; /* Farming labor, Refining labor, Mining labor */
    short /* +0x3D0 */ grain_quality, /* +0x3D2 */ oil_quality, /* +0x3D4 */ mineral_quality; /* Grain quality, Oil quality, Mineral quality */
    short /* +0x3D6 */ grain, /* +0x3D8 */ oil, /* +0x3DA */ minerals; /* Grain, Oil, Minerals */
    long /* +0x3DC */ population; /* Population */
    long /* +0x3E0 */ troops;     /* Troops */
    long /* +0x3E4 */ max_troops; /* Maximum troops */
    short /* +0x3E8 */ growth_rate, /* +0x3EA */ levy_rate, /* +0x3EC */ tax_rate, /* +0x3EE */ orders; /* Growth rate, Levy rate, Tax rate, Orders */
    short /* +0x3F0 */ nukes;     /* Nukes */
    short /* +0x3F2 */ guard_percent; /* Guard percent */
    long /* +0x3F4 */ guard_troops, /* +0x3F8 */ army_troops; /* Guard troops, Army troops */
    char /* +0x3FC */ unk_0x3FC[8]; /* Unk 0x3fc */
} P05Record;
#pragma pack()

extern int  p05_bot_count;        /* P05 bot count */
extern int  p05_friendly_fire;    /* P05 friendly fire */
extern int  p05_minimum_level;    /* P05 minimum level */
extern int  p05_detection_range;  /* P05 detection range */
extern P05User  *  p05_target;    /* P05 target */
extern int p05_directions[8];     /* P05 directions */
extern char p05_error_current[];  /* P05 error current */
extern char p05_error_target[];   /* P05 error target */
#pragma pack(4)
typedef struct {
    char * /* +0x00 */ name;      /* Display name */
    void (* /* +0x04 */ fire)(void); /* Weapon firing callback */
    void (* /* +0x08 */ impact)(int, int, int, int, int, int); /* Handler invoked when the shot lands */
    int /* +0x0C */ max_ammo, /* +0x10 */ range, /* +0x14 */ reload_time, /* +0x18 */ speed, /* +0x1C */ blast_radius, /* +0x20 */ flags, /* +0x24 */ damage;
    long /* +0x28 */ price;       /* Purchase price */
} P05WeaponType;
typedef struct {
    char * /* +0x00 */ name;      /* Display name */
    int /* +0x04 */ accuracy, /* +0x08 */ target_range, /* +0x0C */ sight_range, /* +0x10 */ reliability; /* Accuracy, Target range, Sight range, Reliability */
    long /* +0x14 */ price;       /* Purchase price */
} P05TankClass;
#pragma pack()
extern P05WeaponType  p05_weapon_types[]; /* P05 weapon types */
extern P05TankClass  p05_tank_classes[]; /* P05 tank classes */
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

    P05User  *scan;               /* Scan */
    register int j;
    int bearing;                  /* Bearing */
    int distance;                 /* Distance */
    int saved_target;             /* Saved target */
    register int i;

    int kind;                     /* Kind */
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
 */
void   ground_forces_tick(void)
{
    typedef P05User  * AliasType_p05_current;
    typedef void  * AliasType_p05_messages;
    typedef P05User  * AliasType_p05_users;

    int divisor = 2;              /* Divisor */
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
 */
void   ground_forces_fire(void)
{
    typedef P05User  * AliasType_p05_current;

    int damage;                   /* Base damage per hit */
    int chance;                   /* Chance */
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
/* Locate the command table entry for the player's input. */
P05Command  *   find_command(char  *text, P05Command  *table, int count)
{
    int result;                   /* Result from strncmp */
    P05Command  *low;             /* Low */
    P05Command  *middle;          /* Middle */
    P05Command  *high;            /* High */
    int length;                   /* Result from strlen */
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
 */
void   game_input(void)
{
    char  *text;                  /* Display text */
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
 */
void   cmd_top(void)
{
    P05Account account;           /* Current player account */
    int count = 0;                /* Count */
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
 */
void   cmd_name(void)
{
    register P05User **current = &p05_current; /* Current */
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
 */
void   cmd_give(void)
{
    int found;                    /* Result from find_online_user */
    P05User  *recipient;          /* Recipient */
    long amount;                  /* Result from atol */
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
 */
void   cmd_bank(void)
{
    long amount;                  /* Result from atol */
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
 */
void   list_provinces(char  *owner)
{
    long total_score = 0L;        /* Total score */
    long total_cash = 0L;         /* Total cash */
    P05Record record;             /* Record */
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
 */
void   cmd_self_destruct(void)
{
    int distance;                 /* Result from tank_distance */
    P05User  *user;               /* Host user record */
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
