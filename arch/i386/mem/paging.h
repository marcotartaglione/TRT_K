//
// Created by marco on 2/19/26.
//

#ifndef KERNEL_PAGING_H
#define KERNEL_PAGING_H

#include <stdint.h>
#include "multiboot.h"

#define PAGE_PRESENT    0x1
#define PAGE_RW         0x2
#define PAGE_USER       0x4

void paging_init(multiboot_info_t* mb_info);
void paging_map(uint32_t virtual_addr, uint32_t physical_addr, uint32_t flags);

// asm
extern void paging_load_directory(uint32_t* directory);
extern void paging_enable();

#endif //KERNEL_PAGING_H
