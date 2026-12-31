/* part05.c - DOS Cybertank routines from run_hologram through cmd_who. */

#include <stddef.h>
#include "gcomm.h"
#include "majorbbs.h"
#include "cybtank.h"
#include "../INFCTMSG.H"
/* Cybertank part05. Recovered field names describe observed use. */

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

extern Session far *far current_session; /* Active channel state */

extern Session far *far sessions; /* Session table indexed by channel */

extern SystemType far system_types[5]; /* System types */

extern long far max_single_loan;  /* Maximum single loan */

extern long far max_total_loans;  /* Maximum total loans */

extern unsigned char far _ctype[]; /* Ctype */

extern char far *far margv[]; /* Command arguments supplied by the host */

extern FILE *far infct_messages; /* Game message catalog */

extern int ground_fire_count;     /* Ground fire count */

extern Command commands[52];      /* Commands */

extern Command far *current_command; /* Current command */

extern HelpTopic help_topics[113]; /* Help topics */

extern long far superpower_population; /* Superpower population */

extern struct user far *far usrptr; /* Current channel's session record */

extern int far mmucrr;            /* Host menu context */

extern struct btvblk far *far tank_db; /* Btrieve handle for tank records */

extern struct btvblk far *far account_db; /* Btrieve handle for player accounts */

extern int far top_player_count;  /* Top player count */

extern char word_afv[];           /* Word afv */

extern char word_province[];      /* Word province */

extern char word_nation[];        /* Word nation */

extern char word_account[];       /* Word account */

extern char word_borrow[];        /* Word borrow */

extern char word_repay[];         /* Word repay */

extern char word_provinces[];     /* Word provinces */

extern char superpower_text[];    /* Used by cmd_report */

extern char minor_power_text[];   /* Used by cmd_report */

extern char word_start[];         /* Word start */

extern char word_stop[];          /* Word stop */

extern struct btvblk far *far province_db; /* Btrieve handle for map provinces */

extern long far min_balance_to_give; /* Minimum balance to give */

extern long far default_debt;     /* Default debt */

extern int far loan_interest;     /* Loan interest */

extern int far othusn;            /* Other user's channel number */

extern struct usracc far *far usaptr; /* Current caller's account record */

extern volatile int far p05_channel; /* P05 channel */

extern int province_key[2];       /* Province key */

extern int far mechanoid_count;   /* Mechanoid count */

extern int far allow_gang_up;     /* Allow gang up */

extern int far min_kills_hunted;  /* Minimum kills hunted */

extern int far hunting_range;     /* Hunting range */

extern Session far *far other_session; /* Target channel state */

extern int mechanoid_headings[8]; /* Mechanoid headings */

extern char no_session_error[];   /* No session error */

extern char saved_target_error[]; /* Saved target error */

extern WeaponType far weapon_types[16]; /* Weapon types */

extern FireControlType far fire_control_types[5]; /* Fire control types */

/* Compile-time checks for the recovered 16-bit packed layouts. */

/* Global common-expression optimization follows the observed function code.
 * The driver retains -c -ml -2 -O1 -Z- -W- for the translation unit. */
#pragma codeseg P05_SEG6

#pragma option -O-g
/* NE 0006:1356. */
/* Run hologram. */
void far _loadds run_hologram(void)
{
    if (current_session->tank->systems[4].flags & 2) {
        if (--current_session->tank->systems[4].timer <= 0) {
            current_session->tank->systems[4].flags &= ~2;
            current_session->tank->systems[4].flags |= 8;
            current_session->tank->systems[4].counter = system_types[4].counter;
            prfmsg(HOLOSPNT);
            prfmsg(HOLOGONE);
            send_to_channel(usrnum);
        }
    } else if (current_session->tank->systems[4].flags & 8) {
        if (--current_session->tank->systems[4].counter <= 0) {
            current_session->tank->systems[4].flags &= ~8;
            current_session->tank->systems[4].timer = system_types[4].timer;
            prfmsg(HOLORDY);
            send_to_channel(usrnum);
        }
    }
}

