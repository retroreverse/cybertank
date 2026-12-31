/* Recovered NT registration lookup and key comparison. */
#include <string.h>
typedef struct CtCodeRow {
    char * /* +0x00 */ module;    /* Module */
    char * /* +0x04 */ description; /* Description */
    char /* +0x08 */ matrix[10][10]; /* Matrix */
} CtCodeRow;
extern char ct_code_strings[];    /* Code strings */
extern char ct_code_text_006[];   /* Text pool offset 0x006 */
extern char ct_code_text_012[];   /* Text pool offset 0x012 */
extern char ct_code_text_018[];   /* Text pool offset 0x018 */
extern char ct_code_text_01e[];   /* Text pool offset 0x01E */
extern char ct_code_text_024[];   /* Text pool offset 0x024 */
extern char ct_code_text_02e[];   /* Text pool offset 0x02E */
extern char ct_code_text_035[];   /* Text pool offset 0x035 */
extern char ct_code_text_040[];   /* Text pool offset 0x040 */
extern char ct_code_text_046[];   /* Text pool offset 0x046 */
extern char ct_code_text_053[];   /* Text pool offset 0x053 */
extern char ct_code_text_059[];   /* Text pool offset 0x059 */
extern char ct_code_text_065[];   /* Text pool offset 0x065 */
extern char ct_code_text_06b[];   /* Text pool offset 0x06B */
extern char ct_code_text_074[];   /* Text pool offset 0x074 */
extern char ct_code_text_07a[];   /* Text pool offset 0x07A */
extern char ct_code_text_085[];   /* Text pool offset 0x085 */
extern char ct_code_text_08b[];   /* Text pool offset 0x08B */
extern char ct_code_text_097[];   /* Text pool offset 0x097 */
extern char ct_code_text_09d[];   /* Text pool offset 0x09D */
extern char ct_code_text_0ae[];   /* Text pool offset 0x0AE */
extern char ct_code_text_0b4[];   /* Text pool offset 0x0B4 */
extern char ct_code_text_0be[];   /* Text pool offset 0x0BE */
extern char ct_code_text_0c4[];   /* Text pool offset 0x0C4 */
extern char ct_code_text_0cf[];   /* Text pool offset 0x0CF */
extern char ct_code_text_0d5[];   /* Text pool offset 0x0D5 */
extern char ct_code_text_0e1[];   /* Text pool offset 0x0E1 */
extern char ct_code_text_0e7[];   /* Text pool offset 0x0E7 */
extern char ct_code_text_0ee[];   /* Text pool offset 0x0EE */
extern char ct_code_text_0f4[];   /* Text pool offset 0x0F4 */
extern char ct_code_text_0fd[];   /* Text pool offset 0x0FD */
extern char ct_code_text_103[];   /* Text pool offset 0x103 */
extern char ct_code_text_113[];   /* Text pool offset 0x113 */
extern char ct_code_text_119[];   /* Text pool offset 0x119 */
extern char ct_code_text_11f[];   /* Text pool offset 0x11F */
extern char ct_code_text_130[];   /* Text pool offset 0x130 */
extern char ct_code_text_136[];   /* Text pool offset 0x136 */
extern char ct_code_text_140[];   /* Text pool offset 0x140 */
extern char ct_code_text_146[];   /* Text pool offset 0x146 */
CtCodeRow ct_code_rows[20] = {    /* Code rows */
    {ct_code_strings, ct_code_text_006,
     {"E36984K9AI", "S9R4G1UA85", "475F7UA68P", "1A3D4G6H7J", "735H8D31S9",
      "7EI2C8B5TK", "8T6N3LJH42", "86TE35HU53", "8L9J8F4D1A", "AEI7O3U135"}},
    {ct_code_text_012, ct_code_text_018,
     {"FG73K4K3AH", "H942GMPA45", "27TK7SA63P", "3K2K4B6H5J", "52KH8A3RS9",
      "3LM2C8G5TJ", "4T3NJLKQ42", "Q6ZE75EUT3", "TL9E8N4C7A", "7ES7W3UP35"}},
    {ct_code_text_01e, ct_code_text_024,
     {"B4HG3Y6VK2", "J84527HWY9", "T8LHK59PE7", "274P7I5W2J", "8B0FN5Y423",
      "2GB5J9M028", "T7YKD747KA", "K499JV3K72", "74XZ76KPA4", "B62K4J1AWU"}},
    {ct_code_text_02e, ct_code_text_035,
     {"A4KP5R5WH2", "K6564S3P71", "M769P4E547", "T53E6D2MGL", "9B3MEG6DF3",
      "T3M5K732E8", "6K48G73MEB", "345KNT3LN1", "74KP529BA2", "H8T47T2BC9"}},
    {ct_code_text_040, ct_code_text_046,
     {"7485K34E9P", "849PLE7345", "KF8345FSDA", "38D4D37STP", "STR83561NL",
      "EGBDF23458", "FINE31485W", "IF7343S2RS", "2S6T8R3NG4", "63TE94M5N6"}},
    {ct_code_text_053, ct_code_text_059,
     {"925EM355GB", "6TB374MPYX", "BP268Z3ST7", "S5TYLK275P", "KDQ3D6UH22",
      "J55FL8W2MB", "KB5DJI6ECT", "7W486ESJTP", "T5FG3JD2W7", "65KL48K6TS"}},
    {ct_code_text_065, ct_code_text_06b,
     {"43J21KBEST", "S8T5R9N2G1", "8S2T4R3N9G", "T3JSE2781Q", "HL6F48VY35",
      "J16F59R3N4", "KB5E3J9EW2", "2X395D7KSA", "L2G15KW1R2", "95KE31S754"}},
    {ct_code_text_074, ct_code_text_07a,
     {"34TS2lGEST", "P6T3R5N3GH", "6S3THR2N9G", "P6JSJ2761A", "K28F48YY35",
      "L37H59R2K4", "JE5EKJNE52", "4H93JDYLSA", "5KTR5K8122", "5HK23167T4"}},
    {ct_code_text_085, ct_code_text_08b,
     {"2HJ73KE3BY", "XBF7JGX5A5", "S3T1T93CLK", "E4621DLE2F", "53YW8CE4LG",
      "GL3P7MD49J", "D9LM362BKJ", "BW4G28BHEW", "K3264J8BA5", "L54FK74823"}},
    {ct_code_text_097, ct_code_text_09d,
     {"4HJ15KG3B2", "SC4193CLA5", "T6S3793BGC", "E3471FTS2S", "535678453G",
      "EF245LD59I", "T1437PRNTL", "ASD372D9ES", "921LFK53A1", "F74RG42E37"}},
    {ct_code_text_0ae, ct_code_text_0b4,
     {"4HJ13KG5C7", "9R7UI2LE42", "T6S5W42CMD", "Q3852GSI3S", "53R956W7UG",
      "7RK249F13G", "FM2Q8LD59I", "C0LN287ATJ", "ASDF37DIEW", "Y74RG74D28"}},
    {ct_code_text_0be, ct_code_text_0c4,
     {"M62DKMQ22F", "8MDAWJ6ECW", "3W294D7JWE", "EFG9HJD6W1", "J42F3KR6BS",
      "WQ78E47S4B", "B2J4T8N3LT", "T6S4F2J9K2", "2KP2VT5A32", "PB83J5FWTS"}},
    {ct_code_text_0cf, ct_code_text_0d5,
     {"I73FJPQ45G", "GH39WH2E4H", "4GP3H97A52", "63KW34TMKP", "PLE876C3B5",
      "M8LT27QJWI", "RE2Q6L9543", "5K4MI62L2R", "X54YQEK837", "82K48MA4SD"}},
    {ct_code_text_0e1, ct_code_text_0e7,
     {"K82ETSM23G", "B537SR3FKD", "D8A24STKL7", "3KP8QK278J", "LTP5942CG3",
      "ZTL39D863G", "L5SK87353Y", "3R7929K3SA", "AB4FES6729", "2347GU6MNA"}},
    {ct_code_text_0ee, ct_code_text_0f4,
     {"7463k269FG", "GTRK42P964", "9HTW25PKSB", "A5PY734HBK", "DJ592KFGPQ",
      "XTS482HGK9", "EH47KCD82Z", "ZW3852KLBS", "59HK2DT5L2", "B6H7K9L36P"}},
    {ct_code_text_0fd, ct_code_text_103,
     {"6394L25F6J", "763FAU6254", "JG7434KTDB", "47E3F28PRC", "CAB72639ML",
      "FHCEK36958", "GJMF92475W", "KSRT73G9RS", "3YCBDK3NL2", "52STG3N8P6"}},
    {ct_code_text_113, ct_code_text_046,
     {"7485K34E9P", "849PLE7345", "KF8345FSDA", "38D4D37STP", "STR83561NL",
      "EGBDF23458", "FINE31485W", "IF7343S2RS", "2S6T8R3NG4", "63TE94M5N6"}},
    {ct_code_text_119, ct_code_text_11f,
     {"KLT74D238G", "JW53MC843K", "L4DST38237", "JULIET0914", "PAUL121694",
      "ER96I2C784", "LU3D9A7H83", "K7G5F3S6B9", "3S5F8CNM62", "DYNR27GAPD"}},
    {ct_code_text_130, ct_code_text_136,
     {"8572YRT3DA", "AD37HCE662", "LG5F3PT28B", "SZ45Y7T9P2", "3T8J5F3S7K",
      "T4K37G5YAS", "T9M7C4B2A8", "2R5HM87H3S", "T3R4J7S2M3", "7K5G8SL4A2"}},
    {ct_code_text_140, ct_code_text_146,
     {"G632T5N15G", "T542SR8F3K", "95R2KST347", "3KJ82R4685", "S4N56324C3",
      "T5L39DJ63S", "E87K424S31", "GR5964D23R", "7325EJ5426", "632YG36RND"}},
};
extern char ct_code_strings[];    /* Code strings */
extern char ct_code_text_006[];   /* Text pool offset 0x006 */
extern char ct_code_text_012[];   /* Text pool offset 0x012 */
extern char ct_code_text_018[];   /* Text pool offset 0x018 */
extern char ct_code_text_01e[];   /* Text pool offset 0x01E */
extern char ct_code_text_024[];   /* Text pool offset 0x024 */
extern char ct_code_text_02e[];   /* Text pool offset 0x02E */
extern char ct_code_text_035[];   /* Text pool offset 0x035 */
extern char ct_code_text_040[];   /* Text pool offset 0x040 */
extern char ct_code_text_046[];   /* Text pool offset 0x046 */
extern char ct_code_text_053[];   /* Text pool offset 0x053 */
extern char ct_code_text_059[];   /* Text pool offset 0x059 */
extern char ct_code_text_065[];   /* Text pool offset 0x065 */
extern char ct_code_text_06b[];   /* Text pool offset 0x06B */
extern char ct_code_text_074[];   /* Text pool offset 0x074 */
extern char ct_code_text_07a[];   /* Text pool offset 0x07A */
extern char ct_code_text_085[];   /* Text pool offset 0x085 */
extern char ct_code_text_08b[];   /* Text pool offset 0x08B */
extern char ct_code_text_097[];   /* Text pool offset 0x097 */
extern char ct_code_text_09d[];   /* Text pool offset 0x09D */
extern char ct_code_text_0ae[];   /* Text pool offset 0x0AE */
extern char ct_code_text_0b4[];   /* Text pool offset 0x0B4 */
extern char ct_code_text_0be[];   /* Text pool offset 0x0BE */
extern char ct_code_text_0c4[];   /* Text pool offset 0x0C4 */
extern char ct_code_text_0cf[];   /* Text pool offset 0x0CF */
extern char ct_code_text_0d5[];   /* Text pool offset 0x0D5 */
extern char ct_code_text_0e1[];   /* Text pool offset 0x0E1 */
extern char ct_code_text_0e7[];   /* Text pool offset 0x0E7 */
extern char ct_code_text_0ee[];   /* Text pool offset 0x0EE */
extern char ct_code_text_0f4[];   /* Text pool offset 0x0F4 */
extern char ct_code_text_0fd[];   /* Text pool offset 0x0FD */
extern char ct_code_text_103[];   /* Text pool offset 0x103 */
extern char ct_code_text_113[];   /* Text pool offset 0x113 */
extern char ct_code_text_119[];   /* Text pool offset 0x119 */
extern char ct_code_text_11f[];   /* Text pool offset 0x11F */
extern char ct_code_text_130[];   /* Text pool offset 0x130 */
extern char ct_code_text_136[];   /* Text pool offset 0x136 */
extern char ct_code_text_140[];   /* Text pool offset 0x140 */
extern char ct_code_text_146[];   /* Text pool offset 0x146 */

