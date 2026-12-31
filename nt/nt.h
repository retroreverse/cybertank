/* Recovered flat Win32 ABI. Disk records retain their measured short fields. */
#ifndef CT_NT_H
#define CT_NT_H
#include <stddef.h>
typedef unsigned long size_t_ct;
extern unsigned strlen(const char *);
extern char *l2as(long);
extern short sameto(const char *, const char *);
extern short sameas(const char *, const char *);
extern void outprf(int);
extern void clrprf(void);
extern void prfmsg(int, ...);
extern double sqrt(double);
extern double pow(double,double);
#pragma pack(push,1)
typedef struct { char /* +0x00 */ tank_header[0x58]; short /* +0x58 */ prov_row, /* +0x5A */ prov_col, /* +0x5C */ zone_row, /* +0x5E */ zone_col; } NtTank;
typedef struct { char /* +0x00 */ userid[30]; } NtAccount;
typedef struct { short /* +0x00 */ channel; /* Channel */ char /* +0x02 */ letter, /* +0x03 */ alignment_byte; /* Letter, Alignment byte */ unsigned /* +0x04 */ flags; /* Flags */
    char /* +0x08 */ session_state[0x198-8]; /* Session state */ NtAccount * /* +0x198 */ account; /* Current player account */ void * /* +0x19C */ province; /* Current map province */ NtTank * /* +0x1A0 */ tank; /* Active tank record */
} NtUser;
typedef struct { char /* +0x00 */ host_state[0x10]; int /* +0x10 */ class_id; } NtHostUser;
#pragma pack(pop)
extern NtUser *ct_users;          /* Per-channel session table */
extern NtUser *ct_other;          /* Other */
extern int ct_bots;               /* Bots */
extern int ct_buffer_index;       /* Buffer index */
extern char ct_buffers[4][15];    /* Buffers */
extern __declspec(dllimport) int nterms; /* Number of terminal slots */
extern __declspec(dllimport) int usrnum; /* Current BBS channel number */
extern __declspec(dllimport) int othusn; /* Other user's channel number */
extern __declspec(dllimport) NtHostUser *othusp; /* Other channel session pointer */
extern __declspec(dllimport) NtAccount *othuap; /* Other player account pointer */
extern NtHostUser *usroff(int);
extern NtAccount *uacoff(int);
typedef char ct_int32[sizeof(int)==4?1:-1];
typedef char ct_user_size[sizeof(NtUser)==0x1a4?1:-1];
typedef char ct_user_tank[offsetof(NtUser,tank)==0x1a0?1:-1];
#endif
