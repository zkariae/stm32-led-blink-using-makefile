# 12. UART — Communication série

## Qu'est-ce que l'UART ?

L'**UART** (Universal Asynchronous Receiver Transmitter) est un
protocole de communication série asynchrone. Il permet d'échanger
des données entre le microcontrôleur et un PC via un terminal série.
STM32F407                    PC
PA2 (TX) ──────────────► RX  (terminal PuTTY)
PA3 (RX) ◄────────────── TX
GND      ──────────────── GND

## USART2 sur STM32F407 Discovery

| Paramètre | Valeur |
|-----------|--------|
| Périphérique | USART2 |
| Pin TX | PA2 (AF7) |
| Pin RX | PA3 (AF7) |
| Adresse base | 0x40004400 |
| Bus | APB1 |
| Baud rate | 115200 |
| Format | 8N1 (8 bits, No parity, 1 stop bit) |

## Registres USART2

| Registre | Adresse | Description |
|----------|---------|-------------|
| USART2_SR  | 0x40004400 | Status Register |
| USART2_DR  | 0x40004404 | Data Register |
| USART2_BRR | 0x40004408 | Baud Rate Register |
| USART2_CR1 | 0x4000440C | Control Register 1 |

## Calcul du Baud Rate
BRR = SystemClock / BaudRate
BRR = 16 000 000 / 115200 = 138.88 ≈ 0x008B

## Séquence d'initialisation

Activer clock GPIOA  → RCC_AHB1ENR bit 0
Activer clock USART2 → RCC_APB1ENR bit 17
PA2/PA3 en AF mode   → GPIOA_MODER bits 4-7 = 10
AF7 pour PA2/PA3     → GPIOA_AFRL bits 8-15 = 0111
Configurer BRR       → 0x008B pour 115200
Activer TE + RE + UE → USART2_CR1


## Code source

### include/uart.h

```c
#define USART2_BASE      0x40004400UL
#define USART2_SR        (*(volatile uint32_t *)(USART2_BASE + 0x00UL))
#define USART2_DR        (*(volatile uint32_t *)(USART2_BASE + 0x04UL))
#define USART2_BRR       (*(volatile uint32_t *)(USART2_BASE + 0x08UL))
#define USART2_CR1       (*(volatile uint32_t *)(USART2_BASE + 0x0CUL))

#define UART_BAUD_115200 0x008BUL

void uart_init(uint32_t baud);
void uart_send_char(char c);
void uart_send_string(const char *str);
void uart_send_int(int32_t value);
char uart_receive_char(void);
```

### src/uart.c

```c
void uart_init(uint32_t baud)
{
    RCC_AHB1ENR |= (1UL << 0);   /* GPIOA clock  */
    RCC_APB1ENR |= (1UL << 17);  /* USART2 clock */

    /* PA2/PA3 en Alternate Function */
    GPIOA_MODER &= ~((3UL << 4) | (3UL << 6));
    GPIOA_MODER |=  ((2UL << 4) | (2UL << 6));

    /* AF7 = USART2 */
    GPIOA_AFRL &= ~((0xFUL << 8) | (0xFUL << 12));
    GPIOA_AFRL |=  ((7UL  << 8) | (7UL  << 12));

    USART2_CR1 = 0;
    USART2_BRR = baud;
    USART2_CR1 = USART_CR1_TE | USART_CR1_RE | USART_CR1_UE;
}
```

## Configuration PuTTY
Connection type : Serial
Serial line     : COMx  (voir Gestionnaire de périphériques)
Speed           : 115200
Data bits       : 8
Stop bits       : 1
Parity          : None
Flow control    : None

## Résultat dans PuTTY
=== STM32F407 LED Blink ===
SysTick + UART initialized
[0] LED GREEN ON
[0] LED ORANGE ON
[0] LED RED ON
[0] LED BLUE ON
[1] LED GREEN ON
...

## Problèmes potentiels

### Pas de texte dans PuTTY
- Vérifier le numéro COM dans le Gestionnaire de périphériques
- Vérifier que les jumpers CN2 sont en place sur la Discovery
- Vérifier le baud rate (115200)

### Texte illisible / caractères incorrects
- Baud rate incorrect — recalculer BRR selon SystemClock
- Si clock PLL activé, recalculer : `BRR = SystemClock / BaudRate`

### Formule BRR selon la fréquence

| Fréquence | 9600 | 115200 |
|-----------|------|--------|
| 16 MHz HSI | 0x0683 | 0x008B |
| 84 MHz APB1 | 0x222C | 0x02D9 |
| 168 MHz / 4 APB1 | 0x222C | 0x02D9 |
