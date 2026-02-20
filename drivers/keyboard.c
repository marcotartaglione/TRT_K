//
// Created by marco on 2/14/26.
//
#include "keyboard.h"
#include "isr.h"
#include "vga.h"
#include "i386/int/pic.h"

/* US Keyboard Layout (Scan Code Set 1) */
unsigned char keyboard_map[128] = {
        0,  27, '1', '2', '3', '4', '5', '6', '7', '8', '9', '0', '-', '=', '\b', /* Backspace */
        '\t', /* Tab */
        'q', 'w', 'e', 'r', 't', 'y', 'u', 'i', 'o', 'p', '[', ']', '\n', /* Enter */
        0, /* Control */
        'a', 's', 'd', 'f', 'g', 'h', 'j', 'k', 'l', ';', '\'', '`', 0, /* Left Shift */
        '\\', 'z', 'x', 'c', 'v', 'b', 'n', 'm', ',', '.', '/',   0, /* Right Shift */
        '*',
        0, /* Alt */
        ' ', /* Space bar */
        0, /* Caps lock */
        0, 0, 0, 0, 0, 0, 0, 0, 0, 0, /* F1-F10 keys */
        0, /* Num lock */
        0, /* Scroll lock */
        0, /* Home key */
        0, /* Up arrow */
        0, /* Page up */
        '-',
        0, /* Left arrow */
        0,
        0, /* Right arrow */
        '+',
        0, /* End key */
        0, /* Down arrow */
        0, /* Page down */
        0, /* Insert key */
        0, /* Delete key */
        0, 0, 0,
        0, /* F11 key */
        0, /* F12 key */
        0  /* All other keys are undefined */
};

unsigned char keyboard_caps_map[128] = {
        0,  27, '!', '@', '#', '$', '%', '^', '&', '*', '(', ')', '_', '+', '\b', /* Backspace */
        '\t', /* Tab */
        'Q', 'W', 'E', 'R', 'T', 'Y', 'U', 'I', 'O', 'P', '{', '}', '\n', /* Enter */
        0, /* Control */
        'A', 'S', 'D', 'F', 'G', 'H', 'J', 'K', 'L', ':', '\"', '~', 0, /* Left Shift */
        '|', 'Z', 'X', 'C', 'V', 'B', 'N', 'M', '<', '>', '?',   0, /* Right Shift */
        '*',
        0, /* Alt */
        ' ', /* Space bar */
        0, /* Caps lock */
        0, 0, 0, 0, 0, 0, 0, 0, 0, 0, /* F1-F10 keys */
        0, /* Num lock */
        0, /* Scroll lock */
        0, /* Home key */
        0, /* Up arrow */
        0, /* Page up */
        '-',
        0, /* Left arrow */
        0,
        0, /* Right arrow */
        '+',
        0, /* End key */
        0, /* Down arrow */
        0, /* Page down */
        0, /* Insert key */
        0, /* Delete key */
        0, 0, 0,
        0, /* F11 key */
        0, /* F12 key */
        0  /* All other keys are undefined */
};

void keyboard_init() {
    registers_interrupt_handler(33, (isr_t)handle_keyboard);
    pic_unmask(1);
}

char shift_is_pressed = 0;

unsigned char read_scan_code() {
    return inb(KEYBOARD_DATA_PORT);
}

void handle_keyboard() {
    unsigned char scancode = read_scan_code();

    if (SCANCODE_IS_RELEASED(scancode)) {
        if (SCANCODE_IS_SHIFT(scancode & 0x7F)) {
            shift_is_pressed = 0;
        }
        return;
    }

    if (SCANCODE_IS_SHIFT(scancode)) {
        shift_is_pressed = 1;
    }
    else if (scancode < 128) {
        unsigned char ascii = shift_is_pressed ?
                              keyboard_caps_map[scancode] :
                              keyboard_map[scancode];

        if (ascii != 0) {
            vga_putc(ascii);
        }
    }
}