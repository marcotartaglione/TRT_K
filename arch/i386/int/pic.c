//
// Created by marco on 2/14/26.
//

#include "pic.h"
#include "io.h"

void pic_remap() {
    /*
    ICW1: Start the initialization sequence in cascade mode.
    Sending ICW1 tells the PICs to wait for 3 more "initialization words"
    on the data port.
    */
    outb(PIC1_PORT_A, ICW1_INIT);
    outb(PIC2_PORT_A, ICW1_INIT);

    /*
    ICW2: Vector Offset.
    We remap the PICs to avoid conflicts with CPU exceptions (0x00-0x1F).
    Master PIC interrupts will now start at IDT index 32 (0x20).
    Slave PIC interrupts will start at IDT index 40 (0x28).
    */
    outb(PIC1_DATA, 0x20);
    outb(PIC2_DATA, 0x28);

    /*
    ICW3: Cascade Initialization.
    Tell the Master PIC that there is a slave PIC at IRQ2 (0000 0100b).
    Tell the Slave PIC its cascade identity (0000 0010b), which matches
    the connection to the Master's IRQ2.
     */
    outb(PIC1_DATA, 0x04);
    outb(PIC2_DATA, 0x02);

    /*
    ICW4: Environment Control.
    Set the PICs to 8086/88 mode. This ensures the PIC expects
    EOI (End of Interrupt) signals and handles interrupt nesting correctly.
    */
    outb(PIC1_DATA, ICW4_8086);
    outb(PIC2_DATA, ICW4_8086);
}

void pic_send_eoi(unsigned char interrupt) {
    if (interrupt >= PIC2_START_INTERRUPT && interrupt <= PIC2_END_INTERRUPT) {
        outb(PIC2_PORT_A, PIC_ACK);
    }

    if (interrupt >= PIC1_START_INTERRUPT && interrupt <= PIC2_END_INTERRUPT) {
        outb(PIC1_PORT_A, PIC_ACK);
    }
}

void pic_mask(unsigned char irq) {
    unsigned short port;
    unsigned char value;

    if (irq < 8) {
        port = PIC1_DATA;
    } else {
        port = PIC2_DATA;
        irq -= 8;
    }

    value = inb(port) | (1 << irq);
    outb(port, value);
}

void pic_unmask(unsigned char irq) {
    unsigned short port;
    unsigned char value;

    if (irq < 8) {
        port = PIC1_DATA;
    } else {
        port = PIC2_DATA;
        irq -= 8;
    }

    value = inb(port) & ~(1 << irq);
    outb(port, value);
}