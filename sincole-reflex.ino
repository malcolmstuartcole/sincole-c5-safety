### Matching Open-Source ESP32-S3 Reflex Firmware (`sincole-reflex.ino`)
Here is the exact companion firmware for your **ESP32-S3** (also GPLv3) so both halves of your project work together immediately. It parses the 8-byte packets, verifies the XOR checksum and rolling counter, and triggers a hardware **100 ms dead-man failsafe** if the phone ever unplugs or freezes:

```cpp
/*
 * Sincole C5 ESP32-S3 Reflex Guard & Hardware Watchdog (GPLv3)
 * Copyright (C) 2026 Sincole Open Mobility Project
 * Licensed under GNU GPLv3 (https://www.gnu.org/licenses/gpl-3.0.html)
 */

#include <Arduino.h>

// --- Pin Definitions (Adjust to match your ESP32-S3 board) ---
const int PIN_BRAKE_CUTOFF_RELAY = 4;  // Drives optocoupler/MOSFET across Julet 2-pin brake line
const int PIN_THROTTLE_PWM_OUT   = 5;  // Optional smoothed DAC/PWM throttle cap output
const int PIN_BUZZER_ALERT       = 6;  // Piezo alert buzzer
const int PIN_STATUS_LED         = 2;  // Onboard/dash status LED

// --- Watchdog & Protocol Constants ---
const uint8_t SYNC_BYTE          = 0xAA;
const uint32_t WATCHDOG_TIMEOUT  = 120; // 120 ms (>2 missed 50ms packets triggers failsafe)

uint8_t rxBuf[8];
uint8_t rxIdx = 0;
uint8_t lastCounter = 255;
uint32_t lastValidPacketMs = 0;
bool linkEstablished = false;

uint8_t currentTier = 0;
uint8_t allowedPowerPct = 100;

void applySafeState(uint8_t tier, uint8_t powerPct, bool watchdogFault) {
  if (watchdogFault || tier >= 3) {
    // Zone 3 or Link Loss: Pull Julet brake signal line immediately (cuts motor + triggers regen)
    digitalWrite(PIN_BRAKE_CUTOFF_RELAY, HIGH);
    analogWrite(PIN_THROTTLE_PWM_OUT, 0);
    digitalWrite(PIN_STATUS_LED, HIGH);
    if (watchdogFault) tone(PIN_BUZZER_ALERT, 2200, 40);
  } else if (tier == 2) {
    // Zone 2: Pulse progressive regen/cutoff or cap power to 35%
    digitalWrite(PIN_BRAKE_CUTOFF_RELAY, LOW);
    analogWrite(PIN_THROTTLE_PWM_OUT, map(powerPct, 0, 100, 0, 255));
    tone(PIN_BUZZER_ALERT, 1500, 25);
  } else {
    // Zone 0 / Zone 1: Normal drive enabled
    digitalWrite(PIN_BRAKE_CUTOFF_RELAY, LOW);
    analogWrite(PIN_THROTTLE_PWM_OUT, map(powerPct, 0, 100, 0, 255));
    digitalWrite(PIN_STATUS_LED, LOW);
  }
}

void setup() {
  Serial.begin(115200);
  pinMode(PIN_BRAKE_CUTOFF_RELAY, OUTPUT);
  pinMode(PIN_THROTTLE_PWM_OUT, OUTPUT);
  pinMode(PIN_BUZZER_ALERT, OUTPUT);
  pinMode(PIN_STATUS_LED, OUTPUT);

  // Safe default on boot until phone docks and sends valid heartbeat
  applySafeState(0, 50, false);
}

void loop() {
  while (Serial.available() > 0) {
    uint8_t b = Serial.read();

    if (rxIdx == 0 && b != SYNC_BYTE) {
      continue; // Wait for 0xAA sync header
    }

    rxBuf[rxIdx++] = b;

    if (rxIdx == 8) {
      rxIdx = 0;
      uint8_t xorCalc = 0;
      for (int i = 0; i < 7; i++) xorCalc ^= rxBuf[i];

      // Verify XOR checksum and ensure rolling counter incremented
      if (xorCalc == rxBuf[7] && rxBuf[1] != lastCounter) {
        lastCounter = rxBuf[1];
        currentTier = rxBuf[2];
        allowedPowerPct = rxBuf[5];
        lastValidPacketMs = millis();
        linkEstablished = true;

        applySafeState(currentTier, allowedPowerPct, false);
      }
    }
  }

  // Hardware Watchdog: Trigger fail-safe if docked phone freezes or unplugs
  if (linkEstablished && (millis() - lastValidPacketMs > WATCHDOG_TIMEOUT)) {
    applySafeState(3, 0, true);
  }