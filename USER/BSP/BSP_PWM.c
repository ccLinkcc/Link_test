#include "BSP_PWM.h"

#include <stdbool.h>

#include "cy_syslib.h"
#include "cy_tcpwm.h"
#include "cy_tcpwm_pwm.h"
#include "cy_trigmux.h"
#include "cycfg_peripherals.h"

#define BSP_PWM_DEFAULT_CC0        (1600UL)
#define BSP_PWM_DEFAULT_CC1        (1600UL)

static cy_en_line_select_config_t u_line_out_sel = CY_TCPWM_OUTPUT_PWM_SIGNAL;
static cy_en_line_select_config_t u_line_compl_sel = CY_TCPWM_OUTPUT_INVERTED_PWM_SIGNAL;
static cy_en_line_select_config_t v_line_out_sel = CY_TCPWM_OUTPUT_PWM_SIGNAL;
static cy_en_line_select_config_t v_line_compl_sel = CY_TCPWM_OUTPUT_INVERTED_PWM_SIGNAL;
static cy_en_line_select_config_t w_line_out_sel = CY_TCPWM_OUTPUT_PWM_SIGNAL;
static cy_en_line_select_config_t w_line_compl_sel = CY_TCPWM_OUTPUT_INVERTED_PWM_SIGNAL;

static bool compare_preload_enabled;

static uint32_t Bsp_Pwm_LimitCompareVal(uint32_t compare_val)
{
    return (compare_val <= BSP_PWM_PERIOD) ? compare_val : BSP_PWM_PERIOD;
}

static void Bsp_Pwm_SetPhaseCompare(TCPWM_Type *base,
                                    uint32_t cnt_num,
                                    uint32_t cc0_val,
                                    uint32_t cc1_val)
{
    uint32_t limited_cc0_val = Bsp_Pwm_LimitCompareVal(cc0_val);
    uint32_t limited_cc1_val = Bsp_Pwm_LimitCompareVal(cc1_val);

    if (compare_preload_enabled)
    {
        Cy_TCPWM_PWM_SetCompare0BufVal(base, cnt_num, limited_cc0_val);
        Cy_TCPWM_PWM_SetCompare1BufVal(base, cnt_num, limited_cc1_val);
    }
    else
    {
        Cy_TCPWM_PWM_SetCompare0Val(base, cnt_num, limited_cc0_val);
        Cy_TCPWM_PWM_SetCompare1Val(base, cnt_num, limited_cc1_val);
    }
}

static void Bsp_Pwm_OutputAllDisable(void)
{
    u_line_out_sel = CY_TCPWM_OUTPUT_PORT_DEFAULT;
    u_line_compl_sel = CY_TCPWM_OUTPUT_PORT_DEFAULT;
    Cy_TCPWM_PWM_Configure_LineSelect(TCPWM_U_PHASE_HW,
                                      TCPWM_U_PHASE_NUM,
                                      u_line_out_sel,
                                      u_line_compl_sel);

    v_line_out_sel = CY_TCPWM_OUTPUT_PORT_DEFAULT;
    v_line_compl_sel = CY_TCPWM_OUTPUT_PORT_DEFAULT;
    Cy_TCPWM_PWM_Configure_LineSelect(TCPWM_V_PHASE_HW,
                                      TCPWM_V_PHASE_NUM,
                                      v_line_out_sel,
                                      v_line_compl_sel);

    w_line_out_sel = CY_TCPWM_OUTPUT_PORT_DEFAULT;
    w_line_compl_sel = CY_TCPWM_OUTPUT_PORT_DEFAULT;
    Cy_TCPWM_PWM_Configure_LineSelect(TCPWM_W_PHASE_HW,
                                      TCPWM_W_PHASE_NUM,
                                      w_line_out_sel,
                                      w_line_compl_sel);
}

