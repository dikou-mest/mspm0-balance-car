#include "mw_pid.h"

void mw_pid_init(pid_ctrl_t *pid, float kp, float ki, float kd, float max_out, float max_integral)
{
    pid->kp = kp;
    pid->ki = ki;
    pid->kd = kd;
    pid->target = 0.0f;
    pid->current = 0.0f;
    pid->error = 0.0f;
    pid->last_error = 0.0f;
    pid->prev_error = 0.0f;
    pid->integral = 0.0f;
    pid->max_integral = max_integral;
    pid->out = 0.0f;
    pid->max_out = max_out;
}

float mw_pid_calc_pos(pid_ctrl_t *pid, float target, float current, float dt)
{
    pid->target = target;
    pid->current = current;
    pid->error = pid->target - pid->current;

    pid->integral += pid->error;
    if (pid->integral > pid->max_integral)
        pid->integral = pid->max_integral;
    else if (pid->integral < -pid->max_integral)
        pid->integral = -pid->max_integral;

    pid->out = pid->kp * pid->error + pid->ki * pid->integral * dt + pid->kd * (pid->error - pid->last_error) / dt;
    pid->last_error = pid->error;

    if (pid->out > pid->max_out)
        pid->out = pid->max_out;
    else if (pid->out < -pid->max_out)
        pid->out = -pid->max_out;

    return pid->out;
}

float mw_pid_calc_inc(pid_ctrl_t *pid, float target, float current, float dt)
{
    pid->target = target;
    pid->current = current;
    pid->error = pid->target - pid->current;

    float p_out = pid->kp * (pid->error - pid->last_error);
    float i_out = pid->ki * pid->error * dt;
    float d_out = pid->kd * (pid->error - 2.0f * pid->last_error + pid->prev_error) / dt;

    pid->out += p_out + i_out + d_out;

    pid->prev_error = pid->last_error;
    pid->last_error = pid->error;

    if (pid->out > pid->max_out)
        pid->out = pid->max_out;
    else if (pid->out < -pid->max_out)
        pid->out = -pid->max_out;

    return pid->out;
}

void mw_pid_reset(pid_ctrl_t *pid)
{
    pid->integral = 0.0f;
    pid->out = 0.0f;
}
