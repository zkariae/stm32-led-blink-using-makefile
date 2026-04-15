/**
 * @file    gpio.h
 * @brief   Driver GPIO — LEDs PD12-PD15 STM32F407 Discovery
 * @author  z_benakka193
 * @version v1.4.6
 */

#ifndef GPIO_H
#define GPIO_H

#include <stdint.h>

/** @defgroup GPIO_Registers Registres GPIO
 *  @{
 */
#define RCC_BASE    0x40023800UL                                        /**< Adresse base RCC */
#define RCC_AHB1ENR (*(volatile uint32_t *)(RCC_BASE + 0x30UL))        /**< AHB1 Enable Register */
#define GPIOD_BASE  0x40020C00UL                                        /**< Adresse base GPIOD */
#define GPIOD_MODER (*(volatile uint32_t *)(GPIOD_BASE + 0x00UL))      /**< Mode Register */
#define GPIOD_ODR   (*(volatile uint32_t *)(GPIOD_BASE + 0x14UL))      /**< Output Data Register */
/** @} */

/** @defgroup GPIO_LEDs Définition des LEDs
 *  @{
 */
#define LED_GREEN   12U /**< LED verte  — PD12 */
#define LED_ORANGE  13U /**< LED orange — PD13 */
#define LED_RED     14U /**< LED rouge  — PD14 */
#define LED_BLUE    15U /**< LED bleue  — PD15 */
/** @} */

/**
 * @brief  Initialiser les GPIOs pour les LEDs PD12-PD15

 * @retval None
 * @note   Active le clock GPIOD et configure PD12-PD15 en sortie
 */
void gpio_init(void);

/**
 * @brief  Allumer une LED
 * @param  pin  Numéro de la broche (LED_GREEN, LED_ORANGE, LED_RED, LED_BLUE)
 * @retval None
 */
void gpio_led_on(uint8_t pin);

/**
 * @brief  Éteindre une LED
 * @param  pin  Numéro de la broche (LED_GREEN, LED_ORANGE, LED_RED, LED_BLUE)
 * @retval None
 */
void gpio_led_off(uint8_t pin);

/**
 * @brief  Inverser l'état d'une LED
 * @param  pin  Numéro de la broche (LED_GREEN, LED_ORANGE, LED_RED, LED_BLUE)
 * @retval None
 */
void gpio_led_toggle(uint8_t pin);

#endif /* GPIO_H */
