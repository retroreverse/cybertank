/* INFCTMAP - Cybertank terrain map generator, reporter and province editor */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "btvstf.h"
#include "w4.h"

char *msgscan(char *msgfil, char *vblnam);     /* Galacticomm LGCOMM     */

#define NTERR     7                 /* number of terrain types             */
#define PROWS    15                 /* one province is 15 rows ...         */
#define PCOLS    30                 /* ... by 30 columns                   */
#define MAXCOLS  1500               /* widest world, in map columns        */

#define ESC      27
#define ENTER    13
#define CTRL_Q   17
#define CTRL_W   23

#define A_TITLE  (F_YELLOW + F_INTENSE)

struct provkey {                    /* INFCTMAP.DAT key 0                  */
    int row, col;                 /* Vertical map coordinate, Horizontal map coordinate */
};

struct prov {                       /* INFCTMAP.DAT, 1026 bytes            */
    int row, col;                 /* Vertical map coordinate, Horizontal map coordinate */
    char name[30];                /* Display name */
    char owner[30];               /* Owner */
    char map[PROWS][PCOLS];         /* terrain type of every site          */
    char site[PROWS][PCOLS];      /* Site */
    int loyalty, education, aggression; /* Loyalty, Education, Aggression */
    int farming, refining, mining; /* Farming, Refining, Mining */
    int grain, oil, minerals;     /* Grain, Oil, Minerals */
    int grainmu, oilmu, minmu;    /* Grainmu, Oilmu, Minmu */
    long popul;                   /* Popul */
    long troops;                  /* Troops */
    long maxres;                  /* Maxres */
    int popgrow;                  /* Popgrow */
    int trpgrow;                  /* Trpgrow */
    int taxrate;                  /* Taxrate */
    int spare1;                   /* Spare1 */
    int nukes;                    /* Nukes */
    char spare2[16];              /* Spare2 */
};

struct terr {                       /* terrain type, 11 bytes              */
    char ch;                        /* character on the map                */
    char *name;                   /* Display name */
    int property;                 /* Property */
    char *color;                  /* Color */
};

int unused = 0;                     /* never referenced; real name unknown */
FILE *rptfp = stdout;             /* Rptfp */
char rptnam[129] = "";            /* Rptnam */
char lndnam[129] = "";            /* Lndnam */
int startt = 0;                     /* starting terrain type               */

struct terr terrain[NTERR] = {    /* Terrain */
    { ' ',  "grasslands",    0, "\x1b[32m" },
    { '.',  "desert",       10, "\x1b[33m" },
    { '*',  "forest",      -10, "\x1b[32m" },
    { '"',  "swamps",        0, "\x1b[36m" },
    { '-',  "brokenlands",   0, "\x1b[33m" },
    { '~',  "water",       -20, "\x1b[34m" },
    { '^',  "mountains",    -5, "\x1b[35m" }
};

int pcts[NTERR][NTERR] = {          /* % chance of the next site's terrain */
    { 95,  0,  2,  0,  0,  1,  1 },
    {  2, 95,  0,  0,  0,  0,  3 },
    {  7,  0, 90,  0,  0,  2,  1 },
    {  5,  0,  0, 90,  0,  5,  0 },
    {  0, 30,  0,  0, 20,  0, 40 },
    {  3,  0, 20,  2,  0, 75,  0 },
    {  4,  1,  2,  1,  0,  0, 92 }
};
int prob[NTERR][NTERR] = { 0 };     /* the same, accumulated               */

int worldsz;                        /* world is worldsz x worldsz provinces */
int bldwin;                       /* Bldwin */
BTVFILE *mapbb;                   /* Mapbb */
FILE *lndfp;                      /* Lndfp */
int seed;                         /* Shared by generate and build */
char buf[80];                     /* Buffer */
struct prov prov;                 /* Prov */
char map[PROWS][MAXCOLS];           /* one row of provinces                */
int spare[4];                       /* 8 bytes nothing refers to; the real
                                       name and type are not known        */

