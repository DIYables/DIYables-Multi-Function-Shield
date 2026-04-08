/*
 * Multi-Function Shield - Temperature Example
 *
 * Reads the LM35 temperature sensor and shows Celsius on the display.
 * Note: Requires jumper J1 removed (pin A4).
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

void setup() {
  Serial.begin(9600);
  MFS.begin();
  MFS.display.print(0);
}

void loop() {
  MFS.loop();

  if (millis() - lastUpdate >= 500) {
    lastUpdate = millis();

    float temp = MFS.readTemperature();
    MFS.display.print(temp, 1);

    Serial.print("Temp: ");
    Serial.print(temp, 1);
    Serial.println(" C");
  }
}