#pragma option -O-g
/* NE 0006:145f. */
/* Count down self destruct. */
void far _loadds count_down_self_destruct(void)
{
    if (--current_session->self_destruct == 0) {
        prfmsg(SELFNOW);
        send_to_channel(usrnum);
        destroy_tank(current_session);
    } else {
        prfmsg(SELFTICK, current_session->self_destruct);
        send_to_channel(usrnum);
    }
}

#pragma option -O-g
/* NE 0006:14d0. */
/* Advance the automated opponents for this tick. */
void far _loadds mechanoid_tick(void)
{
    setmbk(infct_messages);
    current_session = sessions + nterms;
    for (usrnum = nterms; usrnum < nterms + mechanoid_count; ++current_session, ++usrnum) {
        run_mechanoid();
        clrprf();
    }
    rtkick(6, mechanoid_tick);
}

#pragma option -Og
/* NE 0006:1580. */
/* Run mechanoid. */
void far _loadds run_mechanoid(void)
{
    Session far *scan;            /* Scan */
    int bearing;                  /* Bearing */
    int distance;                 /* Distance */
    int saved_target;             /* Saved target */
    register int i;
    register int j;

    int kind;                     /* Kind */
    if (find_target() == -1)
        current_session->target_type = 1;
    if (current_session->target_type == 1) {
        for (j = 0, scan = sessions; j < nterms; ++j, ++scan) {
            if ((scan->flags & 1) &&
                tank_distance(current_session->tank, scan->tank) <= hunting_range &&
                scan->account->kills >= min_kills_hunted) {
                if (!(i = count_hunters(j)) || (i && allow_gang_up)) {
                    current_session->target_type = 2;
                    current_session->target = j;
                    if (find_target() == -1)
                        current_session->target_type = 1;
                }
            }
        }
    } else if (rand() % 101 < 1) {
        current_session->target_type = 1;
        current_session->tank->new_speed = current_session->tank->top_speed;
        current_session->tank->new_heading = mechanoid_headings[rand() % 8];
    }
    if (current_session->target_type == 1) {
        if (rand() % 100 + 1 < 5) {
            current_session->tank->new_speed = rand() % (current_session->tank->top_speed + 1);
            current_session->tank->new_heading = mechanoid_headings[rand() % 8];
        }
    } else if (current_session->target_type == 2) {
        bearing = tank_bearing(current_session->tank, other_session->tank);
        current_session->tank->new_heading = nearest_heading(bearing);
        current_session->tank->new_speed = current_session->tank->top_speed;
    }
    if (find_target() == -1)
        current_session->target_type = 1;
    if (current_session->target_type != 1 && current_session->target <= nterms) {
        distance = tank_distance(current_session->tank, other_session->tank);
        for (i = 0; i < 10; ++i)
            if (current_session->tank->systems[i].flags & 2)
                current_session->tank->systems[i].flags &= ~2;
        for (i = 0; i < 10; ++i) {
            if ((current_session->tank->weapons[i].flags & 1) &&
                (kind = current_session->tank->weapons[i].type) != -1 &&
                current_session->tank->weapons[i].load_timer <= 0 &&
                weapon_types[kind].range >= distance &&
                weapon_types[kind].blast_radius <= distance) {
                ++current_session->tank->weapons[i].ammo;
                fire_weapon(i);
            }
        }
        if (find_target() == -1)
            current_session->target_type = 1;
        if (current_session->target_type != 1 && current_session->target <= nterms) {
            if (!current_session)
                catastro(no_session_error);
            saved_target = current_session->target;
            if (saved_target < 0 || saved_target >= nterms)
                catastro(saved_target_error, saved_target);
            current_session->target = tank_bearing(current_session->tank, other_session->tank);
            current_session->target_type = 3;
            for (i = 0; i < 10; ++i) {
                if ((current_session->tank->weapons[i].flags & 1) &&
                    (kind = current_session->tank->weapons[i].type) != -1 &&
                    current_session->tank->weapons[i].load_timer <= 0 &&
                    weapon_types[kind].range >= distance &&
                    weapon_types[kind].blast_radius <= distance) {
                    ++current_session->tank->weapons[i].ammo;
                    fire_weapon(i);
                }
            }
            current_session->target_type = 2;
            current_session->target = saved_target;
            for (i = 0; i < 10; ++i) {
                if (current_session->tank->systems[i].flags & 1) {
                    if (i == 2 && current_session->tank->systems[2].counter < 100)
                        current_session->tank->systems[2].counter = 10000;
                    if (rand() % 101 > fire_control_types[current_session->tank->fire_control].accuracy)
                        current_session->tank->systems[i].flags &= ~2;
                    else
                        current_session->tank->systems[i].flags |= 2;
                }
            }
        }
    }
}

