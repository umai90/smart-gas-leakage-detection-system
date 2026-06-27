# Block Diagram

> Render this diagram on GitHub — Mermaid is natively supported in GitHub markdown.

## System Block Diagram

```mermaid
block-beta
  columns 3

  A["MQ Gas Sensor\n(Analog Input)"] space B["Arduino Uno\n(ATmega328P)\nProcessing Unit"]
  space space space
  space space C["16×2 LCD Display\n(Status Output)"]
  space space space
  space space D["Red LED\n(Alert Indicator)"]
  space space space
  space space E["Green LED\n(Safe Indicator)"]
  space space space
  space space F["Active Buzzer\n(Audio Alert)"]
  space space space
  G["USB / Serial\n(Debug Output)"] space space

  A --> B
  B --> C
  B --> D
  B --> E
  B --> F
  B --> G
```

---

## Simplified Block Diagram (Text Format)

```
┌─────────────────────────────────────────────────────────────────┐
│                    SMART GAS DETECTION SYSTEM                   │
├───────────────┬─────────────────────┬───────────────────────────┤
│               │                     │                           │
│   INPUT       │   PROCESSING        │   OUTPUT                  │
│               │                     │                           │
│  ┌──────────┐ │  ┌───────────────┐  │  ┌──────────────────────┐ │
│  │ MQ Gas   │ │  │  Arduino Uno  │  │  │   16×2 LCD Display   │ │
│  │ Sensor   │─┼─►│  ATmega328P   │──┼─►│  Gas Level + Status  │ │
│  │ (A0)     │ │  │               │  │  └──────────────────────┘ │
│  └──────────┘ │  │  • Read ADC   │  │  ┌──────────────────────┐ │
│               │  │  • Calibrate  │──┼─►│   Red LED (Pin 9)    │ │
│               │  │  • Compare    │  │  │   Alert Indicator    │ │
│               │  │  • Output     │  │  └──────────────────────┘ │
│               │  └───────────────┘  │  ┌──────────────────────┐ │
│               │                     │  │  Green LED (Pin 8)   │ │
│               │                     │──┼►   Safe Indicator    │ │
│               │                     │  └──────────────────────┘ │
│               │                     │  ┌──────────────────────┐ │
│               │                     │  │  Buzzer (Pin 13)     │ │
│               │                     │──┼►  Audio Alert        │ │
│               │                     │  └──────────────────────┘ │
│               │                     │  ┌──────────────────────┐ │
│               │                     │  │  Serial Monitor      │ │
│               │                     │──┼►  (USB / Debug)      │ │
│               │                     │  └──────────────────────┘ │
└───────────────┴─────────────────────┴───────────────────────────┘
```

---

## Power Block

```mermaid
graph LR
    USB[USB 5V\nor 9V DC] --> REG[Arduino\nVoltage Regulator]
    REG --> R5V[5V Rail]
    R5V --> MQ[MQ Sensor\n~150mA]
    R5V --> LCD[LCD Display\n~21mA]
    R5V --> GPIO[Arduino GPIO\n→ LEDs + Buzzer\n~60mA]
```
