//
// Created by marco on 2/14/26.
//

#ifndef KERNEL_IDT_H
#define KERNEL_IDT_H

struct idt_entry {
    unsigned short offset_low;
    unsigned short segment_selector;
    unsigned char  zero;
    unsigned char  flags;
    unsigned short offset_high;
} __attribute__((packed));

struct idt_ptr {
    unsigned short limit;
    unsigned int   base;
} __attribute__((packed));

void idt_init();
extern void idt_flush();

void install_interrupts();

#endif //KERNEL_IDT_H