char ct_code_strings[] = "INFBB"; /* Code strings */
char ct_code_text_006[] = "Big Brother"; /* Text pool offset 0x006 */
char ct_code_text_012[] = "INFBG"; /* Text pool offset 0x012 */
char ct_code_text_018[] = "Bingo"; /* Text pool offset 0x018 */
char ct_code_text_01e[] = "INFCT"; /* Text pool offset 0x01E */
char ct_code_text_024[] = "Cybertank"; /* Text pool offset 0x024 */
char ct_code_text_02e[] = "INFDOC"; /* Text pool offset 0x02E */
char ct_code_text_035[] = "The Doctor"; /* Text pool offset 0x035 */
char ct_code_text_040[] = "INFFM"; /* Text pool offset 0x040 */
char ct_code_text_046[] = "Form Manager"; /* Text pool offset 0x046 */
char ct_code_text_053[] = "INFFS"; /* Text pool offset 0x053 */
char ct_code_text_059[] = "Flower Shop"; /* Text pool offset 0x059 */
char ct_code_text_065[] = "INFIB"; /* Text pool offset 0x065 */
char ct_code_text_06b[] = "Infibase"; /* Text pool offset 0x06B */
char ct_code_text_074[] = "INFMJ"; /* Text pool offset 0x074 */
char ct_code_text_07a[] = "Major Jail"; /* Text pool offset 0x07A */
char ct_code_text_085[] = "INFRM"; /* Text pool offset 0x085 */
char ct_code_text_08b[] = "Ringmasters"; /* Text pool offset 0x08B */
char ct_code_text_097[] = "INFUC"; /* Text pool offset 0x097 */
char ct_code_text_09d[] = "User Commissions"; /* Text pool offset 0x09D */
char ct_code_text_0ae[] = "INFWW"; /* Text pool offset 0x0AE */
char ct_code_text_0b4[] = "Who's Who"; /* Text pool offset 0x0B4 */
char ct_code_text_0be[] = "JABFF"; /* Text pool offset 0x0BE */
char ct_code_text_0c4[] = "Food Fight"; /* Text pool offset 0x0C4 */
char ct_code_text_0cf[] = "JABGF"; /* Text pool offset 0x0CF */
char ct_code_text_0d5[] = "Gun Fighter"; /* Text pool offset 0x0D5 */
char ct_code_text_0e1[] = "JABTT"; /* Text pool offset 0x0E1 */
char ct_code_text_0e7[] = "Trivia"; /* Text pool offset 0x0E7 */
char ct_code_text_0ee[] = "PALCE"; /* Text pool offset 0x0EE */
char ct_code_text_0f4[] = "Socrates"; /* Text pool offset 0x0F4 */
char ct_code_text_0fd[] = "PALDV"; /* Text pool offset 0x0FD */
char ct_code_text_103[] = "Document Viewer"; /* Text pool offset 0x103 */
char ct_code_text_113[] = "PALFM"; /* Text pool offset 0x113 */
char ct_code_text_119[] = "PALOP"; /* Text pool offset 0x119 */
char ct_code_text_11f[] = "Online Publisher"; /* Text pool offset 0x11F */
char ct_code_text_130[] = "PALPB"; /* Text pool offset 0x130 */
char ct_code_text_136[] = "PowerBase"; /* Text pool offset 0x136 */
char ct_code_text_140[] = "UTSNM"; /* Text pool offset 0x140 */
char ct_code_text_146[18] = "Gas Nominations"; /* Text pool offset 0x146 */
extern __declspec(dllimport) char bturno[]; /* Bturno */

