#include <io.h>
#include <globals.h>

#define STACK_SIZE 0x8000

__attribute__((aligned(16))) char stack[STACK_SIZE];


__attribute__((section(".text.init")))
__attribute__((naked)) void init(){
    __asm__(
        "mov %0, %%rsp;"
        "call main;"
        "call loop;"
        "cli;"
        "hlt;"
        :
        : "r"(&stack[STACK_SIZE])
    );
}


int main(){
    puts("Hello Long C");
}