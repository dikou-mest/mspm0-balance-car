#include "mw_filter.h"

float mw_filter_lowpass(float current_val, float last_val, float alpha) {
    if (alpha > 1.0f) alpha = 1.0f;
    if (alpha < 0.0f) alpha = 0.0f;
    return alpha * current_val + (1.0f - alpha) * last_val;
}
