#ifndef APP_CONFIG_H
#define APP_CONFIG_H

// ======================= PIN引脚宏定义 ======================= //
#define BEE_PIN A18

#define LED1_PIN A25
#define LED2_PIN A27
#define LED3_PIN A26

#define LASER_PIN A0
// ======================= PIN引脚宏定义 ======================= //

// ======================= 视觉通信串口宏定义 ======================= //
#define UART2_RX_PIN UART2_RX_B18
#define UART2_TX_PIN UART2_TX_B17
// ======================= 视觉通信串口宏定义 ======================= //

// ======================= 编码器通道宏定义 ======================= //
// 左侧编码器连接的定时器和引脚配置
// 编码器 A 相连接到 PB10
#define ENCODER1_PHA_IOMUX (IOMUX_PINCM27)
#define ENCODER1_PHA_IOMUX_FUNC (IOMUX_PINCM27_PF_TIMG8_CCP0)

// 编码器 B 相连接到 PA22
#define ENCODER1_PHB_IOMUX (IOMUX_PINCM47)
#define ENCODER1_PHB_IOMUX_FUNC (IOMUX_PINCM47_PF_TIMG8_CCP1)

#define ENCODER1_TIM_INST TIMG8 // 连接编码器1的定时器实例（TIMG8）

// 右侧编码器连接的定时器和引脚配置(使用外部中断＋软件计算)
/*
将 A 相接到一个支持外部中断的 GPIO，配置为双边沿触发中断（或者上升沿触发）。
在外部中断的服务函数（ISR）中，读取 B 相的当前电平状态。
如果 A 相上升沿时 B 相是高电平，说明是正转，软计数值 count++。
如果 A 相上升沿时 B 相是低电平，说明是反转，软计数值 count--。
*/
#define ENCODER2_EXIT_A B6  // 使用外部中断获取编码器2的A相信号
#define ENCODER2_EXIT_B A12 // 使用输入GPIO读取编码器2的B相信号

// ======================= 编码器通道宏定义 ======================= //

// ======================= 电机驱动引脚宏定义(A->left ,B->right) ======================= //
#define MOTOR_A_IN1_PIN B26
#define MOTOR_A_IN2_PIN A29
#define MOTOR_A_PWM_CH PWM_TIM_A1_CH1_B27

#define MOTOR_B_IN1_PIN A12
#define MOTOR_B_IN2_PIN B23
#define MOTOR_B_PWM_CH PWM_TIM_G6_CH1_B7
// ======================= 电机驱动引脚宏定义(A->left ,B->right) ======================= //

// ======================= 八路灰度循迹引脚宏定义 ======================= //
#define TRACK_PIN_1 B5
#define TRACK_PIN_2 A9
#define TRACK_PIN_3 A10
#define TRACK_PIN_4 B15
#define TRACK_PIN_5 A11
#define TRACK_PIN_6 B16
#define TRACK_PIN_7 B12
#define TRACK_PIN_8 B2
// ======================= 八路灰度循迹引脚宏定义 ======================= //

// ======================= 步进电机引脚宏定义 ======================= //
#define ZDT_PUL PWM_TIM_A0_CH0_A0
#define ZDT_DIR A28
#define ZDT_TX UART3_TX_B2
#define ZDT_RX UART3_RX_B3
// ======================= 步进电机引脚宏定义 ======================= //

// ======================= 定时器相关宏定义 ======================= //
/*
TIMA0 --> 步进电机控制
TIMA1 --> MOTPR_A_PWM
TIMG6 --> MOTOR_B_PWM
TIMG8 --> 编码器1
*/
#define PID_TIM_INST PIT_TIM_G0 // PID控制定时器选择TIMG0
#define PID_TIME 10             // 定时器周期，单位为毫秒
// ======================= 定时器相关宏定义 ======================= //

// ======================= 运动系统参数宏定义 ======================= //
#define TARGET_SPEED 1000                  // 目标速度，单位为 mm/s
#define ONE_LAP_DISTANCE 800 * 2 * 3.14159 // 一圈的行进距离，单位为 mm
// ======================= 运动系统参数宏定义 ======================= //

#include "zf_common_headfile.h"

#endif
