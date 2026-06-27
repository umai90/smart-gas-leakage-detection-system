# Software Requirements

## Development Environment

### Arduino IDE

| Requirement | Detail |
|---|---|
| **Software** | Arduino IDE |
| **Recommended Version** | 2.x (latest) |
| **Minimum Version** | 1.8.13 |
| **Download** | https://www.arduino.cc/en/software |
| **OS Support** | Windows 7+, macOS 10.10+, Linux (64-bit) |
| **Cost** | Free and open source |

**Arduino IDE 2.x is recommended** as it includes an integrated debugger, improved auto-complete, and built-in board/library manager.

---

## Required Libraries

| Library | Source | Installation |
|---|---|---|
| `LiquidCrystal` | Arduino Built-in | Pre-installed — no action needed |

No third-party libraries are required. The project compiles with a fresh Arduino IDE installation.

### Verify Library Is Present

In Arduino IDE:
1. **Sketch → Include Library → Manage Libraries**
2. Search "LiquidCrystal"
3. It should appear as "LiquidCrystal by Arduino" — already installed

---

## Board Support

| Board | Status |
|---|---|
| Arduino Uno (ATmega328P) | Fully tested — recommended |
| Arduino Nano | Compatible (same MCU, different form factor) |
| Arduino Mega 2560 | Compatible (verify pin numbers match) |
| ESP32 | Requires code modifications for v2.0 (see [FutureRoadmap.md](FutureRoadmap.md)) |

**Board package required:** Arduino AVR Boards (installed by default with Arduino IDE)

---

## Driver Requirements

### Windows

| Arduino Type | Driver | Notes |
|---|---|---|
| Genuine Arduino Uno | ATmega16U2 USB driver | Usually auto-installed by Windows |
| CH340-based clone | CH340G/CH341 driver | Manual download required |

**CH340 driver download:** Search "CH340 driver" from WCH official site.

### macOS

- macOS 10.14+: No driver needed for genuine Arduino Uno
- CH340 clones: Install CH34x driver from manufacturer

### Linux

- No driver installation needed
- User may need to be added to `dialout` group:
  ```bash
  sudo usermod -a -G dialout $USER
  ```
- Then log out and back in

---

## Serial Monitor Settings

| Setting | Required Value |
|---|---|
| Baud Rate | **9600** |
| Line Ending | Newline (or Both NL & CR) |
| Port | Same port as board selection |

Any serial terminal application works:
- Arduino IDE Serial Monitor (built-in)
- PuTTY (Windows)
- CoolTerm (Windows/macOS)
- `screen /dev/ttyACM0 9600` (Linux/macOS)

---

## IDE Configuration Checklist

Before uploading code, verify these settings in Arduino IDE:

- [ ] **Tools → Board:** Arduino Uno
- [ ] **Tools → Port:** COMx (Windows) or /dev/ttyACM0 (Linux/macOS)
- [ ] **Tools → Processor:** ATmega328P (default)
- [ ] Serial Monitor baud rate: 9600

---

## Compilation Requirements

The code uses standard C++11 features (included in Arduino IDE's AVR-GCC compiler):

- `const int` declarations
- `String()` class for Serial output formatting
- Standard Arduino API functions

No compiler flags or build settings need to be changed from defaults.

---

## Optional Tools

| Tool | Purpose | Required? |
|---|---|---|
| Fritzing | Circuit diagram creation | No |
| Tinkercad Circuits | Online circuit simulation | No |
| Proteus | Professional circuit simulation | No |
| VS Code + Arduino Extension | Alternative IDE | No |
| Git | Version control | Recommended |

---

## Version Control

It is recommended to use Git for tracking code changes:

```bash
git init
git add code/gas_detector_final.ino
git commit -m "Initial commit: gas leakage detection system"
```

The `.gitignore` file in this repository already excludes Arduino build artifacts, OS files, and secrets.
