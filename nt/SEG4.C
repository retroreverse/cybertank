/* SEG4.C - NT Cybertank routines from missile_impact through shop_prompt. */

extern unsigned char ct_accounts[]; /* Account database handle */
extern unsigned char ct_armors[]; /* Armors */
extern unsigned char ct_cloak[];  /* Cloak */
extern unsigned char ct_credit_limit[]; /* Credit limit */
extern unsigned char ct_current[]; /* Current */
extern unsigned char ct_sessions[]; /* Session table indexed by channel */
extern unsigned char ct_start_credits[]; /* Start credits */
extern unsigned char ct_tank_types[]; /* Tank types */
extern unsigned char ct_tanks[];  /* Tank database handle */
extern unsigned char ct_weapons[]; /* Weapons */
extern unsigned char ct_world_size[]; /* World size */
#include "CODE_ALIASES.H"
#include "IMPORT_ALIASES.H"
/* NT message index shift applied. */
/* NT PORT DRAFT: verify each function before accepting it.
 * DOS provenance: part02.c; see analysis/input-fingerprints.json. */
/* Cybertank INFCT.DLL, part02: 23 recovered / functions.
 * Build each function independently with build/part02/build.py. The original
 * CODE/DGROUP assignments and linked addresses are in part02_map.json.
 * Borland global expression reuse is needed in addition to the calibrated
 * size flags; reassert -Z- after -Og to retain the observed register reloads.
 * The dispatcher uses structured C with function-local optimizer settings. No raw
 * instruction bytes, copied machine-code bodies, or post-build patches are used. (sic). */
#define margc ct_sdk_margc
#define margv ct_sdk_margv
#define usrptr ct_sdk_usrptr
#include "common.h"
#include "INFCTMSG.H"
#undef margc
#undef margv
#undef usrptr
extern __declspec(dllimport) int  margc; /* Number of parsed command arguments */
extern __declspec(dllimport) char  *  margv[]; /* Command arguments supplied by the host */
extern __declspec(dllimport) struct user  *  usrptr; /* Current channel's session record */

/* Local ABI recovered from segment 4 references. All layouts are packed. */
#pragma pack(4)
typedef struct {
    char * /* +0x00 */ name;      /* Display name */
    int /* +0x04 */ weapon_banks, /* +0x08 */ weight_limit, /* +0x0C */ min_chassis, /* +0x10 */ cargo_capacity, /* +0x14 */ max_damage;
    int /* +0x18 */ unk_0x18;     /* Unk 0x18 */
    long /* +0x1C */ price;       /* Purchase price */
} Hull;
typedef struct { char  * /* +0x00 */ name; int /* +0x04 */ value; int /* +0x08 */ capacity; long /* +0x0C */ price; } Armor;
typedef struct { char * /* +0x00 */ name; int /* +0x04 */ damage_bonus; int /* +0x08 */ immunity; long /* +0x0C */ price; } Engine;
typedef struct {
    char * /* +0x00 */ name;      /* Display name */
    void (* /* +0x04 */ fire)(void); /* Weapon firing callback */
    void (* /* +0x08 */ impact)(int, int, int, int, int, int); /* Handler invoked when the shot lands */
    int /* +0x0C */ max_ammo, /* +0x10 */ range, /* +0x14 */ reload_time, /* +0x18 */ speed, /* +0x1C */ blast_radius, /* +0x20 */ flags, /* +0x24 */ damage;
    long /* +0x28 */ price;       /* Purchase price */
} Weapon;
typedef struct { int /* +0x00 */ flags, /* +0x04 */ type, /* +0x08 */ damage, /* +0x0C */ reload_time, /* +0x10 */ load_timer, /* +0x14 */ ammo; } Mount;
typedef struct {
    char /* +0x00 */ userid[30];  /* BBS account identifier */
    short /* +0x1E */ id;         /* Id */
    char /* +0x20 */ name[30];    /* Display name */
    short /* +0x3E */ model, /* +0x40 */ hull, /* +0x42 */ chassis, /* +0x44 */ chassis_damage, /* +0x46 */ fire_control, /* +0x48 */ fire_control_damage, /* +0x4A */ armor; /* Model, Hull, Chassis, Chassis damage, Fire control, Fire control damage, Equipped armor */
    short /* +0x4C */ heading, /* +0x4E */ new_heading, /* +0x50 */ top_speed, /* +0x52 */ terrain_limit, /* +0x54 */ speed, /* +0x56 */ new_speed; /* Heading, New heading, Maximum movement speed, Terrain limit, Speed, New speed */
    short /* +0x58 */ prov_row, /* +0x5A */ prov_col, /* +0x5C */ zone_row, /* +0x5E */ zone_col; /* Prov row, Prov col, Zone row, Zone col */
    short /* +0x60 */ max_damage, /* +0x62 */ damage, /* +0x64 */ kills; /* Damage the hull can withstand, Base damage per hit, Kills */
    short /* +0x66 */ flags;      /* Flags */
    Mount /* +0x68 */ mounts[10], /* +0x158 */ systems[10]; /* Mounts, Systems */
    char /* +0x248 */ unk_0x248[8]; /* Unk 0x248 */
} Vehicle;
typedef struct {
    char /* +0x00 */ userid[30];  /* BBS account identifier */
    long /* +0x20 */ score, /* +0x24 */ ruler_score, /* +0x28 */ combat_score; /* Accumulated points, Ruler score, Combat score */
    long /* +0x2C */ cash;        /* Money carried */
    short /* +0x30 */ kills;      /* Kills */
    long /* +0x34 */ population;  /* Population */
    short /* +0x38 */ flags, /* +0x3A */ last_tank_id; /* Flags, Last tank id */
    char /* +0x3C */ nation[30];  /* Nation */
    long /* +0x5C */ debt;        /* Debt */
} Account;
typedef struct { int /* +0x00 */ weapon, /* +0x04 */ owner, /* +0x08 */ distance; } Incoming;
typedef struct {
    short /* +0x00 */ row, /* +0x02 */ col; /* Vertical map coordinate, Horizontal map coordinate */
    char /* +0x04 */ owner[30], /* +0x22 */ name[30]; /* Owner, Display name */
    unsigned char /* +0x40 */ terrain[450], /* +0x202 */ buildings[450]; /* Terrain, Buildings */
    short /* +0x3C4 */ loyalty, /* +0x3C6 */ education, /* +0x3C8 */ aggression; /* Loyalty, Education, Aggression */
    short /* +0x3CA */ farming_labor, /* +0x3CC */ refining_labor, /* +0x3CE */ mining_labor; /* Farming labor, Refining labor, Mining labor */
    short /* +0x3D0 */ grain_quality, /* +0x3D2 */ oil_quality, /* +0x3D4 */ mineral_quality; /* Grain quality, Oil quality, Mineral quality */
    short /* +0x3D6 */ grain, /* +0x3D8 */ oil, /* +0x3DA */ minerals; /* Grain, Oil, Minerals */
    long /* +0x3DC */ population, /* +0x3E0 */ troops, /* +0x3E4 */ max_troops; /* Population, Troops, Maximum troops */
    short /* +0x3E8 */ growth_rate, /* +0x3EA */ levy_rate, /* +0x3EC */ tax_rate, /* +0x3EE */ orders, /* +0x3F0 */ nukes, /* +0x3F2 */ guard_percent; /* Growth rate, Levy rate, Tax rate, Orders, Nukes, Guard percent */
    long /* +0x3F4 */ guard_troops, /* +0x3F8 */ army_troops; /* Guard troops, Army troops */
    char /* +0x3FC */ unk_0x3FC[8]; /* Unk 0x3fc */
} Sector;
typedef struct {
    short /* +0x00 */ channel;    /* Channel */
    char /* +0x02 */ letter;      /* Letter */
    int /* +0x04 */ flags, /* +0x08 */ encrypt_key, /* +0x0C */ target, /* +0x10 */ target_type; /* Flags, Encrypt key, Target, Target type */
    int /* +0x14 */ aim_prov_row, /* +0x18 */ aim_prov_col, /* +0x1C */ aim_zone_row, /* +0x20 */ aim_zone_col; /* Aim prov row, Aim prov col, Aim zone row, Aim zone col */
    int /* +0x24 */ last_attacker, /* +0x28 */ self_destruct, /* +0x2C */ combat_timer; /* Last attacker, Self destruct, Combat timer */
    Incoming /* +0x30 */ incoming[10]; /* Incoming */
    int /* +0xA8 */ outgoing[60]; /* Outgoing */
    Account * /* +0x198 */ account; /* Current player account */
    Sector * /* +0x19C */ province; /* Current map province */
    Vehicle * /* +0x1A0 */ tank;  /* Active tank record */
} Player;
#pragma pack()
extern Hull  hulls[];                  /* 000b:0000 */
extern Armor  armors[];                /* 000b:0078 */
extern Engine  engines[];             /* 000b:00b4 */
extern Weapon  weapons[];              /* 000a:0000 */
extern int  weapon_count;              /* 000a:01e0 */
extern Player  *  current_player;    /* 0009:06a7 */
extern char  bad_hull[], bad_engine[], bad_armor[], bad_weapon[]; /* Bad hull, Bad engine, Bad armor, Bad weapon */
extern char  help_word[], question_word[], mount_format[], empty_format[], newline[]; /* Shop prompts and bank display formats */