#pragma option -O-g
/* NE 0006:1bdd. */
/* Advance the province ground forces for this tick. */
void far _loadds ground_forces_tick(void)
{
    int divisor = 2;              /* Divisor */
    setmbk(infct_messages);
    current_session = sessions;
    for (usrnum = 0; usrnum < nterms; ++current_session, ++usrnum) {
        if ((current_session->flags & 1) &&
            ((current_session->flags & 32) || (current_session->flags & 16))) {
            if (!(current_session->province->orders & 1) || ++ground_fire_count % divisor == 0)
                ground_forces_fire();
            clrprf();
        }
    }
    rtkick(8, ground_forces_tick);
}

#pragma option -O-g
/* NE 0006:1cd5. */
/* Resolve fire from the province ground forces. */
void far _loadds ground_forces_fire(void)
{
    int damage;                   /* Base damage per hit */
    int chance;                   /* Chance */
    damage = 4 * ((current_session->province->orders & 1) ? 2 : 1) *
        (current_session->province->loyalty == 0 ? 1 : current_session->province->loyalty) +
        current_session->province->aggression;
    damage = rand() % damage + 1;
    if (current_session->province->orders & 2) {
        damage /= 2;
        prfmsg(ATKDMG2, damage);
    } else {
        prfmsg(ATKDMG1, damage);
    }
    outprf(usrnum);
    current_session->tank->damage = current_session->tank->damage + damage;
    current_session->last_attacker = -99;
    if (current_session->tank->damage > current_session->tank->max_damage) {
        destroy_tank(current_session);
    } else {
        if (current_session->province->orders & 2)
            chance = damage * 2;
        else
            chance = damage;
        if (rand() % 101 <= chance) {
            damage_component(current_session, damage);
            send_to_channel(usrnum);
        }
    }
}

#pragma codeseg P05_SEG7