int mainmenu(int);
int generate(int);
int report(int);
int edit(int);
int valmap(GET *);
void provrpt(void);
void landrpt(void);
void build(void);
void genrow(int);
void saverow(int);
void landrow(void);
void rndprov(void);
int nextterr(int);
int chr2ter(char);
void smooth(void);
char *rating(int);
void loadpct(void);
void setprob(void);
void dmpprob(void);
void dmppcts(void);
void dmpterr(void);
void dmpmap(int, int);
void dmpprov(void);
void shwprov(void);

/* Initialize INFCTMAP and run its command loop. */
void main(int argc, char *argv[])
{
    int w;

    memset(buf, 0, 80);
    w = w4define(5, 10, 19, 68);
    w4clear(-1);
    w4cursor(-1, -1);
    w4activate(w);
    w4attribute(F_GREEN);
    w4centre(3, "\xd6\xc4\xc4\xb7 \xd2  \xd2 \xd2\xc4\xb7  \xd2\xc4\xc4\xb7 \xd2\xc4\xc4\xb7 \xd6\xc4\xd2\xc4\xb7 \xd6\xc4\xc4\xb7 \xd6\xc4\xb7 \xd2 \xd2 \xd6\xc4");
    w4attribute(F_GREEN + F_INTENSE);
    w4centre(4, "\xba    \xd3\xc4\xc4\xb6 \xc7\xc4\xd0\xb7 \xc7\xc4   \xc7\xc4\xd2\xbd   \xba   \xc7\xc4\xc4\xb6 \xba \xba \xba \xc7\xc4\xd0\xb7");
    w4attribute(F_GREEN);
    w4centre(5, " \xd3\xc4\xc4\xbd \xd3\xc4\xc4\xbd \xd0\xc4\xc4\xbd \xd0\xc4\xc4\xbd \xd0 \xd0\xc4   \xd0   \xd0  \xd0 \xd0 \xd3\xc4\xbd \xd0  \xd0 ");
    w4attribute(F_GREEN + F_INTENSE);
    w4centre(10, "Terrain Map Generator");
    w4centre(11, "Registered");
    w4centre(13, "(C) Copyright 1991, InfiNetwork.  All Rights Reserved");
    if ((worldsz = atol(msgscan("INFCTMSG.MSG", "WORLDSZ"))) == 0) {
        w4display("ERROR", "COULD NOT FIND INFCTMSG.MSG", (char *)0);
        exit(1);
    }
    mainmenu(0);
    w4exit(0);
}

/* Dispatch the map utility's menu selection. */
int mainmenu(int parm)
{
    int w;
    int genwin, rptwin, edtwin;   /* Result from w4define, Result from w4define, Edtwin */

    n4key_special(ESC, 3, 256, 32767);
    w = w4define(-1, -1, -1, -1);
    w4border(DOUBLE_TOP, F_BLUE);
    n4("Create");
    n4message("Generate a NEW global map.");
    n4action(generate);
    n4ptr_save(&genwin);
    n4key('C', 1, 0);
    n4("Report");
    n4message("Create a report of the current global map.");
    n4action(report);
    n4ptr_save(&rptwin);
    n4key('R', 1, 0);
    n4("Edit");
    n4message("Edit Province.");
    n4action(edit);
    n4ptr_save(&edtwin);
    n4key('E', 1, 0);
    n4("Exit");
    n4message("Terminate this program.");
    n4parm(11520);
    n4key('X', 1, 1);
    genwin = w4define(-1, -1, -1, -1);
    rptwin = w4define(-1, -1, -1, -1);
    n4pulldown(w);
    n4activate(w);
    w4close(genwin);
    w4close(rptwin);
    w4close(w);
    return 0;
}

