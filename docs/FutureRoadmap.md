# Future Roadmap

## Version 2.0 — IoT Connectivity

**Target:** Replace Arduino Uno with ESP32 to enable Wi-Fi and cloud monitoring.

### Features Planned

| Feature | Technology | Effort |
|---|---|---|
| Wi-Fi connectivity | ESP32 built-in Wi-Fi | Medium |
| Remote dashboard | Blynk IoT platform | Medium |
| Push notifications | Blynk mobile app | Low |
| Remote threshold adjustment | Blynk slider widget | Low |
| Live graph on dashboard | Blynk SuperChart | Low |

### Migration Notes
- MQ sensor wiring remains the same; ESP32 has ADC pins (GPIO34, 35, etc.)
- ESP32 ADC is 12-bit (0–4095) vs Arduino's 10-bit (0–1023) — THRESHOLD must be recalibrated
- LCD wiring compatible; LiquidCrystal library works on ESP32
- Add `secrets.h` for Wi-Fi SSID/password (excluded from git via .gitignore)

### Sample ESP32 Blynk Architecture
```
MQ Sensor → ESP32 ADC → Blynk.virtualWrite(V1, level)
                       → Blynk cloud → Mobile app dashboard
                       → if level > threshold → Blynk.logEvent("gas_alert")
```

---

## Version 2.1 — SMS Alerts

**Target:** Add GSM backup for alerts when Wi-Fi is unavailable.

| Component | Purpose |
|---|---|
| SIM800L GSM Module | Send SMS on gas detection |
| SIM card (any carrier) | Network connectivity |

**Use case:** Critical safety systems where Wi-Fi may be unreliable.

---

## Version 2.2 — Data Logging

**Target:** Store sensor readings with timestamps for trend analysis.

| Feature | Technology |
|---|---|
| Timestamped readings | DS3231 RTC module |
| Local storage | MicroSD card module |
| Log format | CSV (timestamp, level, state) |

**Log file format:**
```csv
timestamp,level,state
2024-01-15 10:23:45,52,NORMAL
2024-01-15 10:23:46,48,NORMAL
2024-01-15 10:25:11,347,ALERT
```

---

## Version 3.0 — AI-Based Leak Prediction

**Target:** Use historical data to predict leaks before they reach dangerous levels.

| Feature | Technology |
|---|---|
| Pattern recognition | TensorFlow Lite for Microcontrollers |
| Training data | Collected SD card logs |
| Prediction output | Early warning at 60% threshold |
| Model deployment | Runs on-device (ESP32) |

**Benefit:** Detect gradual leaks that slowly build over hours — not just sudden spikes.

---

## Version 3.1 — Multi-Sensor Network

**Target:** Cover an entire building with multiple sensor nodes.

```
Sensor Node 1 (Kitchen) ──┐
Sensor Node 2 (Basement) ──┤── MQTT Broker (Raspberry Pi) ── Dashboard
Sensor Node 3 (Garage) ───┘
```

| Technology | Purpose |
|---|---|
| ESP32 (each node) | Sensor + Wi-Fi |
| MQTT protocol | Lightweight IoT messaging |
| Raspberry Pi / Home Assistant | Central hub |
| Node-RED | Visual automation flows |

---

## Version 3.2 — Fire Suppression Integration

**Target:** Automatically trigger water sprinkler or CO2 suppression relay on confirmed leak.

| Component | Purpose |
|---|---|
| 5V Relay module | Switch high-voltage suppression system |
| Confirmation logic | Two sensors must agree before relay triggers |
| Manual override button | Allow human cancellation of auto-trigger |

**Safety note:** This feature requires careful fail-safe design and local regulatory compliance.

---

## Version 4.0 — Battery Backup and Enclosure

**Target:** Standalone, weatherproof product suitable for permanent installation.

| Feature | Technology |
|---|---|
| Battery backup | 18650 Li-Ion + TP4056 charging module |
| Solar charging option | 5V solar panel |
| IP-rated enclosure | 3D-printed or commercial ABS box |
| Wall-mount design | M3 screw mounting holes |
| Status LED through enclosure | Light pipe |

---

## Technology Migration Path

```
v1.0  Arduino Uno + Local alerts (Current)
  │
  ▼
v2.0  ESP32 + Blynk IoT (Wi-Fi monitoring)
  │
  ▼
v2.2  + RTC + SD card logging
  │
  ▼
v3.0  + AI prediction (TensorFlow Lite)
  │
  ▼
v3.1  + Multi-node MQTT network
  │
  ▼
v4.0  + Battery backup + Commercial enclosure
```

---

## Open for Contributions

The following roadmap items are good first contributions:

- [ ] Non-blocking buzzer using `millis()` instead of `delay()`
- [ ] Sensor warm-up countdown on LCD
- [ ] Runtime threshold adjustment via Serial command
- [ ] Unit test framework for threshold logic

See [CONTRIBUTING.md](../CONTRIBUTING.md) for contribution guidelines.
