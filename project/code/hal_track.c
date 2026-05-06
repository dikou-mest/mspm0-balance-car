#include "hal_track.h"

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
