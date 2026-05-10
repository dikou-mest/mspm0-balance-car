#ifndef __MW_IMU660RA_H__
#define __MW_IMU660RA_H__

#include "common_typedef.h"
#include "app_system.h"

void mw_imu660ra_init(void);
void mw_imu660ra_update(void);
void mw_imu660ra_get_euler_angles(euler_angle_t *euler_angle);

#endif // __MW_IMU660RA_H__
