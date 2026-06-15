#ifndef USER_PERIPH_SENSOR_ENCODER_H
#define USER_PERIPH_SENSOR_ENCODER_H

#include <stdint.h>

/* Initialize encoder MOTIF block and A/B phase GPIO interrupts. */
void Periph_Encoder_Init(void);

/* Calculate motor electrical angle. 65535 counts maps to 360 degrees. */
uint32_t Periph_Encoder_CalcElecAngle(void);

/* Return the last calculated motor electrical angle. */
uint32_t Periph_Encoder_GetMotorElecAngle(void);

/* Return raw 16-bit software encoder count. */
uint16_t Periph_Encoder_GetRawCount(void);

#endif /* USER_PERIPH_SENSOR_ENCODER_H */
