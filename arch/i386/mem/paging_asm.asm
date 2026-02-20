global paging_load_directory
global paging_enable

section .text

paging_load_directory:
    push ebp
    mov ebp, esp
    mov eax, [ebp + 8] ; Dir addr
    mov cr3, eax
    mov esp, ebp
    pop ebp
    ret

paging_enable:
    push ebp
    mov ebp, esp
    mov eax, cr0
    or eax, 0x80000000 ; Active paging
    mov cr0, eax
    mov esp, ebp
    pop ebp
    ret