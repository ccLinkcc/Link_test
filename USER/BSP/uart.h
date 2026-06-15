#ifndef USER_BSP_UART_H
#define USER_BSP_UART_H

#include <stdint.h>

void BSP_UART_Init(void);
void BSP_UART_SendByte(uint8_t data);
void BSP_UART_SendArray(uint8_t *data, uint32_t length);

#endif /* USER_BSP_UART_H */
