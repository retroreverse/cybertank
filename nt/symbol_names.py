"""Names for the members and data symbols the recovered shards left as placeholders.

src/partNN.c names a member only where that shard uses it, so one record has up
to seven partial descriptions.  This module replaces the shard-local structure
definitions with complete ones as the units of build/whole-dll are generated;
src/ stays as it is.  Offsets, sizes and signedness are unchanged.

Evidence for the names:
  * the sysop debug dumps (sub_07_6287, sub_07_655a) print the vehicle, account
    and session records with a label per member;
  * the SURVEY, RPT, SET, SCAN, BANK and FCR/DCR messages of INFCTMSG.MSG label
    the province, account and equipment members they are given;
  * the option names of INFCTMSG.MSG (option n of numopt/lngopt/ynopt/stgopt);
  * members at the same offset that another shard already names.
A member no code, message or other shard identifies keeps its offset name.
"""
import re

TANK_HEAD = '''    char owner[30];
    short number;
    char name[30];
'''
AIM = '    int aim_x, aim_y, aim_row, aim_column;\n'
MODEL_BODY = '''    char *name;
    int hull, chassis, fire_control, armor;
    int weapons[10], systems[10];
    long price;
    int spawn_chance, reward;
'''
IMPACT = 'void (*impact)(int, int, int, int, int, int);'

