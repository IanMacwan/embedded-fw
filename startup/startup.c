#include "../inc/types.h"
extern int main(void);
extern unsigned long _estack;
extern uint32_t _sidata, _sdata, _edata, _sbss, _ebss;

void Reset_Handler(void);
void Default_Handler(void);
void Timer0_Handler(void);

// force vector table in .isr_vector section in flash (top) 
__attribute__((section(".isr_vector"), used))
void (*const vector_table[])(void) = {
  (void (*)(void))&_estack, // 0
  Reset_Handler,            // 1
  Default_Handler,          // 2  NMI
  Default_Handler,          // 3  HardFault
  Default_Handler,          // 4  MemManage
  Default_Handler,          // 5  BusFault
  Default_Handler,          // 6  UsageFault
  0, 0, 0, 0,               // 7-10 reserved
  Default_Handler,          // 11 SVCall
  Default_Handler,          // 12 DebugMon
  0,                        // 13 reserved
  Default_Handler,          // 14 PendSV
  Default_Handler,          // 15 SysTick
  [16 + 19] = Timer0_Handler
};

void Reset_Handler(void) {
  uint32_t *src = &_sidata, *dst = &_sdata;
  while (dst < &_edata) *dst++ = *src++;
  for (dst = &_sbss; dst < &_ebss; ) *dst++ = 0;
  main();
  while (1);
}

void Default_Handler(void) {
  while (1);
}
