#include "idt.h"

#include "i386/int/gdt.h"
#include "pic.h"
#include "isr.h"

struct idt_entry idt[256];
struct idt_ptr idt_ptr;

/* --- CPU Exception Stubs --- */
extern void interrupt_handler_0();  extern void interrupt_handler_1();
extern void interrupt_handler_2();  extern void interrupt_handler_3();
extern void interrupt_handler_4();  extern void interrupt_handler_5();
extern void interrupt_handler_6();  extern void interrupt_handler_7();
extern void interrupt_handler_8();  extern void interrupt_handler_9();
extern void interrupt_handler_10(); extern void interrupt_handler_11();
extern void interrupt_handler_12(); extern void interrupt_handler_13();
extern void interrupt_handler_14(); extern void interrupt_handler_15();
extern void interrupt_handler_16(); extern void interrupt_handler_17();
extern void interrupt_handler_18(); extern void interrupt_handler_19();
extern void interrupt_handler_20(); extern void interrupt_handler_21();
extern void interrupt_handler_22(); extern void interrupt_handler_23();
extern void interrupt_handler_24(); extern void interrupt_handler_25();
extern void interrupt_handler_26(); extern void interrupt_handler_27();
extern void interrupt_handler_28(); extern void interrupt_handler_29();
extern void interrupt_handler_30(); extern void interrupt_handler_31();

/* --- IRQ (Hardware) Stubs --- */
extern void interrupt_handler_32(); extern void interrupt_handler_33();
extern void interrupt_handler_34(); extern void interrupt_handler_35();
extern void interrupt_handler_36(); extern void interrupt_handler_37();
extern void interrupt_handler_38(); extern void interrupt_handler_39();
extern void interrupt_handler_40(); extern void interrupt_handler_41();
extern void interrupt_handler_42(); extern void interrupt_handler_43();
extern void interrupt_handler_44(); extern void interrupt_handler_45();
extern void interrupt_handler_46(); extern void interrupt_handler_47();

void* handlers[] = {
        interrupt_handler_0,  interrupt_handler_1,  interrupt_handler_2,  interrupt_handler_3,
        interrupt_handler_4,  interrupt_handler_5,  interrupt_handler_6,  interrupt_handler_7,
        interrupt_handler_8,  interrupt_handler_9,  interrupt_handler_10, interrupt_handler_11,
        interrupt_handler_12, interrupt_handler_13, interrupt_handler_14, interrupt_handler_15,
        interrupt_handler_16, interrupt_handler_17, interrupt_handler_18, interrupt_handler_19,
        interrupt_handler_20, interrupt_handler_21, interrupt_handler_22, interrupt_handler_23,
        interrupt_handler_24, interrupt_handler_25, interrupt_handler_26, interrupt_handler_27,
        interrupt_handler_28, interrupt_handler_29, interrupt_handler_30, interrupt_handler_31,
        /* IRQs mapped starting from index 32 */
        interrupt_handler_32, interrupt_handler_33, interrupt_handler_34, interrupt_handler_35,
        interrupt_handler_36, interrupt_handler_37, interrupt_handler_38, interrupt_handler_39,
        interrupt_handler_40, interrupt_handler_41, interrupt_handler_42, interrupt_handler_43,
        interrupt_handler_44, interrupt_handler_45, interrupt_handler_46, interrupt_handler_47
};

void idt_set_gate(unsigned char num, unsigned int base, unsigned short sel, unsigned char flags) {
    idt[num].offset_low = (base & 0xFFFF);
    idt[num].offset_high = (base >> 16) & 0xFFFF;
    idt[num].segment_selector = sel;
    idt[num].zero = 0;
    idt[num].flags = flags;
}

void idt_init() {
    idt_ptr.limit = (sizeof(struct idt_entry) * 256) - 1;
    idt_ptr.base = (unsigned int)&idt;

    /* Initialize all 256 gates to a safe 'null' state */
    for(int i = 0; i < 256; i++) {
        idt_set_gate(i, 0, 0, 0);
    }

    /* * Populate the IDT with our handlers.
     * 0x08: Kernel Code Segment selector.
     * 0x8E: Present, Ring 0, 32-bit Interrupt Gate.
     */
    for(int i = 0; i < 48; i++) {
        idt_set_gate(i, (unsigned int)handlers[i], 0x08, 0x8E);
    }

    /* Final load of the IDT register */
    idt_flush((unsigned int)&idt_ptr);
}

void install_interrupts() {
    __asm__ volatile("cli");

    gdt_init();
    idt_init();
    pic_remap();

    isr_init();

    __asm__ volatile("sti");
}