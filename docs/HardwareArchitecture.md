# Hardware Architecture

## System Overview

The hardware architecture follows a simple **Sense → Process → Actuate** pattern:

```
┌─────────────┐     Analog     ┌──────────────┐     Digital     ┌──────────────────┐
│  MQ Sensor  │ ─────────────► │  Arduino Uno │ ───────────────► │  LCD Display     │
│  (Input)    │    0–5V / A0   │  (ATmega328P)│                  │  (Status Output) │
└─────────────┘                │              │ ───────────────► │  Red LED         │
                                │              │                  │  (Alert Output)  │
                                │              │ ───────────────► │  Green LED       │
                                │              │                  │  (Safe Output)   │
                                │              │ ───────────────► │  Buzzer          │
                                │  USB/Serial  │                  │  (Audio Output)  │
                                │ ─────────────┼──────────────►  │  PC Monitor      │
                                └──────────────┘                  └──────────────────┘
```

---

## Signal Flow

### Input Signal Path

```
Gas concentration in air
    → MQ sensor heating element warms sensing layer
    → SnO₂ resistance decreases with gas concentration
    → Voltage divider on sensor module outputs 0–5V on AO pin
    → Arduino A0 reads voltage via 10-bit ADC
    → Converts to integer: 0 (0V) to 1023 (5V)
    → Software applies OFFSET and THRESHOLD
```

### Output Signal Path

```
Arduino GPIO pins (5V logic, max 40mA per pin):
    Pin 13 → Buzzer (active, 5V DC)
    Pin 9  → 220Ω resistor → Red LED anode → GND
    Pin 8  → 220Ω resistor → Green LED anode → GND
    Pins 2,3,4,5,6,7 → LCD RS, EN, D4, D5, D6, D7
    USB    → Serial TX → PC Serial Monitor
```

---

## Pin Assignment Map

```
Arduino Uno Pin Layout (relevant pins):

ANALOG SIDE:
  A0 ──────────────────────── MQ Sensor AO (analog input)

DIGITAL SIDE:
  D2  ─────────────────────── LCD RS (Register Select)
  D3  ─────────────────────── LCD EN (Enable)
  D4  ─────────────────────── LCD D4 (Data bit 4)
  D5  ─────────────────────── LCD D5 (Data bit 5)
  D6  ─────────────────────── LCD D6 (Data bit 6)
  D7  ─────────────────────── LCD D7 (Data bit 7)
  D8  ──── 220Ω ────────────── Green LED (+)
  D9  ──── 220Ω ────────────── Red LED (+)
  D13 ─────────────────────── Buzzer (+)

POWER RAIL:
  5V  ─────────────────────── MQ Sensor VCC
  5V  ─────────────────────── LCD VDD (pin 2)
  5V  ─────────────────────── LCD A / Backlight (pin 15)
  5V  ─────────────────────── Potentiometer (one end)
  GND ─────────────────────── All GND connections
  GND ─────────────────────── Potentiometer (other end)
  POT WIPER ───────────────── LCD VO (contrast, pin 3)
```

---

## LCD 4-Bit Interface

The LCD is connected in **4-bit mode**, which uses only 4 data lines (D4–D7) instead of all 8. This saves 4 Arduino pins while allowing full character display control.

```
LCD Pin | Arduino Pin | Function
--------|-------------|----------
1 (VSS) | GND         | Ground
2 (VDD) | 5V          | Power
3 (VO)  | Pot Wiper   | Contrast
4 (RS)  | D2          | Register Select
5 (RW)  | GND         | Read/Write (tied LOW = write-only)
6 (EN)  | D3          | Enable clock
7–10    | (not used)  | D0–D3 (4-bit mode unused)
11 (D4) | D4          | Data bit 4
12 (D5) | D5          | Data bit 5
13 (D6) | D6          | Data bit 6
14 (D7) | D7          | Data bit 7
15 (A)  | 5V          | Backlight anode
16 (K)  | GND         | Backlight cathode
```

**Note:** RW (pin 5) is tied to GND, which locks the LCD in write-only mode. This is standard practice as reading from LCD is rarely needed.

---

## Power Architecture

```
USB (5V from PC) OR 9V DC Adapter
        │
        ▼
  Arduino Voltage Regulator (onboard)
        │
        ├── 5V Rail ──── MQ Sensor VCC (draws ~150mA with heater)
        │            ──── LCD VDD
        │            ──── Potentiometer
        │
        ├── 3.3V Rail (not used in this project)
        │
        └── GPIO (5V logic, max 40mA per pin)
                ├── Pin 13 → Buzzer (~30mA)
                ├── Pin 9 → 220Ω → Red LED (~14mA)
                └── Pin 8 → 220Ω → Green LED (~14mA)
```

**Total estimated current draw:** ~250mA (within USB 500mA limit)

---

## Component Interconnection Diagram (Text)

```
                    +5V ─────┬────────────────────── MQ VCC
                             │                        MQ GND ── GND
                             │                        MQ AO  ── A0
                             │
                             ├── LCD Pin 2 (VDD)
                             │   LCD Pin 1 (VSS) ── GND
                             │   LCD Pin 5 (RW)  ── GND
                             │   LCD Pin 3 (VO)  ── Pot Wiper
                             │   LCD Pin 15 (A)  ── +5V
                             │   LCD Pin 16 (K)  ── GND
                             │
                             │   LCD RS  ── D2
                             │   LCD EN  ── D3
                             │   LCD D4  ── D4
                             │   LCD D5  ── D5
                             │   LCD D6  ── D6
                             │   LCD D7  ── D7
                             │
                             │   D8 ── 220Ω ── Green LED(+) ── LED(−) ── GND
                             │   D9 ── 220Ω ── Red LED(+)   ── LED(−) ── GND
                             │   D13 ─────── Buzzer(+) ────── Buzz(−) ── GND
                             │
                    GND ─────┴────────────────────── Common Ground
```
