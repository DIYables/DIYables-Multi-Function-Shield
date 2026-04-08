/*
 * Copyright (c) 2025, DIYables.io. All rights reserved.
 */

#include "DIYables_MultiFuncShield.h"

DIYables_MultiFuncShield MFS;

// ══════════════════════════════════════
//  MFS_Button
// ══════════════════════════════════════

MFS_Button::MFS_Button(int pin) {
    _pin = pin;
    _debounceTime = 50;
    _lastDebounceTime = 0;
    _prevSteadyState  = HIGH;
    _lastSteadyState  = HIGH;
    _lastFlickerState = HIGH;
}

void MFS_Button::begin() {
    pinMode(_pin, INPUT_PULLUP);
    _prevSteadyState  = digitalRead(_pin);
    _lastSteadyState  = _prevSteadyState;
    _lastFlickerState = _prevSteadyState;
}

void MFS_Button::setDebounceTime(unsigned long time) {
    _debounceTime = time;
}

bool MFS_Button::isPressed() {
    // Active LOW: pressed = HIGH → LOW transition
    return (_prevSteadyState == HIGH && _lastSteadyState == LOW);
}

bool MFS_Button::isReleased() {
    return (_prevSteadyState == LOW && _lastSteadyState == HIGH);
}

void MFS_Button::loop() {
    int currentState = digitalRead(_pin);
    unsigned long now = millis();

    if (currentState != _lastFlickerState) {
        _lastDebounceTime = now;
        _lastFlickerState = currentState;
    }

    if ((now - _lastDebounceTime) >= _debounceTime) {
        _prevSteadyState = _lastSteadyState;
        _lastSteadyState = currentState;
    }
}

// ══════════════════════════════════════
//  MFS_LED (active LOW)
// ══════════════════════════════════════

MFS_LED::MFS_LED(int pin) {
    _pin = pin;
    _on = false;
    _blinking = false;
    _blinkOnTime = 0;
    _blinkOffTime = 0;
    _lastToggleTime = 0;
}

void MFS_LED::begin() {
    pinMode(_pin, OUTPUT);
    _write(false);
}

void MFS_LED::_write(bool on) {
    // Active LOW: on → LOW, off → HIGH
    digitalWrite(_pin, on ? LOW : HIGH);
}

void MFS_LED::turnON() {
    _on = true;
    _blinking = false;
    _write(true);
}

void MFS_LED::turnOFF() {
    _on = false;
    _blinking = false;
    _write(false);
}

void MFS_LED::toggle() {
    _on = !_on;
    _blinking = false;
    _write(_on);
}

void MFS_LED::blink(unsigned long onTime, unsigned long offTime) {
    _blinkOnTime = onTime;
    _blinkOffTime = offTime;
    _blinking = true;
    _on = true;
    _lastToggleTime = millis();
    _write(true);
}

void MFS_LED::blink(unsigned long interval) {
    blink(interval, interval);
}

bool MFS_LED::isOn() {
    return _on;
}

void MFS_LED::loop() {
    if (!_blinking) return;

    unsigned long now = millis();
    unsigned long elapsed = now - _lastToggleTime;

    if (_on && elapsed >= _blinkOnTime) {
        _on = false;
        _write(false);
        _lastToggleTime = now;
    } else if (!_on && elapsed >= _blinkOffTime) {
        _on = true;
        _write(true);
        _lastToggleTime = now;
    }
}

// ══════════════════════════════════════
//  MFS_Buzzer (active LOW)
// ══════════════════════════════════════

MFS_Buzzer::MFS_Buzzer(int pin) {
    _pin = pin;
    _state = IDLE;
    _delayTime = 0;
    _beepTime = 0;
    _startTime = 0;
}

void MFS_Buzzer::begin() {
    pinMode(_pin, OUTPUT);
    digitalWrite(_pin, HIGH);  // OFF (active LOW)
}

void MFS_Buzzer::beep(unsigned long beepTime) {
    beep(beepTime, 0);
}

void MFS_Buzzer::beep(unsigned long beepTime, unsigned long delayTime) {
    _beepTime  = beepTime;
    _delayTime = delayTime;
    _startTime = millis();

    if (delayTime > 0) {
        _state = DELAY;
    } else {
        _state = BEEPING;
        digitalWrite(_pin, LOW);   // ON (active LOW)
    }
}

void MFS_Buzzer::stop() {
    digitalWrite(_pin, HIGH);  // OFF (active LOW)
    _state = IDLE;
}

bool MFS_Buzzer::isBeeping() {
    return _state == BEEPING;
}

