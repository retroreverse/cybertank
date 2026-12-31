#include <stddef.h>
#include "gcomm.h"
#include "majorbbs.h"
#include "cybtank.h"
/* Recovered from INFCT.DLL, NE segments 4 and 5.
 * Names describe inferred behavior; unknown fields remain explicit.
 * See build/part03/README.md for the isolated compiler and placement context.
 */
/* SDK grouped declarations attach far storage only to the first declarator.
 * Preserve the observed imported-selector ABI with local declarations. */

extern Terrain far terrain_types[7];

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
#include <string.h>
#include <stdlib.h>
#include <ctype.h>
#include <math.h>
#include "../INFCTMSG.H"

extern char far *far margv[];

extern struct user far *far usrptr;

extern struct user far *far user;

extern struct user far *far othusp;

extern struct usracc far *far usaptr;

extern struct usracc far *far othuap;

extern int far othusn;

extern unsigned char far _ctype[];

extern Session far *far current_session;

extern Session far *far sessions;

extern Session far *far other_session;

extern int far mechanoid_count;

extern int far map_size;

extern long far starting_cash;

extern struct btvblk far *far tank_db;

extern struct btvblk far *far account_db;

extern FireControlType fire_control_types[5];

extern SystemType system_types[5];

extern TankModel tank_models[14];

extern char system_error[];
extern char system_installed_format[];
extern char fire_control_error[];

extern char mechanoid_userid[];
extern char letter_open[];
extern char letter_close[];

extern char question_mark[];
extern char help_word[];

extern char number_texts[4][15];

extern int number_text_index;

#define SESSION_AT(offset) ((Session far *)((char far *)sessions + (offset)))

#ifndef PART03_SEGMENT
#define PART03_SEGMENT 5
#endif
/* Earlier definitions in the same original CODE segment make these backward
 * far calls compile as PUSH CS / CALL rel16. The isolated build supplies the
 * recovered read-only context; none of its functions belongs to this shard. */
#if PART03_SEGMENT == 4 && defined(PART03_CONTEXT)

