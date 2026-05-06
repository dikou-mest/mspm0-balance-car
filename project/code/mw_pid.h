#ifndef __MW_PID_H__
#define __MW_PID_H__

#include "common_typedef.h"

typedef struct {
    float kp;
    float ki;
    float kd;
    
    float target;
    float current;
    
    float error;
    float last_error;
    float prev_error;
    
    float integral;
    float max_integral;
    
    float out;
    float max_out;
} pid_ctrl_t;

void mw_pid_init(pid_ctrl_t *pid, float kp, float ki, float kd, float max_out, float max_integral);
float mw_pid_calc_pos(pid_ctrl_t *pid, float target, float current);
float mw_pid_calc_inc(pid_ctrl_t *pid, float target, float current);

#endif // __MW_PID_H__
