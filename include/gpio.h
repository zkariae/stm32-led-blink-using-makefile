#ifndef GPIO_H
#define GPIO_H

#include <stdint.h>

/* Base addresses STM32F407 */
#define PERIPH_BASE       0x40000000UL
#define AHB1PERIPH_BASE   (PERIPH_BASE + 0x00020000UL)
#define RCC_BASE          (AHB1PERIPH_BASE + 0x3800UL)
#define GPIOD_BASE        (AHB1PERIPH_BASE + 0x0C00UL)

/* RCC register */
#define RCC_AHB1ENR  (*(volatile uint32_t *)(RCC_BASE + 0x30UL))

/* GPIOD registers */
#define GPIOD_MODER  (*(volatile uint32_t *)(GPIOD_BASE + 0x00UL))
#define GPIOD_ODR    (*(volatile uint32_t *)(GPIOD_BASE + 0x14UL))

/* LED pins on STM32F407 Discovery */
#define LED_GREEN   12   /* PD12 */
#define LED_ORANGE  13   /* PD13 */
#define LED_RED     14   /* PD14 */
#define LED_BLUE    15   /* PD15 */

/* Function prototypes */
void gpio_init(void);
void gpio_led_on(uint8_t pin);
void gpio_led_off(uint8_t pin);
void gpio_led_toggle(uint8_t pin);

#endif /* GPIO_H */
