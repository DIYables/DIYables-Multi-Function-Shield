/*
 * Multi-Function Shield - Potentiometer Example
 *
 * Reads the potentiometer and shows the percentage on the display.
 *
 * NOTE: The potentiometer on the shield is a multi-turn trimmer.
 * You need to rotate it MANY turns to go from 0% to 100%.
 * If the value stays at 0% or 100%, rotate in the opposite direction.
 *
 * Hardware: DIYables Multi-Function Shield
 *
 * COMPATIBLE Multi-Function Shield:
 * - https://diyables.io/products/multi-function-shield-for-arduino-uno-mega
 *
 * TESTED HARDWARE:
 * - Arduino Uno R3
 * - Arduino Uno R4 WiFi
 * - Arduino Uno R4 Minima
 * - Arduino Mega
 * - Arduino Due
 * - Arduino Giga
 * - DIYables STEM V3: https://diyables.io/stem-v3
 * - DIYables STEM V4 IoT: https://diyables.io/stem-v4-iot
 * - DIYables STEM V4B IoT: https://diyables.io/stem-v4b-iot
 * - DIYables STEM V4 Edu: https://diyables.io/stem-v4-edu
 * - DIYables MEGA2560 R3: https://diyables.io/atmega2560-board
 * - DIYables ESP32 S3, Uno-form factor: https://diyables.io/esp32-s3-uno
 * - It is expected to work with other boards
 */

#include <DIYables_MultiFuncShield.h>

unsigned long lastUpdate = 0;
float lastPct = -1;

void setup() {
  Serial.begin(9600);
  MFS.begin();
  Serial.println("Rotate potentiometer knob (multi-turn trimmer).");
  Serial.println("It requires many turns to go from 0% to 100%.");
}

void loop() {
  MFS.loop();

  if (millis() - lastUpdate >= 500) {
    lastUpdate = millis();

    int raw = MFS.readPot();
    float pct = MFS.readPotPercent();

    Serial.print("Raw: ");
    Serial.print(raw);
    Serial.print("  Percent: ");
    Serial.print(pct, 1);
    Serial.print("%");

    if (pct <= 0.1)
      Serial.print("  ← MIN (rotate clockwise to increase)");
    else if (pct >= 99.9)
      Serial.print("  ← MAX (rotate counter-clockwise to decrease)");

    Serial.println();
    lastPct = pct;
  }
}
