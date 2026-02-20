//
// Created by marco on 2/14/26.
//

#ifndef KERNEL_PIC_H
#define KERNEL_PIC_H

#define PIC1_PORT_A     0x20
#define PIC1_DATA       0x21
#define PIC2_PORT_A     0xA0
#define PIC2_DATA       0xA1

#define ICW1_INIT       0x11
#define ICW4_8086       0x01

#define PIC_ACK         0x20

#define PIC1_START_INTERRUPT 0x20 // 32
#define PIC1_END_INTERRUPT   0x27 // 39
#define PIC2_START_INTERRUPT 0x28 // 40
#define PIC2_END_INTERRUPT   0x2F // 47

void pic_remap();
void pic_send_eoi(unsigned char interrupt);
void pic_mask(unsigned char irq);
void pic_unmask(unsigned char irq);

#endif //KERNEL_PIC_H
