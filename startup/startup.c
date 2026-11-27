#include "types.h"
#include "board.h"
#include "uart.h"

extern int main(void);
extern uint32_t _estack;
extern uint32_t _sidata, _sdata, _edata, _sbss, _ebss;

void Reset_Handler(void);
void Default_Handler(void);
void HardFault_Handler(void);

/*
 * Any handler not defined elsewhere falls back to Default_Handler.
 * A driver overrides one just by defining a function with the same name
 * (timer.c defines Timer0_Handler).
 */
#define WEAK_DEFAULT __attribute__((weak, alias("Default_Handler")))
void NMI_Handler(void) WEAK_DEFAULT;
void MemManage_Handler(void) WEAK_DEFAULT;
void BusFault_Handler(void) WEAK_DEFAULT;
void UsageFault_Handler(void) WEAK_DEFAULT;
void SVC_Handler(void) WEAK_DEFAULT;
void DebugMon_Handler(void) WEAK_DEFAULT;
void PendSV_Handler(void) WEAK_DEFAULT;
void SysTick_Handler(void) WEAK_DEFAULT;
void Timer0_Handler(void) WEAK_DEFAULT;

#define D Default_Handler

/*
 * Vector table: 16 system entries, then device IRQ 0-31 (every IRQ that
 * NVIC_EN0 can enable). No slot is left null, so a stray interrupt lands in
 * Default_Handler instead of jumping to address 0.
 */
__attribute__((section(".isr_vector"), used))
void (*const vector_table[16 + 32])(void) = {
  (void (*)(void))&_estack, /* 0  initial stack pointer */
  Reset_Handler,            /* 1  */
  NMI_Handler,              /* 2  */
  HardFault_Handler,        /* 3  */
  MemManage_Handler,        /* 4  */
  BusFault_Handler,         /* 5  */
  UsageFault_Handler,       /* 6  */
  0, 0, 0, 0,               /* 7-10 reserved */
  SVC_Handler,              /* 11 */
  DebugMon_Handler,         /* 12 */
  0,                        /* 13 reserved */
  PendSV_Handler,           /* 14 */
  SysTick_Handler,          /* 15 */
  /* IRQ 0-18 */
  D, D, D, D, D, D, D, D, D, D, D, D, D, D, D, D, D, D, D,
  Timer0_Handler,           /* IRQ 19: Timer 0A (index 35) */
  /* IRQ 20-31 */
  D, D, D, D, D, D, D, D, D, D, D, D,
};

void Reset_Handler(void) {
  uint32_t *src = &_sidata, *dst = &_sdata;
  while (dst < &_edata) *dst++ = *src++;  /* copy .data from flash to RAM */
  for (dst = &_sbss; dst < &_ebss; ) *dst++ = 0;  /* zero .bss */
  main();
  while (1);
}

void Default_Handler(void) {
  while (1);
}

/* Saved for GDB: `p/x fault_pc` after a HardFault */
volatile uint32_t fault_pc, fault_lr, fault_cfsr, fault_hfsr;

/* Called with a pointer to the exception frame the hardware stacked */
__attribute__((used))
void hardfault_report(uint32_t *frame) {
  /* frame: r0, r1, r2, r3, r12, lr, pc, xpsr */
  fault_lr = frame[5];
  fault_pc = frame[6];
  fault_cfsr = SCB_CFSR;
  fault_hfsr = SCB_HFSR;

  uart_print("\nHardFault pc=0x");
  uart_print_hex(fault_pc);
  uart_print(" lr=0x");
  uart_print_hex(fault_lr);
  uart_print(" cfsr=0x");
  uart_print_hex(fault_cfsr);
  uart_print(" hfsr=0x");
  uart_print_hex(fault_hfsr);
  uart_print("\n");
  while (1);
}

/* Pick the stack that was in use (EXC_RETURN bit 2) and pass its frame to C */
__attribute__((naked))
void HardFault_Handler(void) {
  __asm volatile(
    "tst lr, #4      \n"
    "ite eq          \n"
    "mrseq r0, msp   \n"
    "mrsne r0, psp   \n"
    "b hardfault_report \n");
}
