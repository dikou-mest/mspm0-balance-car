#ifndef __COMMON_TYPEDEF_H__
#define __COMMON_TYPEDEF_H__

#include "zf_common_headfile.h"

// =============== 滤波器结构体 ================== //
typedef struct
{
    float last_val;
    float alpha;
} lowpass_filter_t;
// =============== 滤波器结构体 ================== //

// =============== pid 运算结构体 ================== //
typedef struct
{
    float kp;
    float ki;
    float kd;

    float target;
    float current;

    float error;
    float last_error;
    float prev_error;

    float integral;
    float max_integral;

    float out;
    float max_out;
} pid_ctrl_t;
// =============== pid 运算结构体 ================== //

// =============== 姿态结构体 ================== //
// IMU 三轴数据浮点结构体
typedef struct
{
    float x;
    float y;
    float z;
} imu_axis_data_t;

// 欧拉角控制姿态结构体
typedef struct
{
    float roll;  // 横滚角 (角度统一为 degree)
    float pitch; // 俯仰角
    float yaw;   // 偏航角
} euler_angle_t;

// IMU 综合数据结构体
typedef struct
{
    imu_axis_data_t acc;  // 解析后的加速度 (g)
    imu_axis_data_t gyro; // 解析后的角速度 (dps)
    euler_angle_t angle;  // 解算后的姿态角
} imu_data_t;
// =============== 姿态结构体 ================== //

// =============== 电机数据结构体 ================== //
typedef struct
{
    // 直立环所需数据(角度使用roll角进行控制)
    float current_angle; // 当前IMU数据
    float target_angle;  // 目标IMU数据

    // 编码器数据
    int32_t current_speed1; // 当前左轮速度数据
    int32_t current_speed2; // 当前右轮速度数据
    int32_t current_speed;  // 当前整体速度数据

    int32_t target_speed; // 目标整体速度数据

    // 八路循迹所需数据
    float current_steer; // 当前转向数据
    float target_steer;  // 目标转向数据

    int16_t motor_l_pwm; // 左轮电机PWM数据
    int16_t motor_r_pwm; // 右轮电机PWM数据

    // 步进电机使用位置式，发送相对位置控制命令
    int16_t error_stepper; // 步进电机需转动数据
    int16_t motor_stepper_pwm; // 步进电机输出脉冲数据

} sys_motor_t;
// =============== 电机数据结构体 ================== //

// =============== 全局状态结构体 ================== //
typedef enum
{
    SYS_STATE_STOP = 0,
    SYS_STATE_TASK1,
    SYS_STATE_TASK2,
    SYS_STATE_TASK3,
    SYS_STATE_ERROR,
} sys_state_t;

typedef struct
{
    sys_state_t sys_state;

    uint8_t motion_enable; // 运动使能标志位

    uint8_t task_num; // 当前任务编号

    int32_t go_speed; // 目标行进速度

    int32_t distance; // 行进距离
} global_state_t;
// =============== 全局状态结构体 ================== //

#endif // __COMMON_TYPEDEF_H__
