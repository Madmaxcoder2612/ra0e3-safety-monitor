/* Board layer for the FPB-RA0E3: LEDs and button, GPIO only.
 * Only this folder talks to FSP. The safety code in safety/ never does. */
#ifndef HAL_BOARD_H
#define HAL_BOARD_H

#include "hal_data.h"

/* UNCONFIRMED: LED polarity not yet checked on the board; flip here only. */
#define HAL_LED_ON_LEVEL BSP_IO_LEVEL_HIGH

/* Set up the pins: both LEDs off, button idle level sampled once.
 * Do not hold the button while this runs. */
void hal_init(void);

/* LED1 (BSP_IO_PORT_00_PIN_10): the actuator. */
void hal_actuator_set(int on);

/* LED2 (BSP_IO_PORT_00_PIN_11): the fault indicator. */
void hal_fault_led_set(int on);

/* Button S1 (SW, P200, BSP_IO_PORT_02_PIN_00). Returns 1 while pressed. */
int hal_button_pressed(void);

#endif
