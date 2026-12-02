TARGET := rmu2027_can_bridge
BUILD_DIR := build

CC := arm-none-eabi-gcc
OBJCOPY := arm-none-eabi-objcopy
OBJDUMP := arm-none-eabi-objdump
SIZE := arm-none-eabi-size
HOST_CC := gcc

CAN_BITRATE_BPS ?= 1000000UL

SRCS := \
	src/startup_stm32f105xb.c \
	src/bridge_core.c \
	src/main.c

OBJS := $(patsubst src/%.c,$(BUILD_DIR)/%.o,$(SRCS))

ELF := $(BUILD_DIR)/$(TARGET).elf
BIN := $(BUILD_DIR)/$(TARGET).bin
HEX := $(BUILD_DIR)/$(TARGET).hex
MAP := $(BUILD_DIR)/$(TARGET).map
TEST_BIN := $(BUILD_DIR)/test_bridge_core

COMMON_WARNINGS := -std=c11 -Wall -Wextra -Werror -Wshadow -Wconversion -Wsign-conversion
CFLAGS := -mcpu=cortex-m3 -mthumb -Os -ffunction-sections -fdata-sections -fno-common -g3 \
	$(COMMON_WARNINGS) -DCAN_BITRATE_BPS=$(CAN_BITRATE_BPS) -Isrc -Icmsis
LDFLAGS := -mcpu=cortex-m3 -mthumb -Tlinker/stm32f105rb.ld -nostdlib -Wl,--gc-sections -Wl,-Map=$(MAP)

.PHONY: all clean size disasm test flash-stlink flash-dap diag-stlink diag-dap

all: $(ELF) $(BIN) $(HEX) size

$(BUILD_DIR):
	mkdir -p $(BUILD_DIR)

$(BUILD_DIR)/%.o: src/%.c src/bridge_config.h src/bridge_core.h | $(BUILD_DIR)
	$(CC) $(CFLAGS) -c $< -o $@

$(ELF): $(OBJS) linker/stm32f105rb.ld
	$(CC) $(LDFLAGS) $(OBJS) -lgcc -o $@

$(BIN): $(ELF)
	$(OBJCOPY) -O binary $< $@

$(HEX): $(ELF)
	$(OBJCOPY) -O ihex $< $@

size: $(ELF)
	$(SIZE) --format=berkeley $<

disasm: $(ELF)
	$(OBJDUMP) -d -S $< > $(BUILD_DIR)/$(TARGET).lst

test: src/bridge_core.c src/bridge_core.h src/bridge_config.h tests/test_can_regs.h tests/test_bridge_core.c | $(BUILD_DIR)
	$(HOST_CC) $(COMMON_WARNINGS) -O2 -g3 -DBRIDGE_UNIT_TEST -DCAN_BITRATE_BPS=$(CAN_BITRATE_BPS) \
		-Isrc -Itests src/bridge_core.c tests/test_bridge_core.c -o $(TEST_BIN)
	./$(TEST_BIN)

flash-stlink: all
	openocd -f interface/stlink.cfg -f target/stm32f1x.cfg -c "program $(ELF) verify reset exit"

flash-dap: all
	openocd -f interface/cmsis-dap.cfg -f target/stm32f1x.cfg -c "program $(ELF) verify reset exit"

diag-stlink: $(ELF)
	@ADDR=$$(arm-none-eabi-nm $(ELF) | awk '/ g_bridge_diag$$/ {print "0x"$$1}'); \
	openocd -f interface/stlink.cfg -f target/stm32f1x.cfg -c "init; mdw $$ADDR 38; shutdown"

diag-dap: $(ELF)
	@ADDR=$$(arm-none-eabi-nm $(ELF) | awk '/ g_bridge_diag$$/ {print "0x"$$1}'); \
	openocd -f interface/cmsis-dap.cfg -f target/stm32f1x.cfg -c "init; mdw $$ADDR 38; shutdown"

clean:
	rm -rf $(BUILD_DIR)
