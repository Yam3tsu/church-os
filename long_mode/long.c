#include <io.h>
#include <globals.h>
#include <paging.h>
#include "interrupts.h"
#include "graphics.h"
#include "pata.h"
#include "summon.h"

#define STACK_SIZE 0x8000

extern uint8_t _kernel_start;
extern uint8_t _kernel_end;
extern uint8_t _boot_start;
extern uint8_t _boot_end;

__attribute__((section(".boot_data.stack")))
__attribute__((aligned(16))) char stack[STACK_SIZE];

struct __attribute__((packed)) gdt_descriptor {
    uint16_t limit;
    uint64_t offset;
};


__attribute__((section(".boot_text.init")))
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

__attribute__((section(".boot_text.load_kernel")))
static void load_kernel(){
    uint64_t kernel_size = (uint64_t)&_kernel_end - (uint64_t)&_kernel_start;
    uint64_t boot_size = (uint64_t)&_boot_end - (uint64_t)&_boot_start;
    uint64_t boot_sectors = boot_size / 512;
    uint64_t kernel_sectors = (kernel_size / 512) + (kernel_size % 512 ? 1 : 0);

    uint8_t digits[30];
    uint64_t to_print = (uint64_t)kernel_sectors;
    int i;
    for (i = 0;i < 30;i++){
        digits[i] = to_print % 10;
        to_print /= 10;
        if (to_print == 0)  break;
    }
    for(int j = i;j >= 0;j--)
        putc(digits[j] + '0');

    putc('\n');
    pata_read(10 + boot_sectors, kernel_sectors, &_kernel_start);
}

__attribute__((section(".boot_text.main")))
int main(){
    struct gdt_descriptor gdtr;
    load_kernel();

    init_summon();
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

    puts("Welcome to Church OS!");

    init_idt();
    pic_remap(PIC_MASTER_OFFSET, PIC_SLAVE_OFFSET);

    __asm__ volatile(
        "lidt %0;"
        "sti"
        :
        : "m"(idt_descriptor)
    );


    init_graphic();
    printf("Resolution: %dx%d\n", graphic_width, graphic_heigth);

    put_block(0x00FF0000, 0, 0, graphic_width / 2, graphic_heigth);
    put_block(0x000000FF, graphic_width / 2, 0, graphic_width / 2, graphic_heigth);
    text_editor();
}