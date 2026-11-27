#pragma once
#include "types.h"
#include "board.h"

#define UART0_BASE 0x4000C000
#define UART0_DR   (*(volatile uint32_t *)(UART0_BASE + 0x000))
#define UART0_FR   (*(volatile uint32_t *)(UART0_BASE + 0x018))
#define UART0_IBRD (*(volatile uint32_t *)(UART0_BASE + 0x024))
#define UART0_FBRD (*(volatile uint32_t *)(UART0_BASE + 0x028))
#define UART0_LCRH (*(volatile uint32_t *)(UART0_BASE + 0x02C))
#define UART0_CTL  (*(volatile uint32_t *)(UART0_BASE + 0x030))

#define UART_FR_TXFF   (1u << 5)          /* transmit FIFO full */
#define UART_LCRH_FEN  (1u << 4)          /* enable FIFOs */
#define UART_LCRH_WLEN8 (3u << 5)         /* 8 data bits */
#define UART_CTL_UARTEN (1u << 0)
#define UART_CTL_TXE   (1u << 8)
#define UART_CTL_RXE   (1u << 9)

/* UART0 TX/RX are on port A pins 0 and 1 */
#define GPIOA_BASE  0x40004000
#define GPIOA_AFSEL (*(volatile uint32_t *)(GPIOA_BASE + 0x420))
#define GPIOA_DEN   (*(volatile uint32_t *)(GPIOA_BASE + 0x51C))

/* Baud divisor = SYSCLK / (16 * baud), split into integer and 1/64 fraction */
#define UART_IBRD_VALUE (SYSCLK_HZ / (16u * UART_BAUD))
#define UART_FBRD_VALUE ((((SYSCLK_HZ * 8u) / UART_BAUD) + 1u) / 2u - UART_IBRD_VALUE * 64u)

void uart_init(void);
void uart_write(char c);
void uart_print(const char *s);
void uart_print_hex(uint32_t value);
void uart_print_dec(uint32_t value);
