/*
 * Multi-Function Shield - Custom Pins Example
 *
 * Shows how to use custom pin mapping for boards with
 * Uno form factor but different GPIO numbering.
 * This example uses the DIYables ESP32-S3 Uno as a reference:
 * https://diyables.io/products/esp32-s3-development-board-with-esp32-s3-wroom-1-n16r8-wifi-bluetooth-uno-compatible-form-factor-works-with-arduino-ide
 *
 * Pin mapping (Uno → ESP32-S3 GPIO):
 *   D3  → IO17    D10 → IO10    A0 → IO2
 *   D4  → IO19    D11 → IO11    A1 → IO1
 *   D7  → IO14    D12 → IO13    A2 → IO7
 *   D8  → IO21    D13 → IO12    A3 → IO6
 *                                A4 → IO5
 *
 * Hardware: DIYables Multi-Function Shield + DIYables ESP32-S3 Uno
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

// ESP32-S3 Uno pin mapping
MFS_Pins espPins() {
  MFS_Pins p;
  p.led1      = 12;   // D13 → IO12
  p.led2      = 13;   // D12 → IO13
  p.led3      = 11;   // D11 → IO11
  p.led4      = 10;   // D10 → IO10
  p.button1   = 1;    // A1  → IO1
  p.button2   = 7;    // A2  → IO7
  p.button3   = 6;    // A3  → IO6
  p.buzzer    = 17;   // D3  → IO17
  p.dispLatch = 19;   // D4  → IO19
  p.dispClock = 14;   // D7  → IO14
  p.dispData  = 21;   // D8  → IO21
  p.pot       = 2;    // A0  → IO2
  p.lm35      = 5;    // A4  → IO5
  return p;
}

DIYables_MultiFuncShield MFS(espPins());

void setup() {
  Serial.begin(115200);
  MFS.begin();

  MFS.display.print("ESP3");
  delay(2000);
}

unsigned long lastUpdate = 0;
uint8_t mode = 0;

void loop() {
  MFS.loop();

  // Cycle through demos every 3 seconds
  if (millis() - lastUpdate >= 3000) {
    lastUpdate = millis();

    switch (mode) {
      case 0:
        // Show potentiometer percentage
        MFS.display.print((int)MFS.readPotPercent());
        Serial.println("Mode: Potentiometer");
        break;

      case 1:
        // Blink all LEDs
        MFS.allLedsBlink(500);
        MFS.display.print("LEd");
        Serial.println("Mode: LEDs blink");
        break;

      case 2:
        // Beep buzzer
        MFS.buzzer.beep(200);
        MFS.display.print("bEEP");
        Serial.println("Mode: Buzzer beep");
        break;

      case 3:
        // Show temperature
        MFS.allLedsOff();
        MFS.display.print(MFS.readTemperature(), 1);
        Serial.println("Mode: Temperature");
        break;
    }

    mode = (mode + 1) % 4;
  }

  // Button feedback
  if (MFS.button1.isPressed()) {
    Serial.println("Button 1 pressed");
    MFS.display.print("bt 1");
  }
  if (MFS.button2.isPressed()) {
    Serial.println("Button 2 pressed");
    MFS.display.print("bt 2");
  }
  if (MFS.button3.isPressed()) {
    Serial.println("Button 3 pressed");
    MFS.display.print("bt 3");
  }
}
