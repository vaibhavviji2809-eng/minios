# MiniOS

MiniOS is an educational operating-system project organized as phased milestones:
boot, kernel entry, console, interrupts, timer, memory, processes, scheduling,
syscalls, filesystems, drivers, shell, user programs, ELF loading, IPC,
networking, SMP, graphics, and benchmarking.

## First Milestone

Build a kernel that boots and prints:

```text
MiniOS booted!
```

## Layout

Source code is grouped by subsystem:

- `boot/` contains the bootstrap assembly and linker script.
- `kernel/` contains kernel entry, init, and panic handling.
- `arch/x86_64/` contains CPU-specific code.
- `memory/`, `scheduler/`, `syscall/`, `fs/`, `drivers/`, and `shell/` contain
  kernel subsystems.
- `loader/` contains the ELF parser and executable loader.
- `ipc/`, `net/`, `smp/`, `graphics/`, and `benchmarks/` contain advanced phase scaffolds.
- `drivers/driver_manager.cpp` contains the dynamic driver registry starter.
- `user/` contains starter user-space programs.
- `libc/` contains freestanding C/C++ runtime helpers.
- `docs/` tracks phase notes.

## Build

Install the tools in `scripts/setup-toolchain.md`, then run:

```sh
make
make iso
make run
```

See `docs/ROADMAP.md` and `docs/ADVANCED_PHASES.md` for what is currently
scaffolded and what still needs real implementation.
