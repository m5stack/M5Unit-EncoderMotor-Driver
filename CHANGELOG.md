# Changelog

All notable changes to this project are documented in this file.

The project follows [Semantic Versioning](https://semver.org/).

## [0.2.0] - 2026-12-24

### Added

- Configure encoder pull-ups on U232 and U233 with firmware V2 (`0x02`).
- Read or update one channel with `getEncoderPullup()` and `setEncoderPullup()`, or all channels
  at once with `getEncoderPullupMask()` and `setEncoderPullupMask()`.

### Changed

- Documented firmware compatibility, restart behavior, and the power measurements reported by U233.
- Updated Arduino keywords and switched Arduino Lint to Library Manager update checks.

### Removed

- **Breaking change:** Removed `getVinADC8()`. Use `getVinADC12()` for the native 12-bit reading.
  To reproduce the previous 8-bit value, shift the result right by four bits (`adc12 >> 4`).

## [0.1.0] - 2026-11-16

### Added

- Unified `M5UnitEncoderMotor` public API for U232 and U233.
- Separate single-channel and four-channel protocol drivers.
- PWM, encoder, speed, position, voltage, current, RGB, and device configuration APIs.
- Closed-loop speed examples for both products with RGB and telemetry output.
- Arduino and PlatformIO library metadata.
- Public GitHub repository and issue tracker links.
- Arduino Lint and clang-format CI checks.
