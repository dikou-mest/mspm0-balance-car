#ifndef __HAL_TRACK_H__
#define __HAL_TRACK_H__

#include "common_typedef.h"
#include "app_config.h"
#include "app_system.h"

void hal_track_init(void);

uint8 hal_track_get(void);

int16_t calculate_steer_from_track(uint8_t track_data);

#endif // __HAL_TRACK_H__
