#include "hal_interrupt.h"

// =========================函数前向定义========================= //
void pid_interrupt_callback(unsigned int pin, void *ptr);
// =========================函数前向定义========================= //
void hal_interrupt_init(void)
{
    pit_ms_init(PID_TIM_INST, PID_TIME, pid_interrupt_callback, NULL);
    pit_enable(PID_TIM_INST);
}

void pid_interrupt_callback(unsigned int pin, void *ptr)
{
    static uint8 inter_count = 0;
    static int16_t steer_pwm = 0, angle_pwm = 0;
    key_scanner(); // 按键扫描放在中断回调函数里进行，可以实现更快的按键响应速度

    // =========================云台环========================= //
    if (inter_count % 2 == 0) // PID_TIMEms进行一次速度环, 2*PID_TIMEms进行一次转向环(位置式pid＋相对位置控制)
    {
        g_motor_data.motor_stepper_pwm = (int16_t)mw_pid_calc_pos(&stepper_pid, 0, g_motor_data.error_stepper, 2 * PID_TIME / 1000.00f);
        if (g_motor_data.motor_stepper_pwm >= 0)
            Emm_V5_Pos_Control(0x01, 0, 1000, 10, g_motor_data.motor_stepper_pwm, false, false);
        else if (g_motor_data.motor_stepper_pwm < 0)
            Emm_V5_Pos_Control(0x01, 1, 1000, 10, g_motor_data.motor_stepper_pwm, false, false);
    }
    // =========================云台环========================= //
    if (g_sys_state.motion_enable == 0) // 如果运动未使能，直接返回
    {
        hal_tb6612_set_motor_l(0);
        hal_tb6612_set_motor_r(0);
        return;
    }
    if (inter_count % 2 == 0) // PID_TIMEms进行一次速度环, 2*PID_TIMEms进行一次转向环
    {
        // =========================速度环========================= //
        g_motor_data.target_speed = g_sys_state.go_speed; // 从全局状态中获取目标速度

        int32_t speed1 = hal_encoder_1_get_count();                      // 获取编码器1速度
        int32_t speed2 = hal_encoder_2_get_count();                      // 获取编码器2速度
        g_sys_state.distance += (speed1 + speed2) * 2 * PID_TIME / 2000; // 更新行进距离

        g_motor_data.current_speed1 = mw_filter_lowpass_calc(&speed1_filter, speed1); // 对编码器1速度进行低通滤波
        g_motor_data.current_speed2 = mw_filter_lowpass_calc(&speed2_filter, speed2); // 对编码器2速度进行低通滤波
        g_motor_data.current_speed = (g_motor_data.current_speed1 + g_motor_data.current_speed2) / 2;

        g_motor_data.target_angle = mw_pid_calc_pos(&speed_pid, g_motor_data.target_speed, g_motor_data.current_speed, 2 * PID_TIME / 1000.00f);
        // =========================速度环========================= //

        // =========================转向环========================= //
        g_motor_data.target_steer = 0.0f;                                         // 目标转向角为0，保持直行
        g_motor_data.current_steer = calculate_steer_from_track(hal_track_get()); // 由八路循迹得到当前转向角
        steer_pwm = (int16_t)mw_pid_calc_pos(&steer_pid, g_motor_data.target_steer, g_motor_data.current_steer, 2 * PID_TIME / 1000.00f);

        // =========================转向环========================= //
    }
    if (inter_count % 1 == 0) // PID_TIMEms进行一次直立环
    {
        // =========================直立环========================= //
        mw_imu660ra_get_euler_angles(&g_angle_data);                                           // 获取最新的欧拉角数据
        g_motor_data.current_angle = mw_filter_lowpass_calc(&angle_filter, g_angle_data.roll); // 对roll角进行低通滤波

        angle_pwm = (int16_t)mw_pid_calc_pos(&angle_pid, g_motor_data.target_angle, g_motor_data.current_angle, PID_TIME / 1000.00f);
        g_motor_data.motor_l_pwm = angle_pwm + steer_pwm;
        g_motor_data.motor_r_pwm = angle_pwm - steer_pwm;
        // =========================直立环========================= //

        // =========================电机pwm控制========================= //
        hal_tb6612_set_motor_l(g_motor_data.motor_l_pwm);
        hal_tb6612_set_motor_r(g_motor_data.motor_r_pwm);
        // =========================电机pwm控制========================= //
    }
    inter_count++;
}

void uart2_receive_callback(uint32 state, void *ptr)
{
    // 解包获得步进数据
    // 进行一系列解包操作
    // g_motor_data.error_stepper = 0;
}
