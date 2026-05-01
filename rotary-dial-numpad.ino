/*
    <one line to give the program's name and a brief idea of what it does.>
    Rotary dial numpad
    ESP32-S3-Zero sketch to transform old telephone's rotary dial tones to an USB keypad
    Copyright (C) 2026 Federico "MrModd" Cosentino

    This program is free software: you can redistribute it and/or modify
    it under the terms of the GNU General Public License as published by
    the Free Software Foundation, either version 3 of the License, or
    (at your option) any later version.

    This program is distributed in the hope that it will be useful,
    but WITHOUT ANY WARRANTY; without even the implied warranty of
    MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
    GNU General Public License for more details.

    You should have received a copy of the GNU General Public License
    along with this program.  If not, see <https://www.gnu.org/licenses/>.
*/

#include "USB.h"
#include "USBHIDKeyboard.h"

#define LED_PIN       21  // On Waveshare ESP32-S3-Zero
#define DIAL_PIN      6   // Connected to the rotary dial's contact
#define PULSE_TIMEOUT 150 // Frequency of pulses when dial is released (ms)
#define DEBOUNCE_TIME 5   // Ignore edges that happen within this time (ms)

USBHIDKeyboard Keyboard;

void setup() {
  pinMode(DIAL_PIN, INPUT_PULLUP);
  pinMode(LED_PIN, OUTPUT);

  Serial.begin(9600);
  Serial.println("Connected");

  Keyboard.begin();
}

int last_read = HIGH;
unsigned long last_edge_time = 0;
bool dial_engaged = false;
bool ongoing_sequence = false;
unsigned int pulse_count = 0;
unsigned long last_pulse_time = 0;

void loop() {
  int sensorVal = digitalRead(DIAL_PIN);

  if (sensorVal == LOW && sensorVal != last_read) {
    // Contact is closed
    if (millis() - last_edge_time < DEBOUNCE_TIME) {
      // Ignore
      return;
    }
    last_edge_time = millis();
    last_read = sensorVal;
    last_pulse_time = millis();
    if (!dial_engaged) {
      // Starting a new sequence
      dial_engaged = true;
      neopixelWrite(LED_PIN, 255, 0, 0);
      Serial.println("Dial engaged");
      // Finger is now pulling the rotary dial
    } else {
      if (ongoing_sequence) {
        // We are counting the rising edges
        pulse_count++;
        neopixelWrite(LED_PIN, 255, 0, 255);
        Serial.print("Pulse: ");
        Serial.println(pulse_count);
      }
    }
  } else if (sensorVal == HIGH && sensorVal != last_read) {
    // Contact is open
    if (millis() - last_edge_time < DEBOUNCE_TIME) {
      // Ignore
      return;
    }
    last_edge_time = millis();
    last_read = sensorVal;
    last_pulse_time = millis();
    if (dial_engaged) {
      if (!ongoing_sequence) {
        // Rotary dial has been released
        ongoing_sequence = true;
        Serial.println("Dial released");
      }
      neopixelWrite(LED_PIN, 255, 0, 0);
    }
  }

  if (dial_engaged && ongoing_sequence) {
    // Check if enough time has passed since last edge
    if (millis() - last_pulse_time > PULSE_TIMEOUT) {
      Serial.print("Digit: ");
      Serial.println(pulse_count % 10);
      Keyboard.print(pulse_count % 10);
      dial_engaged = false;
      ongoing_sequence = false;
      pulse_count = 0;
      neopixelWrite(LED_PIN, 0, 0, 0);
    }
  }
}
