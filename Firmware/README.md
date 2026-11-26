# MIDI Keyboard Firmware

First firmware version for the Waveshare ESP32-S3-ZERO MIDI keyboard.

## Current features

- Reads the seven capacitive touch pads.
- Sends USB MIDI Note On when a pad is touched.
- Sends USB MIDI Note Off when a pad is released.
- Maps the seven pads to C major notes from C4 to B4.

The sliders, rotary encoder, switches, and LEDs are not implemented in this first version yet.

## Touch-pad GPIO mapping

This mapping follows the net labels in `MIDI.kicad_sch`:

| Pad | ESP32-S3 GPIO | MIDI note |
|---|---:|---|
| Touch 1 | GPIO 13 | C4 (60) |
| Touch 2 | GPIO 12 | D4 (62) |
| Touch 3 | GPIO 11 | E4 (64) |
| Touch 4 | GPIO 10 | F4 (65) |
| Touch 5 | GPIO 9 | G4 (67) |
| Touch 6 | GPIO 8 | A4 (69) |
| Touch 7 | GPIO 7 | B4 (71) |

## Arduino IDE setup

1. Install the Espressif **ESP32** board package.
2. Install **Adafruit TinyUSB Library**.
3. Install **MIDI Library** by Forty Seven Effects.
4. Select **Waveshare ESP32-S3-ZERO** (or the matching ESP32-S3 board profile).
5. Set **USB Mode** to **USB-OTG (TinyUSB)**.
6. Set **USB CDC On Boot** to **Enabled**.
7. Upload `MIDI_Keyboard.ino`.

Keep all touch pads untouched for about 3 seconds after startup while the firmware calibrates their idle readings (40 samples per pad).

## Tuning touch sensitivity

If a pad triggers too easily or not easily enough, change `TOUCH_SENSITIVITY` in the sketch. The initial value is 0.12 (12% above the idle reading). The firmware uses a short debounce to reduce accidental repeated notes.

## Notes

This is an initial firmware implementation for the project submission. It has not yet been tested on the physical keyboard. The ESP32-S3 USB MIDI device must be selected as the MIDI input in your music software.
