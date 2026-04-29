#include "io.h"
#include "globals.h"

__attribute__((section(".text.main_protected")))
int main_protected(){
    char s[0x200];
    puts("Hello Protected C");
    print_pointer((uint32_t)s);
    while(1){
        gets(s, sizeof(s));
        putc('\n');
    }
    loop();
}