DEFINITIONS = {
'part01.c': {
'CtAccount': '''typedef struct {
    char userid[30];
    long score;
    long earnings, other_earnings;
    long credits;
    short kills;
    long income;
    short flags, highest_tank_id;
    char nation[30];
    long bank_debt, total_borrowed;
    char unknown_5e[31];
} CtAccount;''',
'CtWeaponSlot': 'typedef struct { int flags, type, damage, reload, cooldown, ammo; } CtWeaponSlot;',
'CtTankRecord': '''typedef struct {
    char userid[30];
    short number;
    char name[30];
    short type, hull, chassis, chassis_damage, skill, skill_damage, armor;
    short heading, desired_heading, top_speed, terrain_limit, speed, desired_speed;
    short x, y, row, column;
    short max_hits, damage, kills;
    short flags;
    CtWeaponSlot weapons[10];
    CtWeaponSlot shield, screen, anti_missile;
    unsigned status_flags;              /* flags of the ECM slot */
    int ecm_type, ecm_damage, ecm_reload, ecm_cooldown, ecm_ammo;
    CtWeaponSlot hologram, spare_systems[5];
    char unknown_158[8];
} CtTankRecord;''',
'CtSession': '''typedef struct {
    short channel;
    char letter;
    unsigned flags;
    int encryption_key, target, mode;
''' + AIM + '''    int last_attacker, self_destruct_timer, active;
    CtIncoming incoming[10];
    CtOutgoing outgoing[10];
    CtAccount *account;
    CtMap *map;
    CtTankRecord *tank;
} CtSession;''',
'CtTankType': 'typedef struct {\n' + MODEL_BODY + '} CtTankType;',
'CtGeneral': '''typedef struct {
    char userid[30], module[25];
    int count;
    char unused_data[52];               /* rest of the 112-byte generic record */
} CtGeneral;''',
'CtWorld': '''typedef struct {
    short x, y;
    char owner[30], name[30];
    unsigned char cells[15][30], cell_flags[15][30];
    short status, education, risk_multiplier;
    short population_rate, industry_rate, output_rate;
    short population_base, industry_base, output_base;
    short population, industry, output;
    long credits, invested, investment_limit;
    short credit_rate, investment_rate, happiness, tax_rate, production;
    short guard_percent;
    long guard_troops, army_troops;
    char unknown_3fc[6];
} CtWorld;''',
'CtWeapon': '''typedef struct {
    char *name;
    void (*fire)(void);
    ''' + IMPACT + '''
    int ammo_capacity, range, reload_time, flight_speed, blast_radius;
    unsigned flags;
    int damage;
    long price;
} CtWeapon;''',
'CtSkill': '''typedef struct {
    char *name;
    int accuracy, range, scan_range, reliability;
    long price;
} CtSkill;''',
'CtCloak': 'typedef struct { char *code; char *name; } CtCloak;',
'CtArmor': '''typedef struct {
    char *name;
    int hit_points;
    unsigned resistance;
    long price;
} CtArmor;''',
},
'part02.c': {
'Hull': '''typedef struct {
    char *name;
    int slots, weight_limit, armor_limit, cargo_capacity, speed;
    int unknown0e;
    long price;
} Hull;''',
'Engine': 'typedef struct { char *name; int speed; int resistance; long price; } Engine;',
'Weapon': '''typedef struct {
    char *name;
    void (*launch)(void);
    ''' + IMPACT + '''
    int capacity, range, damage, flight_speed, blast_range, flags, blast_damage;
    long price;
} Weapon;''',
'Mount': 'typedef struct { int flags, type, damage_taken, damage, load_timer, capacity; } Mount;',
'Vehicle': '''typedef struct {
''' + TANK_HEAD + '''    short template_id, hull, armor, armor_damage, fire_control, fire_control_damage, engine;
    short heading, desired_heading, armor_capacity, armor_value, current_speed, desired_speed;
    short x, y, row, column;
    short speed, damage_taken, kills;
    short flags;
    Mount mounts[10], extras[10];
    char unknown158[8];
} Vehicle;''',
'Account': '''typedef struct {
    char userid[30];
    long score, ruler_score, combat_score;
    long credits;
    short kills;
    long income;
    short flags, highest_tank_id;
    char alias[30];
    long total;
} Account;''',
'Sector': '''typedef struct {
    short x, y;
    char owner[30], name[30];
    unsigned char terrain[450], explored[450];
    short loyalty, education, aggression;
    short farming_percent, refining_percent, mining_percent;
    short grain_resource, oil_resource, mineral_resource;
    short supply1, supply2, supply3;
    long population, strength, troop_limit;
    short growth_rate, levy_rate, tax_rate, flags, nukes, guard_percent;
    long defense, reserve;
    char unknown3fc[8];
} Sector;''',
'Player': '''typedef struct {
    short channel;
    char letter;
    int flags, encryption_key, target, state;
''' + AIM + '''    int last_attacker, self_destruct_timer, exit_ticks;
    Incoming incoming[10];
    int outgoing[60];
    Account *account;
    Sector *sector;
    Vehicle *vehicle;
} Player;''',
'Accessory': '''typedef struct {
    char *name, *description;
    int max_charge, max_reload, unknown10;
    long price;
} Accessory;''',
'Preset': '''typedef struct {
    char *name;
    int hull, armor, fire_control, engine;
    int weapons[10], extras[10];
    long price;
    int spawn_chance, reward;
} Preset;''',
},
'part03.c': {
'P3Account': '''typedef struct {
    char owner[30];
    long score, ruler_score, combat_score, credits;
    short kills;
    long income;
    short flags, games;
} P3Account;''',
'P3Weapon': 'typedef struct { int flags, kind, timer, power, range, charge; } P3Weapon;',
'P3Tank': '''typedef struct {
    char owner[30];
    short game;
    char name[30];
    short chassis, hull, drive, drive_damage, armor, armor_damage, armor_type;
    short health, max_health, top_speed, heading, speed, max_speed;
    short x, y, row, column;
    short max_hits, damage, kills;
    short status;
    P3Weapon guns[10], weapons[5];
} P3Tank;''',
'P3User': '''typedef struct {
    short channel;
    char letter;
    unsigned flags;
    int encryption_key, team, mode;
''' + AIM + '''    int target, self_destruct_timer, exit_ticks;
    struct { int type, source, distance; } slots[10];
    int outgoing[60];
    P3Account *account;
    short *map;
    P3Tank *tank;
} P3User;''',
# p3_armor and p3_weapon_types name the second cell of their tables, so a row
# runs from there through the first cell of the row that follows.
'P3Armor': '''typedef struct {
    int accuracy, range, scan_range, reliability;
    long price;
    char *next_name;
} P3Armor;''',
'P3WeaponType': '''typedef struct {
    char *name;
    int power, range, unknown10;
    long price;
    char *next_code;
} P3WeaponType;''',
'P3Chassis': '''typedef struct {
    char *name;
    int engine, gun, armor, radar;
    int slots[10], weapons[10];
    long price;
    int probability, reward;
} P3Chassis;''',
},
'part04.c': {
'P4Map': '''typedef struct {
    short x, y;
    char owner[30], name[30];
    unsigned char cells[15][30], flags[15][30];
} P4Map;''',
'P4Equipment': 'typedef struct { int flags, type, damage, timer, reload, charge; } P4Equipment;',
'P4Position': '''typedef struct {
''' + TANK_HEAD + '''    short model, hull, engine, engine_damage, drive, drive_damage, armor_type;
    short heading, desired_heading, top_speed, terrain_limit, speed, desired_speed;
    short x, y, row, column;
    short armor, damage, kills, flags;
    P4Equipment weapons[10], systems[10];
} P4Position;''',
'P4Profile': '''typedef struct {
    char name[30];
    long score, ruler_score, total_score, cash;
    short kills;
    long income;
    short flags, highest_tank_id;
    char title[1];
} P4Profile;''',
'P4Actor': '''typedef struct {
    short channel;
    char letter;
    int flags, encryption_key, target, state;
''' + AIM + '''    int attacker, timer, cooldown;
    P4Shot shots[10];
    P4AreaShot area_shots[10];
    P4Profile *profile;
    P4Map *map;
    P4Position *position;
} P4Actor;''',
'P4Weapon': '''typedef struct {
    char *name;
    void (*launch)(void);
    void (*fire)(int, int, int, int, int, int);
    int max_charge, range, reload_time, delay, blast_radius, flags, blast_damage;
    long price;
} P4Weapon;''',
'P4System': '''typedef struct {
    char *code, *name;
    int max_charge, max_reload, unknown10;
    long price;
} P4System;''',
'P4Engine': 'typedef struct { char *name; int terrain_limit, max_speed; long price; } P4Engine;',
'P4Drive': '''typedef struct {
    char *name;
    int accuracy, range, scan_range, reliability;
    long price;
} P4Drive;''',
'P4Terrain': '''typedef struct {
    unsigned char character;
    char *name;
    int property;
    char *color;
} P4Terrain;''',
'P4Model': '''typedef struct {
    char *name;
    int hull, chassis, fire_control, armor;
    int weapons[10], systems[10];
    long cash;
    int spawn_chance, reward;
} P4Model;''',
},
'part05.c': {
'P05Equipment': 'typedef struct { int flags, kind, damage, reload_time, cooldown, shots; } P05Equipment;',
'P05Systems': '''typedef union {
    P05Equipment equipment[10];
    struct {
        P05Equipment shield, screen;
        int ams_flags, ams_kind, ams_damage, ams_timer;
        int charge;                     /* anti-missile rounds */
        int ams_heat;
        P05Equipment ecm;
        unsigned flags;                 /* flags of the hologram slot */
        int hologram_kind, hologram_damage;
        int phase_ticks;
        int recovery_ticks;
    } phase;
} P05Systems;''',
'P05Tank': '''typedef struct {
''' + TANK_HEAD + '''    short model, hull, chassis, chassis_damage;
    short class_id, class_damage, armor_type;
    short heading, direction, speed, terrain_limit, current_speed, desired_speed;
    short x, y, row, column;
    short armor, damage, kills;
    unsigned short status;
    P05Equipment weapons[10];
    P05Systems systems;
} P05Tank;''',
'P05Account': '''typedef struct {
    char name[30];
    long score, ruler_score, combat_score;
    long cash;
    short level;
    long income;
    short flags, highest_tank_id;
    char title[30];
    long bank, deposited;
    char reserved5e[0x20];
} P05Account;''',
'P05Map': '''typedef struct {
    short x, y;
    char owner[30], name[30];
    unsigned char cells[450], cell_flags[450];
    short severity, education, hazard;
    short farming_percent, refining_percent, mining_percent;
    short grain_resource, oil_resource, mineral_resource;
    short grain_stock, oil_stock, mineral_stock;
    long population, troops, troop_limit;
    short growth_rate, levy_rate, tax_rate;
    short flags;
} P05Map;''',
'P05User': '''typedef struct {
    short channel;
    char letter;
    unsigned flags;
    int team, target, state;
''' + AIM + '''    int damage_source, countdown, exit_ticks;
    int incoming[10][3], outgoing[10][6];
    P05Account *account;
    P05Map *map;
    P05Tank *tank;
} P05User;''',
'P05Timing': '''typedef struct {
    char other_systems[4][24];          /* the four rows before the hologram */
    char *code, *description;
    int phase_ticks;
    int recovery_ticks;
} P05Timing;''',
# The Worldgroup SDK's struct user, up to the credit rate.
'P05Session': '''typedef struct {
    long flags;
    unsigned long tckrst, tckonl;
    long baud;
    int usrcls;
    int *keys;
    int state, substt, lofstt, usetmr, minut4, countr, pfnacc, nazapc, linlim, lingo, entstt;
    void *cltptr;
    void (*polrou)(void);
    short crdrat;
} P05Session;''',
'P05Record': '''typedef struct {
    short x, y;
    char owner[30];
    char title[30];
    unsigned char cells[450], cell_flags[450];
    short loyalty, education, aggression;
    short farming_percent, refining_percent, mining_percent;
    short grain_resource, oil_resource, mineral_resource;
    short grain_stock, oil_stock, mineral_stock;
    long score;
    long cash;
    long troop_limit;
    short growth_rate, levy_rate, tax_rate, flags;
    short level;
    short guard_percent;
    long guard_troops, army_troops;
    char unknown3fc[8];
} P05Record;''',
'P05WeaponType': '''typedef struct {
    char *name;
    void (*launch)(void);
    ''' + IMPACT + '''
    int ammo_capacity, minimum, reload_time, flight_speed, maximum, flags, blast_damage;
    long price;
} P05WeaponType;''',
'P05TankClass': '''typedef struct {
    char *name;
    int chance, range, scan_range, reliability;
    long price;
} P05TankClass;''',
},
'part06.c': {
'Ct06Slot': 'typedef struct { unsigned flags; int type, busy, reload_time, loading, rounds; } Ct06Slot;',
'Ct06Vehicle': '''typedef struct {
''' + TANK_HEAD + '''    short shield, chassis, type, busy, weapon, weapon_busy, armor, facing;
    short heading, top_speed, terrain_limit, aim, speed, target_x, target_y;
    short row, column, max_health, damage, rating;
    short flags;
    Ct06Slot mounts[10];
    union {
        Ct06Slot systems[10];
        struct {
            Ct06Slot shield, screen, anti_missile;
            unsigned status;            /* flags of the ECM slot */
            int ecm_type, ecm_busy, ecm_reload_time, ecm_loading, ecm_rounds;
            unsigned targeting_flags;   /* flags of the hologram slot */
            int hologram_type, hologram_busy, hologram_timer, hologram_recovery;
            int alternate_facing;
        } state;
    } equipment;
} Ct06Vehicle;''',
'Ct06Player': '''typedef struct {
    short id;
    char marker;
    unsigned flags;
    int encryption_key, turn, command;
    int destination_x, destination_y, destination_row, destination_column;
    int last_attacker, self_destruct_timer, exit_ticks;
    int incoming[10][3], outgoing[10][6];
    long score;
    struct Ct06Map *map;
    Ct06Vehicle *vehicle;
} Ct06Player;''',
'Ct06VehicleType': 'typedef struct { char *name; int terrain_limit, max_speed; long price; } Ct06VehicleType;',
'Ct06Weapon': '''typedef struct {
    char *name;
    int accuracy, range, scan_range, reliability;
    long price;
} Ct06Weapon;''',
'Ct06Armor': 'typedef struct { char *name; int hit_points, resistance; long price; } Ct06Armor;',
'Ct06Chassis': '''typedef struct {
    char *name;
    int weapon_banks, weight_limit, minimum_chassis, cargo_capacity, hit_points;
    int unknown_0e;
    long price;
} Ct06Chassis;''',
'Ct06Shield': 'typedef struct {\n' + MODEL_BODY + '} Ct06Shield;',
'Ct06Gun': '''typedef struct {
    char *name;
    void (*launch)(void);
    ''' + IMPACT + '''
    int ammo_capacity, range, reload_time, flight_speed, blast_radius, flags, blast_damage;
    long price;
} Ct06Gun;''',
'Ct06SystemType': '''typedef struct {
    char *name, *description;
    int max_charge, max_reload, unknown_10;
    long price;
} Ct06SystemType;''',
},
'part07.c': {
'CtEquipment': 'typedef struct { int flags, type, busy, reload_time, load_timer, value; } CtEquipment;',
'CtVehicle07': '''typedef struct {
    char owner[30];
    short model;
    char name[30];
    short drive, armor, engine, engine_damage, fire_control, fire_control_damage, armor_type;
    short heading, wanted_heading, top_speed, terrain_limit, speed, wanted_speed;
    short x, y, row, column;
    short maximum_health, health, kills;
    short flags;
    CtEquipment weapons[10], equipment[10];
} CtVehicle07;''',
'CtActor07': '''typedef struct {
    short channel;
    char letter;
    unsigned flags;
    int encryption_key, target, target_mode;
''' + AIM + '''    int last_attacker, self_destruct_timer, busy;
    CtStock stock[10];
    CtEquipment slots[10];
    struct CtProfile07 *profile;
    struct CtMap07 *map;
    CtVehicle07 *vehicle;
} CtActor07;''',
'CtStockType': '''typedef struct {
    char *name;
    void (*launch)(void);
    ''' + IMPACT + '''
    int ammo_capacity, range, reload_time, unit_size, blast_radius, flags, blast_damage;
    long price;
} CtStockType;''',
'CtMap07': '''typedef struct CtMap07 {
    short x, y;
    char name[30];                      /* the owner's User-ID */
    char province_name[30];
    unsigned char cells[450];
    unsigned char cell_flags[450];
    short loyalty, education, capacity;
    short farming_percent, refining_percent, mining_percent;
    short grain_resource, oil_resource, mineral_resource;
    short grain_stock, oil_stock, mineral_stock;
    long limit;
    long troops, troop_limit;
    short growth_rate, levy_rate, tax_rate, flags;
    short ammunition;
    short guard_percent;
} CtMap07;''',
'CtProfile07': '''typedef struct CtProfile07 {
    char name[30];
    long balance, score, wins, credits;
    short rank;
    long account;
    short flags, highest_tank_id;
    char description[30];
    long purchases;
} CtProfile07;''',
'CtTerrain07': '''typedef struct {
    unsigned char character;
    char *name;
    int property;
    char *color;
} CtTerrain07;''',
'CtEquipmentType': '''typedef struct {
    char *code, *name;
    int max_charge, max_reload, unknown_10;
    long price;
} CtEquipmentType;''',
'CtDriveType': '''typedef struct {
    char *name;
    int weapon_banks, weight_limit, minimum_chassis, cargo_capacity, hit_points;
    int unknown_0e;
    long price;
} CtDriveType;''',
# Rows of both the armor table (hit points, resistance) and the chassis table
# (terrain limit, top speed).
'CtArmorType': 'typedef struct { char *name; int ratings[2]; long price; } CtArmorType;',
'CtFuelType': '''typedef struct {
    char *name;
    int accuracy, range, scan_range, reliability;
    long price;
} CtFuelType;''',
'CtPasswordRecord': '''typedef struct {
    char *name;
    char *description;
    unsigned char digits[100];
} CtPasswordRecord;''',
},
}

