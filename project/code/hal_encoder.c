#include "hal_encoder.h"
#include "ti_msp_dl_config.h"
// 若未包含全量库，亦可直接 include "dl_timerg.h"、"dl_gpio.h"

static int32 encoder2_count = 0; // 用于记录编码器2的计数值

void encoder2_callback(unsigned int pin, void *ptr); //  前向定义

/* -------------------- 初始化实现 -------------------- */
void hal_encoder_init(void)
{
    // ========== 初始化硬件正交编码器 ========== //
    /* 1. 复位并使能 TIMG0 电源 */
    DL_Timer_reset(ENCODER1_TIM_INST);
    DL_Timer_enablePower(ENCODER1_TIM_INST);
    // 可选: 加少量延时等待电源稳定 (DL_Timer_enablePower自带一定保护)

    /* 2. 配置引脚复用 (PinMux) 为 Timer 捕获输入功能 */
    DL_GPIO_initPeripheralInputFunction(ENCODER1_PHA_IOMUX, ENCODER1_PHA_IOMUX_FUNC);
    DL_GPIO_initPeripheralInputFunction(ENCODER1_PHB_IOMUX, ENCODER1_PHB_IOMUX_FUNC);

    /* 3. 配置定时器时钟源 */
    DL_Timer_ClockConfig clockConfig = {
        .clockSel = DL_TIMER_CLOCK_BUSCLK,
        .divideRatio = DL_TIMER_CLOCK_DIVIDE_1,
        .prescale = 0U,
    };
    DL_Timer_setClockConfig(ENCODER1_TIM_INST, &clockConfig);

    /* 4. 配置定时器的基本重装载值（周期） */
    // 因为编码器是持续无规律计数的，通常设置为最大值。由于一般 TIMG 是16位的，因此为 0xFFFF (即 65535)
    // 如果你选择的高级定时器TIMA或特定的32位TIMG，可以设为 0xFFFFFFFF
    DL_Timer_setLoadValue(ENCODER1_TIM_INST, 0xFFFF);

    /* 5. 核心：配置定时器为 QEI 模式 */
    // DL_TIMER_QEI_MODE_2_INPUT 意为仅使用 A、B 相。
    // invert=0 意为反转通道。CC_0_INDEX 是参考触发基准通道。
    DL_Timer_configQEI(ENCODER1_TIM_INST, DL_TIMER_QEI_MODE_2_INPUT, 0, DL_TIMER_CC_0_INDEX);

    /* 6. 开启时钟并启动计数器 */
    DL_Timer_enableClock(ENCODER1_TIM_INST);
    DL_Timer_startCounter(ENCODER1_TIM_INST);

    /* 7. 初始化计数值（清空清零） */
    DL_Timer_setTimerCount(ENCODER1_TIM_INST, 0);
    // ========== 初始化硬件正交编码器 ========== //
    // ========== 初始化外部中断引脚 ========== //
    exti_init(ENCODER2_EXIT_A, EXTI_TRIGGER_BOTH, encoder2_callback, NULL);
    exti_enable(ENCODER2_EXIT_A); // 使能外部中断获取编码器2的A相信号
    // ========== 初始化外部中断引脚 ========== //
}
// ========================= encoder1 相关函数 ========================= //

int32_t hal_encoder_1_get_count(void)
{
    uint32_t count = 0;

    count = DL_Timer_getTimerCount(ENCODER1_TIM_INST);

    DL_Timer_setTimerCount(ENCODER1_TIM_INST, 0);

    return (int32_t)((int16_t)count); // 假设是16位定时器溢出回绕，强转为16位有符号数
}

// ========================= encoder1 相关函数 ========================= //

// ========================= encoder2 相关函数 ========================= //

int32_t hal_encoder_2_get_count(void)
{
    int32_t temp = encoder2_count;

    encoder2_count = 0;

    return temp;
}

void encoder2_callback(unsigned int pin, void *ptr)
{
    uint8 a_state = gpio_get_level(ENCODER2_EXIT_A);
    uint8 b_state = gpio_get_level(ENCODER2_EXIT_B);
    if (a_state == 0) // 下降沿
    {
        encoder2_count = b_state ? encoder2_count - 1 : encoder2_count + 1;
    }
    else if (a_state == 1) // 上升沿
    {
        encoder2_count = b_state ? encoder2_count + 1 : encoder2_count - 1;
    }
}
// ========================= encoder2 相关函数 ========================= //
