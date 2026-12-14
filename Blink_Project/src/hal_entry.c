/*
* Copyright (c) 2020 - 2026 Renesas Electronics Corporation and/or its affiliates
*
* SPDX-License-Identifier: BSD-3-Clause
*/

/* Demo application: the actuator LED (LED1) blinks while a protected counter
 * stays consistent. If the counter is found corrupt, the safety core switches
 * the actuator off and the fault code is blinked on LED2.
 *
 * Limits:
 *  - There is no watchdog yet, so a hang or a stuck loop is NOT covered.
 *  - Timing is approximate (software delay), not a measured period.
 *  - LED polarity and button level are unconfirmed, see hal/hal_board.h. */

#include "hal_data.h"
#include "hal/hal_board.h"
#include "sm_core.h"
#include "sm_protected.h"

/* TEST ONLY: lets the button flip one bit of the counter to show the fault
 * path. Remove this line for any real use. */
#define SM_FAULT_INJECTION_DEMO

#define WAIT_SLICE_MS   10U
#define ACTUATOR_MS     500U
#define BLINK_ON_MS     150U
#define BLINK_OFF_MS    150U
#define BLINK_PAUSE_MS  1000U

static sm_protected_u32 s_counter;

static void delay_ms(uint32_t ms)
{
    R_BSP_SoftwareDelay(ms, BSP_DELAY_UNITS_MILLISECONDS);
}

/* Wait in 10 ms slices and watch the button. Returns 1 if it was pressed. */
static int wait_ms_polling(uint32_t ms)
{
    int pressed = 0;

    for (uint32_t t = 0U; t < ms; t += WAIT_SLICE_MS)
    {
        delay_ms(WAIT_SLICE_MS);
        if (0 != hal_button_pressed())
        {
            pressed = 1;
        }
    }
    return pressed;
}

/* Show the fault code as that many short blinks on LED2, then a pause,
 * forever. The actuator is already off through the core. */
static void fault_blink_forever(sm_fault code)
{
    hal_actuator_set(0);
    while (1)
    {
        for (uint32_t i = 0U; i < (uint32_t) code; i++)
        {
            hal_fault_led_set(1);
            delay_ms(BLINK_ON_MS);
            hal_fault_led_set(0);
            delay_ms(BLINK_OFF_MS);
        }
        delay_ms(BLINK_PAUSE_MS);
    }
}

void hal_entry (void)
{
#if BSP_TZ_SECURE_BUILD

    /* Enter non-secure code */
    R_BSP_NonSecureEnter();
#endif

    int actuator_on = 0;

    hal_init();
    sm_init();
    sm_protected_write(&s_counter, 0U);
    (void) sm_request_run();

    while (1)
    {
        uint32_t count = 0U;

        if (SM_PROTECTED_CORRUPT == sm_protected_read(&s_counter, &count))
        {
            sm_report_fault(SM_FAULT_DATA_CORRUPT);
            fault_blink_forever(sm_get_fault());
        }

        if (SM_STATE_RUN == sm_get_state())
        {
            actuator_on = (0 == actuator_on) ? 1 : 0;
            sm_port_actuator_set(actuator_on);
            sm_protected_write(&s_counter, count + 1U);

            if (0 != wait_ms_polling(ACTUATOR_MS))
            {
#ifdef SM_FAULT_INJECTION_DEMO
                /* Flip one bit in one copy through a volatile pointer. */
                ((volatile sm_protected_u32 *) &s_counter)->value ^= 1U;
#endif
            }
        }
        else
        {
            fault_blink_forever(sm_get_fault());
        }
    }
}
