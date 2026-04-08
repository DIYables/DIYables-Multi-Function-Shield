/*
 * Copyright (c) 2025, DIYables.io. All rights reserved.
 *
 * Redistribution and use in source and binary forms, with or without
 * modification, are permitted provided that the following conditions
 * are met:
 *
 * - Redistributions of source code must retain the above copyright
 *   notice, this list of conditions and the following disclaimer.
 *
 * - Redistributions in binary form must reproduce the above copyright
 *   notice, this list of conditions and the following disclaimer in the
 *   documentation and/or other materials provided with the distribution.
 *
 * - Neither the name of the DIYables.io nor the names of its
 *   contributors may be used to endorse or promote products derived from
 *   this software without specific prior written permission.
 *
 * THIS SOFTWARE IS PROVIDED BY DIYABLES.IO "AS IS" AND ANY EXPRESS OR
 * IMPLIED WARRANTIES, INCLUDING, BUT NOT LIMITED TO, THE IMPLIED
 * WARRANTIES OF MERCHANTABILITY AND FITNESS FOR A PARTICULAR PURPOSE ARE
 * DISCLAIMED. IN NO EVENT SHALL DIYABLES.IO BE LIABLE FOR ANY DIRECT,
 * INDIRECT, INCIDENTAL, SPECIAL, EXEMPLARY, OR CONSEQUENTIAL DAMAGES
 * (INCLUDING, BUT NOT LIMITED TO, PROCUREMENT OF SUBSTITUTE GOODS OR
 * SERVICES; LOSS OF USE, DATA, OR PROFITS; OR BUSINESS INTERRUPTION)
 * HOWEVER CAUSED AND ON ANY THEORY OF LIABILITY, WHETHER IN CONTRACT,
 * STRICT LIABILITY, OR TORT (INCLUDING NEGLIGENCE OR OTHERWISE) ARISING
 * IN ANY WAY OUT OF THE USE OF THIS SOFTWARE, EVEN IF ADVISED OF THE
 * POSSIBILITY OF SUCH DAMAGE.
 */

#ifndef DIYables_MultiFuncShield_h
#define DIYables_MultiFuncShield_h

#include <Arduino.h>
#include "DIYables_MFS_Config.h"

// Pin configuration for boards with non-standard pin naming
struct MFS_Pins {
    int led1       = MFS_LED_D1_PIN;
    int led2       = MFS_LED_D2_PIN;
    int led3       = MFS_LED_D3_PIN;
    int led4       = MFS_LED_D4_PIN;
    int button1    = MFS_BUTTON_S1_PIN;
    int button2    = MFS_BUTTON_S2_PIN;
    int button3    = MFS_BUTTON_S3_PIN;
    int buzzer     = MFS_BUZZER_PIN;
    int dispLatch  = MFS_DISPLAY_LATCH;
    int dispClock  = MFS_DISPLAY_CLOCK;
    int dispData   = MFS_DISPLAY_DATA;
    int pot        = MFS_POT_PIN;
    int lm35       = MFS_LM35_PIN;
};

// 7-Segment display special characters
enum class SegChars {
    DASH,
    UNDERSCORE,
    C,
    E,
    F,
    DEGREE
};

// ══════════════════════════════════════
//  Internal Component Classes
// ══════════════════════════════════════

// ── Debounced Button (active LOW, internal pullup) ──
class MFS_Button {
public:
    MFS_Button(int pin);
    void begin();
    void setDebounceTime(unsigned long time);
    bool isPressed();
    bool isReleased();
    void loop();

private:
    int _pin;
    unsigned long _debounceTime;
    int _prevSteadyState;
    int _lastSteadyState;
    int _lastFlickerState;
    unsigned long _lastDebounceTime;
};

// ── LED (active LOW) ──
class MFS_LED {
public:
    MFS_LED(int pin);
    void begin();
    void turnON();
    void turnOFF();
    void toggle();
    void blink(unsigned long onTime, unsigned long offTime);
    void blink(unsigned long interval);
    bool isOn();
    void loop();

private:
    int _pin;
    bool _on;
    bool _blinking;
    unsigned long _blinkOnTime;
    unsigned long _blinkOffTime;
    unsigned long _lastToggleTime;
    void _write(bool on);
};

// ── Buzzer (active LOW) ──
class MFS_Buzzer {
public:
    MFS_Buzzer(int pin);
    void begin();
    void beep(unsigned long beepTime);
    void beep(unsigned long beepTime, unsigned long delayTime);
    void stop();
    bool isBeeping();
    void loop();

private:
    enum State : uint8_t { IDLE, DELAY, BEEPING };
    int _pin;
    State _state;
    unsigned long _delayTime;
    unsigned long _beepTime;
    unsigned long _startTime;
};

// ── 4-Digit 7-Segment Display (74HC595) ──
class MFS_Display {
public:
    MFS_Display(int sclk, int rclk, int dio);
    void begin();
    void clear();
    void setDot(int pos);
    void setNumber(int pos, int value);
    void setChar(int pos, SegChars value);
    void setChar(int pos, char ch);           // ASCII: '0'-'9', 'A'-'Z', 'a'-'z', '-', '_', ' '
    void show();
    void loop();
    void print(int number, bool zeroPadding = false);
    void print(float number, int decimalPlaces, bool zeroPadding = false);
    void print(const char* text);             // Display up to 4 characters

private:
    int _sclk, _rclk, _dio;
    byte _digitSets[4];
    byte _digitValues[4];
    byte _digitDots;
    static const byte PATTERNS[16];
    static const byte ALPHA_MAP[26];
    static byte _charToPattern(char ch);
    void _shift(byte value);
    void _setInt(int number, bool zeroPadding);
};

// ══════════════════════════════════════
//  Main Shield Class
// ══════════════════════════════════════

class DIYables_MultiFuncShield {
public:
    DIYables_MultiFuncShield();
    DIYables_MultiFuncShield(const MFS_Pins& pins);

    void begin();
    void loop();

    // ── 7-Segment Display (74HC595) ──
    MFS_Display display;

    // ── Buttons (active LOW, internal pullup) ──
    MFS_Button button1;
    MFS_Button button2;
    MFS_Button button3;
    MFS_Button& button(uint8_t num);        // Indexed access: 1-3

    // ── LEDs (active LOW) ──
    MFS_LED led1;
    MFS_LED led2;
    MFS_LED led3;
    MFS_LED led4;
    MFS_LED& led(uint8_t num);              // Indexed access: 1-4
    void allLedsOn();
    void allLedsOff();
    void allLedsBlink(unsigned long interval);
    void allLedsBlink(unsigned long onTime, unsigned long offTime);

    // ── Buzzer ──
    MFS_Buzzer buzzer;

    // ── Potentiometer (A0) ──
    int   readPot();                        // Raw ADC value (0-1023 on Uno)
    float readPotPercent();                 // 0.0 - 100.0

    // ── Temperature Sensor — LM35 (A4) ──
    float readTemperature();                // Celsius (smoothed)

private:
    float    _refVoltage;
    uint16_t _adcMax;
    int      _potPin;
    int      _lm35Pin;

    // Temperature sensor state (fixed 4-sample moving average)
    int      _tempSamples[4];
    uint8_t  _tempIndex;
    bool     _tempPrimed;

    // Indexed access arrays
    MFS_Button* _buttons[3];
    MFS_LED*    _leds[4];

    void _detectPlatform();
};

// Global instance
extern DIYables_MultiFuncShield MFS;

#endif // DIYables_MultiFuncShield_h
