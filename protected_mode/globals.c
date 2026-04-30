#include "globals.h"
#include "io.h"

void loop(){
    for(;;){
        __asm__ volatile(
            "hlt"
            :
            :
        );
    }
}

void panic(char* s){
    printf("[PANIC] ");
    if (s != NULL)
        puts(s);
    else
        puts("Kernel Panic");
    loop();
}