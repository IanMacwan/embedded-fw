#include "timer.h"

/* Written only by the ISR, read by main: an aligned 32-bit read is a single access */
static volatile uint32_t system_ticks;

uint32_t timer_get_ticks(void) {
  return system_ticks;
}

void timer_init(void) {
  SYSCTL_RCGC1 |= (1u << 16); /* enable Timer0 clock */
  (void)SYSCTL_RCGC1;         /* read back so the clock settles before use */
  (void)SYSCTL_RCGC1;

  TIMER0_CTL = 0;             /* disable while configuring */
  TIMER0_CFG = 0;             /* 32-bit mode */
  TIMER0_TAMR = 0x2;          /* periodic mode */
  TIMER0_TAILR = TIMER0_RELOAD;
  TIMER0_ICR = 1;             /* clear any stale timeout */
  TIMER0_IMR = 1;             /* unmask the timeout interrupt */
  NVIC_EN0 = (1u << TIMER0_IRQ); /* write-1-to-set: no read-modify-write needed */
  TIMER0_CTL |= 1;            /* start */
}

/* Keep the ISR short: acknowledge and count. Printing happens in main. */
void Timer0_Handler(void) {
  TIMER0_ICR = 1;
  system_ticks++;
}
