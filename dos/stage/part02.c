/* part02.c - DOS Cybertank routines from can_buy_hull through attack_troops. */

#include <stddef.h>
#include "gcomm.h"
#include "majorbbs.h"
#include "cybtank.h"
#include "../INFCTMSG.H"
/* Cybertank INFCT.DLL, part02: 23 recovered far/_loadds functions.
 * Build each function independently with build/part02/build.py. The original
 * CODE/DGROUP assignments and linked addresses are in part02_map.json.
 * Borland global expression reuse is needed in addition to the calibrated
 * size flags; reassert -Z- after -Og to retain the observed register reloads.
 * The dispatcher uses structured C with function-local optimizer settings. No raw
 * instruction bytes, copied machine-code bodies, or post-build patches are used.
 */

extern Terrain far terrain_types[7]; /* Terrain symbols and combat modifiers */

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

#pragma option -Og -Z-
extern int far margc;             /* Number of parsed command arguments */

extern char far *far margv[]; /* Command arguments supplied by the host */

extern struct user far *far usrptr; /* Current channel's session record */

/* Local ABI recovered from segment 4 references. All layouts are packed. */

extern HullType hull_types[6];    /* Hull types */
                  /* 000b:0000 */
extern ChassisType chassis_types[5]; /* Chassis types */
                /* 000b:0078 */
extern ArmorType armor_types[7];  /* Armor types */
             /* 000b:00b4 */
extern WeaponType far weapon_types[16]; /* Weapon types */
              /* 000a:0000 */
extern int far weapon_type_count; /* Weapon type count */
              /* 000a:01e0 */
extern Session far *far current_session; /* Active channel state */
    /* 0009:06a7 */
extern char hull_error[];         /* Hull error */
extern char armor_error[];        /* Armor error */
extern char chassis_error[];      /* Chassis error */
extern char weapon_error[];       /* Weapon error */

extern char help_word[];          /* Shared by shop_model and shop_hull */
extern char question_mark[];      /* Question mark */
extern char bank_format[];        /* Bank format */
extern char empty_bank_text[];    /* Used by show_weapon_banks */
extern char banks_line_end[];     /* Banks line end */

/* Check whether the selected hull can be bought. */
int far _loadds can_buy_hull(int item)
{
    if (item >= 6 || item < 0) { prfmsg(INVNUM, 6); return 0; }
    if (hull_types[item].price > current_session->account->cash) {
        prfmsg(NOTENUF); return 0;
    }
    return 1;
}
/* Install hull. */
void far _loadds install_hull(int item)
{
    if (item >= 6) catastro(hull_error, item);
    current_session->tank->hull = item;
    current_session->tank->max_damage = hull_types[item].max_damage;
    current_session->tank->damage = 0;
}
/* Check whether the selected armor can be bought. */
int far _loadds can_buy_armor(int item)
{
    if (item >= 7 || item < 0) { prfmsg(INVNUM, 7); return 0; }
    if (armor_types[item].price > current_session->account->cash) {
        prfmsg(NOTENUF); return 0;
    }
    return 1;
}
/* Install armor. */
void far _loadds install_armor(int item)
{
    if (item >= 7) catastro(armor_error, item);
    current_session->tank->armor = item;
    current_session->tank->max_damage = current_session->tank->max_damage + armor_types[item].damage_bonus;
}
/* Check whether the selected chassis can be bought. */
int far _loadds can_buy_chassis(int item)
{
    if (item >= 5 || item < 0) { prfmsg(INVNUM, 5); return 0; }
    if (chassis_types[item].price > current_session->account->cash) {
        prfmsg(NOTENUF); return 0;
    }
    if (hull_types[current_session->tank->hull].min_chassis > item) {
        prfmsg(CHASREQ, chassis_types[hull_types[current_session->tank->hull].min_chassis].name,
               hull_types[current_session->tank->hull].name);
        return 0;
    }
    return 1;
}
/* Install chassis. */
void far _loadds install_chassis(int item)
{
    if (item >= 5) catastro(chassis_error, item);
    current_session->tank->chassis = item;
    current_session->tank->top_speed = chassis_types[item].top_speed;
    current_session->tank->terrain_limit = chassis_types[item].terrain_limit;
}
/* Check whether the selected weapon can be bought. */
int far _loadds can_buy_weapon(int item)
{
    int slot;                     /* Slot */
    if (item >= weapon_type_count || item < 0) { prfmsg(INVNUM, weapon_type_count); return 0; }
    if (weapon_types[item].price > current_session->account->cash) {
        prfmsg(NOTENUF); return 0;
    }
    for (slot = 0; slot < 10; ++slot)
        if (!(current_session->tank->weapons[slot].flags & 1)) break;
    if (slot >= 10 || slot >= hull_types[current_session->tank->hull].weapon_banks) {
        prfmsg(BANKSFUL); return 0;
    }
    return 1;
}
/* Install weapon. */
void far _loadds install_weapon(register int item, int slot)
{
    if (item >= weapon_type_count) catastro(weapon_error, item);
    current_session->tank->weapons[slot].flags |= 1;
    current_session->tank->weapons[slot].type = item;
    current_session->tank->weapons[slot].reload_time = weapon_types[item].reload_time;
    current_session->tank->weapons[slot].ammo = weapon_types[item].max_ammo;
    current_session->tank->weapons[slot].damage = 0;
    current_session->tank->weapons[slot].load_timer = 0;
    prfmsg(BANKINST, weapon_types[item].name, slot + 1);
}
/* Show weapon banks. */
void far _loadds show_weapon_banks(void)
{
    int slot;                     /* Slot */
    prfmsg(BANKSARE);
    for (slot = 0; slot < hull_types[current_session->tank->hull].weapon_banks; ++slot) {
        if (current_session->tank->weapons[slot].flags & 1)
            prf(bank_format, current_session->tank->weapons[slot].type + 1);
        else prf(empty_bank_text);
    }
    prf(banks_line_end);
}

