#include "BSP_SYNC.h"

#include "cy_syslib.h"
#include "cy_sysint.h"
#include "cy_tcpwm.h"
#include "cy_tcpwm_pwm.h"
#include "cycfg_peripherals.h"

extern void App_Sync_Isr(void);

static const cy_stc_sysint_t sync_isr_config =
{
    .intrSrc = tcpwm_0_interrupts_0_IRQn,
    .intrPriority = 3UL,
};

void Bsp_Sync_Init(void)
{
    if (CY_TCPWM_SUCCESS != Cy_TCPWM_PWM_Init(SYNC_ISR1_HW,
                                              SYNC_ISR1_NUM,
                                              &SYNC_ISR1_config))
    {
        CY_ASSERT(0);
    }

    Cy_TCPWM_PWM_Enable(SYNC_ISR1_HW, SYNC_ISR1_NUM);

    Cy_TCPWM_ClearInterrupt(SYNC_ISR1_HW, SYNC_ISR1_NUM, CY_TCPWM_INT_ON_TC);
    Cy_TCPWM_SetInterruptMask(SYNC_ISR1_HW, SYNC_ISR1_NUM, CY_TCPWM_INT_ON_TC);

    if (CY_SYSINT_SUCCESS != Cy_SysInt_Init(&sync_isr_config, App_Sync_Isr))
    {
        CY_ASSERT(0);
    }

    NVIC_ClearPendingIRQ(sync_isr_config.intrSrc);
    NVIC_EnableIRQ(sync_isr_config.intrSrc);

    // Cy_TCPWM_InputTriggerSetup(SYNC_ISR1_HW,
    //                            SYNC_ISR1_NUM,
    //                            CY_TCPWM_INPUT_TR_START,
    //                            CY_TCPWM_INPUT_RISINGEDGE,
    //                            CY_TCPWM_INPUT_TRIG(0U));

    Cy_TCPWM_TriggerStart_Single(SYNC_ISR1_HW, SYNC_ISR1_NUM);
}

void Bsp_Sync_Stop(void)
{
    Cy_TCPWM_TriggerStopOrKill_Single(SYNC_ISR1_HW, SYNC_ISR1_NUM);
}
