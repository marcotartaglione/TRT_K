//
// Created by marco on 2/20/26.
//

#include "vmm.h"

void vmm_map_page(uint32_t* directory, uint32_t virtual_addr, uint32_t physical_addr, uint32_t flags) {
    uint32_t pd_idx = virtual_addr >> 22;
    uint32_t pt_idx = (virtual_addr >> 12) & 0x3FF;

    if (!(directory[pd_idx] & PAGE_PRESENT)) {
        uint32_t new_table = pmm_alloc_block();

        memset((void*)new_table, 0, 4096);
        directory[pd_idx] = new_table | PAGE_PRESENT | PAGE_RW | (flags & PAGE_USER); // Adds writable and keeps user mode
    }

    uint32_t* table = (uint32_t*)(directory[pd_idx] & ~0xFFF);
    table[pt_idx] = (physical_addr & ~0xFFF) | flags | PAGE_PRESENT;

    __asm__ volatile ("invlpg (%0)" : : "r"(virtual_addr) : "memory");
}