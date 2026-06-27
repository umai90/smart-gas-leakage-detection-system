# Project Overview

## Summary

The **Smart Gas Leakage Detection System** is an embedded systems project built on Arduino Uno that provides continuous, automated monitoring of gas concentration in an indoor environment. It detects potentially dangerous gas levels and responds with immediate local alerts through visual indicators and an audible buzzer, while simultaneously displaying real-time data on a 16×2 LCD display.

---

## Background

Gas leakage from LPG cylinders, natural gas pipelines, CNG appliances, and industrial processes is a leading cause of domestic and industrial accidents. The consequences range from fire and explosion to carbon monoxide poisoning and asphyxiation. The problem is compounded by the fact that many dangerous gases are odorless in low concentrations or may not be detectable by humans during sleep.

This project was developed as a practical embedded systems solution to automate gas monitoring using affordable, widely-available components on the Arduino platform.

---

## Project Scope

| Aspect | Detail |
|---|---|
| **Platform** | Arduino Uno |
| **Sensing** | MQ-type gas sensor (analog output) |
| **Display** | 16×2 character LCD |
| **Alerts** | Red LED + Active Buzzer (local) |
| **Normal Indicator** | Green LED |
| **Data Output** | Serial Monitor at 9600 baud |
| **Connectivity** | None (local only — IoT planned for v2) |
| **Power** | USB (5V) or 9V DC adapter |

---

## Project Timeline

| Phase | Activity |
|---|---|
| Research | Study MQ sensor datasheets, Arduino analog I/O, LiquidCrystal library |
| Design | Define pin mapping, threshold values, alert logic |
| Prototype v1 | Basic sensor + LED + buzzer (no LCD) |
| Prototype v2 | Added LCD display, calibration offset |
| Final Version | Combined, cleaned, documented — `gas_detector_final.ino` |
| Documentation | Complete GitHub portfolio repository |

---

## Key Design Decisions

### Why analog threshold detection?
The MQ-series sensors provide a straightforward analog voltage output proportional to gas concentration. A simple threshold comparison is reliable, fast, and requires no complex signal processing — appropriate for a safety alerting application where speed matters.

### Why offset calibration?
Raw ADC readings from the MQ sensor include baseline noise (typically 30–70 units in clean air). Subtracting 50 ensures the "Normal" state registers near 0 and prevents false alarms from sensor noise.

### Why pulsed buzzer instead of continuous?
Continuous alarm sounds cause rapid habituation (people start ignoring them). A 500ms ON / 500ms OFF pattern maintains urgency while remaining distinguishable and preventing audio fatigue.

### Why LCD over Serial-only?
The LCD makes the device usable without a computer — a standalone product that can be deployed in a kitchen or lab and monitored visually by anyone, not just a developer with a Serial Monitor open.

---

## System States

| State | Condition | LEDs | Buzzer | LCD |
|---|---|---|---|---|
| **Startup** | Power-on initialization | Both OFF | OFF | "GAS DETECTION SYSTEM" |
| **Normal** | level < 300 | Green ON, Red OFF | OFF | Level + "Normal" |
| **Alert** | level ≥ 300 | Red ON, Green OFF | Pulsing | Level + "!! GAS LEAKING !!" |

---

## Related Documentation

- [Hardware Architecture](HardwareArchitecture.md)
- [Software Architecture](SoftwareArchitecture.md)
- [Components](Components.md)
- [Circuit Explanation](CircuitExplanation.md)
- [Installation Guide](Installation.md)
- [User Guide](UserGuide.md)
