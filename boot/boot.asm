; MiniOS bootstrap entry.
; This file assumes a Multiboot2-compatible loader such as GRUB loads the
; kernel, then jumps here in 32-bit protected mode.

bits 32

section .multiboot
align 8
mb_header_start:
    dd 0xe85250d6
    dd 0
    dd mb_header_end - mb_header_start
    dd -(0xe85250d6 + 0 + (mb_header_end - mb_header_start))

    dw 0
    dw 0
    dd 8
mb_header_end:

section .bss
align 16
stack_bottom:
    resb 16384
stack_top:

section .text
global _start
extern kernel_main
extern setup_gdt
extern setup_idt

_start:
    mov esp, stack_top
    call setup_gdt
    call setup_idt
    call kernel_main

.halt:
    cli
    hlt
    jmp .halt
