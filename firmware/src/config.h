/*
 * Zweck: Hardware-Konfiguration des Makropads an einer Stelle.
 * Inhalt: Anzahl und GPIO-Pins der Tasten, Entprellzeit, Pins und Rastung des Drehreglers. Die Belegung entspricht der Verdrahtung
 *         des Prototyps (Direktverdrahtung, Taste zwischen GPIO und GND, interner Pull-up).
 */
#pragma once

#include <Arduino.h>

constexpr uint8_t NUM_KEYS = 4;
constexpr uint8_t NUM_PROFILES = 2;

// GPIO of key 1..4 in the order of the web editor grid (web/src/model/padLayouts.ts): T1 top left, T2 top right,
// T3 bottom left, T4 bottom right. GPIO 3 is a strapping pin (JTAG source), it is used for T1 because it is easy to
// reach on the prototype. A key held down during reset can influence boot, so do not press T1 while resetting.
// GPIO 0 (BOOT) is untouched.
constexpr uint8_t KEY_PINS[NUM_KEYS] = {3, 1, 2, 10};

// A level change must stay stable this long before it counts as a press or release.
constexpr uint32_t DEBOUNCE_MS = 10;

// Rotary encoder (channels A and B to GND, internal pull-up). Pins as documented in firmware/README.md.
// Swap the two pins if the direction is reversed. The encoder push button (GPIO 13) switches to the next profile.
constexpr uint8_t ENCODER_PIN_A = 12;  // swapped with B after the hardware test: turning right gave "links"
constexpr uint8_t ENCODER_PIN_B = 11;
constexpr uint8_t ENCODER_PIN_BUTTON = 13;

// Onboard RGB LED (GPIO 48, see docs/hardware-spike.md). It is only kept off for now, the profile colour (R8) is a Could.
constexpr uint8_t STATUS_LED_PIN = 48;

// Quadrature steps per detent: 4 for most encoders, 2 for some cheap ones.
constexpr int8_t ENCODER_STEPS_PER_DETENT = 4;
