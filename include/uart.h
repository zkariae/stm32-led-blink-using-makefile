/**
 * @file    uart.h
 * @brief   Driver UART2 — Communication série STM32F407
 * @author  z_benakka193
 * @version v1.4.6
 */

#ifndef UART_H
#define UART_H

#include <stdint.h>

/** @defgroup UART_Registers Registres USART2
 *  @{
 */
#define RCC_BASE    0x40023800UL                                            /**< Adresse base RCC */
#define RCC_AHB1ENR (*(volatile uint32_t *)(RCC_BASE + 0x30UL))            /**< AHB1 Enable Register */
#define RCC_APB1ENR (*(volatile uint32_t *)(RCC_BASE + 0x40UL))            /**< APB1 Enable Register */
#define GPIOA_BASE  0x40020000UL                                            /**< Adresse base GPIOA */
#define GPIOA_MODER (*(volatile uint32_t *)(GPIOA_BASE + 0x00UL))          /**< Mode Register */
#define GPIOA_AFRL  (*(volatile uint32_t *)(GPIOA_BASE + 0x20UL))          /**< Alternate Function Low */
#define USART2_BASE 0x40004400UL                                            /**< Adresse base USART2 */
#define USART2_SR   (*(volatile uint32_t *)(USART2_BASE + 0x00UL))         /**< Status Register */
#define USART2_DR   (*(volatile uint32_t *)(USART2_BASE + 0x04UL))         /**< Data Register */
#define USART2_BRR  (*(volatile uint32_t *)(USART2_BASE + 0x08UL))         /**< Baud Rate Register */
#define USART2_CR1  (*(volatile uint32_t *)(USART2_BASE + 0x0CUL))         /**< Control Register 1 */
#define USART_SR_TXE  (1UL << 7) /**< TX buffer empty */
#define USART_SR_TC   (1UL << 6) /**< Transmission complete */
#define USART_SR_RXNE (1UL << 5) /**< RX not empty */
#define USART_CR1_UE  (1UL << 13) /**< UART enable */
#define USART_CR1_TE  (1UL << 3)  /**< Transmit enable */
#define USART_CR1_RE  (1UL << 2)  /**< Receive enable */
#define UART_BAUD_9600   0x0683UL /**< BRR pour 9600 baud @ 16MHz */
#define UART_BAUD_115200 0x008BUL /**< BRR pour 115200 baud @ 16MHz */
/** @} */

/**
 * @brief  Initialiser USART2 sur PA2(TX)/PA3(RX)
 * @param  baud  Valeur du registre BRR (UART_BAUD_9600 ou UART_BAUD_115200)
 * @retval None
 * @note   Configure AF7 sur PA2/PA3, format 8N1
 */
void uart_init(uint32_t baud);

/**
 * @brief  Envoyer un caractère via UART
 * @param  c  Caractère à envoyer
 * @retval None
 */
void uart_send_char(char c);

/**
 * @brief  Envoyer une chaîne de caractères via UART
 * @param  str  Pointeur vers la chaîne (terminée par '\0')
 * @retval None
 */
void uart_send_string(const char *str);

/**
 * @brief  Envoyer un entier signé en décimal via UART
 * @param  value  Valeur entière à envoyer
 * @retval None
 */
void uart_send_int(int32_t value);

/**
 * @brief  Recevoir un caractère via UART (bloquant)

 * @retval char  Caractère reçu
 */
char uart_receive_char(void);

#endif /* UART_H */