# Uses of the renamed members.  Each old name belongs to one structure of its part,
# except where the expression before it is given.
MEMBERS = {
'part01.c': [('', 'field_2e', 'kills'), ('', 'field_34', 'flags'),
             ('', 'field_36', 'highest_tank_id'), ('', 'field_56', 'bank_debt'),
             ('', 'field_5a', 'total_borrowed'), ('', 'field_13', 'last_attacker'),
             ('', 'field_15', 'self_destruct_timer')],
'part02.c': [('', 'unknown62', 'damage_taken'), ('', 'unknown04', 'damage_taken'),
             ('', 'unknown08', 'load_timer'), ('', 'unknown24', 'fire_control')],
'part03.c': [('', 'unknown_15', 'self_destruct_timer'), ('', 'unknown_2e', 'kills'),
             ('', 'unknown_38', 'flags'), ('', 'unknown_64', 'kills'),
             (r'slots\[i\]', 'a', 'type'), (r'slots\[i\]', 'b', 'source'),
             (r'slots\[i\]', 'c', 'distance')],
'part04.c': [('', 'unknown', 'timer')],
'part05.c': [('p05_session', 'state', 'substt'), ('p05_session', 'module', 'crdrat')],
'part07.c': [('', 'unknown_02', 'type'), ('', 'unknown_06', 'reload_time'),
             ('', 'unknown_08', 'load_timer'), ('', 'property_07', 'target'),
             ('', 'property_09', 'target_mode'), ('', 'property_13', 'last_attacker'),
             ('', 'property_36', 'highest_tank_id'), ('', 'property_46', 'fire_control'),
             ('', 'property_4a', 'armor_type'), ('', 'property_50', 'top_speed'),
             ('', 'allocation_a', 'farming_percent'), ('', 'allocation_b', 'refining_percent'),
             ('', 'allocation_c', 'mining_percent'), ('', 'setting_a', 'growth_rate'),
             ('', 'setting_b', 'levy_rate'), ('', 'setting_c', 'tax_rate'),
             ('', 'setting_d', 'guard_percent'), ('', 'setting_amount', 'troop_limit')],
}

