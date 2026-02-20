//
// Created by marco on 2/13/26.
//

#ifndef KERNEL_IO_H
#define KERNEL_IO_H

void outb(unsigned short port, unsigned char data);
unsigned char inb(unsigned short port);
void io_wait(void);

#endif //KERNEL_IO_H
