//
// Created by marco on 2/14/26.
//

#ifndef KERNEL_KEYBOARD_H
#define KERNEL_KEYBOARD_H

#include "io.h"

#define KEYBOARD_DATA_PORT 0x60

#define SCANCODE_IS_RELEASED(code) ((code) & 0x80)
#define SCANCODE_IS_SHIFT(code)    ((code) == 42 || (code) == 54)

void keyboard_init();

unsigned char read_scan_code();
void handle_keyboard();

#endif
