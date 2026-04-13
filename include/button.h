#ifndef BUTTON_H
#define BUTTON_H

#include <stdint.h>

/*==============================================================
  Registres GPIOA — Bouton USER PA0
==============================================================*/
#define GPIOA_BASE       0x40020000UL
#define GPIOA_MODER      (*(volatile uint32_t *)(GPIOA_BASE + 0x00UL))
#define GPIOA_IDR        (*(volatile uint32_t *)(GPIOA_BASE + 0x10UL))

/*==============================================================
  Registres EXTI — External Interrupt
==============================================================*/
#define EXTI_BASE        0x40013C00UL
#define EXTI_IMR         (*(volatile uint32_t *)(EXTI_BASE + 0x00UL))
#define EXTI_RTSR        (*(volatile uint32_t *)(EXTI_BASE + 0x08UL))
#define EXTI_FTSR        (*(volatile uint32_t *)(EXTI_BASE + 0x0CUL))
#define EXTI_PR          (*(volatile uint32_t *)(EXTI_BASE + 0x14UL))

/*==============================================================
  Registres SYSCFG — Sélection source EXTI
==============================================================*/
#define SYSCFG_BASE      0x40013800UL
#define SYSCFG_EXTICR1   (*(volatile uint32_t *)(SYSCFG_BASE + 0x08UL))

/*==============================================================
  Registres RCC
==============================================================*/
#define RCC_APB2ENR      (*(volatile uint32_t *)(0x40023800UL + 0x44UL))

/*==============================================================
  Registres NVIC
==============================================================*/
#define NVIC_ISER0       (*(volatile uint32_t *)0xE000E100UL)

/* EXTI0 = IRQ6 */
#define EXTI0_IRQn       6

/*==============================================================
  Interface publique
==============================================================*/
void button_init(void);
uint8_t button_read(void);

/* Callback appelé dans l'ISR — à implémenter dans main.c */
void button_callback(void);

#endif /* BUTTON_H */
