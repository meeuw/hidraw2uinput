/**
 *
 * This file is part of hidraw2uinput.
 *
 * hidraw2uinput is free software: you can redistribute it and/or modify it under the terms of the GNU General Public License
 * as published by the Free Software Foundation, either version 3 of the License, or (at your option) any later version.
 *
 * Foobar is distributed in the hope that it will be useful, but WITHOUT ANY WARRANTY; without even the implied warranty
 * of MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE. See the GNU General Public License for more details.
 * You should have received a copy of the GNU General Public License along with Foobar. If not, see <https://www.gnu.org/licenses/>.
 *
 */

#include "config.h"
#include <linux/uinput.h>
#include <ctype.h>
#include <string.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include "hidraw2uinput.h"


struct type_code {
    int type;
    int code;
};

char *trim(char *str) {
    while (isspace(*str)) str++;
    char *end = str + strlen(str) - 1;
    while (end > str && isspace(*end)) *end-- = '\0';
    return str;
}

/**
 *
 * Translate four bytes ecode to input-event-code, so we can have a nice switch statement here.
 *
 */
struct type_code str_to_ecode(char *s) {
    switch (*(uint32_t*)s) {
        case STR_TO_INT32('K', 'E', 'S', 'C'): return (struct type_code){EV_KEY, KEY_ESC};
        case STR_TO_INT32('K', 'E', 'Y', '1'): return (struct type_code){EV_KEY, KEY_1};
        case STR_TO_INT32('K', 'E', 'Y', '2'): return (struct type_code){EV_KEY, KEY_2};
        case STR_TO_INT32('K', 'E', 'Y', '3'): return (struct type_code){EV_KEY, KEY_3};
        case STR_TO_INT32('K', 'E', 'Y', '4'): return (struct type_code){EV_KEY, KEY_4};
        case STR_TO_INT32('K', 'E', 'Y', '5'): return (struct type_code){EV_KEY, KEY_5};
        case STR_TO_INT32('K', 'E', 'Y', '6'): return (struct type_code){EV_KEY, KEY_6};
        case STR_TO_INT32('K', 'E', 'Y', '7'): return (struct type_code){EV_KEY, KEY_7};
        case STR_TO_INT32('K', 'E', 'Y', '8'): return (struct type_code){EV_KEY, KEY_8};
        case STR_TO_INT32('K', 'E', 'Y', '9'): return (struct type_code){EV_KEY, KEY_9};
        case STR_TO_INT32('K', 'E', 'Y', '0'): return (struct type_code){EV_KEY, KEY_0};
        case STR_TO_INT32('K', 'E', 'Y', '-'): return (struct type_code){EV_KEY, KEY_MINUS};
        case STR_TO_INT32('K', 'E', 'Y', '='): return (struct type_code){EV_KEY, KEY_EQUAL};
        case STR_TO_INT32('B', 'K', 'S', 'P'): return (struct type_code){EV_KEY, KEY_BACKSPACE};
        case STR_TO_INT32('K', 'T', 'A', 'B'): return (struct type_code){EV_KEY, KEY_TAB};
        case STR_TO_INT32('K', 'E', 'Y', 'Q'): return (struct type_code){EV_KEY, KEY_Q};
        case STR_TO_INT32('K', 'E', 'Y', 'W'): return (struct type_code){EV_KEY, KEY_W};
        case STR_TO_INT32('K', 'E', 'Y', 'E'): return (struct type_code){EV_KEY, KEY_E};
        case STR_TO_INT32('K', 'E', 'Y', 'R'): return (struct type_code){EV_KEY, KEY_R};
        case STR_TO_INT32('K', 'E', 'Y', 'T'): return (struct type_code){EV_KEY, KEY_T};
        case STR_TO_INT32('K', 'E', 'Y', 'Y'): return (struct type_code){EV_KEY, KEY_Y};
        case STR_TO_INT32('K', 'E', 'Y', 'U'): return (struct type_code){EV_KEY, KEY_U};
        case STR_TO_INT32('K', 'E', 'Y', 'I'): return (struct type_code){EV_KEY, KEY_I};
        case STR_TO_INT32('K', 'E', 'Y', 'O'): return (struct type_code){EV_KEY, KEY_O};
        case STR_TO_INT32('K', 'E', 'Y', 'P'): return (struct type_code){EV_KEY, KEY_P};
        case STR_TO_INT32('K', 'E', 'Y', '['): return (struct type_code){EV_KEY, KEY_LEFTBRACE};
        case STR_TO_INT32('K', 'E', 'Y', ']'): return (struct type_code){EV_KEY, KEY_RIGHTBRACE};
        case STR_TO_INT32('K', 'E', 'Y', '\\'): return (struct type_code){EV_KEY, KEY_BACKSLASH};
        case STR_TO_INT32('C', 'A', 'P', 'S'): return (struct type_code){EV_KEY, KEY_CAPSLOCK};
        case STR_TO_INT32('K', 'E', 'Y', 'A'): return (struct type_code){EV_KEY, KEY_A};
        case STR_TO_INT32('K', 'E', 'Y', 'S'): return (struct type_code){EV_KEY, KEY_S};
        case STR_TO_INT32('K', 'E', 'Y', 'D'): return (struct type_code){EV_KEY, KEY_D};
        case STR_TO_INT32('K', 'E', 'Y', 'F'): return (struct type_code){EV_KEY, KEY_F};
        case STR_TO_INT32('K', 'E', 'Y', 'G'): return (struct type_code){EV_KEY, KEY_G};
        case STR_TO_INT32('K', 'E', 'Y', 'H'): return (struct type_code){EV_KEY, KEY_H};
        case STR_TO_INT32('K', 'E', 'Y', 'J'): return (struct type_code){EV_KEY, KEY_J};
        case STR_TO_INT32('K', 'E', 'Y', 'K'): return (struct type_code){EV_KEY, KEY_K};
        case STR_TO_INT32('K', 'E', 'Y', 'L'): return (struct type_code){EV_KEY, KEY_L};
        case STR_TO_INT32('K', 'E', 'Y', ';'): return (struct type_code){EV_KEY, KEY_SEMICOLON};
        case STR_TO_INT32('K', 'E', 'Y', '\''): return (struct type_code){EV_KEY, KEY_APOSTROPHE};
        case STR_TO_INT32('E', 'N', 'T', 'R'): return (struct type_code){EV_KEY, KEY_ENTER};
        case STR_TO_INT32('L', 'S', 'F', 'T'): return (struct type_code){EV_KEY, KEY_LEFTSHIFT};
        case STR_TO_INT32('K', 'E', 'Y', 'Z'): return (struct type_code){EV_KEY, KEY_Z};
        case STR_TO_INT32('K', 'E', 'Y', 'X'): return (struct type_code){EV_KEY, KEY_X};
        case STR_TO_INT32('K', 'E', 'Y', 'C'): return (struct type_code){EV_KEY, KEY_C};
        case STR_TO_INT32('K', 'E', 'Y', 'V'): return (struct type_code){EV_KEY, KEY_V};
        case STR_TO_INT32('K', 'E', 'Y', 'B'): return (struct type_code){EV_KEY, KEY_B};
        case STR_TO_INT32('K', 'E', 'Y', 'N'): return (struct type_code){EV_KEY, KEY_N};
        case STR_TO_INT32('K', 'E', 'Y', 'M'): return (struct type_code){EV_KEY, KEY_M};
        case STR_TO_INT32('K', 'E', 'Y', ','): return (struct type_code){EV_KEY, KEY_COMMA};
        case STR_TO_INT32('K', 'E', 'Y', '.'): return (struct type_code){EV_KEY, KEY_DOT};
        case STR_TO_INT32('K', 'E', 'Y', '/'): return (struct type_code){EV_KEY, KEY_SLASH};
        case STR_TO_INT32('R', 'S', 'F', 'T'): return (struct type_code){EV_KEY, KEY_RIGHTSHIFT};
        case STR_TO_INT32('C', 'T', 'R', 'L'): return (struct type_code){EV_KEY, KEY_LEFTCTRL};
        case STR_TO_INT32('M', 'T', 'A', 'L'): return (struct type_code){EV_KEY, KEY_LEFTMETA};
        case STR_TO_INT32('L', 'A', 'L', 'T'): return (struct type_code){EV_KEY, KEY_LEFTALT};
        case STR_TO_INT32('S', 'P', 'C', 'E'): return (struct type_code){EV_KEY, KEY_SPACE};
        case STR_TO_INT32('R', 'A', 'L', 'T'): return (struct type_code){EV_KEY, KEY_RIGHTALT};
        case STR_TO_INT32('K', 'E', 'F', 'N'): return (struct type_code){EV_KEY, KEY_FN};
        case STR_TO_INT32('C', 'P', 'S', 'E'): return (struct type_code){EV_KEY, KEY_COMPOSE};
        case STR_TO_INT32('C', 'T', 'R', 'R'): return (struct type_code){EV_KEY, KEY_RIGHTCTRL};
        case STR_TO_INT32('W', 'H', 'E', 'L'): return (struct type_code){EV_REL, REL_WHEEL};
        case STR_TO_INT32('A', 'B', 'S', 'X'): return (struct type_code){EV_ABS, ABS_X};
        case STR_TO_INT32('A', 'B', 'S', 'Y'): return (struct type_code){EV_ABS, ABS_Y};
        case STR_TO_INT32('A', 'B', 'S', 'Z'): return (struct type_code){EV_ABS, ABS_Z};
        case STR_TO_INT32('A', 'B', 'R', 'X'): return (struct type_code){EV_ABS, ABS_RX};
        case STR_TO_INT32('A', 'B', 'R', 'Y'): return (struct type_code){EV_ABS, ABS_RY};
        case STR_TO_INT32('A', 'B', 'R', 'Z'): return (struct type_code){EV_ABS, ABS_RZ};
        case STR_TO_INT32('H', 'A', '0', 'X'): return (struct type_code){EV_ABS, ABS_HAT0X};
        case STR_TO_INT32('H', 'A', '0', 'Y'): return (struct type_code){EV_ABS, ABS_HAT0Y};
        case STR_TO_INT32('S', 'O', 'U', 'T'): return (struct type_code){EV_KEY, BTN_SOUTH};
        case STR_TO_INT32('E', 'A', 'S', 'T'): return (struct type_code){EV_KEY, BTN_EAST};
        case STR_TO_INT32('N', 'O', 'R', 'T'): return (struct type_code){EV_KEY, BTN_NORTH};
        case STR_TO_INT32('W', 'E', 'S', 'T'): return (struct type_code){EV_KEY, BTN_WEST};
        case STR_TO_INT32('B', 'T', 'T', 'L'): return (struct type_code){EV_KEY, BTN_TL};
        case STR_TO_INT32('B', 'T', 'T', 'R'): return (struct type_code){EV_KEY, BTN_TR};
        case STR_TO_INT32('S', 'E', 'L', 'E'): return (struct type_code){EV_KEY, BTN_SELECT};
        case STR_TO_INT32('S', 'T', 'R', 'T'): return (struct type_code){EV_KEY, BTN_START};
        case STR_TO_INT32('M', 'O', 'D', 'E'): return (struct type_code){EV_KEY, BTN_MODE};
        case STR_TO_INT32('T', 'H', 'B', 'L'): return (struct type_code){EV_KEY, BTN_THUMBL};
        case STR_TO_INT32('T', 'H', 'B', 'R'): return (struct type_code){EV_KEY, BTN_THUMBR};
        default:
            fprintf(stderr, "unknown ecode: %s\n", s);
            return (struct type_code){0,0};
    }
}

