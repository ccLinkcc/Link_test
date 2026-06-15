#ifndef USER_BSP_BSP_PWM_H
#define USER_BSP_BSP_PWM_H

#include <stdint.h>

#include "cycfg_peripherals.h"

#ifdef __cplusplus
extern "C" {
#endif

#define BSP_PWM_PERIOD          (6000UL)

#define BSP_PWM_PHASE_U         (TCPWM_U_PHASE_NUM)
#define BSP_PWM_PHASE_V         (TCPWM_V_PHASE_NUM)
#define BSP_PWM_PHASE_W         (TCPWM_W_PHASE_NUM)

#define BSP_PWM_OUTPUT_HIGH     (0U)
#define BSP_PWM_OUTPUT_LOW      (1U)

void Bsp_Pwm_Init(void);

void Bsp_Pwm_SetUCompare(uint32_t u_cc0_val, uint32_t u_cc1_val);
void Bsp_Pwm_SetVCompare(uint32_t v_cc0_val, uint32_t v_cc1_val);
void Bsp_Pwm_SetWCompare(uint32_t w_cc0_val, uint32_t w_cc1_val);
void Bsp_Pwm_SetUVWCompare(uint32_t u_cc0_val, uint32_t u_cc1_val,
                           uint32_t v_cc0_val, uint32_t v_cc1_val,
                           uint32_t w_cc0_val, uint32_t w_cc1_val);

void Bsp_Pwm_ComparePreloadEnable(void);
void Bsp_Pwm_ComparePreloadDisable(void);

void Bsp_Pwm_OutputDisable(void);
void Bsp_Pwm_OutputEnable(void);

#ifdef __cplusplus
}
#endif

#endif /* USER_BSP_BSP_PWM_H */
