#include "BSP_SYNC.h"

#include "cy_syslib.h"
#include "cy_tcpwm.h"
#include "cy_tcpwm_pwm.h"
#include "cycfg_peripherals.h"

void Bsp_Sync_Init(void)
{
    if (CY_TCPWM_SUCCESS != Cy_TCPWM_PWM_Init(SYNC_ISR1_HW,
                                              SYNC_ISR1_NUM,
                                              &SYNC_ISR1_config))
    {
        CY_ASSERT(0);
    }

    Cy_TCPWM_PWM_Enable(SYNC_ISR1_HW, SYNC_ISR1_NUM);

    Cy_TCPWM_ClearInterrupt(SYNC_ISR1_HW,
                            SYNC_ISR1_NUM,
                            CY_TCPWM_INT_ON_TC |
                            CY_TCPWM_INT_ON_CC0 |
                            CY_TCPWM_INT_ON_CC1);

    Bsp_Sync_EnableTimerReload();
}

void Bsp_Sync_Start(void)
{
    Cy_TCPWM_PWM_SetCounter(SYNC_ISR1_HW, SYNC_ISR1_NUM, 0UL);
    Cy_TCPWM_TriggerStart_Single(SYNC_ISR1_HW, SYNC_ISR1_NUM);
}

void Bsp_Sync_EnableTimerReload(void)
{
    TCPWM_GRP_CNT_TR_OUT_SEL(SYNC_ISR1_HW,
                             TCPWM_GRP_CNT_GET_GRP(SYNC_ISR1_NUM),
                             SYNC_ISR1_NUM) =
        (_VAL2FLD(TCPWM_GRP_CNT_V2_TR_OUT_SEL_OUT0,
                  CY_TCPWM_CNT_TRIGGER_ON_DISABLED) |
         _VAL2FLD(TCPWM_GRP_CNT_V2_TR_OUT_SEL_OUT1,
                  CY_TCPWM_CNT_TRIGGER_ON_OVERFLOW));
}

void Bsp_Sync_DisableTimerReload(void)
{
    TCPWM_GRP_CNT_TR_OUT_SEL(SYNC_ISR1_HW,
                             TCPWM_GRP_CNT_GET_GRP(SYNC_ISR1_NUM),
                             SYNC_ISR1_NUM) =
        (_VAL2FLD(TCPWM_GRP_CNT_V2_TR_OUT_SEL_OUT0,
                  CY_TCPWM_CNT_TRIGGER_ON_DISABLED) |
         _VAL2FLD(TCPWM_GRP_CNT_V2_TR_OUT_SEL_OUT1,
                  CY_TCPWM_CNT_TRIGGER_ON_DISABLED));
}

void Bsp_Sync_Stop(void)
{
    Cy_TCPWM_TriggerStopOrKill_Single(SYNC_ISR1_HW, SYNC_ISR1_NUM);
}
