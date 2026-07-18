bits 32

section .text
global setup_idt

setup_idt:
    lidt [idt_descriptor]
    ret

section .bss
align 16
idt_table:
    resb 256 * 8

section .rodata
idt_descriptor:
    dw 256 * 8 - 1
    dd idt_table
