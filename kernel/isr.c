//
// Created by marco on 2/18/26.
//

#include "isr.h"
#include "vga.h"
#include "pic.h"
#include "string.h"

isr_t interrupt_handlers[256];

void isr_init() {
    for (int i = 0; i < 256; i++) {
        interrupt_handlers[i] = 0;
    }
}

void registers_interrupt_handler(unsigned char n, isr_t handler) {
    interrupt_handlers[n] = handler;
}

void isr_handler(struct registers *regs) {
    if (regs->int_no < 32) {
        char buf[2];
        vga_err("ECCEZIONE CPU: ");
        vga_write(itoa(regs->int_no, buf, 10));
        vga_write("\n");
    }

    if (interrupt_handlers[regs->int_no] != 0) {
        isr_t handler = interrupt_handlers[regs->int_no];
        handler(regs);
    }

    if (regs->int_no >= 32 && regs->int_no <= 47) {
        pic_send_eoi(regs->int_no);
    }
}