# Installation Guide

## Prerequisites

Before starting, ensure you have:

- [ ] Arduino Uno board
- [ ] MQ-type gas sensor module (MQ-4 or MQ-2)
- [ ] 16×2 LCD display (HD44780-compatible)
- [ ] Red and Green LEDs
- [ ] Active buzzer
- [ ] 220Ω resistors × 2
- [ ] 10kΩ potentiometer
- [ ] Breadboard and jumper wires
- [ ] USB Type-B cable
- [ ] Computer with Windows / macOS / Linux

---

## Step 1 — Install Arduino IDE

1. Visit [https://www.arduino.cc/en/software](https://www.arduino.cc/en/software)
2. Download Arduino IDE 2.x (recommended) or 1.8.x
3. Run the installer and follow prompts
4. Launch Arduino IDE

**No additional libraries needed** — `LiquidCrystal` is included with Arduino IDE by default.

---

## Step 2 — Install USB Driver (if needed)

| Arduino Type | Driver |
|---|---|
| Official Arduino Uno | ATmega16U2 — usually auto-installed by OS |
| Chinese Clone (CH340) | CH340 driver — download from manufacturer |

To verify driver installation:
- **Windows:** Device Manager → Ports (COM & LPT) → Arduino Uno (COMx)
- **macOS:** `/dev/cu.usbmodem*` appears in terminal
- **Linux:** `/dev/ttyACM0` or `/dev/ttyUSB0`

---

## Step 3 — Assemble the Circuit

Follow this order to avoid mistakes:

### 3a. Power Rails
- Connect Arduino `5V` to breadboard positive (+) rail
- Connect Arduino `GND` to breadboard negative (−) rail

### 3b. MQ Gas Sensor
```
Sensor VCC → Breadboard 5V rail
Sensor GND → Breadboard GND rail
Sensor AO  → Arduino A0
```

### 3c. Potentiometer (for LCD contrast)
```
Left pin   → Breadboard 5V rail
Right pin  → Breadboard GND rail
Middle pin → LCD VO (pin 3)
```

### 3d. LCD Display
```
LCD Pin 1  (VSS) → GND rail
LCD Pin 2  (VDD) → 5V rail
LCD Pin 3  (VO)  → Potentiometer wiper
LCD Pin 4  (RS)  → Arduino D2
LCD Pin 5  (RW)  → GND rail
LCD Pin 6  (EN)  → Arduino D3
LCD Pin 11 (D4)  → Arduino D4
LCD Pin 12 (D5)  → Arduino D5
LCD Pin 13 (D6)  → Arduino D6
LCD Pin 14 (D7)  → Arduino D7
LCD Pin 15 (A)   → 5V rail
LCD Pin 16 (K)   → GND rail
```

### 3e. Green LED (Safe indicator)
```
Arduino D8 → 220Ω resistor → LED anode (long leg)
LED cathode (short leg) → GND rail
```

### 3f. Red LED (Alert indicator)
```
Arduino D9 → 220Ω resistor → LED anode (long leg)
LED cathode (short leg) → GND rail
```

### 3g. Active Buzzer
```
Buzzer (+) → Arduino D13
Buzzer (−) → GND rail
```

---

## Step 4 — Verify Circuit Before Power-On

Check these before connecting USB:

- [ ] No exposed wire bridges between 5V and GND (short circuit)
- [ ] LED resistors in place (not direct connection)
- [ ] LCD RW pin tied to GND
- [ ] MQ sensor AO connected to A0 (not D0/digital)
- [ ] All GND connections joined to common GND rail

---

## Step 5 — Open the Code

1. In Arduino IDE: **File → Open**
2. Navigate to `code/gas_detector_final.ino`
3. Click Open

---

## Step 6 — Configure Arduino IDE

1. **Tools → Board → Arduino AVR Boards → Arduino Uno**
2. **Tools → Port → COMx** (select your Arduino's port)

---

## Step 7 — Compile and Upload

1. Click **Verify** (checkmark icon) — wait for "Done compiling"
2. Connect Arduino via USB
3. Click **Upload** (arrow icon) — wait for "Done uploading"

Expected output in IDE:
```
Sketch uses 3,XXX bytes (X%) of program storage space.
Global variables use XXX bytes (X%) of dynamic memory.
Done uploading.
```

---

## Step 8 — First Boot Verification

After upload:

1. LCD should show "GAS DETECTION SYSTEM" for 2 seconds
2. LCD clears and shows "Gas Level: XX" on row 0
3. "Normal" displayed on row 1
4. Green LED turns ON
5. Open Serial Monitor (Ctrl+Shift+M), set baud to **9600**
6. You should see: `NORMAL | Level: XX` printing every ~100ms

---

## Step 9 — Calibrate if Needed

If readings in clean air are above 50 (after offset), adjust the `OFFSET` constant:

```cpp
const int OFFSET = 50;  // Increase this if baseline is too high
```

If sensor shows elevated values after 60+ seconds of warm-up in clean air, increase OFFSET to match baseline, then re-upload.

---

## Troubleshooting Quick Reference

| Problem | Most Likely Cause |
|---|---|
| LCD shows nothing | Contrast too low — adjust potentiometer |
| LCD shows black blocks | Contrast too high — adjust potentiometer |
| Constant alert in clean air | Sensor warming up (wait 60s), or THRESHOLD too low |
| No Serial output | Wrong COM port or baud rate not set to 9600 |
| Buzzer always ON | Check pin 13 wiring and buzzer polarity |
| Green LED never turns ON | Check pin 8 wiring and LED polarity |

See [Troubleshooting.md](Troubleshooting.md) for complete diagnostics.
