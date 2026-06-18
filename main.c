/*******************************************************************************
* File Name:   main.c
*
* Description: This is the source code for the Empty Application Example
*              for ModusToolbox.
*
* Related Document: See README.md
*
*******************************************************************************
* Copyright 2024-2025, Cypress Semiconductor Corporation (an Infineon company) or
* an affiliate of Cypress Semiconductor Corporation.  All rights reserved.
*
* This software, including source code, documentation and related
* materials ("Software") is owned by Cypress Semiconductor Corporation
* or one of its affiliates ("Cypress") and is protected by and subject to
* worldwide patent protection (United States and foreign),
* United States copyright laws and international treaty provisions.
* Therefore, you may use this Software only as provided in the license
* agreement accompanying the software package from which you
* obtained this Software ("EULA").
* If no EULA applies, Cypress hereby grants you a personal, non-exclusive,
* non-transferable license to copy, modify, and compile the Software
* source code solely for use in connection with Cypress's
* integrated circuit products.  Any reproduction, modification, translation,
* compilation, or representation of this Software except as specified
* above is prohibited without the express written permission of Cypress.
*
* Disclaimer: THIS SOFTWARE IS PROVIDED AS-IS, WITH NO WARRANTY OF ANY KIND,
* EXPRESS OR IMPLIED, INCLUDING, BUT NOT LIMITED TO, NONINFRINGEMENT, IMPLIED
* WARRANTIES OF MERCHANTABILITY AND FITNESS FOR A PARTICULAR PURPOSE. Cypress
* reserves the right to make changes to the Software without notice. Cypress
* does not assume any liability arising out of the application or use of the
* Software or any product or circuit described in the Software. Cypress does
* not authorize its products for use in any products where a malfunction or
* failure of the Cypress product may reasonably be expected to result in
* significant property damage, injury or death ("High Risk Product"). By
* including Cypress's product in a High Risk Product, the manufacturer
* of such system or application assumes all risk of such use and in doing
* so agrees to indemnify Cypress against all liability.
*******************************************************************************/


/*******************************************************************************
* Header Files
*******************************************************************************/
#include "mtb_hal.h"
#include "cybsp.h"
#include "cy_systick.h"
#include "USER/APP/app_main.h"
#include "USER/BSP/BSP_ADC.h"
#include "USER/BSP/BSP_PWM.h"
#include "USER/BSP/BSP_SYNC.h"
#include "USER/BSP/uart.h"
#include "USER/Periph/sensor/encoder.h"
#include "USER/BSP/BSP_GPIO.h"

/*******************************************************************************
* Macros
*******************************************************************************/
#define SYSTICK_1MS_RELOAD     ((SystemCoreClock / 1000UL) - 1UL)
#define TX_DATA_LENGTH         (2)


/*******************************************************************************
* Global Variables
*******************************************************************************/
static uint8_t tx_data[TX_DATA_LENGTH] =
{
    0x55, 0xAA
};

static volatile uint32_t task_1ms_pending;


/*******************************************************************************
* Function Prototypes
*******************************************************************************/
static void task_1ms_callback(void);


/*******************************************************************************
* Function Definitions
*******************************************************************************/
static void task_1ms_callback(void)
{
    task_1ms_pending++;
}

/*******************************************************************************
* Function Name: main
********************************************************************************
* Summary:
* This is the main function for CPU. It...
*    1.
*    2.
*
* Parameters:
*  void
*
* Return:
*  int
*
*******************************************************************************/
int main(void)
{
    cy_rslt_t result;

    /* Initialize the device and board peripherals */
    result = cybsp_init();

    /* Board init failed. Stop program execution */
    if (result != CY_RSLT_SUCCESS)
    {
        CY_ASSERT(0);
    }

    BSP_UART_Init();
    Bsp_Adc_Init();
    Bsp_Pwm_Init();
    Bsp_Gpio_Init();

    MCU_InitInterrupts();
    Bsp_Sync_Init();
    // Periph_Encoder_Init();

    Cy_SysTick_Init(CY_SYSTICK_CLOCK_SOURCE_CLK_CPU, SYSTICK_1MS_RELOAD);
    Cy_SysTick_SetCallback(0UL, task_1ms_callback);

    /* Enable global interrupts */
    __enable_irq();
    Bsp_Adc_Start();

    for (;;)
    {
        if (task_1ms_pending > 1000UL)
        {
            // task_1ms_pending = 0UL;
            // tx_data[0]++;
            // BSP_UART_SendArray(&tx_data[0], TX_DATA_LENGTH);
            // Bsp_LED_Toggle();

        }
    }
}

/* [] END OF FILE */