void MFS_Buzzer::loop() {
    switch (_state) {
        case IDLE:
            break;

        case DELAY:
            if ((unsigned long)(millis() - _startTime) >= _delayTime) {
                _state = BEEPING;
                _startTime = millis();
                digitalWrite(_pin, LOW);   // ON (active LOW)
            }
            break;

        case BEEPING:
            if ((unsigned long)(millis() - _startTime) >= _beepTime) {
                _state = IDLE;
                digitalWrite(_pin, HIGH);  // OFF (active LOW)
            }
            break;
    }
}

// ══════════════════════════════════════
//  MFS_Display (74HC595 4-digit 7-segment)
// ══════════════════════════════════════

const byte MFS_Display::PATTERNS[16] = {
    B11000000,  // 0
    B11111001,  // 1
    B10100100,  // 2
    B10110000,  // 3
    B10011001,  // 4
    B10010010,  // 5
    B10000010,  // 6
    B11111000,  // 7
    B10000000,  // 8
    B10010000,  // 9
    B10111111,  // - (dash)
    B11110111,  // _ (underscore)
    B11000110,  // C
    B10000110,  // E
    B10001110,  // F
    B10011100   // ° (degree)
};

//  a-z segment patterns (active LOW: 0=ON, 1=OFF)
//  Segments: bit0=a bit1=b bit2=c bit3=d bit4=e bit5=f bit6=g bit7=dp
const byte MFS_Display::ALPHA_MAP[26] = {
    0x88,  // A = a,b,c,e,f,g
    0x83,  // b = c,d,e,f,g
    0xC6,  // C = a,d,e,f
    0xA1,  // d = b,c,d,e,g
    0x86,  // E = a,d,e,f,g
    0x8E,  // F = a,e,f,g
    0xC2,  // G = a,c,d,e,f
    0x89,  // H = b,c,e,f,g
    0xCF,  // I = e,f
    0xF1,  // J = b,c,d,e
    0xFF,  // K = (blank, not displayable)
    0xC7,  // L = d,e,f
    0xFF,  // M = (blank, not displayable)
    0xAB,  // n = c,e,g
    0xA3,  // o = c,d,e,g
    0x8C,  // P = a,b,e,f,g
    0x98,  // q = a,b,c,f,g
    0xAF,  // r = e,g
    0x92,  // S = a,c,d,f,g  (same as 5)
    0x87,  // t = d,e,f,g
    0xC1,  // U = b,c,d,e,f
    0xE3,  // v = c,d,e
    0xFF,  // W = (blank, not displayable)
    0xFF,  // X = (blank, not displayable)
    0x91,  // y = b,c,d,f,g
    0xA4   // Z = a,b,d,e,g  (same as 2)
};

byte MFS_Display::_charToPattern(char ch) {
    if (ch >= '0' && ch <= '9') return PATTERNS[ch - '0'];
    if (ch >= 'A' && ch <= 'Z') return ALPHA_MAP[ch - 'A'];
    if (ch >= 'a' && ch <= 'z') return ALPHA_MAP[ch - 'a'];
    if (ch == '-') return PATTERNS[10];
    if (ch == '_') return PATTERNS[11];
    return 0xFF;  // blank (space or unknown)
}

MFS_Display::MFS_Display(int sclk, int rclk, int dio) {
    _sclk = sclk;
    _rclk = rclk;
    _dio  = dio;

    for (int i = 0; i < 4; i++) {
        _digitSets[i]   = 0xFF;
        _digitValues[i] = 0xFF;
    }
    _digitDots = 0x00;
}

void MFS_Display::begin() {
    pinMode(_sclk, OUTPUT);
    pinMode(_rclk, OUTPUT);
    pinMode(_dio,  OUTPUT);
}

void MFS_Display::clear() {
    _digitDots = 0x00;
    for (int i = 0; i < 4; i++)
        _digitSets[i] = 0xFF;
}

void MFS_Display::setDot(int pos) {
    if (pos < 1 || pos > 4) return;
    _digitDots |= 1 << (pos - 1);
}

void MFS_Display::setNumber(int pos, int value) {
    if (pos < 1 || pos > 4) return;
    if (value < 0 || value > 9) return;
    _digitSets[pos - 1] = PATTERNS[value];
}

