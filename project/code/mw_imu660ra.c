#include "mw_imu660ra.h"
#include "zf_device_imu660ra.h" // 根据实际情况可能需要引入驱动库对应的硬件库，确保imu660ra_等函数存在
#include <math.h>

imu_data_t g_imu_data;

// Madgwick或Mahony滤波参数
#define Kp 2.0f         // proportional gain governs rate of convergence to accelerometer/magnetometer
#define Ki 0.005f       // integral gain governs rate of convergence of gyroscope biases
#define halfT 0.005f    // half the sample period (5ms 如果更新频率是100Hz)

float q0 = 1.0f, q1 = 0.0f, q2 = 0.0f, q3 = 0.0f;    // quaternion elements representing the estimated orientation
float exInt = 0.0f, eyInt = 0.0f, ezInt = 0.0f;        // scaled integral error

static void IMU_MahonyAHRSupdateIMU(float gx, float gy, float gz, float ax, float ay, float az)
{
    float norm;
    float vx, vy, vz;
    float ex, ey, ez;

    // Normalise accelerometer measurement
    norm = sqrt(ax * ax + ay * ay + az * az);
    if(norm == 0.0f) return; // handle NaN
    norm = 1.0f / norm;
    ax *= norm;
    ay *= norm;
    az *= norm;

    // Estimated direction of gravity
    vx = 2.0f * (q1 * q3 - q0 * q2);
    vy = 2.0f * (q0 * q1 + q2 * q3);
    vz = q0 * q0 - q1 * q1 - q2 * q2 + q3 * q3;

    // Error is cross product between estimated direction and measured direction of gravity
    ex = (ay * vz - az * vy);
    ey = (az * vx - ax * vz);
    ez = (ax * vy - ay * vx);

    // Compute and apply integral feedback if enabled
    if(Ki > 0.0f) {
        exInt += ex * Ki;  
        eyInt += ey * Ki;
        ezInt += ez * Ki;
        // apply integral feedback
        gx += exInt;
        gy += eyInt;
        gz += ezInt;
    }

    // Apply proportional feedback
    gx += ex * Kp;
    gy += ey * Kp;
    gz += ez * Kp;

    // Integrate rate of change of quaternion
    gx *= halfT;
    gy *= halfT;
    gz *= halfT;

    float qa = q0;
    float qb = q1;
    float qc = q2;

    q0 += (-qb * gx - qc * gy - q3 * gz);
    q1 += (qa * gx + qc * gz - q3 * gy);
    q2 += (qa * gy - qb * gz + q3 * gx);
    q3 += (qa * gz + qb * gy - qc * gx);

    // Normalise quaternion
    norm = sqrt(q0 * q0 + q1 * q1 + q2 * q2 + q3 * q3);
    norm = 1.0f / norm;
    q0 *= norm;
    q1 *= norm;
    q2 *= norm;
    q3 *= norm;
}

void mw_imu660ra_init(void)
{
    imu660ra_init();
    
    // 初始化姿态零点
    q0 = 1.0f; q1 = 0.0f; q2 = 0.0f; q3 = 0.0f;
    exInt = 0.0f; eyInt = 0.0f; ezInt = 0.0f;
}

void mw_imu660ra_update(void)
{
    // 1. 获取底层传感器数据
    imu660ra_get_acc();
    imu660ra_get_gyro();

    // 2. 将16位原生数据转换为真实单位(g 和 dps/弧度)
    // 根据底层配置确定 transition 的乘系数，假设转化后加速度单位为g，角速度为dps
    g_imu_data.acc.x = imu660ra_acc_transition(imu660ra_acc_x);
    g_imu_data.acc.y = imu660ra_acc_transition(imu660ra_acc_y);
    g_imu_data.acc.z = imu660ra_acc_transition(imu660ra_acc_z);
    
    g_imu_data.gyro.x = imu660ra_gyro_transition(imu660ra_gyro_x);
    g_imu_data.gyro.y = imu660ra_gyro_transition(imu660ra_gyro_y);
    g_imu_data.gyro.z = imu660ra_gyro_transition(imu660ra_gyro_z);

    // 3. 将陀螺仪数据转换为弧度制进行四元数姿态解算 (1 dps = 0.0174533 rad/s)
    float gx_rad = g_imu_data.gyro.x * 0.0174533f;
    float gy_rad = g_imu_data.gyro.y * 0.0174533f;
    float gz_rad = g_imu_data.gyro.z * 0.0174533f;

    // 4. 调用Mahony解算姿态
    IMU_MahonyAHRSupdateIMU(gx_rad, gy_rad, gz_rad, g_imu_data.acc.x, g_imu_data.acc.y, g_imu_data.acc.z);

    // 5. 欧拉角转换 (单位转化为度)
    g_imu_data.angle.pitch = asin(2.0f * (q0 * q2 - q1 * q3)) * 57.2957795f;
    g_imu_data.angle.roll  = atan2(2.0f * (q0 * q1 + q2 * q3), 1.0f - 2.0f * (q1 * q1 + q2 * q2)) * 57.2957795f;
    g_imu_data.angle.yaw   = atan2(2.0f * (q0 * q3 + q1 * q2), 1.0f - 2.0f * (q2 * q2 + q3 * q3)) * 57.2957795f;
}

void mw_imu660ra_get_euler_angles(euler_angle_t *euler_angle)
{
    if(euler_angle != NULL) {
        euler_angle->pitch = g_imu_data.angle.pitch;
        euler_angle->roll  = g_imu_data.angle.roll;
        euler_angle->yaw   = g_imu_data.angle.yaw;
    }
}
