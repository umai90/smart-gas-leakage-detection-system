# Components Documentation

## Hardware Components

### 1. Arduino Uno

| Attribute | Detail |
|---|---|
| **Role** | Main microcontroller — reads sensor, drives all outputs |
| **Microcontroller** | ATmega328P |
| **Operating Voltage** | 5V |
| **Analog Input Pins** | 6 (A0–A5), 10-bit ADC (0–1023) |
| **Digital I/O Pins** | 14 (6 PWM-capable) |
| **Clock Speed** | 16 MHz |
| **Flash Memory** | 32 KB |
| **SRAM** | 2 KB |
| **Communication** | USB (via ATmega16U2), UART, SPI, I2C |

**In this project:** Reads MQ sensor on A0, controls LCD via pins 2–7, drives LEDs on pins 8–9, drives buzzer on pin 13.

---

### 2. MQ-Type Gas Sensor (MQ-4 / MQ-2)

| Attribute | Detail |
|---|---|
| **Role** | Detects gas concentration in ambient air |
| **Sensing Material** | SnO₂ (tin dioxide) — metal oxide semiconductor |
| **Target Gas** | Methane (CH₄), natural gas (MQ-4); LPG, smoke, H₂ (MQ-2) |
| **Operating Voltage** | 5V DC |
| **Output** | Analog voltage (AO) — 0V to 5V |
| **Preheat Time** | 20–60 seconds for stable readings |
| **ADC Range** | 0–1023 (via Arduino 10-bit ADC) |

**Working Principle:** The SnO₂ sensing layer decreases in electrical resistance when target gas molecules are absorbed. This resistance change alters the voltage divider output, increasing the AO voltage proportionally to gas concentration.

**In this project:** AO pin connected to Arduino A0. Raw reading ranges from ~30–80 in clean air and rises sharply when gas is present. After OFFSET subtraction, clean air reads near 0; gas detection pushes reading above THRESHOLD (300).

---

### 3. 16×2 LCD Display (HD44780-compatible)

| Attribute | Detail |
|---|---|
| **Role** | Display real-time gas level and system status |
| **Type** | Character LCD, 16 columns × 2 rows |
| **Controller** | HD44780 (or compatible) |
| **Interface** | 4-bit parallel (using 6 Arduino pins) |
| **Operating Voltage** | 5V |
| **Contrast** | Adjusted via 10kΩ potentiometer on VO pin |
| **Backlight** | LED (A pin to 5V via resistor or directly) |

**In this project:** Connected in 4-bit mode. Row 0 displays "Gas Level: XXX", Row 1 displays "Normal" or "!! GAS LEAKING !!". Startup splash shows "GAS DETECTION SYSTEM" for 2 seconds.

---

### 4. Red LED

| Attribute | Detail |
|---|---|
| **Role** | Visual danger/alert indicator |
| **Color** | Red |
| **Forward Voltage** | ~2.0V |
| **Current Limiting** | 220Ω resistor in series |
| **Arduino Pin** | 9 |
| **State** | HIGH = ON (danger), LOW = OFF (normal) |

---

### 5. Green LED

| Attribute | Detail |
|---|---|
| **Role** | Visual safe/normal indicator |
| **Color** | Green |
| **Forward Voltage** | ~2.1V |
| **Current Limiting** | 220Ω resistor in series |
| **Arduino Pin** | 8 |
| **State** | HIGH = ON (normal), LOW = OFF (alert) |

**Design note:** Red and Green LEDs are always in opposite states — when one is ON, the other is always OFF. This provides unambiguous visual status.

---

### 6. Active Buzzer

| Attribute | Detail |
|---|---|
| **Role** | Audible alert on gas detection |
| **Type** | Active (has built-in oscillator — sounds when DC voltage applied) |
| **Operating Voltage** | 5V |
| **Arduino Pin** | 13 |
| **Pattern** | 500ms HIGH / 500ms LOW (pulsed alarm) |

**Note:** Active buzzers produce sound when a DC HIGH signal is applied. Passive buzzers require PWM. This project uses an active buzzer — do not substitute with a passive buzzer without changing the drive code.

---

### 7. Breadboard

| Attribute | Detail |
|---|---|
| **Role** | Prototyping platform — solderless connections |
| **Size** | 400 or 830 tie-point standard breadboard |
| **Purpose** | Houses sensor, LEDs, buzzer, and LCD connections |

---

### 8. Jumper Wires

| Attribute | Detail |
|---|---|
| **Role** | Electrical connections between components |
| **Type** | Male-to-Male for breadboard; Male-to-Female for Arduino headers |
| **Quantity** | ~20 wires |

---

### 9. 220Ω Resistors

| Attribute | Detail |
|---|---|
| **Role** | Current limiting for LEDs |
| **Value** | 220Ω |
| **Quantity** | 2 (one per LED) |
| **Purpose** | Prevents excessive current through LEDs (Arduino pin max: 40mA) |

**Calculation:** (5V - 2V forward voltage) / 220Ω ≈ 13.6mA — safe and bright.

---

### 10. 10kΩ Potentiometer

| Attribute | Detail |
|---|---|
| **Role** | LCD contrast adjustment |
| **Value** | 10kΩ linear taper |
| **Connection** | Outer pins to 5V and GND; wiper to LCD VO pin |
| **Purpose** | Tune LCD display contrast for readability |

---

## Software Components

| Component | Type | Purpose |
|---|---|---|
| Arduino IDE | Development environment | Code editing, compilation, upload |
| LiquidCrystal.h | Built-in Arduino library | 4-bit parallel LCD control |
| Serial (HardwareSerial) | Built-in Arduino class | 9600 baud serial output |
| analogRead() | Arduino built-in function | ADC reading from A0 |
| digitalWrite() | Arduino built-in function | GPIO HIGH/LOW control |
| delay() | Arduino built-in function | Timing control |
