# System Architecture Diagram

> Mermaid diagrams render natively on GitHub.

## Layered System Architecture

```mermaid
graph TB
    subgraph PHYSICAL["Physical Layer — Hardware"]
        MQ["MQ Gas Sensor\nAnalog 0–5V output"]
        LEDS["LEDs (Red + Green)\nPin 8 & 9"]
        BUZ["Active Buzzer\nPin 13"]
        LCD["16×2 LCD Display\nPins 2–7"]
    end

    subgraph MCU["Processing Layer — Arduino Uno ATmega328P"]
        ADC["ADC\nanalogRead(A0)\n10-bit 0–1023"]
        CAL["Calibration\nlevel = raw - OFFSET\nClamp to 0"]
        THR["Threshold\nComparator\nlevel >= 300?"]
        GPIO["GPIO Driver\ndigitalWrite()"]
        LCDC["LCD Controller\nLiquidCrystal lib"]
        SER["Serial\n9600 baud\nSerial.println()"]
    end

    subgraph OUTPUT["Output Layer — User Interfaces"]
        DISPLAY["LCD Screen\nLive Level + Status"]
        VISUAL["LED Indicators\nRed / Green"]
        AUDIO["Buzzer Alarm\n500ms pulse pattern"]
        DEBUG["Serial Monitor\nPC Debug Output"]
    end

    MQ -->|Analog voltage| ADC
    ADC --> CAL
    CAL --> THR
    THR -->|Alert| GPIO
    THR -->|Normal| GPIO
    THR --> LCDC
    THR --> SER
    GPIO --> LEDS
    GPIO --> BUZ
    LCDC --> LCD
    LCD --> DISPLAY
    LEDS --> VISUAL
    BUZ --> AUDIO
    SER --> DEBUG
```

---

## Component Interaction Architecture

```mermaid
graph LR
    subgraph SENSOR["Sensing"]
        S1["MQ Sensor\nHeating element\nSnO₂ layer\nVoltage divider"]
    end

    subgraph ARDUINO["Arduino Uno"]
        S2["analogRead(A0)"]
        S3["level = raw - 50"]
        S4{level >= 300?}
        S5["Alert State"]
        S6["Normal State"]
    end

    subgraph OUTPUTS["Outputs"]
        O1["Red LED ON\nGreen LED OFF\nBuzzer Pulse\nLCD: GAS LEAKING\nSerial: ALERT"]
        O2["Green LED ON\nRed LED OFF\nBuzzer OFF\nLCD: Normal\nSerial: NORMAL"]
    end

    S1 -->|0–5V analog| S2
    S2 --> S3
    S3 --> S4
    S4 -->|Yes| S5
    S4 -->|No| S6
    S5 --> O1
    S6 --> O2
```

---

## Software Stack

```
┌──────────────────────────────────────────────┐
│              APPLICATION LAYER               │
│         gas_detector_final.ino               │
│    (setup() + loop() + state machine)        │
├──────────────────────────────────────────────┤
│              LIBRARY LAYER                   │
│    LiquidCrystal.h (LCD control)             │
│    Arduino.h (core API)                      │
├──────────────────────────────────────────────┤
│              HARDWARE ABSTRACTION            │
│    analogRead() — ADC peripheral             │
│    digitalWrite() — GPIO peripheral          │
│    Serial — UART peripheral                  │
├──────────────────────────────────────────────┤
│              HARDWARE LAYER                  │
│    ATmega328P MCU                            │
│    10-bit ADC, GPIO, UART, Timer             │
└──────────────────────────────────────────────┘
```
