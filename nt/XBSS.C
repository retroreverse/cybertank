/* Recovered uninitialized module data. */
struct p05_command;
short sector_key[2];              /* Sector key */
char p3_buffers[4][15];           /* P3 buffers */
short p4_key[2];                  /* P4 key */
struct p05_command *p05_command;  /* P05 command */
unsigned char ct06_cells[450];    /* Ct06 cells */
short p05_key[1];                 /* P05 key */
short ct06_map_y;                 /* Ct06 map y */
