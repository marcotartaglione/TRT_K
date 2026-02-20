global idt_flush
extern isr_handler

section .text

idt_flush:
    mov eax, [esp + 4]
    lidt [eax]
    ret

%macro no_error_code_interrupt_handler 1
global interrupt_handler_%1
interrupt_handler_%1:
    push dword 0
    push dword %1
    jmp common_interrupt_handler
%endmacro

%macro error_code_interrupt_handler 1
global interrupt_handler_%1
interrupt_handler_%1:
    push dword %1
    jmp common_interrupt_handler
%endmacro

; --- Stubs (0-47) ---
%assign i 0
%rep 8
    no_error_code_interrupt_handler i
%assign i i+1
%endrep

error_code_interrupt_handler 8
no_error_code_interrupt_handler 9
%assign i 10
%rep 5
    error_code_interrupt_handler i
%assign i i+1
%endrep

%assign i 15
%rep 33
    no_error_code_interrupt_handler i
%assign i i+1
%endrep

common_interrupt_handler:
    pushad

    mov ax, ds
    push eax

    mov ax, 0x10
    mov ds, ax
    mov es, ax
    mov fs, ax
    mov gs, ax

    push esp
    call isr_handler
    add esp, 4

    pop eax
    mov ds, ax
    mov es, ax
    mov fs, ax
    mov gs, ax

    popad
    add esp, 8
    iret