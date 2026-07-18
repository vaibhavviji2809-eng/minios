# 03 Interrupts

The interrupt path has three layers:

- `boot/idt.asm` loads the earliest empty IDT.
- `arch/x86_64/idt.cpp` builds descriptor entries.
- `arch/x86_64/interrupts.cpp` owns exception and IRQ handlers.

Required exception handlers:

- Divide by zero
- General protection fault
- Page fault
