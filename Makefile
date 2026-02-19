CC=clang
LD=ld.lld
ASM=clang

CCFLAGS=--target=riscv64-unknown-elf -march=rv64gc -mabi=lp64 -mcmodel=medany -O2 -nostdlib -fno-builtin -ffreestanding
ASMFLAGS=--target=riscv64-unknown-elf -march=rv64gc -mabi=lp64 -nostdlib -fno-builtin -ffreestanding

SRC_DIR=src
BUILD_DIR=build

.PHONY: all clean

SOURCES_C=$(shell find $(SRC_DIR) -name "*.c")
SOURCES_ASM=$(shell find $(SRC_DIR)OBJECTS_ASM -name "*.asm")

OBJECTS_C=$(patsubst $(SRC_DIR)/%.c, $(BUILD_DIR)/%.o, $(SOURCES_C))
OBJECTS_ASM=$(patsubst $(SRC_DIR)/%.asm, $(BUILD_DIR)/%_asm.o, $(SOURCES_ASM))

all: $(BUILD_DIR)/boot.elf

$(BUILD_DIR)/boot.elf: $(OBJECTS_C) $(OBJECTS_ASM)
	@echo "-> Linking bootloader"
	@$(LD) -T $(SRC_DIR)OBJECTS_ASM/link.ld $^ -o $@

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