/* SEG5.C - NT Cybertank routines from has_prefix through run_antimissile. */

extern unsigned char armors[];    /* Armors */
extern unsigned char ct_cloak[];  /* Cloak */
extern unsigned char ct_current[]; /* Current */
extern unsigned char ct_extra_sessions[]; /* Extra sessions */
extern unsigned char ct_log[];    /* Activity log stream */
extern unsigned char ct_maps[];   /* Province database handle */
extern unsigned char ct_screen_absorption[]; /* Screen absorption */
extern unsigned char ct_shield_absorption[]; /* Shield absorption */
extern unsigned char ct_other[];  /* Other */
extern unsigned char ct_sessions[]; /* Session table indexed by channel */
extern unsigned char ct_skills[]; /* Skills */
extern unsigned char ct_spawn_enabled[]; /* Spawn enabled */
extern unsigned char ct_spawn_x[]; /* Spawn x */
extern unsigned char ct_spawn_y[]; /* Spawn y */
extern unsigned char ct_tank_types[]; /* Tank types */
extern unsigned char ct_tanks[];  /* Tank database handle */
extern unsigned char ct_weapons[]; /* Weapons */
extern unsigned char ct_world_size[]; /* World size */
extern unsigned char event_text[]; /* Shared by attack_troops and destroy_tank */
#include "CODE_ALIASES.H"
#include "IMPORT_ALIASES.H"
#define PART03_SEGMENT 5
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
#define usrptr p3_header_usrptr
#define usaptr p3_header_usaptr
#define othusn p3_header_othusn
#define othusp p3_header_othusp
#define othuap p3_header_othuap
#define user p3_header_user
#define _ctype p3_header__ctype
#include "common.h"
#include "INFCTMSG.H"

#undef margv
#undef usrptr
#undef usaptr
#undef othusn
#undef othusp
#undef othuap
#undef user
#undef _ctype
extern __declspec(dllimport) char  *  margv[]; /* Command arguments supplied by the host */
extern __declspec(dllimport) struct p3_header_user  *  usrptr; /* Current channel's session record */
extern struct p3_header_user  *  user; /* Host user record */
extern __declspec(dllimport) struct p3_header_user  *  othusp; /* Other channel session pointer */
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
    int /* +0x04 */ timer, /* +0x08 */ counter, /* +0x0C */ unk_0x10; /* Timer, Counter, Unk 0x10 */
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
    typedef CtUser * AliasType_ct_users;

    int i;
    for (i=0; i<nterms; ++i)
        if ((*(AliasType_ct_users *)&ct_sessions)[i].flags & 1) outprf(i);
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
    typedef CtUser * AliasType_ct_users;

    int i;
    for (i=0; i<nterms; ++i)
        if (i!=usrnum && ((*(AliasType_ct_users *)&ct_sessions)[i].flags & 1)) outprf(i);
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
    typedef CtUser * AliasType_ct_users;

    if (channel>=0 && channel<nterms && ((*(AliasType_ct_users *)&ct_sessions)[channel].flags&1))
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
    typedef P3User  * AliasType_p3_users;

    int i;
    for (i=0; i<nterms; ++i) {
        if (((*(AliasType_p3_users *)&ct_sessions)[i].flags&1) && sameas((char  *)(*(AliasType_p3_users *)&ct_sessions)[i].account,name))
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
    typedef P3User  * AliasType_p3_users;

    int i;
    P3User *user;                 /* Host user record */
    for (i=0,user=(*(AliasType_p3_users *)&ct_sessions); i<nterms; ++i,++user) {
        if (((*(AliasType_p3_users *)&ct_sessions)[i].flags&1) && (*(AliasType_p3_users *)&ct_sessions)[i].tank->prov_row==x && (*(AliasType_p3_users *)&ct_sessions)[i].tank->prov_col==y)
            outprf(i);
    }
    clrprf();
}
/* NE 0005:020e, 161 bytes. */
/* Send to others in province.
 */
void send_to_others_in_province(int x, int y)
{
    typedef P3User  * AliasType_p3_users;

    int i;
    P3User *user;                 /* Host user record */
    for (i=0,user=(*(AliasType_p3_users *)&ct_sessions); i<nterms; ++i,++user) {
        if (i!=usrnum && ((*(AliasType_p3_users *)&ct_sessions)[i].flags&1) && (*(AliasType_p3_users *)&ct_sessions)[i].tank->prov_row==x && (*(AliasType_p3_users *)&ct_sessions)[i].tank->prov_col==y)
            outprf(i);
    }
    clrprf();
}
/* NE 0005:02af, 370 bytes. */
/* Find online user.
 */
