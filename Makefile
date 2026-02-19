CC=clang
LD=ld.lld
ASM=clang

CCFLAGS=--target=riscv64-unknown-elf -march=rv64gc -mabi=lp64 -mcmodel=medany -O2 -nostdlib -fno-builtin -ffreestanding
ASMFLAGS=--target=riscv64-unknown-elf -march=rv64gc -mabi=lp64 -nostdlib -fno-builtin -ffreestanding

SRC_DIR=src
BUILD_DIR=build

.PHONY: all boot clean

all: boot

##############
# Bootloader #
##############

BOOT_SOURCES_C=$(shell find $(SRC_DIR)/boot -name "*.c")
BOOT_SOURCES_ASM=$(shell find $(SRC_DIR)/boot -name "*.asm")

BOOT_OBJECTS_C=$(patsubst $(SRC_DIR)/%.c, $(BUILD_DIR)/%.o, $(BOOT_SOURCES_C))
BOOT_OBJECTS_ASM=$(patsubst $(SRC_DIR)/%.asm, $(BUILD_DIR)/%_asm.o, $(BOOT_SOURCES_ASM))

boot: $(BUILD_DIR)/boot.elf

$(BUILD_DIR)/boot.elf: $(BOOT_OBJECTS_C) $(BOOT_OBJECTS_ASM)
	@echo "-> Linking bootloader"
	@$(LD) -T $(SRC_DIR)/boot/link.ld $^ -o $@

$(BUILD_DIR)/%_asm.o: $(SRC_DIR)/%.asm
	@echo "--> Assembling $<"
	@mkdir -p $(dir $@)
	@$(ASM) $(ASMFLAGS) -c $< -o $@

$(BUILD_DIR)/%.o: $(SRC_DIR)/%.c
	@echo "--> Compiling $<"
	@mkdir -p $(dir $@)
	@$(CC) $(CCFLAGS) -c $< -o $@

clean:
	@echo "-> Cleaning up"
	@rm -rf $(BUILD_DIR)/*