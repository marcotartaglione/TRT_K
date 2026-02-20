//
// Created by marco on 2/13/26.
//

#ifndef KERNEL_GDT_H
#define KERNEL_GDT_H

#define GDT_SIZE 8192

struct gdt_entry {
    unsigned short limit_low;
    unsigned short base_low;
    unsigned char  base_middle;
    unsigned char  access;
    unsigned char  granularity;
    unsigned char  base_high;
} __attribute__((packed));

struct gdt_ptr {
    unsigned short limit;
    unsigned int base;
} __attribute__((packed, aligned(4)));

void gdt_init();
extern void gdt_flush(unsigned int gdt_ptr);

#endif //KERNEL_GDT_H
