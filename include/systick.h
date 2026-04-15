/**
 * @file    systick.h
 * @brief   Driver SysTick — Timer 1ms pour STM32F407
 * @author  z_benakka193
 * @version v1.4.6
 */

#ifndef SYSTICK_H
#define SYSTICK_H

#include <stdint.h>

/** @defgroup SYSTICK_Registers Registres SysTick
 *  @{
 */
#define SYSTICK_BASE        0xE000E010UL                                    /**< Adresse base SysTick */
#define SYSTICK_CTRL        (*(volatile uint32_t *)(SYSTICK_BASE + 0x00UL)) /**< Control Register */
#define SYSTICK_LOAD        (*(volatile uint32_t *)(SYSTICK_BASE + 0x04UL)) /**< Reload Register */
#define SYSTICK_VAL         (*(volatile uint32_t *)(SYSTICK_BASE + 0x08UL)) /**< Current Value Register */
#define SYSTICK_CTRL_ENABLE     (1UL << 0) /**< Enable SysTick */
#define SYSTICK_CTRL_TICKINT    (1UL << 1) /**< Enable interrupt */
#define SYSTICK_CTRL_CLKSOURCE  (1UL << 2) /**< Clock source AHB */
#define SYSTEM_CLOCK_HZ         16000000UL /**< Horloge système 16MHz HSI */
#define SYSTICK_LOAD_1MS        (SYSTEM_CLOCK_HZ / 1000UL - 1UL) /**< Reload pour 1ms */
/** @} */

/**
 * @brief  Initialiser le SysTick pour générer une interruption toutes les 1ms

 * @retval None
 * @note   Basé sur HSI 16MHz — reload = 15999
 */
void systick_init(void);

/**
 * @brief  Attendre un délai en millisecondes
 * @param  ms  Nombre de millisecondes à attendre
 * @retval None
 * @note   Fonction bloquante basée sur tick_counter
 */
void delay_ms(uint32_t ms);

/**
 * @brief  Retourner le nombre de ticks depuis le démarrage

 * @retval uint32_t  Nombre de millisecondes écoulées
 */
uint32_t systick_get_tick(void);

/**
 * @brief  Handler d'interruption SysTick — incrémente tick_counter
 * @note   Appelé automatiquement par le hardware toutes les 1ms
 */
void SysTick_Handler(void);

#endif /* SYSTICK_H */
