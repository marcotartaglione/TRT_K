//
// Created by marco on 2/19/26.
//

#include "paging.h"
#include "pmm.h"
#include "string.h"
#include "vmm.h"

void paging_init(multiboot_info_t* mb_info) {
    uint32_t* dir = (uint32_t*)pmm_alloc_block();
    memset(dir, 0, 4096);

    // First 16MB (Kernel, VGA, Stack, mb_info)
    for (uint32_t i = 0; i < 0x1000000; i += 4096) {
        vmm_map_page(dir, i, i, PAGE_PRESENT | PAGE_RW);
    }

    // Modules
    if (mb_info->flags & 0x8) {
        uint32_t mods_list_start = mb_info->mods_addr;
        uint32_t mods_list_end = mods_list_start + (mb_info->mods_count * sizeof(multiboot_module_t));

        for (uint32_t a = (mods_list_start & ~0xFFF); a < mods_list_end; a += 4096) {
            vmm_map_page(dir, a, a, PAGE_PRESENT | PAGE_RW);
        }

        // Module content
        multiboot_module_t* mods = (multiboot_module_t*)mb_info->mods_addr;
        for (uint32_t i = 0; i < mb_info->mods_count; i++) {
            uint32_t start = mods[i].mod_start;
            uint32_t end = mods[i].mod_end;

            for (uint32_t a = (start & ~0xFFF); a < (end + 4095); a += 4096) {
                vmm_map_page(dir, a, a, PAGE_PRESENT | PAGE_RW);
            }
        }
    }

    paging_load_directory(dir);
    paging_enable();
}