#include "BSP_ADC.h"

#include "cy_dma.h"
#include "cy_syslib.h"
#include "cy_tcpwm.h"
#include "cy_tcpwm_pwm.h"
#include "cycfg_dmas.h"
#include "cycfg_peripherals.h"

void Bsp_Adc_Init(void)
{
    pass_0_start();

    if (CY_DMA_SUCCESS != Cy_DMA_Descriptor_Init(&DMA_ADC_0_Descriptor_0,
                                                 &DMA_ADC_0_Descriptor_0_config))
    {
        CY_ASSERT(0);
    }

    if (CY_DMA_SUCCESS != Cy_DMA_Channel_Init(DMA_ADC_0_HW,
                                              DMA_ADC_0_CHANNEL,
                                              &DMA_ADC_0_channelConfig))
    {
        CY_ASSERT(0);
    }

    Cy_DMA_Channel_ClearInterrupt(DMA_ADC_0_HW, DMA_ADC_0_CHANNEL);
    Cy_DMA_Channel_Enable(DMA_ADC_0_HW, DMA_ADC_0_CHANNEL);

    if (CY_DMA_SUCCESS != Cy_DMA_Descriptor_Init(&DMA_ADC_1_Descriptor_0,
                                                 &DMA_ADC_1_Descriptor_0_config))
    {
        CY_ASSERT(0);
    }

    if (CY_DMA_SUCCESS != Cy_DMA_Channel_Init(DMA_ADC_1_HW,
                                              DMA_ADC_1_CHANNEL,
                                              &DMA_ADC_1_channelConfig))
    {
        CY_ASSERT(0);
    }

    Cy_DMA_Channel_ClearInterrupt(DMA_ADC_1_HW, DMA_ADC_1_CHANNEL);
    Cy_DMA_Channel_Enable(DMA_ADC_1_HW, DMA_ADC_1_CHANNEL);

    if (CY_TCPWM_SUCCESS != Cy_TCPWM_PWM_Init(ADC0_ISR0_HW,
                                              ADC0_ISR0_NUM,
                                              &ADC0_ISR0_config))
    {
        CY_ASSERT(0);
    }

    Cy_TCPWM_PWM_Enable(ADC0_ISR0_HW, ADC0_ISR0_NUM);

    if (CY_TCPWM_SUCCESS != Cy_TCPWM_PWM_Init(ADC1_ISR0_HW,
                                              ADC1_ISR0_NUM,
                                              &ADC1_ISR0_config))
    {
        CY_ASSERT(0);
    }

    Cy_TCPWM_PWM_Enable(ADC1_ISR0_HW, ADC1_ISR0_NUM);

}

void Bsp_Adc_Stop(void)
{
    Cy_DMA_Channel_Disable(DMA_ADC_0_HW, DMA_ADC_0_CHANNEL);
    Cy_DMA_Channel_Disable(DMA_ADC_1_HW, DMA_ADC_1_CHANNEL);

    Cy_TCPWM_TriggerStopOrKill_Single(ADC0_ISR0_HW, ADC0_ISR0_NUM);
    Cy_TCPWM_TriggerStopOrKill_Single(ADC1_ISR0_HW, ADC1_ISR0_NUM);
}
