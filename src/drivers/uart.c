#include "uart.h"

void uart_init(void) {
  /* Clock UART0 and GPIO port A; read back so the clocks settle first */
  SYSCTL_RCGC1 |= (1u << 0);
  SYSCTL_RCGC2 |= (1u << 0);
  (void)SYSCTL_RCGC2;
  (void)SYSCTL_RCGC2;

  /* Hand PA0/PA1 to the UART and enable them as digital pins */
  GPIOA_AFSEL |= 0x3u;
  GPIOA_DEN |= 0x3u;

  /* Disable, set the baud divisors, then LCRH (which latches them), then enable */
  UART0_CTL = 0;
  UART0_IBRD = UART_IBRD_VALUE;
  UART0_FBRD = UART_FBRD_VALUE;
  UART0_LCRH = UART_LCRH_WLEN8 | UART_LCRH_FEN; /* 8N1, FIFOs on */
  UART0_CTL = UART_CTL_UARTEN | UART_CTL_TXE | UART_CTL_RXE;
}

void uart_write(char c) {
  /* Wait for room in the TX FIFO instead of overwriting it */
  while (UART0_FR & UART_FR_TXFF) {
  }
  UART0_DR = (uint32_t)(uint8_t)c;
}

void uart_print(const char *s) {
  while (*s) {
    uart_write(*s++);
  }
}

void uart_print_hex(uint32_t value) {
  static const char digits[] = "0123456789ABCDEF";
  for (int shift = 28; shift >= 0; shift -= 4) {
    uart_write(digits[(value >> shift) & 0xFu]);
  }
}

void uart_print_dec(uint32_t value) {
  char buf[10]; /* 2^32 - 1 has 10 digits */
  int i = 0;
  do {
    buf[i++] = (char)('0' + value % 10u);
    value /= 10u;
  } while (value != 0);
  while (i > 0) {
    uart_write(buf[--i]);
  }
}
