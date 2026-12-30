/* Recovered NT registration lookup and key comparison. */
#include <string.h>
typedef struct CtCodeRow {
    char * /* +0x00 */ module;
    char * /* +0x04 */ description;
    char /* +0x08 */ matrix[10][10];
} CtCodeRow;
extern char ct_code_strings[];
extern char ct_code_text_006[];
extern char ct_code_text_012[];
extern char ct_code_text_018[];
extern char ct_code_text_01e[];
extern char ct_code_text_024[];
extern char ct_code_text_02e[];
extern char ct_code_text_035[];
extern char ct_code_text_040[];
extern char ct_code_text_046[];
extern char ct_code_text_053[];
extern char ct_code_text_059[];
extern char ct_code_text_065[];
extern char ct_code_text_06b[];
extern char ct_code_text_074[];
extern char ct_code_text_07a[];
extern char ct_code_text_085[];
extern char ct_code_text_08b[];
extern char ct_code_text_097[];
extern char ct_code_text_09d[];
extern char ct_code_text_0ae[];
extern char ct_code_text_0b4[];
extern char ct_code_text_0be[];
extern char ct_code_text_0c4[];
extern char ct_code_text_0cf[];
extern char ct_code_text_0d5[];
extern char ct_code_text_0e1[];
extern char ct_code_text_0e7[];
extern char ct_code_text_0ee[];
extern char ct_code_text_0f4[];
extern char ct_code_text_0fd[];
extern char ct_code_text_103[];
extern char ct_code_text_113[];
extern char ct_code_text_119[];
extern char ct_code_text_11f[];
extern char ct_code_text_130[];
extern char ct_code_text_136[];
extern char ct_code_text_140[];
extern char ct_code_text_146[];
CtCodeRow ct_code_rows[20] = {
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
extern char ct_code_strings[];
extern char ct_code_text_006[];
extern char ct_code_text_012[];
extern char ct_code_text_018[];
extern char ct_code_text_01e[];
extern char ct_code_text_024[];
extern char ct_code_text_02e[];
extern char ct_code_text_035[];
extern char ct_code_text_040[];
extern char ct_code_text_046[];
extern char ct_code_text_053[];
extern char ct_code_text_059[];
extern char ct_code_text_065[];
extern char ct_code_text_06b[];
extern char ct_code_text_074[];
extern char ct_code_text_07a[];
extern char ct_code_text_085[];
extern char ct_code_text_08b[];
extern char ct_code_text_097[];
extern char ct_code_text_09d[];
extern char ct_code_text_0ae[];
extern char ct_code_text_0b4[];
extern char ct_code_text_0be[];
extern char ct_code_text_0c4[];
extern char ct_code_text_0cf[];
extern char ct_code_text_0d5[];
extern char ct_code_text_0e1[];
extern char ct_code_text_0e7[];
extern char ct_code_text_0ee[];
extern char ct_code_text_0f4[];
extern char ct_code_text_0fd[];
extern char ct_code_text_103[];
extern char ct_code_text_113[];
extern char ct_code_text_119[];
extern char ct_code_text_11f[];
extern char ct_code_text_130[];
extern char ct_code_text_136[];
extern char ct_code_text_140[];
extern char ct_code_text_146[];

char ct_code_strings[] = "INFBB";
char ct_code_text_006[] = "Big Brother";
char ct_code_text_012[] = "INFBG";
char ct_code_text_018[] = "Bingo";
char ct_code_text_01e[] = "INFCT";
char ct_code_text_024[] = "Cybertank";
char ct_code_text_02e[] = "INFDOC";
char ct_code_text_035[] = "The Doctor";
char ct_code_text_040[] = "INFFM";
char ct_code_text_046[] = "Form Manager";
char ct_code_text_053[] = "INFFS";
char ct_code_text_059[] = "Flower Shop";
char ct_code_text_065[] = "INFIB";
char ct_code_text_06b[] = "Infibase";
char ct_code_text_074[] = "INFMJ";
char ct_code_text_07a[] = "Major Jail";
char ct_code_text_085[] = "INFRM";
char ct_code_text_08b[] = "Ringmasters";
char ct_code_text_097[] = "INFUC";
char ct_code_text_09d[] = "User Commissions";
char ct_code_text_0ae[] = "INFWW";
char ct_code_text_0b4[] = "Who's Who";
char ct_code_text_0be[] = "JABFF";
char ct_code_text_0c4[] = "Food Fight";
char ct_code_text_0cf[] = "JABGF";
char ct_code_text_0d5[] = "Gun Fighter";
char ct_code_text_0e1[] = "JABTT";
char ct_code_text_0e7[] = "Trivia";
char ct_code_text_0ee[] = "PALCE";
char ct_code_text_0f4[] = "Socrates";
char ct_code_text_0fd[] = "PALDV";
char ct_code_text_103[] = "Document Viewer";
char ct_code_text_113[] = "PALFM";
char ct_code_text_119[] = "PALOP";
char ct_code_text_11f[] = "Online Publisher";
char ct_code_text_130[] = "PALPB";
char ct_code_text_136[] = "PowerBase";
char ct_code_text_140[] = "UTSNM";
char ct_code_text_146[18] = "Gas Nominations";
extern __declspec(dllimport) char bturno[];

char ct_derived_key[9];
CtCodeRow ct_code_row;
CtCodeRow *ct_found_row;

static char *decode_activation(char *row, const char *number);
static CtCodeRow *find_activation(const char *module, CtCodeRow *rows, int count);

/* Check the supplied module activation.
 * Original address: 0x0040E8E0.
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
 * Original address: 0x0040E933.
 */
static char *decode_activation(char *row, const char *number)
{
    int column = (unsigned char)number[7] - '0';
    int i;
    for (i = 0; i < 8; ++i) {
        unsigned int digit = (unsigned char)number[i] - '0';
        ct_derived_key[i] = (row + 10 * column)[digit + 8];
    }
    ct_derived_key[8] = 0;
    return ct_derived_key;
}

static CtCodeRow *find_activation(const char *module, CtCodeRow *rows, int count)
{
    CtCodeRow *left = rows;
    CtCodeRow *right = rows + count - 1;
    while (left <= right) {
        CtCodeRow *middle = left + (right - left) / 2;
        int comparison;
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