#pragma option -Og
/* NE 0007:0000. */
/* Find command. */
Command far * far _loadds find_command(char far *text, Command far *table, int count)
{
    int result;                   /* Result from strncmp */
    Command far *low;             /* Low */
    Command far *middle;          /* Middle */
    Command far *high;            /* High */
    int length;                   /* Result from strlen */
    low = table;
    high = table + (count - 1);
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

#pragma option -O-g
/* NE 0007:00ff. */
/* Find and dispatch a game command. */
void far _loadds game_input(void)
{
    char far *text;               /* Display text */
    if (margc != 0) {
        text = margv[0];
        while (*text) {
            *text = tolower((unsigned char)*text);
            ++text;
        }
        if ((current_command = find_command(margv[0], commands, 52)) != 0) {
            if (current_command->needs_credits && !hasmkey(3)) {
                prfmsg(NEEDCRED);
                outprf(usrnum);
            } else if (current_command->sysop_only && !(usrptr->flags & 0x48L)) {
                prfmsg(SYSONLY);
                outprf(usrnum);
            } else if ((sessions[usrnum].tank->flags & 1) && !current_command->allowed_in_factory) {
                prfmsg(NOTINFAC);
                outprf(usrnum);
            } else {
                current_command->handler();
            }
        } else {
            prfmsg(FORHELP);
            outprf(usrnum);
        }
    } else {
        prfmsg(FORHELP);
        outprf(usrnum);
    }
}

#pragma option -Og
/* NE 0007:0218. */
/* Handle the HELP command. */
void far _loadds cmd_help(void)
{
    int i;
    if (margc == 2) {
        for (i = 0; i < 113; ++i) {
            if (has_prefix(margv[1], help_topics[i].name)) {
                if (help_topics[i].message == 325)
                    prfmsg(help_topics[i].message, format_number(superpower_population));
                else
                    prfmsg(help_topics[i].message);
                break;
            }
        }
        if (i > 113)
            prfmsg(HELPCMDS);
    } else {
        prfmsg(HELPCMDS);
    }
    outprf(usrnum);
}

#pragma option -O-g
/* NE 0007:02c6. */
/* Handle the QUIT command. */
void far _loadds cmd_quit(void)
{
    if (current_session->combat_timer > 0) {
        prfmsg(CANTX);
    } else {
        usrptr->crdrat = mmucrr;
        setbtv(tank_db);
        getbtv(0, current_session->tank, 1, 5);
        updbtv(current_session->tank);
        current_session->flags &= ~1;
        current_session->flags &= ~16;
        current_session->flags &= ~32;
        usrptr->substt = 1;
        prfmsg(SHRTMENU);
        btupmt(usrnum, 0);
    }
    outprf(usrnum);
}

#pragma option -O-g
/* NE 0007:03c4. */
/* Handle the TOP command. */
void far _loadds cmd_top(void)
{
    Account account;              /* Current player account */
    int count = 0;                /* Count */
    setbtv(account_db);
    prfmsg(TOPHEAD);
    if (qrybtv(0, 1, 63)) {
        do {
            gabbtv(&account, absbtv(), 1);
            if (account.score == 0L)
                break;
            if (account.flags & 1)
                prfmsg(TOP2, &account, account.kills, format_number(account.score), account.nation);
            else
                prfmsg(TOP1, &account, account.kills, format_number(account.score), account.nation);
            if (++count >= top_player_count)
                break;
        } while (qnpbtv(57));
    }
    outprf(usrnum);
}

#pragma option -O-g
/* NE 0007:04a6. */
/* Handle the NAME command. */
void far _loadds cmd_name(void)
{
    if (margc >= 3) {
        if (sameto(margv[1], word_afv)) {
            rstrin();
            strncpy(current_session->tank->name, margv[2], 29);
            current_session->tank->name[29] = 0;
            prfmsg(NAMED1, current_session->tank->name);
        } else if (sameto(margv[1], word_province)) {
            setbtv(province_db);
            province_key[0] = current_session->tank->prov_row;
            province_key[1] = current_session->tank->prov_col;
            if (obtbtv(current_session->province, province_key, 0, 5)) {
                if (!strncmp(current_session->province->owner, usaptr->userid, 30)) {
                    rstrin();
                    strncpy(current_session->province->name, margv[2], 29);
                    current_session->province->name[29] = 0;
                    prfmsg(NAMED2, current_session->province->name);
                    updbtv(current_session->province);
                } else {
                    prfmsg(BUILNOTU);
                }
            }
        } else if (sameto(margv[1], word_nation)) {
            rstrin();
            strncpy(current_session->account->nation, margv[2], 29);
            current_session->account->nation[29] = 0;
            prfmsg(NAMED3, current_session->account->nation);
        } else {
            prfmsg(HELPNAME);
        }
    } else {
        prfmsg(HELPNAME);
    }
    outprf(usrnum);
}

#pragma option -Og
/* NE 0007:0744. */
/* Handle the GIVE command. */
void far _loadds cmd_give(void)
{
    int found;                    /* Result from find_online_user */
    Session far *recipient;       /* Recipient */
    long amount;                  /* Result from atol */
    if (margc != 3) {
        prfmsg(HELPGIVE);
    } else if (!strncmp(margv[2], usaptr->userid, 30)) {
        prfmsg(GIVENOTU);
    } else if isalpha((unsigned char)margv[1][0]) {
        prfmsg(HELPGIVE);
    } else {
        amount = atol(margv[1]);
        if (amount < 0L) {
            prfmsg(HELPGIVE);
        } else if (current_session->account->cash < amount) {
            prfmsg(GIVENEN);
        } else if (current_session->account->cash < min_balance_to_give) {
            prfmsg(GIVEMINB, l2as(min_balance_to_give));
        } else {
            rstrin();
            if (!(found = find_online_user(margv[2]))) {
                prfmsg(GIVENTF, margv[2]);
            } else if (found != 1) {
                prfmsg(AMBIGUS, margv[2]);
            } else {
                recipient = sessions + othusn;
                if (recipient->flags & 1) {
                    current_session->account->cash -= amount;
                    recipient->account->cash += amount;
                    prfmsg(GAVE2, l2as(amount), current_session->account);
                    outprf(othusn);
                    prfmsg(GAVE1, l2as(amount), recipient->account);
                } else {
                    prfmsg(GIVENONL, margv[2]);
                }
            }
        }
    }
    outprf(usrnum);
}

#pragma option -O-g
/* NE 0007:09a6. */
/* Handle the BANK command. */
void far _loadds cmd_bank(void)
{
    long amount;                  /* Result from atol */
    if (margc != 1) {
        if (sameto(margv[1], word_account)) {
            prfmsg(BANKACCT, format_number(current_session->account->debt), loan_interest,
                format_number(current_session->account->total_borrowed), format_number(default_debt));
        } else if (sameto(margv[1], word_borrow)) {
            if (margc == 3 && isdigit((unsigned char)margv[2][0])) {
                amount = atol(margv[2]);
                bank_borrow(amount);
            } else {
                prfmsg(HELPBANK);
            }
        } else if (sameto(margv[1], word_repay) && margc == 3 &&
                   isdigit((unsigned char)margv[2][0])) {
            amount = atol(margv[2]);
            bank_repay(amount);
        } else {
            prfmsg(HELPBANK);
        }
    } else {
        prfmsg(HELPBANK);
    }
    outprf(usrnum);
}

#pragma option -O-g
/* NE 0007:0b60. */
/* Apply a bank loan to the account. */
void far _loadds bank_borrow(long amount)
{
    if (amount <= 0L) {
        prfmsg(HELPBANK);
    } else if (amount > max_single_loan) {
        prfmsg(BANKMXB, format_number(max_single_loan));
    } else if (current_session->account->total_borrowed >= max_total_loans) {
        prfmsg(BANKTTB, format_number(max_total_loans));
    } else {
        current_session->account->cash += amount;
        current_session->account->debt += amount;
        current_session->account->total_borrowed += amount;
        prfmsg(BANKBRWD, format_number(current_session->account->debt));
    }
}

#pragma option -O-g
/* NE 0007:0c89. */
/* Repay the account loan from its cash. */
void far _loadds bank_repay(long amount)
{
    if (amount <= 0L) {
        prfmsg(HELPBANK);
    } else if (current_session->account->cash < amount) {
        prfmsg(BANKNOTE);
    } else {
        current_session->account->debt -= amount;
        current_session->account->cash -= amount;
        if (current_session->account->debt < 0L)
            current_session->account->debt = 0L;
        prfmsg(BANKPAID, format_number(amount), format_number(current_session->account->debt));
    }
}

#pragma option -O-g
/* NE 0007:0d85. */
/* Handle the REPORT command. */
void far _loadds cmd_report(void)
{
    if (margc == 2) {
        if (sameto(margv[1], word_provinces)) {
            list_provinces(usaptr->userid);
        } else if (sameto(margv[1], word_nation)) {
            prfmsg(82, current_session->account->nation,
                format_number(current_session->account->score),
                format_number(current_session->account->cash), current_session->account->kills,
                (current_session->account->flags & 1) ? superpower_text : minor_power_text);
        } else {
            prfmsg(HELPRPT);
        }
    } else {
        prfmsg(HELPRPT);
    }
    outprf(usrnum);
}

#pragma option -O-g
/* NE 0007:0eaf. */
/* List provinces. */
void far _loadds list_provinces(char far *owner)
{
    long total_score = 0L;        /* Total score */
    long total_cash = 0L;         /* Total cash */
    Province record;              /* Record */
    setbtv(province_db);
    stzcpy(record.owner, owner, 30);
    prfmsg(PVLHEAD, owner);
    if (qrybtv(record.owner, 1, 55)) {
        do {
            gabbtv(&record, absbtv(), 1);
            if (!sameas(owner, record.owner))
                break;
            prfmsg(PVLDTL, record.row, record.col, format_number(record.population), format_number(record.troops),
                record.name, record.nukes);
            total_score += record.population;
            total_cash += record.troops;
        } while (qnpbtv(56));
        prfmsg(PVLFOOT, format_number(total_score), format_number(total_cash));
    } else {
        prfmsg(PVLNONE);
    }
}

#pragma option -O-g
/* NE 0007:0fef. */
/* Handle the SELF DESTRUCT command. */
void far _loadds cmd_self_destruct(void)
{
    int distance;                 /* Result from tank_distance */
    Session far *user;            /* Host user record */
    int i;
    if (margc == 2) {
        if (sameas(margv[1], word_start)) {
            for (i = 0, user = sessions; i < nterms; ++i, ++user) {
                if (user->flags & 1) {
                    distance = tank_distance(current_session->tank, user->tank);
                    if (distance < 10 && i != usrnum) {
                        prfmsg(SELFOST);
                        outprf(i);
                    }
                }
            }
            clrprf();
            current_session->self_destruct = 10;
            prfmsg(SELFUST, 10);
        } else if (sameas(margv[1], word_stop)) {
            current_session->self_destruct = 0;
            prfmsg(SELFSTOP);
        } else {
            prfmsg(HELPSELF);
        }
    } else {
        prfmsg(HELPSELF);
    }
    send_to_channel(usrnum);
}

#pragma option -Og
/* NE 0007:1121. */
/* Handle the SEND command. */
void far _loadds cmd_send(void)
{
    int i;
    if (margc == 1) {
        prfmsg(HELPSEND);
    } else if (tolower((unsigned char)margv[1][0]) == 'x') {
        rstrin();
        prfmsg(SENDX, current_session->tank->name, margv[2]);
        for (i = 0; i < nterms; ++i)
            if (i != p05_channel && (sessions[i].flags & 1) && sessions[i].encrypt_key == sessions[usrnum].encrypt_key)
                outprf(i);
        clrprf();
        prfmsg(SENTX);
    } else {
        current_session->flags &= ~8;
        rstrin();
        prfmsg(104, current_session->tank->name, margv[1]);
        for (i = 0; i < nterms; ++i)
            if (i != p05_channel && (sessions[i].flags & 1) && !(sessions[i].flags & 8))
                outprf(i);
        clrprf();
        prfmsg(SENT);
    }
    send_to_channel(usrnum);
}

#pragma option -O-g
/* NE 0007:12c2. */
/* Handle the ENCRYPT command. */
void far _loadds cmd_encrypt(void)
{
    if (margc == 1) {
        prfmsg(ENCRCUR, current_session->encrypt_key);
    } else if (margc != 2 || isalpha((unsigned char)margv[1][0])) {
        prfmsg(HELPENCR);
    } else {
        current_session->encrypt_key = atol(margv[1]);
        prfmsg(ENCRNEW, current_session->encrypt_key);
    }
    send_to_channel(usrnum);
}

#pragma option -O-g
/* NE 0007:136c. */
/* Handle the SILENCE command. */
void far _loadds cmd_silence(void)
{
    current_session->flags |= 8;
    prfmsg(SILENT);
    send_to_channel(usrnum);
}

#pragma option -Og
/* NE 0007:139b. */
/* Handle the WHO command. */
void far _loadds cmd_who(void)
{
    register int i;
    if (margc != 1) {
        prfmsg(HELPWHO);
    } else {
        for (i = 0; i < nterms; ++i) {

            if (sessions[i].flags & 1)
                prfmsg(WHO1, sessions[i].account,
                    sessions[i].account->nation[0] == 0 ? "" : sessions[i].account->nation);
        }
    }
    send_to_channel(usrnum);
}