# Data symbols.  The options carry the meaning of their INFCTMSG.MSG entry.
GLOBALS = {
    'ct_option_0693': 'ct_give_minimum_balance',      # 17 GIVMBAL
    'ct_option_068f': 'ct_bank_loan_limit',           # 10 BANKMAXB
    'ct_option_068b': 'ct_bank_total_limit',          # 11 BANKTOTB
    'ct_option_0681': 'ct_top_player_count',          # 15 NUMTOP
    'ct_option_0679': 'ct_hunt_range',                # 19 HUNTRANG
    'ct_option_0677': 'ct_hunt_minimum_kills',        # 20 MINKILLS
    'ct_option_0675': 'ct_hunt_in_packs',             # 21 HUNTPACK
    'ct_option_0673': 'ct_hunt_gang_up',              # 22 GANGUP
    'ct_option_0671': 'ct_max_factories',             # 23 MAXFACRY
    'ct_option_066d': 'ct_factory_cost',              # 24 CASH4FAC
    'ct_option_0669': 'ct_capital_cost',              # 25 CASH4CAP
    'ct_option_0667': 'ct_shield_absorption',         # 26 SHIDAM
    'ct_option_0665': 'ct_screen_absorption',         # 27 SCRDAM
    'ct_option_0663': 'ct_ams_intercept_chance',      # 28 SHOOTDWN
    'ct_option_065f': 'ct_use_color',                 # 30 USECOLOR
    'ct_option_36': 'ct_manual_file',                 # 36 DOCRPT
    'ct_no_option36': 'ct_no_manual',
    'token_alloc_a': 'token_farming', 'token_alloc_b': 'token_refining',
    'token_alloc_c': 'token_mining', 'token_setting_a': 'token_growth',
    'token_setting_b': 'token_levy', 'token_setting_c': 'token_tax',
    'token_setting_d': 'token_guard', 'token_flag_a': 'token_formation',
    'token_flag_b': 'token_attack_mode',
}


