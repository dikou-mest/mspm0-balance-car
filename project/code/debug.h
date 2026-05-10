#ifndef DEBUG_H
#define DEBUG_H

#include "hal_encoder.h"
#include "hal_gpio.h"
#include "hal_interrupt.h"
#include "hal_stepper.h"
#include "hal_tb6612.h"
#include "hal_track.h"
#include "mw_filter.h"
#include "mw_imu660ra.h"
#include "mw_pid.h"
#include "app_config.h"
#include "app_system.h"

void tft180_debug(void);

void gpio_debug(void);

void imu660ra_debug(void);

void Emm_V5_debug(void);

#endif