int   can_buy_hull(int item);
void   install_hull(int item);
int   can_buy_armor(int item);
void   install_armor(int item);
int   can_buy_chassis(int item);
void   install_chassis(int item);
int   can_buy_weapon(int item);
void   install_weapon(register int item, int slot);
void   show_weapon_banks(void);

/* Segment-local command dispatch and purchase flows. */
void   shop_message(int message,int argument);
void   shop_prompt(void);
void   shop_weapon(void);
void   shop_start(void);
void   shop_model(void);
void   shop_hull(void);
void   shop_armor(void);
void   shop_chassis(void);
void   shop_system(void);
void   shop_fire_control(void);
void   shop_tank_name(void);
extern char  bad_state[];         /* Bad state */
void   install_system(int item);
int   can_buy_system(int item);
void   install_fire_control(int item);
char  *   format_number(long value);
extern long  purchase_limit;      /* Purchase limit */
extern char  hidden_template_note[], accessory_format[]; /* Hidden template note, Accessory format */
#pragma pack(4)
typedef struct {
    char * /* +0x00 */ code, * /* +0x04 */ name; /* Code, */
    int /* +0x08 */ timer, /* +0x0C */ counter, /* +0x10 */ unk_0x0C; /* Timer, Counter, Unk 0x0c */
    long /* +0x14 */ price;       /* Purchase price */
} Accessory;
typedef struct {
    char * /* +0x00 */ name;      /* Display name */
    int /* +0x04 */ hull, /* +0x08 */ chassis, /* +0x0C */ fire_control, /* +0x10 */ armor; /* Hull, Chassis, Fire control, Equipped armor */
    int /* +0x14 */ weapons[10], /* +0x3C */ systems[10]; /* Weapons, Systems */
    long /* +0x64 */ price;       /* Purchase price */
    int /* +0x68 */ spawn_chance, /* +0x6C */ kill_score; /* Spawn chance, Kill score */
} Preset;
#pragma pack()
extern Accessory  accessories[]; /* 000b:0158 */
extern Preset  presets[];       /* 000b:01b0 */

/* Keep the recovered record offsets under BCC32 (sic). */

void   shop_input(void);

void   shop_hull(void);
void   shop_armor(void);
void   shop_chassis(void);
void   shop_weapon(void);
void   shop_start(void);
void   shop_model(void);
void   shop_system(void);

/* Segment 3 uses the segment 10 local weapon catalog and map key. */
extern Weapon  local_weapons[];   /* Local weapons */
extern int  selected_weapon;      /* Selected weapon */
extern short sector_key[2];       /* Sector key */
extern int  world_height;         /* World height */
extern int  extra_players;        /* Extra players */
extern Player  *  players;        /* Players */
extern void  *  sector_btv;       /* Sector btv */
extern FILE  *  event_log;        /* Event log */
extern char  event_text[];        /* Shared by attack_troops and destroy_tank */
extern char  map_log_format[], coordinate_format[], name_format[]; /* Map log format, Coordinate format, Name format */
extern char  capture_log_format[], destroy_log_format[]; /* Capture log format, Destroy log format */
extern char  supply1_name[], supply2_name[], supply3_name[]; /* Supply1 name, Supply2 name, Supply3 name */
int   zone_distance(int x1,int y1,int x2,int y2);
int   tank_distance(Vehicle  *a,Vehicle  *b);
void   send_to_channel(int channel);
void   damage_tank(Player  *p,int damage,int owner);
void   send_to_user(char  *owner);
void   devastate_zone(int sx,int sy,int row,int column);

#ifdef CT_BUILD_missile_impact
/* Missile impact.
 */
void   missile_impact(int item,int owner,int sx,int sy,int row,int column)
{
    int distance, channel, x, y;  /* Result from zone_distance, Channel */
    Player  *p;
    x=sy*30+column;
    y=world_height*15-(sx*15+row);
    for(channel=0,p=players;channel<nterms+extra_players;++channel,++p) {
        if(p->flags & 1) {
            distance=zone_distance(x,y,p->tank->prov_col*30+p->tank->zone_col,
                                world_height*15-(p->tank->prov_row*15+p->tank->zone_row));
            if(local_weapons[item].blast_radius >= distance) {
                prfmsg(MISLIMP3,local_weapons[item].name,local_weapons[item].damage,
                       (char  *)p->tank+32);
                send_to_channel(owner);
                if(distance==0)
                    prfmsg(MISLIMP4,local_weapons[item].name,(char  *)players[owner].tank+32,
                           local_weapons[item].damage);
                else prfmsg(NUKEIMP,local_weapons[item].damage,local_weapons[item].name);
                send_to_channel(channel);
                damage_tank(p,local_weapons[item].damage,owner);
            }
            clrprf();
        }
    }
}
#else
void   missile_impact(int item,int owner,int sx,int sy,int row,int column);
#endif

#ifdef CT_BUILD_nuclear_impact
/* Nuclear impact.
 */
void   nuclear_impact(int item,int owner,int sx,int sy,int row,int column)
{
    int distance, channel, x, y;  /* Result from zone_distance, Channel */
    Player  *p;
    x=sy*30+column;
    y=world_height*15-(sx*15+row);
    prfmsg(AMSHITIT,sx,sy);
    send_to_all();
    for(channel=0,p=players;channel<nterms+extra_players;++channel,++p) {
        if(p->flags & 1) {
            distance=zone_distance(x,y,p->tank->prov_col*30+p->tank->zone_col,
                                world_height*15-(p->tank->prov_row*15+p->tank->zone_row));
            if(local_weapons[item].blast_radius >= distance) {
                prfmsg(MISLIMP3,local_weapons[item].name,local_weapons[item].damage,
                       (char  *)p->tank+32);
                send_to_channel(owner);
                if(distance==0)
                    prfmsg(MISLIMP4,local_weapons[item].name,(char  *)players[owner].tank+32,
                           local_weapons[item].damage);
                else prfmsg(NUKEIMP,local_weapons[item].damage,local_weapons[item].name);
                send_to_channel(channel);
                damage_tank(p,local_weapons[item].damage,owner);
            }
            clrprf();
        }
    }
    devastate_zone(sx,sy,row,column);
}
#else
void   nuclear_impact(int item,int owner,int sx,int sy,int row,int column);
#endif

#ifdef CT_BUILD_devastate_zone
/* Devastate zone.
 */
void   devastate_zone(int sx,int sy,int row,int column)
{
    Sector sector;                /* Sector */
    setbtv(sector_btv);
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
        fprintf(event_log,map_log_format,sx,sy,sector.name);
    }
}
#else
void   devastate_zone(int sx,int sy,int row,int column);
#endif
#ifdef CT_BUILD_launch_antiradar
/* Launch antiradar.
 */
void   launch_antiradar(void)
{
    int slot, channel;            /* Slot, Channel */
    Player  *p;
    slot=0;
    for(channel=0,p=players;channel<nterms+extra_players;++channel,++p) {
        if((((int  *)((char  *)p->tank+0x1a0))[0] & 2) && channel!=usrnum &&
           tank_distance(current_player->tank,p->tank)<=local_weapons[selected_weapon].range) {
            slot=1; break;
        }
    }
    if(!slot) { prfmsg(FCR1A); send_to_channel(usrnum); return; }
    else {
        for(slot=0;slot<10;++slot) {
            if(p->incoming[slot].weapon==0) {
                p->incoming[slot].weapon=selected_weapon;
                p->incoming[slot].owner=usrnum;
                p->incoming[slot].distance=tank_distance(current_player->tank,p->tank);
                prfmsg(LAUNCH2,local_weapons[selected_weapon].name);
                send_to_channel(usrnum);
                prfmsg(LAUNCH3,local_weapons[selected_weapon].name,(char  *)current_player->tank+32);
                send_to_channel(channel);
                return;
            }
        }
        prfmsg(TOOMUC2);
    }
    send_to_channel(usrnum);
}
#else
void   launch_antiradar(void);
#endif
#ifdef CT_BUILD_attack_resources
/* Attack resources.
 */
void   attack_resources(void)
{
    int chance, selection;        /* Chance, Result from rand */
    setbtv(sector_btv);
    sector_key[0]=current_player->tank->prov_row;
    sector_key[1]=current_player->tank->prov_col;
    obtbtv(current_player->province,sector_key,0,5);
    if((current_player->province->buildings[current_player->tank->zone_row*30+current_player->tank->zone_col] & 1) ||
       (current_player->province->buildings[current_player->tank->zone_row*30+current_player->tank->zone_col] & 2)) {
        chance=local_weapons[selected_weapon].damage;
        if(rand()%100+1<chance) {
            /* Transient selector occupies AX on the exclusive branch paths. */
            selection=rand()%3+1;
            if(selection==1) {
                if(current_player->province->grain>0) {
                    --current_player->province->grain; prfmsg(ATKRKIL2,supply1_name);
                } else prfmsg(ATKWON1,supply1_name);
            } else if(selection==2) {
                if(current_player->province->oil>0) {
                    --current_player->province->oil; prfmsg(ATKRKIL2,supply2_name);
                } else prfmsg(ATKWON1,supply2_name);
            } else {
                if(current_player->province->minerals>0) {
                    --current_player->province->minerals; prfmsg(ATKRKIL2,supply3_name);
                } else prfmsg(ATKWON1,supply3_name);
            }
            updbtv(current_player->province);
        } else prfmsg(ATKRKIL1);
    } else prfmsg(ATKTRG1);
    send_to_channel(usrnum);
}
#else
void   attack_resources(void);
#endif
#ifdef CT_BUILD_attack_troops
/* Attack troops.
 */
