//
// Created by marco on 2/19/26.
//

#include "modules.h"
#include "vga.h"
#include "string.h"

void process_modules(multiboot_info_t* mb_info) {
    multiboot_module_t* modules = (multiboot_module_t*) mb_info->mods_addr;

    vga_info("Loading modules (addr): \n");
    for (unsigned int i = 0; i < mb_info->mods_count; i++) {
        unsigned int start_addr = modules[i].mod_start;
        unsigned int end_addr   = modules[i].mod_end;

        void (*module_entry)() = (void (*)())start_addr;
        module_entry();

        char buf[32];
        vga_write("\t- ");
        vga_write(itoa(modules[i].mod_start, buf, 16));
        vga_write("\n");
    }
}