/* Collect generation settings and build a new world map. */
int generate(int parm)
{
    int terwin, w;                /* Result from w4define */
    int key;                      /* Keyboard code including extended keys */

    seed = 0;
    startt = 0;
    terwin = w4define(-1, -1, -1, -1);
    n4attribute(F_GREEN, B_WHITE);
    n4("1  Grassland");
    n4key('1', 1, 0);
    n4("2  Desert   ");
    n4key('2', 1, 0);
    n4("3  Forest   ");
    n4key('3', 1, 0);
    n4("4  Swamp    ");
    n4key('4', 1, 0);
    n4("5  Broken   ");
    n4key('5', 1, 0);
    n4("6  Water    ");
    n4key('6', 1, 0);
    n4("7  Mountain ");
    n4key('7', 1, 0);
    w = w4define(5, 10, 21, 70);
    w4border(SINGLE, F_BLUE);
    w4title(0, -1, " Map Generation ", A_TITLE);
    w4popup();
    w4activate(w);
    w4attribute(F_RED + F_INTENSE);
    w4centre(2, "Warning, this will overlay your current map!");
    w4attribute(F_WHITE);
    w4centre(14, "^HOME=Top  ^END=bottom  <TAB>=Next  <Shift TAB>=Previous");
    w4attribute(F_CYAN + F_INTENSE);
    w4(5, 4, "Starting Terrain Type");
    g4int(w4row(), 26, &startt);
    g4picture("999");
    g4call(g4menu_help, terwin);
    g4message("Press F1 for Entry Possibilities.");
    w4(w4row() + 2, 4, "Random Number Seed");
    g4int(w4row(), 26, &seed);
    g4picture("999");
    g4message("Different random numbers generate different maps.");
    n4get_calc(w);
    key = g4read();
    if (key != ESC) {
        bldwin = w4define(7, 5, 15, 75);
        w4attribute(F_CYAN + F_INTENSE);
        w4border(PANEL, F_BLUE);
        w4title(0, -2, " Building Map ", A_TITLE);
        w4activate(bldwin);
        w4centre(2, "Processing Province    -   ");
        build();
        w4deactivate(bldwin);
        w4close(bldwin);
    }
    w4deactivate(w);
    w4close(w);
    w4close(terwin);
    w4cursor(-1, -1);
    return 0;
}

/* Produce a report for the selected map. */
int report(int parm)
{
    int w;
    int key;                      /* Keyboard code including extended keys */

    w = w4define(5, 10, 21, 70);
    w4border(SINGLE, F_BLUE);
    w4title(0, -1, " Report Generation ", A_TITLE);
    w4popup();
    w4activate(w);
    w4attribute(F_RED + F_INTENSE);
    w4attribute(F_WHITE);
    w4attribute(F_CYAN + F_INTENSE);
    w4(5, 4, "Province Report Name");
    g4(w4row(), 26, rptnam);
    g4upper();
    g4width(12, 12);
    g4message("Enter the Province Report Filename.           ");
    w4(w4row() + 2, 4, "Landscape Report Name");
    g4(w4row(), 26, lndnam);
    w4(w4row(), 40, "(optional)");
    g4upper();
    g4width(12, 12);
    g4message("Generates a side-by-side global landscape map.");
    n4get_calc(w);
    key = g4read();
    if (key != ESC) {
        if (rptnam[0] != '\0') {
            if ((rptfp = fopen(rptnam, "wt")) == NULL) {
                w4display("ERROR", "CANNOT OPEN REPORT FILE", (char *)0);
                exit(1);
            } else {
                bldwin = w4define(7, 5, 15, 75);
                w4attribute(F_CYAN + F_INTENSE);
                w4border(PANEL, F_BLUE);
                w4title(0, -2, " Building Report Map ", A_TITLE);
                w4activate(bldwin);
                w4centre(2, "Processing Province    -   ");
                provrpt();
                w4deactivate(bldwin);
                w4close(bldwin);
            }
        }
        if (lndnam[0] != '\0') {
            if ((lndfp = fopen(lndnam, "wt")) == NULL) {
                w4display("ERROR", "CANNOT OPEN LANDSCAPE REPORT FILE", (char *)0);
                exit(1);
            } else {
                bldwin = w4define(7, 5, 15, 75);
                w4attribute(F_CYAN + F_INTENSE);
                w4border(PANEL, F_BLUE);
                w4title(0, -2, " Building Landscape Map ", A_TITLE);
                w4activate(bldwin);
                w4centre(2, "Processing Province    -   ");
                landrpt();
                w4deactivate(bldwin);
                w4close(bldwin);
            }
        }
    }
    w4deactivate(w);
    w4close(w);
    w4cursor(-1, -1);
    return 0;
}