void Bsp_Pwm_Init(void)
{
    if (CY_TCPWM_SUCCESS != Cy_TCPWM_PWM_Init(TCPWM_U_PHASE_HW,
                                              TCPWM_U_PHASE_NUM,
                                              &TCPWM_U_PHASE_config))
    {
        CY_ASSERT(0);
    }

    Cy_TCPWM_PWM_Enable(TCPWM_U_PHASE_HW, TCPWM_U_PHASE_NUM);

    if (CY_TCPWM_SUCCESS != Cy_TCPWM_PWM_Init(TCPWM_V_PHASE_HW,
                                              TCPWM_V_PHASE_NUM,
                                              &TCPWM_V_PHASE_config))
    {
        CY_ASSERT(0);
    }

    Cy_TCPWM_PWM_Enable(TCPWM_V_PHASE_HW, TCPWM_V_PHASE_NUM);

    if (CY_TCPWM_SUCCESS != Cy_TCPWM_PWM_Init(TCPWM_W_PHASE_HW,
                                              TCPWM_W_PHASE_NUM,
                                              &TCPWM_W_PHASE_config))
    {
        CY_ASSERT(0);
    }

    Cy_TCPWM_PWM_Enable(TCPWM_W_PHASE_HW, TCPWM_W_PHASE_NUM);

    if (CY_TCPWM_SUCCESS != Cy_TCPWM_PWM_Init(PWM_SYNC_HW,
                                              PWM_SYNC_NUM,
                                              &PWM_SYNC_config))
    {
        CY_ASSERT(0);
    }

    Cy_TCPWM_PWM_Enable(PWM_SYNC_HW, PWM_SYNC_NUM);

    // Bsp_Pwm_SetUVWCompare(BSP_PWM_DEFAULT_CC0,
    //                       BSP_PWM_DEFAULT_CC1,
    //                       BSP_PWM_DEFAULT_CC0,
    //                       BSP_PWM_DEFAULT_CC1,
    //                       BSP_PWM_DEFAULT_CC0,
    //                       BSP_PWM_DEFAULT_CC1);

    Bsp_Pwm_OutputEnable();
}

void Bsp_Pwm_SetUCompare(uint32_t u_cc0_val, uint32_t u_cc1_val)
{
    Bsp_Pwm_SetPhaseCompare(TCPWM_U_PHASE_HW, TCPWM_U_PHASE_NUM, u_cc0_val, u_cc1_val);
}

void Bsp_Pwm_SetVCompare(uint32_t v_cc0_val, uint32_t v_cc1_val)
{
    Bsp_Pwm_SetPhaseCompare(TCPWM_V_PHASE_HW, TCPWM_V_PHASE_NUM, v_cc0_val, v_cc1_val);
}

void Bsp_Pwm_SetWCompare(uint32_t w_cc0_val, uint32_t w_cc1_val)
{
    Bsp_Pwm_SetPhaseCompare(TCPWM_W_PHASE_HW, TCPWM_W_PHASE_NUM, w_cc0_val, w_cc1_val);
}

void Bsp_Pwm_SetUVWCompare(uint32_t u_cc0_val, uint32_t u_cc1_val,
                           uint32_t v_cc0_val, uint32_t v_cc1_val,
                           uint32_t w_cc0_val, uint32_t w_cc1_val)
{
    Bsp_Pwm_SetUCompare(u_cc0_val, u_cc1_val);
    Bsp_Pwm_SetVCompare(v_cc0_val, v_cc1_val);
    Bsp_Pwm_SetWCompare(w_cc0_val, w_cc1_val);
}

void Bsp_Pwm_ComparePreloadEnable(void)
{
    compare_preload_enabled = true;

    Cy_TCPWM_PWM_EnableCompare0Swap(TCPWM_U_PHASE_HW, TCPWM_U_PHASE_NUM, true);
    Cy_TCPWM_PWM_EnableCompare1Swap(TCPWM_U_PHASE_HW, TCPWM_U_PHASE_NUM, true);
    Cy_TCPWM_PWM_EnableCompare0Swap(TCPWM_V_PHASE_HW, TCPWM_V_PHASE_NUM, true);
    Cy_TCPWM_PWM_EnableCompare1Swap(TCPWM_V_PHASE_HW, TCPWM_V_PHASE_NUM, true);
    Cy_TCPWM_PWM_EnableCompare0Swap(TCPWM_W_PHASE_HW, TCPWM_W_PHASE_NUM, true);
    Cy_TCPWM_PWM_EnableCompare1Swap(TCPWM_W_PHASE_HW, TCPWM_W_PHASE_NUM, true);
}

