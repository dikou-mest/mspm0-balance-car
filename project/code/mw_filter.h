#ifndef __MW_FILTER_H__
#define __MW_FILTER_H__

#include "common_typedef.h"

float mw_filter_lowpass(float current_val, float last_val, float alpha);

#endif // __MW_FILTER_H__
