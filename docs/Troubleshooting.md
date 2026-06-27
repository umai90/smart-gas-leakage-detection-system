# Troubleshooting Guide

## Quick Diagnosis Table

| Symptom | Most Likely Cause | Fix |
|---|---|---|
| LCD completely dark | No power to LCD or contrast too low | Check VDD/GND; adjust potentiometer |
| LCD shows black blocks, no text | Contrast too high | Turn potentiometer down |
| LCD shows garbage characters | Wrong wiring on D4–D7 pins | Verify pins 4,5,6,7 match code |
| LCD row 0 shows text, row 1 blank | Code issue or cursor position | Check lcd.setCursor(0,1) call |
| Constant "GAS LEAKING" in clean air | Sensor warming up or threshold too low | Wait 60s; increase THRESHOLD |
| Reads 0 constantly | MQ AO pin not connected | Check A0 connection |
| Green LED never ON | Pin 8 wiring or LED polarity reversed | Check pin 8 → resistor → LED → GND |
| Red LED never ON | Pin 9 wiring or LED polarity reversed | Check pin 9 → resistor → LED → GND |
| Both LEDs OFF always | Common GND not connected | Check GND rail connections |
| Buzzer always ON | Buzzer polarity or pin 13 always HIGH | Check pin 13 wiring; verify logic |
| No buzzer sound on alert | Buzzer not connected or passive type | Verify pin 13; use active buzzer only |
| No Serial output | Wrong baud rate or COM port | Set Serial Monitor to 9600 baud |
| Upload fails | Wrong board or COM port selected | Tools → Board: Arduino Uno; correct COM |
| Readings fluctuate wildly | Loose A0 wire or sensor noise | Reseat wires; increase OFFSET |

---

## Detailed Diagnostics

### Problem: LCD Shows Nothing (Dark Screen)

**Check 1 — Power:**
```
Multimeter: Measure LCD pin 2 (VDD) to pin 1 (VSS)
Expected: 5V DC
If 0V: VDD not connected to 5V rail
```

**Check 2 — Contrast:**
- Slowly rotate the potentiometer from one end to the other
- Characters should appear somewhere in the range
- If still nothing after full rotation: check VO pin connection to pot wiper

**Check 3 — Init code:**
- Verify `lcd.begin(16, 2)` is in `setup()` before any `lcd.print()`

---

### Problem: False Alerts in Clean Air

**Step 1 — Wait for warm-up:**
MQ sensors require 20–60 seconds after power-on. If system just powered on, wait and observe if readings stabilize.

**Step 2 — Check baseline:**
Open Serial Monitor. Note the "Level" value in clean air after 60 seconds.
```
NORMAL | Level: 87   ← This is your baseline
```

If baseline is above ~150, the OFFSET may need increasing:
```cpp
const int OFFSET = 90;  // Increase from 50 to match baseline
```

**Step 3 — Check THRESHOLD:**
If baseline is 200 and THRESHOLD is 300, the gap is only 100 units — may cause frequent alerts. Raise THRESHOLD to 400.

---

### Problem: Gas Present But No Alert

**Check 1 — Sensor AO connection:**
Bring a lighter (unlit) close to the sensor. Watch Serial Monitor:
```
NORMAL | Level: 45   ← if this doesn't change, AO wire is loose
```

**Check 2 — THRESHOLD too high:**
If level reaches only 250 with gas and THRESHOLD is 300, lower threshold:
```cpp
const int THRESHOLD = 200;
```

**Check 3 — Sensor functionality:**
On the MQ sensor module, there is a small onboard LED that indicates power. Verify it is lit. If not, VCC is not connected.

---

### Problem: Upload Fails

**Error: "avrdude: stk500_recv(): programmer is not responding"**
- Unplug and replug Arduino
- Select correct COM port: Tools → Port
- Try pressing RESET button on Arduino just before upload starts

**Error: "Board at COMx is not available"**
- Install CH340 driver if using clone Arduino
- Try a different USB cable (some are charge-only)
- Try a different USB port

**Error: Compilation failed — 'LiquidCrystal' was not declared**
- Arduino IDE not fully installed; reinstall
- Or: Sketch → Include Library → LiquidCrystal (add manually)

---

### Problem: Readings Jump Erratically

**Cause 1 — Loose A0 wire:**
A floating analog pin reads noise. Wiggle the A0 wire and check if readings change. Reseat firmly.

**Cause 2 — Power supply instability:**
If powering from a battery or cheap charger, voltage fluctuations affect ADC. Use a quality USB supply or the Arduino's DC barrel jack with 9V.

**Cause 3 — EMI/interference:**
High-frequency devices nearby (motors, switching power supplies) can inject noise. Add a 100nF ceramic capacitor between A0 and GND on the breadboard, as close to the sensor as possible.

---

### Problem: Buzzer Makes No Sound

**Check 1 — Active vs Passive:**
Active buzzers sound with DC voltage. Passive buzzers need PWM tone. Use an active buzzer.
- Test: Connect buzzer directly to 5V and GND. Active type will buzz immediately. Passive type will not.

**Check 2 — Polarity:**
Active buzzers are polarized. Swap (+) and (−) connections if no sound.

**Check 3 — Pin 13 conflict:**
Pin 13 has a built-in LED on Arduino Uno. This does not prevent buzzer use but confirm the pin is actually going HIGH:
```cpp
// Add to loop() for testing:
Serial.println(digitalRead(13));  // Should print 1 during alert
```

---

## Serial Monitor Setup

1. Connect Arduino to PC
2. Open Arduino IDE
3. Click **Serial Monitor** icon (magnifying glass, top right)
4. Set baud rate dropdown to **9600**
5. Set line ending to "Newline" or "Both NL & CR"

You should see continuous output:
```
NORMAL | Level: 52
NORMAL | Level: 48
NORMAL | Level: 55
```

If output is garbled (strange characters): baud rate is wrong. Set to exactly 9600.

---

## Factory Reset Procedure

To restore default settings:
1. Open `code/gas_detector_final.ino`
2. Reset constants to defaults:
```cpp
const int THRESHOLD = 300;
const int OFFSET    = 50;
```
3. Re-upload to Arduino