void   attack_troops(void)
{
    long damage;                  /* Base damage per hit */
    setbtv(sector_btv);
    sector_key[0]=current_player->tank->prov_row;
    sector_key[1]=current_player->tank->prov_col;
    obtbtv(current_player->province,sector_key,0,5);
    if(current_player->province->buildings[current_player->tank->zone_row*30+current_player->tank->zone_col] & 1) {
        damage=rand()%local_weapons[selected_weapon].damage*10+10;
        if(current_player->province->army_troops>0L) {
            prfmsg(ATKRMIS,l2as(damage));
            current_player->province->army_troops-=damage;
            if(current_player->province->army_troops<=0L) current_player->province->army_troops=0L;
            current_player->province->troops=current_player->province->army_troops+current_player->province->guard_troops;
            send_to_channel(usrnum);
        } else {
            prfmsg(ATKRMIS,l2as(damage));
            send_to_channel(usrnum);
            current_player->province->guard_troops-=damage;
            if(current_player->province->guard_troops<=0L) current_player->province->guard_troops=0L;
            current_player->province->troops=current_player->province->army_troops+current_player->province->guard_troops;
            if(current_player->province->guard_troops<=0L) {
                current_player->province->guard_troops=0L;
                current_player->flags &= ~16;
                current_player->flags &= ~32;
                current_player->target_type=1;
                current_player->province->buildings[current_player->tank->zone_row*30+current_player->tank->zone_col] &= ~1;
                prfmsg(ATKLOST2);
                send_to_channel(usrnum);
                if(current_player->province->name[0]==0)
                    sprintf(event_text,coordinate_format,current_player->province->row,current_player->province->col);
                else sprintf(event_text,name_format,current_player->province->name);
                fprintf(event_log,capture_log_format,event_text,
                        current_player->account->nation[0]==0 ? current_player->account->userid : current_player->account->nation);
                prfmsg(ATKHELP,current_player->province->name,current_player->tank->prov_row,current_player->tank->prov_col);
                send_to_user(current_player->province->owner);
                setmem(current_player->province->owner,30,0);
            }
        }
        updbtv(current_player->province);
    } else if(current_player->province->buildings[current_player->tank->zone_row*30+current_player->tank->zone_col] & 2) {
        damage=rand()%local_weapons[selected_weapon].damage*10+10;
        current_player->province->army_troops-=damage;
        if(current_player->province->army_troops<=0L) current_player->province->army_troops=0L;
        current_player->province->troops=current_player->province->army_troops+current_player->province->guard_troops;
        prfmsg(ATKRMIS,l2as(damage));
        send_to_channel(usrnum);
        if(current_player->province->army_troops<=0L) {
            current_player->province->army_troops=0L;
            current_player->flags &= ~16;
            current_player->flags &= ~32;
            current_player->target_type=1;
            current_player->province->buildings[current_player->tank->zone_row*30+current_player->tank->zone_col] &= ~2;
            prfmsg(ATKLOST1);
            send_to_channel(usrnum);
            if(current_player->province->name[0]==0)
                sprintf(event_text,coordinate_format,current_player->province->row,current_player->province->col);
            else sprintf(event_text,name_format,current_player->province->name);
            fprintf(event_log,destroy_log_format,event_text,
                    current_player->account->nation[0]==0 ? current_player->account->userid : current_player->account->nation);
            prfmsg(ATKWON2,current_player->tank->prov_row,current_player->tank->prov_col);
            send_to_user(current_player->province->owner);
        }
        updbtv(current_player->province);
    } else { prfmsg(ATKTRG1); send_to_channel(usrnum); }
}
#else
void   attack_troops(void);
#endif

#undef PART01_SEGMENT
#undef PART03_SEGMENT
#undef PART04_SEG
#define PART03_SEGMENT 4
/* NT message index shift applied. */
/* NT PORT DRAFT: verify each function before accepting it.
 * DOS provenance: part03.c; see analysis/input-fingerprints.json. */
/* Recovered from INFCT.DLL, NE segments 4 and 5.
 * Names describe inferred behavior; unread fields retain offset names.
 * See build/part03/README.md for the isolated compiler and placement context.
 */
/* SDK grouped declarations attach  storage only to the first declarator.
 * Preserve the observed imported-selector ABI with local declarations. (sic). */
#define margv p3_header_margv
#define p3_usrptr p3_header_usrptr
#define usaptr p3_header_usaptr
#define othusn p3_header_othusn
#define othusp p3_header_othusp
#define othuap p3_header_othuap
#define user p3_header_user
#define _ctype p3_header__ctype
#include "common.h"

#undef margv
#undef p3_usrptr
#undef usaptr
#undef othusn
#undef othusp
#undef othuap
#undef user
#undef _ctype
extern __declspec(dllimport) char  *  margv[]; /* Command arguments supplied by the host */
extern __declspec(dllimport) struct user  *  p3_usrptr; /* P3 usrptr */
extern struct user  *  user;      /* Host user record */
extern __declspec(dllimport) struct user  *  othusp; /* Other channel session pointer */
extern __declspec(dllimport) struct usracc  *  usaptr; /* Current caller's account record */
extern __declspec(dllimport) struct usracc  *  othuap; /* Other player account pointer */
extern __declspec(dllimport) int  othusn; /* Other user's channel number */
extern __declspec(dllimport) char _ctype[]; /* Ctype */


#pragma pack(4)
typedef struct {
    char /* +0x00 */ userid[30];  /* BBS account identifier */
    long /* +0x20 */ score, /* +0x24 */ ruler_score, /* +0x28 */ combat_score, /* +0x2C */ cash; /* Accumulated points, Ruler score, Combat score, Money carried */
    short /* +0x30 */ kills;      /* Kills */
    long /* +0x34 */ population;  /* Population */
    short /* +0x38 */ flags, /* +0x3A */ last_tank_id; /* Flags, Last tank id */
} P3Account;
typedef struct { int /* +0x00 */ flags, /* +0x04 */ type, /* +0x08 */ damage, /* +0x0C */ reload_time, /* +0x10 */ load_timer, /* +0x14 */ ammo; } P3Weapon;
typedef struct {
    char /* +0x00 */ userid[30];  /* BBS account identifier */
    short /* +0x1E */ id;         /* Id */
    char /* +0x20 */ name[30];    /* Display name */
    short /* +0x3E */ model, /* +0x40 */ hull, /* +0x42 */ chassis, /* +0x44 */ chassis_damage, /* +0x46 */ fire_control, /* +0x48 */ fire_control_damage, /* +0x4A */ armor; /* Model, Hull, Chassis, Chassis damage, Fire control, Fire control damage, Equipped armor */
    short /* +0x4C */ heading, /* +0x4E */ new_heading, /* +0x50 */ top_speed, /* +0x52 */ terrain_limit, /* +0x54 */ speed, /* +0x56 */ new_speed; /* Heading, New heading, Maximum movement speed, Terrain limit, Speed, New speed */
    short /* +0x58 */ prov_row, /* +0x5A */ prov_col, /* +0x5C */ zone_row, /* +0x5E */ zone_col; /* Prov row, Prov col, Zone row, Zone col */
    short /* +0x60 */ max_damage, /* +0x62 */ damage, /* +0x64 */ kills; /* Damage the hull can withstand, Base damage per hit, Kills */
    short /* +0x66 */ flags;      /* Flags */
    P3Weapon /* +0x68 */ weapons[10], /* +0x158 */ systems[5]; /* Weapons, Systems */
} P3Tank;
typedef struct {
    short /* +0x00 */ channel;    /* Channel */
    char /* +0x02 */ letter;      /* Letter */
    unsigned /* +0x04 */ flags;   /* Flags */
    int /* +0x08 */ encrypt_key, /* +0x0C */ target, /* +0x10 */ target_type; /* Encrypt key, Target, Target type */
    int /* +0x14 */ aim_prov_row, /* +0x18 */ aim_prov_col, /* +0x1C */ aim_zone_row, /* +0x20 */ aim_zone_col; /* Aim prov row, Aim prov col, Aim zone row, Aim zone col */
    int /* +0x24 */ last_attacker, /* +0x28 */ self_destruct, /* +0x2C */ combat_timer; /* Last attacker, Self destruct, Combat timer */
    struct { int /* +0x00 */ type, /* +0x04 */ source, /* +0x08 */ distance; } /* +0x30 */ incoming[10];
    int /* +0xA8 */ outgoing[60]; /* Outgoing */
    P3Account * /* +0x198 */ account; /* Current player account */
    short * /* +0x19C */ province; /* Current map province */
    P3Tank * /* +0x1A0 */ tank;   /* Active tank record */
} P3User;
typedef struct {
    int /* +0x00 */ accuracy, /* +0x04 */ target_range, /* +0x08 */ sight_range, /* +0x0C */ reliability; /* Accuracy, Target range, Sight range, Reliability */
    long /* +0x10 */ price;       /* Purchase price */
    char * /* +0x14 */ next_name; /* Next name */
} P3Armor;
typedef struct {
    char * /* +0x00 */ name;      /* Display name */
    int /* +0x04 */ timer, /* +0x08 */ counter, /* +0x0C */ unk_0x0C; /* Timer, Counter, Unk 0x0c */
    long /* +0x10 */ price;       /* Purchase price */
    char * /* +0x14 */ next_code; /* Next code */
} P3WeaponType;
typedef struct {
    char * /* +0x00 */ name;      /* Display name */
    int /* +0x04 */ hull, /* +0x08 */ chassis, /* +0x0C */ fire_control, /* +0x10 */ armor; /* Hull, Chassis, Fire control, Equipped armor */
    int /* +0x14 */ weapons[10], /* +0x3C */ systems[10]; /* Weapons, Systems */
    long /* +0x64 */ price;       /* Purchase price */
    int /* +0x68 */ spawn_chance, /* +0x6C */ kill_score; /* Spawn chance, Kill score */
} P3Chassis;
#pragma pack()
extern P3User  *  p3_current;     /* P3 current */
extern P3User  *  p3_users;       /* P3 users */
typedef P3User  * AliasType_p3_users;
extern P3User  *  p3_other;       /* P3 other */
extern int  p3_bots;              /* P3 bots */
extern int  p3_map_size;          /* P3 map size */
extern long  p3_initial_credits;  /* P3 initial credits */
extern void  *  p3_tank_file;     /* P3 tank file */
extern void  *  p3_account_file;  /* P3 account file */
extern P3Armor  p3_armor[];       /* P3 armor */
extern P3WeaponType  p3_weapon_types[]; /* P3 weapon types */
extern P3Chassis  p3_chassis[];   /* P3 chassis */
extern char  p3_bad_weapon[], p3_weapon_format[], p3_bad_armor[]; /* P3 bad weapon, P3 weapon format, P3 bad armor */
extern char  p3_empty[], p3_name_open[], p3_name_close[]; /* P3 empty, P3 name open, P3 name close */
extern char  p3_help[], p3_question[]; /* P3 help, P3 question */
extern char  p3_buffers[4][15];   /* P3 buffers */
extern int  p3_buffer_index;      /* Used by format_number */

