#include "button.h"

// Simple stub: map 3 buttons to pins if available; otherwise always return 0
// Update these mappings to your actual button GPIOs if connected

static GPIO_TypeDef* BUTTON_PORTS[3] = {GPIOA, GPIOA, GPIOA};
static uint16_t      BUTTON_PINS[3]  = {GPIO_PIN_0, GPIO_PIN_1, GPIO_PIN_2};

int getButton(int index)
{
    if (index < 0 || index >= 3) return 0;
    GPIO_PinState s = HAL_GPIO_ReadPin(BUTTON_PORTS[index], BUTTON_PINS[index]);
    // Assuming active-low buttons with pull-up; adjust if needed
    return (s == GPIO_PIN_RESET) ? 1 : 0;
}


