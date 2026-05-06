#include "hal_gpio.h"

void hal_buzzer_init(void)
{
    gpio_init(BEE_PIN, GPO, GPIO_HIGH, GPO_PUSH_PULL);
}

void hal_buzzer_set(uint8_t state)
{
    gpio_set_level(BEE_PIN, state ? GPIO_LOW : GPIO_HIGH);
}

void hal_laser_init(void)
{
    gpio_init(LASER_PIN, GPO, GPIO_LOW, GPO_PUSH_PULL);
}

void hal_laser_set(uint8_t state)
{
    gpio_set_level(LASER_PIN, state ? GPIO_HIGH : GPIO_LOW);
}

void hal_led_init(void)
{
    gpio_init(LED1_PIN, GPO, GPIO_LOW, GPO_PUSH_PULL);
    gpio_init(LED2_PIN, GPO, GPIO_LOW, GPO_PUSH_PULL);
    gpio_init(LED3_PIN, GPO, GPIO_LOW, GPO_PUSH_PULL);
}

void hal_led_set(uint8_t led_id, uint8_t state)
{
    gpio_pin_enum pin = LED1_PIN;
    if (led_id == 2)
        pin = LED2_PIN;
    if (led_id == 3)
        pin = LED3_PIN;
    gpio_set_level(pin, state ? GPIO_HIGH : GPIO_LOW);
}

void hal_led_toggle(uint8_t led_id)
{
    gpio_pin_enum pin = LED1_PIN;
    if (led_id == 2)
        pin = LED2_PIN;
    if (led_id == 3)
        pin = LED3_PIN;
    gpio_toggle_level(pin);
}
