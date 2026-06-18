#include "BSP_ADC.h"

#include "cy_dma.h"
#include "cy_hppass.h"
#include "cy_hppass_sar.h"
#include "cy_syslib.h"
#include "cy_tcpwm.h"
#include "cy_tcpwm_pwm.h"
#include "cy_trigmux.h"
#include "cycfg_dmas.h"
#include "cycfg_peripherals.h"
#include "cycfg_routing.h"
#include "BSP_SYNC.h"

#define BSP_TCPWM_SYNC_TR_IN    (11UL)

static volatile uint32_t dma_adc0_result;
static volatile uint32_t dma_adc1_result;

static uint32_t Bsp_Adc_LimitSamplePoint(uint32_t sample_point)
{
    return (sample_point <= BSP_ADC_SAMPLE_PERIOD) ? sample_point : BSP_ADC_SAMPLE_PERIOD;
}

void Bsp_Adc_Init(void)
{
    cy_stc_dma_descriptor_config_t dma_adc0_descriptor_config = DMA_ADC_0_Descriptor_0_config;
    cy_stc_dma_descriptor_config_t dma_adc1_descriptor_config = DMA_ADC_1_Descriptor_0_config;

    dma_adc0_descriptor_config.srcAddress = (void *)IBus_RSLT_PTR;
    dma_adc0_descriptor_config.dstAddress = (void *)&dma_adc0_result;
    dma_adc0_descriptor_config.srcXincrement = 0;
    dma_adc0_descriptor_config.dstXincrement = 0;
    dma_adc0_descriptor_config.nextDescriptor = &DMA_ADC_0_Descriptor_0;

    dma_adc1_descriptor_config.srcAddress = (void *)IBus_RSLT_PTR;
    dma_adc1_descriptor_config.dstAddress = (void *)&dma_adc1_result;
    dma_adc1_descriptor_config.srcXincrement = 0;
    dma_adc1_descriptor_config.dstXincrement = 0;
    dma_adc1_descriptor_config.nextDescriptor = &DMA_ADC_1_Descriptor_0;

    Cy_DMA_Enable(DMA_ADC_0_HW);

    if (CY_DMA_SUCCESS != Cy_DMA_Descriptor_Init(&DMA_ADC_0_Descriptor_0,
                                                 &dma_adc0_descriptor_config))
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
                                                 &dma_adc1_descriptor_config))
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

    if (CY_HPPASS_SUCCESS != Cy_HPPASS_TriggerOutPulseConfig(CY_HPPASS_TRIG_0_IDX,
                                                             CY_HPPASS_SAR_GROUP_0))
    {
        CY_ASSERT(0);
    }

    if (CY_HPPASS_SUCCESS != Cy_HPPASS_TriggerOutPulseConfig(CY_HPPASS_TRIG_1_IDX,
                                                             CY_HPPASS_SAR_GROUP_1))
    {
        CY_ASSERT(0);
    }

    Cy_TrigMux_Connect(pass_0_output_pulse_trigger_0_tr_pulse_out_0_TRIGGER_IN,
                       DMA_ADC_0_tr_in_0_TRIGGER_OUT,
                       false,
                       TRIGGER_TYPE_EDGE);
    Cy_TrigMux_Connect(pass_0_output_pulse_trigger_1_tr_pulse_out_0_TRIGGER_IN,
                       DMA_ADC_1_tr_in_0_TRIGGER_OUT,
                       false,
                       TRIGGER_TYPE_EDGE);

    pass_0_start();

    Cy_TCPWM_PWM_Init(ADC0_ISR0_HW,ADC0_ISR0_NUM,&ADC0_ISR0_config);
    Cy_TCPWM_InputTriggerSetup(ADC0_ISR0_HW,
                               ADC0_ISR0_NUM,
                               CY_TCPWM_INPUT_TR_START,
                               CY_TCPWM_INPUT_RISINGEDGE,
                               CY_TCPWM_INPUT_TRIG(BSP_TCPWM_SYNC_TR_IN));
    Cy_TCPWM_PWM_SetCounter(ADC0_ISR0_HW, ADC0_ISR0_NUM, 0UL);
    Cy_TCPWM_PWM_Enable(ADC0_ISR0_HW, ADC0_ISR0_NUM);

    Cy_TCPWM_PWM_Init(ADC1_ISR0_HW,ADC1_ISR0_NUM, &ADC1_ISR0_config);
    Cy_TCPWM_InputTriggerSetup(ADC1_ISR0_HW,
                               ADC1_ISR0_NUM,
                               CY_TCPWM_INPUT_TR_START,
                               CY_TCPWM_INPUT_RISINGEDGE,
                               CY_TCPWM_INPUT_TRIG(BSP_TCPWM_SYNC_TR_IN));
    Cy_TCPWM_PWM_SetCounter(ADC1_ISR0_HW, ADC1_ISR0_NUM, 0UL);
    Cy_TCPWM_PWM_Enable(ADC1_ISR0_HW, ADC1_ISR0_NUM);

}

