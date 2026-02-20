//
// Created by marco on 2/18/26.
//

#ifndef KERNEL_VGA_H
#define KERNEL_VGA_H

#include "io.h"

#define VGA_ADDRESS 0xB8000
#define VGA_WIDTH   80
#define VGA_HEIGHT  25

enum vga_color {
    VGA_BLACK = 0,
    VGA_BLUE = 1,
    VGA_GREEN = 2,
    VGA_CYAN = 3,
    VGA_RED = 4,
    VGA_MAGENTA = 5,
    VGA_BROWN = 6,
    VGA_LIGHT_GREY = 7,
    VGA_DARK_GREY = 8,
    VGA_LIGHT_BLUE = 9,
    VGA_LIGHT_GREEN = 10,
    VGA_LIGHT_CYAN = 11,
    VGA_LIGHT_RED = 12,
    VGA_LIGHT_MAGENTA = 13,
    VGA_LIGHT_BROWN = 14,
    VGA_WHITE = 15,
};

void vga_init(char clear);
void vga_putc(char c);
void vga_write(const char* str);
void vga_info(const char* str);
void vga_warn(const char* str);
void vga_err(const char* str);
void vga_clear();
void vga_scroll();
void vga_set_cursor(int x, int y);
void vga_update_cursor();
void vga_current_cursor(int* x, int* y);

#endif //KERNEL_VGA_H
