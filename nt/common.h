/* common.h - Shared Cybertank types and host interfaces for the NT port. */

#ifndef CYBERTANK_NT_COMMON_H
#define CYBERTANK_NT_COMMON_H
#include <stddef.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>
#include <stdarg.h>
/* Only observed host ABI fields are modeled. */
#pragma pack(push,4)
struct user { long /* +0x00 */ flags; char /* +0x04 */ host_timing[0xc]; int /* +0x10 */ class; char /* +0x14 */ host_keys[8]; int /* +0x1C */ substt; char /* +0x20 */ host_session_state[0x2c]; short /* +0x4C */ crdrat; };
struct usracc { char /* +0x00 */ userid[30]; };
struct module { char /* +0x00 */ descrp[25]; };
struct btvblk { char /* +0x00 */ opaque; };
typedef struct { char /* +0x00 */ session_header[4]; unsigned /* +0x04 */ flags; char /* +0x08 */ session_state[0x1a4-8]; } CtUser;
typedef struct { char /* +0x00 */ province_header[0x40]; unsigned char /* +0x40 */ terrain[450]; } CtMap;
typedef struct { char /* +0x00 */ tank_header[0x58]; short /* +0x58 */ prov_row, /* +0x5A */ prov_col, /* +0x5C */ zone_row, /* +0x5E */ zone_col; } CtPosition;
typedef struct { char /* +0x00 */ session_state[0x19c]; CtMap * /* +0x19C */ province; CtPosition * /* +0x1A0 */ tank; } CtActor;
typedef struct { unsigned char /* +0x00 */ symbol; char * /* +0x04 */ name; int /* +0x08 */ cover; char /* +0x0C */ color_pointer_bytes[4]; } CtTerrain;
#pragma pack(pop)
extern CtUser *ct_users;          /* Per-channel session table */
extern __declspec(dllimport) int nterms, usrnum; /* Number of terminal slots, Current BBS channel number */
extern __declspec(dllimport) int margc; /* Number of parsed command arguments */
extern __declspec(dllimport) char *margv[]; /* Command arguments supplied by the host */
extern __declspec(dllimport) struct user *usrptr; /* Current channel's session record */
extern __declspec(dllimport) struct usracc *usaptr; /* Current caller's account record */
extern __declspec(dllimport) char _ctype[]; /* Ctype */
void prfmsg(int,...);
void prf(const char *,...);
void outprf(int);
void clrprf(void);
void catastro(const char *,...);
short sameas(const char *,const char *);
short sameto(const char *,const char *);
char *l2as(long);
char *stzcpy(char *,const char *,unsigned);
char *gmdnam(char *);
void *alcmem(unsigned);
void rstrin(void);
void setbtv(void *);
short obtbtv(void *,const void *,int,int);
short getbtv(void *,const void *,int,int);

short qrybtv(void *,int,int);

void updbtv(void *);
void insbtv(void *);
void delbtv(void);
void clsbtv(void *);
void *opnbtv(char *,int);
int register_module(struct module *);
void *opnmsg(char *);
void clsmsg(void *);
void setmbk(void *);
short ynopt(int);
int numopt(int,int,int);
long lngopt(int,long,long);
char *stgopt(int);
short hasmkey(long);
void rtkick(int,void (*)(void));
void shocst(const char *,const char *);
unsigned short cofdat(unsigned short);
int today(void);
int ncedat(int);
int btuoba(int);
void btuinj(int,int);
void btupmt(int,int);
void dfsthn(void);
struct usracc *uacoff(int);
struct user *usroff(int);
short dfaAcqLock(void *,const void *,int,int,int);
short dfaGetLock(void *,const void *,int,int,int);
short dfaGetAbsLock(void *,long,int,int);
void *dfaOpen(char *,int,int);
#define obtbtv(a,b,c,d) dfaAcqLock((a),(b),(c),(d),0)
#define getbtv(a,b,c,d) dfaGetLock((a),(b),(c),(d),0)
#define gabbtv(a,b,c) dfaGetAbsLock((a),(b),(c),0)
#define opnbtv(a,b) dfaOpen((a),(b),0)
int toupper(int);
int tolower(int);
long absbtv(void);

short qnpbtv(int);
void invbtv(void *,int);
void upvbtv(void *,int);
extern CtTerrain ct_terrain[];    /* Terrain */
extern int ct_target_enabled,ct_target_x,ct_target_y; /* Target enabled, Target x, Target y */
int terrain_cover(CtActor *);
int in_neutral_zone(CtActor *);
void send_to_all(void);
void send_to_others(void);
#define setmem(p,n,v) memset((p),(v),(n))
#define isalpha(c) (_ctype[(unsigned char)(c)+1]&0x0c)
#define isdigit(c) (_ctype[(unsigned char)(c)+1]&0x02)
typedef char ct_int32[sizeof(int)==4?1:-1];
typedef char ct_pointer32[sizeof(void *)==4?1:-1];
#endif
