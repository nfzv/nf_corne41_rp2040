## NF_CORNE41_RP2040

This is a customized QMK firmware for the Corne V4.1 Standard 3x6_ex2 keyboard running on RP2040 controller. It extends the [official crkbd/rev4 firmware](https://github.com/foostan/crkbd/blob/main/docs/firmware/rev4/firmware_en.md) and adds extra Vial custom keycodes.

The layout of the repo follows [QMK Userspaces](https://github.com/qmk/qmk_userspace)

#### How to build
Follow the [instructions of the vendor](https://github.com/foostan/kbd_firmware) with the indication of the keymap in this repo and build using Make

#### What’s enabled

- Via, Vial, VialRGB enabled
- Encoder map for extra 4 keys (Left EX1/EX2 and Right EX1/EX2)
- Mouse keys enabled

#### Custom keycodes

- Toggleable Mouse Jiggler