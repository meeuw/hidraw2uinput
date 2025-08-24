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

#include <libudev.h>

#include <fcntl.h>
#include <unistd.h>
#include <linux/hidraw.h>
#include <sys/ioctl.h>
#include <errno.h>
#include <sys/select.h>
#include <sys/time.h>
#include <stdint.h>
#include <stdlib.h>
#include <linux/uinput.h>
#include <stdio.h>
#include <string.h>

#include "hidraw2uinput.h"
#include "config.h"


#define BUFFER_SIZE 64

#define BITSET_SIZE 32  // 1024 / 32 = 32

typedef struct {
    uint32_t bits[32];  // 32 * 32 = 1024 bits
} bitset1024_t;

#define BITSET_INDEX(bit)     ((bit) / 32)
#define BITSET_OFFSET(bit)    ((bit) % 32)

#define BITSET_SET(arr, bit)   ((arr).bits[BITSET_INDEX(bit)] |=  (1U << BITSET_OFFSET(bit)))
#define BITSET_CLEAR(arr, bit) ((arr).bits[BITSET_INDEX(bit)] &= ~(1U << BITSET_OFFSET(bit)))
#define BITSET_TEST(arr, bit)  (((arr).bits[BITSET_INDEX(bit)] >> BITSET_OFFSET(bit)) & 1U)


struct configuration configuration;

int log_level = 0;

/**
 *
 * Initialize from key_mappings (which are initialized from config file)
 *
 * The uinput device needs to be properly initialized (capabilities, keyboard repeat etc.)
 *
 */
void init_key_mappings(const int fd) {

    bitset1024_t type_set = {0};
    bitset1024_t code_set = {0};

    if (configuration.autorepeat) {
        if (ioctl(fd, UI_SET_EVBIT, EV_REP)) {
            perror("ioctl UI_SET_EVBIT");
        }
    }

    for (int i = 0; i < 256; i++) {
        if (configuration.key_mappings[i].type == 0) continue;

        if (!BITSET_TEST(type_set, configuration.key_mappings[i].type)) {
            ioctl(fd, UI_SET_EVBIT, configuration.key_mappings[i].type);
            BITSET_SET(type_set, configuration.key_mappings[i].type);
        }
        if (!BITSET_TEST(code_set, configuration.key_mappings[i].code)) {
            switch (configuration.key_mappings[i].type) {
                case EV_KEY:
                    ioctl(fd, UI_SET_KEYBIT, configuration.key_mappings[i].code);
                    break;
                case EV_REL:
                    ioctl(fd, UI_SET_RELBIT, configuration.key_mappings[i].code);
                    break;
                case EV_ABS:
                    struct uinput_abs_setup abs = { configuration.key_mappings[i].code, { 0, 0, 0, 0, 0 } };
                    ioctl(fd, UI_SET_ABSBIT, configuration.key_mappings[i].code);
                    switch (configuration.key_mappings[i].value) {
                        case STR_TO_INT32('L','I','N','-'): // Linear-
                        case STR_TO_INT32('L','I','N','+'): // Linear+
                            abs.absinfo.minimum = -0x7FFF;
                            abs.absinfo.maximum = 0x7FFF;
                            abs.absinfo.fuzz = 16;
                            abs.absinfo.flat = 128;
                            break;
                        case STR_TO_INT32('+','0','0','1'):
                        case STR_TO_INT32('-','0','0','1'):
                            abs.absinfo.minimum = -1;
                            abs.absinfo.maximum = 1;
                            break;
                        default:
                            fprintf(stderr, "Unknown key mapping value %i\n", configuration.key_mappings[i].value);
                    }
                    ioctl(fd, UI_ABS_SETUP, &abs);
                    break;
                default:
                    fprintf(stderr,"Invalid key mapping type: %i\n", configuration.key_mappings[i].type);
                    break;
            }
            BITSET_SET(code_set, configuration.key_mappings[i].code);
        }
    }
}

/**
 *
 * Helper for printing a buffer (HID descriptor, hidraw packet) in hexadecimal
 *
 */
void print_hex(const unsigned char *buffer, const size_t len) {
    for (size_t i = 0; i < len; ++i) {
        printf("%02X ", buffer[i]);
    }
    printf("\n");
}

/**
 *
 * Function to emit to uinput device
 *
 */
ssize_t emit(const int fd, const int type, const int code, const int value) {
    const struct input_event ie = { { 0, 0 }, type, code, value };
    return write(fd, &ie, sizeof(ie));
}

/**
 *
 * Handle a single report, by using the key_mappings configuration how it should be handled.
 *
 * Also makes sure a report is emitted once at change, except for absolute/analog values.
 *
 */
