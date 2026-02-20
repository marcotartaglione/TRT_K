//
// Created by marco on 2/13/26.
//
#include "multiboot.h"
#include "vga.h"
#include "int/idt.h"
#include "mem/paging.h"
#include "mem/pmm.h"
#include "mem/vmm.h"
#include "string.h"
#include "modules.h"
#include "keyboard.h"
#include "page_fault.h"

extern uint32_t _kernel_end;

void kmain(multiboot_info_t* mb_info) {
    __asm__ volatile ("cli");
    char buf[32];
    vga_init(0);
    vga_info("System booting...\n");

    vga_info("MEM: ");
    vga_write(itoa(mb_info->mem_upper / 1024, buf, 10));
    vga_write(" MB\n");

    uint32_t mem_size_bytes = (1024 + mb_info->mem_upper) * 1024;
    uint32_t bitmap_addr = (uint32_t)&_kernel_end + 4096;

    vga_info("Bitmap addr: 0x");
    vga_write(itoa(bitmap_addr, buf, 16));
    vga_write("\n");

    install_interrupts();
    keyboard_init();
    page_fault_init();

    vga_info("Drivers initialized\n");

    pmm_init(mem_size_bytes, bitmap_addr);
    pmm_init_from_multiboot(mb_info);

    uint32_t num_blocks = mem_size_bytes / 4096;
    uint32_t bitmap_size = num_blocks / 8;
    pmm_setup_safety(bitmap_addr, bitmap_size);
    vga_info("PMM initialized\n");

    paging_init(mb_info);
    vga_info("Paging active\n");

    process_modules(mb_info);

    vga_info("Kernel ready\n");
    while(1) {
        __asm__("hlt");
    }
}