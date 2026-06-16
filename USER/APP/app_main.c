#include <stdint.h>

#include "app_main.h"
#include "cy_syslib.h"
#include "cy_sysint.h"
#include "cy_dma.h"
#include "cy_tcpwm.h"
#include "cycfg_dmas.h"
#include "cycfg_peripherals.h"

volatile uint32_t app_dma_adc0_isr_count;
volatile uint32_t app_dma_adc1_isr_count;
volatile uint32_t app_sync_isr_count;

static void App_DmaAdc0_Isr(void);
static void App_DmaAdc1_Isr(void);
static void App_Sync_Isr(void);

void App_Main_InitInterrupts(void)
{
    /* DMA_ADC_0 uses DW0 channel 0 interrupt. */
    cy_stc_sysint_t dma_adc0_cfg =
    {
        .intrSrc = DMA_ADC_0_IRQ,
        .intrPriority = 0UL,
    };

    /* DMA_ADC_1 uses DW0 channel 1 interrupt. */
    cy_stc_sysint_t dma_adc1_cfg =
    {
        .intrSrc = DMA_ADC_1_IRQ,
        .intrPriority = 0UL,
    };

    /* SYNC_ISR1 uses TCPWM0 counter 0 interrupt. */
    cy_stc_sysint_t sync_isr1_cfg =
    {
        .intrSrc = tcpwm_0_interrupts_0_IRQn,
        .intrPriority = 2UL,
    };

    /* Clear pending DMA flags before enabling each DMA interrupt source. */
    Cy_DMA_Channel_ClearInterrupt(DMA_ADC_0_HW, DMA_ADC_0_CHANNEL);
    Cy_DMA_Channel_SetInterruptMask(DMA_ADC_0_HW, DMA_ADC_0_CHANNEL, CY_DMA_INTR_MASK);

    Cy_DMA_Channel_ClearInterrupt(DMA_ADC_1_HW, DMA_ADC_1_CHANNEL);
    Cy_DMA_Channel_SetInterruptMask(DMA_ADC_1_HW, DMA_ADC_1_CHANNEL, CY_DMA_INTR_MASK);

    /* Clear pending TC flag before enabling the TCPWM interrupt source. */
    Cy_TCPWM_ClearInterrupt(SYNC_ISR1_HW, SYNC_ISR1_NUM, CY_TCPWM_INT_ON_TC);
    Cy_TCPWM_SetInterruptMask(SYNC_ISR1_HW, SYNC_ISR1_NUM, CY_TCPWM_INT_ON_TC);

    /* Connect DMA interrupts to the application ISRs. */
    if (CY_SYSINT_SUCCESS != Cy_SysInt_Init(&dma_adc0_cfg, App_DmaAdc0_Isr))
    {
        CY_ASSERT(0);
    }

    if (CY_SYSINT_SUCCESS != Cy_SysInt_Init(&dma_adc1_cfg, App_DmaAdc1_Isr))
    {
        CY_ASSERT(0);
    }

    /* Connect the TCPWM interrupt to the application ISR. */
    if (CY_SYSINT_SUCCESS != Cy_SysInt_Init(&sync_isr1_cfg, App_Sync_Isr))
    {
        CY_ASSERT(0);
    }

    /* Enable the interrupts in NVIC. */
    NVIC_ClearPendingIRQ(dma_adc0_cfg.intrSrc);
    NVIC_EnableIRQ(dma_adc0_cfg.intrSrc);

    NVIC_ClearPendingIRQ(dma_adc1_cfg.intrSrc);
    NVIC_EnableIRQ(dma_adc1_cfg.intrSrc);

    NVIC_ClearPendingIRQ(sync_isr1_cfg.intrSrc);
    NVIC_EnableIRQ(sync_isr1_cfg.intrSrc);
}

static void App_DmaAdc0_Isr(void)
{
    Cy_DMA_Channel_ClearInterrupt(DMA_ADC_0_HW, DMA_ADC_0_CHANNEL);
    app_dma_adc0_isr_count++;
}

static void App_DmaAdc1_Isr(void)
{
    Cy_DMA_Channel_ClearInterrupt(DMA_ADC_1_HW, DMA_ADC_1_CHANNEL);
    app_dma_adc1_isr_count++;
}

static void App_Sync_Isr(void)
{
    uint32_t intr_status = Cy_TCPWM_GetInterruptStatus(SYNC_ISR1_HW, SYNC_ISR1_NUM);

    if (0UL != (intr_status & CY_TCPWM_INT_ON_TC))
    {
        Cy_TCPWM_ClearInterrupt(SYNC_ISR1_HW, SYNC_ISR1_NUM, CY_TCPWM_INT_ON_TC);
        app_sync_isr_count++;
    }
}
