
BUILD = build
TARGET = $(BUILD)/bluepill

CC = arm-none-eabi-gcc
OBJCOPY = arm-none-eabi-objcopy
SIZE = arm-none-eabi-size

CPU = -mcpu=cortex-m3 -mthumb

CFLAGS = $(CPU) \
         -std=gnu23 \
         -Wall -Wextra \
         -O2 -g3 \
         -ffunction-sections \
         -fdata-sections \
         -DSTM32F103xB \
         -ICMSIS/Core/CMSIS/Core/Include \
         -ICMSIS/Device/Include \
         -Idrivers/battery \
         -Idrivers/matrix \
         -Idrivers/timer \
         -Idrivers/usart \
         -Ianimation

LDFLAGS = $(CPU) \
          -Tlinker/stm32f103c8.ld \
          -Wl,--gc-sections \
          -Wl,-Map=$(TARGET).map \
          --specs=nano.specs \
          --specs=nosys.specs \
          -nostartfiles

SRC = src/main.c \
      src/runtime.c \
      drivers/battery/battery.c \
      drivers/matrix/matrix.c \
      drivers/timer/timer.c \
      drivers/usart/usart.c \
      animation/animation.c \
      CMSIS/Device/Source/Templates/system_stm32f1xx.c \
      CMSIS/Device/Source/Templates/gcc/startup_stm32f103xb.s

all: $(TARGET).elf $(TARGET).bin

$(BUILD):
	mkdir -p $(BUILD)

$(TARGET).elf: $(SRC) | $(BUILD)
	$(CC) $(CFLAGS) $(LDFLAGS) $(SRC) -o $@
	$(SIZE) $@

$(TARGET).bin: $(TARGET).elf
	$(OBJCOPY) -O binary $< $@

flash: $(TARGET).bin
	stm32flash -w $(TARGET).bin -v -g 0x0 /dev/ttyUSB0

clean:
	rm -rf $(BUILD)

.PHONY: all flash clean
