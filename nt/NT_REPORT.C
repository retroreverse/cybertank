/* NT-only local message record, recovered from 0x4032c4. */
#include "common.h"
#include "INFCTMSG.H"
typedef struct {
    char /* +0x00 */ header[16];  /* Header */ short /* +0x10 */ kind; /* Kind */
    char /* +0x12 */ recipient[256], /* +0x112 */ sender[256], /* +0x212 */ subject[51], /* +0x245 */ body[91]; /* Recipient, Sender, Subject, Body */
} NtMessage;
extern char nt_sender[],nt_recipient[],nt_body[],nt_subject[]; /* Nt sender, Nt recipient, Nt body, Nt subject */
extern __declspec(dllimport) char *prfbuf; /* Prfbuf */
extern void simpsnd(NtMessage *,char *,int);
/* Send the nation report through the NT message service.
 */
void send_nation_report(void)
{
    NtMessage message;            /* Message */
    clrprf();
    prfmsg(GETASHIP);
    memset(&message,0,0x2a0);
    message.kind=0;
    strcpy(message.sender,nt_sender);
    strcpy(message.recipient,nt_recipient);
    strcpy(message.body,nt_body);
    strcpy(message.subject,nt_subject);
    simpsnd(&message,prfbuf,0);
    clrprf();
}
