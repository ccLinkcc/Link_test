#include "BSP_GPIO.h"

#include "cy_gpio.h"
#include "cycfg_pins.h"

void Bsp_Gpio_Init(void)
{
    Cy_GPIO_Pin_Init(Hall_U_PORT, Hall_U_PIN, &Hall_U_config);
    Cy_GPIO_Pin_Init(Hall_V_PORT, Hall_V_PIN, &Hall_V_config);
    Cy_GPIO_Pin_Init(Hall_W_PORT, Hall_W_PIN, &Hall_W_config);
    Cy_GPIO_Pin_Init(LED_PORT, LED_PIN, &LED_config);
}

void Bsp_Gpio_SetHallState(uint8_t hall_u_on, uint8_t hall_v_on, uint8_t hall_w_on)
{
    Cy_GPIO_Write(Hall_U_PORT, Hall_U_PIN, (hall_u_on ? 0U : 1U));
    Cy_GPIO_Write(Hall_V_PORT, Hall_V_PIN, (hall_v_on ? 0U : 1U));
    Cy_GPIO_Write(Hall_W_PORT, Hall_W_PIN, (hall_w_on ? 0U : 1U));
}

void Bsp_Gpio_ToggleHallState(void)
{
    Cy_GPIO_Inv(Hall_U_PORT, Hall_U_PIN);
    Cy_GPIO_Inv(Hall_V_PORT, Hall_V_PIN);
    Cy_GPIO_Inv(Hall_W_PORT, Hall_W_PIN);
}

void Bsp_LED_Set(uint8_t state)
{
    Cy_GPIO_Write(LED_PORT, LED_PIN, state);
}
void Bsp_LED_Toggle(void)
{
     Cy_GPIO_Inv(LED_PORT, LED_PIN);
}