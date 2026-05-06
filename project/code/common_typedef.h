#ifndef __COMMON_TYPEDEF_H__
#define __COMMON_TYPEDEF_H__

#include "zf_common_headfile.h"

// IMU 三轴数据浮点结构体
typedef struct {
    float x;
    float y;
    float z;
} imu_axis_data_t;

// 欧拉角控制姿态结构体
typedef struct {
    float roll;  // 横滚角 (rad 或 degree，这里建议统一为 degree)
    float pitch; // 俯仰角
    float yaw;   // 偏航角
} euler_angle_t;

// IMU 综合数据结构体
typedef struct {
    imu_axis_data_t acc;     // 解析后的加速度 (g)
    imu_axis_data_t gyro;    // 解析后的角速度 (dps)
    euler_angle_t   angle;   // 解算后的姿态角
} imu_data_t;

#endif // __COMMON_TYPEDEF_H__
