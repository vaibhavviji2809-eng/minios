# 05 Processes

A process needs:

- PID
- State
- Saved registers
- Kernel or user stack
- Page table

Initial process support can be kernel-only. User processes need privilege
transitions, user memory mappings, and syscalls.
