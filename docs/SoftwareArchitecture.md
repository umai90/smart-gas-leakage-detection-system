# Software Architecture

## Overview

The firmware is written in Arduino C++ and structured around two mandatory Arduino lifecycle functions: `setup()` and `loop()`. The design is intentionally simple — a single-file, linear state machine with no RTOS, interrupts, or external dependencies beyond the built-in LiquidCrystal library.

---

## File Structure

```
code/
└── gas_detector_final.ino   ← Single source file, all logic contained here
```

---

## Dependencies

| Library | Source | Purpose |
|---|---|---|
| `LiquidCrystal.h` | Arduino built-in | 4-bit parallel LCD control |
| `Arduino.h` | Arduino built-in (implicit) | Core functions: pinMode, digitalWrite, analogRead, delay, Serial |

No external libraries need to be installed. The project compiles with a stock Arduino IDE installation.

---

## Constants Block

```cpp
const int SENSOR_PIN = A0;   // Analog input from MQ gas sensor
const int BUZZER_PIN = 13;   // Active buzzer output
const int G_LED_PIN  = 8;    // Green LED (safe indicator)
const int R_LED_PIN  = 9;    // Red LED (alert indicator)
const int THRESHOLD  = 300;  // Alert trigger level (ADC units, 0–1023)
const int OFFSET     = 50;   // Calibration: subtract from raw reading
```

All configuration is centralized at the top of the file as named constants. Changing behavior requires only modifying these values — no hunting through logic code.

---

## setup() — Initialization Phase

```cpp
void setup() {
  Serial.begin(9600);           // Start serial for debugging
  pinMode(SENSOR_PIN, INPUT);   // MQ sensor: analog input
  pinMode(BUZZER_PIN, OUTPUT);  // Buzzer: digital output
  pinMode(R_LED_PIN,  OUTPUT);  // Red LED: digital output
  pinMode(G_LED_PIN,  OUTPUT);  // Green LED: digital output
  lcd.begin(16, 2);             // Init 16-column, 2-row LCD
  lcd.clear();
  lcd.setCursor(0, 0);
  lcd.print(" GAS DETECTION  "); // Splash row 0
  lcd.setCursor(0, 1);
  lcd.print("    SYSTEM      "); // Splash row 1
  delay(2000);                  // Display splash for 2 seconds
  lcd.clear();                  // Clear before live data
}
```

**Execution order matters:** Serial must be initialized before any `Serial.println()` calls. GPIO pins must be configured before `digitalWrite()`. LCD must be initialized before any `lcd.print()` calls.

---

## loop() — Main Execution Cycle

The `loop()` function runs continuously and implements a two-state machine: **Normal** and **Alert**.

```
loop() execution per cycle:
┌─────────────────────────────────────────────────┐
│ 1. Read ADC                                     │
│    raw = analogRead(A0)     → 0 to 1023         │
│                                                 │
│ 2. Calibrate                                    │
│    level = raw - OFFSET(50)                     │
│    if level < 0: level = 0                      │
│                                                 │
│ 3. Update LCD Row 0                             │
│    "Gas Level: XXX  "                           │
│                                                 │
│ 4. Branch on threshold                          │
│    if level >= 300 → ALERT state                │
│    else            → NORMAL state               │
└─────────────────────────────────────────────────┘
```

---

## Alert State Logic

```cpp
if (level >= THRESHOLD) {
    lcd.setCursor(0, 1);
    lcd.print("!! GAS LEAKING !!");
    digitalWrite(R_LED_PIN,  HIGH);   // Red LED ON
    digitalWrite(G_LED_PIN,  LOW);    // Green LED OFF
    digitalWrite(BUZZER_PIN, HIGH);   // Buzzer ON
    Serial.println("ALERT: GAS LEAKING | Level: " + String(level));
    delay(500);                        // Buzzer ON for 500ms
    digitalWrite(BUZZER_PIN, LOW);    // Buzzer OFF
    delay(500);                        // Buzzer OFF for 500ms
}
```

**Cycle time in alert state:** ~1000ms (500ms ON + 500ms OFF delay)
**Buzzer pattern:** Pulsed — provides urgency without continuous noise

---

## Normal State Logic

```cpp
else {
    lcd.setCursor(0, 1);
    lcd.print("   Normal       ");
    digitalWrite(R_LED_PIN,  LOW);    // Red LED OFF
    digitalWrite(G_LED_PIN,  HIGH);   // Green LED ON
    digitalWrite(BUZZER_PIN, LOW);    // Buzzer OFF
    Serial.println("NORMAL | Level: " + String(level));
    delay(100);                        // 100ms polling interval
}
```

**Cycle time in normal state:** ~100ms + execution time ≈ ~110ms
**Polling rate:** ~9 readings/second in normal state

---

## Data Flow Diagram

```
analogRead(A0)
     │
     ▼  int raw (0–1023)
  raw - OFFSET(50)
     │
     ▼  int level (0–973 typical)
  clamp to 0 if negative
     │
     ├──► lcd.print(level)          [LCD Row 0]
     │
     ▼
  level >= THRESHOLD(300)?
     │
  YES│                          NO│
     ▼                            ▼
  R_LED = HIGH               G_LED = HIGH
  G_LED = LOW                R_LED = LOW
  BUZZER pulse               BUZZER = LOW
  LCD: "GAS LEAKING"         LCD: "Normal"
  Serial: ALERT              Serial: NORMAL
  delay(500+500)             delay(100)
     │                            │
     └────────────────────────────┘
                  │
                  ▼
            loop() repeats
```

---

## Serial Output Protocol

All readings are printed to Serial at 9600 baud in two formats:

**Normal state:**
```
NORMAL | Level: 47
NORMAL | Level: 52
```

**Alert state:**
```
ALERT: GAS LEAKING | Level: 347
ALERT: GAS LEAKING | Level: 389
```

This output can be captured by any Serial terminal (Arduino Serial Monitor, PuTTY, screen) for logging or debugging.

---

## Timing Analysis

| State | Execution Time | Delay | Total Cycle |
|---|---|---|---|
| Normal | ~5–10ms | 100ms | ~110ms |
| Alert (buzzer ON) | ~5–10ms | 500ms | ~510ms |
| Alert (buzzer OFF) | ~5–10ms | 500ms | ~510ms |
| Full alert cycle | — | — | ~1020ms |

---

## Memory Usage (Estimated)

| Resource | Used | Available (Uno) |
|---|---|---|
| Flash (program) | ~3.5 KB | 32 KB |
| SRAM (runtime) | ~0.4 KB | 2 KB |
| EEPROM | 0 bytes | 1 KB |

The firmware is very lightweight — uses less than 15% of available flash and SRAM on Arduino Uno.

---

## Modular Workflow Summary

```
[INIT]
  setup()
    ├── Serial.begin()
    ├── pinMode() × 4
    ├── lcd.begin()
    ├── Splash screen
    └── lcd.clear()

[RUNTIME]
  loop() [infinite]
    ├── Read sensor
    ├── Calibrate
    ├── Update LCD row 0
    └── State machine
          ├── [ALERT] → LEDs + Buzzer + LCD + Serial
          └── [NORMAL] → LEDs off + LCD + Serial
```
