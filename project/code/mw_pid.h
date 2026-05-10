#ifndef __MW_PID_H__
#define __MW_PID_H__

#include "common_typedef.h"
#include "app_config.h"

void mw_pid_init(pid_ctrl_t *pid, float kp, float ki, float kd, float max_out, float max_integral);
float mw_pid_calc_pos(pid_ctrl_t *pid, float target, float current ,float dt);
float mw_pid_calc_inc(pid_ctrl_t *pid, float target, float current ,float dt);
void mw_pid_reset(pid_ctrl_t *pid);

#endif // __MW_PID_H__
