# Ender 3 V3 SE Custom Firmware

## Project Overview

This project maintains a customized version of the Creality Ender 3 V3 SE firmware based on Creality's V1.0.6 Marlin source code.

The objective is to implement targeted improvements while retaining normal printer functionality and compatibility with the original hardware.

The original Marlin README and license are preserved.

## Repository Information

- Repository: https://github.com/atrdriver1/Ender3V3SE-Firmware
- Development branch: `custom-firmware`
- Base firmware version: V1.0.6
- Build environment: Visual Studio Code with PlatformIO
- PlatformIO target: `STM32F103RET6_creality`

## Firmware Modification History

### Modification 001 – Automatic Heater Shutdown After Bed Leveling

**Status:** Implemented and successfully tested  
**Validation date:** December 16, 2026  
**Git commit:** `46b38d5`

#### Problem

After automatic bed leveling is initiated from the printer's display, the heaters may remain active unnecessarily after leveling has completed.

#### Solution

Automatically disable both the nozzle and bed heaters following successful completion of locally initiated automatic bed leveling.

Normal print-related heating and leveling operations are intended to remain unaffected.

#### Modified Source File

`Marlin/src/gcode/bedlevel/abl/G29.cpp`

#### Compilation Results

Successfully compiled on both development computers (Rig 1 and Rig 2).

| Resource | Used | Available | Usage |
|---|---:|---:|---:|
| RAM | 23,240 bytes | 65,536 bytes | 35.5% |
| Flash | 227,508 bytes | 524,288 bytes | 43.4% |

#### Verified Firmware Binary

Filename: `V1.0.6_Heater_Shutdown.bin`

SHA-256:

`efd8e4da8615eee6945cd1d2c3fd062387c03570c9eb5745fb63dca55e2ec48f`

The compiled binary, archived backup, and SD card copy were verified to be byte-for-byte identical using SHA-256.

#### Physical Printer Testing

Testing performed on December 16, 2026.

| Test | Result |
|---|---|
| Firmware installation | PASS |
| Normal printer startup | PASS |
| Automatic Z-offset calibration | PASS |
| 16-point automatic bed leveling | PASS |
| Bed mesh repeatability | PASS |
| EEPROM settings storage | PASS |
| Automatic nozzle heater shutdown | PASS |
| Automatic bed heater shutdown | PASS |
| Calibration cube printing | PASS |
| Print quality compared with previous firmware | No noticeable degradation |

#### Conclusion

The modification passed initial functional testing on the physical printer and is accepted as the current known-good custom firmware baseline.

Long-term reliability testing remains ongoing.

## Building the Firmware

1. Clone or synchronize the GitHub repository.
2. Check out the `custom-firmware` branch.
3. Open the Marlin project directory in Visual Studio Code.
4. Build using PlatformIO.
5. Locate the compiled binary at:

   `.pio/build/STM32F103RET6_creality/firmware.bin`

6. Copy the binary to the firmware backup directory using a descriptive filename.
7. Calculate and record the SHA