def definition_span(source, name):
    """Extent of `typedef struct|union ... } name;`."""
    spans = []
    for match in re.finditer(r'typedef\s+(?:struct|union)\b[^{;]*\{', source):
        depth = 0
        for i in range(match.end() - 1, len(source)):
            depth += (source[i] == '{') - (source[i] == '}')
            if depth == 0:
                break
        tail = re.match(r'\}\s*' + name + r'\s*;', source[i:])
        if tail:
            spans.append((match.start(), i + tail.end()))
    if len(spans) != 1:
        raise ValueError('%s: %d definitions' % (name, len(spans)))
    return spans[0]


def name_members(part, source):
    """src/<part> with the structures and member uses named."""
    for base, old, new in MEMBERS.get(part, ()):
        source, count = re.subn('(' + base + r'\s*(?:->|\.)\s*)' + old + r'\b', r'\g<1>' + new, source)
        if not count:
            raise ValueError('%s: no use of %s' % (part, old))
    for name, text in DEFINITIONS.get(part, {}).items():
        start, end = definition_span(source, name)
        source = source[:start] + text + source[end:]
    return source


def name_globals(source):
    """Generated C with the data symbols named (and the alias types made from them)."""
    return re.sub(r'\b(AliasType_)?(' + '|'.join(GLOBALS) + r')\b',
                  lambda m: (m.group(1) or '') + GLOBALS[m.group(2)], source)


# Tables of the module data no single shard declares whole or by its real contents.
# p3_armor and p3_weapon_types start at the second cell of their first row, the
# row's name being a symbol of its own (ct_skills, ct_cloak).
DATA_TABLES = '''
#pragma pack(4)
struct fire_control { int accuracy, range, scan_range, reliability; long price; char *next_name; };
extern struct fire_controls {
    struct fire_control level[4];
    int accuracy, range, scan_range, reliability; long price;
} p3_armor;
struct defense_system { char *name; int max_charge, max_reload, unknown10; long price; char *next_code; };
extern struct defense_systems {
    struct defense_system system[4];
    char *name; int max_charge, max_reload, unknown10; long price;
} p3_weapon_types;
extern struct armor_type { char *name; int hit_points; int resistance; long price; } ct_armors[7];
extern struct chassis_type { char *name; int terrain_limit, max_speed; long price; } armors[5];
extern struct tank_model {
    char *name; int hull, chassis, fire_control, armor; int weapons[10], systems[10];
    long price; int spawn_chance, reward;
} ct_tank_types[14];
#pragma pack()
'''

# What the module storage points at, where the shards disagree on the record or
# the generator cannot see the type.
STORAGE = {
    'void *ct_sessions;': 'struct ct_session *ct_sessions;',
    'void *ct_current;': 'struct ct_session *ct_current;',
    'void *ct_other;': 'struct ct_session *ct_other;',
    'void *ct_log;': 'FILE *ct_log;',
    'void *ct_previous_log[2];': 'FILE *ct_previous_log[2];',
    'void *ct_downloads[256];': 'FILE *ct_downloads[256];',
    'void *p05_command;': 'struct p05_command *p05_command;',
    'unsigned char ct_ad_counter[1] = {0};': 'unsigned char ct_ad_counter = 0;',
}


# The Worldgroup SDK's module block, in place of the inferred cells of ct_module.
MODULE = '''#pragma option -a4
struct module {
    char descrp[25];
    void (*lonrou)(), (*sttrou)(), (*stsrou)(), (*injrou)(), (*lofrou)();
    void (*huprou)(), (*mcurou)(), (*dlarou)(), (*finrou)();
};
#pragma option -a1
'''


def name_module(source):
    source, types = re.subn(r'^struct ct_module_t \{.*\};\n', lambda m: MODULE, source, flags=re.M)
    source, values = re.subn(r'^struct ct_module_t ct_module = \{(?:0, ){7}', 'struct module ct_module = {"", ',
                             source, flags=re.M)
    if (types, values) != (1, 1):
        raise ValueError('ct_module: %d types, %d values' % (types, values))
    return source