/**
 *
 * Parse configuration (ini) file.
 *
 * Set configuration as global variables.
 *
 */
int config_parser(const char *filename) {
    FILE *fp = fopen(filename, "r");
    if (!fp) {
        perror("file open failed");
        return 1;
    }

    char line[LINE_LEN];
    char current_section[32] = "";

    char report_value[32] = "";
    char size_value[32] = "";
    char name_value[32] = "";
    char vendor_value[32] = "";
    char product_value[32] = "";
    char autorepeat_value[32] = "";
    unsigned char matrix[MAX_ITEMS]; int matrix_count = 0;
    struct type_code assignment[MAX_ITEMS]; int assign_count = 0; int value[MAX_ITEMS]; int value_count = 0;

    while (fgets(line, sizeof(line), fp)) {
        char *trimmed = trim(line);

        if (trimmed[0] == '\0' || trimmed[0] == '#') continue;

        if (trimmed[0] == '[') {
            sscanf(trimmed, "[%[^]]", current_section);
            continue;
        }

        if (strcmp(current_section, "device") == 0) {
            char key[32], val[32];
            if (sscanf(trimmed, "%[^=]=%s", key, val) == 2) {
                if (strcmp(key, "report") == 0) {
                    strncpy(report_value, val, sizeof(report_value));
                }
                if (strcmp(key, "size") == 0) {
                    strncpy(size_value, val, sizeof(size_value));
                }
                if (strcmp(key, "name") == 0) {
                    strncpy(name_value, val, sizeof(name_value));
                }
                if (strcmp(key, "vendor") == 0) {
                    strncpy(vendor_value, val, sizeof(vendor_value));
                }
                if (strcmp(key, "product") == 0) {
                    strncpy(product_value, val, sizeof(product_value));
                }
                if (strcmp(key, "autorepeat") == 0) {
                    strncpy(autorepeat_value, val, sizeof(autorepeat_value));
                }
            }
        } else if (strcmp(current_section, "matrix") == 0) {
            const char *token = strtok(trimmed, " ");
            while (token) {
                matrix[matrix_count++] = strtol(token, nullptr, 10);
                token = strtok(nullptr, " ");
            }
        } else if (strcmp(current_section, "assignment") == 0) {
            char *token = strtok(trimmed, " ");
            while (token) {
                assignment[assign_count++] = str_to_ecode(token);
                token = strtok(nullptr, " ");
            }
        } else if (strcmp(current_section, "value") == 0) {
            char *token = strtok(trimmed, " ");
            while (token) {
                value[value_count++] = *(signed int*)token;
                token = strtok(nullptr, " ");
            }
        }
    }

    fclose(fp);

    configuration.report_id = strtol(report_value, nullptr, 10);
    switch (*(uint32_t*)size_value) {
        case STR_TO_INT32('B', 'Y', 'T', 'E'):
            configuration.size = 1;
            break;
        case STR_TO_INT32('W', 'O', 'R', 'D'):
            configuration.size = 2;
            break;
        default:
            fprintf(stderr, "not found %s!\n", size_value);
            break;
    }
    strcpy(configuration.uinput_name, name_value);
    configuration.uinput_product = strtol(product_value, nullptr, 10);
    configuration.uinput_vendor = strtol(vendor_value, nullptr, 10);
    configuration.autorepeat = strtol(autorepeat_value, nullptr, 10);

    int count = matrix_count;

    if (matrix_count != assign_count) {
        fprintf(stderr, "The amount of elements in [matrix] doesn't match the amount of elements in [assignment]\n");
        count = matrix_count > assign_count ? assign_count : matrix_count;
    }
    if (matrix_count != value_count) {
        fprintf(stderr, "The amount of elements in [matrix] doesn't match the amount of elements in [value]\n");
        count = matrix_count > value_count ? value_count : matrix_count;
    }

    for (int i = 0; i < count; i++) {
        configuration.key_mappings[matrix[i]].type = assignment[i].type;
        configuration.key_mappings[matrix[i]].code = assignment[i].code;
        configuration.key_mappings[matrix[i]].value = value[i];
    }

    return 0;
}
