# Advanced Phase Plan

## Phase 1: ELF Loader

Files:

- `loader/elf.cpp`
- `loader/elf_loader.cpp`

Milestone: parse ELF64 program headers, map loadable segments, and jump to the
entry point.

## Phase 2: Demand Paging

Files:

- `memory/virtual.cpp`
- `arch/x86_64/interrupts.cpp`

Milestone: handle not-present page faults by allocating and mapping pages lazily.

## Phase 3: Copy-on-Write

Files:

- `memory/virtual.cpp`
- `memory/cow.cpp`
- `scheduler/process.cpp`

Milestone: mark forked pages read-only, track page references, and copy only on
write faults.

## Phase 4: Better Scheduler

Files:

- `scheduler/scheduler.cpp`

Milestone: move from round-robin toward priority queues and a multilevel
feedback queue.

Current starter: three fixed run queues with promotion and demotion hooks.

## Phase 5: MiniFS

Files:

- `fs/minifs.cpp`
- `fs/vfs.cpp`

Milestone: implement a custom filesystem with a superblock, block bitmap, inode
bitmap, and inode table.

Current starter: journal record creation, commit records, checksums, and replay
validation hooks.

## Phase 6: IPC

Files:

- `ipc/pipe.cpp`
- `ipc/socket.cpp`
- `ipc/message_queue.cpp`
- `ipc/shared_memory.cpp`

Milestone: allow processes to communicate without calling kernel internals
directly.

## Phase 7: Networking

Files:

- `net/ethernet.cpp`
- `net/arp.cpp`
- `net/ipv4.cpp`
- `net/icmp.cpp`
- `net/udp.cpp`
- `net/tcp.cpp`

Milestone: send and receive ICMP echo packets in QEMU.

## Phase 8: SMP

Files:

- `smp/atomic.cpp`
- `smp/spinlock.cpp`
- `smp/percpu.cpp`
- `smp/startup.cpp`

Milestone: bring up application processors and maintain per-core scheduler
state.

## Phase 9: VFS Mounting

Files:

- `fs/vfs.cpp`

Milestone: support mounts such as `RAMFS /`, `FAT32 /disk`, and `MiniFS /home`.

## Phase 10: Better Shell

Files:

- `shell/commands.cpp`

Milestone: support `mkdir`, `rm`, `touch`, `cp`, `mv`, `kill`, `top`, `echo`,
and `grep`.

## Phase 11: User Space

Files:

- `user/runtime.cpp`
- `libc/`
- `loader/`
- `syscall/`

Milestone: execute applications through the loader and syscall boundary instead
of kernel-only calls.

Current starter: `arch/x86_64/user_mode.cpp` documents the future `iretq`
transition point.

## Phase 12: Graphics

Files:

- `graphics/window_manager.cpp`
- `graphics/mouse.cpp`
- `graphics/gui.cpp`
- `drivers/framebuffer.cpp`

Milestone: build a simple framebuffer GUI with mouse input and managed windows.

## Phase 13: Benchmarks

Files:

- `benchmarks/benchmarks.cpp`

Milestone: measure scheduler latency, allocation speed, filesystem throughput,
context switch time, and boot time.

## Phase 14: Emulator Support

Files:

- `emulator/qemu.md`
- `emulator/bochs.md`
- `emulator/virtualbox.md`

Milestone: keep MiniOS testable in QEMU first, then Bochs and VirtualBox.