void MFS_Display::setChar(int pos, SegChars value) {
    if (pos < 1 || pos > 4) return;

    switch (value) {
        case SegChars::DASH:       _digitSets[pos - 1] = PATTERNS[10]; break;
        case SegChars::UNDERSCORE: _digitSets[pos - 1] = PATTERNS[11]; break;
        case SegChars::C:          _digitSets[pos - 1] = PATTERNS[12]; break;
        case SegChars::E:          _digitSets[pos - 1] = PATTERNS[13]; break;
        case SegChars::F:          _digitSets[pos - 1] = PATTERNS[14]; break;
        case SegChars::DEGREE:     _digitSets[pos - 1] = PATTERNS[15]; break;
    }
}

void MFS_Display::setChar(int pos, char ch) {
    if (pos < 1 || pos > 4) return;
    _digitSets[pos - 1] = _charToPattern(ch);
}

void MFS_Display::print(const char* text) {
    clear();
    int pos = 1;
    for (int i = 0; text[i] != '\0' && pos <= 4; i++) {
        if (text[i] == '.' && pos > 1) {
            // Attach dot to previous digit instead of using a position
            setDot(pos - 1);
        } else {
            setChar(pos, text[i]);
            pos++;
        }
    }
    show();
}

void MFS_Display::show() {
    for (int i = 0; i < 4; i++)
        _digitValues[i] = _digitSets[i];
}

void MFS_Display::loop() {
    for (int i = 0; i < 4; i++) {
        int digit = 0x01 << i;
        int value = _digitValues[i];

        if (_digitDots & (1 << i))
            value &= 0x7F;

        _shift(value);
        _shift(digit);
        digitalWrite(_rclk, LOW);
        digitalWrite(_rclk, HIGH);
    }
}

void MFS_Display::_shift(byte value) {
    for (byte i = 0; i < 8; i++) {
        digitalWrite(_dio, (value & 0x80) ? HIGH : LOW);
        value <<= 1;
        digitalWrite(_sclk, LOW);
        digitalWrite(_sclk, HIGH);
    }
}

void MFS_Display::_setInt(int number, bool zeroPadding) {
    if (number > 9999)
        number %= 10000;
    else if (number < -999)
        number %= 1000;

    int numberAbs = abs(number);
    int digitNum;

    if (numberAbs >= 1000)      digitNum = 4;
    else if (numberAbs >= 100)  digitNum = 3;
    else if (numberAbs >= 10)   digitNum = 2;
    else                        digitNum = 1;

    if (number < 0)
        digitNum++;

    int denominator = 10000;
    for (int pos = 1; pos <= 4; pos++) {
        denominator /= 10;
        if (!zeroPadding && pos <= (4 - digitNum))
            continue;

        if (number < 0) {
            setChar(pos, SegChars::DASH);
            number *= -1;
        } else {
            int d = number / denominator;
            number = number % denominator;
            setNumber(pos, d);
        }
    }
}

void MFS_Display::print(int number, bool zeroPadding) {
    clear();
    _setInt(number, zeroPadding);
    show();
}

void MFS_Display::print(float number, int decimalPlaces, bool zeroPadding) {
    clear();
    if (decimalPlaces > 3) decimalPlaces = 3;
    else if (decimalPlaces < 0) decimalPlaces = 0;

    if (decimalPlaces != 0)
        setDot(4 - decimalPlaces);

    int integer = (int)(number * pow(10, decimalPlaces));
    _setInt(integer, zeroPadding);
    show();
}

// ══════════════════════════════════════
//  DIYables_MultiFuncShield
// ══════════════════════════════════════

DIYables_MultiFuncShield::DIYables_MultiFuncShield() :
    display(MFS_DISPLAY_CLOCK, MFS_DISPLAY_LATCH, MFS_DISPLAY_DATA),
    button1(MFS_BUTTON_S1_PIN),
    button2(MFS_BUTTON_S2_PIN),
    button3(MFS_BUTTON_S3_PIN),
    led1(MFS_LED_D1_PIN),
    led2(MFS_LED_D2_PIN),
    led3(MFS_LED_D3_PIN),
    led4(MFS_LED_D4_PIN),
    buzzer(MFS_BUZZER_PIN),
    _refVoltage(5.0f),
    _adcMax(1024),
    _potPin(MFS_POT_PIN),
    _lm35Pin(MFS_LM35_PIN),
    _tempIndex(0),
    _tempPrimed(false)
{
    _buttons[0] = &button1;
    _buttons[1] = &button2;
    _buttons[2] = &button3;

    _leds[0] = &led1;
    _leds[1] = &led2;
    _leds[2] = &led3;
    _leds[3] = &led4;

    memset(_tempSamples, 0, sizeof(_tempSamples));
}

