/*
 * Zweck: Einstiegspunkt der Firmware (Issue #21): Tasten lesen, entprellen, Aktion senden.
 * Inhalt: setup() richtet Pins und USB ein, loop() fragt alle Tasten ab und spielt bei einem
 *         akzeptierten Tastendruck die Schritte der Taste ab. Der Drehregler (#26) wird abgefragt und
 *         die Drehrichtung ausgegeben. Ein Druck auf den Drehregler schaltet das Profil um (#27).
 *         Der Protokoll-Handler (#29) beantwortet Anfragen der Web-App. Beim Start werden die Profile aus dem Flash geladen (#30).
 *         Mit dem Build-Flag MAKROPAD_TEST_TEXT tippt jede Eingabe ein eigenes Wort, um die Hardware zu prüfen (#43).
 */
#include <Arduino.h>

#include "actions.h"
#include "config.h"
#include "debouncer.h"
#include "encoder.h"
#include "profile_store.h"
#include "protocol.h"

#if MAKROPAD_TEST_TEXT
constexpr uint8_t HID_SPACE_KEY = 0x2C;
constexpr uint8_t HID_ENTER_KEY = 0x28;
const char* const TEST_KEY_TEXT[NUM_KEYS] = {"taste1\n", "taste2\n", "taste3\n", "taste4\n"};
#endif

Debouncer debouncers[NUM_KEYS] = {Debouncer(DEBOUNCE_MS), Debouncer(DEBOUNCE_MS), Debouncer(DEBOUNCE_MS),
                                  Debouncer(DEBOUNCE_MS)};

QuadratureDecoder encoder(ENCODER_STEPS_PER_DETENT);
Debouncer encoderButton(DEBOUNCE_MS);

#if MAKROPAD_TEST_TEXT
// Test mode (build flag only): every input types its own word, so the hardware can be checked in Notepad.
// Letters a..x and digits are layout independent as raw HID codes (y and z are not used).
void typeWord(const char* text) {
  for (; *text != '\0'; text++) {
    const char c = *text;
    uint8_t key = 0;
    if (c >= 'a' && c <= 'x') key = 0x04 + (c - 'a');
    else if (c >= '1' && c <= '9') key = 0x1E + (c - '1');
    else if (c == ' ') key = HID_SPACE_KEY;
    else if (c == '\n') key = HID_ENTER_KEY;
    if (key == 0) continue;
    const Step step = press(0, key);
    playSteps(&step, 1);
  }
}
#endif

void setup() {
  Serial.begin(115200);  // USB serial for the protocol (baud rate is irrelevant for USB)
  neopixelWrite(STATUS_LED_PIN, 0, 0, 0);  // keep the onboard RGB LED off (its state is random after power-up)
  for (uint8_t i = 0; i < NUM_KEYS; i++) {
    pinMode(KEY_PINS[i], INPUT_PULLUP);  // key connects pin to GND, so LOW = pressed
  }
  pinMode(ENCODER_PIN_A, INPUT_PULLUP);
  pinMode(ENCODER_PIN_B, INPUT_PULLUP);
  pinMode(ENCODER_PIN_BUTTON, INPUT_PULLUP);
  profileStore.begin();  // load stored profiles from flash (#30)
  initKeyboard();
}

void loop() {
  const uint32_t now = millis();

  pollSerial();  // answer requests of the web app, see docs/protokoll-v1.md

  const int8_t turn = encoder.update(digitalRead(ENCODER_PIN_A) == HIGH, digitalRead(ENCODER_PIN_B) == HIGH);
  if (turn != 0) {
#if MAKROPAD_DEBUG
    Serial.printf("ENC %+d\n", turn);
#endif
    // Turning is not assigned in the MVP (R12 is only a Could).
#if MAKROPAD_TEST_TEXT
    typeWord(turn > 0 ? "rechts\n" : "links\n");
#endif
  }

  // Press on the encoder switches to the next profile (R4).
  if (encoderButton.update(digitalRead(ENCODER_PIN_BUTTON) == LOW, now) && encoderButton.pressed()) {
    const uint8_t profile = nextProfile();
#if MAKROPAD_TEST_TEXT
    typeWord("klick\n");
#endif
#if MAKROPAD_DEBUG
    Serial.printf("Profile %u\n", profile + 1);
#else
    (void)profile;
#endif
  }

  for (uint8_t i = 0; i < NUM_KEYS; i++) {
    const bool raw = digitalRead(KEY_PINS[i]) == LOW;
    if (!debouncers[i].update(raw, now)) continue;
    if (!debouncers[i].pressed()) continue;  // only react to the press, not the release

#if MAKROPAD_DEBUG
    Serial.printf("T%u pressed\n", i + 1);
#endif
#if MAKROPAD_TEST_TEXT
    typeWord(TEST_KEY_TEXT[i]);
    continue;
#endif
    const KeyAction& action = actionForKey(i);
    if (action.steps != nullptr) playSteps(action.steps, action.count);
  }
}
