# Ender 3 V3 SE Custom Firmware

## Project Overview

This project maintains a customized version of the Creality Ender 3 V3 SE firmware based on Creality's V1.0.6 Marlin source code.

The objective is to implement targeted improvements while retaining normal printer functionality and compatibility with the original hardware.

Development currently emphasizes OctoPrint-controlled printing while preserving standard SD card printing functionality wherever possible.

The original Marlin README and license are preserved.

## Repository Information

- Repository: https://github.com/atrdriver1/Ender3V3SE-Firmware
- Development branch: `custom-firmware`
- Base firmware version: V1.0.6
- Build environment: Visual Studio Code with PlatformIO
- PlatformIO target: `STM32F103RET6_creality`

## Firmware Modification History

### Modification 001 - Automatic Heater Shutdown After Bed Leveling

**Status:** Implemented and successfully tested  
**Validation date:** December 16, 2026  
**Git commit:** `46b38d5`  
**GitHub release:** `v1.0.6-custom.1`

#### Problem

After automatic bed leveling is initiated from the printer's display, the heaters may remain active unnecessarily after leveling has completed.

#### Solution

Automatically disable both the nozzle and bed heaters during successful completion of locally initiated automatic bed leveling.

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

Subsequent testing confirmed that the nozzle heater is disabled before the 16-point mesh probing sequence and the bed heater is disabled following the final center probe.

Both heaters are off when automatic bed leveling completes.

#### Conclusion

The modification passed initial functional testing on the physical printer and was accepted as the first known-good custom firmware baseline.

Long-term reliability testing remains ongoing.

### Modification 002 - Host Action Commands and Host Prompt Support

**Status:** Implemented; partially validated  
**Validation date:** December 17, 2026

#### Problem

The original firmware does not have Marlin Host Action Commands or Host Prompt Support enabled, limiting communication between the printer and OctoPrint.

#### Solution

Enable the following Marlin configuration options:

- `HOST_ACTION_COMMANDS`
- `HOST_PROMPT_SUPPORT`

These features provide the communication framework required for future integration of the printer's physical Pause, Resume, and Stop controls with OctoPrint.

#### Modified Source File

`Marlin/Configuration_adv.h`

#### Compilation Results

| Resource | Used | Available |
|---|---:|---:|
| RAM | 23,240 bytes | 65,536 bytes |
| Flash | 229,180 bytes | 524,288 bytes |

#### Verified Firmware Binary

Filename: `V1.0.6_Heater_Shutdown_Host_Actions.bin`

SHA-256:

`0b60217d4e396295f6979b67a98c160ef40dfb545d3cfa578acae2a986beb9b0`

#### Physical Printer Testing

- Firmware installation verified.
- M115 reports `HOST_ACTION_COMMANDS:1`.
- M115 reports `PROMPT_SUPPORT:1`.
- OctoPrint successfully enables host prompt support.
- Host pause and resume messages were observed during controlled testing without an active print job.
- Automatic bed leveling and heater shutdown remain functional.
- Normal OctoPrint calibration cube printing completed successfully.

#### Known Limitations

The original Creality Pause, Resume, and Stop routines perform independent printer movements and other operations designed primarily for SD card printing.

These routines require additional modification before they can safely control an OctoPrint print job.

**Do not use the physical Pause, Resume, or Stop buttons during OctoPrint-controlled printing until further development and testing have been completed.**

Use the OctoPrint interface for these operations.

### Modification 003 - Automatic Print Screen Activation

**Status:** Implemented and successfully tested  
**Validation date:** December 17, 2026

#### Problem

During OctoPrint-controlled printing, the original Creality display remains on the main menu instead of displaying the normal printing screen.

#### Solution

Modify the M75 and M77 print job timer commands to control the Creality DWIN display when no SD card file is open.

- M75 starts the print job timer and activates the printing screen.
- M77 stops the print job timer and returns the display to the main menu.

OctoPrint sends these commands automatically through its print job G-code scripts.

The existing SD card printing behavior is intended to remain unaffected.

#### Modified Source File

`Marlin/src/gcode/stats/M75-M78.cpp`

#### Compilation Results

| Resource | Used | Available |
|---|---:|---:|
| RAM | 23,240 bytes | 65,536 bytes |
| Flash | 229,212 bytes | 524,288 bytes |

#### Verified Firmware Binary

Filename: `V1.0.6_Heater_Shutdown_Host_Actions_Display.bin`

SHA-256:

`c7169b6dd6a497645eb81b601ada1f2882bfdcbbd4791633353f3dc37cd6a052`

#### Physical Printer Testing

