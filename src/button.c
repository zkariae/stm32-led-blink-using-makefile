#include "button.h"
#include "systick.h"

/*==============================================================
  Initialisation bouton USER PA0 avec interruption EXTI0
==============================================================*/
void button_init(void)
{
    /* 1. Activer clock GPIOA */
    (*(volatile uint32_t *)(0x40023800UL + 0x30UL)) |= (1UL << 0);

    /* 2. PA0 en entrée */
    GPIOA_MODER &= ~(3UL << 0);

    /* 3. Activer clock SYSCFG */
    RCC_APB2ENR |= (1UL << 14);

    /* 4. Connecter PA0 à EXTI0 */
    SYSCFG_EXTICR1 &= ~(0xFUL << 0);

    /* 5. Activer EXTI0 */
    EXTI_IMR |= (1UL << 0);

    /* 6. Front montant uniquement */
    EXTI_RTSR |= (1UL << 0);
    EXTI_FTSR &= ~(1UL << 0);

    /* 7. Activer IRQ EXTI0 dans NVIC */
    NVIC_ISER0 |= (1UL << EXTI0_IRQn);
}

/*==============================================================
  Lire l'état du bouton
==============================================================*/
uint8_t button_read(void)
{
    return (uint8_t)((GPIOA_IDR >> 0) & 1UL);
}

/*==============================================================
  Handler EXTI0 avec anti-rebond (debounce 200ms)
==============================================================*/
void EXTI0_IRQHandler(void)
{
    if (EXTI_PR & (1UL << 0))
    {
        /* Effacer le flag */
        EXTI_PR |= (1UL << 0);

        /* Anti-rebond : ignorer si < 200ms depuis dernier appui */
        static uint32_t last_tick    = 0;
        uint32_t        current_tick = systick_get_tick();

        if ((current_tick - last_tick) >= 200)
        {
            last_tick = current_tick;
            button_callback();
        }
    }
}
