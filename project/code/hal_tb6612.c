#include "hal_tb6612.h"

void hal_tb6612_init(void)
{
    gpio_init(MOTOR_A_IN1_PIN, GPO, GPIO_LOW, GPO_PUSH_PULL);
    gpio_init(MOTOR_A_IN2_PIN, GPO, GPIO_LOW, GPO_PUSH_PULL);
    pwm_init(MOTOR_A_PWM_CH, 10000, 0);

    gpio_init(MOTOR_B_IN1_PIN, GPO, GPIO_LOW, GPO_PUSH_PULL);
    gpio_init(MOTOR_B_IN2_PIN, GPO, GPIO_LOW, GPO_PUSH_PULL);
    pwm_init(MOTOR_B_PWM_CH, 10000, 0);
}

void hal_tb6612_set_motor_l(int16_t duty)
{
    if (duty >= 0)
    {
        gpio_set_level(MOTOR_A_IN1_PIN, GPIO_HIGH);
        gpio_set_level(MOTOR_A_IN2_PIN, GPIO_LOW);
        pwm_set_duty(MOTOR_A_PWM_CH, duty);
    }
    else
    {
        gpio_set_level(MOTOR_A_IN1_PIN, GPIO_LOW);
        gpio_set_level(MOTOR_A_IN2_PIN, GPIO_HIGH);
        pwm_set_duty(MOTOR_A_PWM_CH, -duty);
    }
}

void hal_tb6612_set_motor_r(int16_t duty)
{
    if (duty >= 0)
    {
        gpio_set_level(MOTOR_B_IN1_PIN, GPIO_HIGH);
        gpio_set_level(MOTOR_B_IN2_PIN, GPIO_LOW);
        pwm_set_duty(MOTOR_B_PWM_CH, duty);
    }
    else
    {
        gpio_set_level(MOTOR_B_IN1_PIN, GPIO_LOW);
        gpio_set_level(MOTOR_B_IN2_PIN, GPIO_HIGH);
        pwm_set_duty(MOTOR_B_PWM_CH, -duty);
    }
}

