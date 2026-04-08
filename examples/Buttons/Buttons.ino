/*
 * Multi-Function Shield - Buttons Example
 *
 * Detects button presses and releases, prints to Serial Monitor.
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
}

void loop() {
  MFS.loop();

  if (MFS.button1.isPressed())  Serial.println("Button 1 pressed");
  if (MFS.button1.isReleased()) Serial.println("Button 1 released");

  if (MFS.button2.isPressed())  Serial.println("Button 2 pressed");
  if (MFS.button2.isReleased()) Serial.println("Button 2 released");

  if (MFS.button3.isPressed())  Serial.println("Button 3 pressed");
  if (MFS.button3.isReleased()) Serial.println("Button 3 released");
}
