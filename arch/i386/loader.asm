global loader

; Multiboot
MAGIC_NUMBER    equ 0x1BADB002
FLAGS           equ 0x00000003
CHECKSUM        equ -(MAGIC_NUMBER + FLAGS)

KERNEL_STACK_SIZE equ 16384

section .multiboot
align 4
    dd MAGIC_NUMBER
    dd FLAGS
    dd CHECKSUM

section .text
align 4
loader:
    cli

    ; Fast A20 Line
    in al, 0x92
    or al, 2
    out 0x92, al

    mov esp, kernel_stack + KERNEL_STACK_SIZE
    push ebx

    extern kmain
    call kmain

.loop:
    hlt
    jmp .loop

section .bss
align 16
kernel_stack:
    resb KERNEL_STACK_SIZE