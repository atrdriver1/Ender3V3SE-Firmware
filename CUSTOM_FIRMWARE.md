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

**Status:** Implemented; host controls subsequently validated in Modification 005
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

These limitations applied to this intermediate build. Use Modification 005 or later with the required OctoPrint scripts for physical host print controls.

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

Physical printer Pause, Resume, and Stop controls were subsequently implemented in Modification 005.

### Modification 005 - Physical Host Print Controls

**Status:** Implemented and initially validated December 21, 2026.

The physical Pause, Print (resume), and Stop selections request OctoPrint actions via `//action:pause`, `//action:resume`, and `//action:cancel` for host jobs. The host path bypasses the original SD parking, extrusion and abort routines. OctoPrint performs the actual job control and movement scripts. M76 pauses the timer and refreshes the host printing screen; M75 resumes it and M77 returns to the main menu.

Modified files: `Marlin/src/lcd/dwin/e3v2/dwin.cpp` and `Marlin/src/gcode/stats/M75-M78.cpp`.

RAM: 23,248 bytes; Flash: 229,876 bytes.

Verified binary: `V1.0.6_Heater_Shutdown_Host_Actions_Print_Controls.bin`

SHA-256: `961ee3e3fbaeb72ff694808cc9402c87cdcd002b7a90ecfef07fa8817e6f7b1b`

Manual action tests and live cube pause, resume and cancellation passed. Cancellation position capture initially failed intermittently, preventing the scripted Z lift. Tests in safe mode and subsequently normal mode succeeded, including with Cancel Objects enabled. The cause was not established.

### Modification 006 - Saved Print State and Host Parking

**Status:** Implemented and initially validated December 21-23, 2026.

Enable one saved position slot (`SAVED_POSITIONS 1`). Extend G60/G61 with an optional P flag to save and restore the positioning mode bitmask (including extrusion mode) and feedrate alongside the existing position. Standard commands without P retain their original behavior. G61 S0 E P restores the logical extrusion coordinate and saved modes/feedrate without physical extrusion; the saved mode state is consumed on restoration.

Modified files:

- `Marlin/Configuration_adv.h`
- `Marlin/src/gcode/feature/pause/G60.cpp`
- `Marlin/src/gcode/feature/pause/G61.cpp`
- `Marlin/src/module/motion.cpp`
- `Marlin/src/module/motion.h`

RAM: 23,272 bytes; Flash: 230,476 bytes.

Verified binary: `V1.0.6_Heater_Shutdown_Host_Actions_Saved_State.bin`

SHA-256: `29a5a24cad9e7b08ee18a9c2a9259f56c042f14379ab97b77a7b1fc8063414ff`

Manual tests verified XYZ restoration, absolute and relative positioning/extrusion modes, and feedrate restoration. Live absolute and relative extrusion cube tests passed, including repeated pauses and cancellation while paused. Minor pause blemishes were observed. Standalone SD pause/resume and cancellation were also tested with the printer-side runout sensor bypassed.

### Modification 007 - Host Filename Display

**Status:** Implemented and initially validated December 23, 2026.

M117 FILENAME: stores a host filename in a 128-byte buffer. Ordinary M117 messages retain their existing behavior. The print screen uses the host filename for host jobs and the original SD filename for SD jobs. Scrolling state is reset on screen entry, the scrolling buffer is null-terminated, and the final character is included. M77 clears the host filename. Pause/resume retains it.

The SD startup path queues file opening before the file is actually open. An additional check of the SD recovery printing flag preserves SD filenames during this interval.

Modified files: `Marlin/src/gcode/lcd/M117.cpp`, `Marlin/src/gcode/stats/M75-M78.cpp`, `Marlin/src/lcd/dwin/e3v2/dwin.cpp`, `Marlin/src/lcd/dwin/e3v2/dwin.h`.

| Build | RAM (bytes) | Flash (bytes) |
|---|---:|---:|
| Filename | 23,400 | 230,596 |
| SD filename fix | 23,400 | 230,612 |

Verified binaries and SHA-256:

- `V1.0.6_Heater_Shutdown_Host_Actions_Filename.bin`: `941ce8580a6e3d6042c4b12e3e78506054bcb1dedd880727ecfe8f59bc4b4a95`
- `V1.0.6_Heater_Shutdown_Host_Actions_Filename_SD_Fix.bin`: `c70d5e7ff757c35afb2d405fa3a1321120f75fd23fad137a2f0c25d6d4e69f5e`

