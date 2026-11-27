#include "uart.h"
#include "timer.h"

/* Boot self-test: these only hold the right values if Reset_Handler did its job */
static volatile uint32_t data_check = 0xDEADBEEFu; /* .data: copied from flash */
static volatile uint32_t bss_check;                /* .bss: zeroed */

int main(void) {
  uart_init();
  uart_print("boot ok\n");

  uart_print(".data copy: ");
  uart_print(data_check == 0xDEADBEEFu ? "pass\n" : "FAIL\n");
  uart_print(".bss zero:  ");
  uart_print(bss_check == 0u ? "pass\n" : "FAIL\n");

  timer_init();

  uint32_t last = timer_get_ticks();
  for (;;) {
    __asm volatile("wfi"); /* sleep until the next interrupt */
    uint32_t now = timer_get_ticks();
    if (now != last) {
      last = now;
      uart_print("tick ");
      uart_print_dec(now);
      uart_print("\n");
    }
  }
}
