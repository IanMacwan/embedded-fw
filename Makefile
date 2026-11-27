CC      := arm-none-eabi-gcc
OBJCOPY := arm-none-eabi-objcopy
SIZE    := arm-none-eabi-size

TARGET  := firmware
BUILD   := build

SRC_DIR     := src
STARTUP_DIR := startup
INC_DIR     := inc
LINKER_DIR  := linker

LINKER_SCRIPT := $(LINKER_DIR)/cortex-m3.ld

SRCS := \
	$(STARTUP_DIR)/startup.c \
	$(SRC_DIR)/main.c \
	$(SRC_DIR)/drivers/uart.c \
	$(SRC_DIR)/drivers/timer.c

OBJS := $(SRCS:%.c=$(BUILD)/%.o)

CFLAGS := \
	-mcpu=cortex-m3 \
	-mthumb \
	-O0 -g \
	-ffreestanding \
	-fno-builtin \
	-nostdlib \
	-Wall -Wextra \
	-I$(INC_DIR)

LDFLAGS := \
	-T $(LINKER_SCRIPT) \
	-Wl,-Map=$(BUILD)/$(TARGET).map

all: $(TARGET).elf $(TARGET).bin size

$(TARGET).elf: $(OBJS) $(LINKER_SCRIPT)
	$(CC) $(CFLAGS) $(OBJS) $(LDFLAGS) -o $@

# Raw flash image, starting at the vector table
$(TARGET).bin: $(TARGET).elf
	$(OBJCOPY) -O binary $< $@

$(BUILD)/%.o: %.c
	@mkdir -p $(dir $@)
	$(CC) $(CFLAGS) -c $< -o $@

size: $(TARGET).elf
	$(SIZE) $<

clean:
	rm -rf $(BUILD) $(TARGET).elf $(TARGET).bin

.PHONY: all clean size
