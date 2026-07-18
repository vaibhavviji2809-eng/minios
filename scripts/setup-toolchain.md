# Toolchain Setup

MiniOS expects a freestanding cross toolchain:

- `x86_64-elf-g++`
- `x86_64-elf-ld`
- `nasm`
- `grub-mkrescue`
- `qemu-system-x86_64`

On Windows, the easiest path is usually WSL2 with Ubuntu packages for NASM,
GRUB, QEMU, and a cross compiler built from binutils/GCC.
