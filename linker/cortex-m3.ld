ENTRY(Reset_Handler)

MEMORY
{
  FLASH (rx)  : ORIGIN = 0x00000000, LENGTH = 256K
  RAM   (rwx) : ORIGIN = 0x20000000, LENGTH = 64K
}

/* Initial stack pointer: top of RAM (full-descending stack) */
_estack = ORIGIN(RAM) + LENGTH(RAM);

/* RAM kept free for the stack between the end of .bss and _estack */
_min_stack_size = 0x800; /* 2 KiB */

SECTIONS
{
  /* Vector table must be the very first thing in flash */
  .isr_vector :
  {
    . = ALIGN(4);
    KEEP(*(.isr_vector))
    . = ALIGN(4);
  } > FLASH

  /* Code and read-only data */
  .text :
  {
    . = ALIGN(4);
    *(.text*)
    *(.rodata*)
    . = ALIGN(4);
  } > FLASH

  /* Unwind index some compilers emit; placed explicitly instead of as an orphan */
  .ARM.exidx :
  {
    *(.ARM.exidx*)
  } > FLASH

  /* Flash address where .data's initial values are stored */
  _sidata = LOADADDR(.data);

  /* Initialized globals: run from RAM, stored in flash */
  .data :
  {
    . = ALIGN(4);
    _sdata = .;
    *(.data*)
    . = ALIGN(4);
    _edata = .;
  } > RAM AT > FLASH

  /* Zero-initialized globals: RAM only */
  .bss :
  {
    . = ALIGN(4);
    _sbss = .;
    *(.bss*)
    *(COMMON)
    . = ALIGN(4);
    _ebss = .;
  } > RAM

  /* Fail the link, not the device, if globals leave too little room for the stack */
  ASSERT(_ebss + _min_stack_size <= _estack, "RAM overflow: .data + .bss + stack do not fit")
}
