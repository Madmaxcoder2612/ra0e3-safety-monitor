/* Board layer: GPIO only, no other peripheral. */
#include "hal_board.h"

#define HAL_ACTUATOR_PIN BSP_IO_PORT_00_PIN_10
#define HAL_FAULT_PIN    BSP_IO_PORT_00_PIN_11
#define HAL_BUTTON_PIN   BSP_IO_PORT_02_PIN_00

#define HAL_LED_OFF_LEVEL \
    ((HAL_LED_ON_LEVEL == BSP_IO_LEVEL_HIGH) ? BSP_IO_LEVEL_LOW : BSP_IO_LEVEL_HIGH)

/* Button level at boot. The button polarity is not known, so "pressed" means
 * "level differs from this". If the button is held while hal_init() runs, the
 * baseline is the pressed level and the logic is inverted. */
static uint32_t s_button_idle;

static void pin_write(bsp_io_port_pin_t pin, bsp_io_level_t level)
{
    R_BSP_PinAccessEnable();
    R_BSP_PinWrite(pin, level);
    R_BSP_PinAccessDisable();
}

static uint32_t pin_read(bsp_io_port_pin_t pin)
{
    uint32_t level;

    R_BSP_PinAccessEnable();
    level = R_BSP_PinRead(pin);
    R_BSP_PinAccessDisable();
    return level;
}

void hal_init(void)
{
    s_button_idle = pin_read(HAL_BUTTON_PIN);
    pin_write(HAL_ACTUATOR_PIN, HAL_LED_OFF_LEVEL);
    pin_write(HAL_FAULT_PIN, HAL_LED_OFF_LEVEL);
}

void hal_actuator_set(int on)
{
    pin_write(HAL_ACTUATOR_PIN, (0 != on) ? HAL_LED_ON_LEVEL : HAL_LED_OFF_LEVEL);
}

void hal_fault_led_set(int on)
{
    pin_write(HAL_FAULT_PIN, (0 != on) ? HAL_LED_ON_LEVEL : HAL_LED_OFF_LEVEL);
}

/* Simple debounce: two reads about 1 ms apart must both differ from idle. */
int hal_button_pressed(void)
{
    if (pin_read(HAL_BUTTON_PIN) == s_button_idle)
    {
        return 0;
    }
    R_BSP_SoftwareDelay(1U, BSP_DELAY_UNITS_MILLISECONDS);
    if (pin_read(HAL_BUTTON_PIN) == s_button_idle)
    {
        return 0;
    }
    return 1;
}
