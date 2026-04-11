# 7. Driver GPIO bare-metal

## Architecture des registres STM32F407
Bus AHB1 (0x40020000)
├── GPIOA : 0x40020000
├── GPIOB : 0x40020400
├── GPIOC : 0x40020800
├── GPIOD : 0x40020C00  ← Notre cible (LEDs PD12-PD15)
├── GPIOE : 0x40021000
└── ...
RCC (Reset and Clock Control) : 0x40023800
└── AHB1ENR : 0x40023830  ← Active les clocks GPIO

## Registres utilisés

### RCC_AHB1ENR (0x40023830)

Active le clock de chaque port GPIO :
Bit 0 : GPIOAEN  → clock GPIOA
Bit 1 : GPIOBEN  → clock GPIOB
Bit 2 : GPIOCEN  → clock GPIOC
Bit 3 : GPIODEN  → clock GPIOD  ← On active ce bit
Bit 4 : GPIOEEN  → clock GPIOE
...

### GPIOD_MODER (0x40020C00)

Configure le mode de chaque pin (2 bits par pin) :
00 = Input (reset state)
01 = Output          ← On veut ce mode pour PD12-PD15
10 = Alternate function
11 = Analog
Bits 31-30 : PD15 mode
Bits 29-28 : PD14 mode
Bits 27-26 : PD13 mode
Bits 25-24 : PD12 mode

Valeur `0x55000000` pour PD12-PD15 en sortie :
0101 0101 0000 0000 0000 0000 0000 0000
│││└─ PD12 = 01 (output)
││└── PD13 = 01 (output)
│└─── PD14 = 01 (output)
└──── PD15 = 01 (output)

### GPIOD_ODR (0x40020C14)

Output Data Register — contrôle l'état des pins :
Bit 12 : PD12 → 1 = LED verte  ON,  0 = OFF
Bit 13 : PD13 → 1 = LED orange ON,  0 = OFF
Bit 14 : PD14 → 1 = LED rouge  ON,  0 = OFF
Bit 15 : PD15 → 1 = LED bleue  ON,  0 = OFF

## include/gpio.h

```c
#ifndef GPIO_H
#define GPIO_H

#include <stdint.h>

/* Adresses de base */
#define RCC_BASE     0x40023800UL
#define GPIOD_BASE   0x40020C00UL

/* Registres via pointeurs volatiles */
#define RCC_AHB1ENR  (*(volatile uint32_t *)(RCC_BASE  + 0x30UL))
#define GPIOD_MODER  (*(volatile uint32_t *)(GPIOD_BASE + 0x00UL))
#define GPIOD_ODR    (*(volatile uint32_t *)(GPIOD_BASE + 0x14UL))

/* LEDs de la carte STM32F407 Discovery */
#define LED_GREEN    12U   /* PD12 */
#define LED_ORANGE   13U   /* PD13 */
#define LED_RED      14U   /* PD14 */
#define LED_BLUE     15U   /* PD15 */

/* Prototypes */
void gpio_init(void);
void gpio_led_on(uint8_t pin);
void gpio_led_off(uint8_t pin);
void gpio_led_toggle(uint8_t pin);

#endif /* GPIO_H */
```

> **Pourquoi `volatile` ?**
> Sans `volatile`, le compilateur peut optimiser et ne pas
> générer l'accès mémoire réel. `volatile` force le compilateur
> à toujours lire/écrire en mémoire.

## src/gpio.c

```c
#include "gpio.h"

void gpio_init(void)
{
    /* Activer le clock GPIOD (bit 3) */
    RCC_AHB1ENR |= (1UL << 3);
    RCC_AHB1ENR |= (1UL << 3);   /* Double lecture pour stabilisation */

    /* Configurer PD12-PD15 en sortie (01) */
    GPIOD_MODER &= ~(0xFF000000UL);  /* Clear bits 24-31 */
    GPIOD_MODER |=  (0x55000000UL);  /* Set output mode */
}

void gpio_led_on(uint8_t pin)
{
    GPIOD_ODR |= (1UL << pin);
}

void gpio_led_off(uint8_t pin)
{
    GPIOD_ODR &= ~(1UL << pin);
}

void gpio_led_toggle(uint8_t pin)
{
    GPIOD_ODR ^= (1UL << pin);
}
```

> **Pourquoi la double lecture de RCC_AHB1ENR ?**
> Après activation du clock, un délai de stabilisation est
> nécessaire avant d'accéder au périphérique. La double lecture
> insère quelques cycles d'attente sans boucle explicite.

## src/main.c

```c
#include <stdint.h>

#define RCC_AHB1ENR  (*(volatile uint32_t *)0x40023830UL)
#define GPIOD_MODER  (*(volatile uint32_t *)0x40020C00UL)
#define GPIOD_ODR    (*(volatile uint32_t *)0x40020C14UL)

static void delay(volatile uint32_t count)
{
    while(count--);
}

int main(void)
{
    /* Activation clock + configuration GPIO */
    RCC_AHB1ENR |= (1UL << 3);
    RCC_AHB1ENR |= (1UL << 3);
    GPIOD_MODER  = 0x55000000UL;

    /* Boucle infinie — blink séquentiel */
    while(1)
    {
        GPIOD_ODR = (1UL << 12);   /* Verte */
        delay(8000000UL);
        GPIOD_ODR = (1UL << 13);   /* Orange */
        delay(8000000UL);
        GPIOD_ODR = (1UL << 14);   /* Rouge */
        delay(8000000UL);
        GPIOD_ODR = (1UL << 15);   /* Bleue */
        delay(8000000UL);
    }
}
```

## Vérification des registres via OpenOCD

```powershell
# Lire RCC_AHB1ENR — bit 3 doit être 1
openocd ... -c "mdw 0x40023830"
# 0x40023830: 00100008  ← bit 3 = 1 ✅ GPIOD clock actif

# Lire GPIOD_MODER — PD12-PD15 en sortie
openocd ... -c "mdw 0x40020C00"
# 0x40020C00: 55000000  ← output mode ✅

# Lire GPIOD_ODR — état actuel des LEDs
openocd ... -c "mdw 0x40020C14"
# 0x40020C14: 00001000  ← PD12 allumée ✅
```
