/* Shim: the safety sources include their headers by bare name and the e2
 * build has no include path for safety/include. We may not edit .cproject,
 * so this file forwards to the real header. */
#include "../../safety/include/sm_protected.h"
