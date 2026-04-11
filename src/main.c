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
    RCC_AHB1ENR |= (1UL << 3);
    RCC_AHB1ENR |= (1UL << 3);
    GPIOD_MODER  = 0x55000000UL;

    while(1)
    {
        GPIOD_ODR = (1UL << 12);
        delay(8000000UL);
        GPIOD_ODR = (1UL << 13);
        delay(8000000UL);
        GPIOD_ODR = (1UL << 14);
        delay(8000000UL);
        GPIOD_ODR = (1UL << 15);
        delay(8000000UL);
    }
}
