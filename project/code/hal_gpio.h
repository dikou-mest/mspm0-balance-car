#ifndef HAL_GPIO_H
#define HAL_GPIO_H

#include "common_typedef.h"
#include "app_config.h"

void hal_buzzer_init(void);
void hal_buzzer_set(uint8_t state);

void hal_laser_init(void);
void hal_laser_set(uint8_t state);

void hal_led_init(void);
void hal_led_set(uint8_t led_id, uint8_t state);
void hal_led_toggle(uint8_t led_id);

#endif // HAL_GPIO_H