Short and long host filenames, scrolling, pause/resume, clearing after completion/cancellation, SD filename display and SD-to-host filename transition passed initial tests. Arbitrary Unicode and maximum-length command handling have not been validated.

### Modification 008 - Print Completion State Reset

**Status:** Implemented and initially validated December 24, 2026.

An SD print exhibited an unresponsive selection cursor and returned to the main menu on attempted cancellation while printing continued. The printer was powered off. Stale completion state was suspected, but the exact cause was not established.

Add `DWIN_ResetPrintCompletionState()` to clear `print_finish`, `done_confirm_flag`, and `dwin_abort_flag` before a new SD print or a new host job (M75). Do not reset these flags during ordinary host resume or screen redraws.

Modified files: `Marlin/src/lcd/dwin/e3v2/dwin.cpp`, `Marlin/src/lcd/dwin/e3v2/dwin.h`, `Marlin/src/gcode/stats/M75-M78.cpp`.

RAM: 23,400 bytes (35.7%); Flash: 230,652 bytes (44.0%).

Physically tested binary: `V1.0.6_Heater_Shutdown_Host_Actions_Completion_Reset.bin`

SHA-256: `8d205387fdbceee36112f42f7567c0e4d75a94f2bf7923f0660d60331eda5ba2`

Build timestamp reported by M115: December 24, 2026 12:16:58.

The compiled binary, backup and SD copy were verified by SHA-256. M115 confirmed host actions, prompt support, build percentage, print job and thermal protection capabilities remained enabled.

Six successive print jobs without power cycling:

| Job | Method | Result |
|---|---|---|
| 1 | SD | Responsive knob; cancellation passed |
| 2 | SD | Responsive knob; normal completion |
| 3 | SD | Responsive knob; cancellation passed |
| 4 | OctoPrint | Physical pause, resume and stop passed; Z lift and heater/fan/motor shutdown confirmed |
| 5 | SD | Responsive knob; cancellation passed |
| 6 | OctoPrint | Normal completion |

Automatic bed leveling was then performed and both heaters were confirmed off after completion. The original failure did not recur in these tests. A transient 100% indication was observed at SD startup after normal completion; progress corrected itself after purge lines. The cause of that cosmetic issue is not confirmed.

A final source formatting cleanup removed unrelated whitespace changes and corrected indentation. Git reported no non-whitespace differences between the reconstructed DWIN file and its backup. The final clean build succeeded with identical RAM and Flash usage. This rebuild was not flashed or physically tested; the recorded hash above identifies the physically tested binary, not the later rebuild.

## OctoPrint Configuration

Tested with OctoPrint 2.0.3. The following scripts are intended for this custom firmware and the Ender 3 V3 SE (220 x 220 x 250 mm profile). Do not use the extended G60/G61 P commands with unmodified firmware. Review existing scripts before replacing them. Enable **Log position on pause** and **Log position on cancel** under Settings > Serial Connection > Behaviour.

### G-code Scripts

Navigate to Settings > GCODE Scripts.

#### Before print job starts

```jinja2
; Send filename to printer display
M117 FILENAME:{{ event.name | default('') | replace(';', '_') | replace('*', '_') | replace('\r', '_') | replace('\n', '_') | truncate(100, true, '') }}
; Start print timer and activate printing screen
M75
```

#### After print job completes

```gcode
M77
```

The slicer end G-code remains responsible for normal completion heater, fan and motor shutdown.

#### After print job is paused

```jinja2
; Finish queued movements
M400
; Pause print timer
M76
; Save position, positioning modes and feedrate
G60 S0 P
{% if pause_position.z is defined and pause_position.z is not none %}
  {% set lift = [10, 250 - pause_position.z]|min %}
  {% if lift >= 5 %}
; Retract 2.5 mm of filament
M83
G1 E-2.5 F1800
; Raise gantry
G91
G1 Z{{ lift }} F300
; Park nozzle to the left and bed forward
G90
G1 X5 Y215 F3000
  {% endif %}
{% endif %}
; Wait for parking movements to complete
M400
```

#### Before print job is resumed

