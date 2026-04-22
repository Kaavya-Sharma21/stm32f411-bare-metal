# --- CENTRAL BUILD RULES (rules.mk) ---

# 1. Toolchain
TOOLCHAIN_ROOT = C:/Embedded_Tools/STM32CubeCLT_1.20.0/GNU-tools-for-STM32/bin
CC      = $(TOOLCHAIN_ROOT)/arm-none-eabi-gcc
OBJCOPY = $(TOOLCHAIN_ROOT)/arm-none-eabi-objcopy
SIZE    = $(TOOLCHAIN_ROOT)/arm-none-eabi-size

# 2. Paths
# Since this is in the root, we point to the drivers folder
DRIVERS_DIR = ../../drivers

# 3. Flags
MACH    = cortex-m4
CFLAGS  = -c -mcpu=$(MACH) -mthumb -mfloat-abi=soft -std=gnu11 -Wall -O0 \
          -DSTM32F411xE \
          -I$(DRIVERS_DIR)/inc \
          -I.

LDFLAGS = -mcpu=$(MACH) -mthumb -mfloat-abi=soft --specs=nano.specs \
          -T $(DRIVERS_DIR)/linker/stm32f411.ld -Wl,-Map=$(PROJECT_NAME).map -nostartfiles

# 4. Files
# We combine the project sources (SRCS) with the mandatory driver sources
HAL_SRCS = $(DRIVERS_DIR)/src/startup.c $(DRIVERS_DIR)/src/system_stm32f4xx.c
ALL_SRCS = $(SRCS) $(HAL_SRCS)
OBJS = $(ALL_SRCS:.c=.o)

# 5. Targets
all: $(PROJECT_NAME).elf

%.o: %.c
	$(CC) $(CFLAGS) -o $@ $<

$(PROJECT_NAME).elf: $(OBJS)
	$(CC) $(LDFLAGS) -o $@ $^
	$(OBJCOPY) -O binary $@ $(PROJECT_NAME).bin
	$(SIZE) $@

clean:
	rm -f *.o *.elf *.bin *.map $(DRIVERS_DIR)/src/*.o