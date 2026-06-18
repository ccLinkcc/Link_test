#include <stdint.h>

#include "app_main.h"
#include "cy_syslib.h"
#include "cy_sysint.h"
#include "cy_dma.h"
#include "cy_tcpwm.h"
#include "cycfg_dmas.h"
#include "cycfg_peripherals.h"
#include "BSP_GPIO.h"
#include "BSP_PWM.h"
#include "BSP_SYNC.h"
#include "BSP_ADC.h"

volatile uint32_t app_dma_adc0_isr_count;
volatile uint32_t app_dma_adc1_isr_count;
volatile uint32_t app_sync_isr_count;

static void MCU_DmaAdc0_Isr(void);
static void MCU_DmaAdc1_Isr(void);
static void MCU_Sync_Isr(void);

void MCU_InitInterrupts(void)
{
    cy_stc_sysint_t dma_adc0_cfg =
    {
        .intrSrc = DMA_ADC_0_IRQ,
        .intrPriority = 0UL,
    };
    cy_stc_sysint_t dma_adc1_cfg =
    {
        .intrSrc = DMA_ADC_1_IRQ,
        .intrPriority = 0UL,
    };
    cy_stc_sysint_t sync_isr1_cfg =
    {
        .intrSrc = SYNC_ISR1_IRQ,
        .intrPriority = 2UL,
    };

    Cy_DMA_Channel_ClearInterrupt(DMA_ADC_0_HW, DMA_ADC_0_CHANNEL);
    Cy_DMA_Channel_SetInterruptMask(DMA_ADC_0_HW, DMA_ADC_0_CHANNEL, CY_DMA_INTR_MASK);

    if (CY_SYSINT_SUCCESS != Cy_SysInt_Init(&dma_adc0_cfg, MCU_DmaAdc0_Isr))
    {
        CY_ASSERT(0);
    }

    NVIC_ClearPendingIRQ(dma_adc0_cfg.intrSrc);
    NVIC_EnableIRQ(dma_adc0_cfg.intrSrc);

    Cy_DMA_Channel_ClearInterrupt(DMA_ADC_1_HW, DMA_ADC_1_CHANNEL);
    Cy_DMA_Channel_SetInterruptMask(DMA_ADC_1_HW, DMA_ADC_1_CHANNEL, CY_DMA_INTR_MASK);

    if (CY_SYSINT_SUCCESS != Cy_SysInt_Init(&dma_adc1_cfg, MCU_DmaAdc1_Isr))
    {
        CY_ASSERT(0);
    }

    NVIC_ClearPendingIRQ(dma_adc1_cfg.intrSrc);
    NVIC_EnableIRQ(dma_adc1_cfg.intrSrc);

    Cy_TCPWM_SetInterruptMask(SYNC_ISR1_HW, SYNC_ISR1_NUM, 0UL);
    Cy_TCPWM_ClearInterrupt(SYNC_ISR1_HW,
                            SYNC_ISR1_NUM,
                            CY_TCPWM_INT_ON_TC |
                            CY_TCPWM_INT_ON_CC0 |
                            CY_TCPWM_INT_ON_CC1);

    if (CY_SYSINT_SUCCESS != Cy_SysInt_Init(&sync_isr1_cfg, MCU_Sync_Isr))
    {
        CY_ASSERT(0);
    }

    NVIC_ClearPendingIRQ(sync_isr1_cfg.intrSrc);
    NVIC_EnableIRQ(sync_isr1_cfg.intrSrc);
}

static void MCU_DmaAdc0_Isr(void)
{
    Cy_DMA_Channel_ClearInterrupt(DMA_ADC_0_HW, DMA_ADC_0_CHANNEL);
    app_dma_adc0_isr_count++;
    // Bsp_LED_Toggle();
    Bsp_LED_Set(1);
}

static void MCU_DmaAdc1_Isr(void)
{
    Cy_DMA_Channel_ClearInterrupt(DMA_ADC_1_HW, DMA_ADC_1_CHANNEL);
    app_dma_adc1_isr_count++;
    // Bsp_LED_Toggle();
    Bsp_LED_Set(0);
}

uint32_t debug_adc0 = 1000;
uint32_t debug_adc1 = 2000;
uint16_t debug_pwm[6] = {0};
static void MCU_Sync_Isr(void)
{
    uint32_t intr_status = Cy_TCPWM_GetInterruptStatusMasked(SYNC_ISR1_HW, SYNC_ISR1_NUM);

    if (0UL != intr_status)
    {
        Cy_TCPWM_ClearInterrupt(SYNC_ISR1_HW, SYNC_ISR1_NUM, intr_status);
        app_sync_isr_count++;

        Bsp_Adc_SetSamplePoint(debug_adc0, debug_adc1);
        Bsp_Pwm_SetUVWCompare(debug_pwm[0], debug_pwm[1], debug_pwm[2], debug_pwm[3], debug_pwm[4], debug_pwm[5]);
    }
}
