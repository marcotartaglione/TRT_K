//
// Created by marco on 2/20/26.
//

#ifndef KERNEL_STRING_H
#define KERNEL_STRING_H

#include <stddef.h>

char* itoa(int value, char* str, int base);
void* memset(void* dest, int val, size_t len);
void* memcpy(void* dest, const void* src, size_t len);
int memcmp(const void* s1, const void* s2, size_t len);

#endif //KERNEL_STRING_H