/* Segment-local command dispatch and purchase flows. */

extern char shop_state_error[];   /* Shop state error */

extern long far default_debt;     /* Default debt */

extern char hidden_model_text[];  /* Used by shop_model */
extern char system_format[];      /* System format */

extern SystemType system_types[5]; /* System types */
 /* 000b:0158 */
extern TankModel tank_models[14]; /* Tank models */
       /* 000b:01b2 */

/* Check recovered offsets under the actual 16-bit compiler. */

#pragma option -Od -O -k-
/* Handle the tank shop input step. */
void far _loadds shop_input(void)
{
    if (margc == 0 && usrptr->substt != 284) {
        prfmsg(usrptr->substt);
        if (usrptr->substt == 290) {
        } else {
            shop_prompt();
        }
    } else {
        switch (usrptr->substt) {
        case 267: shop_start(); break;
        case 291: shop_model(); break;
        case 277: shop_hull(); break;
        case 279: shop_armor(); break;
        case 281: shop_chassis(); break;
        case 284: shop_weapon(); break;
        case 286: shop_system(); break;
        case 288: shop_fire_control(); break;
        case 290: shop_tank_name(); break;
        default: prf(shop_state_error); usrptr->substt=0; break;
        }
    }
    outprf(usrnum);
}
#pragma option -O1 -Og -Z-

