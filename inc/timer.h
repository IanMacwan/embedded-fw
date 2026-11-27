#pragma once
#include "types.h"
#include "board.h"

#define TIMER0_BASE 0x40030000

#define TIMER0_CFG   (*(volatile uint32_t *)(TIMER0_BASE + 0x000))
#define TIMER0_TAMR  (*(volatile uint32_t *)(TIMER0_BASE + 0x004))
#define TIMER0_CTL   (*(volatile uint32_t *)(TIMER0_BASE + 0x00C))
#define TIMER0_IMR   (*(volatile uint32_t *)(TIMER0_BASE + 0x018))
#define TIMER0_ICR   (*(volatile uint32_t *)(TIMER0_BASE + 0x024))
#define TIMER0_TAILR (*(volatile uint32_t *)(TIMER0_BASE + 0x028))

#define TIMER0_IRQ 19u

/* The timer counts TAILR down to 0, so the period is TAILR + 1 cycles: nominally 1 s */
#define TIMER0_RELOAD (SYSCLK_HZ - 1u)

void timer_init(void);
uint32_t timer_get_ticks(void);
