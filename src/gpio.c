#include "gpio.h"

void gpio_init(void)
{
    /* Enable GPIOD clock (bit 3 of AHB1ENR) */
    RCC_AHB1ENR |= (1UL << 3);

    /* Set PD12, PD13, PD14, PD15 as output (MODER = 01) */
    GPIOD_MODER &= ~((3UL << (LED_GREEN  * 2)) |
                     (3UL << (LED_ORANGE * 2)) |
                     (3UL << (LED_RED    * 2)) |
                     (3UL << (LED_BLUE   * 2)));

    GPIOD_MODER |=  ((1UL << (LED_GREEN  * 2)) |
                     (1UL << (LED_ORANGE * 2)) |
                     (1UL << (LED_RED    * 2)) |
                     (1UL << (LED_BLUE   * 2)));
}

void gpio_led_on(uint8_t pin)
{
    GPIOD_ODR |= (1UL << pin);
}

void gpio_led_off(uint8_t pin)
{
    GPIOD_ODR &= ~(1UL << pin);
}

void gpio_led_toggle(uint8_t pin)
{
    GPIOD_ODR ^= (1UL << pin);
}
