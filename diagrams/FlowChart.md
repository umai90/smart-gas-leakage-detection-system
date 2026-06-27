# System Flowchart

> This flowchart describes the complete execution flow of `gas_detector_final.ino`.

## Main Program Flowchart

```mermaid
flowchart TD
    START([🔌 Power ON]) --> INIT1[Serial.begin 9600]
    INIT1 --> INIT2[Configure GPIO Pins\nSENSOR=INPUT\nBUZZER/LEDs=OUTPUT]
    INIT2 --> INIT3[lcd.begin 16×2]
    INIT3 --> SPLASH[Display Splash Screen\nRow0: GAS DETECTION\nRow1: SYSTEM]
    SPLASH --> WAIT[delay 2000ms]
    WAIT --> CLEAR[lcd.clear]
    CLEAR --> LOOP{Main Loop\nloop}

    LOOP --> READ[raw = analogRead A0\n0 to 1023]
    READ --> CAL[level = raw - 50]
    CAL --> CLAMP{level < 0?}
    CLAMP -->|Yes| ZERO[level = 0]
    CLAMP -->|No| DISP
    ZERO --> DISP

    DISP[LCD Row 0:\nGas Level: level]

    DISP --> CHECK{level >= 300?}

    CHECK -->|YES — Gas Detected| ALERT_LCD[LCD Row 1:\n!! GAS LEAKING !!]
    ALERT_LCD --> ALERT_LED[R_LED = HIGH\nG_LED = LOW]
    ALERT_LED --> BUZZ_ON[BUZZER = HIGH]
    BUZZ_ON --> SERIAL_A[Serial: ALERT GAS LEAKING\nLevel: level]
    SERIAL_A --> D500[delay 500ms]
    D500 --> BUZZ_OFF[BUZZER = LOW]
    BUZZ_OFF --> D500B[delay 500ms]
    D500B --> LOOP

    CHECK -->|NO — Normal| NORM_LCD[LCD Row 1:\nNormal]
    NORM_LCD --> NORM_LED[G_LED = HIGH\nR_LED = LOW\nBUZZER = LOW]
    NORM_LED --> SERIAL_N[Serial: NORMAL\nLevel: level]
    SERIAL_N --> D100[delay 100ms]
    D100 --> LOOP
```

---

## Decision Logic Detail

```mermaid
flowchart LR
    A[Raw ADC\n0–1023] --> B[Subtract\nOFFSET=50]
    B --> C{Result\nnegative?}
    C -->|Yes| D[Set to 0]
    C -->|No| E[Keep value]
    D --> F[Calibrated\nLevel]
    E --> F
    F --> G{≥ THRESHOLD\n300?}
    G -->|Yes| H[ALERT\nState]
    G -->|No| I[NORMAL\nState]
```

---

## Startup Sequence Flowchart

```mermaid
flowchart TD
    P([Power Applied]) --> S1[Serial.begin 9600]
    S1 --> S2[pinMode SENSOR INPUT]
    S2 --> S3[pinMode BUZZER OUTPUT]
    S3 --> S4[pinMode R_LED OUTPUT]
    S4 --> S5[pinMode G_LED OUTPUT]
    S5 --> S6[lcd.begin 16 2]
    S6 --> S7[lcd.clear]
    S7 --> S8["lcd.print Row 0:\n GAS DETECTION  "]
    S8 --> S9["lcd.print Row 1:\n    SYSTEM      "]
    S9 --> S10[delay 2000ms]
    S10 --> S11[lcd.clear]
    S11 --> MAIN([Enter Main Loop])
```
