/* part04.c - DOS Cybertank routines from tank_bearing through run_antimissile. */

#include <stddef.h>
#include "gcomm.h"
#include "majorbbs.h"
#include "cybtank.h"
/* Cybertank shard part04. Layout names describe recovered fields.
 * Reproduce with: python build/part04/verify.py
 * Compile subsets: PART04_SEG=5; PART04_SEG=6; and
 * PART04_SEG=5 with PART04_SWITCH_ONLY. See the isolated stage driver for
 * earlier-segment helper definitions needed by Borland local-call selection.
 * Base flags: -c -ml -2 -O1 -Z- -W-; local optimization pragmas below are
 * required by the observed register and switch-selector code generation.
 */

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
#include <math.h>
#include <stdlib.h>
#include <stdio.h>
#include "../INFCTMSG.H"
#pragma option -Oc
#pragma option -Og
#ifndef PART04_SEG
#define PART04_SEG 5
#endif

extern Session far *far current_session; /* Active channel state */

extern char north_text[];         /* Used by heading_name */

extern char northeast_text[];     /* Used by heading_name */

extern char east_text[];          /* Used by heading_name */

extern char southeast_text[];     /* Used by heading_name */

extern char south_text[];         /* Used by heading_name */

extern char southwest_text[];     /* Used by heading_name */

extern char west_text[];          /* Used by heading_name */

extern char northwest_text[];     /* Used by heading_name */

extern char no_heading_text[];    /* Used by heading_name */

extern char effortlessly_text[];  /* Used by victory_text */

extern char handily_text[];       /* Used by victory_text */

extern char defeated_text[];      /* Used by victory_text */

extern char narrowly_text[];      /* Used by victory_text */

extern char barely_text[];        /* Used by victory_text */

extern char easily_text[];        /* Used by victory_text */

extern char miraculously_text[];  /* Used by victory_text */

extern int far map_size;          /* Map size */

extern int far weapon_type_count; /* Weapon type count */

extern int far antimissile_percent; /* Antimissile percent */

extern char incoming_error[];     /* Incoming error */

extern char outgoing_error[];     /* Outgoing error */

extern char missile_error_format[]; /* Missile error format */

extern int far mechanoid_count;   /* Mechanoid count */

extern Session far *far sessions; /* Session table indexed by channel */

extern FILE *far infct_messages; /* Game message catalog */

extern WeaponType far weapon_types[16]; /* Weapon types */

extern SystemType far system_types[5]; /* System types */

extern Terrain far terrain_types[7]; /* Terrain symbols and combat modifiers */

extern TankModel far tank_models[14]; /* Tank models */

extern FILE *far daily_log; /* Daily activity log stream */

extern struct btvblk far *far tank_db; /* Btrieve handle for tank records */

extern char combat_log[];         /* Combat log */

extern char province_number_format[]; /* Province number format */

extern char province_text_format[]; /* Used by destroy_tank */

extern char guard_won_log[];      /* Guard won log */

extern char army_won_log[];       /* Army won log */

extern char far scratch_text[80]; /* Shared by attack_troops and destroy_tank */

extern struct user far *far user; /* Host user record */

extern ChassisType far chassis_types[5]; /* Chassis types */

extern FireControlType far fire_control_types[5]; /* Fire control types */

extern int far shield_absorption; /* Shield absorption */

extern int far screen_absorption; /* Screen absorption */

extern struct btvblk far *far province_db; /* Btrieve handle for map provinces */

extern int load_key[2];           /* Load key */

extern char province_read_error[]; /* Province read error */

extern char hull_text[];          /* Used by repair_tank */

