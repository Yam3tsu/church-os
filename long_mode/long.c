#include <io.h>
#include <globals.h>
#include <paging.h>

#define STACK_SIZE 0x8000

__attribute__((aligned(16))) char stack[STACK_SIZE];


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
    puts("Welcome to Church OS!");
    
    /* Initialize and load long mode pml4 */
    map_page(0x0, 0xffffffff80000000ULL, LARGE, PRESENT | READ_WRITE | GLOBAL | SIZED_PAGE, 0x0);
    __asm__ volatile(
        "mov %0, %%cr3;"
        :
        : "r"(VIRT_TO_PHYS((uint64_t)pml4))
    );

    text_editor();
}