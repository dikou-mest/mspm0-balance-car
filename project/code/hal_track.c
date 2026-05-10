#include "hal_track.h"

static const int8_t track_weights[8] = {-35, -25, -15, -5, 5, 15, 25, 35};

void hal_track_init(void)
{
    gpio_init(TRACK_PIN_1, GPI, GPIO_LOW, GPI_FLOATING_IN);
    gpio_init(TRACK_PIN_2, GPI, GPIO_LOW, GPI_FLOATING_IN);
    gpio_init(TRACK_PIN_3, GPI, GPIO_LOW, GPI_FLOATING_IN);
    gpio_init(TRACK_PIN_4, GPI, GPIO_LOW, GPI_FLOATING_IN);
    gpio_init(TRACK_PIN_5, GPI, GPIO_LOW, GPI_FLOATING_IN);
    gpio_init(TRACK_PIN_6, GPI, GPIO_LOW, GPI_FLOATING_IN);
    gpio_init(TRACK_PIN_7, GPI, GPIO_LOW, GPI_FLOATING_IN);
    gpio_init(TRACK_PIN_8, GPI, GPIO_LOW, GPI_FLOATING_IN);
}

uint8 hal_track_get(void)
{
    uint8 return_value = 0b00000000;
    return_value |= gpio_get_level(TRACK_PIN_1) << 7; // 假设 TRACK_PIN_1 是最高位
    return_value |= gpio_get_level(TRACK_PIN_2) << 6;
    return_value |= gpio_get_level(TRACK_PIN_3) << 5;
    return_value |= gpio_get_level(TRACK_PIN_4) << 4;
    return_value |= gpio_get_level(TRACK_PIN_5) << 3;
    return_value |= gpio_get_level(TRACK_PIN_6) << 2;
    return_value |= gpio_get_level(TRACK_PIN_7) << 1;
    return_value |= gpio_get_level(TRACK_PIN_8);
    return return_value;
}

int16_t calculate_steer_from_track(uint8_t track_data)
{
    int16_t sum_weight = 0;
    uint8_t count = 0;

    // 遍历8个传感器
    for (uint8_t i = 0; i < 8; i++)
    {
        // 检查第 i 个传感器是否检测到黑线 (假设1为检测到)
        if (track_data & (1 << i))
        {
            sum_weight += track_weights[i];
            count++;
        }
    }

    // 如果没有检测到任何黑线，保持上一次的值或返回0（取决于策略）
    if (count == 0)
    {
        return g_motor_data.current_steer; // 保持上次值，防止突变
    }

    // 计算平均偏差
    return (int16_t)(sum_weight / count);
}