#endif
/* The recovered instruction streams retain global common subexpressions. */
#pragma option -Og
#if PART03_SEGMENT == 5
/* Case-insensitive prefix comparison. */
/* NE 0005:0000, 52 bytes. */
int far _loadds has_prefix(char far *prefix, char far *text)
{
    return !strnicmp(prefix, text, strlen(prefix));
}
/* NE 0005:0034, 65 bytes. */
void far _loadds send_to_all(void)
{
    int i;
    for (i=0; i<nterms; ++i)
        if (sessions[i].flags & 1) outprf(i);
    clrprf();
}
/* NE 0005:0075, 77 bytes. */
void far _loadds send_to_others(void)
{
    int i;
    for (i=0; i<nterms; ++i)
        if (i!=usrnum && (sessions[i].flags & 1)) outprf(i);
    clrprf();
}
/* NE 0005:00c2, 69 bytes. */
void far _loadds send_to_channel(int channel)
{
    if (channel>=0 && channel<nterms && (sessions[channel].flags&1))
        outprf(channel);
    clrprf();
}
/* NE 0005:0107, 114 bytes. */
void far _loadds send_to_user(char far *name)
{
    int i;
    for (i=0; i<nterms; ++i) {
        if ((sessions[i].flags&1) && sameas(sessions[i].account->userid,name))
            outprf(i);
    }
    clrprf();
}
/* NE 0005:0179, 149 bytes. */
void far _loadds send_to_province(int x, int y)
{
    int i;
    Session far *user;
    for (i=0,user=sessions; i<nterms; ++i,++user) {
        if ((sessions[i].flags&1) && sessions[i].tank->prov_row==x && sessions[i].tank->prov_col==y)
            outprf(i);
    }
    clrprf();
}
/* NE 0005:020e, 161 bytes. */
void far _loadds send_to_others_in_province(int x, int y)
{
    int i;
    Session far *user;
    for (i=0,user=sessions; i<nterms; ++i,++user) {
        if (i!=usrnum && (sessions[i].flags&1) && sessions[i].tank->prov_row==x && sessions[i].tank->prov_col==y)
            outprf(i);
    }
    clrprf();
}
/* NE 0005:02af, 370 bytes. */
int far _loadds find_online_user(char far *name)
{
    int count=0, found;
    for (othusn=0,othusp=user; othusn<nterms; ++othusn,++othusp) {
        othuap=uacoff(othusn);
        if (othusp->class>=4 && othusn!=usrnum && (sessions[othusn].flags&1) && sameto(name,othuap->userid)) {
            found=othusn;
            ++count;
            if (sameas(name,othuap->userid)) break;
        }
    }
    if (count==1) {
        othusn=found;
        othusp=user+found;
        othuap=uacoff(othusn);
    }
    return count;
}
/* NE 0005:0421, 231 bytes. */
char far * far _loadds format_number(long value)
{
    char far *text, far *src, far *dst;
    int length, groups, i;
    number_text_index=(number_text_index+1)&3;
    text=l2as(value);
    src=text;
    dst=number_texts[number_text_index];
    length=strlen(text);
    if (*text=='-') { *dst++=*src++; --length; }
    groups=(length-1)/3;
    length=(length+2)%3+1;
    while (length--) *dst++=*src++;
    while (groups--) {
        *dst++=',';
        for (i=0;i<3;++i) *dst++=*src++;
    }
    *dst=0;
    return number_texts[number_text_index];
}
#pragma option -O1
#pragma option -Z-
/* NE 0005:0508, 191 bytes. */
int far _loadds find_session_by_letter(char far *letter)
{
    register int i;
    volatile int offset;
    for (i=0;i<nterms+mechanoid_count;++i) {
        if ((SESSION_AT(offset=i*sizeof(Session))->flags&1) && SESSION_AT(offset)->letter==*letter) {
            othusn=i;
            other_session=sessions+i;
            return othusn;
        }
    }
    other_session=0;
    return othusn=-1;
}
#pragma option -Og
/* NE 0005:05c7, 103 bytes. */
int far _loadds count_hunters(int team)
{
    int count=0, i;
    for (i=nterms;i<nterms+mechanoid_count;++i) {
        if (sessions[i].target_type==2 && sessions[i].target==team) ++count;
    }
    return count;
}
/* NE 0005:062e, 122 bytes. */
int far _loadds tank_distance(Tank far *a, Tank far *b)
{
    int result;
    result=zone_distance(a->prov_col*30+a->zone_col,map_size*15-(a->prov_row*15+a->zone_row),
                      b->prov_col*30+b->zone_col,map_size*15-(b->prov_row*15+b->zone_row));
    return result;
}
/* NE 0005:06a8, 134 bytes. */
int far _loadds zone_distance(int x1,int y1,int x2,int y2)
{
    return sqrt(pow(x2-x1,2.0)+pow(y2-y1,2.0));
}
#else
/* NE 0004:1031, 133 bytes. */
int far _loadds can_buy_system(int weapon)
{
    if (weapon>=5 || weapon<0) { prfmsg(INVNUM,5); return 0; }
    if (system_types[weapon].price>current_session->account->cash) {
        prfmsg(NOTENUF); return 0;
    }
    if (current_session->tank->systems[weapon].flags&1) { prfmsg(DEFALRDY); return 0; }
    return 1;
}
/* NE 0004:10b6, 193 bytes. */
void far _loadds install_system(int weapon)
{
    if (weapon>=5) catastro(system_error,weapon);
    current_session->tank->systems[weapon].flags=1;
    current_session->tank->systems[weapon].type=weapon;
    current_session->tank->systems[weapon].timer=system_types[weapon].timer;
    current_session->tank->systems[weapon].counter=system_types[weapon].counter;
    current_session->tank->systems[weapon].damage=0;
    prf(system_installed_format,system_types[weapon].name);
}
/* NE 0004:1177, 240 bytes. */
void far _loadds shop_fire_control(void)
{
    int armor;
    if (sameas(margv[0],help_word) || sameas(margv[0],question_mark))
        shop_message(379);
    else if (isalpha((unsigned char)*margv[0])) shop_message(269,5);
    else {
        armor=atol(margv[0])-1;
        if (can_buy_fire_control(armor)) {
            current_session->account->cash-=fire_control_types[armor].price;
            install_fire_control(armor);
            prfmsg(usrptr->substt=290);
        } else shop_prompt();
    }
}
/* NE 0004:1267, 97 bytes. */
int far _loadds can_buy_fire_control(int armor)
{
    if (armor>=5 || armor<0) {prfmsg(INVNUM,5);return 0;}
    if (fire_control_types[armor].price>current_session->account->cash) {
        prfmsg(NOTENUF);return 0;
    }
    return 1;
}
/* NE 0004:12c8, 54 bytes. */
void far _loadds install_fire_control(int armor)
{
    if (armor>=5) catastro(fire_control_error,armor);
    current_session->tank->fire_control=armor;
}
/* NE 0004:12fe, 100 bytes. */
void far _loadds shop_tank_name(void)
{
    rstrin();
    strncpy(current_session->tank->name,margv[0],29);
    save_new_tank();
    prfmsg(THANKYOU);
    usrptr->substt=1;
    prfmsg(SHRTMENU);
}
/* NE 0004:1362, 346 bytes. */
void far _loadds save_new_tank(void)
{
    setbtv(tank_db);
    stzcpy(current_session->tank->userid,usaptr->userid,30);
    current_session->tank->flags=0;
    ++current_session->account->last_tank_id;
    current_session->tank->id=current_session->account->last_tank_id;
    current_session->tank->prov_row=current_session->tank->prov_col=-1;
    current_session->tank->zone_row=current_session->tank->zone_col=-1;
    insbtv(current_session->tank);
    setbtv(account_db);
    getbtv(NULL,usaptr->userid,0,5);
    updbtv(current_session->account);
}
/* NE 0004:14bc, 1278 bytes. */
void far _loadds create_mechanoid(int channel)
{
    int i, chassis;
    int chance;
    Session far *saved;
    saved=current_session;
    current_session=sessions+channel;
    current_session->channel=channel;
    if (channel>=nterms) current_session->letter=channel-nterms+'a';
    else current_session->letter=channel+'A';
    current_session->flags=0;
    current_session->flags|=1;
    current_session->target=0;
    current_session->target_type=1;
    current_session->last_attacker=-1;
    current_session->self_destruct=0;
    for (i=0;i<10;++i) {
        current_session->incoming[i].weapon=0;
        current_session->incoming[i].attacker=0;
        current_session->incoming[i].distance=0;
    }
    stzcpy(current_session->account->userid,mechanoid_userid,30);
    current_session->account->cash=starting_cash;
    current_session->account->score=0L;
    current_session->account->kills=0;
    current_session->account->flags=0;
    current_session->province->row=current_session->tank->prov_row=rand()%map_size;
    current_session->province->col=current_session->tank->prov_col=rand()%map_size;
    current_session->tank->zone_row=rand()%15;
    current_session->tank->zone_col=rand()%30;
    stzcpy(current_session->tank->userid,mechanoid_userid,30);
    current_session->tank->flags=0;
    current_session->tank->heading=90;
    current_session->tank->new_heading=90;
    current_session->tank->kills=0;
    current_session->tank->speed=1;
    current_session->tank->new_speed=1;
    chance=rand()%101;
    for (i=8;i<14;++i) if (chance<=tank_models[i].spawn_chance) break;
    if (i>=14) i=8;
    chassis=current_session->tank->model=i;
    setmem(current_session->tank->name,29,0);
    strncpy(current_session->tank->name,tank_models[chassis].name,29);
    strcat(current_session->tank->name,letter_open);
    current_session->tank->name[strlen(current_session->tank->name)]=current_session->letter;
    strcat(current_session->tank->name,letter_close);
    install_hull(tank_models[chassis].hull);
    install_armor(tank_models[chassis].armor);
    install_chassis(tank_models[chassis].chassis);
    install_fire_control(tank_models[chassis].fire_control);
    for (i=0;i<10;++i)
        if (tank_models[chassis].weapons[i]>-1) install_weapon(tank_models[chassis].weapons[i],i);
    for (i=0;i<10;++i)
        if (tank_models[chassis].systems[i]>-1) install_system(tank_models[chassis].systems[i]);
    current_session->tank->terrain_limit=9;
    current_session=saved;
}
/* The original variadic helper forwards the next stack word unconditionally,
 * including when the selected message does not consume that argument. */
/* NE 0004:19ba, 31 bytes. */
void far _loadds shop_message(int message,...)
{
    prfmsg(message,*(int *)((char *)&message+2));
    shop_prompt();
}
/* NE 0004:19d9, 110 bytes. */
void far _loadds shop_prompt(void)
{
    if (usrptr->substt>=0x115 && usrptr->substt<=0x120)
        prfmsg(usrptr->substt+1);
    prfmsg(CUSTPMT,format_number(current_session->account->cash));
}
#endif
