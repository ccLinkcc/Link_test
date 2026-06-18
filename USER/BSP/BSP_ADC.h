#ifndef USER_BSP_BSP_ADC_H
#define USER_BSP_BSP_ADC_H

#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif

#define BSP_ADC_SAMPLE_PERIOD    (12000UL)

void Bsp_Adc_Init(void);
void Bsp_Adc_Start(void);
void Bsp_Adc_Stop(void);
void Bsp_Adc_SetSamplePoint(uint32_t adc0_cc0_val, uint32_t adc1_cc1_val);

int16_t Bsp_Adc_ReadRaw(uint8_t channel);
int16_t Bsp_Adc_ReadIBus(void);
int16_t Bsp_Adc_ReadFetTemp(void);
int16_t Bsp_Adc_ReadFullStack(void);
int16_t Bsp_Adc_ReadWiper(void);
int16_t Bsp_Adc_ReadBattTemp(void);
int16_t Bsp_Adc_ReadSplit12(void);
int16_t Bsp_Adc_ReadBemfU(void);
int16_t Bsp_Adc_ReadBemfV(void);
int16_t Bsp_Adc_ReadBemfW(void);
uint32_t Bsp_Adc_GetDmaAdc0Result(void);
uint32_t Bsp_Adc_GetDmaAdc1Result(void);

#ifdef __cplusplus
}
#endif

#endif /* USER_BSP_BSP_ADC_H */
