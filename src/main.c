#include "gpio.h"
#include "systick.h"
#include "uart.h"
#include "button.h"
#include "log.h"

static volatile uint8_t led_speed = 1;

void button_callback(void)
{
    led_speed = (led_speed % 4) + 1;
    LOG_INFO("Button pressed !");
    LOG_DEBUG_INT("Speed = ", led_speed);
}

int main(void)
{
    uint32_t tick  = 0;
    uint32_t delay = 500;

    gpio_init();
    systick_init();
    uart_init(UART_BAUD_115200);
    button_init();

    LOG_INFO("=== STM32F407 LED Blink ===");
    LOG_INFO("Press USER button to change speed");

    while (1)
    {
        delay = 500 / led_speed;

        gpio_led_on(LED_GREEN);
        LOG_DEBUG_INT("GREEN ON tick=", tick);
        delay_ms(delay);
        gpio_led_off(LED_GREEN);
        delay_ms(50);

        gpio_led_on(LED_ORANGE);
        LOG_DEBUG_INT("ORANGE ON tick=", tick);
        delay_ms(delay);
        gpio_led_off(LED_ORANGE);
        delay_ms(50);

        gpio_led_on(LED_RED);
        LOG_DEBUG_INT("RED ON tick=", tick);
        delay_ms(delay);
        gpio_led_off(LED_RED);
        delay_ms(50);

        gpio_led_on(LED_BLUE);
        LOG_DEBUG_INT("BLUE ON tick=", tick);
        delay_ms(delay);
        gpio_led_off(LED_BLUE);
        delay_ms(50);

        tick++;
    }
}