int   can_buy_system(int);
void   install_system(int);
void   shop_fire_control(void);
int   can_buy_fire_control(int);
void   install_fire_control(int);
void   shop_tank_name(void);
void   save_new_tank(void);
void   create_mechanoid(int);
void   shop_message(int,int);
void   shop_prompt(void);
char  *   format_number(long);
int   zone_distance(int,int,int,int);
void   install_hull(int);
void   install_armor(int);
void   install_chassis(int);
void   install_weapon(int,int);

#define P3_USER_AT(offset) ((P3User  *)((char  *)(*(AliasType_p3_users *)&ct_sessions) + (offset)))

#ifndef PART03_SEGMENT
#define PART03_SEGMENT 5
#endif
/* Earlier definitions in the same original CODE segment make these backward
 *  calls compile as PUSH CS / CALL rel16. The isolated build supplies the
 * recovered read-only context; none of its functions belongs to this shard. */
#if PART03_SEGMENT == 4 && defined(PART03_CONTEXT)
#include "context.h"
#endif
/* The recovered instruction streams retain global common subexpressions. */
#if PART03_SEGMENT == 5
/* Case-insensitive prefix comparison. */
/* NE 0005:0000, 52 bytes. */
#ifdef CT_BUILD_has_prefix
/* Has prefix.
 */
int   has_prefix(char  *prefix, char  *text)
{
    return !strnicmp(prefix, text, strlen(prefix));
}
#else
int   has_prefix(char  *prefix, char  *text);
#endif
/* NE 0005:0034, 65 bytes. */
#ifdef CT_BUILD_send_to_all
/* Send the buffered output to everyone in the game.
 */
void   send_to_all(void)
{
    int i;
    for (i=0; i<nterms; ++i)
        if (ct_users[i].flags & 1) outprf(i);
    clrprf();
}
#else
void   send_to_all(void);
#endif
/* NE 0005:0075, 77 bytes. */
#ifdef CT_BUILD_send_to_others
/* Send the buffered output to the other players.
 */
void   send_to_others(void)
{
    int i;
    for (i=0; i<nterms; ++i)
        if (i!=usrnum && (ct_users[i].flags & 1)) outprf(i);
    clrprf();
}
#else
void   send_to_others(void);
#endif
/* NE 0005:00c2, 69 bytes. */
#ifdef CT_BUILD_send_to_channel
/* Send to channel.
 */
void   send_to_channel(int channel)
{
    if (channel>=0 && channel<nterms && (ct_users[channel].flags&1))
        outprf(channel);
    clrprf();
}
#else
void   send_to_channel(int channel);
#endif
/* NE 0005:0107, 114 bytes. */
#ifdef CT_BUILD_send_to_user
/* Send to user.
 */
void   send_to_user(char  *name)
{
    int i;
    for (i=0; i<nterms; ++i) {
        if ((p3_users[i].flags&1) && sameas((char  *)p3_users[i].account,name))
            outprf(i);
    }
    clrprf();
}
#else
void   send_to_user(char  *name);
#endif
/* NE 0005:0179, 149 bytes. */
/* Send to province.
 */
void send_to_province(int x, int y)
{
    int i;
    P3User *user;                 /* Host user record */
    for (i=0,user=p3_users; i<nterms; ++i,++user) {
        if ((p3_users[i].flags&1) && p3_users[i].tank->prov_row==x && p3_users[i].tank->prov_col==y)
            outprf(i);
    }
    clrprf();
}
/* NE 0005:020e, 161 bytes. */
/* Send to others in province.
 */
void send_to_others_in_province(int x, int y)
{
    int i;
    P3User *user;                 /* Host user record */
    for (i=0,user=p3_users; i<nterms; ++i,++user) {
        if (i!=usrnum && (p3_users[i].flags&1) && p3_users[i].tank->prov_row==x && p3_users[i].tank->prov_col==y)
            outprf(i);
    }
    clrprf();
}
/* NE 0005:02af, 370 bytes. */
/* Find online user.
 */
int find_online_user(char *name)
{
    int count=0, found;           /* Count */
    for (othusn=0; othusn<nterms; ++othusn) {
        othusp=usroff(othusn);
        othuap=uacoff(othusn);
        if (othusp->class>=4 && othusn!=usrnum && (p3_users[othusn].flags&1) && sameto(name,othuap->userid)) {
            found=othusn;
            ++count;
            if (sameas(name,othuap->userid)) break;
        }
    }
    if (count==1) {
        othusn=found;
        othusp=usroff(othusn);
        othuap=uacoff(othusn);
    }
    return count;
}
/* NE 0005:0421, 231 bytes. */
/* Format number.
 */
char *format_number(long value)
{
    char *text, *src, *dst;       /* Display text, Src, Dst */
    int length, groups, i;        /* Result from strlen, Groups */
    (void)&length;
    p3_buffer_index=(p3_buffer_index+1)&3;
    text=l2as(value);
    src=text;
    dst=p3_buffers[p3_buffer_index];
    length=strlen(text);
    if (*text=='-') { *dst++=*src++; --length; }
    groups=(length-1)/3;
    i=(length+2)%3+1;
    while (i--) *dst++=*src++;
    while (groups--) {
        *dst++=',';
        for (i=0;i<3;++i) *dst++=*src++;
    }
    *dst=0;
    return p3_buffers[p3_buffer_index];
}
/* NE 0005:0508, 191 bytes. */
/* Find session by letter.
 */
int find_session_by_letter(char *letter)
{
    int i;
    for (i=0;i<nterms+p3_bots;++i) {
        if ((p3_users[i].flags&1) && p3_users[i].letter==*letter) {
            othusn=i;
            p3_other=p3_users+othusn;
            return othusn;
        }
    }
    p3_other=0;
    return othusn=-1;
}
/* NE 0005:05c7, 103 bytes. */
#ifdef CT_BUILD_count_hunters
/* Count hunters.
 */
int   count_hunters(int team)
{
    int count=0, i;               /* Count */
    for (i=nterms;i<nterms+p3_bots;++i) {
        if (p3_users[i].target_type==2 && p3_users[i].target==team) ++count;
    }
    return count;
}
#else
int   count_hunters(int team);
#endif
/* NE 0005:062e, 122 bytes. */
#ifdef CT_BUILD_tank_distance
/* Tank distance.
 */
