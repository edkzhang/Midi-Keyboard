/*
  MIDI Keyboard - first firmware version
  Board: Waveshare ESP32-S3-ZERO
  Input: 7 capacitive touch pads
  Output: USB MIDI

  GPIO mapping taken from the project's MIDI.kicad_sch net labels:
    Touch 1 -> GPIO 13
    Touch 2 -> GPIO 12
    Touch 3 -> GPIO 11
    Touch 4 -> GPIO 10
    Touch 5 -> GPIO 9
    Touch 6 -> GPIO 8
    Touch 7 -> GPIO 7

  Libraries:
    - Adafruit TinyUSB Library
    - MIDI Library by Forty Seven Effects

  Arduino IDE board settings for ESP32-S3:
    - USB Mode: USB-OTG (TinyUSB)
    - USB CDC On Boot: Enabled
*/

#include <Arduino.h>
#include <Adafruit_TinyUSB.h>
#include <MIDI.h>

Adafruit_USBD_MIDI usb_midi;
MIDI_CREATE_INSTANCE(Adafruit_USBD_MIDI, usb_midi, MIDI);

constexpr uint8_t KEY_COUNT = 7;
const uint8_t touchPins[KEY_COUNT] = {13, 12, 11, 10, 9, 8, 7};

// C major scale, starting at middle C. Change these values to customize notes.
const uint8_t midiNotes[KEY_COUNT] = {60, 62, 64, 65, 67, 69, 71};

uint32_t touchBaseline[KEY_COUNT] = {};
uint32_t touchThreshold[KEY_COUNT] = {};
bool keyPressed[KEY_COUNT] = {};
uint8_t pressSamples[KEY_COUNT] = {};
uint8_t releaseSamples[KEY_COUNT] = {};

constexpr uint8_t DEBOUNCE_SAMPLES = 3;
constexpr uint32_t SAMPLE_INTERVAL_MS = 8;
constexpr float TOUCH_SENSITIVITY = 0.12f;  // 12% above the untouched baseline
constexpr uint32_t MIN_TOUCH_DELTA = 80;

uint32_t lastSampleTime = 0;

void calibrateTouchPads() {
  // Keep all keys untouched while this runs.
  constexpr uint8_t CALIBRATION_SAMPLES = 40;

  for (uint8_t key = 0; key < KEY_COUNT; key++) {
    uint64_t total = 0;

    for (uint8_t sample = 0; sample < CALIBRATION_SAMPLES; sample++) {
      total += touchRead(touchPins[key]);
      delay(10);
    }

    touchBaseline[key] = total / CALIBRATION_SAMPLES;

    uint32_t delta = max(
      MIN_TOUCH_DELTA,
      static_cast<uint32_t>(touchBaseline[key] * TOUCH_SENSITIVITY)
    );

    // ESP32-S3 touch readings rise when a pad is touched.
    touchThreshold[key] = touchBaseline[key] + delta;
  }
}

void setKeyState(uint8_t key, bool pressed) {
  if (pressed == keyPressed[key]) return;

  keyPressed[key] = pressed;

  if (pressed) {
    MIDI.sendNoteOn(midiNotes[key], 100, 1);
  } else {
    MIDI.sendNoteOff(midiNotes[key], 0, 1);
  }
}

void scanTouchPads() {
  for (uint8_t key = 0; key < KEY_COUNT; key++) {
    uint32_t reading = touchRead(touchPins[key]);
    uint32_t releaseThreshold =
      touchBaseline[key] + ((touchThreshold[key] - touchBaseline[key]) * 6 / 10);

    if (!keyPressed[key]) {
      if (reading > touchThreshold[key]) {
        if (++pressSamples[key] >= DEBOUNCE_SAMPLES) {
          pressSamples[key] = 0;
          releaseSamples[key] = 0;
          setKeyState(key, true);
        }
      } else {
        pressSamples[key] = 0;
      }
    } else {
      if (reading < releaseThreshold) {
        if (++releaseSamples[key] >= DEBOUNCE_SAMPLES) {
          releaseSamples[key] = 0;
          pressSamples[key] = 0;
          setKeyState(key, false);
        }
      } else {
        releaseSamples[key] = 0;
      }
    }
  }
}

void setup() {
  MIDI.begin(MIDI_CHANNEL_OMNI);
  MIDI.turnThruOff();

  delay(500);
  calibrateTouchPads();
}

void loop() {
  const uint32_t now = millis();

  if (now - lastSampleTime >= SAMPLE_INTERVAL_MS) {
    lastSampleTime = now;
    scanTouchPads();
  }
}
