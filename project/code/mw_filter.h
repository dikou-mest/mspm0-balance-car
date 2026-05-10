#ifndef __MW_FILTER_H__
#define __MW_FILTER_H__

#include "common_typedef.h"

float mw_filter_lowpass_calc(lowpass_filter_t *filter, float current_val);

#endif // __MW_FILTER_H__