int   tank_distance(P3Tank  *a, P3Tank  *b)
{
    int result;                   /* Result from zone_distance */
    result=zone_distance(a->prov_col*30+a->zone_col,p3_map_size*15-(a->prov_row*15+a->zone_row),
                      b->prov_col*30+b->zone_col,p3_map_size*15-(b->prov_row*15+b->zone_row));
    return result;
}
#else
int   tank_distance(P3Tank  *a, P3Tank  *b);
#endif
/* NE 0005:06a8, 134 bytes. */
#ifdef CT_BUILD_zone_distance
/* Zone distance.
 */
int   zone_distance(int x1,int y1,int x2,int y2)
{
    return sqrt(pow(x2-x1,2.0)+pow(y2-y1,2.0));
}
#else
int   zone_distance(int x1,int y1,int x2,int y2);
#endif
#else
/* NE 0004:1031, 133 bytes. */
int   can_buy_system(int weapon);
/* NE 0004:10b6, 193 bytes. */
void   install_system(int weapon);
/* NE 0004:1177, 240 bytes. */
void   shop_fire_control(void);
/* NE 0004:1267, 97 bytes. */
int   can_buy_fire_control(int armor);
/* NE 0004:12c8, 54 bytes. */
void   install_fire_control(int armor);
/* NE 0004:12fe, 100 bytes. */
void   shop_tank_name(void);
/* NE 0004:1362, 346 bytes. */
void   save_new_tank(void);
/* NE 0004:14bc, 1278 bytes. */
void   create_mechanoid(int channel);
/* The original variadic helper forwards the next stack word unconditionally,
 * including when the selected message does not consume that argument. */
/* NE 0004:19ba, 31 bytes. */
void   shop_message(int message,int argument);
/* NE 0004:19d9, 110 bytes. */
void   shop_prompt(void);
#endif

#undef PART01_SEGMENT
#undef PART03_SEGMENT
#undef PART04_SEG
#undef P3_USER_AT
#undef PART03_SEGMENT
#undef _ctype
#undef margc
#undef margv
#undef othuap
#undef othusn
#undef othusp
#undef p3_usrptr
#undef usaptr
#undef user
#undef usrptr
#define p3_usrptr usrptr
/* Dispatch the current tank outfitting prompt.
 */
void   shop_input(void)
{
    if (margc == 0 && usrptr->substt != 285) {
        prfmsg(usrptr->substt);
        if (usrptr->substt == 291) {
        } else {
            shop_prompt();
        }
    
        outprf(usrnum);
        return;
    } else {
        switch (usrptr->substt) {
        case 268: shop_start(); break;
        case 292: shop_model(); break;
        case 278: shop_hull(); break;
        case 280: shop_armor(); break;
        case 282: shop_chassis(); break;
        case 285: shop_weapon(); break;
        case 287: shop_system(); break;
        case 289: shop_fire_control(); break;
        case 291: shop_tank_name(); break;
        default: prf(bad_state); usrptr->substt=0; break;
        }
    
        outprf(usrnum);
        return;
    }
    
}

#undef P3_USER_AT
#undef PART03_SEGMENT
#undef _ctype
#undef margc
#undef margv
#undef othuap
#undef othusn
#undef othusp
#undef p3_usrptr
#undef usaptr
#undef user
#undef usrptr
#define p3_usrptr usrptr
/* Start outfitting a tank.
 */
void   shop_start(void)
{
    typedef Player  * AliasType_current_player;
    typedef long AliasType_purchase_limit;

    int slot;                     /* Slot */
    switch (toupper((unsigned char)*margv[0])) {
    case '1':
        setmem((*(AliasType_current_player *)&ct_current)->tank,592,0);
        for(slot=0;slot<10;++slot) (*(AliasType_current_player *)&ct_current)->tank->mounts[slot].flags=0;
        prfmsg(usrptr->substt = 292);
        shop_prompt(); return;
    case '2':
        if ((*(AliasType_current_player *)&ct_current)->account->debt >= (*(AliasType_purchase_limit *)&ct_credit_limit)) {
            prfmsg(SELFUST,format_number((*(AliasType_purchase_limit *)&ct_credit_limit))); shop_prompt(); return;
        }
        else {
            setmem((*(AliasType_current_player *)&ct_current)->tank,592,0);
            (*(AliasType_current_player *)&ct_current)->tank->model = -1;
            for(slot=0;slot<10;++slot) (*(AliasType_current_player *)&ct_current)->tank->mounts[slot].flags=0;
            prfmsg(HULL);
            prfmsg(usrptr->substt = 278);
        }
        shop_prompt(); return;
    default: prfmsg(CUSTPMT); break;
    }
    shop_prompt();
}

#undef P3_USER_AT
#undef PART03_SEGMENT
#undef _ctype
#undef margc
#undef margv
#undef othuap
#undef othusn
#undef othusp
#undef p3_usrptr
#undef usaptr
#undef user
#undef usrptr
#define p3_usrptr usrptr
/* Choose a stock tank model or a custom build.
 */
void   shop_model(void)
{
    typedef Player  * AliasType_current_player;
    typedef Preset AliasType_presets;
    typedef long AliasType_purchase_limit;

    int item, slot;               /* Item, Slot */
    if (margc == 1 && sameas(margv[0],question_word)) {
        shop_message(usrptr->substt,-1); return;
    }
    if (margc == 2 && sameas(margv[0],help_word)) {
        if (isalpha((unsigned char)*margv[1]) || (item=(int)atol(margv[1]))>8 || item<=0)
            shop_message(270,8);
        else shop_message(292+item,-1);
        return;
    }
    item=-1;
    if (isalpha((unsigned char)*margv[0]) || (item=(int)atol(margv[0]))>8 || item<=0) {
        if ((usrptr->flags & 64L) && item<=14 && item>8) {
            prf(hidden_template_note); outprf(usrnum);
        } else { shop_message(270,8); return; }
    }
    --item;
    if (((AliasType_presets *)&ct_tank_types)[item].price > (*(AliasType_current_player *)&ct_current)->account->cash) {
        shop_message(271,-1); return;
    }
    if ((*(AliasType_current_player *)&ct_current)->account->debt >= (*(AliasType_purchase_limit *)&ct_credit_limit) && ((AliasType_presets *)&ct_tank_types)[item].price>0L) {
        prfmsg(SELFUST,format_number((*(AliasType_purchase_limit *)&ct_credit_limit))); shop_prompt(); return;
    }
    (*(AliasType_current_player *)&ct_current)->account->cash -= ((AliasType_presets *)&ct_tank_types)[item].price;
    (*(AliasType_current_player *)&ct_current)->tank->model=item;
    install_hull(((AliasType_presets *)&ct_tank_types)[item].hull);
    install_armor(((AliasType_presets *)&ct_tank_types)[item].armor);
    install_chassis(((AliasType_presets *)&ct_tank_types)[item].chassis);
    install_fire_control(((AliasType_presets *)&ct_tank_types)[item].fire_control);
    for(slot=0;slot<10;++slot)
        if(((AliasType_presets *)&ct_tank_types)[item].weapons[slot]>-1) install_weapon(((AliasType_presets *)&ct_tank_types)[item].weapons[slot],slot);
    for(slot=0;slot<10;++slot)
        if(((AliasType_presets *)&ct_tank_types)[item].systems[slot]>-1) install_system(((AliasType_presets *)&ct_tank_types)[item].systems[slot]);
    clrprf();
    prfmsg(usrptr->substt=291);
}

#undef P3_USER_AT
#undef PART03_SEGMENT
#undef _ctype
#undef margc
#undef margv
#undef othuap
#undef othusn
#undef othusp
#undef p3_usrptr
#undef usaptr
#undef user
#undef usrptr
#define p3_usrptr usrptr
/* Choose the hull for this tank.
 */
void   shop_hull(void)
{
    typedef Player  * AliasType_current_player;

    int item;                     /* Item */
    if (sameas(margv[0], help_word) || sameas(margv[0], question_word))
        shop_message(375,-1);
    else if (isalpha((unsigned char)*margv[0])) shop_message(270,6);
    else {
        item = (int)atol(margv[0]) - 1;
        if (can_buy_hull(item)) {
            (*(AliasType_current_player *)&ct_current)->account->cash -= hulls[item].price;
            install_hull(item);
            prfmsg(usrptr->substt = 280);
        }
        shop_prompt();
    }
}

#undef P3_USER_AT
#undef PART03_SEGMENT
#undef _ctype
#undef margc
#undef margv
#undef othuap
#undef othusn
#undef othusp
#undef p3_usrptr
#undef usaptr
#undef user
#undef usrptr
#define p3_usrptr usrptr
/* Can buy hull.
 */
int   can_buy_hull(int item)
{
    typedef Player  * AliasType_current_player;

    if (item >= 6 || item < 0) { prfmsg(NOTENUF, 6); return 0; }
    if (hulls[item].price > (*(AliasType_current_player *)&ct_current)->account->cash) {
        prfmsg(BANKSFUL); return 0;
    }
    return 1;
}