def name_storage(source):
    for old, new in STORAGE.items():
        source = source.replace('\n' + old + '\n', '\n' + new + '\n')
    opening = ''
    if 'FILE *' in source:
        opening += '#include <stdio.h>\n'
    for tag in ('ct_session', 'p05_command'):
        if 'struct ' + tag + ' *' in source:
            opening += 'struct ' + tag + ';\n'
    comment, rest = source.split('\n', 1)
    return comment + '\n' + opening + rest


# Strings without a word in them: the terrain colors and the map's right border.
MARKS = {b'\x1b[3%dm' % i: name for i, name in
         ((2, 'green'), (3, 'yellow'), (4, 'blue'), (5, 'magenta'), (6, 'cyan'))}
MARKS[b'\xb3\n'] = 'map_border'


def text_name(blob, taken):
    """A name for an unnamed string from its text; None when the text gives none."""
    words = re.sub(rb'\x1b\[[0-9;]*[A-Za-z]|%-?[0-9.]*l?[a-z]', b' ', blob).decode('latin-1')
    slug = '_'.join(re.findall(r'[A-Za-z0-9]+', words)).lower()[:28].strip('_') or MARKS.get(blob)
    if not slug:
        return None
    name, serial = slug, 1
    while name in taken:
        serial += 1
        name = f'{slug}_{serial}'
    taken.add(name)
    return 'str_' + name


# Shared DOS/NT vocabulary, copied from the DOS gen/names.py FUNCTIONS table.
# Keep this table local: the NT build must not depend on another build tree.
FUNCTION_NAMES = {
    'sub_02_0000': 'init__infct',
    'sub_02_061b': 'module_input',
    'sub_02_0d0f': 'count_user_tanks',
    'sub_02_0dd6': 'list_user_tanks',
    'sub_02_0f60': 'module_logon',
    'sub_02_1067': 'create_account',
    'sub_02_1154': 'reset_session',
    'sub_02_1416': 'module_hangup',
    'sub_02_1555': 'module_delete_user',
    'sub_02_1590': 'module_midnight',
    'sub_02_1a03': 'update_province',
    'sub_02_20fc': 'tax_revenue',
    'sub_02_2141': 'day_of_week',
    'sub_02_215e': 'module_shutdown',
    'sub_02_21b6': 'module_status',
    'sub_02_22ae': 'read_transfer_block',
    'sub_02_2306': 'count_demo_day',
    'sub_03_0000': 'impact_not_a_missile',
    'sub_03_0014': 'cmd_fire',
    'sub_03_0090': 'fire_weapon',
    'sub_03_0473': 'find_target',
    'sub_03_0533': 'fire_direct',
    'sub_03_0a05': 'launch_missile',
    'sub_03_0d71': 'missile_impact',
    'sub_03_0f21': 'nuclear_impact',
    'sub_03_10fb': 'devastate_zone',
    'sub_03_11f6': 'launch_antiradar',
    'sub_03_1394': 'attack_troops',
    'sub_03_1bd5': 'attack_resources',
    'sub_04_0000': 'shop_input',
    'sub_04_0114': 'shop_start',
    'sub_04_026b': 'shop_model',
    'sub_04_0547': 'shop_hull',
    'sub_04_0635': 'can_buy_hull',
    'sub_04_0696': 'install_hull',
    'sub_04_06fd': 'shop_armor',
    'sub_04_07eb': 'can_buy_armor',
    'sub_04_084c': 'install_armor',
    'sub_04_08b1': 'shop_chassis',
    'sub_04_09a4': 'can_buy_chassis',
    'sub_04_0a73': 'install_chassis',
    'sub_04_0ade': 'shop_weapon',
    'sub_04_0c4c': 'can_buy_weapon',
    'sub_04_0d11': 'install_weapon',
    'sub_04_0e06': 'show_weapon_banks',
    'sub_04_0e9e': 'shop_system',
    'sub_04_1031': 'can_buy_system',
    'sub_04_10b6': 'install_system',
    'sub_04_1177': 'shop_fire_control',
    'sub_04_1267': 'can_buy_fire_control',
    'sub_04_12c8': 'install_fire_control',
    'sub_04_12fe': 'shop_tank_name',
    'sub_04_1362': 'save_new_tank',
    'sub_04_14bc': 'create_mechanoid',
    'sub_04_19ba': 'shop_message',
    'sub_04_19d9': 'shop_prompt',
    'sub_05_0000': 'has_prefix',
    'sub_05_0034': 'send_to_all',
    'sub_05_0075': 'send_to_others',
    'sub_05_00c2': 'send_to_channel',
    'sub_05_0107': 'send_to_user',
    'sub_05_0179': 'send_to_province',
    'sub_05_020e': 'send_to_others_in_province',
    'sub_05_02af': 'find_online_user',
    'sub_05_0421': 'format_number',
    'sub_05_0508': 'find_session_by_letter',
    'sub_05_05c7': 'count_hunters',
    'sub_05_062e': 'tank_distance',
    'sub_05_06a8': 'zone_distance',
    'sub_05_072e': 'tank_bearing',
    'sub_05_07a8': 'zone_bearing',
    'sub_05_08d2': 'heading_name',
    'sub_05_0976': 'nearest_heading',
    'sub_05_09d8': 'count_buildings',
    'sub_05_0a1f': 'terrain_cover',
    'sub_05_0a74': 'in_neutral_zone',
    'sub_05_0ac4': 'damage_tank',
    'sub_05_0c0f': 'damage_component',
    'sub_05_0e8f': 'destroy_tank',
    'sub_05_1392': 'victory_text',
    'sub_05_142f': 'load_province',
    'sub_06_0000': 'movement_tick',
    'sub_06_0125': 'turn_tank',
    'sub_06_0188': 'change_speed',
    'sub_06_01e0': 'move_tank',
    'sub_06_056b': 'weapons_tick',
    'sub_06_063f': 'reload_weapons',
    'sub_06_06ed': 'advance_incoming',
    'sub_06_095f': 'advance_outgoing',
    'sub_06_0b5b': 'repair_tick',
    'sub_06_0c5a': 'repair_tank',
    'sub_06_1201': 'run_antimissile',
    'sub_06_1356': 'run_hologram',
    'sub_06_145f': 'count_down_self_destruct',
    'sub_06_14d0': 'mechanoid_tick',
    'sub_06_1580': 'run_mechanoid',
    'sub_06_1bdd': 'ground_forces_tick',
    'sub_06_1cd5': 'ground_forces_fire',
    'sub_07_0000': 'find_command',
    'sub_07_00ff': 'game_input',
    'sub_07_0218': 'cmd_help',
    'sub_07_02c6': 'cmd_quit',
    'sub_07_03c4': 'cmd_top',
    'sub_07_04a6': 'cmd_name',
    'sub_07_0744': 'cmd_give',
    'sub_07_09a6': 'cmd_bank',
    'sub_07_0b60': 'bank_borrow',
    'sub_07_0c89': 'bank_repay',
    'sub_07_0d85': 'cmd_report',
    'sub_07_0eaf': 'list_provinces',
    'sub_07_0fef': 'cmd_self_destruct',
    'sub_07_1121': 'cmd_send',
    'sub_07_12c2': 'cmd_encrypt',
    'sub_07_136c': 'cmd_silence',
    'sub_07_139b': 'cmd_who',
    'sub_07_1459': 'cmd_velocity',
    'sub_07_15ce': 'cmd_heading',
    'sub_07_1809': 'cmd_jump',
    'sub_07_18cc': 'cmd_map',
    'sub_07_1c74': 'cmd_survey',
    'sub_07_2340': 'rating_text',
    'sub_07_239a': 'percent_text',
    'sub_07_23e5': 'quantity_text',
    'sub_07_24c5': 'cmd_target',
    'sub_07_261d': 'target_tank',
    'sub_07_278e': 'target_bearing',
    'sub_07_27ff': 'target_zone',
    'sub_07_2a83': 'target_troops',
    'sub_07_2d69': 'target_resources',
    'sub_07_3033': 'describe_defenders',
    'sub_07_31fb': 'cmd_sight',
    'sub_07_33bb': 'cmd_scan',
    'sub_07_3784': 'cmd_long_range_scan',
    'sub_07_38ae': 'cmd_short_range_scan',
    'sub_07_399c': 'draw_short_range_scan',
    'sub_07_3b82': 'cmd_display',
    'sub_07_3d8b': 'cmd_fire_control_report',
    'sub_07_40fd': 'cmd_damage_report',
    'sub_07_44ac': 'damage_text',
    'sub_07_4506': 'heat_text',
    'sub_07_456f': 'cmd_incoming_report',
    'sub_07_462a': 'cmd_helm',
    'sub_07_487f': 'cmd_repair',
    'sub_07_4a10': 'cmd_load',
    'sub_07_4c0f': 'cmd_list',
    'sub_07_4cac': 'cmd_add',
    'sub_07_4fa5': 'cmd_drop',
    'sub_07_508e': 'cmd_build',
    'sub_07_55b1': 'cmd_remove',
    'sub_07_57fb': 'cmd_set',
    'sub_07_5cad': 'cmd_ecm',
    'sub_07_5e50': 'cmd_antimissile',
    'sub_07_5f60': 'cmd_hologram',
    'sub_07_60ad': 'cmd_shield',
    'sub_07_619a': 'cmd_screen',
    'sub_07_6287': 'cmd_debug',
    'sub_07_655a': 'debug_tank',
    'sub_07_69b1': 'select_province_db',
    'sub_07_69d0': 'cmd_sysop_set',
    'ct_flush_all': 'send_to_all',
    'ct_flush_others': 'send_to_others',
    'ct_terrain_property': 'terrain_cover',
    'ct_at_target': 'in_neutral_zone',
    'ct_condition': 'percent_text',
    'sub_004032C4': 'send_nation_report',
}

