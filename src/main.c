#include "gpio.h"
#include "systick.h"
#include <stdint.h>

int main(void)
{
    /* Désactiver FPU lazy stacking en premier */
    (*(volatile uint32_t *)0xE000EF34UL) = 0x00000000UL;

    gpio_init();
    systick_init();

    while(1)
    {
        gpio_led_on(LED_GREEN);
        delay_ms(500);
        gpio_led_off(LED_GREEN);
        delay_ms(100);

        gpio_led_on(LED_ORANGE);
        delay_ms(500);
        gpio_led_off(LED_ORANGE);
        delay_ms(100);

        gpio_led_on(LED_RED);
        delay_ms(500);
        gpio_led_off(LED_RED);
        delay_ms(100);

        gpio_led_on(LED_BLUE);
        delay_ms(500);
        gpio_led_off(LED_BLUE);
        delay_ms(100);
    }
}