void Bsp_Adc_Start(void)
{
    Bsp_Sync_Start();
}

void Bsp_Adc_SetSamplePoint(uint32_t adc0_cc0_val, uint32_t adc1_cc1_val)
{
    uint32_t limited_adc0_cc0_val = Bsp_Adc_LimitSamplePoint(adc0_cc0_val);
    uint32_t limited_adc1_cc1_val = Bsp_Adc_LimitSamplePoint(adc1_cc1_val);

    Cy_TCPWM_PWM_SetCompare0Val(ADC0_ISR0_HW,
                                ADC0_ISR0_NUM,
                                limited_adc0_cc0_val);
    Cy_TCPWM_PWM_SetCompare0BufVal(ADC0_ISR0_HW,
                                   ADC0_ISR0_NUM,
                                   limited_adc0_cc0_val);

    Cy_TCPWM_PWM_SetCompare1Val(ADC1_ISR0_HW,
                                ADC1_ISR0_NUM,
                                limited_adc1_cc1_val);
    Cy_TCPWM_PWM_SetCompare1BufVal(ADC1_ISR0_HW,
                                   ADC1_ISR0_NUM,
                                   limited_adc1_cc1_val);
}

void Bsp_Adc_Stop(void)
{
    Cy_DMA_Channel_Disable(DMA_ADC_0_HW, DMA_ADC_0_CHANNEL);
    Cy_DMA_Channel_Disable(DMA_ADC_1_HW, DMA_ADC_1_CHANNEL);

    Cy_TCPWM_TriggerStopOrKill_Single(ADC0_ISR0_HW, ADC0_ISR0_NUM);
    Cy_TCPWM_TriggerStopOrKill_Single(ADC1_ISR0_HW, ADC1_ISR0_NUM);
}

int16_t Bsp_Adc_ReadRaw(uint8_t channel)
{
    return Cy_HPPASS_SAR_Result_ChannelRead(channel);
}

int16_t Bsp_Adc_ReadIBus(void)
{
    return Bsp_Adc_ReadRaw(IBus_CHAN_IDX);
}

int16_t Bsp_Adc_ReadFetTemp(void)
{
    return Bsp_Adc_ReadRaw(FetTemp_CHAN_IDX);
}

int16_t Bsp_Adc_ReadFullStack(void)
{
    return Bsp_Adc_ReadRaw(FullStack_CHAN_IDX);
}

int16_t Bsp_Adc_ReadWiper(void)
{
    return Bsp_Adc_ReadRaw(Wiper_CHAN_IDX);
}

int16_t Bsp_Adc_ReadBattTemp(void)
{
    return Bsp_Adc_ReadRaw(BattTemp_CHAN_IDX);
}

int16_t Bsp_Adc_ReadSplit12(void)
{
    return Bsp_Adc_ReadRaw(Split12_CHAN_IDX);
}

int16_t Bsp_Adc_ReadBemfU(void)
{
    return Bsp_Adc_ReadRaw(BEMF_U_CHAN_IDX);
}

int16_t Bsp_Adc_ReadBemfV(void)
{
    return Bsp_Adc_ReadRaw(BEMF_V_CHAN_IDX);
}

int16_t Bsp_Adc_ReadBemfW(void)
{
    return Bsp_Adc_ReadRaw(BEMF_W_CHAN_IDX);
}

uint32_t Bsp_Adc_GetDmaAdc0Result(void)
{
    return dma_adc0_result;
}

uint32_t Bsp_Adc_GetDmaAdc1Result(void)
{
    return dma_adc1_result;
}
