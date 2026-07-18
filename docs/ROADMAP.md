# MiniOS Roadmap

## Current State

This repository is a scaffold for the full MiniOS project. The boot path,
console, interrupt, timer, memory, scheduler, syscall, VFS, driver, shell, user,
and libc modules exist with starter code and clear ownership boundaries.

The code is intentionally not a complete production kernel yet. Several modules
are placeholders that should be completed one phase at a time.

## Phase Checklist

- [x] Repository layout
- [x] Bootloader source files
- [x] Kernel entry source files
- [x] VGA text console starter
- [x] Interrupt handler placeholders
- [x] PIT timer configuration starter
- [x] Memory manager module split
- [x] Process and scheduler data model starters
- [x] Syscall dispatcher starter
- [x] VFS, RAMFS, and FAT32 module split
- [x] Basic driver module split
- [x] Shell command module split
- [ ] Real long-mode transition
- [ ] Bootloader memory map parsing
- [ ] Real IDT descriptor installation
- [ ] PIC/APIC interrupt routing
- [ ] Bitmap physical page allocator
- [ ] Page table mapper
- [ ] Reusable kernel heap with free
- [ ] Runnable tasks
- [ ] User mode
- [ ] FAT32 read implementation
- [ ] Interactive shell input
