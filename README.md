# hidraw2uinput

## Introduction

Some human interface devices (HID) like a computer mouse, keyboard or hybrid device don't report (all) their
input into something that the Linux input system understands. This daemon reads these input reports and
invokes them using the Linux Input Subsystem userspace API (uinput).

This makes it possible to use previously unsupported input devices in Linux or to use certain functionality
from input devices that wasn't possible.

You can for example use analog keyboards (like the Razer Huntsman Analog) as a gamepad device or use the DPI
buttons (like on a Razer Deathadder Elite) as mouse buttons.

## Compile hidraw2uinput

To build this daemon you need GCC, GNU Make and development libraries for udev. Then simply run:

```bash
make
```

To build hidraw2uinput.

## Configuration

For running hidraw2uinput you need to have a configuration file.

This is an example configuration file for a Razer Deathadder Elite.

```ini
[device]
report=4
size=BYTE
name=hidraw2uinput razer deathadder
vendor=0
product=0
autorepeat=0

[matrix]
032 033

[assignment]
WHEL WHEL

[value]
+001 -001
```

It's recommended to copy this into `/etc/hidraw2uinput/deathadder.ini` for a deathadder device.

### Device

The following settings should be configured in the `[device]` section:

key        | description
-----------|------------
report     | find the hidraw device with this report descriptor
size       | size of the reports (BYTE or WORD)
name       | name of the uinput device (pick anything you like)
vendor     | vendorid of the uinput device (pick any positive integer you like)
product    | productid of the uinput device (pick any positive integer you like)
autorepeat | tell uinput to enable auto repeat (like keyboards have)

### Matrix / Assignment / Value

The `[matrix]` defines the codes that are reported from the hidraw device. These can be assigned to
uinput codes using `[assignment]` and with a value code defined in `[code]`.

For example in the above configuration the hidraw report 032 is reported to uinput as a `REL_WHEEL`
report with a value of 1. hidraw report 033 equally but with a value of -1.

You should find the matrix codes by running hidrawuinput using `LOG_LEVEL=info hidrawuinput /dev/hidrawX`
where you should try all `hidraw` devices you have and pressing buttons.

When you press a button you should see the hex value of that button which you should all add to `[matrix]`.
You can use new lines, spaces and padding with zeroes to format it as you like.

Then you should add assignments from the following table:

hidraw | uinput
-------|--------
KESC   | `KEY_ESC`
KEY1   | `KEY_1`
KEY2   | `KEY_2`
KEY3   | `KEY_3`
KEY4   | `KEY_4`
KEY5   | `KEY_5`
KEY6   | `KEY_6`
KEY7   | `KEY_7`
KEY8   | `KEY_8`
KEY9   | `KEY_9`
KEY0   | `KEY_0`
KEY-   | `KEY_MINUS`
KEY=   | `KEY_EQUAL`
BKSP   | `KEY_BACKSPACE`
KTAB   | `KEY_TAB`
KEYQ   | `KEY_Q`
KEYW   | `KEY_W`
KEYE   | `KEY_E`
KEYR   | `KEY_R`
KEYT   | `KEY_T`
KEYY   | `KEY_Y`
KEYU   | `KEY_U`
KEYI   | `KEY_I`
KEYO   | `KEY_O`
KEYP   | `KEY_P`
KEY[   | `KEY_LEFTBRACE`
KEY]   | `KEY_RIGHTBRACE`
KEY\   | `KEY_BACKSLASH`
CAPS   | `KEY_CAPSLOCK`
KEYA   | `KEY_A`
KEYS   | `KEY_S`
KEYD   | `KEY_D`
KEYF   | `KEY_F`
KEYG   | `KEY_G`
KEYH   | `KEY_H`
KEYJ   | `KEY_J`
KEYK   | `KEY_K`
KEYL   | `KEY_L`
KEY;   | `KEY_SEMICOLON`
KEY\   | `KEY_APOSTROPHE`
ENTR   | `KEY_ENTER`
LSFT   | `KEY_LEFTSHIFT`
KEYZ   | `KEY_Z`
KEYX   | `KEY_X`
KEYC   | `KEY_C`
KEYV   | `KEY_V`
KEYB   | `KEY_B`
KEYN   | `KEY_N`
KEYM   | `KEY_M`
KEY,   | `KEY_COMMA`
KEY.   | `KEY_DOT`
KEY/   | `KEY_SLASH`
RSFT   | `KEY_RIGHTSHIFT`
CTRL   | `KEY_LEFTCTRL`
MTAL   | `KEY_LEFTMETA`
LALT   | `KEY_LEFTALT`
SPCE   | `KEY_SPACE`
RALT   | `KEY_RIGHTALT`
KEFN   | `KEY_FN`
CPSE   | `KEY_COMPOSE`
CTRR   | `KEY_RIGHTCTRL`
WHEL   | `REL_WHEEL`
ABSX   | `ABS_X`
ABSY   | `ABS_Y`
ABSZ   | `ABS_Z`
ABRX   | `ABS_RX`
ABRY   | `ABS_RY`
ABRZ   | `ABS_RZ`
HA0X   | `ABS_HAT0X`
HA0Y   | `ABS_HAT0Y`
SOUT   | `BTN_SOUTH`
EAST   | `BTN_EAST`
NORT   | `BTN_NORTH`
WEST   | `BTN_WEST`
BTTL   | `BTN_TL`
BTTR   | `BTN_TR`
SELE   | `BTN_SELECT`
STRT   | `BTN_START`
MODE   | `BTN_MODE`
THBL   | `BTN_THUMBL`
THBR   | `BTN_THUMBR`

