# 02 Memory

Memory is split into:

- Physical page tracking in `memory/physical.cpp`.
- Virtual address mapping in `memory/virtual.cpp`.
- Kernel allocation in `memory/heap.cpp`.
- Future fixed-size object allocation in `memory/slab_allocator.cpp`.

The first real milestone is a bitmap physical page allocator backed by the
bootloader memory map.
