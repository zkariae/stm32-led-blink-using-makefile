#include "gpio.h"
#include "systick.h"
#include "uart.h"
#include "button.h"

/* Compteur de pressions bouton */
static volatile uint8_t button_press_count = 0;
static volatile uint8_t led_speed = 1;

/*==============================================================
  Callback bouton — appelé dans l'ISR EXTI0
==============================================================*/
void button_callback(void)
{
    button_press_count++;
    led_speed = (led_speed % 4) + 1;  /* Cycle 1→2→3→4→1 */

    uart_send_string("[BTN] Button pressed ! Speed = ");
    uart_send_int(led_speed);
    uart_send_string("\r\n");
}

int main(void)
{
    uint32_t tick = 0;
    uint32_t delay = 500;

    gpio_init();
    systick_init();
    uart_init(UART_BAUD_115200);
    button_init();

    uart_send_string("\r\n=== STM32F407 LED Blink ===\r\n");
    uart_send_string("Press USER button to change LED speed\r\n\r\n");

    while(1)
    {
        /* Délai basé sur la vitesse */
        delay = 500 / led_speed;

        gpio_led_on(LED_GREEN);
        uart_send_string("[");
        uart_send_int(tick);
        uart_send_string("] GREEN ON (speed=");
        uart_send_int(led_speed);
        uart_send_string(")\r\n");
        delay_ms(delay);
        gpio_led_off(LED_GREEN);
        delay_ms(50);

        gpio_led_on(LED_ORANGE);
        delay_ms(delay);
        gpio_led_off(LED_ORANGE);
        delay_ms(50);

        gpio_led_on(LED_RED);
        delay_ms(delay);
        gpio_led_off(LED_RED);
        delay_ms(50);

        gpio_led_on(LED_BLUE);
        delay_ms(delay);
        gpio_led_off(LED_BLUE);
        delay_ms(50);

        tick++;
    }
}