/* Open a province for terrain editing. */
int edit(int parm)
{
    int w, key;                   /* Keyboard code including extended keys */
    int row = 0, col = 0;         /* Vertical map coordinate */
    struct provkey pkey;          /* Pkey */
    char text[PROWS][PCOLS];      /* Display text */

    mapbb = opnbtv("INFCTMAP.DAT", sizeof(struct prov));
    setbtv(mapbb);
    w = w4define(4, 12, 22, 67);
    w4border(SINGLE, F_BLUE);
    w4title(0, -1, " Province Editor ", A_TITLE);
    w4activate(w);
    w4attribute(F_GREEN);
    w4box(SINGLE, 0, 21, 15, 52);
    w4box(SINGLE, 5, 1, 13, 18);
    w4(1, 0, "  Province Key");
    w4(4, 2, "Legend");
    w4(6, 2, "   = grass     ");
    w4(7, 2, " . = desert    ");
    w4(8, 2, " * = forest    ");
    w4(9, 2, " \"  = swamp     ");
    w4(10, 2, " ? = broken    ");
    w4(11, 2, " ~ = water     ");
    w4(12, 2, " ^ = mountain  ");
    w4attribute(F_WHITE + F_INTENSE);
    w4centre(16, "Press ESC to quit, <ctrl>-W to write record");
    g4int(2, 5, &row);
    g4picture("99");
    g4message("Enter the Province ROW number.");
    g4int(2, 9, &col);
    g4picture("99");
    g4message("Enter the Province COLUMN number.");
    key = g4read();
    if (key != ESC && key != CTRL_Q) {
        pkey.row = row;
        pkey.col = col;
        if (!acqbtv(&prov, &pkey, 0)) {
            w4display("ERROR", "That Province does not exist", (char *)0);
        } else {
            for (row = 0; row < PROWS; row++)
                for (col = 0; col < PCOLS; col++)
                    text[row][col] = terrain[prov.map[row][col]].ch;
            for (row = 0; row < PROWS - 1; row++) {
                g4(row + 1, 22, text[row]);
                g4width(PCOLS, PCOLS);
                g4valid(valmap);
            }
            key = g4read();
            if (key != ESC && key != CTRL_Q && (key == ENTER || key == CTRL_W)) {
                for (row = 0; row < PROWS; row++)
                    for (col = 0; col < PCOLS; col++)
                        prov.map[row][col] = chr2ter(text[row][col]);
                updbtv(&prov);
            }
        }
    }
    w4deactivate(w);
    w4close(w);
    clsbtv(mapbb);
    return 0;
}

/* Reject symbols outside the terrain alphabet. */
int valmap(GET *get)                /* only terrain characters are allowed */
{
    int n;
    char msg[80];                 /* Message */

    strncpy(buf, get->data, PCOLS);
    buf[PCOLS] = '\0';
    n = strspn(buf, " .*\"-~^");
    if (strlen(buf) != n) {
        sprintf(msg, "The character %c is not a valid terrain type", buf[n]);
        w4display("Invalid Entry", msg, (char *)0);
        w4position_set(w4row(), 8);
        return -1;
    }
    return 0;
}

