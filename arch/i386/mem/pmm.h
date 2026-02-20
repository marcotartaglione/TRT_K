//
// Created by marco on 2/20/26.
//

#ifndef KERNEL_PMM_H
#define KERNEL_PMM_H

#include <stdint.h>
#include <stddef.h>
#include "multiboot.h"

#define BLOCK_SIZE 4096
#define BLOCK_PER_BYTE 8

void pmm_init_from_multiboot(multiboot_info_t* mb_info);
void pmm_setup_safety(uint32_t bitmap_addr, uint32_t bitmap_size);
void pmm_init(size_t mem_size, uint32_t bitmap_addr);
void pmm_mark_used(uint32_t addr);
void pmm_mark_free(uint32_t addr);
uint32_t pmm_alloc_block();
void pmm_free_block(uint32_t addr);
void pmm_init_region(uint32_t base, uint32_t size);
void pmm_deinit_region(uint32_t base, uint32_t size);

#endif //KERNEL_PMM_H