/* Handle the tank shop hull step. */
void far _loadds shop_hull(void)
{
    int item;                     /* Item */
    if (sameas(margv[0], help_word) || sameas(margv[0], question_mark))
        shop_message(374);
    else if (isalpha((unsigned char)*margv[0])) shop_message(269,6);
    else {
        item = (int)atol(margv[0]) - 1;
        if (can_buy_hull(item)) {
            current_session->account->cash -= hull_types[item].price;
            install_hull(item);
            prfmsg(usrptr->substt = 279);
        }
        shop_prompt();
    }
}
/* Handle the tank shop armor step. */
void far _loadds shop_armor(void)
{
    int item;                     /* Item */
    if (sameas(margv[0], help_word) || sameas(margv[0], question_mark))
        shop_message(375);
    else if (isalpha((unsigned char)*margv[0])) shop_message(269,7);
    else {
        item = (int)atol(margv[0]) - 1;
        if (can_buy_armor(item)) {
            current_session->account->cash -= armor_types[item].price;
            install_armor(item);
            prfmsg(usrptr->substt = 281);
        }
        shop_prompt();
    }
}
/* Handle the tank shop chassis step. */
void far _loadds shop_chassis(void)
{
    int item;                     /* Item */
    if (sameas(margv[0], help_word) || sameas(margv[0], question_mark))
        shop_message(376);
    else if (isalpha((unsigned char)*margv[0])) shop_message(269,5);
    else {
        item = (int)atol(margv[0]) - 1;
        if (can_buy_chassis(item)) {
            current_session->account->cash -= chassis_types[item].price;
            install_chassis(item);
            prfmsg(usrptr->substt = 284);
            show_weapon_banks();
        }
        shop_prompt();
    }
}
/* Handle the tank shop weapon step. */
void far _loadds shop_weapon(void)
{
    int item, slot;               /* Item, Slot */
    if (margc == 0) { prfmsg(usrptr->substt); show_weapon_banks(); }
    else if (sameas(margv[0], help_word) || sameas(margv[0], question_mark)) {
        shop_message(377); return;
    } else if (toupper((unsigned char)*margv[0]) == 'D') prfmsg(usrptr->substt = 286);
    else if (isalpha((unsigned char)*margv[0])) { shop_message(269,weapon_type_count); return; }
    else {
        item = (int)atol(margv[0]) - 1;
        if (can_buy_weapon(item)) {
            for (slot=0; slot<10; ++slot)
                if (!(current_session->tank->weapons[slot].flags & 1)) break;
            current_session->account->cash -= weapon_types[item].price;
            install_weapon(item,slot);
            show_weapon_banks();
        }
    }
    shop_prompt();
}
/* Handle the tank shop start step. */
void far _loadds shop_start(void)
{
    int slot;                     /* Slot */
    switch (toupper((unsigned char)*margv[0])) {
    case '1':
        setmem(current_session->tank,350,0);
        for(slot=0;slot<10;++slot) current_session->tank->weapons[slot].flags=0;
        prfmsg(usrptr->substt = 291);
        break;
    case '2':
        if (current_session->account->debt >= default_debt)
            prfmsg(BANKUOWE,format_number(default_debt));
        else {
            setmem(current_session->tank,350,0);
            current_session->tank->model = -1;
            for(slot=0;slot<10;++slot) current_session->tank->weapons[slot].flags=0;
            prfmsg(CUSTBLD);
            prfmsg(usrptr->substt = 277);
        }
        break;
    default: prfmsg(STKORCUS); break;
    }
    shop_prompt();
}
/* Handle the tank shop model step. */
void far _loadds shop_model(void)
{
    int item, slot;               /* Item, Slot */
    if (margc == 1 && sameas(margv[0],question_mark)) {
        shop_message(usrptr->substt); return;
    }
    if (margc == 2 && sameas(margv[0],help_word)) {
        if (isalpha((unsigned char)*margv[1]) || (item=(int)atol(margv[1]))>8 || item<=0)
            shop_message(269,8);
        else shop_message(291+item);
        return;
    }
    item=-1;
    if (isalpha((unsigned char)*margv[0]) || (item=(int)atol(margv[0]))>8 || item<=0) {
        if ((usrptr->flags & 64L) && item<=14 && item>8) {
            prf(hidden_model_text); outprf(usrnum);
        } else { shop_message(269,8); return; }
    }
    --item;
    if (tank_models[item].price > current_session->account->cash) {
        shop_message(270); return;
    }
    if (current_session->account->debt >= default_debt && tank_models[item].price>0L) {
        prfmsg(BANKUOWE,format_number(default_debt)); shop_prompt(); return;
    }
    current_session->account->cash -= tank_models[item].price;
    current_session->tank->model=item;
    install_hull(tank_models[item].hull);
    install_armor(tank_models[item].armor);
    install_chassis(tank_models[item].chassis);
    install_fire_control(tank_models[item].fire_control);
    for(slot=0;slot<10;++slot)
        if(tank_models[item].weapons[slot]>-1) install_weapon(tank_models[item].weapons[slot],slot);
    for(slot=0;slot<10;++slot)
        if(tank_models[item].systems[slot]>-1) install_system(tank_models[item].systems[slot]);
    clrprf();
    prfmsg(usrptr->substt=290);
}
/* Handle the tank shop system step. */
void far _loadds shop_system(void)
{
    int item, count;              /* Item, Count */
    if(sameas(margv[0],help_word) || sameas(margv[0],question_mark)) shop_message(378);
    else if(toupper((unsigned char)*margv[0])=='D') {
        prfmsg(usrptr->substt=288); shop_prompt();
    } else if(toupper((unsigned char)*margv[0])=='V') {
        count=0;
        for(item=0;item<10;++item)
            if(current_session->tank->systems[item].flags & 1) {
                prf(system_format,system_types[item].code,system_types[item].name);
                ++count;
            }
        if(!count) prfmsg(DEFNONE);
        shop_prompt();
    } else if(isalpha((unsigned char)*margv[0])) shop_message(269,5);
    else {
        item=(int)atol(margv[0])-1;
        if(can_buy_system(item)) {
            current_session->account->cash-=system_types[item].price;
            install_system(item);
        }
        shop_prompt();
    }
}

