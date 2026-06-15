#include "uart.h"

#include "cy_syslib.h"
#include "cycfg_peripherals.h"

static cy_stc_scb_uart_context_t uart_context;

void BSP_UART_Init(void)
{
    if (CY_SCB_UART_SUCCESS != Cy_SCB_UART_Init(scb_3_HW, &scb_3_config, &uart_context))
    {
        CY_ASSERT(0);
    }

    Cy_SCB_UART_Enable(scb_3_HW);
}

void BSP_UART_SendByte(uint8_t data)
{
    BSP_UART_SendArray(&data, 1UL);
}

void BSP_UART_SendArray(uint8_t *data, uint32_t length)
{
    Cy_SCB_UART_PutArrayBlocking(scb_3_HW, data, length);
}
