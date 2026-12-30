/* First module object: its code and the terrain table. */
#define ct_terrain ct_terrain_record_view
#include "SEG2.C"
#undef ct_terrain
#pragma option -a4
typedef struct { unsigned char /* +0x00 */ symbol; char * /* +0x04 */ name; int /* +0x08 */ cover; char * /* +0x0C */ color; } P4Terrain;
#pragma option -a1
extern char str_green[];
extern char str_desert[];
extern char str_yellow[];
extern char str_forest[];
extern char str_swamps[];
extern char str_cyan[];
extern char str_brokenlands[];
extern char str_water[];
extern char str_blue[];
extern char str_mountains[];
extern char str_magenta[];

P4Terrain ct_terrain[7] = {
    {32, nt_pool_40f195, 0, str_green},
    {46, str_desert, 10, str_yellow},
    {42, str_forest, -10, str_green},
    {34, str_swamps, 0, str_cyan},
    {45, str_brokenlands, 0, str_yellow},
    {126, str_water, -20, str_blue},
    {94, str_mountains, -5, str_magenta}
};
