//
// Created by marco on 2/18/26.
//

#include "vga.h"

static unsigned short* const vga_buffer = (unsigned short*)VGA_ADDRESS;
static int cursor_x = 0;
static int cursor_y = 0;
static unsigned char current_color = 0x07;

static inline unsigned char vga_entry_color(enum vga_color fg, enum vga_color bg) {
    return fg | bg << 4;
}

static inline unsigned short vga_entry(unsigned char c, unsigned char color) {
    return (unsigned short)c | (unsigned short)color << 8;
}

void vga_init(char clear) {
    if (clear)
        vga_clear();

    current_color = vga_entry_color(VGA_LIGHT_GREY, VGA_BLACK);

    int x, y;
    vga_current_cursor(&x, &y);
    vga_set_cursor(x, y);
}

void vga_set_cursor(int x, int y) {
    cursor_x = x;
    cursor_y = y;
}

void vga_update_cursor() {
    unsigned short pos = cursor_y * VGA_WIDTH + cursor_x;
    outb(0x3D4, 0x0F);
    outb(0x3D5, (unsigned char)(pos & 0xFF));
    outb(0x3D4, 0x0E);
    outb(0x3D5, (unsigned char)((pos >> 8) & 0xFF));
}

void vga_current_cursor(int* x, int* y) {
    short pos = 0;

    outb(0x3D4, 0x0F);
    pos |= inb(0x3D5);

    outb(0x3D4, 0x0E);
    pos |= ((short)inb(0x3D5)) << 8;

    *x = pos % VGA_WIDTH;
    *y = pos / VGA_WIDTH;
}

void vga_clear() {
    for (int i = 0; i < VGA_WIDTH * VGA_HEIGHT; i++) {
        vga_buffer[i] = vga_entry(' ', current_color);
    }
    cursor_x = 0;
    cursor_y = 0;
    vga_update_cursor();
}

void vga_scroll() {
    for (int i = 0; i < (VGA_HEIGHT - 1) * VGA_WIDTH; i++) {
        vga_buffer[i] = vga_buffer[i + VGA_WIDTH];
    }
    for (int i = (VGA_HEIGHT - 1) * VGA_WIDTH; i < VGA_HEIGHT * VGA_WIDTH; i++) {
        vga_buffer[i] = vga_entry(' ', current_color);
    }
    cursor_y = VGA_HEIGHT - 1;
}

void vga_putc(char c) {
    if (c == '\n') {
        cursor_x = 0;
        cursor_y++;
    } else if (c == '\r') {
        cursor_x = 0;
    } else if (c == '\b') {
        if (cursor_x > 0) cursor_x--;
    } else if (c == '\t') {
        cursor_x = (cursor_x + 8) & ~(8 - 1);
    } else {
        const int index = cursor_y * VGA_WIDTH + cursor_x;
        vga_buffer[index] = vga_entry(c, current_color);
        cursor_x++;
    }

    if (cursor_x >= VGA_WIDTH) {
        cursor_x = 0;
        cursor_y++;
    }

    if (cursor_y >= VGA_HEIGHT) {
        vga_scroll();
    }
    vga_update_cursor();
}

void vga_write(const char* str) {
    for (int i = 0; str[i] != '\0'; i++) {
        vga_putc(str[i]);
    }
}

void vga_info(const char* str) {
    vga_write("[info] ");
    vga_write(str);
}

void vga_warn(const char* str) {
    unsigned char old_color = current_color;
    current_color = vga_entry_color(VGA_LIGHT_MAGENTA, VGA_BLACK);

    vga_write("[warn] ");
    vga_write(str);

    current_color = old_color;
}

void vga_err(const char* str) {
    unsigned char old_color = current_color;
    current_color = vga_entry_color(VGA_LIGHT_RED, VGA_BLACK);

    vga_write("[err] ");
    vga_write(str);

    current_color = old_color;
}