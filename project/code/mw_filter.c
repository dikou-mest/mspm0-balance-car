#include "mw_filter.h"

float mw_filter_lowpass_calc(lowpass_filter_t *filter, float current_val)
{
    filter->last_val = filter->alpha * current_val + (1.0f - filter->alpha) * filter->last_val;
    return filter->last_val;
}