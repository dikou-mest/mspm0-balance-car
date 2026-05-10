#ifndef HAL_INTERRUPT_H
#define HAL_INTERRUPT_H

#include "common_typedef.h"
#include "hal_encoder.h"
#include "app_config.h"
#include "app_system.h"
 
void hal_interrupt_init(void);

// 串口回调函数声明
void uart2_receive_callback(uint32 state, void *ptr);


#endif
