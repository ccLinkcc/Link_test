#ifndef USER_BSP_BSP_GPIO_H
#define USER_BSP_BSP_GPIO_H

#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif

void Bsp_Gpio_Init(void);

void Bsp_Gpio_SetHallState(uint8_t hall_u_on, uint8_t hall_v_on, uint8_t hall_w_on);
void Bsp_Gpio_ToggleHallState(void);
void Bsp_LED_Set(uint8_t state);
void Bsp_LED_Toggle(void);
#ifdef __cplusplus
}
#endif

#endif /* USER_BSP_BSP_GPIO_H */