# Shard-local names for the same code addresses. Resolve these before C emission.
FUNCTION_NAMES.update({
    'ct06_bearing': 'tank_bearing',
    'ct06_calculate': 'tax_revenue',
    'ct06_direction': 'nearest_heading',
    'ct06_direction_name': 'heading_name',
    'ct06_distance': 'tank_distance',
    'ct06_duration': 'damage_text',
    'ct06_find': 'find_session_by_letter',
    'ct06_flush': 'send_to_channel',
    'ct06_notify': 'send_to_user',
    'ct06_number': 'format_number',
    'ct06_system_description': 'heat_text',
    'ct_buy_armor': 'install_armor',
    'ct_buy_drive': 'install_hull',
    'ct_buy_engine': 'install_chassis',
    'ct_buy_equipment': 'install_system',
    'ct_buy_fuel': 'install_fire_control',
    'ct_buy_weapon': 'install_weapon',
    'ct_can_armor': 'can_buy_armor',
    'ct_can_drive': 'can_buy_hull',
    'ct_can_engine': 'can_buy_chassis',
    'ct_can_equipment': 'can_buy_system',
    'ct_can_fuel': 'can_buy_fire_control',
    'ct_can_weapon': 'can_buy_weapon',
    'ct_command': 'shop_input',
    'ct_count_sites': 'count_buildings',
    'ct_damage': 'damage_tank',
    'ct_enter_world': 'cmd_map',
    'ct_format_amount': 'format_number',
    'ct_format_long': 'format_number',
    'ct_heading': 'heading_name',
    'ct_initialize_bot': 'create_mechanoid',
    'ct_play': 'game_input',
    'ct_point_distance': 'zone_distance',
    'ct_send': 'send_to_channel',
    'ct_send_location': 'send_to_others_in_province',
    'ct_show_scores': 'cmd_top',
    'ct_tank_bearing': 'tank_bearing',
    'ct_tank_distance': 'tank_distance',
    'ct_tick_060000': 'movement_tick',
    'ct_tick_06056b': 'weapons_tick',
    'ct_tick_060b5b': 'repair_tick',
    'ct_tick_0614d0': 'mechanoid_tick',
    'ct_tick_061bdd': 'ground_forces_tick',
    'p05_bearing': 'tank_bearing',
    'p05_damage': 'damage_component',
    'p05_destroy': 'destroy_tank',
    'p05_direction': 'nearest_heading',
    'p05_distance': 'tank_distance',
    'p05_find': 'find_online_user',
    'p05_fire': 'fire_weapon',
    'p05_flush': 'send_to_channel',
    'p05_number': 'format_number',
    'p05_prefix': 'has_prefix',
    'p05_relation': 'count_hunters',
    'p05_step': 'find_target',
    'p4_flush': 'send_to_channel',
    'p4_remove_npc': 'create_mechanoid',
    'p4_send_others': 'send_to_others_in_province',
    'p4_special_tick': 'run_hologram',
    'p4_timer_tick': 'count_down_self_destruct',
})

