/*
 * Multi-Function Shield - Display Example
 *
 * Cycles through display features every 3 seconds:
 *   1. Integer number
 *   2. Integer with leading zeros
 *   3. Float number
 *   4. Text string with letters
 *   5. Text string with dot
 *   6. Degree symbol + C (special chars)
 *   7. Dashes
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

uint8_t step = 0;
unsigned long lastUpdate = 0;

void setup() {
  MFS.begin();
}

void loop() {
  MFS.loop();

  if (millis() - lastUpdate >= 3000) {
    lastUpdate = millis();

    switch (step) {
      case 0:
        // Integer: "  42"
        MFS.display.print(42);
        break;

      case 1:
        // Integer with leading zeros: "0042"
        MFS.display.print(42, true);
        break;

      case 2:
        // Float with 2 decimals: "3.14"
        MFS.display.print(3.14, 2);
        break;

      case 3:
        // Text string: "HELP"
        MFS.display.print("HELP");
        break;

      case 4:
        // Text with dot: "Ab.Cd"
        MFS.display.print("Ab.Cd");
        break;

      case 5:
        // Degree + C using special chars: "25°C"
        MFS.display.clear();
        MFS.display.setNumber(1, 2);
        MFS.display.setNumber(2, 5);
        MFS.display.setChar(3, SegChars::DEGREE);
        MFS.display.setChar(4, SegChars::C);
        MFS.display.show();
        break;

      case 6:
        // Dashes: "----"
        MFS.display.print("----");
        break;
    }

    step = (step + 1) % 7;
  }
}
