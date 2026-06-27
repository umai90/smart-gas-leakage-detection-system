# Activity Diagram

> Models the dynamic behavior of the gas detection system as user and system activities.

## System Activity Diagram

```mermaid
stateDiagram-v2
    [*] --> PowerOn

    PowerOn --> Initializing : USB/Power connected
    Initializing --> SplashScreen : GPIO + Serial + LCD setup complete
    SplashScreen --> WarmingUp : 2 second splash shown

    WarmingUp --> Monitoring : Sensor stabilized\n(20–60 seconds)

    state Monitoring {
        [*] --> ReadSensor
        ReadSensor --> Calibrate : raw ADC value read
        Calibrate --> CheckThreshold : level = raw - 50, clamp to 0
        CheckThreshold --> NormalState : level < 300
        CheckThreshold --> AlertState : level >= 300

        state NormalState {
            [*] --> GreenLED_ON
            GreenLED_ON --> LCD_Normal
            LCD_Normal --> Serial_Normal
            Serial_Normal --> Delay100ms
            Delay100ms --> [*]
        }

        state AlertState {
            [*] --> RedLED_ON
            RedLED_ON --> LCD_Alert
            LCD_Alert --> Serial_Alert
            Serial_Alert --> Buzzer_ON
            Buzzer_ON --> Wait500ms
            Wait500ms --> Buzzer_OFF
            Buzzer_OFF --> Wait500ms_2
            Wait500ms_2 --> [*]
        }

        NormalState --> ReadSensor : loop
        AlertState --> ReadSensor : loop
    }

    Monitoring --> PowerOff : USB disconnected
    PowerOff --> [*]
```

---

## User Interaction Activity

```mermaid
sequenceDiagram
    actor User
    participant System as Arduino System

    User->>System: Power ON
    System->>System: Initialize Serial, GPIO, LCD
    System->>User: Show "GAS DETECTION SYSTEM" (2s)
    System->>System: Begin continuous monitoring

    loop Every 100ms (normal) or 1s (alert)
        System->>System: Read MQ sensor
        System->>System: Calibrate reading
        alt Gas level normal
            System->>User: LCD: "Normal" + level
            System->>User: Green LED ON
        else Gas level alert
            System->>User: LCD: "!! GAS LEAKING !!" + level
            System->>User: Red LED ON + Buzzer pulse
            System->>User: Serial: ALERT message
        end
    end

    User->>System: Gas source removed
    System->>User: Automatically returns to Normal state
```

---

## Alert Response Activity

```mermaid
flowchart TD
    A([Gas Detected]) --> B[LCD → GAS LEAKING]
    B --> C[Red LED ON]
    C --> D[Green LED OFF]
    D --> E[Buzzer HIGH 500ms]
    E --> F[Serial ALERT logged]
    F --> G[Buzzer LOW 500ms]
    G --> H{Gas still\ndetected?}
    H -->|Yes| E
    H -->|No| I[LCD → Normal]
    I --> J[Green LED ON]
    J --> K[Red LED OFF]
    K --> L[Buzzer OFF]
    L --> M([Return to Normal])
```