# The three matching activation entry points share the DOS vocabulary too.
FUNCTION_NAMES.update({'ct_validate_module': 'check_activation',
                       'ct_derive_key': 'decode_activation',
                       'ct_find_code': 'find_activation',
                       'sub_08_0000': 'check_activation',
                       'sub_08_005e': 'decode_activation',
                       'sub_08_00b4': 'find_activation'})

FUNCTION_DESCRIPTIONS = {
    'shop_input': 'Dispatch the current tank outfitting prompt.',
    'shop_start': 'Start outfitting a tank.',
    'shop_model': 'Choose a stock tank model or a custom build.',
    'shop_hull': 'Choose the hull for this tank.',
    'shop_armor': 'Choose the armor for this hull.',
    'shop_chassis': 'Choose the chassis for this tank.',
    'shop_weapon': 'Choose a weapon and its bank.',
    'shop_system': 'Choose a defense system.',
    'shop_fire_control': 'Choose the fire control equipment.',
    'shop_tank_name': 'Read the new tank name.',
    'save_new_tank': 'Save the finished tank and charge the account.',
    'create_mechanoid': 'Fit out a mechanoid from its model.',
    'show_weapon_banks': 'List the weapons fitted to this hull.',
    'shop_message': 'Print the current outfitting message.',
    'shop_prompt': 'Print the next outfitting prompt.',
    'cmd_help': 'Show command help.',
    'cmd_quit': 'Leave the game when the combat timer permits it.',
    'cmd_top': 'List the leading accounts.',
    'cmd_name': 'Name the selected tank, province or nation.',
    'cmd_give': 'Transfer cash to another account.',
    'cmd_bank': 'Show the bank balance or dispatch a loan request.',
    'cmd_report': 'Download a saved report.',
    'cmd_self_destruct': 'Start or cancel the self destruct countdown.',
    'cmd_send': 'Send a radio message.',
    'cmd_encrypt': 'Set the radio encryption key.',
    'cmd_silence': 'Toggle radio silence.',
    'cmd_who': 'List the players in the game.',
    'cmd_velocity': 'Set the requested tank speed.',
    'cmd_heading': 'Set the requested tank heading.',
    'cmd_jump': 'Move the map display to another province.',
    'cmd_map': 'Draw the province map.',
    'cmd_survey': 'Report a province and its economy.',
    'cmd_target': 'Select a tank, bearing, zone or ground target.',
    'cmd_sight': 'Report the current line of sight.',
    'cmd_scan': 'Dispatch a short or long range scan.',
    'cmd_long_range_scan': 'Scan the neighboring provinces.',
    'cmd_short_range_scan': 'Scan the current province.',
    'cmd_display': 'Choose the map display mode.',
    'cmd_fire_control_report': 'Report the weapons and current firing solution.',
    'cmd_damage_report': 'Report damage to the tank and its equipment.',
    'cmd_incoming_report': 'Report incoming missiles.',
    'cmd_helm': 'Report the tank heading, speed and position.',
    'cmd_repair': 'Start repairs on damaged equipment.',
    'cmd_load': 'Load or recharge a weapon bank.',
    'cmd_list': 'List equipment available in the factory.',
    'cmd_add': 'Buy and fit equipment in the factory.',
    'cmd_drop': 'Remove fitted equipment.',
    'cmd_build': 'Build a capital or factory in this zone.',
    'cmd_remove': 'Remove the capital or factory in this zone.',
    'cmd_set': 'Set province production, taxation and troop orders.',
    'cmd_ecm': 'Control electronic countermeasures.',
    'cmd_antimissile': 'Control the anti-missile system.',
    'cmd_hologram': 'Control the hologram system.',
    'cmd_shield': 'Control the shield.',
    'cmd_screen': 'Control the defensive screen.',
    'cmd_debug': 'Dispatch the sysop record dump.',
    'cmd_sysop_set': 'Apply a sysop province setting.',
    'check_activation': 'Check the supplied module activation.',
    'decode_activation': 'Decode the selected activation record.',
    'find_activation': 'Find the activation record for this module.',
}
