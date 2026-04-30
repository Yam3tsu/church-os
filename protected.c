#include "io.h"
#include "paging.h"
#include "protected_allocator.h"

extern void switch_to_long_mode();

__attribute__((section(".text.main_protected")))
int main_protected(){
    char s[0x200];
    puts("Hello Protected C");
    print_pointer((uint32_t)s);

    map_page_directory_pointer(0x0, 0x0, PRESENT | READ_WRITE | GLOBAL | SIZED_PAGE, 0x0);
    printf("PLM4 Address: ");
    print_pointer((uint32_t)pml4);

    puts("Initializing Long Mode...");
    switch_to_long_mode();

    while(1){
        gets(s, sizeof(s));
        putc('\n');
    }
    loop();
}