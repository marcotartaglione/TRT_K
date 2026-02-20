//
// Created by marco on 2/20/26.
//

#include "pmm.h"
#include "string.h"

uint32_t* mmap_bitmap;
uint32_t max_blocks;
uint32_t used_blocks;

static inline void bitmap_set(uint32_t bit) {
    mmap_bitmap[bit / 32] |= (1 << (bit % 32));
}

static inline void bitmap_unset(uint32_t bit) {
    mmap_bitmap[bit / 32] &= ~(1 << (bit % 32));
}

static inline uint8_t bitmap_test(uint32_t bit) {
    return mmap_bitmap[bit / 32] & (1 << (bit % 32));
}

void pmm_init_from_multiboot(multiboot_info_t* mb_info) {
    multiboot_memory_map_t* mmap = (multiboot_memory_map_t*)mb_info->mmap_addr;

    while ((uint32_t)mmap < mb_info->mmap_addr + mb_info->mmap_length) {
        if (mmap->type == MULTIBOOT_MEMORY_AVAILABLE) {
            // On x86 only 32bits
            uint32_t start_addr = (uint32_t)mmap->addr;
            uint32_t length = (uint32_t)mmap->len;

            pmm_init_region(start_addr, length);
        }

        mmap = (multiboot_memory_map_t*)((uint32_t)mmap + mmap->size + sizeof(mmap->size));
    }

    if (mb_info->flags & 0x8) {
        uint32_t mods_size = mb_info->mods_count * sizeof(multiboot_module_t);
        pmm_deinit_region(mb_info->mods_addr, mods_size);

        multiboot_module_t* modules = (multiboot_module_t*) mb_info->mods_addr;
        for (unsigned int i = 0; i < mb_info->mods_count; i++) {
            pmm_deinit_region(modules[i].mod_start, modules[i].mod_end - modules[i].mod_start);
        }
    }
}

extern uint32_t _kernel_start;
extern uint32_t _kernel_end;

void pmm_setup_safety(uint32_t bitmap_addr, uint32_t bitmap_size) {
    // VGA, BIOS, etc.
    pmm_deinit_region(0x0, 0x100000);

    // Kernel
    uint32_t k_start = (uint32_t)&_kernel_start;
    uint32_t k_end = (uint32_t)&_kernel_end;
    pmm_deinit_region(k_start, k_end - k_start);

    // Bitmap
    pmm_deinit_region(bitmap_addr, bitmap_size);
}

void pmm_init(size_t mem_size, uint32_t bitmap_addr) {
    mmap_bitmap = (uint32_t*)bitmap_addr;
    max_blocks = mem_size / BLOCK_SIZE;
    used_blocks = max_blocks;

    // ALL USED
    memset(mmap_bitmap, 0xFF, max_blocks / BLOCK_PER_BYTE);
}

uint32_t pmm_alloc_block() {
    for (uint32_t i = 0; i < max_blocks / 32; i++) {
        if (mmap_bitmap[i] != 0xFFFFFFFF) {
            for (int j = 0; j < 32; j++) {
                if (!(mmap_bitmap[i] & (1 << j))) {
                    uint32_t bit = i * 32 + j;
                    bitmap_set(bit);
                    used_blocks++;
                    return bit * BLOCK_SIZE;
                }
            }
        }
    }

    return 0;
}

void pmm_free_block(uint32_t addr) {
    uint32_t bit = addr / BLOCK_SIZE;
    bitmap_unset(bit);
    used_blocks--;
}

void pmm_init_region(uint32_t base, uint32_t size) {
    uint32_t align = base / BLOCK_SIZE;
    uint32_t blocks = (size + 4095) / BLOCK_SIZE;

    for (; blocks > 0; blocks--) {
        bitmap_unset(align++);
        used_blocks--;
    }
}

void pmm_deinit_region(uint32_t base, uint32_t size) {
    uint32_t align = base / BLOCK_SIZE;
    uint32_t blocks = size / BLOCK_SIZE;

    for (; blocks > 0; blocks--) {
        bitmap_set(align++);
        used_blocks++;
    }
}