| Test | Result |
|---|---|
| Manual M75 print screen activation | PASS |
| Manual M77 main menu restoration | PASS |
| Automatic print screen activation from OctoPrint | PASS |
| Normal calibration cube printing | PASS |
| Automatic main menu restoration after printing | PASS |

### Modification 004 - Host Print Progress and Time Display

**Status:** Implemented and successfully tested  
**Validation date:** December 17, 2026

#### Problem

Although the printing screen can be activated during OctoPrint-controlled printing, the original display routines obtain progress information from SD card printing.

Consequently, the progress percentage, elapsed time, and remaining time are not correctly displayed during host-controlled printing.

#### Solution

Enable Marlin M73 progress and remaining time reporting for the Creality DWIN display.

Modify the display routines to obtain progress information from Marlin's host-supplied progress values and elapsed time from the print job timer when printing under host control.

The display now supports:

- Print progress percentage.
- Elapsed print job time.
- Estimated remaining print time.
- Automatic progress and remaining time reset at the beginning of a new host print job.
- Automatic return to the main menu following successful print completion.

The original SD card progress display routines are retained.

#### Modified Source Files

- `Marlin/Configuration_adv.h`
- `Marlin/src/gcode/stats/M75-M78.cpp`
- `Marlin/src/inc/SanityCheck.h`
- `Marlin/src/lcd/dwin/e3v2/dwin.cpp`
- `Marlin/src/lcd/marlinui.cpp`
- `Marlin/src/lcd/marlinui.h`

#### Compilation Results

| Resource | Used | Available | Usage |
|---|---:|---:|---:|
| RAM | 23,248 bytes | 65,536 bytes | 35.5% |
| Flash | 229,684 bytes | 524,288 bytes | 43.8% |

#### Verified Firmware Binary

Filename: `V1.0.6_Heater_Shutdown_Host_Actions_Progress.bin`

SHA-256:

`38ccdab59187869bf39426c976a388541316276750761f67af6e729284e1d533`

The compiled binary, archived backup, and SD card copy were verified to be byte-for-byte identical using SHA-256.

#### Firmware Identification

M115 build timestamp:

`December 17, 2026 13:45:04`

Relevant reported capabilities:

- `HOST_ACTION_COMMANDS:1`
- `PROMPT_SUPPORT:1`
- `BUILD_PERCENT:1`
- `PRINT_JOB:1`
- `THERMAL_PROTECTION:1`

#### Manual Command Testing

The following commands were tested without an active print job:

| Command | Expected Result | Result |
|---|---|---|
| M75 | Activate printing screen | PASS |
| M73 P50 R10 | Display 50% and 00:10 remaining | PASS |
| M73 P75 R5 | Display 75% and 00:05 remaining | PASS |
| M77 | Return to main menu | PASS |
| M75 following M77 | Reset progress and time values | PASS |

Elapsed time was also verified to advance normally.

#### Physical Printer Testing

A calibration cube was printed through OctoPrint using the M73 Progress plugin.

During printing, the following readings were observed:

| Reading | Printer Display | OctoPrint |
|---|---:|---:|
| Progress | 42% | Approximately 40.7% calculated |
| Elapsed time | 00:09 | 9:00 |
| Remaining time | 00:13 | 13:06 |

The readings were taken approximately contemporaneously and demonstrate reasonable agreement between the printer display and OctoPrint.

| Test | Result |
|---|---|
| Firmware installation | PASS |
| Automatic printing screen activation | PASS |
| Progress percentage updates | PASS |
| Elapsed time updates | PASS |
| Remaining time updates | PASS |
| Calibration cube print completion | PASS |
| Automatic return to main menu | PASS |
| Nozzle heater shutdown after printing | PASS |
| Bed heater shutdown after printing | PASS |

The final displayed progress was 98% immediately before the display returned to the main menu. The print completed normally.

Elapsed print job time includes preheating because M75 is issued at the beginning of the OctoPrint print job.

#### Conclusion

The host-controlled print display modifications passed initial functional testing and are accepted as the current development baseline.

Physical printer Pause, Resume, and Stop controls remain under development.

## OctoPrint Configuration

The following OctoPrint configuration is required to take full advantage of the host print display modifications.

### G-code Scripts

Navigate to:

Settings > GCODE Scripts

#### Before print job starts

```
M75
```

#### After print job completes

```
M77
```

If existing scripts are present, preserve their required functionality when incorporating these commands.

The cancellation, pause, and resume scripts have not yet been finalized for integration with the printer's physical controls.

### M73 Progress Plugin

Install the M73 Progress plugin through the OctoPrint Plugin Manager.

Plugin information:

