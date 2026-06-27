# Circuit Explanation

## Overview

The circuit connects five functional blocks to the Arduino Uno: the gas sensor (input), the LCD display (output), two LEDs (output), and the buzzer (output). All components share a common 5V power rail and GND from the Arduino.

---

## Block 1 — MQ Gas Sensor Connection

The MQ sensor module has 4 pins:

| Sensor Pin | Arduino Pin | Description |
|---|---|---|
| VCC | 5V | Sensor power (includes heating element) |
| GND | GND | Ground |
| AO | A0 | Analog output — concentration signal |
| DO | (not used) | Digital threshold output — not used in this project |

**Why AO not DO?**
The AO (analog output) provides a continuous 0–5V signal proportional to gas concentration. The DO (digital output) only gives a binary HIGH/LOW based on an onboard potentiometer threshold, which is less flexible. Using AO allows the Arduino to read the actual numeric concentration and implement software-defined threshold control.

**Sensor warm-up:** The MQ sensor's heating element requires 20–60 seconds of power before readings stabilize. During warm-up, values will be elevated and unreliable — this is normal behavior.

---

## Block 2 — 16×2 LCD Connection (4-bit Mode)

The LCD is operated in 4-bit parallel mode using 6 digital pins from the Arduino. The `LiquidCrystal` library handles the communication protocol automatically.

```
LCD Physical Pins:
Pin 1  (VSS) → GND
Pin 2  (VDD) → 5V
Pin 3  (VO)  → Potentiometer wiper (contrast)
Pin 4  (RS)  → Arduino D2
Pin 5  (RW)  → GND  [write-only mode]
Pin 6  (EN)  → Arduino D3
Pin 7  (D0)  → (not connected — 4-bit mode)
Pin 8  (D1)  → (not connected — 4-bit mode)
Pin 9  (D2)  → (not connected — 4-bit mode)
Pin 10 (D3)  → (not connected — 4-bit mode)
Pin 11 (D4)  → Arduino D4
Pin 12 (D5)  → Arduino D5
Pin 13 (D6)  → Arduino D6
Pin 14 (D7)  → Arduino D7
Pin 15 (A)   → 5V (backlight anode)
Pin 16 (K)   → GND (backlight cathode)
```

**Contrast adjustment:** The potentiometer wiper connected to VO controls display contrast. Turn the pot until characters are clearly visible — too high makes display black, too low makes it invisible.

---

## Block 3 — LED Connections

Both LEDs use the same connection pattern with a current-limiting resistor:

```
Arduino D9 ──── [220Ω] ──── Red LED (+) ──── Red LED (−) ──── GND
Arduino D8 ──── [220Ω] ──── Green LED (+) ── Green LED (−) ── GND
```

**Why 220Ω?**
Arduino GPIO pins output 5V at up to 40mA. Standard LEDs have a forward voltage of ~2V and should operate at 10–20mA.

```
I = (Vcc - Vf) / R = (5V - 2V) / 220Ω = 13.6mA  ✓ Safe and visible
```

**LED polarity:** The longer leg (anode) connects to the resistor side; the shorter leg (cathode) connects to GND. Reversing polarity will prevent the LED from lighting up (it won't be damaged at 5V).

---

## Block 4 — Buzzer Connection

```
Arduino D13 ──── Buzzer (+) ──── Buzzer (−) ──── GND
```

The buzzer is an **active** type with a built-in oscillator. It produces a continuous tone whenever 5V DC is applied. No PWM or frequency control is needed.

**Polarity:** Active buzzers are polarized — the (+) pin must connect to the Arduino pin and (−) to GND. Some modules have the polarity marked on the housing.

**Current draw:** Active buzzers typically draw 30–80mA. Arduino pin 13 can supply up to 40mA safely; if the buzzer draws more, use a transistor (NPN 2N2222) as a driver:
```
D13 ──── 1kΩ ──── Base (2N2222)
                   Collector ──── Buzzer (+)
                   Emitter  ──── GND
Buzzer (−) ──── 5V
```

---

## Block 5 — Power Distribution

All components are powered from Arduino's onboard 5V regulated output:

```
USB 5V Input (or 9V → onboard regulator → 5V)
        │
        5V Rail
        ├──── MQ Sensor VCC          (~150mA, heater)
        ├──── LCD VDD                 (~1mA)
        ├──── LCD Backlight           (~20mA)
        ├──── Potentiometer           (~0.5mA)
        ├──── Green LED (via 220Ω)    (~14mA)
        ├──── Red LED (via 220Ω)      (~14mA)
        └──── Buzzer                  (~30–80mA)
                                      ─────────
                            Total:    ~230–280mA
```

This is within the USB 500mA supply limit. If powering from a 9V battery through the DC barrel jack, the onboard regulator handles conversion.

---

## Common Wiring Mistakes

| Mistake | Symptom | Fix |
|---|---|---|
| LCD contrast pot not set | Black screen or no characters visible | Adjust potentiometer until characters appear |
| MQ sensor AO not connected | Reads 0 constantly | Check A0 connection |
| LED polarity reversed | LED does not light | Flip LED orientation |
| Buzzer polarity reversed | No sound | Flip buzzer (+) and (−) |
| LCD RW not grounded | LCD behaves erratically | Connect RW pin 5 to GND |
| Missing resistors on LEDs | LEDs very bright then die / pin damage | Add 220Ω resistors |
| Sensor not warmed up | High readings in clean air | Wait 60 seconds after power-on |
