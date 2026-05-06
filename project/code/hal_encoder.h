#ifndef __HAL_ENCODER_H__
#define __HAL_ENCODER_H__

#include "common_typedef.h"
#include "app_config.h"

// 包含TI的Driverlib驱动库
#include "ti_msp_dl_config.h"

// 可根据实际引脚映射和使用的定时器修改宏定义
// 注：MSPM0G3507 没有 TIMG1，对应类似定时器有 TIMG0, TIMG6, TIMG7, TIMG8, TIMG12

void hal_encoder_init(void);
int32_t hal_encoder_1_get_count(void);
int32_t hal_encoder_2_get_count(void);

#endif // __HAL_ENCODER_H__
