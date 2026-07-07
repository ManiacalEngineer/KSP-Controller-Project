/*
 * KSP Stage Button — Arduino Uno R4 WiFi + Kerbal Simpit
 *
 * Sends STAGE_ACTION to Kerbal Space Program when a breadboard button is pressed.
 * Serial: 115200 baud (must match KerbalSimpit Settings.cfg).
 *
 * Wiring (INPUT_PULLUP — no external resistor needed):
 *   Button leg 1 -> D2
 *   Button leg 2 -> GND
 *
 * Upload with KSP closed (or close the Simpit serial port first), then launch KSP.
 * Board: Arduino Uno R4 WiFi
 * Library: KerbalSimpit (KerbalSimpitRevamped-Arduino v2.4.0)
 */

#include <KerbalSimpit.h>

const int STAGE_BUTTON_PIN = 2;
const unsigned long DEBOUNCE_MS = 50;

KerbalSimpit simpit(Serial);

int lastStableReading = HIGH;
int lastRawReading = HIGH;
unsigned long lastDebounceTime = 0;

void setup() {
  pinMode(STAGE_BUTTON_PIN, INPUT_PULLUP);
  pinMode(LED_BUILTIN, OUTPUT);
  digitalWrite(LED_BUILTIN, HIGH);

  Serial.begin(115200);

  while (!simpit.init()) {
    delay(100);
  }

  digitalWrite(LED_BUILTIN, LOW);
  simpit.printToKSP("Stage button connected", PRINT_TO_SCREEN);
}

void loop() {
  simpit.update();

  int reading = digitalRead(STAGE_BUTTON_PIN);

  if (reading != lastRawReading) {
    lastDebounceTime = millis();
  }
  lastRawReading = reading;

  if ((millis() - lastDebounceTime) >= DEBOUNCE_MS) {
    if (reading != lastStableReading) {
      lastStableReading = reading;

      // INPUT_PULLUP: LOW = pressed
      if (lastStableReading == LOW) {
        simpit.activateAction(STAGE_ACTION);
      }
    }
  }

  // LED on while button is held
  digitalWrite(LED_BUILTIN, lastStableReading == LOW ? HIGH : LOW);
}