char ct_derived_key[9];           /* Derived key */
CtCodeRow ct_code_row;            /* Code row */
CtCodeRow *ct_found_row;          /* Found row */

static char *decode_activation(char *row, const char *number);
static CtCodeRow *find_activation(const char *module, CtCodeRow *rows, int count);

/* Check the supplied module activation.
 */
int check_activation(char *module, char *key)
{
    if ((ct_found_row = find_activation(module, ct_code_rows, 20)) != 0) {
        if (!strnicmp(key, decode_activation((char *)ct_found_row, bturno), 8))
            return 1;
        return 0;
    }
    return 0;
}

/* Decode the selected activation record.
 */
static char *decode_activation(char *row, const char *number)
{
    int column = (unsigned char)number[7] - '0'; /* Column */
    int i;
    for (i = 0; i < 8; ++i) {
        unsigned int digit = (unsigned char)number[i] - '0'; /* Digit */
        ct_derived_key[i] = (row + 10 * column)[digit + 8];
    }
    ct_derived_key[8] = 0;
    return ct_derived_key;
}

/* Look up the module's registration entry. */
static CtCodeRow *find_activation(const char *module, CtCodeRow *rows, int count)
{
    CtCodeRow *left = rows;       /* Left */
    CtCodeRow *right = rows + count - 1; /* Right */
    while (left <= right) {
        CtCodeRow *middle = left + (right - left) / 2; /* Middle */
        int comparison;           /* Result from strcmp */
        if ((comparison = strcmp(module, middle->module)) < 0) {
            if (middle == left)
                break;
            right = middle - 1;
        } else if (comparison > 0) {
            if (middle == right)
                break;
            left = middle + 1;
        } else {
            return middle;
        }
    }
    return 0;
}