/* Segment 3 uses the segment 10 local weapon catalog and map key. */

extern int fire_type;             /* Fire type */

extern int attack_key[2];         /* Attack key */

extern int far map_size;          /* Map size */

extern int far mechanoid_count;   /* Mechanoid count */

extern Session far *far sessions; /* Session table indexed by channel */

extern struct btvblk far *far province_db; /* Btrieve handle for map provinces */

extern FILE *far daily_log; /* Daily activity log stream */

extern char far scratch_text[80]; /* Shared by attack_troops and destroy_tank */

extern char nuclear_blast_log[];  /* Nuclear blast log */
extern char coordinates_format[]; /* Coordinates format */
extern char province_name_format[]; /* Province name format */

extern char capture_log[];        /* Capture log */
extern char factory_destroyed_log[]; /* Factory destroyed log */

extern char grain_text[];         /* Used by attack_resources */
extern char oil_text[];           /* Used by attack_resources */
extern char minerals_text[];      /* Used by attack_resources */

/* Apply a missile hit to its target. */
void far _loadds missile_impact(int item,int owner,int sx,int sy,int row,int column)
{
    int distance, channel, x, y;  /* Result from zone_distance, Channel */
    Session far *p;
    x=sy*30+column;
    y=map_size*15-(sx*15+row);
    for(channel=0,p=sessions;channel<nterms+mechanoid_count;++channel,++p) {
        if(p->flags & 1) {
            distance=zone_distance(x,y,p->tank->prov_col*30+p->tank->zone_col,
                                map_size*15-(p->tank->prov_row*15+p->tank->zone_row));
            if(weapon_types[item].blast_radius >= distance) {
                prfmsg(MISLIMP2,weapon_types[item].name,weapon_types[item].damage,
                       p->tank->name);
                send_to_channel(owner);
                if(distance==0)
                    prfmsg(MISLIMP3,weapon_types[item].name,sessions[owner].tank->name,
                           weapon_types[item].damage);
                else prfmsg(MISLIMP4,weapon_types[item].damage,weapon_types[item].name);
                send_to_channel(channel);
                damage_tank(p,weapon_types[item].damage,owner);
            }
            clrprf();
        }
    }
}

