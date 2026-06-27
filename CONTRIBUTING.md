# Contributing Guidelines

Thank you for your interest in contributing to the Smart Gas Leakage Detection System!

---

## How to Contribute

### Reporting Bugs

1. Check existing issues to avoid duplicates.
2. Open a new issue with the title: `[BUG] Short description`.
3. Include:
   - Arduino IDE version
   - Hardware setup description
   - Steps to reproduce
   - Expected vs actual behavior
   - Serial Monitor output (if available)

### Suggesting Enhancements

1. Open an issue with the title: `[FEATURE] Short description`.
2. Describe the enhancement and its use case.
3. Reference any related hardware or libraries.

### Submitting Code

1. Fork this repository.
2. Create a feature branch:
   ```bash
   git checkout -b feature/your-feature-name
   ```
3. Make your changes following the code style below.
4. Test on real hardware before submitting.
5. Submit a pull request with a clear description.

---

## Code Style Guidelines

- Use `const int` for all pin and settings constants.
- Use descriptive ALL_CAPS names for constants (`SENSOR_PIN`, `THRESHOLD`).
- Use descriptive camelCase for variables (`readValue`, `gasLevel`).
- Add a single-line comment only where the WHY is non-obvious.
- Keep `setup()` and `loop()` clean — extract helpers where logic is complex.
- Always test on hardware, not just compilation.

---

## Hardware Contribution Guidelines

- If adding support for new sensors, document the sensor's datasheet reference.
- Provide wiring diagram or pin table for new hardware.
- State which Arduino boards were tested.

---

## Pull Request Checklist

- [ ] Code compiles without errors in Arduino IDE
- [ ] Tested on physical hardware
- [ ] README updated if new features/pins added
- [ ] CHANGELOG.md updated
- [ ] No hardcoded magic numbers (use named constants)

---

## Code of Conduct

Please follow our [Code of Conduct](CODE_OF_CONDUCT.md) in all interactions.
