#include "debug.h"

void tft180_debug(void)
{
    static uint8 init_flag = 0;
    if (!init_flag)
    {
        tft180_set_dir(TFT180_PORTAIT_180);
        tft180_init();                                // TFT180 初始化
        tft180_set_color(RGB565_WHITE, RGB565_BLACK); // 设置字体颜色为白色 背景颜色为黑色
        tft180_clear();
        tft180_show_string(0, 0, "TFT180 Debug");
    }
}

void gpio_debug(void)
{
    static uint8 init_flag = 0;
    if (!init_flag)
    {
        gpio_init(LED1_PIN, GPO, GPIO_LOW, GPO_PUSH_PULL);
        gpio_init(LED2_PIN, GPO, GPIO_LOW, GPO_PUSH_PULL);
        gpio_init(LED3_PIN, GPO, GPIO_LOW, GPO_PUSH_PULL);

        gpio_init(BEE_PIN, GPO, GPIO_HIGH, GPO_PUSH_PULL);

        key_init(20);
        init_flag = 1;
    }

    gpio_set_level(BEE_PIN, GPIO_LOW);
    system_delay_ms(10);
    gpio_set_level(BEE_PIN, GPIO_HIGH);

    system_delay_ms(10);
}

void imu660ra_debug(void)
{
    static uint8 init_flag = 0;
    if (!init_flag)
    {
        imu660ra_init();
        init_flag = 1;
    }

    imu660ra_get_acc();  // 获取 IMU660RA 加速度计数据
    imu660ra_get_gyro(); // 获取 IMU660RA 陀螺仪数据
    float groy_x = imu660ra_gyro_transition(imu660ra_gyro_x);
    float groy_y = imu660ra_gyro_transition(imu660ra_gyro_y);
    float groy_z = imu660ra_gyro_transition(imu660ra_gyro_z);
    float acc_x = imu660ra_acc_transition(imu660ra_acc_x);
    float acc_y = imu660ra_acc_transition(imu660ra_acc_y);
    float acc_z = imu660ra_acc_transition(imu660ra_acc_z);

    printf("groy_x: %f groy_y: %f groy_z: %f\r\n", groy_x, groy_y, groy_z);
    printf("acc_x: %f acc_y: %f acc_z: %f\r\n", acc_x, acc_y, acc_z);
}

void Emm_V5_debug(void)
{
    static uint8 init_flag = 0;
    if (!init_flag)
    {
        hal_Emm_V5_Init();

        mw_pid_init(&stepper_pid, 10.0f, 0.5f, 1.0f, 10000.0f, 2000.0f);
        init_flag = 1;
    }
    // 现象:电机顺时针旋转两圈
    Emm_V5_Pos_Control(0x01, 0, 1000, 10, 6400, false, false);

    system_delay_ms(5000);
}
