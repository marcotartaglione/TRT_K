ENTRY(loader)

SECTIONS {
    . = 0x100000;
    _kernel_start = .;

    .text ALIGN (4K) : {
        *(.multiboot)
        *(.text)
    }

    .rodata ALIGN (4K) : {
        *(.rodata)
    }

    /* Initialized data */
    .data ALIGN (4K) : {
        *(.data)
    }

    /* Non initialized data (Stack, etc) */
    .bss ALIGN (4K) : {
        *(COMMON)
        *(.bss)
    }

    _kernel_end = .;
}