DIYables_MultiFuncShield::DIYables_MultiFuncShield(const MFS_Pins& pins) :
    display(pins.dispClock, pins.dispLatch, pins.dispData),
    button1(pins.button1),
    button2(pins.button2),
    button3(pins.button3),
    led1(pins.led1),
    led2(pins.led2),
    led3(pins.led3),
    led4(pins.led4),
    buzzer(pins.buzzer),
    _refVoltage(5.0f),
    _adcMax(1024),
    _potPin(pins.pot),
    _lm35Pin(pins.lm35),
    _tempIndex(0),
    _tempPrimed(false)
{
    _buttons[0] = &button1;
    _buttons[1] = &button2;
    _buttons[2] = &button3;

    _leds[0] = &led1;
    _leds[1] = &led2;
    _leds[2] = &led3;
    _leds[3] = &led4;

    memset(_tempSamples, 0, sizeof(_tempSamples));
}

void DIYables_MultiFuncShield::begin() {
    _detectPlatform();

    display.begin();
    button1.begin();
    button2.begin();
    button3.begin();
    led1.begin();
    led2.begin();
    led3.begin();
    led4.begin();
    buzzer.begin();
}

void DIYables_MultiFuncShield::loop() {
    display.loop();
    button1.loop();
    button2.loop();
    button3.loop();
    led1.loop();
    led2.loop();
    led3.loop();
    led4.loop();
    buzzer.loop();
}

// ── Indexed Access ──

MFS_Button& DIYables_MultiFuncShield::button(uint8_t num) {
    if (num >= 1 && num <= 3) return *_buttons[num - 1];
    return *_buttons[0];
}

MFS_LED& DIYables_MultiFuncShield::led(uint8_t num) {
    if (num >= 1 && num <= 4) return *_leds[num - 1];
    return *_leds[0];
}

// ── LED Convenience ──

void DIYables_MultiFuncShield::allLedsOn() {
    for (uint8_t i = 0; i < 4; i++) _leds[i]->turnON();
}

void DIYables_MultiFuncShield::allLedsOff() {
    for (uint8_t i = 0; i < 4; i++) _leds[i]->turnOFF();
}

void DIYables_MultiFuncShield::allLedsBlink(unsigned long interval) {
    for (uint8_t i = 0; i < 4; i++) _leds[i]->blink(interval);
}

void DIYables_MultiFuncShield::allLedsBlink(unsigned long onTime, unsigned long offTime) {
    for (uint8_t i = 0; i < 4; i++) _leds[i]->blink(onTime, offTime);
}

// ── Potentiometer ──

int DIYables_MultiFuncShield::readPot() {
    return analogRead(_potPin);
}

float DIYables_MultiFuncShield::readPotPercent() {
    return (analogRead(_potPin) * 100.0f) / (_adcMax - 1);
}

// ── Temperature Sensor (LM35) ──

float DIYables_MultiFuncShield::readTemperature() {
    int reading = analogRead(_lm35Pin);

    // Prime buffer on first read to avoid cold-start averaging with zeros
    if (!_tempPrimed) {
        for (uint8_t i = 0; i < 4; i++)
            _tempSamples[i] = reading;
        _tempPrimed = true;
    }

    _tempSamples[_tempIndex] = reading;
    _tempIndex = (_tempIndex + 1) % 4;

    long sum = 0;
    for (uint8_t i = 0; i < 4; i++)
        sum += _tempSamples[i];
    int avg = sum / 4;

    // LM35: 10 mV per °C
    float voltage = (avg * _refVoltage) / _adcMax;
    return voltage * 100.0f;
}

// ── Platform Detection ──

void DIYables_MultiFuncShield::_detectPlatform() {
    _refVoltage = 5.0f;
    _adcMax     = 1024;

#if defined(ARDUINO_ARCH_RENESAS)
    // Arduino Uno R4 Minima / WiFi — 14-bit ADC, 5V reference
    _refVoltage = 5.0f;
    _adcMax     = 16384;
    analogReadResolution(14);
#elif defined(ARDUINO_ARCH_SAMD) || defined(ARDUINO_ARCH_SAM)
    _refVoltage = 3.3f;
    _adcMax     = 4096;
    analogReadResolution(12);
#elif defined(ESP32)
    _refVoltage = 3.3f;
    _adcMax     = 4096;
#elif defined(ARDUINO_ARCH_RP2040)
    _refVoltage = 3.3f;
    _adcMax     = 4096;
#elif defined(ARDUINO_ARCH_STM32)
    _refVoltage = 3.3f;
    _adcMax     = 4096;
#endif
}
