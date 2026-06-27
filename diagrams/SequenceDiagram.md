# Sequence Diagram

> Shows the time-ordered interactions between all components during startup, normal operation, and alert scenarios.

## Full System Sequence

```mermaid
sequenceDiagram
    participant PWR as Power Supply
    participant MCU as Arduino Uno
    participant SEN as MQ Sensor
    participant LCD as LCD Display
    participant GLED as Green LED
    participant RLED as Red LED
    participant BUZ as Buzzer
    participant SER as Serial Monitor

    Note over PWR,SER: ── STARTUP PHASE ──

    PWR->>MCU: 5V applied
    MCU->>SEN: 5V to VCC (heater starts)
    MCU->>LCD: lcd.begin(16, 2)
    MCU->>LCD: Show "GAS DETECTION SYSTEM"
    Note over MCU: delay(2000ms)
    MCU->>LCD: lcd.clear()

    Note over PWR,SER: ── NORMAL OPERATION ──

    loop Every ~110ms
        MCU->>SEN: analogRead(A0)
        SEN-->>MCU: raw = 52 (clean air)
        MCU->>MCU: level = 52 - 50 = 2
        MCU->>LCD: "Gas Level: 2   "
        MCU->>LCD: "   Normal       "
        MCU->>GLED: digitalWrite HIGH
        MCU->>RLED: digitalWrite LOW
        MCU->>BUZ: digitalWrite LOW
        MCU->>SER: "NORMAL | Level: 2"
        Note over MCU: delay(100ms)
    end

    Note over PWR,SER: ── GAS DETECTION EVENT ──

    MCU->>SEN: analogRead(A0)
    SEN-->>MCU: raw = 380 (gas present)
    MCU->>MCU: level = 380 - 50 = 330 ≥ 300!
    MCU->>LCD: "Gas Level: 330  "
    MCU->>LCD: "!! GAS LEAKING !!"
    MCU->>RLED: digitalWrite HIGH
    MCU->>GLED: digitalWrite LOW
    MCU->>BUZ: digitalWrite HIGH
    MCU->>SER: "ALERT: GAS LEAKING | Level: 330"
    Note over MCU: delay(500ms)
    MCU->>BUZ: digitalWrite LOW
    Note over MCU: delay(500ms)

    Note over PWR,SER: ── GAS CLEARS ──

    MCU->>SEN: analogRead(A0)
    SEN-->>MCU: raw = 55 (gas gone)
    MCU->>MCU: level = 55 - 50 = 5 < 300
    MCU->>LCD: "Gas Level: 5    "
    MCU->>LCD: "   Normal       "
    MCU->>GLED: digitalWrite HIGH
    MCU->>RLED: digitalWrite LOW
    MCU->>BUZ: digitalWrite LOW
    MCU->>SER: "NORMAL | Level: 5"
```

---

## Buzzer Pulse Sequence Detail

```mermaid
sequenceDiagram
    participant MCU as Arduino
    participant BUZ as Buzzer

    Note over MCU,BUZ: Alert active — level >= 300

    loop While level >= THRESHOLD
        MCU->>BUZ: HIGH (sound ON)
        Note over BUZ: Buzzing... 500ms
        MCU->>BUZ: LOW (sound OFF)
        Note over BUZ: Silent... 500ms
    end

    Note over MCU,BUZ: Gas cleared — level < 300
    MCU->>BUZ: LOW (stays silent)
```

---

## Serial Communication Sequence

```mermaid
sequenceDiagram
    participant MCU as Arduino Uno
    participant UART as UART Peripheral
    participant USB as USB-Serial Bridge
    participant PC as Serial Monitor

    MCU->>UART: Serial.begin(9600)
    UART->>USB: Baud rate configured
    USB->>PC: Connection established

    loop Every reading cycle
        MCU->>UART: Serial.println("NORMAL | Level: 52")
        UART->>USB: Transmit bytes at 9600 baud
        USB->>PC: Display text line
    end
```