#undef P3_USER_AT
#undef PART03_SEGMENT
#undef _ctype
#undef margc
#undef margv
#undef othuap
#undef othusn
#undef othusp
#undef p3_usrptr
#undef usaptr
#undef user
#undef usrptr
#define p3_usrptr usrptr
/* Install hull.
 */
void   install_hull(int item)
{
    typedef Player  * AliasType_current_player;

    if (item >= 6) catastro(bad_hull, item);
    (*(AliasType_current_player *)&ct_current)->tank->hull = item;
    (*(AliasType_current_player *)&ct_current)->tank->max_damage = hulls[item].max_damage;
    (*(AliasType_current_player *)&ct_current)->tank->damage = 0;
}

#undef P3_USER_AT
#undef PART03_SEGMENT
#undef _ctype
#undef margc
#undef margv
#undef othuap
#undef othusn
#undef othusp
#undef p3_usrptr
#undef usaptr
#undef user
#undef usrptr
#define p3_usrptr usrptr
/* Choose the armor for this hull.
 */
void   shop_armor(void)
{
    typedef Player  * AliasType_current_player;
    typedef Engine AliasType_engines;

    int item;                     /* Item */
    if (sameas(margv[0], help_word) || sameas(margv[0], question_word))
        shop_message(376,-1);
    else if (isalpha((unsigned char)*margv[0])) shop_message(270,7);
    else {
        item = (int)atol(margv[0]) - 1;
        if (can_buy_armor(item)) {
            (*(AliasType_current_player *)&ct_current)->account->cash -= ((AliasType_engines *)&ct_armors)[item].price;
            install_armor(item);
            prfmsg(usrptr->substt = 282);
        }
        shop_prompt();
    }
}

#undef P3_USER_AT
#undef PART03_SEGMENT
#undef _ctype
#undef margc
#undef margv
#undef othuap
#undef othusn
#undef othusp
#undef p3_usrptr
#undef usaptr
#undef user
#undef usrptr
#define p3_usrptr usrptr
/* Can buy armor.
 */
int   can_buy_armor(int item)
{
    typedef Player  * AliasType_current_player;
    typedef Engine AliasType_engines;

    if (item >= 7 || item < 0) { prfmsg(NOTENUF, 7); return 0; }
    if (((AliasType_engines *)&ct_armors)[item].price > (*(AliasType_current_player *)&ct_current)->account->cash) {
        prfmsg(BANKSFUL); return 0;
    }
    return 1;
}

#undef P3_USER_AT
#undef PART03_SEGMENT
#undef _ctype
#undef margc
#undef margv
#undef othuap
#undef othusn
#undef othusp
#undef p3_usrptr
#undef usaptr
#undef user
#undef usrptr
#define p3_usrptr usrptr
/* Install armor.
 */
void   install_armor(int item)
{
    typedef Player  * AliasType_current_player;
    typedef Engine AliasType_engines;

    if (item >= 7) catastro(bad_engine, item);
    (*(AliasType_current_player *)&ct_current)->tank->armor = item;
    (*(AliasType_current_player *)&ct_current)->tank->max_damage = (*(AliasType_current_player *)&ct_current)->tank->max_damage + ((AliasType_engines *)&ct_armors)[item].damage_bonus;
}

#undef P3_USER_AT
#undef PART03_SEGMENT
#undef _ctype
#undef margc
#undef margv
#undef othuap
#undef othusn
#undef othusp
#undef p3_usrptr
#undef usaptr
#undef user
#undef usrptr
#define p3_usrptr usrptr
/* Choose the chassis for this tank.
 */
void   shop_chassis(void)
{
    typedef Player  * AliasType_current_player;

    int item;                     /* Item */
    if (sameas(margv[0], help_word) || sameas(margv[0], question_word))
        shop_message(377,-1);
    else if (isalpha((unsigned char)*margv[0])) shop_message(270,5);
    else {
        item = (int)atol(margv[0]) - 1;
        if (can_buy_chassis(item)) {
            (*(AliasType_current_player *)&ct_current)->account->cash -= armors[item].price;
            install_chassis(item);
            prfmsg(usrptr->substt = 285);
            show_weapon_banks();
        }
        shop_prompt();
    }
}

#undef P3_USER_AT
#undef PART03_SEGMENT
#undef _ctype
#undef margc
#undef margv
#undef othuap
#undef othusn
#undef othusp
#undef p3_usrptr
#undef usaptr
#undef user
#undef usrptr
#define p3_usrptr usrptr
/* Can buy chassis.
 */
int   can_buy_chassis(int item)
{
    typedef Player  * AliasType_current_player;

    if (item >= 5 || item < 0) { prfmsg(NOTENUF, 5); return 0; }
    if (armors[item].price > (*(AliasType_current_player *)&ct_current)->account->cash) {
        prfmsg(BANKSFUL); return 0;
    }
    if (hulls[(*(AliasType_current_player *)&ct_current)->tank->hull].min_chassis > item) {
        prfmsg(WPNLIST, armors[hulls[(*(AliasType_current_player *)&ct_current)->tank->hull].min_chassis].name,
               hulls[(*(AliasType_current_player *)&ct_current)->tank->hull].name);
        return 0;
    }
    return 1;
}

#undef P3_USER_AT
#undef PART03_SEGMENT
#undef _ctype
#undef margc
#undef margv
#undef othuap
#undef othusn
#undef othusp
#undef p3_usrptr
#undef usaptr
#undef user
#undef usrptr
#define p3_usrptr usrptr
/* Install chassis.
 */
void   install_chassis(int item)
{
    typedef Player  * AliasType_current_player;

    if (item >= 5) catastro(bad_armor, item);
    (*(AliasType_current_player *)&ct_current)->tank->chassis = item;
    (*(AliasType_current_player *)&ct_current)->tank->top_speed = armors[item].capacity;
    (*(AliasType_current_player *)&ct_current)->tank->terrain_limit = armors[item].value;
}

#undef P3_USER_AT
#undef PART03_SEGMENT
#undef _ctype
#undef margc
#undef margv
#undef othuap
#undef othusn
#undef othusp
#undef p3_usrptr
#undef usaptr
#undef user
#undef usrptr
#define p3_usrptr usrptr
/* Choose a weapon and its bank.
 */
void   shop_weapon(void)
{
    typedef Player  * AliasType_current_player;
    typedef Weapon AliasType_weapons;

    int item, slot;               /* Item, Slot */
    if (margc == 0) { prfmsg(usrptr->substt); show_weapon_banks(); shop_prompt(); return; }
    else if (sameas(margv[0], help_word) || sameas(margv[0], question_word)) {
        shop_message(378,-1); return;
    } else if (toupper((unsigned char)*margv[0]) == 'D') { prfmsg(usrptr->substt = 287); shop_prompt(); return; }
    else if (isalpha((unsigned char)*margv[0])) { shop_message(270,weapon_count); return; }
    else {
        item = (int)atol(margv[0]) - 1;
        if (can_buy_weapon(item)) {
            for (slot=0; slot<10; ++slot)
                if (!((*(AliasType_current_player *)&ct_current)->tank->mounts[slot].flags & 1)) break;
            (*(AliasType_current_player *)&ct_current)->account->cash -= ((AliasType_weapons *)&ct_weapons)[item].price;
            install_weapon(item,slot);
            show_weapon_banks();
        }
    }
    shop_prompt();
}

#undef P3_USER_AT
#undef PART03_SEGMENT
#undef _ctype
#undef margc
#undef margv
#undef othuap
#undef othusn
#undef othusp
#undef p3_usrptr
#undef usaptr
#undef user
#undef usrptr
#define p3_usrptr usrptr
/* Can buy weapon.
 */
int   can_buy_weapon(int item)
{
    typedef Player  * AliasType_current_player;
    typedef Weapon AliasType_weapons;

    int slot;                     /* Slot */
    if (item >= weapon_count || item < 0) { prfmsg(NOTENUF, weapon_count); return 0; }
    if (((AliasType_weapons *)&ct_weapons)[item].price > (*(AliasType_current_player *)&ct_current)->account->cash) {
        prfmsg(BANKSFUL); return 0;
    }
    for (slot = 0; slot < 10; ++slot)
        if (!((*(AliasType_current_player *)&ct_current)->tank->mounts[slot].flags & 1)) break;
    if (slot >= 10 || slot >= hulls[(*(AliasType_current_player *)&ct_current)->tank->hull].weapon_banks) {
        prfmsg(BANKINST); return 0;
    }
    return 1;
}

#undef P3_USER_AT
#undef PART03_SEGMENT
#undef _ctype
#undef margc
#undef margv
#undef othuap
#undef othusn
#undef othusp
#undef p3_usrptr
#undef usaptr
#undef user
#undef usrptr
#define p3_usrptr usrptr
/* Install weapon.
 */
