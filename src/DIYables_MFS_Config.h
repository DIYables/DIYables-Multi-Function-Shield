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

#ifndef DIYables_MFS_Config_h
#define DIYables_MFS_Config_h

// ── Pin Definitions for Multi-Function Shield ──

// LEDs (Active LOW)
#define MFS_LED_D1_PIN      13
#define MFS_LED_D2_PIN      12
#define MFS_LED_D3_PIN      11
#define MFS_LED_D4_PIN      10

// Buttons (Active LOW, internal pullup)
#define MFS_BUTTON_S1_PIN   A1
#define MFS_BUTTON_S2_PIN   A2
#define MFS_BUTTON_S3_PIN   A3

// Buzzer
#define MFS_BUZZER_PIN      3

// 7-Segment Display (74HC595 shift register)
#define MFS_DISPLAY_LATCH   4
#define MFS_DISPLAY_CLOCK   7
#define MFS_DISPLAY_DATA    8

// Potentiometer
#define MFS_POT_PIN         A0

// LM35 Temperature Sensor (shares A4 with I2C SDA; requires jumper J1 removal)
#define MFS_LM35_PIN        A4

#endif // DIYables_MFS_Config_h