/* Apply the nuclear blast to the target area. */
void far _loadds nuclear_impact(int item,int owner,int sx,int sy,int row,int column)
{
    int distance, channel, x, y;  /* Result from zone_distance, Channel */
    Session far *p;
    x=sy*30+column;
    y=map_size*15-(sx*15+row);
    prfmsg(NUKEIMP,sx,sy);
    send_to_all();
    for(channel=0,p=sessions;channel<nterms+mechanoid_count;++channel,++p) {
        if(p->flags & 1) {
            distance=zone_distance(x,y,p->tank->prov_col*30+p->tank->zone_col,
                                map_size*15-(p->tank->prov_row*15+p->tank->zone_row));
            if(weapon_types[item].blast_radius >= distance) {
                prfmsg(MISLIMP2,weapon_types[item].name,weapon_types[item].damage,
                       p->tank->name);
                send_to_channel(owner);
                if(distance==0)
                    prfmsg(MISLIMP3,weapon_types[item].name,sessions[owner].tank->name,
                           weapon_types[item].damage);
                else prfmsg(MISLIMP4,weapon_types[item].damage,weapon_types[item].name);
                send_to_channel(channel);
                damage_tank(p,weapon_types[item].damage,owner);
            }
            clrprf();
        }
    }
    devastate_zone(sx,sy,row,column);
}

