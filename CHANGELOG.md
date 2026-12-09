
# Changelog

All notable changes to the ESP32 Acura NSX GT3
Dashboard project will be documented in this file.

The project follows Semantic Versioning (SemVer).

## [Unreleased]

### Planned
- Live iRacing telemetry integration.
- USB serial telemetry communication.
- Wireless telemetry communication.
- Configurable RPM thresholds.
- Adjustable LED brightness.
- Multiple vehicle dashboard layouts.
- Custom PCB development.
- Custom dashboard enclosure.

## [3.0.0] - Development Release

### Added
- Acura NSX GT3 inspired dashboard layout.
- Graphical RPM scale from 0 to 8000 RPM.
- Four tyre pressure indicators.
- Vehicle speed indicator.
- Fuel remaining indicator.
- Fuel consumption per lap.
- Traction Control System (TCS) indicator.
- Anti-lock Braking System (ABS) indicator.
- Predicted lap time.
- Lap gain and loss indicator.
- TC Cut graphical indicator.
- Neutral gear indication.
- Hardware documentation.
- Wiring and GPIO documentation.
- Dashboard reference image.
- ESP32 hardware photographs.

### Changed
- Redesigned the complete dashboard interface.
- Improved display organisation.
- Updated simulated vehicle data.
- Optimised partial display updates.
- Retained external RPM shift LEDs.

### Known Limitations
- Vehicle telemetry is simulated.
- Live iRacing integration is not implemented.
- TC Cut and several vehicle parameters are static.
- Final dashboard validation is pending.
- MCP23017 electrical load verification is pending.

## [2.0.0] - Dashboard Demo

### Added
- Central gear indicator.
- Current lap timer.
- Previous lap timer.
- Brake bias indicator.
- Differential indicator.
- Automatic lap time simulation.
- Integrated RPM shift LED control.

### Changed
- Improved gear change simulation.
- Reduced display flickering.
- Removed separate numerical RPM indication.

## [1.1.0] - Combined Hardware Test

### Added
- Combined TFT display and RPM LED control.
- Simulated engine RPM.
- Automatic gear changes.
- Progressive LED illumination.
- Non-blocking timing using millis().

### Hardware
- ESP32-32E.
- ILI9341 TFT display.
- MCP23017 GPIO expander.
- 4 green LEDs.
- 8 red LEDs.
- 4 blue LEDs.

## [1.0.0] - Initial Development

### Added
- Initial ESP32 configuration.
- ILI9341 display communication.
- MCP23017 I2C communication.
- Individual LED testing.
- Initial dashboard experiments.

---

## Version Numbering

The project uses the following version format:

MAJOR.MINOR.PATCH

- MAJOR: Significant design or architecture changes.
- MINOR: New features and functionality.
- PATCH: Bug fixes and minor improvements.

## Author

Vidar Gudmundsson
