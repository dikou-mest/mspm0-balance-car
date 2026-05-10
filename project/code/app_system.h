#ifndef __APP_SYSTEM_H__
#define __APP_SYSTEM_H__

#include "common_typedef.h"
#include "hal_encoder.h"
#include "hal_gpio.h"
#include "hal_uart.h"
#include "hal_interrupt.h"
#include "hal_stepper.h"
#include "hal_tb6612.h"
#include "hal_track.h"
#include "hal_display.h"
#include "mw_filter.h"
#include "mw_imu660ra.h"
#include "mw_pid.h"
#include "app_config.h"

void app_system_init(void);
void app_system_loop(void);

// =============== 结构体 ================= //
extern pid_ctrl_t stepper_pid;

// imu660相关结构体
extern imu_data_t g_imu_data;
extern euler_angle_t g_angle_data;

// 系统运动控制相关结构体
extern sys_motor_t g_motor_data;

// 全局系统状态相关结构体
extern global_state_t g_sys_state;

// 运动控制相关PID结构体
extern pid_ctrl_t speed_pid;
extern pid_ctrl_t angle_pid;
extern pid_ctrl_t steer_pid;

// 低通滤波相关结构体
extern lowpass_filter_t speed1_filter;
extern lowpass_filter_t speed2_filter;
extern lowpass_filter_t angle_filter;
// =============== 结构体 ================= //

#endif // __APP_SYSTEM_H__