/* Report the contents of a province. */
void provrpt(void)
{
    int c, r;

    fprintf(rptfp, "Terrain map report\n");
    mapbb = opnbtv("INFCTMAP.DAT", sizeof(struct prov));
    setbtv(mapbb);
    if (qlobtv(0)) {
        do {
            gcrbtv(&prov, 0);
            sprintf(buf, "%2d - %2d", prov.row, prov.col);
            w4position_set(2, 41);
            w4out(buf);
            fprintf(rptfp, "\n\nPROVINCE %d - %d\n", prov.row, prov.col);
            fprintf(rptfp, "Population:%9ld    growth: %2d%%      Tax Rate: %2d%%\n",
                    prov.popul, prov.popgrow, prov.taxrate);
            fprintf(rptfp, "Troops:    %9ld    growth: %2d%%      Max Reserve: %9ld\n",
                    prov.troops, prov.trpgrow, prov.maxres);
            fprintf(rptfp, "Nuclear Stockpile: %3d\n\n", prov.nukes);
            fprintf(rptfp, "Populace                Industry              Resources\n");
            fprintf(rptfp, "---------------------  --------------  -----------------------------\n");
            fprintf(rptfp, "Loyalty..... %-8s  Farming... %2d%%  Grain..... %-8s (%d mu)\n",
                    rating(prov.loyalty), prov.farming, rating(prov.grain), prov.grainmu);
            fprintf(rptfp, "Education... %-8s  Refining.. %2d%%  Oil....... %-8s (%d mu)\n",
                    rating(prov.education), prov.refining, rating(prov.oil), prov.oilmu);
            fprintf(rptfp, "Aggression.. %-8s  Mining.... %2d%%  Minerals.. %-8s (%d mu)\n",
                    rating(prov.aggression), prov.mining, rating(prov.minerals), prov.minmu);
            fprintf(rptfp, "\n");
            fprintf(rptfp, " ");
            for (c = 0; c < PCOLS; c++)
                fprintf(rptfp, "-");
            fprintf(rptfp, "\n");
            for (r = 0; r < PROWS; r++) {
                fprintf(rptfp, "|");
                for (c = 0; c < PCOLS; c++)
                    fprintf(rptfp, "%c", terrain[prov.map[r][c]].ch);
                fprintf(rptfp, "|\n");
            }
            fprintf(rptfp, " ");
            for (c = 0; c < PCOLS; c++)
                fprintf(rptfp, "-");
        } while (qnxbtv());
    }
    fclose(rptfp);
    clsbtv(mapbb);
}

/* Report terrain distribution across the world. */
void landrpt(void)
{
    int pc, pr;                   /* Pr */
    int i, j;
    struct provkey pkey;          /* Pkey */

    mapbb = opnbtv("INFCTMAP.DAT", sizeof(struct prov));
    setbtv(mapbb);
    fprintf(lndfp, " ");
    for (i = 0; i < worldsz * PCOLS; i++)
        fprintf(lndfp, "-");
    fprintf(lndfp, "\n");
    for (pr = 0; pr < worldsz * PROWS / PROWS; pr++) {
        for (pc = 0; pc < worldsz * PCOLS / PCOLS; pc++) {
            pkey.row = pr;
            pkey.col = pc;
            acqbtv(&prov, &pkey, 0);
            for (i = 0; i < PROWS; i++)
                for (j = 0; j < PCOLS; j++)
                    map[i][pc * PCOLS + j] = prov.map[i][j];
            sprintf(buf, "%2d - %2d", prov.row, prov.col);
            w4position_set(2, 41);
            w4out(buf);
        }
        landrow();
    }
    fclose(rptfp);
    clsbtv(mapbb);
}

/* Generate the world one strip of provinces at a time. */
void build(void)
{
    int pr;                       /* Pr */

    srand(seed);
    bldwin = w4define(7, 5, 15, 75);
    w4attribute(F_CYAN + F_INTENSE);
    w4border(PANEL, F_BLUE);
    w4title(0, -2, " Building Map ", A_TITLE);
    w4activate(bldwin);
    setmem(&prov, sizeof(struct prov), 0);
    loadpct();
    setprob();
    mapbb = opnbtv("INFCTMAP.DAT", sizeof(struct prov));
    setbtv(mapbb);
    w4centre(2, "Processing province    -   ");
    for (pr = 0; pr < worldsz * PROWS / PROWS; pr++) {
        genrow(pr);
        saverow(pr);
    }
    w4deactivate(bldwin);
    w4close(bldwin);
    clsbtv(mapbb);
}

