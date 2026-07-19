# MiniOS Roadmap

## Current State

This repository is a scaffold for the full MiniOS project. The boot path,
console, interrupt, timer, memory, scheduler, syscall, VFS, driver, shell, user,
libc, loader, IPC, networking, SMP, graphics, and benchmark modules exist with
starter code and clear ownership boundaries.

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
- [x] ELF loader module split
- [x] Demand paging and copy-on-write hooks
- [x] Priority scheduler starter
- [x] MLFQ run queue starter
- [x] MiniFS module split
- [x] MiniFS journal and recovery starter
- [x] IPC module split
- [x] Network stack module split
- [x] UDP and TCP module starters
- [x] SMP module split
- [x] VFS mount interface starter
- [x] Expanded shell command list
- [x] User-space runtime starter
- [x] User-mode transition starter
- [x] Dynamic driver registration starter
- [x] Graphics module split
- [x] Benchmark suite starter
- [x] Emulator support notes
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
- [ ] Real ELF user-mode execution
- [ ] Demand page allocation from the physical page allocator
- [ ] Real copy-on-write page refcounts backed by physical frames
- [ ] Multilevel feedback queue scheduler
- [ ] MiniFS block and inode bitmap persistence
- [ ] Durable MiniFS journal replay
- [ ] Working pipe/socket/message queue syscalls
- [ ] ICMP ping over a virtual NIC
- [ ] UDP packet receive path
- [ ] TCP handshake state machine
- [ ] Ring 3 syscall return path
- [ ] Driver probe and unload lifecycle
- [ ] Application processor startup
- [ ] Mouse and simple GUI
- [ ] Benchmark measurements wired to timers
- [ ] Bochs and VirtualBox boot configs
