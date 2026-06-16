#include "BSP_GPIO.h"

#include "cy_gpio.h"
#include "cycfg_pins.h"

void Bsp_Gpio_Init(void)
{
    Cy_GPIO_Pin_Init(Triglogic1_PORT, Triglogic1_PIN, &Triglogic1_config);
    Cy_GPIO_Pin_Init(Triglogic2_PORT, Triglogic2_PIN, &Triglogic2_config);
}

void Bsp_Gpio_Triglogic1High(void)
{
    Cy_GPIO_Write(Triglogic1_PORT, Triglogic1_PIN, 1UL);
}

void Bsp_Gpio_Triglogic1Low(void)
{
    Cy_GPIO_Write(Triglogic1_PORT, Triglogic1_PIN, 0UL);
}

void Bsp_Gpio_Triglogic1Toggle(void)
{
    Cy_GPIO_Inv(Triglogic1_PORT, Triglogic1_PIN);
}

void Bsp_Gpio_Triglogic2High(void)
{
    Cy_GPIO_Write(Triglogic2_PORT, Triglogic2_PIN, 1UL);
}

void Bsp_Gpio_Triglogic2Low(void)
{
    Cy_GPIO_Write(Triglogic2_PORT, Triglogic2_PIN, 0UL);
}

void Bsp_Gpio_Triglogic2Toggle(void)
{
    Cy_GPIO_Inv(Triglogic2_PORT, Triglogic2_PIN);
}