/* Generate terrain for one row of provinces. */
void genrow(int pr)                 /* make up the terrain of one row      */
{
    int t, d, prev, i;            /* Previous */
    int r, c;

    if (pr == 0) {
        map[0][0] = startt;
        for (i = 1; i < worldsz * PCOLS; i++)
            map[0][i] = nextterr(map[0][i - 1]);
    } else {
        for (i = 0; i < worldsz * PCOLS; i++)
            map[0][i] = nextterr(map[PROWS - 1][i]);
    }
    for (r = 1; r < PROWS; r++) {
        map[r][0] = nextterr(map[r - 1][0]);
        for (prev = 0, c = 1; c < worldsz * PCOLS; prev++, c++) {
            d = rand() % 100 + 1;
            if (d < 26)
                t = nextterr(map[r][prev]);
            else if (d < 50)
                t = nextterr(map[r - 1][prev]);
            else if (d < 75)
                t = nextterr(map[r - 1][c]);
            else if (c > worldsz * PCOLS - 1)
                t = nextterr(map[r - 1][c]);
            else
                t = nextterr(map[r - 1][c + 1]);
            map[r][c] = t;
        }
    }
    smooth();
}

/* Split the row into province records and store them. */
void saverow(int pr)                /* cut one row into provinces          */
{
    int r, c;
    int pc;

    for (pc = 0; pc < worldsz * PCOLS / PCOLS; pc++) {
        for (r = 0; r < PROWS; r++)
            for (c = 0; c < PCOLS; c++) {
                prov.map[r][c] = map[r][pc * PCOLS + c];
                if (prov.map[r][c] >= NTERR) {
                    sprintf(buf, "terrain=%d  x=%d y=%d mrow=%d mcol=%d",
                            prov.map[r][c], r, c, pr, pc);
                    w4display("Invalid terrain", buf, (char *)0);
                    prov.map[r][c] = 0;
                }
            }
        prov.row = pr;
        prov.col = pc;
        setmem(prov.name, 30, 0);
        setmem(prov.owner, 30, 0);
        sprintf(buf, "%2d - %2d", pr, pc);
        w4position_set(2, 41);
        w4out(buf);
        rndprov();
        if (!dinsbtv(&prov)) {
            w4display("MAP EXISTS ERROR", " ",
                      "You must first clear out the current map file",
                      "by running the INFCTRES (Data file reset) Utility.", (char *)0);
            exit(1);
        }
    }
}

/* Process a row of terrain for the land report. */
void landrow(void)
{
    int r, c;
    div_t d;

    for (r = 0; r < PROWS; r++) {
        for (c = 0; c < worldsz * PCOLS; c++) {
            d = div(c, PCOLS);
            if (d.rem == 0)
                fprintf(lndfp, "|");
            fprintf(lndfp, "%c", terrain[map[r][c]].ch);
        }
        fprintf(lndfp, "|\n");
    }
    fprintf(lndfp, " ");
    for (c = 0; c < worldsz * PCOLS; c++)
        fprintf(lndfp, "-");
    fprintf(lndfp, "\n");
}

/* Roll the starting statistics for a province. */
void rndprov(void)                  /* random statistics for a province    */
{
    prov.loyalty = rand() % 4;
    prov.education = rand() % 4;
    prov.aggression = rand() % 4;
    prov.farming = rand() % 31;
    prov.refining = rand() % 31;
    prov.mining = rand() % 31;
    prov.grain = rand() % 4;
    prov.oil = rand() % 4;
    prov.minerals = rand() % 4;
    prov.grainmu = rand() % 4;
    prov.oilmu = rand() % 4;
    prov.minmu = rand() % 4;
    prov.popul = rand() % 10000 + 1;
    prov.maxres = 500000L;
}

/* Choose a neighboring terrain using the transition table. */
int nextterr(int from)              /* pick a neighbour for this terrain   */
{
    int t;
    int d;

    d = rand() % 100 + 1;
    for (t = 0; t < NTERR; t++)
        if (prob[from][t] >= d)
            break;
    if (t >= NTERR)
        return 0;
    return t;
}

/* Look up the terrain index for a map character. */
int chr2ter(char ch)
{
    int t;

    for (t = 0; t < NTERR; t++)
        if (terrain[t].ch == ch)
            return t;
    return 0;
}

/* Remove isolated terrain cells from the map. */
void smooth(void)                   /* remove single odd sites             */
{
    int r, c;

    for (r = 0; r < PROWS; r++)
        for (c = 1; c < worldsz * PCOLS - 1; c++)
            if (map[r][c] != map[r][c - 1] && map[r][c] != map[r][c + 1])
                map[r][c] = map[r][c - 1];
}

