//
// Created by marco on 2/20/26.
//

#ifndef KERNEL_VMM_H
#define KERNEL_VMM_H

#include <stdint.h>
#include "pmm.h"
#include "string.h"
#include "paging.h"
#include "multiboot.h"

void vmm_map_page(uint32_t* directory, uint32_t virtual_addr, uint32_t physical_addr, uint32_t flags);

#endif //KERNEL_VMM_H
