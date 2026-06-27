# User Guide

## Getting Started

After completing the [Installation Guide](Installation.md), your system is ready to use. This guide explains day-to-day operation.

---

## Understanding the Display

### LCD Row 0 — Gas Level

```
Gas Level: 47
```

This number is the calibrated sensor reading (raw ADC value minus 50 offset), clamped to 0 minimum. Scale: 0 = cleanest air, higher = more gas detected. Threshold trigger is at **300**.

### LCD Row 1 — System Status

| Display | Meaning |
|---|---|
| `   Normal       ` | Gas level is below threshold — environment is safe |
| `!! GAS LEAKING !!` | Gas level exceeded threshold — alert active |
| ` GAS DETECTION  ` + `    SYSTEM      ` | System startup (shown for 2 seconds) |

---

## LED Indicators

| LED Color | State | Meaning |
|---|---|---|
| Green | ON | System running, no gas detected — normal |
| Green | OFF | Alert state active |
| Red | ON | Gas concentration above threshold — danger |
| Red | OFF | Normal state |

**Note:** Only one LED is ever ON at a time. If both are OFF, the system may be in startup mode or there is a wiring issue.

---

## Buzzer Behavior

| Buzzer | Meaning |
|---|---|
| Silent | Normal state — no gas detected |
| Pulsing (500ms ON / 500ms OFF) | Alert state — gas above threshold |
| Continuous (never stops pulsing) | Gas remains above threshold |

When gas is removed from the sensor area, the buzzer will stop pulsing and the system will return to Normal automatically — no button press needed.

---

## Serial Monitor (For Technicians)

Connect to a computer, open Arduino Serial Monitor at **9600 baud**:

**Normal readings:**
```
NORMAL | Level: 47
NORMAL | Level: 52
NORMAL | Level: 49
```

**Alert readings:**
```
ALERT: GAS LEAKING | Level: 347
ALERT: GAS LEAKING | Level: 382
ALERT: GAS LEAKING | Level: 401
```

---

## Normal Operation Checklist

At power-on, verify these in sequence:

1. LCD splash screen appears ("GAS DETECTION SYSTEM") for 2 seconds
2. LCD clears and shows live gas level
3. Row 1 shows "Normal"
4. Green LED is ON
5. Buzzer is silent
6. Level reading is low (0–100 in clean air after warm-up)

If any of these fail, see [Troubleshooting.md](Troubleshooting.md).

---

## Sensor Warm-Up

The MQ sensor contains a heating element that needs **20–60 seconds** to reach operating temperature after power-on. During this period:

- Readings may be elevated (above 100 even in clean air)
- This is **normal** — do not interpret as a gas leak
- After warm-up, readings stabilize to a low baseline

**Best practice:** Power on the device and wait 60 seconds before relying on readings for safety monitoring.

---

## What To Do When Alert Triggers

1. **Do not panic** — verify by smell or moving to fresh air
2. **Ventilate the area** — open windows and doors
3. **Do not use electrical switches** in the affected area (may spark)
4. **Identify the source** — check gas appliances, cylinders, connections
5. **Evacuate if concentration stays high** after ventilation
6. **Call emergency services** if source cannot be identified

The system will automatically return to Normal state once gas concentration drops below THRESHOLD (300).

---

## Adjusting Sensitivity

If the system is triggering too early (false alarms) or too late:

1. Open `code/gas_detector_final.ino` in Arduino IDE
2. Change the THRESHOLD value:
   ```cpp
   const int THRESHOLD = 300;  // Lower = more sensitive, Higher = less sensitive
   ```
3. Re-upload the code

| THRESHOLD | Sensitivity |
|---|---|
| 200 | High — triggers at lower concentrations |
| 300 | Default — balanced |
| 400 | Lower — requires more gas before alert |

---

## Placement Recommendations

| Gas Type | Sensor Position |
|---|---|
| Methane / Natural Gas (lighter than air) | High on wall, near ceiling |
| LPG / Propane (heavier than air) | Low on wall, near floor |
| General purpose | 1.5m height as compromise |

Keep sensor away from:
- Direct airflow from fans/vents (causes false drops in readings)
- High-humidity areas (moisture affects MQ sensor readings)
- Direct sunlight (heat affects sensor baseline)
- Cooking fumes for extended periods (not designed as smoke detector)

---

## Maintenance

| Task | Frequency |
|---|---|
| Visual inspection of wiring | Monthly |
| Test with small gas source (lighter near sensor) | Monthly |
| Check LCD contrast (may drift) | As needed |
| Verify green LED lights on power-on | Weekly |
| Clean sensor grill of dust | Every 3 months |

**MQ sensor lifespan:** Approximately 2–5 years of continuous operation. Replace if baseline readings drift significantly upward in clean air.
