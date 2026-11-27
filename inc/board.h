#pragma once

/*
 * Board-level constants for QEMU's lm3s6965evb (TI Stellaris LM3S6965).
 *
 * SYSCLK_HZ is an assumption, not a measurement: QEMU does not model clock
 * accuracy, so the timer period and UART divisors below are nominal.
 */
#define SYSCLK_HZ   16000000u
#define UART_BAUD   115200u

/* System control: run-mode clock gating */
#define SYSCTL_RCGC1 (*(volatile uint32_t *)0x400FE104) /* UART0, timers */
#define SYSCTL_RCGC2 (*(volatile uint32_t *)0x400FE108) /* GPIO ports   */

/* NVIC set-enable register for IRQ 0-31 (write-1-to-set; 0 bits are ignored) */
#define NVIC_EN0 (*(volatile uint32_t *)0xE000E100)

/* System control block fault status, read by the HardFault handler */
#define SCB_CFSR (*(volatile uint32_t *)0xE000ED28)
#define SCB_HFSR (*(volatile uint32_t *)0xE000ED2C)