```jinja2
; Wait for any pending movements
M400
; Restore original printing temperatures
{% if pause_temperature['b'].target is defined and pause_temperature['b'].target is not none %}
M140 S{{ pause_temperature['b'].target }}
{% endif %}
{% if pause_temperature[0].target is defined and pause_temperature[0].target is not none %}
  {% if pause_temperature[0].target >= 180 %}
M109 S{{ pause_temperature[0].target }}
  {% endif %}
{% endif %}
; Return to saved printing position
{% if pause_position.z is defined and pause_position.z is not none %}
  {% set lift = [10, 250 - pause_position.z]|min %}
  {% if lift >= 5 %}
; Return X and Y while nozzle is raised
G61 S0 X0 Y0 F3000
M400
; Lower nozzle to original printing height
G61 S0 Z0 F300
M400
; Unretract 2.5 mm of filament
M83
G1 E2.5 F1800
M400
  {% endif %}
{% endif %}
; Restore extrusion position, positioning modes and feedrate
G61 S0 E P
; Resume print timer and update display
M75
```

#### After print job is cancelled

```jinja2
; Wait for queued movements to finish
M400
; Raise gantry by up to 10 mm
{% if cancel_position.z is defined and cancel_position.z is not none %}
  {% set lift = [10, 250 - cancel_position.z]|min %}
  {% if lift > 0 %}
G91
G1 Z{{ lift }} F600
G90
M400
  {% endif %}
{% endif %}
; Disable all heaters
{% snippet 'disable_hotends' %}
{% snippet 'disable_bed' %}
; Disable part cooling fan
M106 S0
; Disable motors
M84
; Stop print timer and return display to main menu
M77
```

These scripts were tested under supervised normal printing conditions. They are not fail-safe: missing position data can prevent parking or cancellation lift; missing or low saved nozzle temperature can skip M109 without preventing resume. The bed target is restored without waiting for bed temperature. Long pauses, near-limit movements and recovery after interrupted scripts have not been comprehensively validated. Do not resume if the saved position or temperature is invalid, the axes have moved unexpectedly, or parking failed. Do not leave a heated paused printer unattended.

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

### Cancel Objects Plugin (Optional)

OctoPrint Cancel Objects was tested on a three-cube print with Cura Combing Mode Off, Relative Extrusion enabled, and `;MESH:ENDGCODE` as the first line of the slicer end G-code. One object was cancelled and the other two completed. Firmware M486 is not required for this workflow. A dedicated Cura profile is planned; these slicer settings are not requirements for ordinary pause/resume.

## Current Development Baseline

**Date:** December 24, 2026

**Firmware:** V1.0.6 Custom

**Latest physically tested binary:** `V1.0.6_Heater_Shutdown_Host_Actions_Completion_Reset.bin`

**SHA-256:** `8d205387fdbceee36112f42f7567c0e4d75a94f2bf7923f0660d60331eda5ba2`

### Implemented Features

- Automatic heater shutdown after locally initiated automatic bed leveling.
- Host action commands and prompt support.
- Host print screen, progress, elapsed time, remaining time and filename.
- Physical host pause, resume and stop with OctoPrint scripts.
- Saved position, positioning modes, extrusion coordinate and feedrate.
- Host retraction, parking, position restoration and cancellation lift.
- New-print completion flag reset.
- Initial standalone SD printing and bidirectional SD/host transition validation.

### Known Limitations and Outstanding Tasks

- Continue long-term reliability testing; the original intermittent display/cancellation failure has not been conclusively diagnosed.
- Investigate transient SD startup progress if necessary.
- Monitor intermittent OctoPrint cancellation position capture and validate unusual pause/resume conditions.
- Printer-side filament runout is not supported or validated in this custom configuration. SD tests were performed with the sensor bypassed. The planned runout solution uses Raspberry Pi GPIO and OctoPrint rather than the printer mainboard.
- Prepare a dedicated Cura profile and validate the Raspberry Pi runout implementation.
- Prepare the next GitHub release, identifying the physically tested binary and configuration requirements.

### Safety and Compatibility Notes

- Physical host controls require the custom firmware and correctly configured OctoPrint scripts above.
- SD compatibility has passed initial tests, not exhaustive validation. Cloud printing and power-loss recovery have not been comprehensively tested.
- Thermal protection remains enabled. Initial functional testing does not establish reliability in all operating conditions.
- Supervise testing and be prepared to stop the printer if motion or heating continues unexpectedly.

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
