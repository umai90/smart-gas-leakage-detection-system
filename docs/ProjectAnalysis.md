# Project Technical Analysis

## 1. Project Purpose

This project implements a **real-time gas leakage detection system** using an Arduino Uno microcontroller. It continuously reads analog output from an MQ-type gas sensor, compares the calibrated reading against a configurable threshold, and triggers local visual and audible alerts when dangerous gas concentrations are detected. A 16×2 LCD displays live gas levels and system status at all times.

---

## 2. Problem Statement

Gas leakage — particularly from LPG, CNG, and methane sources — poses serious explosion, fire, and health hazards in homes, kitchens, laboratories, and industrial facilities. Conventional leak detection relies on human senses (smell), which is unreliable, delayed, and absent during sleep. An automated, continuous, low-cost detection system with immediate local alerts addresses this critical safety gap.

---

## 3. Objectives

1. Continuously sense gas concentration using an analog MQ-type sensor.
2. Apply calibration offset to reduce baseline noise from raw sensor readings.
3. Compare calibrated readings against a predefined safety threshold (300).
4. Trigger red LED + pulsed buzzer alarm when gas is detected above threshold.
5. Display live gas level and status (Normal / GAS LEAKING) on a 16×2 LCD.
6. Output all readings and alerts to Serial Monitor for debugging and logging.
7. Show green LED when environment is safe.
8. Provide startup splash screen for user-facing product feel.

---

## 4. Hardware Components

| Component | Role |
|---|---|
| Arduino Uno | Main microcontroller — reads sensor, controls outputs |
| MQ-Type Gas Sensor (MQ-4/MQ-2) | Analog gas concentration sensing |
| 16×2 LCD Display | Real-time display of gas level and status |
| Red LED | Visual alert indicator (danger state) |
| Green LED | Visual safe indicator (normal state) |
| Buzzer (Active) | Audible alert on gas detection |
| Breadboard | Prototyping platform |
| Jumper Wires | Electrical connections |
| USB Cable | Power supply and serial communication |

---

## 5. Software Components

| Component | Details |
|---|---|
| Arduino IDE | Development environment |
| LiquidCrystal Library | Built-in Arduino library for LCD control |
| Serial Monitor | Debugging and data logging |
| C++ / Arduino Language | Programming language |

---

## 6. Arduino Logic Analysis

### Constants and Configuration

```cpp
const int SENSOR_PIN = A0;   // Gas sensor analog input
const int BUZZER_PIN = 13;   // Active buzzer output
const int G_LED_PIN  = 8;    // Green LED output
const int R_LED_PIN  = 9;    // Red LED output
const int THRESHOLD  = 300;  // Gas alert trigger level (0–1023 ADC range)
const int OFFSET     = 50;   // Calibration noise reduction offset
```

- All pins and settings are declared as named constants at the top for easy customization.
- The LCD uses pins 2, 3, 4, 5, 6, 7 for RS, EN, D4–D7 respectively.

### setup() Function

- Initializes Serial at 9600 baud.
- Configures all GPIO pins.
- Initializes the 16×2 LCD and shows a 2-second splash screen ("GAS DETECTION SYSTEM").
- Clears LCD after splash to prepare for live data.

### loop() Function

- Reads raw ADC value (0–1023) from sensor pin A0.
- Subtracts OFFSET (50) to correct for baseline sensor noise.
- Clamps result to 0 if subtraction yields negative.
- Displays calibrated `level` on LCD row 0.
- Compares `level` against THRESHOLD (300).
  - **Alert branch:** Sets R_LED HIGH, G_LED LOW, pulses buzzer (500ms ON / 500ms OFF), prints alert to Serial, shows "!! GAS LEAKING !!" on LCD row 1.
  - **Normal branch:** Sets G_LED HIGH, R_LED LOW, Buzzer LOW, shows "Normal" on LCD row 1, prints normal status to Serial with 100ms delay.

---