/* Destroy the buildings and forces in a zone. */
void far _loadds devastate_zone(int sx,int sy,int row,int column)
{
    Province sector;              /* Sector */
    setbtv(province_db);
    sector.row=sx; sector.col=sy;
    if(obtbtv(&sector,&sector,0,5)) {
        sector.terrain[(row)*30+(column)]=1;
        if(column-1>=0) sector.terrain[row*30+column-1]=1;
        if(column+1<30) sector.terrain[row*30+column+1]=1;
        if(row-1>=0) {
            sector.terrain[row*30+column-30]=1;
            if(column-1>=0) sector.terrain[row*30+column-31]=1;
            if(column+1<30) sector.terrain[row*30+column-29]=1;
        }
        if(row+1<15) {
            sector.terrain[row*30+column+30]=1;
            if(column-1>=0) sector.terrain[row*30+column+29]=1;
            if(column+1<30) sector.terrain[row*30+column+31]=1;
        }
        updbtv(&sector);
        fprintf(daily_log,nuclear_blast_log,sx,sy,sector.name);
    }
}
/* Launch antiradar. */
void far _loadds launch_antiradar(void)
{
    int slot, channel;            /* Slot, Channel */
    Session far *p;
    slot=0;
    for(channel=0,p=sessions;channel<nterms+mechanoid_count;++channel,++p) {
        if((p->tank->systems[3].flags & 2) && channel!=usrnum &&
           tank_distance(current_session->tank,p->tank)<=weapon_types[fire_type].range) {
            slot=1; break;
        }
    }
    if(!slot) prfmsg(HARMLOST);
    else {
        for(slot=0;slot<10;++slot) {
            if(p->incoming[slot].weapon==0) {
                p->incoming[slot].weapon=fire_type;
                p->incoming[slot].attacker=usrnum;
                p->incoming[slot].distance=tank_distance(current_session->tank,p->tank);
                prfmsg(LAUNCH1,weapon_types[fire_type].name);
                send_to_channel(usrnum);
                prfmsg(LAUNCH2,weapon_types[fire_type].name,current_session->tank->name);
                send_to_channel(channel);
                return;
            }
        }
        prfmsg(TOOMUCH);
    }
    send_to_channel(usrnum);
}
/* Attack resources. */
void far _loadds attack_resources(void)
{
    int chance, kind;             /* Chance, Result from rand */
    setbtv(province_db);
    attack_key[0]=current_session->tank->prov_row;
    attack_key[1]=current_session->tank->prov_col;
    obtbtv(current_session->province,attack_key,0,5);
    if((current_session->province->buildings[current_session->tank->zone_row*30+current_session->tank->zone_col] & 1) ||
       (current_session->province->buildings[current_session->tank->zone_row*30+current_session->tank->zone_col] & 2)) {
        chance=weapon_types[fire_type].damage;
        if(rand()%100+1<chance) {
            kind=rand()%3+1;
            if(kind==1) {
                if(current_session->province->grain>0) {
                    --current_session->province->grain; prfmsg(ATKRKIL1,grain_text);
                } else prfmsg(ATKRKIL2,grain_text);
            } else if(kind==2) {
                if(current_session->province->oil>0) {
                    --current_session->province->oil; prfmsg(ATKRKIL1,oil_text);
                } else prfmsg(ATKRKIL2,oil_text);
            } else {
                if(current_session->province->minerals>0) {
                    --current_session->province->minerals; prfmsg(ATKRKIL1,minerals_text);
                } else prfmsg(ATKRKIL2,minerals_text);
            }
            updbtv(current_session->province);
        } else prfmsg(ATKRMIS);
    } else prfmsg(ATKNTNOW);
    send_to_channel(usrnum);
}
/* Attack troops. */
void far _loadds attack_troops(void)
{
    long damage;                  /* Base damage per hit */
    setbtv(province_db);
    attack_key[0]=current_session->tank->prov_row;
    attack_key[1]=current_session->tank->prov_col;
    obtbtv(current_session->province,attack_key,0,5);
    if(current_session->province->buildings[current_session->tank->zone_row*30+current_session->tank->zone_col] & 1) {
        damage=(rand()%weapon_types[fire_type].damage+1)*10;
        if(current_session->province->army_troops>0L) {
            prfmsg(ATKKILLD,l2as(damage));
            current_session->province->army_troops-=damage;
            if(current_session->province->army_troops<=0L) current_session->province->army_troops=0L;
            current_session->province->troops=current_session->province->army_troops+current_session->province->guard_troops;
            send_to_channel(usrnum);
        } else {
            prfmsg(ATKKILLD,l2as(damage));
            send_to_channel(usrnum);
            current_session->province->guard_troops-=damage;
            if(current_session->province->guard_troops<=0L) current_session->province->guard_troops=0L;
            current_session->province->troops=current_session->province->army_troops+current_session->province->guard_troops;
            if(current_session->province->guard_troops<=0L) {
                current_session->province->guard_troops=0L;
                current_session->flags &= ~16;
                current_session->flags &= ~32;
                current_session->target_type=1;
                current_session->province->buildings[current_session->tank->zone_row*30+current_session->tank->zone_col] &= ~1;
                prfmsg(ATKWON2);
                send_to_channel(usrnum);
                if(current_session->province->name[0]==0)
                    sprintf(scratch_text,coordinates_format,current_session->province->row,current_session->province->col);
                else sprintf(scratch_text,province_name_format,current_session->province->name);
                fprintf(daily_log,capture_log,scratch_text,
                        current_session->account->nation[0]==0 ? current_session->account->userid : current_session->account->nation);
                prfmsg(ATKLOST2,current_session->province->name,current_session->tank->prov_row,current_session->tank->prov_col);
                send_to_user(current_session->province->owner);
                setmem(current_session->province->owner,30,0);
            }
        }
        updbtv(current_session->province);
    } else if(current_session->province->buildings[current_session->tank->zone_row*30+current_session->tank->zone_col] & 2) {
        damage=(rand()%weapon_types[fire_type].damage+1)*10;
        current_session->province->army_troops-=damage;
        if(current_session->province->army_troops<=0L) current_session->province->army_troops=0L;
        current_session->province->troops=current_session->province->army_troops+current_session->province->guard_troops;
        prfmsg(ATKKILLD,l2as(damage));
        send_to_channel(usrnum);
        if(current_session->province->army_troops<=0L) {
            current_session->province->army_troops=0L;
            current_session->flags &= ~16;
            current_session->flags &= ~32;
            current_session->target_type=1;
            current_session->province->buildings[current_session->tank->zone_row*30+current_session->tank->zone_col] &= ~2;
            prfmsg(ATKWON1);
            send_to_channel(usrnum);
            if(current_session->province->name[0]==0)
                sprintf(scratch_text,coordinates_format,current_session->province->row,current_session->province->col);
            else sprintf(scratch_text,province_name_format,current_session->province->name);
            fprintf(daily_log,factory_destroyed_log,scratch_text,
                    current_session->account->nation[0]==0 ? current_session->account->userid : current_session->account->nation);
            prfmsg(ATKLOST1,current_session->tank->prov_row,current_session->tank->prov_col);
            send_to_user(current_session->province->owner);
        }
        updbtv(current_session->province);
    } else { prfmsg(ATKNTNOW); send_to_channel(usrnum); }
}
