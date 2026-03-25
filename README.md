
# Bare-Metal Cortex-M3 Firmware (QEMU)

A minimal bare-metal firmware project for ARM Cortex-M3 built completely from scratch in C.

Aims to show how embedded systems work **without HALs, RTOS, or vendor libraries**, with focus on boot flow, memory layout, and low-level hardware interaction.

---

## Features

* Custom **linker script** (Flash + RAM layout)
* Handwritten **startup code** and vector table
* Bare-metal **boot process** (before `main()`)
* Memory-mapped **UART output** (via QEMU serial)
* Simple **timer interrupt**
* Fully **debuggable with GDB**
* One-command **build + run script**

---

## Tech Stack

* C (no C++)
* `arm-none-eabi-gcc`
* `qemu-system-arm`
* `gdb-multiarch`
* Makefile

---

## Structure

```bash
embedded-firmware/
├── startup/        # Reset handler + vector table
├── linker/         # Memory layout
├── src/
│   ├── main.c
│   └── drivers/
│       ├── uart.c
│       └── timer.c
├── inc/            # Headers
├── tools/
│   └── qemu-run.sh # Build + run script
├── Makefile
└── README.md
```

---

## Build + Run (Recommended)

Use the provided script:

```bash
./tools/qemu-run.sh
```

### What this script does:

* Cleans previous build
* Rebuilds `firmware.elf`
* Starts QEMU with:

  * UART output mapped to terminal
  * GDB server on port `1234`
  * CPU halted at reset (ready for debugging)

---

## Manual Build

```bash
make clean
make
```

---

## Manual Run (QEMU)

```bash
qemu-system-arm \
  -M lm3s6965evb \
  -serial stdio \
  -kernel firmware.elf
```

---

## Debug with GDB

If using the script, QEMU is already started in debug mode.

In another terminal:

```bash
arm-none-eabi-gdb firmware.elf
target remote :1234
break main
continue
```

---

## What This Shows

* How a Cortex-M **boots from flash**
* How `.data` is copied and `.bss` is zeroed
* How **memory-mapped UART** works (via QEMU serial)
* How **interrupts and ISRs** execute
* How to debug firmware at the **instruction level**
