# MiniOS

MiniOS is an educational x86_64 operating-system project built in small,
understandable milestones. The goal is to learn how an OS grows from a bootable
kernel into a system with memory management, scheduling, syscalls, filesystems,
drivers, user programs, networking, and eventually a simple GUI.

This repository is intentionally structured like a real kernel project while
remaining approachable for learning and experimentation.

## Current Status

MiniOS is currently a scaffold with starter implementations for the major
subsystems. It is not a finished production kernel yet, but the layout is ready
for incremental development.

Implemented starter areas:

- Multiboot-style boot entry and linker script
- Kernel entry, init flow, and panic handling
- VGA text console output
- GDT, IDT, exception, timer, and paging stubs
- Physical, virtual, heap, page, and slab allocator modules
- Process table, `fork()` starter, and copy-on-write hooks
- Demand paging hooks through page-fault handling
- Round-robin and MLFQ-style scheduler scaffolding
- Syscall dispatcher with early `write` and `fork` routing
- VFS, RAMFS, FAT32, and MiniFS modules
- MiniFS journal and crash-recovery starter
- Dynamic driver registry
- Keyboard, serial, framebuffer, timer, disk, and network driver stubs
- Shell command framework
- ELF parser and executable loader starter
- User-space runtime starter
- IPC modules for pipes, sockets, message queues, and shared memory
- Ethernet, ARP, IPv4, ICMP, UDP, and TCP network scaffolds
- SMP, spinlock, atomic, and per-CPU scaffolds
- Simple graphics/window-manager starter
- Benchmark suite starter
- QEMU, Bochs, and VirtualBox notes

## Project Layout

```text
MiniOS/
├── boot/          # Boot assembly, early GDT/IDT setup, linker script
├── kernel/        # Kernel entry, initialization, panic handling
├── arch/x86_64/   # CPU, interrupts, paging, timer, user-mode transition
├── memory/        # Physical memory, virtual memory, heap, COW, demand paging
├── scheduler/     # Tasks, processes, scheduler, context switching
├── syscall/       # Syscall dispatcher and handlers
├── loader/        # ELF parsing and program loading
├── fs/            # VFS, RAMFS, FAT32, MiniFS, inodes
├── drivers/       # Device drivers and driver manager
├── ipc/           # Pipes, sockets, message queues, shared memory
├── net/           # Ethernet, ARP, IPv4, ICMP, UDP, TCP
├── shell/         # Kernel shell and commands
├── user/          # Starter user-space applications
├── libc/          # Freestanding libc helpers
├── graphics/      # Mouse, GUI, and window-manager scaffolds
├── smp/           # Multi-core startup and synchronization primitives
├── benchmarks/    # Performance measurement hooks
├── emulator/      # Emulator-specific notes
├── docs/          # Phase documentation and roadmap
└── scripts/       # Build and boot helper files
```

## Build Requirements

MiniOS expects a freestanding cross-development environment:

- `x86_64-elf-g++`
- `x86_64-elf-ld`
- `nasm`
- `grub-mkrescue`
- `qemu-system-x86_64`

On Windows, the recommended setup is WSL2 with Ubuntu and an `x86_64-elf`
cross-compiler. See `scripts/setup-toolchain.md` for notes.

## Build and Run

```sh
make
make iso
make run
```

Expected first milestone output:

```text
MiniOS booted!
Phase 2 kernel entry reached.
```

## Roadmap

The main development path is:

1. Boot reliably into the kernel.
2. Make console output stable.
3. Install real interrupt handlers.
4. Add timer interrupts and scheduler ticks.
5. Build physical and virtual memory management.
6. Implement demand paging and copy-on-write.
7. Run real user-space ELF programs.
8. Enforce user/kernel separation through syscalls.
9. Improve scheduling with an MLFQ scheduler.
10. Expand MiniFS with journaling and recovery.
11. Add IPC and networking.
12. Bring up SMP support.
13. Add graphics and a simple window manager.
14. Measure performance with benchmarks.

More detail lives in:

- `docs/ROADMAP.md`
- `docs/ADVANCED_PHASES.md`
- `docs/01_boot.md` through `docs/14_smp.md`

## Design Goals

- Keep each subsystem small enough to study.
- Prefer clear interfaces over clever abstractions.
- Build in phases so every milestone can be tested.
- Make low-level OS ideas visible instead of hiding them behind libraries.
- Treat advanced features like COW, journaling, TCP, and SMP as learning targets.

## Important Note

MiniOS is an educational kernel scaffold. Many modules are intentionally
incomplete and marked as future work. The repository is meant to be grown phase
by phase rather than treated as a finished operating system.
