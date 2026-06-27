# Changelog

All notable changes to this project will be documented in this file.

The format is based on [Keep a Changelog](https://keepachangelog.com/en/1.0.0/),
and this project adheres to [Semantic Versioning](https://semver.org/spec/v2.0.0.html).

---

## [1.0.0] - 2024-01-01

### Added
- Initial release of Smart Gas Leakage Detection System
- Arduino Uno based gas concentration monitoring via MQ-type sensor on A0
- 16×2 LCD display showing live gas level and system status
- Red LED alert indicator (pin 9) triggered on gas detection
- Green LED safe indicator (pin 8) in normal state
- Active buzzer (pin 13) with 500ms pulsed alarm pattern
- Calibration offset (50 units) to reduce ADC baseline noise
- Negative value clamping to prevent invalid readings
- Serial Monitor output at 9600 baud for real-time debugging
- Startup splash screen ("GAS DETECTION SYSTEM") with 2-second display
- Configurable threshold constant (default: 300)
- Named constants for all pin assignments and settings
- Combined best features from two previous prototype versions

### Architecture
- Merged `GAS_DETECTOR (1).ino` (simple LED+buzzer prototype) and
  `gas_leakage.ino` (LCD prototype) into unified `gas_detector_final.ino`
- Moved to `const int` from `int` for all configuration values
- Replaced magic numbers with named constants throughout

---

## [0.2.0] - 2023-12-01 (gas_leakage.ino)

### Added
- LCD display integration using LiquidCrystal library
- Live smoke level display on LCD row 0
- Alert/Normal status text on LCD row 1
- Startup splash screen
- Calibration offset (50 units)
- Threshold set to 200

### Changed
- Sensor threshold lowered to 200 (more sensitive)
- Buzzer moved to pin 13, LEDs to pins 8 and 9

---

## [0.1.0] - 2023-11-01 (GAS_DETECTOR (1).ino)

### Added
- Basic gas detection with MQ sensor on A0
- Red LED alert on gas detection (pin 2)
- Green LED normal indicator (pin 3)
- Active buzzer alert (pin 4)
- Serial Monitor output ("GAS LEAKING" / "NORMAL")
- Threshold set to 400

---

## Planned

### [2.0.0] - Future
- ESP32 migration for Wi-Fi connectivity
- Blynk IoT cloud integration
- Push notification support
- Remote threshold adjustment
- Timestamped data logging