https://plugins.octoprint.org/plugins/m73progress/

Tested plugin version: 0.2.2

Enable the following plugin settings:

- Output time left
- Use time estimate

The development printer also uses the PrintTimeGenius plugin to improve estimated print time accuracy.

The M73 Progress plugin supplies the firmware with progress percentage and estimated remaining time through M73 commands.

The DisplayLayerProgress plugin is not required for this functionality.

## Current Development Baseline

**Date:** December 17, 2026

**Firmware:** V1.0.6 Custom

**Latest tested binary:**

`V1.0.6_Heater_Shutdown_Host_Actions_Progress.bin`

**SHA-256:**

`38ccdab59187869bf39426c976a388541316276750761f67af6e729284e1d533`

### Implemented Features

- Automatic heater shutdown during completion of locally initiated automatic bed leveling.
- Marlin Host Action Commands.
- Marlin Host Prompt Support.
- Automatic printing screen activation for OctoPrint print jobs.
- Host-controlled print progress percentage.
- Elapsed print job time.
- Estimated remaining print time.
- Automatic return to the main menu after successful print completion.

### Outstanding Development Tasks

1. Modify the physical Pause button to safely request an OctoPrint pause without executing independent Creality parking movements.
2. Modify the physical Resume button to safely request an OctoPrint resume without executing independent extrusion or movement commands.
3. Modify the physical Stop button to safely request OctoPrint cancellation without invoking inappropriate SD card abort routines.
4. Synchronize the printer display and button states with OctoPrint pause, resume, and cancellation events.
5. Configure and validate any required OctoPrint pause, resume, and cancellation G-code scripts.
6. Verify safe print head parking, retraction, position restoration, heater behavior, and stepper motor timeout handling.
7. Investigate displaying the current OctoPrint filename on the printer display.
8. Validate SD card printing and its original Pause, Resume, and Stop functionality.
9. Repeat regression testing of automatic bed leveling and heater shutdown using the latest firmware.
10. Continue long-term reliability testing.
11. Prepare a new GitHub firmware release after the remaining host control functionality has been validated.

### Safety and Compatibility Notes

- Use OctoPrint to pause, resume, or cancel active host-controlled print jobs.
- Do not use the physical printing screen Pause, Resume, or Stop buttons during host-controlled printing at this stage of development.
- SD card printing compatibility is a design objective but has not yet been fully regression tested with the latest modifications.
- Thermal protection remains enabled.
- Successful initial testing does not constitute comprehensive validation of all printer operating conditions.

## Building the Firmware

1. Clone or synchronize the GitHub repository.
2. Check out the `custom-firmware` branch.
3. Open the Marlin project directory in Visual Studio Code.
4. Clean the PlatformIO build environment.
5. Build using PlatformIO with the `STM32F103RET6_creality` target.
6. Locate the compiled binary at:

   `.pio/build/STM32F103RET6_creality/firmware.bin`

7. Copy the binary to the firmware backup directory using a descriptive filename.
8. Calculate and record the SHA-256 hash of the compiled binary.
9. Copy the verified firmware binary to a suitable SD card.
10. Verify that the compiled binary, archived backup, and SD card copy have identical SHA-256 hashes.

Example PowerShell command:

```powershell
Get-FileHash ".pio\build\STM32F103RET6_creality\firmware.bin" -Algorithm SHA256
```

Build-generated changes to `output.map` should not be included in firmware source commits.

## Firmware Installation

The following procedure was successfully used during development testing:

1. Use a compatible SD card formatted as FAT32 with a 4096-byte allocation unit size.
2. Place the verified firmware binary in the root directory of the SD card.
3. Use a unique firmware filename that has not previously been used to flash the printer.
4. Turn off the printer and disconnect its USB connection.
5. Insert the firmware SD card.
6. Turn on the printer and allow sufficient time for firmware installation.
7. Reconnect the USB cable and connect through OctoPrint.
8. Send M115 through the OctoPrint terminal.
9. Verify the firmware build timestamp and expected capabilities.
10. Perform functional testing before returning the printer to normal operation.

A previously used SD card failed to install an updated firmware binary during development. A freshly prepared 16 GB SanDisk SD card successfully installed the same firmware.

The exact cause of the original SD card installation failure was not established.

## Development and Release Policy

Firmware modifications should be compiled, documented, and tested on the physical printer before being accepted as a development baseline.

Verified firmware binaries should be archived with descriptive filenames and recorded SHA-256 hashes.

Development commits may contain partially implemented features provided their limitations and outstanding validation requirements are clearly documented.

Public firmware releases should identify supported functionality, configuration requirements, known limitations, and relevant test results.