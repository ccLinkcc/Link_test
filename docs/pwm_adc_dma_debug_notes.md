# PWM / SYNC / ADC / DMA 调试问题记录

本文记录本次底层调试中遇到的问题、原因、解决方案和当前结论。

## 1. PWM 初始化不想使用数组

### 现象

最开始 PWM 初始化使用了 `pwm_phases[index]` 数组循环：

```c
for (uint32_t index = 0UL; index < BSP_PWM_PHASE_COUNT; index++)
{
    Cy_TCPWM_PWM_Init(pwm_phases[index].base,
                      pwm_phases[index].cnt_num,
                      pwm_phases[index].config);
}
```

这样虽然代码短，但调试时不直观，不方便直接看到 U/V/W 分别使用哪个 TCPWM counter。

### 原因

当前项目更适合直接按照 Device Configurator 生成的宏初始化，例如：

```c
Cy_TCPWM_PWM_Init(TCPWM_U_PHASE_HW, TCPWM_U_PHASE_NUM, &TCPWM_U_PHASE_config);
Cy_TCPWM_PWM_Enable(TCPWM_U_PHASE_HW, TCPWM_U_PHASE_NUM);
```

这样能明确看到每一路 PWM 的 `HW / NUM / config`。

### 解决方案

去掉 `bsp_pwm_phase_t pwm_phases[]` 表和数组循环，改为在 `Bsp_Pwm_Init()` 里逐路初始化：

- `TCPWM_U_PHASE`
- `TCPWM_V_PHASE`
- `TCPWM_W_PHASE`
- `PWM_SYNC`

### 结论

现在 PWM 初始化更直接，和底层配置名字一致，后续查 TCPWM group/counter 更方便。

## 2. TCPWM0、group、counter 的理解问题

### 现象

一开始看到 `TCPWM0` 会误以为它只代表 timer0，疑问是：如果是 T0 的 group1，为什么还是 `TCPWM0`？

### 原因

在 PDL 里：

- `TCPWM0` 是 TCPWM 硬件模块 base address。
- `*_NUM` 才是具体 counter 编号。
- group 通常由 counter 编号通过宏计算，例如 `TCPWM_GRP_CNT_GET_GRP(counter_num)`。

所以 group0、group1 仍然可能都属于 `TCPWM0` 这个硬件模块。

### 解决方案

代码里继续使用生成宏：

```c
TCPWM_U_PHASE_HW
TCPWM_U_PHASE_NUM
```

不要手写推断 group/counter，避免和 Device Configurator 配置不一致。

## 3. PWM compare 需要同时设置 CC0 和 CC1

### 现象

原先的 `Bsp_Pwm_SetUCompare()` 只适合单 compare 值，但当前 PWM 配置里 `cc0` 和 `cc1` 都会影响输出。

### 原因

TCPWM PWM 支持 Compare0 / Compare1。当前互补 PWM 或中心对齐/双边沿场景下，可能需要同时控制 `CC0` 和 `CC1`。

### 解决方案

把接口改成两个参数：

```c
void Bsp_Pwm_SetUCompare(uint32_t u_cc0_val, uint32_t u_cc1_val);
void Bsp_Pwm_SetVCompare(uint32_t v_cc0_val, uint32_t v_cc1_val);
void Bsp_Pwm_SetWCompare(uint32_t w_cc0_val, uint32_t w_cc1_val);
```

内部统一调用：

```c
Cy_TCPWM_PWM_SetCompare0Val(...);
Cy_TCPWM_PWM_SetCompare1Val(...);
```

如果开启 preload，则写入 buffer：

```c
Cy_TCPWM_PWM_SetCompare0BufVal(...);
Cy_TCPWM_PWM_SetCompare1BufVal(...);
```

### 结论

现在每相 PWM 可以独立设置 `CC0 / CC1`，更适合后续单电阻采样窗口和互补 PWM 调整。

## 4. 三相 PWM 不能逐个 `TriggerStart_Single`

### 现象

如果这样启动：

```c
Cy_TCPWM_TriggerStart_Single(U);
Cy_TCPWM_TriggerStart_Single(V);
Cy_TCPWM_TriggerStart_Single(W);
```

三相 PWM 之间会出现启动时间差。

### 原因

逐个软件 start 是顺序执行的，三个 counter 不会在完全同一个 TCPWM trigger 边沿启动。

### 解决方案

三相 PWM 和同步 timer 改成等待同一个 trigger 输入：

```c
Cy_TCPWM_InputTriggerSetup(..., CY_TCPWM_INPUT_TR_START, ..., CY_TCPWM_INPUT_TRIG(0U));
```

再通过 trigger mux / sync timer 统一触发。

### 结论

三相 PWM 的启动要走同一个 trigger 源，不能逐路 `TriggerStart_Single()`，否则会有相位差。