void   install_weapon(register int item, int slot)
{
    typedef Player  * AliasType_current_player;
    typedef Weapon AliasType_weapons;

    if (item >= weapon_count) catastro(bad_weapon, item);
    (*(AliasType_current_player *)&ct_current)->tank->mounts[slot].flags |= 1;
    (*(AliasType_current_player *)&ct_current)->tank->mounts[slot].type = item;
    (*(AliasType_current_player *)&ct_current)->tank->mounts[slot].reload_time = ((AliasType_weapons *)&ct_weapons)[item].reload_time;
    (*(AliasType_current_player *)&ct_current)->tank->mounts[slot].ammo = ((AliasType_weapons *)&ct_weapons)[item].max_ammo;
    (*(AliasType_current_player *)&ct_current)->tank->mounts[slot].damage = 0;
    (*(AliasType_current_player *)&ct_current)->tank->mounts[slot].load_timer = 0;
    prfmsg(BANKSARE, ((AliasType_weapons *)&ct_weapons)[item].name, slot + 1);
}

#undef P3_USER_AT
#undef PART03_SEGMENT
#undef _ctype
#undef margc
#undef margv
#undef othuap
#undef othusn
#undef othusp
#undef p3_usrptr
#undef usaptr
#undef user
#undef usrptr
#define p3_usrptr usrptr
extern char nt_pool_410334[];     /* Pooled literal at 410334 */
#define mount_format (nt_pool_410334 + 711)
#define empty_format (nt_pool_410334 + 718)
#define newline (nt_pool_410334 + 541)
/* List the weapons fitted to this hull.
 */
void   show_weapon_banks(void)
{
    typedef Player  * AliasType_current_player;

    int slot;                     /* Slot */
    prfmsg(DEFNONE);
    for (slot = 0; slot < hulls[(*(AliasType_current_player *)&ct_current)->tank->hull].weapon_banks; ++slot) {
        if ((*(AliasType_current_player *)&ct_current)->tank->mounts[slot].flags & 1)
            prf(mount_format, (*(AliasType_current_player *)&ct_current)->tank->mounts[slot].type + 1);
        else prf(empty_format);
    }
    prf(newline);
}
#undef mount_format
#undef empty_format
#undef newline


#undef P3_USER_AT
#undef PART03_SEGMENT
#undef _ctype
#undef margc
#undef margv
#undef othuap
#undef othusn
#undef othusp
#undef p3_usrptr
#undef usaptr
#undef user
#undef usrptr
#define p3_usrptr usrptr
/* Choose a defense system.
 */
void   shop_system(void)
{
    typedef Accessory AliasType_accessories;
    typedef Player  * AliasType_current_player;

    int item, count;              /* Item, Count */
    if(sameas(margv[0],help_word) || sameas(margv[0],question_word)) shop_message(379,-1);
    else if(toupper((unsigned char)*margv[0])=='D') {
        prfmsg(usrptr->substt=289); shop_prompt();
    } else if(toupper((unsigned char)*margv[0])=='V') {
        count=0;
        for(item=0;item<10;++item)
            if((*(AliasType_current_player *)&ct_current)->tank->systems[item].flags & 1) {
                prf(accessory_format,((AliasType_accessories *)&ct_cloak)[item].code,((AliasType_accessories *)&ct_cloak)[item].name);
                ++count;
            }
        if(!count) prfmsg(DEFALRDY);
        shop_prompt();
    } else if(isalpha((unsigned char)*margv[0])) shop_message(270,5);
    else {
        item=(int)atol(margv[0])-1;
        if(can_buy_system(item)) {
            (*(AliasType_current_player *)&ct_current)->account->cash-=((AliasType_accessories *)&ct_cloak)[item].price;
            install_system(item);
        }
        shop_prompt();
    }
}

#undef P3_USER_AT
#undef PART03_SEGMENT
#undef _ctype
#undef margc
#undef margv
#undef othuap
#undef othusn
#undef othusp
#undef p3_usrptr
#undef usaptr
#undef user
#undef usrptr
#define P3_USER_AT(offset) ((P3User  *)((char  *)(*(AliasType_p3_users *)&ct_sessions) + (offset)))
#define PART03_SEGMENT 5
#define p3_usrptr usrptr
/* Can buy system.
 */
int   can_buy_system(int weapon)
{
    typedef P3User  * AliasType_p3_current;

    if (weapon>=5 || weapon<0) { prfmsg(NOTENUF,5); return 0; }
    if (p3_weapon_types[weapon].price>(*(AliasType_p3_current *)&ct_current)->account->cash) {
        prfmsg(BANKSFUL); return 0;
    }
    if ((*(AliasType_p3_current *)&ct_current)->tank->systems[weapon].flags&1) { prfmsg(CUSTBLD); return 0; }
    return 1;
}

#undef P3_USER_AT
#undef PART03_SEGMENT
#undef _ctype
#undef margc
#undef margv
#undef othuap
#undef othusn
#undef othusp
#undef p3_usrptr
#undef usaptr
#undef user
#undef usrptr
#define P3_USER_AT(offset) ((P3User  *)((char  *)(*(AliasType_p3_users *)&ct_sessions) + (offset)))
#define PART03_SEGMENT 5
#define p3_usrptr usrptr
/* Install system.
 */
void   install_system(int weapon)
{
    typedef P3User  * AliasType_p3_current;

    if (weapon>=5) catastro(p3_bad_weapon,weapon);
    (*(AliasType_p3_current *)&ct_current)->tank->systems[weapon].flags=1;
    (*(AliasType_p3_current *)&ct_current)->tank->systems[weapon].type=weapon;
    (*(AliasType_p3_current *)&ct_current)->tank->systems[weapon].reload_time=p3_weapon_types[weapon].timer;
    (*(AliasType_p3_current *)&ct_current)->tank->systems[weapon].load_timer=p3_weapon_types[weapon].counter;
    (*(AliasType_p3_current *)&ct_current)->tank->systems[weapon].damage=0;
    prf(p3_weapon_format,p3_weapon_types[weapon].name);
}

#undef P3_USER_AT
#undef PART03_SEGMENT
#undef _ctype
#undef margc
#undef margv
#undef othuap
#undef othusn
#undef othusp
#undef p3_usrptr
#undef usaptr
#undef user
#undef usrptr
#define P3_USER_AT(offset) ((P3User  *)((char  *)(*(AliasType_p3_users *)&ct_sessions) + (offset)))
#define PART03_SEGMENT 5
#define p3_usrptr usrptr
/* Choose the fire control equipment.
 */
void   shop_fire_control(void)
{
    typedef P3User  * AliasType_p3_current;
    typedef char AliasType_p3_help;
    typedef char AliasType_p3_question;

    int armor;                    /* Equipped armor */
    if (sameas(margv[0],((AliasType_p3_question *)&help_word)) || sameas(margv[0],((AliasType_p3_help *)&question_word)))
        shop_message(380,-1);
    else if (isalpha((unsigned char)*margv[0])) shop_message(270,5);
    else {
        armor=atol(margv[0])-1;
        if (can_buy_fire_control(armor)) {
            (*(AliasType_p3_current *)&ct_current)->account->cash-=p3_armor[armor].price;
            install_fire_control(armor);
            prfmsg(p3_usrptr->substt=291);
        } else shop_prompt();
    }
}

#undef P3_USER_AT
#undef PART03_SEGMENT
#undef _ctype
#undef margc
#undef margv
#undef othuap
#undef othusn
#undef othusp
#undef p3_usrptr
#undef usaptr
#undef user
#undef usrptr
#define P3_USER_AT(offset) ((P3User  *)((char  *)(*(AliasType_p3_users *)&ct_sessions) + (offset)))
#define PART03_SEGMENT 5
#define p3_usrptr usrptr
/* Can buy fire control.
 */
int   can_buy_fire_control(int armor)
{
    typedef P3User  * AliasType_p3_current;

    if (armor>=5 || armor<0) {prfmsg(NOTENUF,5);return 0;}
    if (p3_armor[armor].price>(*(AliasType_p3_current *)&ct_current)->account->cash) {
        prfmsg(BANKSFUL);return 0;
    }
    return 1;
}

#undef P3_USER_AT
#undef PART03_SEGMENT
#undef _ctype
#undef margc
#undef margv
#undef othuap
#undef othusn
#undef othusp
#undef p3_usrptr
#undef usaptr
#undef user
#undef usrptr
#define P3_USER_AT(offset) ((P3User  *)((char  *)(*(AliasType_p3_users *)&ct_sessions) + (offset)))
#define PART03_SEGMENT 5
#define p3_usrptr usrptr
/* Install fire control.
 */
void   install_fire_control(int armor)
{
    typedef P3User  * AliasType_p3_current;

    if (armor>=5) catastro(p3_bad_armor,armor);
    (*(AliasType_p3_current *)&ct_current)->tank->fire_control=armor;
}

#undef P3_USER_AT
#undef PART03_SEGMENT
#undef _ctype
#undef margc
#undef margv
#undef othuap
#undef othusn
#undef othusp
#undef p3_usrptr
#undef usaptr
#undef user
#undef usrptr
#define P3_USER_AT(offset) ((P3User  *)((char  *)(*(AliasType_p3_users *)&ct_sessions) + (offset)))
#define PART03_SEGMENT 5
#define p3_usrptr usrptr
/* Read the new tank name.
 */
