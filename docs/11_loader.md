# 11 ELF Loader

The loader reads an ELF64 executable, walks program headers, maps loadable
segments, and jumps to the entry point.

Files:

- `loader/elf.cpp`
- `loader/elf_loader.cpp`

Next real work:

- Validate architecture and ABI fields.
- Map user pages into a process page table.
- Build a user stack.
- Enter ring 3 instead of calling the entry point from kernel mode.
