#ifndef __MW_IMU660RA_H__
#define __MW_IMU660RA_H__

#include "common_typedef.h"

extern imu_data_t g_imu_data; // 全局IMU姿态与传感器数据

void mw_imu660ra_init(void);
void mw_imu660ra_update(void);
void mw_imu660ra_get_euler_angles(euler_angle_t *euler_angle);

#endif // __MW_IMU660RA_H__
