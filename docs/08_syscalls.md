# 08 Syscalls

System calls are the boundary between user programs and the kernel.

Initial calls:

- `write`
- `read`
- `exit`
- `fork`
- `sleep`

The dispatcher lives in `syscall/syscall.cpp`; concrete handlers live in
`syscall/handlers.cpp`.
