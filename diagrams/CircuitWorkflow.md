# Circuit Workflow Diagram

> Describes how electrical signals flow through the circuit during normal and alert states.

## Signal Flow Diagram

```mermaid
flowchart LR
    subgraph POWER["Power Supply"]
        USB[USB 5V]
        REG[Onboard\nVoltage\nRegulator]
        USB --> REG
    end

    subgraph SENSOR_BLOCK["Sensor Block"]
        MQ_H[Heating\nElement]
        MQ_S[SnO₂\nSensing Layer]
        VD[Voltage\nDivider]
        MQ_H -->|Warms| MQ_S
        MQ_S -->|Resistance ↓\nwith gas| VD
        VD -->|0–5V AO| ADC_PIN[A0 Pin]
    end

    subgraph MCU_BLOCK["Arduino Uno Processing"]
        ADC_PIN --> ADC[10-bit ADC\n0–1023]
        ADC --> SUB[Subtract\nOFFSET=50]
        SUB --> CLAMP[Clamp\nto ≥ 0]
        CLAMP --> COMP{Compare\nwith 300}
    end

    subgraph ALERT_BLOCK["Alert Outputs"]
        COMP -->|≥ 300| RL[Red LED\nPin 9 HIGH]
        COMP -->|≥ 300| GL_OFF[Green LED\nPin 8 LOW]
        COMP -->|≥ 300| BZ[Buzzer\nPin 13 PULSE]
        COMP -->|≥ 300| LCD_A[LCD Row 1\nGAS LEAKING]
        COMP -->|≥ 300| SER_A[Serial\nALERT]
    end

    subgraph NORMAL_BLOCK["Normal Outputs"]
        COMP -->|< 300| GL[Green LED\nPin 8 HIGH]
        COMP -->|< 300| RL_OFF[Red LED\nPin 9 LOW]
        COMP -->|< 300| BZ_OFF[Buzzer\nPin 13 LOW]
        COMP -->|< 300| LCD_N[LCD Row 1\nNormal]
        COMP -->|< 300| SER_N[Serial\nNORMAL]
    end

    REG -->|5V| MQ_H
    REG -->|5V| LCD_PWR[LCD VDD]
```

---

## Pin-Level Circuit Workflow (Text)

```
                        ┌─────────────────────────────────┐
                        │         ARDUINO UNO              │
  ┌──────────┐          │                                  │
  │ MQ GAS   │  AO─────►│ A0 → ADC → Calibrate → Compare │
  │ SENSOR   │  VCC─────│ 5V                               │
  │          │  GND─────│ GND                              │
  └──────────┘          │                                  │
                        │ D2 ─────────────────────────────►│ LCD RS
                        │ D3 ─────────────────────────────►│ LCD EN
                        │ D4 ─────────────────────────────►│ LCD D4
                        │ D5 ─────────────────────────────►│ LCD D5
                        │ D6 ─────────────────────────────►│ LCD D6
                        │ D7 ─────────────────────────────►│ LCD D7
                        │                                  │
                        │ D8 ───[220Ω]──── Green LED ─── GND
                        │ D9 ───[220Ω]──── Red LED ───── GND
                        │ D13 ──────────── Buzzer (+) ─── GND
                        │                                  │
                        │ USB ────────────────────────────► PC Serial Monitor
                        └─────────────────────────────────┘
```

---

## Voltage Level Diagram

```mermaid
xychart-beta
    title "MQ Sensor Analog Output vs Gas Concentration"
    x-axis ["Clean Air", "Low Gas", "Medium Gas", "High Gas", "Danger Level"]
    y-axis "ADC Reading (0-1023)" 0 --> 1023
    bar [52, 150, 280, 380, 500]
    line [300, 300, 300, 300, 300]
```

> The horizontal line at 300 represents the alert THRESHOLD.
> Bar values are approximate and vary by sensor and environment.

---

## State Transition Based on Circuit Signals

```mermaid
stateDiagram-v2
    [*] --> NORMAL : Power ON, level < 300

    NORMAL : NORMAL STATE\n• Pin 8 (G_LED) = HIGH\n• Pin 9 (R_LED) = LOW\n• Pin 13 (Buzzer) = LOW\n• LCD: "Normal"\n• Serial: NORMAL

    ALERT : ALERT STATE\n• Pin 8 (G_LED) = LOW\n• Pin 9 (R_LED) = HIGH\n• Pin 13 (Buzzer) = PULSING\n• LCD: "GAS LEAKING"\n• Serial: ALERT

    NORMAL --> ALERT : level ≥ 300\n(Gas detected)
    ALERT --> NORMAL : level < 300\n(Gas cleared)
```
