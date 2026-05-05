#ifndef INTERRUPTS
#define INTERRUPTS

#include <globals.h>

#define IDT_ENTRIES 0x100

#define IDT_GATE_INTERRUPT 0xe
#define IDT_GATE_TRAP 0xf

#define IDT_DPL_0 0
#define IDT_DPL_1 (1 << 5)
#define IDT_DPL_2 (2 << 5) 
#define IDT_DPL_3 (3 << 5)

#define IDT_PRESENT (1 << 7)

#define MASTER_COMMAND 0x20
#define MASTER_DATA 0x21
#define SLAVE_COMMAND 0xa0
#define SLAVE_DATA 0xa1

#define PIC_INIT 0x11
#define CASCADE_IRQ 0x2
#define PIC_MODE_8086 0x1

#define PIC_EOI 0x20

#define PIC_MASTER_OFFSET 0x20
#define PIC_SLAVE_OFFSET 0x28


#define INTERRUPT_TIMER 0x20
#define INTERRUPT_KEYBOARD 0x21
#define INTERRUPT_PAGE_FAULT 14
#define INTERRUPT_IDE_ATA 46

typedef struct __attribute__((packed)) idt_descriptor_t{
    uint16_t size;
    uint64_t offset;
}idt_descriptor_t;

typedef struct __attribute__((packed)) gate_descriptor_t{
    uint16_t offset_1;
    uint16_t segment;
    uint8_t ist;
    uint8_t flags;
    uint16_t offset_2;
    uint32_t offset_3;
    uint32_t reserved;
}gate_descriptor_t;

typedef struct interrupt_frame_t{
    uint64_t r15;
    uint64_t r14;
    uint64_t r13;
    uint64_t r12;
    uint64_t r11;
    uint64_t r10;
    uint64_t r9;
    uint64_t r8;
    uint64_t rsi;
    uint64_t rdi;
    uint64_t rdx;
    uint64_t rcx;
    uint64_t rbx;
    uint64_t rax;
    uint64_t rbp;

    uint64_t interrupt_number;
    uint64_t error_code;
    
    uint64_t rip;
    uint64_t cs;
    uint64_t rflags;
    uint64_t rsp;
    uint64_t ss;
}interrupt_frame_t;

extern gate_descriptor_t idt[IDT_ENTRIES];
extern idt_descriptor_t idt_descriptor;
extern void* interrupt_stubs_table[IDT_ENTRIES];

extern void init_idt();
extern void pic_remap(uint8_t offset_1, uint8_t offset_2);

#endif