void   shop_tank_name(void)
{
    typedef P3User  * AliasType_p3_current;

    rstrin();
    strncpy((*(AliasType_p3_current *)&ct_current)->tank->name,margv[0],29);
    save_new_tank();
    prfmsg(GETALIFE);
    p3_usrptr->substt=1;
    prfmsg(INTRO);
}

#undef P3_USER_AT
#undef PART03_SEGMENT
#undef _ctype
#undef margc
#undef margv
#undef othuap
#undef othusn
#undef othusp
#undef p3_usrptr
#undef usaptr
#undef user
#undef usrptr
#define P3_USER_AT(offset) ((P3User  *)((char  *)(*(AliasType_p3_users *)&ct_sessions) + (offset)))
#define PART03_SEGMENT 5
#define p3_usrptr usrptr
/* Save the finished tank and charge the account.
 */
void   save_new_tank(void)
{
    typedef void  * AliasType_p3_account_file;
    typedef P3User  * AliasType_p3_current;
    typedef void  * AliasType_p3_tank_file;

    setbtv((*(AliasType_p3_tank_file *)&ct_tanks));
    stzcpy((*(AliasType_p3_current *)&ct_current)->tank->userid,usaptr->userid,30);
    (*(AliasType_p3_current *)&ct_current)->tank->flags=0;
    ++(*(AliasType_p3_current *)&ct_current)->account->last_tank_id;
    (*(AliasType_p3_current *)&ct_current)->tank->id=(*(AliasType_p3_current *)&ct_current)->account->last_tank_id;
    (*(AliasType_p3_current *)&ct_current)->tank->prov_row=(*(AliasType_p3_current *)&ct_current)->tank->prov_col=-1;
    (*(AliasType_p3_current *)&ct_current)->tank->zone_row=(*(AliasType_p3_current *)&ct_current)->tank->zone_col=-1;
    insbtv((*(AliasType_p3_current *)&ct_current)->tank);
    setbtv((*(AliasType_p3_account_file *)&ct_accounts));
    getbtv(NULL,usaptr->userid,0,5);
    updbtv((*(AliasType_p3_current *)&ct_current)->account);
}

#undef P3_USER_AT
#undef PART03_SEGMENT
#undef _ctype
#undef margc
#undef margv
#undef othuap
#undef othusn
#undef othusp
#undef p3_usrptr
#undef usaptr
#undef user
#undef usrptr
#define P3_USER_AT(offset) ((P3User  *)((char  *)(*(AliasType_p3_users *)&ct_sessions) + (offset)))
#define PART03_SEGMENT 5
#define p3_usrptr usrptr
/* Fit out a mechanoid from its model.
 */
void   create_mechanoid(int channel)
{
    typedef P3Chassis AliasType_p3_chassis;
    typedef P3User  * AliasType_p3_current;
    typedef long AliasType_p3_initial_credits;
    typedef int AliasType_p3_map_size;
    typedef P3User  * AliasType_p3_users;

    int i, chassis;               /* Chassis */
    int chance;                   /* Chance */
    P3User  *saved;
    saved=(*(AliasType_p3_current *)&ct_current);
    (*(AliasType_p3_current *)&ct_current)=(*(AliasType_p3_users *)&ct_sessions)+channel;
    (*(AliasType_p3_current *)&ct_current)->channel=channel;
    if (channel>=nterms) (*(AliasType_p3_current *)&ct_current)->letter=channel-nterms+'a';
    else (*(AliasType_p3_current *)&ct_current)->letter=channel+'A';
    (*(AliasType_p3_current *)&ct_current)->flags=0;
    (*(AliasType_p3_current *)&ct_current)->flags|=1;
    (*(AliasType_p3_current *)&ct_current)->target=0;
    (*(AliasType_p3_current *)&ct_current)->target_type=1;
    (*(AliasType_p3_current *)&ct_current)->last_attacker=-1;
    (*(AliasType_p3_current *)&ct_current)->self_destruct=0;
    for (i=0;i<10;++i) {
        (*(AliasType_p3_current *)&ct_current)->incoming[i].type=0;
        (*(AliasType_p3_current *)&ct_current)->incoming[i].source=0;
        (*(AliasType_p3_current *)&ct_current)->incoming[i].distance=0;
    }
    stzcpy((*(AliasType_p3_current *)&ct_current)->account->userid,p3_empty,30);
    (*(AliasType_p3_current *)&ct_current)->account->cash=(*(AliasType_p3_initial_credits *)&ct_start_credits);
    (*(AliasType_p3_current *)&ct_current)->account->score=0L;
    (*(AliasType_p3_current *)&ct_current)->account->kills=0;
    (*(AliasType_p3_current *)&ct_current)->account->flags=0;
    (*(AliasType_p3_current *)&ct_current)->province[0]=(*(AliasType_p3_current *)&ct_current)->tank->prov_row=rand()%(*(AliasType_p3_map_size *)&ct_world_size);
    (*(AliasType_p3_current *)&ct_current)->province[1]=(*(AliasType_p3_current *)&ct_current)->tank->prov_col=rand()%(*(AliasType_p3_map_size *)&ct_world_size);
    (*(AliasType_p3_current *)&ct_current)->tank->zone_row=rand()%15;
    (*(AliasType_p3_current *)&ct_current)->tank->zone_col=rand()%30;
    stzcpy((*(AliasType_p3_current *)&ct_current)->tank->userid,p3_empty,30);
    (*(AliasType_p3_current *)&ct_current)->tank->flags=0;
    (*(AliasType_p3_current *)&ct_current)->tank->heading=90;
    (*(AliasType_p3_current *)&ct_current)->tank->new_heading=90;
    (*(AliasType_p3_current *)&ct_current)->tank->kills=0;
    (*(AliasType_p3_current *)&ct_current)->tank->speed=1;
    (*(AliasType_p3_current *)&ct_current)->tank->new_speed=1;
    chance=rand()%101;
    for (i=8;i<14;++i) if (chance<=((AliasType_p3_chassis *)&ct_tank_types)[i].spawn_chance) break;
    if (i>=14) i=8;
    chassis=(*(AliasType_p3_current *)&ct_current)->tank->model=i;
    setmem((*(AliasType_p3_current *)&ct_current)->tank->name,29,0);
    strncpy((*(AliasType_p3_current *)&ct_current)->tank->name,((AliasType_p3_chassis *)&ct_tank_types)[chassis].name,29);
    strcat((*(AliasType_p3_current *)&ct_current)->tank->name,p3_name_open);
    (*(AliasType_p3_current *)&ct_current)->tank->name[strlen((*(AliasType_p3_current *)&ct_current)->tank->name)]=(*(AliasType_p3_current *)&ct_current)->letter;
    strcat((*(AliasType_p3_current *)&ct_current)->tank->name,p3_name_close);
    install_hull(((AliasType_p3_chassis *)&ct_tank_types)[chassis].hull);
    install_armor(((AliasType_p3_chassis *)&ct_tank_types)[chassis].armor);
    install_chassis(((AliasType_p3_chassis *)&ct_tank_types)[chassis].chassis);
    install_fire_control(((AliasType_p3_chassis *)&ct_tank_types)[chassis].fire_control);
    for (i=0;i<10;++i)
        if (((AliasType_p3_chassis *)&ct_tank_types)[chassis].weapons[i]>-1) install_weapon(((AliasType_p3_chassis *)&ct_tank_types)[chassis].weapons[i],i);
    for (i=0;i<10;++i)
        if (((AliasType_p3_chassis *)&ct_tank_types)[chassis].systems[i]>-1) install_system(((AliasType_p3_chassis *)&ct_tank_types)[chassis].systems[i]);
    (*(AliasType_p3_current *)&ct_current)->tank->terrain_limit=9;
    (*(AliasType_p3_current *)&ct_current)=saved;
}

#undef P3_USER_AT
#undef PART03_SEGMENT
#undef _ctype
#undef margc
#undef margv
#undef othuap
#undef othusn
#undef othusp
#undef p3_usrptr
#undef usaptr
#undef user
#undef usrptr
#define P3_USER_AT(offset) ((P3User  *)((char  *)(*(AliasType_p3_users *)&ct_sessions) + (offset)))
#define PART03_SEGMENT 5
#define p3_usrptr usrptr
/* Print the current outfitting message.
 */
void   shop_message(int message,int argument)
{
    if (message == -1) prfmsg(message);
    else prfmsg(message,argument);
    shop_prompt();
}

#undef P3_USER_AT
#undef PART03_SEGMENT
#undef _ctype
#undef margc
#undef margv
#undef othuap
#undef othusn
#undef othusp
#undef p3_usrptr
#undef usaptr
#undef user
#undef usrptr
#define P3_USER_AT(offset) ((P3User  *)((char  *)(*(AliasType_p3_users *)&ct_sessions) + (offset)))
#define PART03_SEGMENT 5
#define p3_usrptr usrptr
/* Print the next outfitting prompt.
 */
void   shop_prompt(void)
{
    typedef P3User  * AliasType_p3_current;

    if (p3_usrptr->substt>=0x116 && p3_usrptr->substt<=0x121)
        prfmsg(p3_usrptr->substt+1);
    prfmsg(INVNUM,format_number((*(AliasType_p3_current *)&ct_current)->account->cash));
}

