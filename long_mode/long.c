#include <io.h>
#include <globals.h>
#include <paging.h>
#include <string.h>
#include "interrupts.h"
#include "graphics.h"
#include "pata.h"
#include "summon.h"
#include "background.h"

#define STACK_SIZE 0x8000

__attribute__((section(".stack")))
__attribute__((aligned(16))) char stack[STACK_SIZE];

extern uint8_t _bss_start;
extern uint8_t _bss_end;

struct __attribute__((packed)) gdt_descriptor {
    uint16_t limit;
    uint64_t offset;
};

static void init_extended_computing(){
    uint64_t cr0 = read_cr0();
    cr0 |= (1 << 1);
    cr0 &= ~(1 << 2);
    write_cr0(cr0);
    uint64_t cr4 = read_cr4();
    cr4 |= CR4_OSFXSR | CR4_OSXMMEXCPT;
    write_cr4(cr4);
}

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


__attribute__((section(".boot_text.main")))
int main(){
    struct gdt_descriptor gdtr;
    load_kernel();

    memset(&_bss_start, 0x0, (uint64_t)&_bss_end - (uint64_t)&_bss_start);

    init_extended_computing();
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

    uint64_t boot_size = (uint64_t)&_boot_end - (uint64_t)&_boot_start;
    uint64_t kernel_size = (uint64_t)&_kernel_end - (uint64_t)&_kernel_start;
    printf("Boot size: %d\nBoot sectors: %d\n", boot_size, (boot_size / 512) );
    printf("Kernel size: %d\nKernel sectors: %d\n", kernel_size, kernel_last_sector);

    init_graphic();
    printf("Resolution: %dx%d\n", graphic_width, graphic_heigth);

    load_default_background();
    printf("Background address: %p\n", background);
    render_background();

    text_editor();
}