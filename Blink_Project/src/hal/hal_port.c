/* Connects the safety core to the board: the core's actuator port function
 * drives LED1. */
#include "sm_core.h"
#include "hal_board.h"

void sm_port_actuator_set(int on)
{
    hal_actuator_set(on);
}
