/* Single translation unit for the safety code.
 * The e2 project only compiles files under src/, so the portable sources in
 * safety/src are included here instead of being added to the project.
 * Unused functions (sm_check_image and the CRC) are removed by the linker. */
#include "../../safety/src/sm_crc32.c"
#include "../../safety/src/sm_protected.c"
#include "../../safety/src/sm_core.c"