int find_online_user(char *name)
{
    typedef P3User  * AliasType_p3_users;

    int count=0, found;           /* Count */
    for (othusn=0; othusn<nterms; ++othusn) {
        othusp=usroff(othusn);
        othuap=uacoff(othusn);
        if (othusp->class>=4 && othusn!=usrnum && ((*(AliasType_p3_users *)&ct_sessions)[othusn].flags&1) && sameto(name,othuap->userid)) {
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
    typedef int AliasType_p3_bots;
    typedef P3User  * AliasType_p3_other;
    typedef P3User  * AliasType_p3_users;

    int i;
    for (i=0;i<nterms+(*(AliasType_p3_bots *)&ct_extra_sessions);++i) {
        if (((*(AliasType_p3_users *)&ct_sessions)[i].flags&1) && (*(AliasType_p3_users *)&ct_sessions)[i].letter==*letter) {
            othusn=i;
            (*(AliasType_p3_other *)&ct_other)=(*(AliasType_p3_users *)&ct_sessions)+othusn;
            return othusn;
        }
    }
    (*(AliasType_p3_other *)&ct_other)=0;
    return othusn=-1;
}
/* NE 0005:05c7, 103 bytes. */
#ifdef CT_BUILD_count_hunters
/* Count hunters.
 */
int   count_hunters(int team)
{
    typedef int AliasType_p3_bots;
    typedef P3User  * AliasType_p3_users;

    int count=0, i;               /* Count */
    for (i=nterms;i<nterms+(*(AliasType_p3_bots *)&ct_extra_sessions);++i) {
        if ((*(AliasType_p3_users *)&ct_sessions)[i].target_type==2 && (*(AliasType_p3_users *)&ct_sessions)[i].target==team) ++count;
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
    typedef int AliasType_p3_map_size;

    int result;                   /* Result from zone_distance */
    result=zone_distance(a->prov_col*30+a->zone_col,(*(AliasType_p3_map_size *)&ct_world_size)*15-(a->prov_row*15+a->zone_row),
                      b->prov_col*30+b->zone_col,(*(AliasType_p3_map_size *)&ct_world_size)*15-(b->prov_row*15+b->zone_row));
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
#ifdef CT_BUILD_can_buy_system
/* Can buy system.
 */
int   can_buy_system(int weapon)
{
    if (weapon>=5 || weapon<0) { prfmsg(NOTENUF,5); return 0; }
    if (p3_weapon_types[weapon].price>p3_current->account->cash) {
        prfmsg(BANKSFUL); return 0;
    }
    if (p3_current->tank->systems[weapon].flags&1) { prfmsg(CUSTBLD); return 0; }
    return 1;
}
#else
int   can_buy_system(int weapon);
#endif
/* NE 0004:10b6, 193 bytes. */
#ifdef CT_BUILD_install_system
/* Install system.
 */
void   install_system(int weapon)
{
    if (weapon>=5) catastro(p3_bad_weapon,weapon);
    p3_current->tank->systems[weapon].flags=1;
    p3_current->tank->systems[weapon].type=weapon;
    p3_current->tank->systems[weapon].reload_time=p3_weapon_types[weapon].timer;
    p3_current->tank->systems[weapon].load_timer=p3_weapon_types[weapon].counter;
    p3_current->tank->systems[weapon].damage=0;
    prf(p3_weapon_format,p3_weapon_types[weapon].name);
}
#else
void   install_system(int weapon);
#endif
/* NE 0004:1177, 240 bytes. */
#ifdef CT_BUILD_shop_fire_control
/* Choose the fire control equipment.
 */
void   shop_fire_control(void)
{
    int armor;                    /* Equipped armor */
    if (sameas(margv[0],p3_question) || sameas(margv[0],p3_help))
        shop_message(380,-1);
    else if (isalpha((unsigned char)*margv[0])) shop_message(270,5);
    else {
        armor=atol(margv[0])-1;
        if (can_buy_fire_control(armor)) {
            p3_current->account->cash-=p3_armor[armor].price;
            install_fire_control(armor);
            prfmsg(usrptr->substt=291);
        } else shop_prompt();
    }
}
#else
void   shop_fire_control(void);
#endif
/* NE 0004:1267, 97 bytes. */
#ifdef CT_BUILD_can_buy_fire_control
/* Can buy fire control.
 */
int   can_buy_fire_control(int armor)
{
    if (armor>=5 || armor<0) {prfmsg(NOTENUF,5);return 0;}
    if (p3_armor[armor].price>p3_current->account->cash) {
        prfmsg(BANKSFUL);return 0;
    }
    return 1;
}
#else
int   can_buy_fire_control(int armor);
#endif
/* NE 0004:12c8, 54 bytes. */
#ifdef CT_BUILD_install_fire_control
/* Install fire control.
 */
void   install_fire_control(int armor)
{
    if (armor>=5) catastro(p3_bad_armor,armor);
    p3_current->tank->fire_control=armor;
}
#else
void   install_fire_control(int armor);
#endif
/* NE 0004:12fe, 100 bytes. */
#ifdef CT_BUILD_shop_tank_name
/* Read the new tank name.
 */
void   shop_tank_name(void)
{
    rstrin();
    strncpy(p3_current->tank->name,margv[0],29);
    save_new_tank();
    prfmsg(GETALIFE);
    usrptr->substt=1;
    prfmsg(INTRO);
}
#else
void   shop_tank_name(void);
#endif
/* NE 0004:1362, 346 bytes. */
#ifdef CT_BUILD_save_new_tank
/* Save the finished tank and charge the account.
 */
void   save_new_tank(void)
{
    setbtv(p3_tank_file);
    stzcpy(p3_current->tank->userid,usaptr->userid,30);
    p3_current->tank->flags=0;
    ++p3_current->account->last_tank_id;
    p3_current->tank->id=p3_current->account->last_tank_id;
    p3_current->tank->prov_row=p3_current->tank->prov_col=-1;
    p3_current->tank->zone_row=p3_current->tank->zone_col=-1;
    insbtv(p3_current->tank);
    setbtv(p3_account_file);
    getbtv(NULL,usaptr->userid,0,5);
    updbtv(p3_current->account);
}
#else
void   save_new_tank(void);
#endif
/* NE 0004:14bc, 1278 bytes. */
#ifdef CT_BUILD_create_mechanoid
/* Fit out a mechanoid from its model.
 */
void   create_mechanoid(int channel)
{
    int i, chassis;               /* Chassis */
    int chance;                   /* Chance */
    P3User  *saved;
    saved=p3_current;
    p3_current=p3_users+channel;
    p3_current->channel=channel;
    if (channel>=nterms) p3_current->letter=channel-nterms+'a';
    else p3_current->letter=channel+'A';
    p3_current->flags=0;
    p3_current->flags|=1;
    p3_current->target=0;
    p3_current->target_type=1;
    p3_current->last_attacker=-1;
    p3_current->self_destruct=0;
    for (i=0;i<10;++i) {
        p3_current->incoming[i].type=0;
        p3_current->incoming[i].source=0;
        p3_current->incoming[i].distance=0;
    }
    stzcpy(p3_current->account->userid,p3_empty,30);
    p3_current->account->cash=p3_initial_credits;
    p3_current->account->score=0L;
    p3_current->account->kills=0;
    p3_current->account->flags=0;
    p3_current->province[0]=p3_current->tank->prov_row=rand()%p3_map_size;
    p3_current->province[1]=p3_current->tank->prov_col=rand()%p3_map_size;
    p3_current->tank->zone_row=rand()%15;
    p3_current->tank->zone_col=rand()%30;
    stzcpy(p3_current->tank->userid,p3_empty,30);
    p3_current->tank->flags=0;
    p3_current->tank->heading=90;
    p3_current->tank->new_heading=90;
    p3_current->tank->kills=0;
    p3_current->tank->speed=1;
    p3_current->tank->new_speed=1;
    chance=rand()%101;
    for (i=8;i<14;++i) if (chance<=p3_chassis[i].spawn_chance) break;
    if (i>=14) i=8;
    chassis=p3_current->tank->model=i;
    setmem(p3_current->tank->name,29,0);
    strncpy(p3_current->tank->name,p3_chassis[chassis].name,29);
    strcat(p3_current->tank->name,p3_name_open);
    p3_current->tank->name[strlen(p3_current->tank->name)]=p3_current->letter;
    strcat(p3_current->tank->name,p3_name_close);
    install_hull(p3_chassis[chassis].hull);
    install_armor(p3_chassis[chassis].armor);
    install_chassis(p3_chassis[chassis].chassis);
    install_fire_control(p3_chassis[chassis].fire_control);
    for (i=0;i<10;++i)
        if (p3_chassis[chassis].weapons[i]>-1) install_weapon(p3_chassis[chassis].weapons[i],i);
    for (i=0;i<10;++i)
        if (p3_chassis[chassis].systems[i]>-1) install_system(p3_chassis[chassis].systems[i]);
    p3_current->tank->terrain_limit=9;
    p3_current=saved;
}
#else
void   create_mechanoid(int channel);
#endif
/* The original variadic helper forwards the next stack word unconditionally,
 * including when the selected message does not consume that argument. */
/* NE 0004:19ba, 31 bytes. */
#ifdef CT_BUILD_shop_message
/* Print the current outfitting message.
 */
void   shop_message(int message,int argument)
{
    if (message == -1) prfmsg(message);
    else prfmsg(message,argument);
    shop_prompt();
}
#else
void   shop_message(int message,int argument);
#endif
/* NE 0004:19d9, 110 bytes. */
#ifdef CT_BUILD_shop_prompt
/* Print the next outfitting prompt.
 */
void   shop_prompt(void)
{
    if (usrptr->substt>=0x116 && usrptr->substt<=0x121)
        prfmsg(usrptr->substt+1);
    prfmsg(INVNUM,format_number(p3_current->account->cash));
}
#else
void   shop_prompt(void);
#endif
#endif

#undef PART01_SEGMENT
#undef PART03_SEGMENT
#undef PART04_SEG
#define PART04_SEG 5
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
    typedef int AliasType_p4_map_height;

    int result;                   /* Result from zone_bearing */
    result=zone_bearing(a->prov_col*30+a->zone_col,
        (*(AliasType_p4_map_height *)&ct_world_size)*15-(a->prov_row*15+a->zone_row),
        b->prov_col*30+b->zone_col,
        (*(AliasType_p4_map_height *)&ct_world_size)*15-(b->prov_row*15+b->zone_row));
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
    typedef P4Actor  * AliasType_p4_current;

    int count=0,row,column;       /* Count */
    for(row=0;row<15;row++)
        for(column=0;column<30;column++)
            if(mask & (*(AliasType_p4_current *)&ct_current)->province->buildings[row][column]) count++;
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
    typedef int AliasType_ct_target_enabled;
    typedef int AliasType_ct_target_x;
    typedef int AliasType_ct_target_y;

    if((*(AliasType_ct_target_enabled *)&ct_spawn_enabled) && actor->tank->prov_row==(*(AliasType_ct_target_x *)&ct_spawn_x) &&
       actor->tank->prov_col==(*(AliasType_ct_target_y *)&ct_spawn_y)) return 1;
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
    typedef int AliasType_p4_armor_absorption;
    typedef int AliasType_p4_shield_absorption;

    if(actor->channel>nterms && attacker>=0 && attacker<nterms) {
        actor->target=attacker;
        actor->target_type=2;
    }
    if(actor->tank->systems[0].flags&2) {
        if(damage<=(*(AliasType_p4_shield_absorption *)&ct_shield_absorption)) { prfmsg(SCRSOME); send_to_channel(actor->channel); return; }
        prfmsg(SHIALL);
        send_to_channel(actor->channel);
        damage-=(*(AliasType_p4_shield_absorption *)&ct_shield_absorption);
    }
    if(actor->tank->systems[1].flags&2) {
        if(damage<=(*(AliasType_p4_armor_absorption *)&ct_screen_absorption)) { prfmsg(HESIMUN); send_to_channel(actor->channel); return; }
        prfmsg(SCRALL);
        send_to_channel(actor->channel);
        damage-=(*(AliasType_p4_armor_absorption *)&ct_screen_absorption);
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
    typedef P4Drive AliasType_p4_drives;
    typedef P4Engine AliasType_p4_engines;
    typedef P4System AliasType_p4_systems;
    typedef P4Weapon AliasType_p4_weapons;

    int slot;                     /* Result from rand */
    int roll=rand()%101;          /* Roll */
    if(roll<30) {
        slot=rand()%10;
        if(actor->tank->weapons[slot].flags&1) {
            actor->tank->weapons[slot].damage+=damage;
            if(actor->tank->weapons[slot].damage>30) {
                actor->tank->weapons[slot].flags=4;
                prfmsg(ADDNOPE,((AliasType_p4_weapons *)&ct_weapons)[actor->tank->weapons[slot].type].name);
            } else {
                prfmsg(DCRDEST,((AliasType_p4_weapons *)&ct_weapons)[actor->tank->weapons[slot].type].name);
                actor->tank->weapons[slot].flags &= ~2;
            }
        } else prfmsg(DCRDAMG);
    } else if(roll<60) {
        slot=rand()%10;
        if(actor->tank->systems[slot].flags&1) {
            actor->tank->systems[slot].damage+=damage;
            if(actor->tank->systems[slot].damage>30) {
                actor->tank->systems[slot].flags=4;
                prfmsg(ADDNOPE,((AliasType_p4_systems *)&ct_cloak)[actor->tank->systems[slot].type].name);
            } else {
                prfmsg(DCRDEST,((AliasType_p4_systems *)&ct_cloak)[actor->tank->systems[slot].type].name);
                actor->tank->systems[slot].flags &= ~2;
            }
        } else prfmsg(DCRDAMG);
    } else if(roll<80) {
        prfmsg(DCRDEST,((AliasType_p4_engines *)&armors)[actor->tank->chassis].name);
        actor->tank->chassis_damage=damage;
        actor->tank->speed=0;
        actor->tank->new_speed=0;
        actor->tank->heading=actor->tank->new_heading;
    } else if(roll<90) {
        prfmsg(DCRDEST,((AliasType_p4_drives *)&ct_skills)[actor->tank->fire_control].name);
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
    typedef P4Actor  * AliasType_p4_actors;
    typedef FILE  * AliasType_p4_log;
    typedef P4Model AliasType_p4_models;
    typedef int AliasType_p4_npcs;
    typedef char AliasType_p4_province_buffer;
    typedef void  * AliasType_p4_tank_db;

    P4Actor  *attacker;           /* Attacker */
    volatile int victim;          /* Victim */
    long cash,points;             /* Money carried, Points */
    register int killer;          /* Killer */
    victim=actor->channel;
    killer=actor->last_attacker;
    if(killer>=0 && killer<=nterms+(*(AliasType_p4_npcs *)&ct_extra_sessions) && ((*(AliasType_p4_actors *)&ct_sessions)[killer].flags&1)) {
        attacker=&(*(AliasType_p4_actors *)&ct_sessions)[killer];
        attacker->tank->kills++;
        attacker->account->kills++;
        if(nterms<=victim) points=((AliasType_p4_models *)&ct_tank_types)[actor->tank->model].kill_score;
        else points=((AliasType_p4_models *)&ct_tank_types)[actor->tank->model].kill_score+actor->account->score*0.05;
        attacker->account->score+=points;
        attacker->account->combat_score+=points;
        if(nterms<=victim) cash=rand()%((AliasType_p4_models *)&ct_tank_types)[actor->tank->model].price+((AliasType_p4_models *)&ct_tank_types)[actor->tank->model].price/2L+1L;
        else {
            cash=actor->account->cash*0.01;
            actor->account->cash-=cash;
            if(actor->account->cash<0) actor->account->cash=0;
        }
        attacker->account->cash+=cash;
        if(nterms>victim && nterms>killer)
            fprintf((*(AliasType_p4_log *)&ct_log),p4_combat_line,attacker->tank,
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
                sprintf(((AliasType_p4_province_buffer *)&event_text),p4_province_format,actor->province->row,actor->province->col);
            else sprintf(((AliasType_p4_province_buffer *)&event_text),p4_string_format,actor->province->name);
            if(actor->province->buildings[actor->tank->zone_row][actor->tank->zone_col]&1)
                fprintf((*(AliasType_p4_log *)&ct_log),p4_guard_line,((AliasType_p4_province_buffer *)&event_text),
                    actor->account->nation[0]==0?actor->account->userid:actor->account->nation);
            else fprintf((*(AliasType_p4_log *)&ct_log),p4_army_line,((AliasType_p4_province_buffer *)&event_text),
                    actor->account->nation[0]==0?actor->account->userid:actor->account->nation);
            prfmsg(SALVAGE,(char *)actor->tank+32); send_to_all();
        } else {
            prfmsg(SALVAGE,(char *)actor->tank+32); send_to_all();
        }
    }
    if(actor->channel>=nterms) create_mechanoid(actor->channel);
    else {
        setbtv((*(AliasType_p4_tank_db *)&ct_tanks));
        if(obtbtv(NULL,actor->tank,1,5)) delbtv();
        (*(AliasType_p4_actors *)&ct_sessions)[victim].flags &= ~1;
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
    typedef P4Actor  * AliasType_p4_current;
    typedef void  * AliasType_p4_province_db;

    int found;                    /* Result from obtbtv */
    setbtv((*(AliasType_p4_province_db *)&ct_maps));
    p4_key[0]=x;
    p4_key[1]=y;
    found=obtbtv((*(AliasType_p4_current *)&ct_current)->province,p4_key,0,5);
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
    int i;
    setmbk(p4_messages);
    p4_current=p4_actors;
    for(usrnum=0;usrnum<nterms+p4_npcs;p4_current++,usrnum++) {
        if(p4_current->flags&1) {
            if(p4_current->tank->heading!=p4_current->tank->new_heading) turn_tank();
            if(p4_current->tank->speed!=p4_current->tank->new_speed) change_speed();
            for(i=0;i<p4_current->tank->speed;i++) move_tank();
            clrprf();
        }
    }
    rtkick(10,movement_tick);
}
#else
void   movement_tick(void);
#endif
/* 0006:01e0 */
#ifdef CT_BUILD_move_tank
/* Move tank.
 */
void   move_tank(void)
{
    int row,column,x,y,changed,terrain; /* Vertical map coordinate, Column, Changed, Terrain */
    row=p4_current->tank->zone_row;
    column=p4_current->tank->zone_col;
    x=p4_current->tank->prov_row;
    y=p4_current->tank->prov_col;
    switch(p4_current->tank->heading) {
    case 0:row--;break;
    case 45:row--;column++;break;
    case 90:column++;break;
    case 135:column++;row++;break;
    case 180:row++;break;
    case 225:row++;column--;break;
    case 270:column--;break;
    case 315:column--;row--;break;
    default:p4_current->tank->heading=0;break;
    }
    if(row<0) { row=14; if(--x<0) x=p4_map_height-1; }
    if(row>=15) { row=0; if(++x>=p4_map_height) x=0; }
    if(column<0) { column=29; if(--y<0) y=p4_map_height-1; }
    if(column>=30) { column=0; if(++y>=p4_map_height) y=0; }
    if(p4_current->tank->prov_col!=y || p4_current->tank->prov_row!=x) {
        changed=1;
        load_province(x,y);
    }
    terrain=p4_current->province->terrain[row][column];
    if(p4_current->tank->terrain_limit<terrain) {
        prfmsg(MAPERROR,p4_terrains[terrain].name);
        p4_current->tank->speed=0;
        p4_current->tank->new_speed=0;
        /* The original only sets changed on a map crossing. */
        if(changed) load_province(p4_current->tank->prov_row,p4_current->tank->prov_col);
        send_to_channel(usrnum);
    } else {
        if(p4_current->tank->prov_col!=y || p4_current->tank->prov_row!=x) {
            prfmsg(ENTPROVO,x,y);
            p4_current->flags &= ~32;
            p4_current->flags &= ~16;
            if(p4_current->target_type==4) p4_current->target_type=1;
            if(p4_current->target_type==5) p4_current->target_type=1;
            send_to_channel(usrnum);
            clrprf();
            prfmsg(BANKRNG,(char  *)p4_current->tank+32);
            send_to_others_in_province(x,y);
        }
        p4_current->tank->zone_row=row;
        p4_current->tank->zone_col=column;
        p4_current->tank->prov_row=x;
        p4_current->tank->prov_col=y;
    }
}
#else
void   move_tank(void);
#endif
/* 0006:056b */
#ifdef CT_BUILD_weapons_tick
/* Weapons tick.
 */
void   weapons_tick(void)
{
    setmbk(p4_messages);
    p4_current=p4_actors;
    for(usrnum=0;usrnum<nterms+p4_npcs;p4_current++,usrnum++) {
        if(p4_current->flags&1) {
            reload_weapons();
            advance_outgoing();
            advance_incoming();
            if(p4_current->combat_timer>0) p4_current->combat_timer--;
            clrprf();
        }
    }
    rtkick(7,weapons_tick);
}
#else
void   weapons_tick(void);
#endif
/* 0006:063f */
#ifdef CT_BUILD_reload_weapons
/* Reload weapons.
 */
void   reload_weapons(void)
{
    int i;
    for(i=0;i<10;i++) {
        if((p4_current->tank->weapons[i].flags&1) &&
           p4_current->tank->weapons[i].load_timer>0 &&
           --p4_current->tank->weapons[i].load_timer==0) {
            prfmsg(MISFIRE,p4_weapons[p4_current->tank->weapons[i].type].name,i+1);
            send_to_channel(usrnum);
        }
        clrprf();
    }
}
#else
void   reload_weapons(void);
#endif
/* 0006:0125 */
#ifdef CT_BUILD_turn_tank
/* Turn tank.
 */
void   turn_tank(void)
{
    p4_current->tank->heading=p4_current->tank->new_heading;
    prfmsg(NOTTHERE,heading_name(p4_current->tank->heading));
    send_to_channel(usrnum);
}
#else
void   turn_tank(void);
#endif
/* 0006:0188 */
#ifdef CT_BUILD_change_speed
/* Change speed.
 */
void   change_speed(void)
{
    if(p4_current->tank->new_speed>p4_current->tank->speed)
        p4_current->tank->speed++;
    else p4_current->tank->speed--;
}
#else
void   change_speed(void);
#endif
/* 0006:06ed */
#ifdef CT_BUILD_advance_incoming
/* Advance incoming.
 */
void   advance_incoming(void)
{
    int type,slot,total;          /* Type, Slot, Total */
    for(slot=0;slot<10;slot++) {
        type=p4_current->incoming[slot].type;
        if(type>0) {
            if(type>=p4_weapon_count || usrnum<0 || usrnum>=nterms+p4_npcs ||
               p4_current->incoming[slot].target<0 || p4_current->incoming[slot].target>=nterms+p4_npcs) {
                prf(p4_direct_error);
                prf(p4_dispatch_error,type,usrnum);
                send_to_all();
                return;
            }
            p4_current->incoming[slot].countdown-=p4_weapons[type].speed;
            if(p4_current->incoming[slot].countdown<=0) {
                if((p4_current->tank->systems[2].flags&2) && rand()%101<p4_deflection) {
                    prfmsg(AMSGOTIT,p4_weapons[type].name);
                    send_to_channel(usrnum);
                    prfmsg(AMSEMPTY,p4_weapons[type].name);
                    send_to_channel(p4_current->incoming[slot].target);
                } else {
                    p4_weapons[type].impact(type,p4_current->incoming[slot].target,
                        p4_current->tank->prov_row,p4_current->tank->prov_col,
                        p4_current->tank->zone_row,p4_current->tank->zone_col);
                }
                clrprf();
                p4_current->incoming[slot].type=0;
            } else {
                prfmsg(MISLCLS,p4_weapons[type].name,p4_current->incoming[slot].countdown);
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
    int slot,type;                /* Slot, Type */
    for(slot=0;slot<10;slot++) {
        type=p4_current->outgoing[slot].type;
        if(type>0) {
            if(type>=p4_weapon_count || usrnum<0 || usrnum>=nterms+p4_npcs ||
               p4_current->outgoing[slot].prov_row<0 || p4_current->outgoing[slot].prov_col<0 ||
               p4_current->outgoing[slot].zone_row<0 || p4_current->outgoing[slot].zone_col<0) {
                prf(p4_area_error);
                prf(p4_dispatch_error,type,usrnum);
                send_to_all();
                return;
            }
            p4_current->outgoing[slot].countdown-=p4_weapons[type].speed;
            if(p4_current->outgoing[slot].countdown<=0) {
                p4_weapons[type].impact(type,usrnum,
                    p4_current->outgoing[slot].prov_row,p4_current->outgoing[slot].prov_col,
                    p4_current->outgoing[slot].zone_row,p4_current->outgoing[slot].zone_col);
                clrprf();
                p4_current->outgoing[slot].type=0;
            } else if(p4_current->outgoing[slot].countdown<=5) {
                prfmsg(MISLIMP1,p4_weapons[type].name);
                send_to_others_in_province(p4_current->outgoing[slot].prov_row,p4_current->outgoing[slot].prov_col);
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
    setmbk(p4_messages);
    p4_current=p4_actors;
    for(usrnum=0;usrnum<nterms+p4_npcs;p4_current++,usrnum++) {
        if(p4_current->flags&1) {
            repair_tank();
            if(p4_current->tank->systems[2].flags&1) run_antimissile();
            if(p4_current->tank->systems[4].flags&1) run_hologram();
            if(p4_current->self_destruct>0) count_down_self_destruct();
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
    int rate,i;                   /* Rate */
    int equipment_type;           /* Equipment type */
    if(p4_current->tank->flags&1) rate=10;
    else rate=2;
    for(i=0;i<10;i++) {
        if((p4_current->tank->systems[i].flags&1) && p4_current->tank->systems[i].damage>0) {
            p4_current->tank->systems[i].damage-=rate;
            if(p4_current->tank->systems[i].damage<=0) {
                p4_current->tank->systems[i].damage=0;
                prfmsg(DCRMINOR,p4_systems[p4_current->tank->systems[i].type].name);
                send_to_channel(usrnum);
            }
        }
    }
    for(i=0;i<10;i++) {
        if((p4_current->tank->weapons[i].flags&1) && p4_current->tank->weapons[i].damage>0) {
            p4_current->tank->weapons[i].damage-=rate;
            if(p4_current->tank->weapons[i].damage<=0) {
                p4_current->tank->weapons[i].damage=0;
                prfmsg(DCRMINOR,p4_weapons[p4_current->tank->weapons[i].type].name);
                send_to_channel(usrnum);
            }
        }
    }
    if(p4_current->tank->chassis_damage>0) {
        p4_current->tank->chassis_damage-=rate;
        if(p4_current->tank->chassis_damage<=0) {
            p4_current->tank->chassis_damage=0;
            prfmsg(DCRMINOR,p4_engines[p4_current->tank->chassis].name);
            send_to_channel(usrnum);
        }
    }
    if(p4_current->tank->fire_control_damage>0) {
        p4_current->tank->fire_control_damage-=rate;
        if(p4_current->tank->fire_control_damage<=0) {
            p4_current->tank->fire_control_damage=0;
            prfmsg(DCRMINOR,p4_drives[p4_current->tank->fire_control].name);
            send_to_channel(usrnum);
        }
    }
    if((p4_current->tank->flags&1) && p4_current->tank->damage>0) {
        p4_current->tank->damage-=rate;
        if(p4_current->tank->damage<=0) {
            p4_current->tank->damage=0;
            prfmsg(DCRMINOR,p4_armor_name);
            send_to_channel(usrnum);
        }
    }
    if(p4_current->tank->flags&1) {
        for(i=0;i<10;i++) {
            if(p4_current->tank->weapons[i].flags&1) {
                equipment_type=p4_current->tank->weapons[i].type;
                if(p4_current->tank->weapons[i].ammo<p4_weapons[equipment_type].max_ammo) {
                    p4_current->tank->weapons[i].ammo+=5;
                    if(p4_current->tank->weapons[i].ammo>=p4_weapons[equipment_type].max_ammo) {
                        p4_current->tank->weapons[i].ammo=p4_weapons[equipment_type].max_ammo;
                        if(p4_weapons[equipment_type].flags&2)
                        prfmsg(REPLOADA,p4_weapons[equipment_type].name);
                        else prfmsg(LOADNOTN,p4_weapons[equipment_type].name);
                    }
                }
            }
        }
        for(i=0;i<10;i++) {
            if(p4_current->tank->systems[i].flags&1) {
                equipment_type=p4_current->tank->systems[i].type;
                if(p4_current->tank->systems[i].reload_time < p4_systems[equipment_type].timer ||
                p4_current->tank->systems[i].load_timer < p4_systems[equipment_type].counter) {
                    p4_current->tank->systems[i].reload_time=p4_systems[equipment_type].timer;
                    p4_current->tank->systems[i].load_timer=p4_systems[equipment_type].counter;
                    p4_current->tank->systems[i].flags &= ~4;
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
    if((p4_current->tank->systems[2].flags&2) &&
       --p4_current->tank->systems[2].load_timer<=0) {
        prfmsg(AMSCRITL);
        send_to_channel(usrnum);
        p4_current->tank->systems[2].flags &= ~2;
        p4_current->tank->systems[2].load_timer=0;
    }
    if(p4_current->tank->systems[2].flags&2) {
        if(++p4_current->tank->systems[2].ammo>=30) {
            prfmsg(AMS2HOT);
            send_to_channel(usrnum);
            p4_current->tank->systems[2].flags &= ~2;
            p4_current->tank->systems[2].ammo+=10;
        } else if(p4_current->tank->systems[2].ammo==28) {
            prfmsg(AMSOVHET);
            send_to_channel(usrnum);
        }
    } else if(p4_current->tank->systems[2].ammo>0)
        p4_current->tank->systems[2].ammo--;
}
#else
void   run_antimissile(void);
#endif
#endif

#undef PART01_SEGMENT
#undef PART03_SEGMENT
#undef PART04_SEG
