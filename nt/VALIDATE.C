/* Recovered NT registration lookup and key comparison. */
#include <string.h>
#pragma codeseg CT_VALIDATE

typedef struct CtCodeRow {
    char * /* +0x00 */ module;
    char * /* +0x04 */ description;
    char /* +0x08 */ matrix[10][10];
} CtCodeRow;

extern CtCodeRow ct_code_rows[20];
extern __declspec(dllimport) char bturno[];

char ct_derived_key[9];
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