## 5. SYNC_ISR1 是触发源，不只是中断函数

### 现象

一开始不确定 `SYNC_ISR1_config` 是“中断函数”还是“触发别人”。

### 原因

`SYNC_ISR1` 本质是一个 TCPWM counter。它可以：

- 自己产生中断；
- 在 overflow / compare 事件上输出 trigger；
- 作为 PWM、ADC timer 或其他模块的同步源。

### 解决方案

在 `Bsp_Sync_Init()` 中初始化并启动 `SYNC_ISR1`：

```c
Cy_TCPWM_PWM_Init(SYNC_ISR1_HW, SYNC_ISR1_NUM, &SYNC_ISR1_config);
Cy_TCPWM_PWM_Enable(SYNC_ISR1_HW, SYNC_ISR1_NUM);
Bsp_Sync_EnableTimerReload();
Cy_TCPWM_TriggerStart_Single(SYNC_ISR1_HW, SYNC_ISR1_NUM);
```

并通过 `Bsp_Sync_EnableTimerReload()` 配置 TR_OUT：

```c
OUT0 = DISABLED
OUT1 = OVERFLOW
```

### 结论

`SYNC_ISR1` 当前作为系统同步 timer 使用，可以用于同步 PWM reload、ADC 采样节拍，也可以绑定中断做调试计数。

## 6. App_Main_InitInterrupts 命名和中断绑定

### 现象

原来计划使用 `App_Main_InitInterrupts()`，后来希望名字更贴近功能。

### 原因

这个函数不只是 app 层逻辑，而是在做 MCU 外设中断绑定：

- DMA_ADC_0 IRQ
- DMA_ADC_1 IRQ
- SYNC_ISR1 IRQ

### 解决方案

改名为：

```c
void MCU_InitInterrupts(void);
```

内部通过 `Cy_SysInt_Init()` 绑定 ISR，并开启 NVIC。

### 结论

现在 `main()` 初始化顺序更清楚：

```c
Bsp_Adc_Init();
Bsp_Pwm_Init();
Bsp_Gpio_Init();
MCU_InitInterrupts();
Bsp_Sync_Init();
__enable_irq();
Bsp_Adc_Start();
```

## 7. Target Connection Lost

### 现象

调试时出现：

```text
Target Connection Lost
Failed to read target status. Abort Debug Session?
```

### 原因

当时主要怀疑点是初始化阶段进了异常、assert、错误中断，或者外设初始化顺序导致 CPU 跑飞。实际排查中发现屏蔽某些初始化后能恢复，说明不是调试器本身单独问题。

### 解决方案

逐步屏蔽初始化项，最后把中断初始化、SYNC 初始化、ADC/DMA 初始化顺序拆开验证。

关键处理：

- 中断绑定放到 `MCU_InitInterrupts()`；
- ADC timer 不在 `Bsp_Adc_Init()` 里立即启动；
- 全局中断打开后再调用 `Bsp_Adc_Start()`。

### 结论

连接丢失不是单纯 IDE 问题，而是底层初始化顺序/中断触发时机导致的运行异常风险。

## 8. GPIO 拉不低

### 现象

Hall debug IO 调用接口后，实际三个 IO 没有按预期拉低。

### 原因

主要检查方向：

- `BSP_GPIO.h` 缺少 `<stdint.h>`，导致 `uint8_t` 类型报错；
- 底层 pin 配置要确认是 GPIO 输出、推挽模式；
- Hall debug 逻辑需要确认是否是低有效。

### 解决方案

补充头文件：

```c
#include <stdint.h>
```

重新用生成配置初始化：

```c
Cy_GPIO_Pin_Init(Hall_U_PORT, Hall_U_PIN, &Hall_U_config);
Cy_GPIO_Pin_Init(Hall_V_PORT, Hall_V_PIN, &Hall_V_config);
Cy_GPIO_Pin_Init(Hall_W_PORT, Hall_W_PIN, &Hall_W_config);
```

Hall debug 按低有效处理：

```c
Cy_GPIO_Write(Hall_U_PORT, Hall_U_PIN, (hall_u_on ? 0U : 1U));
```

并增加翻转接口：

```c
void Bsp_Gpio_ToggleHallState(void);
void Bsp_LED_Toggle(void);
```

### 结论

GPIO 侧最终要同时满足：头文件类型正确、pin mux 是 GPIO、drive mode 是强驱动/推挽、逻辑电平和硬件低有效一致。

## 9. ADC 初始化

### 现象

需要增加 ADC 初始化和读取函数，并且后面要配合 DMA 做单电阻采样。

### 原因

当前底层配置使用 HPPASS SAR，ADC 触发和结果读取不是简单软件轮询。需要：