void Bsp_Pwm_ComparePreloadDisable(void)
{
    compare_preload_enabled = false;

    Cy_TCPWM_PWM_EnableCompare0Swap(TCPWM_U_PHASE_HW, TCPWM_U_PHASE_NUM, false);
    Cy_TCPWM_PWM_EnableCompare1Swap(TCPWM_U_PHASE_HW, TCPWM_U_PHASE_NUM, false);
    Cy_TCPWM_PWM_EnableCompare0Swap(TCPWM_V_PHASE_HW, TCPWM_V_PHASE_NUM, false);
    Cy_TCPWM_PWM_EnableCompare1Swap(TCPWM_V_PHASE_HW, TCPWM_V_PHASE_NUM, false);
    Cy_TCPWM_PWM_EnableCompare0Swap(TCPWM_W_PHASE_HW, TCPWM_W_PHASE_NUM, false);
    Cy_TCPWM_PWM_EnableCompare1Swap(TCPWM_W_PHASE_HW, TCPWM_W_PHASE_NUM, false);
}



void Bsp_Pwm_OutputDisable(void)
{
    Bsp_Pwm_OutputAllDisable();

    Cy_TCPWM_TriggerStopOrKill_Single(TCPWM_U_PHASE_HW, TCPWM_U_PHASE_NUM);
    Cy_TCPWM_TriggerStopOrKill_Single(TCPWM_V_PHASE_HW, TCPWM_V_PHASE_NUM);
    Cy_TCPWM_TriggerStopOrKill_Single(TCPWM_W_PHASE_HW, TCPWM_W_PHASE_NUM);
    Cy_TCPWM_TriggerStopOrKill_Single(PWM_SYNC_HW, PWM_SYNC_NUM);
}

void Bsp_Pwm_OutputEnable(void)
{
    u_line_out_sel = CY_TCPWM_OUTPUT_PWM_SIGNAL;
    u_line_compl_sel = CY_TCPWM_OUTPUT_INVERTED_PWM_SIGNAL;
    Cy_TCPWM_PWM_Configure_LineSelect(TCPWM_U_PHASE_HW,
                                      TCPWM_U_PHASE_NUM,
                                      u_line_out_sel,
                                      u_line_compl_sel);

    Cy_TCPWM_InputTriggerSetup(
        TCPWM_U_PHASE_HW,
        TCPWM_U_PHASE_NUM,
        CY_TCPWM_INPUT_TR_START,
        CY_TCPWM_INPUT_RISINGEDGE,
        CY_TCPWM_INPUT_TRIG(0U));

    v_line_out_sel = CY_TCPWM_OUTPUT_PWM_SIGNAL;
    v_line_compl_sel = CY_TCPWM_OUTPUT_INVERTED_PWM_SIGNAL;
    Cy_TCPWM_PWM_Configure_LineSelect(TCPWM_V_PHASE_HW,
                                      TCPWM_V_PHASE_NUM,
                                      v_line_out_sel,
                                      v_line_compl_sel);

    Cy_TCPWM_InputTriggerSetup(
        TCPWM_V_PHASE_HW,
        TCPWM_V_PHASE_NUM,
        CY_TCPWM_INPUT_TR_START,
        CY_TCPWM_INPUT_RISINGEDGE,
        CY_TCPWM_INPUT_TRIG(0U));

    w_line_out_sel = CY_TCPWM_OUTPUT_PWM_SIGNAL;
    w_line_compl_sel = CY_TCPWM_OUTPUT_INVERTED_PWM_SIGNAL;
    Cy_TCPWM_PWM_Configure_LineSelect(TCPWM_W_PHASE_HW,
                                      TCPWM_W_PHASE_NUM,
                                      w_line_out_sel,
                                      w_line_compl_sel);

    Cy_TCPWM_InputTriggerSetup(
        TCPWM_W_PHASE_HW,
        TCPWM_W_PHASE_NUM,
        CY_TCPWM_INPUT_TR_START,
        CY_TCPWM_INPUT_RISINGEDGE,
        CY_TCPWM_INPUT_TRIG(0U));

    Cy_TCPWM_InputTriggerSetup(
        PWM_SYNC_HW,
        PWM_SYNC_NUM,
        CY_TCPWM_INPUT_TR_START,
        CY_TCPWM_INPUT_RISINGEDGE,
        CY_TCPWM_INPUT_TRIG(0U));

    Cy_TrigMux_Connect(TRIG_IN_MUX_9_PASS_PULSE0,
                       TRIG_OUT_MUX_9_TCPWM0_TR_IN0,
                       false,
                       TRIGGER_TYPE_EDGE);
    Cy_TrigMux_SwTrigger(TRIG_IN_MUX_9_PASS_PULSE0, CY_TRIGGER_TWO_CYCLES);
}
