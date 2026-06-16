#ifndef USER_BSP_BSP_GPIO_H
#define USER_BSP_BSP_GPIO_H

#ifdef __cplusplus
extern "C" {
#endif

void Bsp_Gpio_Init(void);

void Bsp_Gpio_Triglogic1High(void);
void Bsp_Gpio_Triglogic1Low(void);
void Bsp_Gpio_Triglogic1Toggle(void);

void Bsp_Gpio_Triglogic2High(void);
void Bsp_Gpio_Triglogic2Low(void);
void Bsp_Gpio_Triglogic2Toggle(void);

#ifdef __cplusplus
}
#endif

#endif /* USER_BSP_BSP_GPIO_H */