(if you need more, please create pull request or open an issue to add one)

It's recommended to align these just as you've aligned the matrix.

Finally you need to add a value for each code to describe how the input should be reported.

value | description
------|-------------
LIN-  | Linear negative (for gamepad stick)
LIN+  | Linear positive (for gamepad stick)
+001  | Positive value (mouse wheel up, key press)
-001  | Negative value (mouse wheel down)
TLD1  | Threshold 1 (for analog buttons, trigger from 96 with a "death zone" until 128)

## Starting hid2uinput

I'd recommend to start hid2uinput using systemd and udev, but it's not required. You can also just run it using command line arguments:

```bash
hidraw2uinput /dev/hidrawX /etc/hidraw2uinput/deathadder.ini
```

For starting it using systemd and udev you should create a systemd unit file:

`/etc/systemd/system/udev2uinput-deathadder@.service`

```ini
[Unit]
Description=hidraw2uinput deathadder

[Service]
Type=simple
ExecStart=/usr/local/bin/hidraw2uinput /sys/%I /etc/hidraw2uinput/deathadder.ini
StandardOutput=journal
StandardError=journal

[Install]
WantedBy=multi-user.target
```

And an udev rule:

`/etc/udev/rules.d/50-udev2uinput-deathadder.rules`

```txt
SUBSYSTEM=="usb", ATTRS{idProduct}=="005c", ATTRS{idVendor}=="1532", ENV{DEVTYPE}=="usb_device" TAG+="systemd", ENV{SYSTEMD_WANTS}="udev2uinput-deathadder@"
```

Then reboot or run `udevadm control --reload-rules && udevadm trigger` to apply your changes. If you
did everything right hidraw2uinput should have been automatically started, if not you might need to
unplug/plug your device.

## FAQ

### Q: How do I determine the /dev/hidraw device?

Run `udevadm info -t` and look for your device, the hidraw device nodes should be listed for that device. Run `LOG_LEVEL=info hidraw2uinput` with the /dev/hidrawX as
an argument. If you use your input device (press buttons) it should output the reports (else choose a different hidraw device).

### Q: When I hold a button I'd expect to have the input repeated.

The Linux input system only supports this for keyboard buttons, make sure you've enabled the `autorepeat=1` setting in the configuration.

### Q: What is the scope of this project?

I'd like to keep hidraw2uinput as simple and generic as possible. For now that means no auto repeat for non keyboard keys (as Linux doesn't provide that), no profiles to
switch the layout or fn layers.

For now you should start a hidraw2uinput process per configuration file.

If you're missing certain event codes or would like to add some special values, feel free to open a pull request.
