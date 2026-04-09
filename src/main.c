#include "gpio.h"

/* Simple blocking delay */
static void delay(volatile uint32_t count)
{
    while (count--);
}

int main(void)
{
    /* Initialize GPIO for LEDs */
    gpio_init();

    while (1)
    {
        gpio_led_on(LED_GREEN);
        delay(500000UL);
        gpio_led_off(LED_GREEN);

        gpio_led_on(LED_ORANGE);
        delay(500000UL);
        gpio_led_off(LED_ORANGE);

        gpio_led_on(LED_RED);
        delay(500000UL);
        gpio_led_off(LED_RED);

        gpio_led_on(LED_BLUE);
        delay(500000UL);
        gpio_led_off(LED_BLUE);
    }

    return 0;
}