#if PART04_SEG == 5
#ifndef PART04_SWITCH_ONLY
/* 0005:072e */
/* Find the bearing from one tank to another. */
int far _loadds tank_bearing(Tank far *a,Tank far *b)
{
    int result;                   /* Result from zone_bearing */
    result=zone_bearing(a->prov_col*30+a->zone_col,
        map_size*15-(a->prov_row*15+a->zone_row),
        b->prov_col*30+b->zone_col,
        map_size*15-(b->prov_row*15+b->zone_row));
    return result;
}
/* 0005:07a8: signed bearing from the positive vertical axis. */
int far _loadds zone_bearing(int x1,int y1,int x2,int y2)
{
    int result;                   /* Result */
    int dx=x2-x1,dy=y2-y1;        /* Dx */
    double distance,ratio,angle;  /* Result from sqrt, Ratio, Result from asin */
    distance=sqrt(pow(dx,2.0)+pow(dy,2.0));
    if(distance==0) return 0;
    ratio=dx/distance;
    angle=asin(ratio)*180.0/3.1415926;
    if(dx>=0 && dy>=0) angle=angle;
    else if(dx>=0 && dy<0) angle=180.0-angle;
    else if(dx<0 && dy>=0) angle=angle;
    else if(dx<0 && dy<0) angle=-(180.0+angle);
    result=angle;
    return result;
}
#endif
#ifdef PART04_SWITCH_ONLY
/* Copy propagation removes the switch selector temporary in this routine. */
#pragma option -Op
/* 0005:08d2 */
/* Return the compass name for a heading. */
char far * far _loadds heading_name(int heading)
{
    char far *name;               /* Display name */
    switch(heading) {
    case 0:name=north_text;break;
    case 45:name=northeast_text;break;
    case 90:name=east_text;break;
    case 135:name=southeast_text;break;
    case 180:name=south_text;break;
    case 225:name=southwest_text;break;
    case 270:name=west_text;break;
    case 315:name=northwest_text;break;
    default:name=no_heading_text;break;
    }
    return name;
}
#endif
#ifndef PART04_SWITCH_ONLY
/* 0005:0976: round signed degrees to the eight compass headings. */
int far _loadds nearest_heading(int angle)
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
/* 0005:09d8 */
/* Count buildings. */
int far _loadds count_buildings(int mask)
{
    int count=0,row,column;       /* Count */
    for(row=0;row<15;row++)
        for(column=0;column<30;column++)
            if(mask & current_session->province->buildings[row * 30 + column]) count++;
    return count;
}
/* 0005:0a1f */
/* Return the cover offered by the current terrain. */
short far _loadds terrain_cover(Session far *actor)
{
    short terrain,result;         /* Terrain, Result */
    terrain=actor->province->terrain[actor->tank->zone_row*30+actor->tank->zone_col];
    result=terrain_types[terrain].cover;
    return result;
}
/* 0005:0a74 */
/* Test whether the tank occupies the neutral province. */
short far _loadds in_neutral_zone(Session far *actor)
{
    if(neutral_zone_enabled && actor->tank->prov_row==neutral_zone_row &&
       actor->tank->prov_col==neutral_zone_col) return 1;
    return 0;
}
/* 0005:0ac4 */
/* Damage tank. */
void far _loadds damage_tank(Session far *actor,int damage,int attacker)
{
    if(actor->channel>nterms && attacker>=0 && attacker<nterms) {
        actor->target=attacker;
        actor->target_type=2;
    }
    if(actor->tank->systems[0].flags&2) {
        if(damage<=shield_absorption) { prfmsg(SHIALL); goto flush; }
        prfmsg(SHISOME);
        send_to_channel(actor->channel);
        damage-=shield_absorption;
    }
    if(actor->tank->systems[1].flags&2) {
        if(damage<=screen_absorption) { prfmsg(SCRALL); goto flush; }
        prfmsg(SCRSOME);
        send_to_channel(actor->channel);
        damage-=screen_absorption;
    }
    actor->tank->damage=actor->tank->damage+damage;
    if(actor->channel!=attacker) actor->last_attacker=attacker;
    if(actor->tank->damage>actor->tank->max_damage) destroy_tank(actor);
    else if(rand()%101<=damage) {
        damage_component(actor,damage);
flush:
        send_to_channel(actor->channel);
    }
}
/* 0005:0c0f */
/* Damage component. */
void far _loadds damage_component(Session far *actor,int damage)
{
    int slot;                     /* Result from rand */
    int roll=rand()%101;          /* Roll */
    if(roll<30) {
        slot=rand()%10;
        if(actor->tank->weapons[slot].flags&1) {
            actor->tank->weapons[slot].damage+=damage;
            if(actor->tank->weapons[slot].damage>30) {
                actor->tank->weapons[slot].flags=4;
                prfmsg(DCRDEST,weapon_types[actor->tank->weapons[slot].type].name);
            } else {
                prfmsg(DCRDAMG,weapon_types[actor->tank->weapons[slot].type].name);
                actor->tank->weapons[slot].flags &= ~2;
            }
        } else prfmsg(DCRMINOR);
    } else if(roll<60) {
        slot=rand()%10;
        if(actor->tank->systems[slot].flags&1) {
            actor->tank->systems[slot].damage+=damage;
            if(actor->tank->systems[slot].damage>30) {
                actor->tank->systems[slot].flags=4;
                prfmsg(DCRDEST,system_types[actor->tank->systems[slot].type].name);
            } else {
                prfmsg(DCRDAMG,system_types[actor->tank->systems[slot].type].name);
                actor->tank->systems[slot].flags &= ~2;
            }
        } else prfmsg(DCRMINOR);
    } else if(roll<80) {
        prfmsg(DCRDAMG,chassis_types[actor->tank->chassis].name);
        actor->tank->chassis_damage=damage;
        actor->tank->speed=0;
        actor->tank->new_speed=0;
        actor->tank->heading=actor->tank->new_heading;
    } else if(roll<90) {
        prfmsg(DCRDAMG,fire_control_types[actor->tank->fire_control].name);
        actor->tank->fire_control_damage=damage;
        actor->target_type=1;
    } else prfmsg(DCRMINOR);
}
/* 0005:0e8f: award the attacker and retire the destroyed tank. */
void far _loadds destroy_tank(Session far *actor)
{
    Session far *attacker;        /* Attacker */
    long cash,points;             /* Money carried, Points */
    int victim,killer;            /* Victim, Killer */
    victim=actor->channel;
    killer=actor->last_attacker;
    if(killer>=0 && killer<=nterms+mechanoid_count && (sessions[killer].flags&1)) {
        attacker=&sessions[killer];
        attacker->tank->kills++;
        attacker->account->kills++;
        if(victim>=nterms) points=tank_models[actor->tank->model].kill_score;
        else points=tank_models[actor->tank->model].kill_score+actor->account->score*0.05;
        attacker->account->score+=points;
        attacker->account->combat_score+=points;
        if(victim>=nterms) cash=rand()%tank_models[actor->tank->model].price+tank_models[actor->tank->model].price/2L+1L;
        else {
            cash=actor->account->cash*0.01;
            actor->account->cash-=cash;
            if(actor->account->cash<0) actor->account->cash=0;
        }
        attacker->account->cash+=cash;
        if(nterms>victim && nterms>killer)
            fprintf(daily_log,combat_log,attacker->tank,
                victory_text(attacker->tank->damage,attacker->tank->max_damage),actor->tank);
        prfmsg(WHODUNIT,attacker->tank->name,
            victory_text(attacker->tank->damage,attacker->tank->max_damage),
            actor->tank->name);
        send_to_all();
        prfmsg(SALVAGE,actor->tank->name,l2as(points),l2as(cash));
        send_to_channel(killer);
    } else {
        if(killer==-99) {
            /* Shared province-name scratch buffer. */
            if(actor->province->name[0]==0)
                sprintf(scratch_text,province_number_format,actor->province->row,actor->province->col);
            else sprintf(scratch_text,province_text_format,actor->province->name);
            if(actor->province->buildings[actor->tank->zone_row * 30 + actor->tank->zone_col]&1)
                fprintf(daily_log,guard_won_log,scratch_text,
                    actor->account->nation[0]==0?actor->account->userid:actor->account->nation);
            else fprintf(daily_log,army_won_log,scratch_text,
                    actor->account->nation[0]==0?actor->account->userid:actor->account->nation);
        }
        prfmsg(WHODIED,actor->tank->name);
        send_to_all();
    }
    if(actor->channel>=nterms) create_mechanoid(actor->channel);
    else {
        setbtv(tank_db);
        if(obtbtv(NULL,actor->tank,1,5)) delbtv();
        sessions[victim].flags &= ~1;
        user[victim].substt=1;
        btupmt(victim,0);
        prfmsg(SHRTMENU);
        outprf(victim);
    }
}
/* 0005:1392 */
/* Choose the victory description from the opposing strengths. */
char far * far _loadds victory_text(int strength,int resistance)
{
    char far *description;        /* Description */
    int percent=(double)strength/(double)resistance*100.0; /* Percent */
    if(percent<5) description=effortlessly_text;
    else if(percent>=20) {
        if(percent<40) description=handily_text;
        else if(percent<60) description=defeated_text;
        else if(percent<80) description=narrowly_text;
        else if(percent<95) description=barely_text;
        else if(percent<100) { easily: description=easily_text; }
        else description=miraculously_text;
    } else goto easily;
    return description;
}
/* 0005:142f */
/* Load province. */
int far _loadds load_province(int x,int y)
{
    int found;                    /* Result from obtbtv */
    setbtv(province_db);
    load_key[0]=x;
    load_key[1]=y;
    found=obtbtv(current_session->province,load_key,0,5);
    if(!found) {
        prf(province_read_error);
        outprf(usrnum);
    }
    return found;
}
#endif
#else
/* 0006:0000 */
/* Advance the tanks for this movement tick. */
void far _loadds movement_tick(void)
{
    int i;
    setmbk(infct_messages);
    current_session=sessions;
    for(usrnum=0;usrnum<nterms+mechanoid_count;current_session++,usrnum++) {
        if(current_session->flags&1) {
            if(current_session->tank->heading!=current_session->tank->new_heading) turn_tank();
            if(current_session->tank->speed!=current_session->tank->new_speed) change_speed();
            for(i=0;i<current_session->tank->speed;i++) move_tank();
            clrprf();
        }
    }
    rtkick(10,movement_tick);
}
/* 0006:01e0 */
/* Move tank. */
void far _loadds move_tank(void)
{
    int row,column,x,y,changed,terrain; /* Vertical map coordinate, Column, Changed, Terrain */
    row=current_session->tank->zone_row;
    column=current_session->tank->zone_col;
    x=current_session->tank->prov_row;
    y=current_session->tank->prov_col;
    switch(current_session->tank->heading) {
    case 0:row--;break;
    case 45:row--;column++;break;
    case 90:column++;break;
    case 135:column++;row++;break;
    case 180:row++;break;
    case 225:row++;column--;break;
    case 270:column--;break;
    case 315:column--;row--;break;
    default:current_session->tank->heading=0;break;
    }
    if(row<0) { row=14; if(--x<0) x=map_size-1; }
    if(row>=15) { row=0; if(++x>=map_size) x=0; }
    if(column<0) { column=29; if(--y<0) y=map_size-1; }
    if(column>=30) { column=0; if(++y>=map_size) y=0; }
    if(current_session->tank->prov_col!=y || current_session->tank->prov_row!=x) {
        changed=1;
        load_province(x,y);
    }
    terrain=current_session->province->terrain[row * 30 + column];
    if(current_session->tank->terrain_limit<terrain) {
        prfmsg(NOTTHERE,terrain_types[terrain].name);
        current_session->tank->speed=0;
        current_session->tank->new_speed=0;
        /* The original only sets changed on a map crossing. */
        if(changed) load_province(current_session->tank->prov_row,current_session->tank->prov_col);
        send_to_channel(usrnum);
    } else {
        if(current_session->tank->prov_col!=y || current_session->tank->prov_row!=x) {
            prfmsg(ENTPROV,x,y);
            current_session->flags &= ~32;
            current_session->flags &= ~16;
            if(current_session->target_type==4) current_session->target_type=1;
            if(current_session->target_type==5) current_session->target_type=1;
            send_to_channel(usrnum);
            clrprf();
            prfmsg(ENTPROVO,current_session->tank->name);
            send_to_others_in_province(x,y);
        }
        current_session->tank->zone_row=row;
        current_session->tank->zone_col=column;
        current_session->tank->prov_row=x;
        current_session->tank->prov_col=y;
    }
}
/* 0006:056b */
/* Advance weapon reloads and missiles for this tick. */
void far _loadds weapons_tick(void)
{
    setmbk(infct_messages);
    current_session=sessions;
    for(usrnum=0;usrnum<nterms+mechanoid_count;current_session++,usrnum++) {
        if(current_session->flags&1) {
            reload_weapons();
            advance_outgoing();
            advance_incoming();
            if(current_session->combat_timer>0) current_session->combat_timer--;
            clrprf();
        }
    }
    rtkick(7,weapons_tick);
}
/* 0006:063f */
/* Reload weapons. */
void far _loadds reload_weapons(void)
{
    int i;
    for(i=0;i<10;i++) {
        if((current_session->tank->weapons[i].flags&1) &&
           current_session->tank->weapons[i].load_timer>0 &&
           --current_session->tank->weapons[i].load_timer==0) {
            prfmsg(WPNREADY,weapon_types[current_session->tank->weapons[i].type].name,i+1);
            send_to_channel(usrnum);
        }
        clrprf();
    }
}
/* 0006:0125 */
/* Turn tank. */
void far _loadds turn_tank(void)
{
    current_session->tank->heading=current_session->tank->new_heading;
    prfmsg(HEADSET,heading_name(current_session->tank->heading));
    send_to_channel(usrnum);
}
/* 0006:0188 */
/* Change speed. */
void far _loadds change_speed(void)
{
    if(current_session->tank->new_speed>current_session->tank->speed)
        current_session->tank->speed++;
    else current_session->tank->speed--;
}
/* 0006:06ed */
/* Advance incoming. */
void far _loadds advance_incoming(void)
{
    int type,slot,total;          /* Type, Slot, Total */
    for(slot=0;slot<10;slot++) {
        type=current_session->incoming[slot].weapon;
        if(type>0) {
            if(type>=weapon_type_count || usrnum<0 || usrnum>=(total=nterms+mechanoid_count) ||
               current_session->incoming[slot].attacker<0 || current_session->incoming[slot].attacker>=total) {
                prf(incoming_error);
                prf(missile_error_format,type,usrnum);
                send_to_all();
                return;
            }
            current_session->incoming[slot].distance-=weapon_types[type].speed;
            if(current_session->incoming[slot].distance<=0) {
                if((current_session->tank->systems[2].flags&2) && rand()%101<antimissile_percent) {
                    prfmsg(AMSHITIT,weapon_types[type].name);
                    send_to_channel(usrnum);
                    prfmsg(AMSGOTIT,weapon_types[type].name);
                    send_to_channel(current_session->incoming[slot].attacker);
                } else {
                    weapon_types[type].impact(type,current_session->incoming[slot].attacker,
                        current_session->tank->prov_row,current_session->tank->prov_col,
                        current_session->tank->zone_row,current_session->tank->zone_col);
                }
                clrprf();
                current_session->incoming[slot].weapon=0;
            } else {
                prfmsg(MISLCLSR,weapon_types[type].name,current_session->incoming[slot].distance);
                send_to_channel(usrnum);
            }
            clrprf();
        }
        else clrprf();
    }
}
/* 0006:095f */
/* Advance outgoing. */
void far _loadds advance_outgoing(void)
{
    int slot,type;                /* Slot, Type */
    for(slot=0;slot<10;slot++) {
        type=current_session->outgoing[slot].weapon;
        if(type>0) {
            if(type>=weapon_type_count || usrnum<0 || usrnum>=nterms+mechanoid_count ||
               current_session->outgoing[slot].prov_row<0 || current_session->outgoing[slot].prov_col<0 ||
               current_session->outgoing[slot].zone_row<0 || current_session->outgoing[slot].zone_col<0) {
                prf(outgoing_error);
                prf(missile_error_format,type,usrnum);
                send_to_all();
                return;
            }
            current_session->outgoing[slot].distance-=weapon_types[type].speed;
            if(current_session->outgoing[slot].distance<=0) {
                weapon_types[type].impact(type,usrnum,
                    current_session->outgoing[slot].prov_row,current_session->outgoing[slot].prov_col,
                    current_session->outgoing[slot].zone_row,current_session->outgoing[slot].zone_col);
                clrprf();
                current_session->outgoing[slot].weapon=0;
            } else if(current_session->outgoing[slot].distance<=5) {
                prfmsg(MISLCLS,weapon_types[type].name);
                send_to_others_in_province(current_session->outgoing[slot].prov_row,current_session->outgoing[slot].prov_col);
            }
            clrprf();
        }
    }
}
/* 0006:0b5b */
/* Repair tick. */
void far _loadds repair_tick(void)
{
    setmbk(infct_messages);
    current_session=sessions;
    for(usrnum=0;usrnum<nterms+mechanoid_count;current_session++,usrnum++) {
        if(current_session->flags&1) {
            repair_tank();
            if(current_session->tank->systems[2].flags&1) run_antimissile();
            if(current_session->tank->systems[4].flags&1) run_hologram();
            if(current_session->self_destruct>0) count_down_self_destruct();
            clrprf();
        }
    }
    rtkick(7,repair_tick);
}
/* 0006:0c5a: repair and recharge active equipment. */
void far _loadds repair_tank(void)
{
    int rate,i;                   /* Rate */
    int equipment_type;           /* Equipment type */
    if(current_session->tank->flags&1) rate=10;
    else rate=2;
    for(i=0;i<10;i++) {
        if((current_session->tank->systems[i].flags&1) && current_session->tank->systems[i].damage>0) {
            current_session->tank->systems[i].damage-=rate;
            if(current_session->tank->systems[i].damage<=0) {
                current_session->tank->systems[i].damage=0;
                prfmsg(DCRDONE,system_types[current_session->tank->systems[i].type].name);
                send_to_channel(usrnum);
            }
        }
    }
    for(i=0;i<10;i++) {
        if((current_session->tank->weapons[i].flags&1) && current_session->tank->weapons[i].damage>0) {
            current_session->tank->weapons[i].damage-=rate;
            if(current_session->tank->weapons[i].damage<=0) {
                current_session->tank->weapons[i].damage=0;
                prfmsg(DCRDONE,weapon_types[current_session->tank->weapons[i].type].name);
                send_to_channel(usrnum);
            }
        }
    }
    if(current_session->tank->chassis_damage>0) {
        current_session->tank->chassis_damage-=rate;
        if(current_session->tank->chassis_damage<=0) {
            current_session->tank->chassis_damage=0;
            prfmsg(DCRDONE,chassis_types[current_session->tank->chassis].name);
            send_to_channel(usrnum);
        }
    }
    if(current_session->tank->fire_control_damage>0) {
        current_session->tank->fire_control_damage-=rate;
        if(current_session->tank->fire_control_damage<=0) {
            current_session->tank->fire_control_damage=0;
            prfmsg(DCRDONE,fire_control_types[current_session->tank->fire_control].name);
            send_to_channel(usrnum);
        }
    }
    if((current_session->tank->flags&1) && current_session->tank->damage>0) {
        current_session->tank->damage-=rate;
        if(current_session->tank->damage<=0) {
            current_session->tank->damage=0;
            prfmsg(DCRDONE,hull_text);
            send_to_channel(usrnum);
        }
    }
    if(current_session->tank->flags&1) {
        for(i=0;i<10;i++) {
            if(current_session->tank->weapons[i].flags&1) {
                equipment_type=current_session->tank->weapons[i].type;
                if(current_session->tank->weapons[i].ammo<weapon_types[equipment_type].max_ammo) {
                    current_session->tank->weapons[i].ammo+=5;
                    if(current_session->tank->weapons[i].ammo>=weapon_types[equipment_type].max_ammo) {
                        current_session->tank->weapons[i].ammo=weapon_types[equipment_type].max_ammo;
                        if(weapon_types[equipment_type].flags&2)
                        prfmsg(REPLOADE,weapon_types[equipment_type].name);
                        else prfmsg(REPLOADA,weapon_types[equipment_type].name);
                    }
                }
            }
        }
        for(i=0;i<10;i++) {
            if(current_session->tank->systems[i].flags&1) {
                equipment_type=current_session->tank->systems[i].type;
                if(current_session->tank->systems[i].timer < system_types[equipment_type].timer ||
                current_session->tank->systems[i].counter < system_types[equipment_type].counter) {
                    current_session->tank->systems[i].timer=system_types[equipment_type].timer;
                    current_session->tank->systems[i].counter=system_types[equipment_type].counter;
                    current_session->tank->systems[i].flags &= ~4;
                }
            }
        }
    }
}

/* 0006:1201 */
/* Run antimissile. */
void far _loadds run_antimissile(void)
{
    if((current_session->tank->systems[2].flags&2) &&
       --current_session->tank->systems[2].counter<=0) {
        prfmsg(AMSEMPTY);
        send_to_channel(usrnum);
        current_session->tank->systems[2].flags &= ~2;
        current_session->tank->systems[2].counter=0;
    }
    if(current_session->tank->systems[2].flags&2) {
        if(++current_session->tank->systems[2].value>=30) {
            prfmsg(AMSOVHET);
            send_to_channel(usrnum);
            current_session->tank->systems[2].flags &= ~2;
            current_session->tank->systems[2].value+=10;
        } else if(current_session->tank->systems[2].value==28) {
            prfmsg(AMSCRITL);
            send_to_channel(usrnum);
        }
    } else if(current_session->tank->systems[2].value>0)
        current_session->tank->systems[2].value--;
}
#endif
