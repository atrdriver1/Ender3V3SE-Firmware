/**
 * Marlin 3D Printer Firmware
 * Copyright (c) 2020 MarlinFirmware [https://github.com/MarlinFirmware/Marlin]
 *
 * Based on Sprinter and grbl.
 * Copyright (c) 2011 Camiel Gubbels / Erik van der Zalm
 *
 * This program is free software: you can redistribute it and/or modify
 * it under the terms of the GNU General Public License as published by
 * the Free Software Foundation, either version 3 of the License, or
 * (at your option) any later version.
 *
 * This program is distributed in the hope that it will be useful,
 * but WITHOUT ANY WARRANTY; without even the implied warranty of
 * MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
 * GNU General Public License for more details.
 *
 * You should have received a copy of the GNU General Public License
 * along with this program.  If not, see <https://www.gnu.org/licenses/>.
 *
 */

#include "../gcode.h"
#include "../../module/printcounter.h"
#include "../../lcd/marlinui.h"

#include "../../MarlinCore.h" // for startOrResumeJob

#if ENABLED(DWIN_CREALITY_LCD)
  #include "../../lcd/dwin/e3v2/dwin.h"
  #include "../../sd/cardreader.h"
#endif

/**
 * M75: Start print timer
 */
void GcodeSuite::M75() {
  const bool new_job = !print_job_timer.isRunning() &&
                       !print_job_timer.isPaused();

  startOrResumeJob();

  #if ENABLED(DWIN_CREALITY_LCD)
    if (!card.isFileOpen()) {
      if (new_job) {
        DWIN_ResetPrintCompletionState();

        #if ENABLED(LCD_SET_PROGRESS_MANUALLY)
          ui.set_progress(0);
        #endif

        #if ENABLED(USE_M73_REMAINING_TIME)
          ui.reset_remaining_time();
        #endif
      }

      Goto_PrintProcess();
    }
  #endif
}

/**
 * M76: Pause print timer
 */
void GcodeSuite::M76() {
  print_job_timer.pause();

  #if ENABLED(DWIN_CREALITY_LCD)
    if (!card.isFileOpen() && !HMI_flag.cloud_printing_flag &&
        print_job_timer.isPaused())
      Goto_PrintProcess();
  #endif
}

/**
 * M77: Stop print timer
 */
void GcodeSuite::M77() {
  print_job_timer.stop();
  #if ENABLED(DWIN_CREALITY_LCD)
    if (!card.isFileOpen()) {
      DWIN_ClearHostFilename();
      Goto_MainMenu();
    }
  #endif
}

#if ENABLED(PRINTCOUNTER)

/**
 * M78: Show print statistics
 */
void GcodeSuite::M78() {
  if (parser.intval('S') == 78) {  // "M78 S78" will reset the statistics
    print_job_timer.initStats();
    ui.reset_status();
    return;
  }

  #if HAS_SERVICE_INTERVALS
    if (parser.seenval('R')) {
      print_job_timer.resetServiceInterval(parser.value_int());
      ui.reset_status();
      return;
    }
  #endif

  print_job_timer.showStats();
}

#endif // PRINTCOUNTER
