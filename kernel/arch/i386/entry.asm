; Author: LizTheLynx (lizthelynx@proton.me)
; Date: December 6, 2026
; License: MIT

MAGIC_NUMBER equ 0x1BADB002
FLAGS        equ 0x00000003 ; Ask for aligned modules on page boundaries and memory map
CHECKSUM     equ -(MAGIC_NUMBER + FLAGS)

section .multiboot
align 16
    dd MAGIC_NUMBER
    dd FLAGS
    dd CHECKSUM

section .bss
align 16
    resb 16384
kernel_stack:

section .text
global _start
extern kmain
_start:
    mov esp, kernel_stack

    call kmain

    cli
.halt:
    hlt
    jmp .halt
