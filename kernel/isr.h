//
// Created by marco on 2/18/26.
//

#ifndef KERNEL_ISR_H
#define KERNEL_ISR_H

#include <stdint.h>

struct registers {
    unsigned int ds;
    unsigned int edi, esi, ebp, esp, ebx, edx, ecx, eax;
    unsigned int int_no, err_code;
    unsigned int eip, cs, eflags, useresp, ss;
} __attribute__((packed));

typedef void (*isr_t)(struct registers*);

void isr_init();
void isr_handler(struct registers *regs);
void registers_interrupt_handler(unsigned char n, isr_t handler);

#endif //KERNEL_ISR_H
