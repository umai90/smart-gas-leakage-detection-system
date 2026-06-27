# Security Policy

## Project Security Context

This is an embedded systems / hardware project. Security considerations apply to:

- Physical device security
- Serial communication data
- Future IoT/cloud connectivity (planned features)

---

## Supported Versions

| Version | Supported |
|---|---|
| 1.0.x | Yes |
| < 1.0 | No |

---

## Reporting a Vulnerability

If you discover a security vulnerability in this project, please:

1. **Do NOT** open a public GitHub issue for security vulnerabilities.
2. Contact the maintainer directly via email (see README for contact).
3. Include in your report:
   - Description of the vulnerability
   - Steps to reproduce
   - Potential impact
   - Suggested fix (if available)

You will receive a response within **48 hours**.

---

## Security Considerations for Deployment

### Physical Security
- Mount the device in a tamper-resistant enclosure.
- Ensure sensor is positioned at appropriate height for the target gas (methane rises; LPG sinks).
- Protect wiring from physical damage and moisture.

### Power Security
- Use a regulated 5V power supply rated for continuous operation.
- Consider UPS or battery backup for critical installations.
- Never use unregulated or fluctuating power sources.

### Serial Communication
- Serial Monitor output (9600 baud) is unencrypted and unprotected.
- Do not connect to public networks without proper security measures.
- For production deployments, disable Serial.println() to reduce attack surface.

### Future IoT Security (Planned)
- Use HTTPS/TLS for any cloud communication.
- Store Wi-Fi credentials in separate `secrets.h` (excluded from git via .gitignore).
- Use token-based authentication for cloud platforms.
- Never hardcode API keys or passwords in source code.

---

## Disclaimer

This project is intended for educational and prototyping purposes. It is **not certified** for use as a primary safety device in life-critical applications. For industrial or commercial gas detection, use certified and regulatory-compliant equipment.
