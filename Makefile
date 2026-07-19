ARCH := x86_64
BUILD := build
ISO := $(BUILD)/MiniOS.iso
KERNEL := $(BUILD)/kernel.bin

CXX ?= x86_64-elf-g++
AS ?= nasm
LD ?= x86_64-elf-ld

CXXFLAGS := -std=c++17 -ffreestanding -fno-exceptions -fno-rtti -fno-stack-protector -Wall -Wextra -O2
ASFLAGS32 := -f elf32
ASFLAGS64 := -f elf64
LDFLAGS := -T boot/linker.ld -nostdlib

CPP_SOURCES := $(shell find kernel arch memory scheduler syscall fs drivers shell libc loader ipc net smp graphics benchmarks -name '*.cpp')
ASM32_SOURCES := boot/boot.asm boot/gdt.asm boot/idt.asm
ASM64_SOURCES := scheduler/context_switch.asm

CPP_OBJECTS := $(CPP_SOURCES:%.cpp=$(BUILD)/%.o)
ASM32_OBJECTS := $(ASM32_SOURCES:%.asm=$(BUILD)/%.o)
ASM64_OBJECTS := $(ASM64_SOURCES:%.asm=$(BUILD)/%.o)
OBJECTS := $(ASM32_OBJECTS) $(ASM64_OBJECTS) $(CPP_OBJECTS)

.PHONY: all clean run iso

all: $(KERNEL)

$(BUILD)/%.o: %.cpp
	@mkdir -p $(dir $@)
	$(CXX) $(CXXFLAGS) -c $< -o $@

$(BUILD)/%.o: %.asm
	@mkdir -p $(dir $@)
	$(AS) $(if $(findstring scheduler/,$<),$(ASFLAGS64),$(ASFLAGS32)) $< -o $@

$(KERNEL): $(OBJECTS) boot/linker.ld
	$(LD) $(LDFLAGS) $(OBJECTS) -o $@

iso: $(KERNEL)
	@mkdir -p $(BUILD)/iso/boot/grub
	@cp $(KERNEL) $(BUILD)/iso/boot/kernel.bin
	@cp scripts/grub.cfg $(BUILD)/iso/boot/grub/grub.cfg
	grub-mkrescue -o $(ISO) $(BUILD)/iso

run: iso
	qemu-system-x86_64 -cdrom $(ISO)

clean:
	rm -rf $(BUILD)
