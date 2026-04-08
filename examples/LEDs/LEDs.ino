/*
 * Multi-Function Shield - LEDs Example
 *
 * Demonstrates turn on, turn off, and blink for each LED.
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

void setup() {
  Serial.begin(9600);
  MFS.begin();

  // Turn on all LEDs one by one
  Serial.println("Turn ON LEDs one by one");
  for (uint8_t i = 1; i <= 4; i++) {
    MFS.led(i).turnON();
    delay(500);
  }
  delay(1000);

  // Turn off all LEDs one by one
  Serial.println("Turn OFF LEDs one by one");
  for (uint8_t i = 1; i <= 4; i++) {
    MFS.led(i).turnOFF();
    delay(500);
  }
  delay(1000);

  // Blink individual LED (LED 1 only)
  Serial.println("Blink LED 1 individually");
  MFS.led(1).blink(300);
  unsigned long start = millis();
  while (millis() - start < 3000)
    MFS.loop();
  MFS.led(1).turnOFF();
  delay(1000);

  // Blink all LEDs together
  Serial.println("Blink all LEDs together");
  MFS.allLedsBlink(500);
}

void loop() {
  MFS.loop();
}