/* Turn a numeric rating into a printable description. */
char *rating(int n)
{
    char *s;

    switch (n) {
    case 0:
        s = "poor";
        break;
    case 1:
        s = "adequate";
        break;
    case 2:
        s = "good";
        break;
    case 3:
        s = "superior";
        break;
    default:
        s = "unknown";
        break;
    }
    return s;
}

/* Read custom terrain percentages for map generation. */
void loadpct(void)                  /* optional replacement percentages    */
{
    int i;
    FILE *fp;                     /* Result from fopen */
    char line[80];                /* Line */

    if ((fp = fopen("INFCTMAP.PCT", "rt")) == NULL)
        return;
    i = 0;
    fgets(line, 80, fp);
    while (fgets(line, 80, fp) != NULL) {
        sscanf(line, "%d,%d,%d,%d,%d,%d,%d\n", &pcts[i][0], &pcts[i][1],
               &pcts[i][2], &pcts[i][3], &pcts[i][4], &pcts[i][5], &pcts[i][6]);
        i++;
    }
    fclose(fp);
}

/* Build the terrain transition probabilities. */
void setprob(void)
{
    int i, low, j;                /* Low */

    for (i = 0; i < NTERR; i++) {
        low = 1;
        for (j = 0; j < NTERR; j++) {
            if (pcts[i][j] == 0)
                prob[i][j] = 0;
            else {
                prob[i][j] = low + pcts[i][j] - 1;
                low = prob[i][j] + 1;
            }
        }
        prob[i][NTERR - 1] = 101;
    }
}

/* Print the terrain probability table. */
void dmpprob(void)
{
    int i, j;

    printf("Prob array\n");
    printf(" g   d   f   s   b   m   w\n");
    for (i = 0; i < NTERR; i++) {
        for (j = 0; j < NTERR; j++)
            printf("%2d  ", prob[i][j]);
        printf("\n");
    }
}

/* Print the terrain percentages. */
void dmppcts(void)
{
    int i, j;

    printf("pcts array\n");
    printf(" g   d   f   s   b   w   m\n");
    for (i = 0; i < NTERR; i++) {
        for (j = 0; j < NTERR; j++)
            printf("%2d  ", pcts[i][j]);
        printf("\n");
    }
}

/* Print the terrain legend. */
void dmpterr(void)
{
    int i;

    printf("terrain types are:\n");
    for (i = 0; i < NTERR; i++)
        printf("terrain[%d] = %c\n", i, terrain[i].ch);
}

/* Print the requested region of the world map. */
void dmpmap(int rows, int cols)
{
    int r, c;

    printf("dump map array\n");
    for (r = 0; r < rows; r++) {
        printf("|");
        for (c = 0; c < cols; c++)
            printf("%c", terrain[map[r][c]].ch);
        printf("|\n");
    }
}

/* Print the current province. */
void dmpprov(void)
{
    int r, c;

    printf("dump info in province record\n");
    printf("   Province.row = %d\n", prov.row);
    printf("   Province.col = %d\n", prov.col);
    for (r = 0; r < PROWS; r++) {
        printf("   |");
        for (c = 0; c < PCOLS; c++)
            printf("%c", terrain[prov.map[r][c]].ch);
        printf("|\n");
    }
}

/* Display the current province in the editor. */
void shwprov(void)
{
    int w;
    int key;                      /* Keyboard code including extended keys */
    int r = 0, c = 0;
    char text[PROWS][PCOLS];      /* Display text */

    w = w4define(4, 12, 22, 67);
    w4border(SINGLE, F_BLUE);
    w4title(0, -1, "Province display ", A_TITLE);
    w4activate(w);
    w4attribute(F_GREEN);
    for (r = 0; r < PROWS; r++)
        for (c = 0; c < PCOLS; c++)
            text[r][c] = terrain[prov.map[r][c]].ch;
    for (r = 0; r < PROWS - 1; r++) {
        g4(r + 1, 22, text[r]);
        g4width(PCOLS, PCOLS);
    }
    key = g4read();
    w4deactivate(w);
    w4close(w);
}
