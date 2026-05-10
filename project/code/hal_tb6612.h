#ifndef __HAL_TB6612_H__
#define __HAL_TB6612_H__

#include "common_typedef.h"
#include "app_config.h"

void hal_tb6612_init(void);
void hal_tb6612_set_motor_l(int16_t speed);
void hal_tb6612_set_motor_r(int16_t speed);

#endif // __HAL_TB6612_H__
