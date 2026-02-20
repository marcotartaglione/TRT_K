//
// Created by marco on 2/20/26.
//

#ifndef KERNEL_PAGE_FAULT_H
#define KERNEL_PAGE_FAULT_H

#include <stdint.h>
#include "vga.h"
#include "isr.h"

void page_fault_init();
void page_fault_handler(struct registers *regs);

#endif //KERNEL_PAGE_FAULT_H