## 7. Sensor Workflow

```
MQ Sensor → Heats internal sensing element
         → Resistance changes with gas concentration
         → Analog voltage output changes (higher voltage = more gas)
         → Arduino ADC converts voltage to 0–1023 integer
         → OFFSET subtracted → calibrated level
         → Compared to THRESHOLD (300)
```

The MQ-4 sensor specifically targets methane (CH₄) and natural gas. Its analog output increases proportionally with gas concentration, making analog ADC reading a valid detection approach for threshold-based alerting.

---

## 8. Alert Workflow

```
level >= 300
    → LCD Row 1: "!! GAS LEAKING !!"
    → Red LED: ON
    → Green LED: OFF
    → Buzzer: HIGH for 500ms
    → Buzzer: LOW for 500ms (pulsing, not constant noise)
    → Serial: "ALERT: GAS LEAKING | Level: XXX"
    → Loop repeats

level < 300
    → LCD Row 1: "   Normal       "
    → Green LED: ON
    → Red LED: OFF
    → Buzzer: OFF
    → Serial: "NORMAL | Level: XXX"
    → 100ms delay
    → Loop repeats
```

The buzzer pulses rather than sounding continuously — this is intentional to prevent alarm fatigue while maintaining urgency.

---

## 9. Safety Mechanisms

| Mechanism | Implementation |
|---|---|
| Continuous monitoring | `loop()` runs indefinitely with no sleep/idle |
| Noise calibration | OFFSET constant removes baseline ADC noise |
| Negative clamping | `if (level < 0) level = 0` prevents invalid readings |
| Dual visual indicators | Red (danger) + Green (safe) LEDs always in opposite states |
| Audible alert | Active buzzer triggers on threshold breach |
| Serial logging | All readings logged for audit trail |
| LCD live display | User always sees current gas level numerically |

---

## 10. User Interaction

| Interaction | Description |
|---|---|
| Power ON | Splash screen displays for 2 seconds |
| Normal Operation | LCD shows live level + "Normal", Green LED on |
| Gas Detected | LCD shows level + "!! GAS LEAKING !!", Red LED + pulsing buzzer |
| Serial Monitor | Developer/technician can view timestamped readings |
| Threshold Adjustment | Modify `THRESHOLD` constant in code and re-upload |

---

## 11. Limitations

1. **No wireless connectivity** — alerts are local only; no phone notifications.
2. **No timestamp** — Serial output lacks time data unless external RTC added.
3. **Single sensor** — one detection point only.
4. **Fixed threshold** — requires code re-upload to change; no runtime adjustment.
5. **No data logging** — readings are not stored; Serial data lost on disconnect.
6. **Power dependency** — requires continuous USB/power; no battery backup.
7. **No specific gas identification** — detects concentration only, not gas type.
8. **Sensor warm-up** — MQ sensors need 20–60 seconds warm-up for accurate readings; code does not enforce a warm-up delay.

---

## 12. Future Enhancements

1. Replace Arduino Uno with ESP32 for Wi-Fi connectivity.
2. Integrate Blynk IoT platform for remote dashboard and push notifications.
3. Add RTC module for timestamped Serial/SD logs.
4. Add SMS alerts via GSM module (SIM800L).
5. Implement AI/ML-based leak prediction using historical sensor data.
6. Add battery backup (Li-Ion + TP4056 charger module).
7. Runtime threshold adjustment via potentiometer or Blynk slider.
8. Multi-sensor array for room-wide coverage.
9. Integration with fire suppression relay.
10. OLED display upgrade for better visibility.

---

## 13. Code Quality Assessment

- **Strengths:** Named constants, clear structure, calibration offset, clamping, dual output (LCD + Serial).
- **Areas for improvement:** No warm-up delay, no non-blocking buzzer pattern, magic number in `lcd.begin(16,2)`, no `else if` guard between the two threshold checks.

*See [CodeReview.md](CodeReview.md) for full code review.*
