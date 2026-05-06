#include "app_system.h"
#include "hal_track.h"
#include "hal_tb6612.h"
#include "mw_pid.h"
#include "mw_filter.h"
#include "hal_gpio.h"

pid_ctrl_t speed_pid_l;
pid_ctrl_t speed_pid_r;

void app_system_init(void)
{
    hal_led_init();
    hal_buzzer_init();
    hal_laser_init();
    hal_track_init();
    hal_tb6612_init();

    mw_pid_init(&speed_pid_l, 10.0f, 0.5f, 1.0f, 10000.0f, 2000.0f);
    mw_pid_init(&speed_pid_r, 10.0f, 0.5f, 1.0f, 10000.0f, 2000.0f);
}

void app_system_loop(void)
{

    hal_led_toggle(1);

    // Example usage of TB6612
    hal_tb6612_set_motor_l(5000);
    hal_tb6612_set_motor_r(5000);

    system_delay_ms(10);
}
