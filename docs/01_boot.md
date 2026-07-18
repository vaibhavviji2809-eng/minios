# 01 Boot

Goal: get from firmware to `kernel_main`.

Current approach:

1. Firmware starts the machine.
2. GRUB loads the Multiboot2 kernel image.
3. `boot/boot.asm` creates a stack.
4. The bootstrap loads placeholder GDT/IDT tables.
5. Control jumps into C++ at `kernel_main`.

Later work:

- Replace the GRUB dependency with a custom BIOS or UEFI loader.
- Enter long mode deliberately.
- Parse the memory map passed by the bootloader.
