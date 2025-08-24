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

#ifndef CONFIG_H
#define CONFIG_H

int config_parser(const char *filename);

#define STR_TO_INT32(b1,b2,b3,b4) ((b1) | ((b2) << 8) | ((b3) << 16) | ((b4) << 24))

#define MAX_ITEMS 256
#define LINE_LEN 1024

#endif
