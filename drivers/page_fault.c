//
// Created by marco on 2/20/26.
//

#include "page_fault.h"
#include "string.h"
#include "isr.h"

void page_fault_init() {
    registers_interrupt_handler(14, (isr_t)page_fault_handler);
}

void page_fault_handler(struct registers *regs) {
    uint32_t faulting_address;
    // Leggiamo CR2 che contiene l'indirizzo incriminato
    __asm__ volatile("mov %%cr2, %0" : "=r" (faulting_address));

    uint32_t err_code = regs->err_code;

    int present = !(err_code & 0x1);
    int write   = err_code & 0x2;
    int user    = err_code & 0x4;

    vga_err("--- PAGE FAULT ---\n");
    char buf[32];
    vga_err("Address: 0x");
    vga_write(itoa(faulting_address, buf, 16));
    vga_write("\n");
    vga_err("Cause: ");
    if (present) vga_write("NOT_PRESENT ");
    if (write)   vga_write("WRITE_VIOLATION ");
    else         vga_write("READ_VIOLATION ");

    while(1) { __asm__("hlt"); }
}