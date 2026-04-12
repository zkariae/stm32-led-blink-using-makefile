#include "gpio.h"
#include "systick.h"
#include "uart.h"

int main(void)
{
    uint32_t tick = 0;

    gpio_init();
    systick_init();
    uart_init(UART_BAUD_115200);

    uart_send_string("\r\n=== STM32F407 LED Blink ===\r\n");
    uart_send_string("SysTick + UART initialized\r\n\r\n");

    while(1)
    {
        gpio_led_on(LED_GREEN);
        uart_send_string("[");
        uart_send_int(tick);
        uart_send_string("] LED GREEN ON\r\n");
        delay_ms(500);
        gpio_led_off(LED_GREEN);
        delay_ms(100);

        gpio_led_on(LED_ORANGE);
        uart_send_string("[");
        uart_send_int(tick);
        uart_send_string("] LED ORANGE ON\r\n");
        delay_ms(500);
        gpio_led_off(LED_ORANGE);
        delay_ms(100);

        gpio_led_on(LED_RED);
        uart_send_string("[");
        uart_send_int(tick);
        uart_send_string("] LED RED ON\r\n");
        delay_ms(500);
        gpio_led_off(LED_RED);
        delay_ms(100);

        gpio_led_on(LED_BLUE);
        uart_send_string("[");
        uart_send_int(tick);
        uart_send_string("] LED BLUE ON\r\n");
        delay_ms(500);
        gpio_led_off(LED_BLUE);
        delay_ms(100);

        tick++;
    }
}