void handle_report(const int fd, const int code, const int value) {
    int emit_value = 0;
    static bitset1024_t pressed_keys = {0};

    switch (configuration.key_mappings[code].value) {
        case STR_TO_INT32('+','0','0','1'):
            emit_value = value == 0 ? 0 : 1;
            break;
        case STR_TO_INT32('-','0','0','1'):
            emit_value = value == 0 ? 0 : -1;
            break;
        case STR_TO_INT32('T','L','D','1'): // Threshold 1
            if (value < 96) emit_value = 0;
            else if (value > 128) emit_value = 1;
            else emit_value = BITSET_TEST(pressed_keys, code) ? 1 : 0;
            break;
        case STR_TO_INT32('L','I','N','-'): // Linear-
            emit_value = -value * 128;
            break;
        case STR_TO_INT32('L','I','N','+'): // Linear+
            emit_value = value * 128;
            break;
        case 0:
            fprintf(stderr, "ignore unknown report code %i\n", code);
            return;
        default:
            fprintf(stderr, "invalid value %i\n", configuration.key_mappings[code].value);
            return;
    }
    if (emit_value == 0) {
        if (BITSET_TEST(pressed_keys, code)) {
            emit(fd, configuration.key_mappings[code].type, configuration.key_mappings[code].code, emit_value);
            BITSET_CLEAR(pressed_keys, code);
        }
    } else {
        if (emit_value == 1) {
            if (!BITSET_TEST(pressed_keys, code)) {
                emit(fd, configuration.key_mappings[code].type, configuration.key_mappings[code].code, emit_value);
                BITSET_SET(pressed_keys, code);
            }
        } else {
            emit(fd, configuration.key_mappings[code].type, configuration.key_mappings[code].code, emit_value);
            BITSET_SET(pressed_keys, code);
        }
    }
    emit(fd, EV_SYN, SYN_REPORT, 0);
}

/**
 *
 * Parse hidraw reports, these can be bytes or words (size)
 *
 * The buffer of these reports is compared to the previous call to detect when a key is released.
 *
 */
void parse_hidraw(const unsigned char *buffer, const size_t len, const int fd, const unsigned char report_id, const unsigned char size) {
    static char prev_pressed_keys[BUFFER_SIZE];
    if (buffer[0] != report_id) {
        fprintf(stderr, "invalid report_id received %i\n", buffer[0]);
    }
    for (int i = 1; i < len; i += size) {
        if (buffer[i] == 0) break;
        handle_report(fd, buffer[i], size == 2 ? buffer[i + 1] : 1);
    }
    for (int i = 0; i < len - 1; i += size) {
        if (strchr((char*)buffer + 1, prev_pressed_keys[i]) == NULL) {
            handle_report(fd, prev_pressed_keys[i], 0);
        }
    }
    strcpy(prev_pressed_keys, (char*)buffer + 1);
}


/**
 *
 * Checks if the HID report descriptor has report_id, this function is used to find the hidraw device
 * which should be used.
 *
 */
int has_report_id(const unsigned char *desc, const __u32 size, const unsigned char report_id) {
    for (int i = 0; i < size; ) {
        const unsigned char b = desc[i];

        if (b == 0xFE) { // Long item (rare, skip)
            if (i + 1 >= size) break;
            const unsigned char data_len = desc[i+1];
            i += 3 + data_len; // 0xFE, len, tag, then data
            continue;
        }

        const unsigned char tag = b & 0xFC;
        const unsigned char size_code = b & 0x03;
        const int data_len = size_code == 3 ? 4 : size_code;

        if (tag == 0x84) { // 0x80 | (0x05 << 2) = 0x84 = Report ID
            if (i + 1 < size && desc[i + 1] == report_id) {
                return 1;
            }
        }

        i += 1 + data_len;
    }
    return 0;
}

/**
 *
 * Open device by report_id
 *
 */
int open_device(const char *device, const unsigned char report_id) {
    int desc_size;

    const int fd = open(device, O_RDONLY);
    if (fd < 0) {
        perror("Failed to open device");
        return 1;
    }

    if (ioctl(fd, HIDIOCGRDESCSIZE, &desc_size) < 0) {
        perror("HIDIOCGRDESCSIZE failed");
        close(fd);
        return 1;
    }

    struct hidraw_report_descriptor *rep_desc = malloc(
        sizeof(struct hidraw_report_descriptor) + desc_size - sizeof(__u8[4096]));
    if (!rep_desc) {
        perror("Failed to allocate memory");
        close(fd);
        return 1;
    }
    rep_desc->size = desc_size;

    if (ioctl(fd, HIDIOCGRDESC, rep_desc) < 0) {
        perror("HIDIOCGRDESC failed");
        free(rep_desc);
        close(fd);
        return 1;
    }

    if (log_level > 0) {
        fprintf(stderr, "Try to match HID descriptor for %s\n", device);
        print_hex(rep_desc->value, rep_desc->size);
    }

    if (has_report_id(rep_desc->value, rep_desc->size, report_id)) {
        if (log_level > 0) fprintf(stderr, "Matched!\n");
        free(rep_desc);
        return fd;
    }
    if (log_level > 0) fprintf(stderr, "No match.\n");

    free(rep_desc);
    return 0;
}

