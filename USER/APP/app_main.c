#include <stdint.h>

#include "cy_tcpwm.h"
#include "cycfg_peripherals.h"

volatile uint32_t app_sync_isr_count;

void App_Sync_Isr(void)
{
    uint32_t intr_status = Cy_TCPWM_GetInterruptStatus(SYNC_ISR1_HW, SYNC_ISR1_NUM);

    if (0UL != (intr_status & CY_TCPWM_INT_ON_TC))
    {
        Cy_TCPWM_ClearInterrupt(SYNC_ISR1_HW, SYNC_ISR1_NUM, CY_TCPWM_INT_ON_TC);
        app_sync_isr_count++;
    }
}