- 启动 PASS；
- 配置 SAR group trigger；
- 配置 trigger pulse 到 DMA；
- 提供读取 raw result 的接口。

### 解决方案

在 `Bsp_Adc_Init()` 中配置：

```c
pass_0_start();
```

并增加读取接口：

```c
int16_t Bsp_Adc_ReadRaw(uint8_t channel);
int16_t Bsp_Adc_ReadIBus(void);
int16_t Bsp_Adc_ReadFetTemp(void);
...
```

DMA 目标结果提供：

```c
uint32_t Bsp_Adc_GetDmaAdc0Result(void);
uint32_t Bsp_Adc_GetDmaAdc1Result(void);
```

### 结论

现在 ADC 既可以通过 SAR result 函数读取，也可以通过 DMA 搬运结果做后续实时控制。

## 10. DMA 中断一开始不进

### 现象

`app_dma_adc1_isr_count` 可以变成 1，但 `app_dma_adc0_isr_count` 一直是 0，或者两个 DMA 都不持续增加。

### 排查过程

先增加 debug 变量观察：

- `app_dma_adc0_intr_status`
- `app_dma_adc0_intr_mask`
- `app_dma_adc0_intr_masked`
- `app_dma_adc0_nvic_enabled`
- `app_dma_adc0_nvic_pending`
- ADC1 对应同样变量

然后增加软件测试函数：

```c
MCU_Dma0InterruptSetTest();
MCU_Dma1InterruptSetTest();
MCU_Dma0SoftwareTriggerTest();
MCU_Dma1SoftwareTriggerTest();
```

测试结果证明：DMA 中断绑定和 NVIC 本身是可以工作的。

### 原因 1：DMA block 没有 enable

只初始化 channel 不够，DW block 本身也要 enable。

### 解决方案 1

在 `Bsp_Adc_Init()` 中增加：

```c
Cy_DMA_Enable(DMA_ADC_0_HW);
```

当前两个 DMA channel 都在 `DW0`，所以 enable `DMA_ADC_0_HW` 即可。

### 原因 2：DMA descriptor 只执行一次

生成的 descriptor `nextDescriptor` 为空时，DMA 可能只完成一次搬运，后续没有继续 reload。

### 解决方案 2

把两个 descriptor 都改成自循环：

```c
dma_adc0_descriptor_config.nextDescriptor = &DMA_ADC_0_Descriptor_0;
dma_adc1_descriptor_config.nextDescriptor = &DMA_ADC_1_Descriptor_0;
```

### 原因 3：ADC timer 启动太早

如果 ADC timer 在 `Bsp_Adc_Init()` 里就启动，可能在 DMA interrupt mask、NVIC、全局中断还没全部打开前就已经产生触发。

这样会导致第一次触发丢失，或者 descriptor 状态已经变化，但中断没有按预期进入。

### 解决方案 3

拆成两个阶段：

```c
Bsp_Adc_Init();   // 只配置 ADC / DMA / route / timer enable
...
__enable_irq();
Bsp_Adc_Start();  // 最后启动 ADC0/ADC1 timer
```

`Bsp_Adc_Start()` 中只负责：

```c
Cy_TCPWM_TriggerStart_Single(ADC0_ISR0_HW, ADC0_ISR0_NUM);
Cy_TCPWM_TriggerStart_Single(ADC1_ISR0_HW, ADC1_ISR0_NUM);
```

### 结论

最终问题不是单纯 DMA ISR 写错，而是三件事叠加：

- DMA block 没开；
- descriptor 没有自循环；
- ADC timer 启动早于中断完整开启。

修正后，`app_dma_adc0_isr_count` 和 `app_dma_adc1_isr_count` 都可以进入并增加。

## 11. PASS_PULSE 到 SAR group / DMA trigger 的关系

### 现象

排查时关注 `PASS_PULSE0` 是否绑定到 `SAR_GROUP_0`，以及 DMA 触发源是否正确。

### 原因

当前 ADC/DMA 链路是：

```text
ADC timer compare event
    -> HPPASS SAR trigger
    -> SAR group conversion done
    -> PASS output pulse
    -> DMA trigger input
    -> DMA transfer
    -> DMA interrupt
```

如果 `PASS_PULSE0` 没有对应 `SAR_GROUP_0`，或者 pulse 没有接到 `DMA_ADC_0_tr_in_0`，DMA0 就不会被硬件触发。

### 解决方案

运行时显式配置：

```c
Cy_HPPASS_TriggerOutPulseConfig(CY_HPPASS_TRIG_0_IDX, CY_HPPASS_SAR_GROUP_0);
Cy_HPPASS_TriggerOutPulseConfig(CY_HPPASS_TRIG_1_IDX, CY_HPPASS_SAR_GROUP_1);
```

