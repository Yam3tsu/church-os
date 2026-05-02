#include <io.h>
#include <paging.h>
#include "protected_allocator.h"

extern void switch_to_long_mode();

__attribute__((section(".text.main_protected")))
int main_protected(){
    char s[0x200];
    puts("Protected Church OS loaded");
    
    map_page(0x0, 0xffffffff80000000ULL, LARGE, PRESENT | READ_WRITE | GLOBAL | SIZED_PAGE, 0x0);
    map_page(0x0, 0x0, LARGE, PRESENT | READ_WRITE | GLOBAL | SIZED_PAGE, 0x0);

    puts("Initializing the full Church OS...");
    switch_to_long_mode();

    loop();
}