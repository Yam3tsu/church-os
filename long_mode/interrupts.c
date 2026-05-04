#include "interrupts.h"
#include <io.h>
#include "keyboard_handler.h"

gate_descriptor_t idt[IDT_ENTRIES] __attribute__((aligned(0x10))) = {0};
idt_descriptor_t idt_descriptor = {0};

char page_faulted = false;

void interrupt_handler(interrupt_frame_t* interrupt_frame){
    uint8_t int_number = interrupt_frame->interrupt_number;

    switch (int_number)
    {
    
    case INTERRUPT_KEYBOARD:
        handle_keyboard();
        break;

    case INTERRUPT_TIMER:
        break;

    case INTERRUPT_PAGE_FAULT:{
        if (!page_faulted)
            puts("Page faultato :(");
        page_faulted = true;

        break;
    }

    default:
        printf("Triggherato interrupt numero %d\nRIP: %p\n", int_number, interrupt_frame->rip);
        break;
    }

    if (int_number >= PIC_MASTER_OFFSET && int_number <= (PIC_MASTER_OFFSET + 8)){
        out(MASTER_COMMAND, PIC_EOI);
        return;
    }
    if (int_number >= PIC_SLAVE_OFFSET && int_number <= (PIC_SLAVE_OFFSET + 8))
    {
        out(SLAVE_COMMAND, PIC_EOI);
        out(MASTER_COMMAND, PIC_EOI);
    }

}

void init_idt(){
    for (int i = 0;i < IDT_ENTRIES;i++){
        uint64_t int_stub = (uint64_t)interrupt_stubs_table[i];
        idt[i].offset_1 = int_stub & 0xffff;
        idt[i].segment = 0x20;
        idt[i].flags = IDT_PRESENT | IDT_DPL_0 | IDT_GATE_INTERRUPT | IDT_PRESENT;
        idt[i].offset_2 = (int_stub >> 16) & 0xffff;
        idt[i].offset_3 = (int_stub >> 32);
    }
    idt_descriptor.offset = (uint64_t)idt;
    idt_descriptor.size = (sizeof(gate_descriptor_t) * IDT_ENTRIES) - 1;
}

void pic_remap(uint8_t offset_1, uint8_t offset_2){
    out(MASTER_COMMAND, PIC_INIT);
    out(SLAVE_COMMAND, PIC_INIT);
    
    out(MASTER_DATA, offset_1);
    out(SLAVE_DATA, offset_2);

    out(MASTER_DATA, 1 << CASCADE_IRQ);
    out(SLAVE_DATA, CASCADE_IRQ);

    out(MASTER_DATA, PIC_MODE_8086);
    out(SLAVE_DATA, PIC_MODE_8086);

    out(MASTER_DATA, 0x0);
    out(SLAVE_DATA, 0x0);
}