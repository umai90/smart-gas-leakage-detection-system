# Smart Gas Leakage Detection System

![Platform](https://img.shields.io/badge/Platform-Arduino%20Uno-00979D?style=for-the-badge&logo=arduino&logoColor=white)
![Language](https://img.shields.io/badge/Language-C%2B%2B%2FArduino-blue?style=for-the-badge&logo=cplusplus&logoColor=white)
![License](https://img.shields.io/badge/License-MIT-green?style=for-the-badge)
![Status](https://img.shields.io/badge/Status-Complete-brightgreen?style=for-the-badge)
![Domain](https://img.shields.io/badge/Domain-Embedded%20Systems%20%7C%20IoT-orange?style=for-the-badge)

> A real-time gas leakage detection system built on Arduino Uno with MQ-type gas sensor, 16×2 LCD display, LED indicators, and buzzer alarm — designed for home, laboratory, and industrial safety applications.

---

## Table of Contents

- [Problem Statement](#problem-statement)
- [Objectives](#objectives)
- [Features](#features)
- [Components Used](#components-used)
- [Hardware Requirements](#hardware-requirements)
- [Software Requirements](#software-requirements)
- [Pin Configuration](#pin-configuration)
- [Circuit Description](#circuit-description)
- [Working Principle](#working-principle)
- [System Workflow](#system-workflow)
- [Installation Guide](#installation-guide)
- [Arduino IDE Setup](#arduino-ide-setup)
- [Uploading Code](#uploading-code)
- [Testing Procedure](#testing-procedure)
- [Screenshots](#screenshots)
- [Demonstration](#demonstration)
- [Future Improvements](#future-improvements)
- [Learning Outcomes](#learning-outcomes)
- [Author](#author)
- [License](#license)

---

## Problem Statement

Gas leakage — from LPG cylinders, natural gas pipelines, or industrial processes — is one of the leading causes of domestic fires, industrial explosions, and health emergencies worldwide. Human detection through smell is unreliable, slow, and completely absent during sleep.

This project addresses the need for an **automated, always-on, low-cost gas detection system** that provides immediate local alerts before a hazardous concentration can accumulate.

---

## Objectives

- Continuously monitor ambient gas concentration using an MQ-type analog gas sensor
- Apply noise calibration to improve reading accuracy
- Compare calibrated readings against a configurable safety threshold
- Trigger visual (LED) and audible (buzzer) alerts on gas detection
- Display live gas concentration level and status on a 16×2 LCD
- Log all readings and alerts to Serial Monitor for debugging

---

## Features

| Feature | Description |
|---|---|
| **Real-Time Monitoring** | Continuous gas level reading every ~100ms |
| **LCD Display** | Live numeric gas level + status on 16×2 display |
| **Dual LED Indicators** | Green (safe) / Red (alert) visual feedback |
| **Pulsed Buzzer Alarm** | 500ms on/off buzzer pattern to prevent alarm fatigue |
| **Calibration Offset** | Subtracts baseline noise from raw ADC readings |
| **Negative Clamping** | Prevents invalid negative readings |
| **Serial Logging** | All readings logged at 9600 baud for monitoring |
| **Startup Splash Screen** | Professional 2-second initialization display |
| **Configurable Threshold** | Single constant to adjust sensitivity |

---

## Components Used

| Component | Quantity | Purpose |
|---|---|---|
| Arduino Uno | 1 | Main microcontroller |
| MQ-Type Gas Sensor (MQ-4/MQ-2) | 1 | Analog gas concentration sensing |
| 16×2 LCD Display | 1 | Real-time status and level display |
| Red LED | 1 | Danger/alert visual indicator |
| Green LED | 1 | Safe/normal visual indicator |
| Active Buzzer | 1 | Audible alert on gas detection |
| Breadboard | 1 | Circuit prototyping |
| Jumper Wires | ~20 | Electrical connections |
| USB Cable (Type-B) | 1 | Power + serial communication |
| 220Ω Resistors | 2 | Current limiting for LEDs |
| 10kΩ Potentiometer | 1 | LCD contrast adjustment |

---

## Hardware Requirements

- Arduino Uno (or compatible: Nano, Mega)
- 5V USB power source or 9V DC barrel jack
- MQ-4 or MQ-2 analog gas sensor module
- 16×2 character LCD (HD44780-compatible)
- Standard 5mm LEDs (red and green)
- Active buzzer (5V)
- Breadboard and jumper wires

---

## Software Requirements

| Software | Version | Purpose |
|---|---|---|
| Arduino IDE | 1.8.x or 2.x | Code development and upload |
| LiquidCrystal Library | Built-in | LCD display control |
| Serial Monitor | Built-in | Real-time data logging |
| USB-to-Serial Driver | CH340 or ATmega16U2 | PC connection |

> See [docs/SoftwareRequirements.md](docs/SoftwareRequirements.md) for detailed setup instructions.

---

## Pin Configuration

| Arduino Pin | Connected To | Direction |
|---|---|---|
| `A0` | MQ Sensor Analog Output (AO) | INPUT |
| `2` | LCD RS | OUTPUT |
| `3` | LCD EN | OUTPUT |
| `4` | LCD D4 | OUTPUT |
| `5` | LCD D5 | OUTPUT |
| `6` | LCD D6 | OUTPUT |
| `7` | LCD D7 | OUTPUT |
| `8` | Green LED (anode via 220Ω) | OUTPUT |
| `9` | Red LED (anode via 220Ω) | OUTPUT |
| `13` | Buzzer (+) | OUTPUT |
| `5V` | MQ Sensor VCC, LCD VDD, LCD A | POWER |
| `GND` | All GND connections | GND |

---

## Circuit Description

The **MQ-type gas sensor** has a built-in heating element and a sensitive metal oxide semiconductor. As gas concentration increases, the sensor resistance decreases, producing a higher analog voltage on its AO pin. This voltage is read by Arduino's ADC on pin A0 and converted to a 0–1023 integer value.

A **calibration offset of 50** is subtracted from the raw reading to compensate for baseline sensor noise in clean air. The result is displayed on the LCD and compared against a threshold of **300**.

The **16×2 LCD** is connected in 4-bit mode using 6 digital pins. A potentiometer on the LCD's VO pin controls display contrast.

**LEDs** are connected through 220Ω current-limiting resistors to prevent damage. The **active buzzer** is driven directly by pin 13 — when HIGH, it sounds; when LOW, it is silent. The pulsed 500ms ON / 500ms OFF pattern provides a recognizable alarm without continuous noise.

---

## Working Principle

```
┌─────────────────────────────────────────────────────┐
│                  WORKING PRINCIPLE                   │
├─────────────────────────────────────────────────────┤
│  Gas in Air → MQ Sensor detects concentration       │
│            → Resistance decreases                   │
│            → AO voltage increases                   │
│            → Arduino ADC reads 0–1023               │
│            → Subtract OFFSET (50) → calibrated      │
│            → Compare with THRESHOLD (300)           │
│                                                     │
│  If level ≥ 300:  RED LED ON, BUZZER PULSING       │
│                   LCD: "!! GAS LEAKING !!"          │
│                   Serial: ALERT message             │
│                                                     │
│  If level < 300:  GREEN LED ON, BUZZER OFF          │
│                   LCD: "Normal"                     │
│                   Serial: NORMAL message            │
└─────────────────────────────────────────────────────┘
```

---

## System Workflow

```mermaid
flowchart TD
    A([Power ON]) --> B[Initialize Serial 9600 baud]
    B --> C[Configure GPIO Pins]
    C --> D[Initialize LCD 16x2]
    D --> E[Show Splash Screen 2s]
    E --> F[Clear LCD]
    F --> G{Main Loop}
    G --> H[Read Analog A0]
    H --> I[level = raw - 50]
    I --> J{level < 0?}
    J -- Yes --> K[level = 0]
    J -- No --> L[Display level on LCD Row 0]
    K --> L
    L --> M{level >= 300?}
    M -- Yes --> N[RED LED ON\nGREEN LED OFF\nBuzzer HIGH 500ms\nLCD: GAS LEAKING\nSerial: ALERT]
    N --> O[Buzzer LOW 500ms]
    O --> G
    M -- No --> P[GREEN LED ON\nRED LED OFF\nBuzzer OFF\nLCD: Normal\nSerial: NORMAL]
    P --> Q[Delay 100ms]
    Q --> G
```

---

## Installation Guide

### Step 1 — Assemble Hardware

1. Place Arduino Uno and breadboard on workspace.
2. Connect MQ sensor: VCC → 5V, GND → GND, AO → A0.
3. Connect LCD (4-bit mode): RS→2, EN→3, D4→4, D5→5, D6→6, D7→7, VDD→5V, GND→GND.
4. Connect potentiometer: outer pins to 5V and GND, wiper to LCD VO (contrast).
5. Connect Red LED: anode → 220Ω → pin 9, cathode → GND.
6. Connect Green LED: anode → 220Ω → pin 8, cathode → GND.
7. Connect Buzzer: (+) → pin 13, (–) → GND.

### Step 2 — Install Software

See [Arduino IDE Setup](#arduino-ide-setup) below.

### Step 3 — Upload Code

See [Uploading Code](#uploading-code) below.

### Step 4 — Test System

See [Testing Procedure](#testing-procedure) below.

---

## Arduino IDE Setup

1. Download Arduino IDE from [arduino.cc](https://www.arduino.cc/en/software)
2. Install and launch the IDE.
3. Go to **Tools → Board → Arduino AVR Boards → Arduino Uno**.
4. Go to **Tools → Port** → select the COM port for your Arduino.
5. The `LiquidCrystal` library is included with Arduino IDE — no additional installation needed.
6. Open `code/gas_detector_final.ino`.

---

## Uploading Code

```bash
# Via Arduino IDE
1. Open code/gas_detector_final.ino in Arduino IDE
2. Click the checkmark (✓) to Verify/Compile
3. Click the right-arrow (→) to Upload
4. Wait for "Done uploading" message
5. Open Serial Monitor (Ctrl+Shift+M) at 9600 baud
```

**Expected Serial output:**
```
NORMAL | Level: 47
NORMAL | Level: 52
NORMAL | Level: 49
ALERT: GAS LEAKING | Level: 347   ← when gas detected
```

---

## Testing Procedure

| Test | Method | Expected Result |
|---|---|---|
| Power-on | Connect USB | Splash screen shows for 2s then clears |
| Normal air | Let system run | Green LED ON, LCD shows "Normal", low level value |
| Gas detection | Hold lighter gas near sensor (unlit) | Red LED ON, buzzer pulses, LCD shows "!! GAS LEAKING !!" |
| Level display | Monitor LCD row 0 | Numeric level updates continuously |
| Serial logging | Open Serial Monitor at 9600 | Real-time readings printed every 100ms |
| Alarm clearing | Remove gas source | System returns to Normal state automatically |

> **Safety Note:** Only use small, controlled gas sources for testing. Never test with open flames near gas. Work in ventilated areas.

---

## Screenshots

> *Add photos of your assembled circuit here.*

| State | Photo |
|---|---|
| Normal State | `images/normal_state.jpg` |
| Alert State | `images/alert_state.jpg` |
| LCD Close-up | `images/lcd_display.jpg` |
| Full Circuit | `images/full_circuit.jpg` |

---

## Demonstration

> *Add a link to your project demo video here.*

- **Demo Video:** [YouTube / Google Drive link]
- **Circuit Diagram:** [diagrams/CircuitWorkflow.md](diagrams/CircuitWorkflow.md)
- **System Flowchart:** [diagrams/FlowChart.md](diagrams/FlowChart.md)

---

## Future Improvements

| Enhancement | Technology | Priority |
|---|---|---|
| Wi-Fi remote monitoring | ESP32 + Blynk IoT | High |
| Push notifications | Blynk mobile app | High |
| SMS alerts | SIM800L GSM module | Medium |
| Timestamp logging | DS3231 RTC module | Medium |
| SD card data storage | SD module | Medium |
| Battery backup | Li-Ion + TP4056 | Medium |
| AI leak prediction | TensorFlow Lite | Low |
| Multi-sensor array | Multiple MQ sensors | Low |
| Fire suppression relay | 5V Relay module | Low |
| OLED display upgrade | SSD1306 OLED | Low |

---

## Learning Outcomes

- Arduino Uno GPIO configuration and analog-to-digital conversion
- MQ-series gas sensor working principle and analog output interpretation
- LiquidCrystal library for 4-bit LCD interfacing
- Threshold-based alarm system design
- Sensor noise calibration techniques (offset subtraction + clamping)
- Serial communication for embedded debugging
- Embedded C++ programming patterns (constants, state machines)
- Hardware prototyping on breadboard
- System integration across sensor → MCU → display → actuator chain

---

## Project Structure

```
smart-gas-leakage-detection-system/
├── README.md                   ← This file
├── LICENSE                     ← MIT License
├── CHANGELOG.md                ← Version history
├── CONTRIBUTING.md             ← Contribution guidelines
├── CODE_OF_CONDUCT.md          ← Community standards
├── SECURITY.md                 ← Security policy
├── .gitignore                  ← Git ignore rules
│
├── code/
│   └── gas_detector_final.ino  ← Main Arduino source
│
├── docs/
│   ├── ProjectAnalysis.md
│   ├── ProjectOverview.md
│   ├── HardwareArchitecture.md
│   ├── SoftwareArchitecture.md
│   ├── Components.md
│   ├── CircuitExplanation.md
│   ├── Installation.md
│   ├── UserGuide.md
│   ├── Troubleshooting.md
│   ├── FutureRoadmap.md
│   ├── SoftwareRequirements.md
│   ├── CodeReview.md
│   └── PortfolioDescription.md
│
├── diagrams/
│   ├── BlockDiagram.md
│   ├── SystemArchitecture.md
│   ├── FlowChart.md
│   ├── ActivityDiagram.md
│   ├── SequenceDiagram.md
│   └── CircuitWorkflow.md
│
├── images/                     ← Add circuit photos here
├── assets/                     ← Banners, icons
└── report/
    └── Enhanced_Gas_Leakage_Project_Report.docx
```

---

## Author

**Embedded Systems / IoT Developer**

- GitHub: [your-github-username]
- LinkedIn: [your-linkedin-url]
- Email: [your-email]

---

## License

This project is licensed under the **MIT License** — see the [LICENSE](LICENSE) file for details.

---

*Built with Arduino Uno | Documented for GitHub Portfolio | 2024*
