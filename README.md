# DIYables Multi-Function Shield Library

Self-contained Arduino library for the [**DIYables Multi-Function Shield**](https://diyables.io/products/multi-function-shield-for-arduino-uno-mega). No external dependencies — all component drivers are built in.

![DIYables Multi-Function Shield](https://diyables.io/images/products/multi-function-shield-for-arduino-1.jpg)

## Built-in Components

| Component | Access | Notes |
|---|---|---|
| 4-digit 7-segment display | `MFS.display` | Via 74HC595 shift register |
| 3 buttons | `MFS.button1` … `MFS.button3` or `MFS.button(1‑3)` | Active LOW, internal pullup, 50 ms debounce |
| 4 LEDs | `MFS.led1` … `MFS.led4` or `MFS.led(1‑4)` | Active LOW |
| Buzzer | `MFS.buzzer` | Pin 3 |
| Potentiometer | `MFS.readPot()` / `MFS.readPotPercent()` | Analog A0 |

## Interfaces (Pin Headers)

| Interface | Access | Notes |
|---|---|---|
| LM35 temperature | `MFS.readTemperature()` | Analog A4, jumper selects pull-up |
| DS18B20 (1-Wire) | — | A4, jumper selects pull-up |
| IR receiver | — | Pin 2 |
| I2C (SDA / SCL) | — | A4 / A5 |
| Servo / PWM | — | Pins 5, 6, 9 |

## Tested Hardware

| Board | Tested |
|---|:---:|
| Arduino Uno R3 | ✅ |
| Arduino Uno R4 WiFi | ✅ |
| Arduino Uno R4 Minima | ✅ |
| Arduino Mega | ✅ |
| Arduino Due | ✅ |
| Arduino Giga | ✅ |
| [DIYables STEM V4 IoT *(works like Arduino Uno R4 WiFi)*](https://diyables.io/products/diyables-stem-v4-iot-fully-compatible-with-arduino-uno-r4-wifi) | ✅ |
| [DIYables STEM V4B IoT *(works like Arduino Uno R4 WiFi)*](https://diyables.io/products/diyables-stem-v4b-iot-development-board-compatible-with-arduino-uno-r4-wifi-ra4m1-32-bit-arm-cortex-m4-with-esp32-s3-wifi-bluetooth-usb-c-for-learning-prototyping-education) | ✅ |
| [DIYables STEM V3 *(works like Arduino Uno R3)*](https://diyables.io/products/diyables-stem-v3-fully-compatible-with-arduino-uno-r3) | ✅ |
| [DIYables STEM V4 Edu *(works like Arduino Uno R4 Minima)*](https://diyables.io/stem-v4-edu) | ✅ |
| [DIYables MEGA2560 R3 *(works like Arduino Mega 2560 Rev3)*](https://diyables.io/atmega2560-board) | ✅ |
| [DIYables ESP32 S3, Uno-form factor](https://diyables.io/products/esp32-s3-development-board-with-esp32-s3-wroom-1-n16r8-wifi-bluetooth-uno-compatible-form-factor-works-with-arduino-ide) | ✅ |
| Other boards | Not yet, expected to work |

## Tutorials

- [Arduino Uno - Multi-Function Shield](https://arduinogetstarted.com/tutorials/arduino-multi-function-shield)
- [Arduino Uno R4 - Multi-Function Shield](https://newbiely.com/tutorials/arduino-uno-r4/arduino-uno-r4-multi-function-shield)
- [Arduino Mega - Multi-Function Shield](https://newbiely.com/tutorials/arduino-mega/arduino-mega-multi-function-shield)
- [Arduino Giga R1 WiFi - Multi-Function Shield](https://newbiely.com/tutorials/arduino-giga/arduino-giga-r1-wifi-multi-function-shield)

## API Reference

See [DIYables Multi-Function Shield Library Reference](https://arduinogetstarted.com/reference/library/diyables-multi-function-shiel-library) for the complete API documentation.

## Pin Mapping

| Function | Pin |
|---|---|
| LED 1 | 13 |
| LED 2 | 12 |
| LED 3 | 11 |
| LED 4 | 10 |
| Button 1 | A1 |
| Button 2 | A2 |
| Button 3 | A3 |
| Buzzer | 3 |
| Display LATCH | 4 |
| Display CLOCK | 7 |
| Display DATA | 8 |
| Potentiometer | A0 |
| LM35 / DS18B20 / I2C SDA | A4 |
| I2C SCL | A5 |
| IR Receiver | 2 |
| Servo / PWM | 5, 6, 9 |

## Platform Support

Uses only Arduino standard APIs (`digitalRead`, `analogRead`, `millis`, etc.) — compatible with AVR, SAMD, SAM, ESP32, RP2040, STM32, and other Arduino-compatible boards.

## License

BSD — see [license.txt](license.txt).