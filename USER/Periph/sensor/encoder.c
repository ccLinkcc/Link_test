#include "encoder.h"

#include "cy_gpio.h"
#include "cy_sysint.h"
#include "cy_syslib.h"
#include "cycfg_pins.h"
#include "cycfg_peripherals.h"

#define ENCODER_INTERRUPT_PRIORITY     (3UL)
#define ENCODER_COUNT_PER_ROUND        (65535UL)
#define ENCODER_DEGREE_PER_ROUND       (360UL)

static volatile uint16_t encoder_count;
static volatile uint8_t encoder_last_state;
static volatile uint32_t encoder_elec_angle;

/* Read A/B phase level as a two-bit state: bit1 = A, bit0 = B. */
static uint8_t encoder_get_ab_state(void)
{
    uint8_t state = 0U;

    state |= (uint8_t)(Cy_GPIO_Read(Encoder_A_PORT, Encoder_A_PIN) << 1U);
    state |= (uint8_t)Cy_GPIO_Read(Encoder_B_PORT, Encoder_B_PIN);

    return state;
}

static void encoder_gpio_interrupt_handler(void)
{
    /* State transition lookup table for quadrature decoding.
     * Index format: previous_state[1:0] << 2 | current_state[1:0].
     */
    static const int8_t quadrature_delta_table[16] =
    {
        0, -1,  1,  0,
        1,  0,  0, -1,
       -1,  0,  0,  1,
        0,  1, -1,  0,
    };

    uint8_t current_state = encoder_get_ab_state();
    uint8_t table_index = (uint8_t)((encoder_last_state << 2U) | current_state);
    int8_t delta = quadrature_delta_table[table_index];

    /* uint16_t wraparound keeps the count in 0..65535. */
    encoder_count = (uint16_t)(encoder_count + delta);
    encoder_last_state = current_state;

    Cy_GPIO_ClearInterrupt(Encoder_A_PORT, Encoder_A_PIN);
    Cy_GPIO_ClearInterrupt(Encoder_B_PORT, Encoder_B_PIN);
}

void Periph_Encoder_Init(void)
{
    /* Encoder A/B/Z pins and trigger routing are initialized by cybsp_init().
     * Here we initialize the configured MOTIF quadrature decoder block and
     * enable GPIO interrupts for software position counting.
     */
    const cy_stc_sysint_t encoder_interrupt_config =
    {
        .intrSrc = Encoder_A_IRQ,
        .intrPriority = ENCODER_INTERRUPT_PRIORITY,
    };

    if (CY_TCPWM_SUCCESS != Cy_TCPWM_MOTIF_Quaddec_Init(tcpwm_0_group_1_motif_0_HW,
                                                        &tcpwm_0_group_1_motif_0_quaddec_config))
    {
        CY_ASSERT(0);
    }

    Cy_TCPWM_MOTIF_Enable(tcpwm_0_group_1_motif_0_HW);
    Cy_TCPWM_MOTIF_Start(tcpwm_0_group_1_motif_0_HW);

    encoder_count = 0U;
    encoder_last_state = encoder_get_ab_state();
    encoder_elec_angle = 0UL;

    /* A and B share GPIO port 8 interrupt. Trigger on both edges. */
    Cy_GPIO_SetInterruptEdge(Encoder_A_PORT, Encoder_A_PIN, CY_GPIO_INTR_BOTH);
    Cy_GPIO_SetInterruptEdge(Encoder_B_PORT, Encoder_B_PIN, CY_GPIO_INTR_BOTH);
    Cy_GPIO_ClearInterrupt(Encoder_A_PORT, Encoder_A_PIN);
    Cy_GPIO_ClearInterrupt(Encoder_B_PORT, Encoder_B_PIN);
    Cy_GPIO_SetInterruptMask(Encoder_A_PORT, Encoder_A_PIN, 1UL);
    Cy_GPIO_SetInterruptMask(Encoder_B_PORT, Encoder_B_PIN, 1UL);

    if (CY_SYSINT_SUCCESS != Cy_SysInt_Init(&encoder_interrupt_config, encoder_gpio_interrupt_handler))
    {
        CY_ASSERT(0);
    }

    NVIC_ClearPendingIRQ(Encoder_A_IRQ);
    NVIC_EnableIRQ(Encoder_A_IRQ);
}

uint32_t Periph_Encoder_CalcElecAngle(void)
{
    uint16_t count = encoder_count;

    /* 65535 counts correspond to 360 electrical degrees. */
    encoder_elec_angle = ((uint32_t)count * ENCODER_DEGREE_PER_ROUND) / ENCODER_COUNT_PER_ROUND;

    return encoder_elec_angle;
}

uint32_t Periph_Encoder_GetMotorElecAngle(void)
{
    return encoder_elec_angle;
}

uint16_t Periph_Encoder_GetRawCount(void)
{
    return encoder_count;
}