int main(const int argc, const char *argv[]) {
    int fd = 0;
    int uinput_fd = 0;
    if (argc < 2) {
        fprintf(stderr, "Usage: %s /sys/...|/dev/hidraw0 hidraw2uinput.ini\nFind sysfs path using: udevadm info --export-db --property-match=ID_VENDOR_ID=1532 --property-match=SUBSYSTEM=usb\n", argv[0]);
        return EXIT_FAILURE;
    }

    if (argc > 2) {
        config_parser(argv[2]);
    }

    const char *log_level_value = getenv("LOG_LEVEL");
    if (log_level_value != NULL) {
        if (strcmp(log_level_value, "info") == 0) {
            log_level = 1;
        } else {
            log_level = 0;
        }
    }


    if (strncmp(argv[1], "/sys", 4) == 0) {
        const char *parent_syspath = argv[1];
        struct udev *udev = udev_new();
        if (!udev) {
            fprintf(stderr, "Failed to create udev context\n");
            return EXIT_FAILURE;
        }

        struct udev_device *parent = udev_device_new_from_syspath(udev, parent_syspath);
        if (!parent) {
            fprintf(stderr, "Failed to get udev device from syspath: %s\n", parent_syspath);
            udev_unref(udev);
            return EXIT_FAILURE;
        }

        struct udev_enumerate *enumerate = udev_enumerate_new(udev);
        if (!enumerate) {
            fprintf(stderr, "Failed to create udev enumerate\n");
            udev_device_unref(parent);
            udev_unref(udev);
            return EXIT_FAILURE;
        }

        udev_enumerate_add_match_subsystem(enumerate, "hidraw");
        udev_enumerate_add_match_parent(enumerate, parent);
        udev_enumerate_scan_devices(enumerate);

        struct udev_list_entry *devices = udev_enumerate_get_list_entry(enumerate);
        struct udev_list_entry *entry;

        udev_list_entry_foreach(entry, devices) {
            const char *path = udev_list_entry_get_name(entry);
            struct udev_device *dev = udev_device_new_from_syspath(udev, path);
            if (dev) {
                const char *devnode = udev_device_get_devnode(dev);
                if (devnode) {
                    fd = open_device(devnode, configuration.report_id);
                }
                udev_device_unref(dev);
            }
            if (fd) break;
        }
        udev_enumerate_unref(enumerate);
        udev_device_unref(parent);
        udev_unref(udev);
    } else {
        fd = open(argv[1], O_RDONLY);
        if (fd < 0) {
            perror("Failed to open hidraw device");
            return 1;
        }
    }

    uinput_fd = open("/dev/uinput", O_WRONLY | O_NONBLOCK);
    if (uinput_fd < 0) {
        perror("open /dev/uinput");
        return 1;
    }

    init_key_mappings(uinput_fd);

    struct uinput_setup usetup = {
        .id = {
            .bustype = BUS_USB,
            .vendor = configuration.uinput_vendor,
            .product = configuration.uinput_product,
            .version = 0
        },
        .name = {},
        .ff_effects_max = 0
    };

    strcpy(usetup.name, configuration.uinput_name);

    ioctl(uinput_fd, UI_DEV_SETUP, &usetup);
    ioctl(uinput_fd, UI_DEV_CREATE);

    while (1) {
        fd_set readfds;
        FD_ZERO(&readfds);
        FD_SET(fd, &readfds);

        const int ret = select(fd + 1, &readfds, nullptr, nullptr, nullptr);
        if (ret < 0) {
            perror("select() error");
            break;
        }
        if (ret == 0) continue; // time out

        if (FD_ISSET(fd, &readfds)) {
            unsigned char buffer[BUFFER_SIZE];
            const ssize_t bytes_read = read(fd, buffer, sizeof(buffer));
            if (bytes_read < 0) {
                if (errno == EAGAIN || errno == EWOULDBLOCK) {
                    continue;  // No data
                }
                perror("read() error");
                break;
            }

            if (bytes_read > 0) {
                if (log_level > 0) print_hex(buffer, bytes_read);
                parse_hidraw(buffer, bytes_read, uinput_fd, configuration.report_id, configuration.size);
            }
        }
    }

    close(fd);

    ioctl(uinput_fd, UI_DEV_DESTROY);
    close(uinput_fd);

    return EXIT_SUCCESS;
}
