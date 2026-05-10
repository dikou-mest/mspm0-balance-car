#include "app_system.h"

// 步进电机PID相关结构体
pid_ctrl_t stepper_pid;

// imu660相关结构体
imu_data_t g_imu_data;
euler_angle_t g_angle_data;

// 系统运动控制相关结构体
sys_motor_t g_motor_data;

// 全局系统状态相关结构体
global_state_t g_sys_state = {0};

// 运动控制相关PID结构体
pid_ctrl_t speed_pid;
pid_ctrl_t angle_pid;
pid_ctrl_t steer_pid;

// 低通滤波相关结构体
lowpass_filter_t speed1_filter = {0.6f, 0.0f}; // alpha=0.6, last_val=0.0
lowpass_filter_t speed2_filter = {0.6f, 0.0f}; // alpha=0.6, last_val=0.0
lowpass_filter_t angle_filter = {0.6f, 0.0f};  // alpha=0.6, last_val=0.0

static void app_task1_loop(void)
{
    g_sys_state.go_speed = 0; // 任务1目标速度为0，保持原地站立
}
static void app_task2_loop(void)
{
    g_sys_state.go_speed = 1000;                  // 开始循迹
    if (g_sys_state.distance >= ONE_LAP_DISTANCE) // 圈数大于1圈
    {
        g_sys_state.go_speed = 0; // 停止运动
        hal_led_set(1, 1);        // 任务完成，点亮LED1
        hal_led_set(2, 1);        // 任务完成，点亮LED2
        hal_led_set(3, 1);        // 任务完成，点亮LED3
        hal_buzzer_set(1);        // 任务完成，蜂鸣器响起
    }
}
static void app_task3_loop(void)
{
    g_sys_state.go_speed = 1000;                      // 开始循迹
    if (g_sys_state.distance >= 2 * ONE_LAP_DISTANCE) // 圈数大于2圈
    {
        g_sys_state.go_speed = 0; // 停止运动
        hal_led_set(1, 1);        // 任务完成，点亮LED1
        hal_led_set(2, 1);        // 任务完成，点亮LED2
        hal_led_set(3, 1);        // 任务完成，点亮LED3
        hal_buzzer_set(1);        // 任务完成，蜂鸣器响起
    }
}

void app_system_init(void)
{
    system_delay_ms(200); // 等待系统稳定
    // ============== hal层初始化 ================== //
    hal_encoder_init();
    printf("encoder init success\r\n");
    hal_led_init();
    hal_buzzer_init();
    hal_key_init();
    printf("gpio init success\r\n");
    hal_Emm_V5_Init();
    printf("stepper init success\r\n");
    hal_interrupt_init();
    printf("interrupt init success\r\n");
    hal_tb6612_init();
    printf("tb6612 init success\r\n");
    hal_track_init();
    printf("track init success\r\n");
    hal_tb6612_init();
    printf("tb6612 init success\r\n");
    hal_display_init();
    printf("display init success\r\n");
    hal_uart_init();
    printf("uart init success\r\n");
    // ============== hal层初始化 ================== //

    // ============== mw层初始化 ================== //
    mw_imu660ra_init();
    printf("imu660ra init success\r\n");
    // ============== mw层初始化 ================== //

    // ============== pid数据初始化 ================== //
    mw_pid_init(&stepper_pid, 0.1f, 0.01f, 0.005f, 10000.0f, 1000.0f);

    mw_pid_init(&speed_pid, 0.0f, 0.00f, 0.000f, 0.0f, 0.0f);
    mw_pid_init(&angle_pid, 0.0f, 0.00f, 0.000f, 0.0f, 0.0f);
    mw_pid_init(&steer_pid, 0.0f, 0.00f, 0.000f, 0.0f, 0.0f);
    // ============== pid数据初始化 ================== //
}

void app_system_loop(void)
{
    static uint8_t key1_state = 0, key1_last_state = 0, key2_state = 0, key2_last_state = 0;
    // ============== 按键控制 ================== //
    key1_state = key_get_state(KEY_1);
    key2_state = key_get_state(KEY_2);

    if (key1_state == KEY_LONG_PRESS && key1_last_state != KEY_LONG_PRESS)
    {
        // 切换任务
        g_sys_state.task_num = (g_sys_state.task_num + 1) % 3;
    }
    if (key2_state == KEY_LONG_PRESS && key2_last_state != KEY_LONG_PRESS)
    {

        if (g_sys_state.sys_state == SYS_STATE_STOP)
        {
            switch (g_sys_state.task_num)
            {
            case 0:
                g_sys_state.sys_state = SYS_STATE_TASK1;
                break;
            case 1:
                g_sys_state.sys_state = SYS_STATE_TASK2;
                break;
            case 2:
                g_sys_state.sys_state = SYS_STATE_TASK3;
                break;
            default:
                break;
            }
            g_sys_state.motion_enable = 1; // 停止状态下运动使能关闭,关闭pid计算,清除pid积分(位置式)和输出(增量式)
        }
        else if (g_sys_state.sys_state != SYS_STATE_STOP && g_sys_state.sys_state != SYS_STATE_ERROR)
        {
            g_sys_state.sys_state = SYS_STATE_STOP;
            g_sys_state.motion_enable = 0; // 停止状态下运动使能关闭,关闭pid计算,清除pid积分(位置式)和输出(增量式)
            mw_pid_reset(&speed_pid);
            mw_pid_reset(&angle_pid);
            mw_pid_reset(&steer_pid);
        }
    }

    key1_last_state = key1_state;
    key2_last_state = key2_state;
    // ============== 按键控制 ================== //

    // ============== 菜单显示 ================== //
    hal_menu_display();
    // ============== 菜单显示 ================== //
    switch (g_sys_state.sys_state)
    {
    case SYS_STATE_STOP:
        hal_tb6612_set_motor_l(0);
        hal_tb6612_set_motor_r(0);
        break;

    case SYS_STATE_TASK1:
        // TODO: 任务1处理（平衡站立3秒）
        app_task1_loop();
        break;

    case SYS_STATE_TASK2:
        // TODO: 任务2处理（循迹行进一圈）
        app_task2_loop();
        break;

    case SYS_STATE_TASK3:
        // TODO: 任务3处理（循迹行进二圈）
        app_task3_loop();
        break;

    case SYS_STATE_ERROR:
        hal_tb6612_set_motor_l(0);
        hal_tb6612_set_motor_r(0);
        hal_buzzer_set(1); // 错误状态下蜂鸣器响起
        // TODO: 错误状态处理
        break;

    default:
        break;
    }
    system_delay_ms(5); // 主循环延时，避免过高的CPU占用
}
