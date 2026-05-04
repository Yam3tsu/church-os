#include <io.h>
#include <globals.h>
#include <paging.h>
#include "interrupts.h"
#include "graphics.h"

#define STACK_SIZE 0x8000

__attribute__((aligned(16))) char stack[STACK_SIZE];

struct __attribute__((packed)) gdt_descriptor {
    uint16_t limit;
    uint64_t offset;
};


__attribute__((section(".text.init")))
__attribute__((naked)) void init(){
    __asm__ volatile(
        "mov %0, %%rsp;"
        "call main;"
        "call loop;"
        "cli;"
        "hlt;"
        :
        : "r"(&stack[STACK_SIZE])
    );
}


static void text_editor(){
    for(;;){
        char input = getc();
        putc(input);
        switch (input)
        {
        case '\r':
            putc('\n');
            break;
        
        case 0x7f:
            putc('\b');
            putc(' ');
            putc('\b');
            break;

        default:
            break;
        }
    }
}

int main(){
    struct gdt_descriptor gdtr;

    puts("Welcome to Church OS!");
    
    /* Initialize and load long mode pml4 */
    map_page(0x0, 0xffffffff80000000ULL, LARGE, PRESENT | READ_WRITE | GLOBAL | SIZED_PAGE, 0x0);
    __asm__ volatile(
        "mov %0, %%cr3;"
        :
        : "r"(VIRT_TO_PHYS((uint64_t)pml4))
    );

    /* Reload gdt with virtual address */
    __asm__ volatile ("sgdt %0" : "=m"(gdtr) :);
    gdtr.offset = PHYS_TO_VIRT(gdtr.offset);
    __asm__ volatile ("lgdt %0" : : "m"(gdtr));

    printf("Stubs table: %p\n", interrupt_stubs_table);
    init_idt();
    pic_remap(PIC_MASTER_OFFSET, PIC_SLAVE_OFFSET);

    __asm__ volatile(
        "lidt %0;"
        "sti"
        :
        : "m"(idt_descriptor)
    );


    init_graphic();
    printf("Pitch: %d\nGraphic buffer: %p\n", graphic_pitch, graphic_buffer);
    
    put_pixel(0x00FFFFFF, 50, 50);
    text_editor();
}