并连接 trigger mux：

```c
Cy_TrigMux_Connect(pass_0_output_pulse_trigger_0_tr_pulse_out_0_TRIGGER_IN,
                   DMA_ADC_0_tr_in_0_TRIGGER_OUT,
                   false,
                   TRIGGER_TYPE_EDGE);

Cy_TrigMux_Connect(pass_0_output_pulse_trigger_1_tr_pulse_out_0_TRIGGER_IN,
                   DMA_ADC_1_tr_in_0_TRIGGER_OUT,
                   false,
                   TRIGGER_TYPE_EDGE);
```

### 结论

DMA 能否进中断，关键不是只看 DMA 配置，还要看 ADC timer、SAR group、PASS pulse、TrigMux 这整条链。

## 12. 当前适合单电阻采样吗

### 当前状态

底层已经具备单电阻采样需要的基本结构：

- 两个 ADC 触发点：`ADC0_ISR0`、`ADC1_ISR0`
- 两个 SAR group trigger：`TRIG_0`、`TRIG_1`
- 两路 DMA：`DMA_ADC_0`、`DMA_ADC_1`
- DMA 中断可进入；
- PWM 支持分别设置 `CC0 / CC1`。

### 还需要注意

当前还只是固定采样点和固定 DMA 搬运。真正用于单电阻 FOC 时，还需要根据 PWM 扇区和占空比动态调整采样窗口。

也就是说：

- 当前适合验证底层链路；
- 后续还要做采样点调度、最小采样窗口保护、低调制区补偿等控制逻辑。

## 13. 当前最终初始化顺序

`main.c` 当前关键顺序：

```c
BSP_UART_Init();
Bsp_Adc_Init();
Bsp_Pwm_Init();
Bsp_Gpio_Init();

MCU_InitInterrupts();
Bsp_Sync_Init();

Cy_SysTick_Init(...);
Cy_SysTick_SetCallback(...);

__enable_irq();
Bsp_Adc_Start();
```

这个顺序的核心思想：

- 先配置外设；
- 再绑定中断和打开 NVIC；
- 再启动 SYNC；
- 最后打开全局中断；
- 最后启动 ADC timer，避免早触发。

## 14. 当前保留的 debug 项

为了继续观察 DMA/SYNC 状态，当前还保留了一些 debug 变量和测试函数。

### 变量

```c
app_dma_adc0_isr_count
app_dma_adc1_isr_count
app_sync_isr_count
app_dma_adc0_intr_status
app_dma_adc0_intr_mask
app_dma_adc0_intr_masked
app_dma_adc0_nvic_enabled
app_dma_adc0_nvic_pending
```

ADC1 也有对应变量。

### 测试函数

```c
MCU_DmaSoftwareTriggerTest();
MCU_Dma0SoftwareTriggerTest();
MCU_Dma1SoftwareTriggerTest();
MCU_Dma0InterruptSetTest();
MCU_Dma1InterruptSetTest();
MCU_Dma0NvicPendingTest();
MCU_Dma1NvicPendingTest();
```

这些适合调试阶段保留。量产/正式版本可以删除或用宏开关包起来。

## 15. 当前遗留注意点

1. `Bsp_Pwm_OutputEnable()` 当前是空函数。

   如果后面需要统一打开 PWM 输出，需要重新补回 line select / trigger start 或同步启动逻辑。

2. `tx_data` 当前定义但没有使用。

   编译会有 warning：

   ```text
   warning: 'tx_data' defined but not used
   ```

3. 单电阻采样目前只是底层链路打通。

   真正控制算法里还需要按 PWM 扇区动态调整 ADC 采样点。

4. Device Configurator 重新生成代码后，要复查：

   - DMA channel / descriptor；
   - PASS pulse 到 DMA trigger；
   - SAR group trigger；
   - TCPWM compare trigger；
   - pin drive mode。

## 16. 最终结论

本次问题的主线是：PWM、SYNC、ADC、DMA 都不是孤立模块，真正要跑通的是整条硬件触发链。

最终有效链路是：

```text
SYNC / ADC timer
    -> ADC trigger
    -> SAR conversion
    -> PASS output pulse
    -> DMA trigger
    -> DMA descriptor transfer
    -> DMA interrupt
```

最终解决关键点：

- PWM 初始化去掉数组，逐路直接初始化；
- PWM compare 支持 `CC0 / CC1`；
- 三相 PWM 避免逐个软件启动导致相位差；
- SYNC timer 输出 overflow trigger；
- DMA block 显式 enable；
- DMA descriptor 自循环；
- DMA interrupt mask、NVIC、global irq 全部打开后再启动 ADC timer；
- 用 debug 变量和软件触发证明 DMA ISR/NVIC 本身没问题；
- 最后确认硬件触发链路跑通。
