# M5Unit EncoderMotor Driver

## Overview

### SKU: U232 & U233

This Arduino library supports the M5Stack Unit EncoderMotor Driver (U232) and Unit 4EncoderMotor Driver (U233).
Both products use the public `M5UnitEncoderMotor` class. Product-specific protocol behavior is kept in separate
single-channel and four-channel drivers.

The library provides I2C APIs for open-loop PWM control, encoder feedback, speed and position closed-loop control,
motor supply voltage and current monitoring, RGB LED control, and persistent device settings.

## Supported Products

| Product | SKU | Constructor selector | Default I2C address | Motor channels |
| :--- | :---: | :--- | :---: | :---: |
| Unit EncoderMotor Driver | U232 | `M5Unit_EncoderMotor_Driver` | `0x2F` | 1 |
| Unit 4EncoderMotor Driver | U233 | `M5Unit_4EncoderMotor_Driver` | `0x24` | 4 |

Motor channel arguments are zero based. U232 uses channel `0`; U233 supports channels `0` through `3`.

## Related Links

- [Unit EncoderMotor Driver (U232) Document & Datasheet](https://docs.m5stack.com/en/products/sku/U232)
- [Unit 4EncoderMotor Driver (U233) Document & Datasheet](https://docs.m5stack.com/en/products/sku/U233)

## Required Libraries

- Arduino `Wire` library, included with the Arduino-ESP32 core

No third-party Arduino library is required.

## Installation

### Arduino IDE

Download this repository as a ZIP file and select **Sketch > Include Library > Add .ZIP Library**. After installation,
include the library with:

```cpp
#include <M5Unit-EncoderMotor-Driver.h>
```

### PlatformIO

Add the Git repository to `platformio.ini`:

```ini
lib_deps =
    https://github.com/m5stack/M5Unit-EncoderMotor-Driver.git
```

## Product Selection

Pass the matching product selector to the constructor:

```cpp
#include <M5Unit-EncoderMotor-Driver.h>

M5UnitEncoderMotor motor(M5Unit_EncoderMotor_Driver);
M5UnitEncoderMotor motors(M5Unit_4EncoderMotor_Driver);
```

Passing `0` as the address selects the default address for the chosen product:

```cpp
motor.begin(&Wire, 0, 21, 22, 400000);
motors.begin(&Wire, 0, 21, 22, 400000);
```

`begin()` arguments are the `TwoWire` instance, I2C address, SDA pin, SCL pin, and I2C frequency. The examples use
GPIO 21 for SDA and GPIO 22 for SCL; change these values for boards with different I2C pins.

## Speed Control

Speed values are signed encoder-count increments measured over 20 ms. They are not RPM, PWM duty, or linear speed.
The supported protocol range is `-127` through `127`.

The driver API performs only the operation requested by the caller. Application startup policy, such as stopping
open-loop output before entering Speed mode, remains explicit in the sketch:

```cpp
const M5UnitEncoderMotorPID speedPID = {10, 1, 15};

motor.setMotorRun(true);  // U232 only
motor.setMotorMode(M5_UNIT_ENCODER_MOTOR_MODE_NORMAL);
motor.setPWMDuty(0);
motor.runSpeed(15, speedPID);
```

`runSpeed(speedPoint)` writes the target and enters Speed mode without changing the existing PID. The overload that
accepts `M5UnitEncoderMotorPID` writes the supplied PID and target before changing the mode.

`getSpeed()` returns the raw signed encoder delta exposed by the product protocol. When the persistent encoder mode is
set to `BA`, the raw speed sign can be opposite the normalized closed-loop target; for example, a `+15` target can
produce a `-15` raw speed reading. The library does not hide or invert this protocol value.

## Position Control

Position values are signed 32-bit encoder counts. `runPosition()` writes the requested position PID, target position,
and maximum speed before entering Position mode. It does not clear the current encoder value or stop the motor first.

```cpp
const M5UnitEncoderMotorPID positionPID = {3, 1, 15};
motor.runPosition(1000, 20, positionPID);
```

## API Overview

| Group | Public methods |
| :--- | :--- |
| Device | `begin`, `isConnected`, `driverType`, `motorCount`, `getAddress`, `getDefaultAddress`, `getFirmwareVersion` |
| PWM and feedback | `setPWMDuty`, `getPWMDuty`, `setEncoder`, `clearEncoder`, `getEncoder`, `getSpeed` |
| Motor configuration | `setConfig`, `getConfig`, `setMotorMode`, `getMotorMode` |
| Position control | `setPositionPID`, `getPositionPID`, `setPositionPoint`, `getPositionPoint`, `setPositionMaxSpeed`, `getPositionMaxSpeed`, `runPosition` |
| Speed control | `setSpeedPID`, `getSpeedPID`, `setSpeedPoint`, `getSpeedPoint`, `runSpeed`, `stop` |
| Power monitoring | `getMotorCurrent`, `getVinADC12`, `getVinMillivolts`, `getVinVoltage` |
| Device settings | `setEncoderMode`, `getEncoderMode`, `setEncoderPullup`, `getEncoderPullup`, `setEncoderPullupMask`, `getEncoderPullupMask`, `setSoftStartStop`, `getSoftStartStop`, `setI2CAddress`, `getI2CAddress` |
| U232 motor power | `setMotorRun`, `getMotorRun`, `setMotorSleep` |
| RGB and identity | `setRGBColor`, `getRGBColor`, `setRGBBrightness`, `getRGBBrightness`, `getUID` |

All I2C methods return `true` on success and `false` on invalid arguments, unsupported product behavior, or an I2C
transaction failure.

## Product-Specific Behavior

### Encoder pull-ups

The four pull-up methods require [firmware V2 (`0x02`)](https://github.com/m5stack/M5Unit-EncoderMotor-Driver-Internal-FW/tree/V2).
Use `getFirmwareVersion()` before calling them. Firmware V1 supports the existing motor controls but does not
implement the pull-up registers. The library does not check the firmware version automatically.

- `setEncoderPullup(enabled, channel)` and `getEncoderPullup(enabled, channel)` use U232 register `0xD3`
  (channel 0) or U233 register `0xD2` (channels 0-3, preserving other channels). The channel defaults to 0.
  `true` pulls up both encoder phases; `false` restores pull-up on the interrupt phase only (A in AB mode, B in BA mode).
  Pass a `bool` variable to the getter. A changed setting is saved to flash and restarts the device. The setter does not wait
  for restart; wait for the device to come back online before the next command.
- `setEncoderPullupMask(mask)` replaces the entire pull-up configuration in one I2C write, without a read first.
  `getEncoderPullupMask(mask)` reads the register once into a `uint8_t` and leaves it unchanged on failure.
  U232 uses bit 0 only; U233 uses bits 0–3 for M1–M4. Unused bits are ignored. For example, on U233,
  `motors.setEncoderPullupMask(0x05)` enables both phases on M1 and M3 and restores interrupt-phase-only
  pull-up on M2 and M4. A changed mask triggers one save and restart. Wait for reconnection before reading back.

### Other device settings and power monitoring

- `setSoftStartStop()` writes a Boolean value on U232 and updates the selected channel bit on U233.
- `setMotorRun()` and `setMotorSleep()` are supported only by U232 and return `false` for U233.
- Both products reinitialize their I2C peripheral without restarting after an address change. The U232 protocol asks
  the host to wait about 300 ms before using the new address; U233 does not specify a fixed wait. The API returns
  immediately after sending the command, so application code is responsible for any required delay.
- Changing the encoder mode restarts the product. The setting is stored in flash and should not be written repeatedly.
- RGB color and brightness are independent APIs. `setRGBColor()` does not overwrite the current brightness.
- `getVinADC12()` reads the 12-bit ADC value (0-4095) from `0xB0`-`0xB1`. `getVinMillivolts()` reads
  `0xB2`-`0xB3`, and `getVinVoltage()` converts that reading to volts.
- On U233, voltage and current refer to the 5 V motor supply, not the external 6-12 V input.
  `getMotorCurrent()` reports the combined current of all four motor drivers, excluding Grove peripherals.

## Examples

- `UnitEncoderMotor_Speed` runs the U232 motor in closed-loop Speed mode.
- `Unit4EncoderMotor_Speed` runs all four U233 motors in closed-loop Speed mode.

Both examples cycle the onboard RGB LED through red, green, blue, and white during setup, then continuously print
speed, motor supply voltage, and current data.

## Versioning

The current library version is `0.2.0`. During initial development (`0.x`), minor releases may include
breaking changes. See the [changelog](CHANGELOG.md) for migration instructions.

For each release, keep the versions in `library.properties` and `library.json` identical, update `CHANGELOG.md`, and
create a Git tag named `MAJOR.MINOR.PATCH`.

## License

- [M5Unit EncoderMotor Driver - MIT](LICENSE)
