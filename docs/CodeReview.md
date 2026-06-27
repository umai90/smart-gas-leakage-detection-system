# Code Review

**File reviewed:** `code/gas_detector_final.ino`
**Review type:** Readability, maintainability, correctness, embedded best practices

---

## Summary

The code is clean, well-structured, and suitable for a beginner-to-intermediate Arduino project. It demonstrates correct use of named constants, calibration logic, and dual-output (LCD + Serial). The following review identifies specific areas for improvement — none are blocking issues, but they would meaningfully improve production-readiness.

---

## Strengths

| Aspect | Detail |
|---|---|
| Named constants | All pins and settings use `const int` — easy to reconfigure |
| Calibration offset | Noise subtraction prevents false positives |
| Negative clamping | `if (level < 0) level = 0` prevents invalid states |
| Dual output | Both LCD and Serial provide feedback for different users |
| Pulsed buzzer | 500ms pattern is more practical than constant alarm |
| Startup splash | Professional initialization screen |
| Clean structure | `setup()` and `loop()` are concise and readable |

---

## Issues Found

### Issue 1 — No Sensor Warm-Up Delay

**Severity:** Medium
**Location:** `setup()` function

**Problem:** MQ-series sensors require 20–60 seconds of heater warm-up before readings are reliable. The code does not enforce a warm-up delay, so readings immediately after power-on are unreliable and may trigger false alerts.

**Current code:**
```cpp
void setup() {
  // ... initialization ...
  delay(2000);  // Only 2 seconds — not enough for sensor warm-up
  lcd.clear();
}
```

**Suggested fix:**
```cpp
void setup() {
  // ... initialization ...
  delay(2000);  // Splash screen
  lcd.clear();

  // Sensor warm-up
  lcd.setCursor(0, 0);
  lcd.print("Warming up...   ");
  for (int i = 30; i > 0; i--) {
    lcd.setCursor(0, 1);
    lcd.print("Wait: ");
    lcd.print(i);
    lcd.print("s  ");
    delay(1000);
  }
  lcd.clear();
}
```

---

### Issue 2 — Blocking Delays in Alert State

**Severity:** Medium
**Location:** `loop()`, alert branch

**Problem:** Using `delay(500)` to create the buzzer pulse pattern blocks all other operations (sensor reading, LCD update) for 1 full second per loop cycle. During this time, the system cannot respond to changes in gas concentration.

**Current code:**
```cpp
digitalWrite(BUZZER_PIN, HIGH);
Serial.println("ALERT: GAS LEAKING | Level: " + String(level));
delay(500);
digitalWrite(BUZZER_PIN, LOW);
delay(500);
```

**Suggested fix (non-blocking using `millis()`):**
```cpp
// Add at top of file:
unsigned long lastBuzzTime = 0;
bool buzzState = false;

// In loop(), replace delay-based buzzer:
unsigned long now = millis();
if (now - lastBuzzTime >= 500) {
  lastBuzzTime = now;
  buzzState = !buzzState;
  digitalWrite(BUZZER_PIN, buzzState ? HIGH : LOW);
}
```

**Benefit:** Sensor continues reading and LCD continues updating every 100ms even during alerts.

---

### Issue 3 — Magic Numbers in lcd.begin()

**Severity:** Low
**Location:** `setup()`, line: `lcd.begin(16, 2);`

**Problem:** `16` and `2` are magic numbers representing LCD columns and rows. These should be named constants for clarity and future-proofing.

**Suggested fix:**
```cpp
const int LCD_COLS = 16;
const int LCD_ROWS = 2;
// ...
lcd.begin(LCD_COLS, LCD_ROWS);
```

---

### Issue 4 — Two Separate if Statements Instead of if/else if

**Severity:** Low
**Location:** `loop()`, threshold check

**Problem:** The code uses `if (level >= THRESHOLD)` followed by a separate `if (level < THRESHOLD)`. While a final `else` block covers the second case, using two independent `if` checks is slightly less clear than a single `if/else` construct. If a future edit adds code between them, the logic relationship becomes ambiguous.

**Current code:**
```cpp
if (level >= THRESHOLD) {
  // alert
}

// ... what goes here makes it look like two independent checks
if (level < THRESHOLD) {  // ← Actually an else
```

Wait — looking at the actual code again, the code already uses `if / else`:
```cpp
if (level >= THRESHOLD) {
  // alert state
} else {
  // normal state
}
```
This is correct. **No issue here.** ✓

---

### Issue 5 — String Concatenation in Serial.println()

**Severity:** Low
**Location:** `loop()`, both branches

**Problem:** `Serial.println("ALERT: GAS LEAKING | Level: " + String(level))` creates a temporary `String` object on every loop iteration. On Arduino (limited SRAM), frequent `String` allocations can cause heap fragmentation over hours of operation.

**Current code:**
```cpp
Serial.println("ALERT: GAS LEAKING | Level: " + String(level));
```

**Suggested fix (no heap allocation):**
```cpp
Serial.print("ALERT: GAS LEAKING | Level: ");
Serial.println(level);
```

---

### Issue 6 — LCD Text Padding

**Severity:** Low
**Location:** Normal state LCD print

**Problem:** `lcd.print("   Normal       ")` uses hardcoded spaces for padding. If the message changes, the padding must be manually recounted. `lcd.print` does not auto-clear previous characters.

**Suggested fix:**
```cpp
lcd.setCursor(0, 1);
lcd.print("                ");  // Clear row first
lcd.setCursor(0, 1);
lcd.print("   Normal");
```

Or use a helper:
```cpp
void lcdPrintRow(int row, const char* msg) {
  lcd.setCursor(0, row);
  lcd.print("                ");  // 16 spaces
  lcd.setCursor(0, row);
  lcd.print(msg);
}
```

---

## Summary Table

| Issue | Severity | Effort to Fix | Impact |
|---|---|---|---|
| No sensor warm-up delay | Medium | Low | Eliminates post-boot false alerts |
| Blocking delays in alert | Medium | Medium | Enables continuous monitoring during alarm |
| Magic numbers in lcd.begin() | Low | Trivial | Improves readability |
| String() in Serial.println() | Low | Trivial | Reduces heap fragmentation |
| LCD text padding | Low | Low | Improves maintainability |

---

## Overall Rating

**Code quality: Good (7/10)**

Suitable for a portfolio project and educational demonstration. Apply the blocking-delay fix (Issue 2) and warm-up delay (Issue 1) before deploying in any real safety context.
