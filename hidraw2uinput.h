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

#ifndef HIDRAW2UINPUT_H
#define HIDRAW2UINPUT_H

struct type_code_value {
    int type;
    int code;
    int value;
};

struct configuration {
    struct type_code_value key_mappings[256];
    unsigned char report_id;
    unsigned int size;
    char uinput_name[UINPUT_MAX_NAME_SIZE];
    __u16 uinput_vendor;
    __u16 uinput_product;
    unsigned int autorepeat;
};

extern struct configuration configuration;

#endif
