#include <globals.h>
#include <io.h>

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

uint64_t read_msr(uint32_t msr){
    uint32_t lower, higher;
    __asm__ volatile(
        "rdmsr"
        :"=a"(lower), "=d"(higher)
        :"c"(msr)
    );
    return (uint64_t)lower | ((uint64_t)higher << 32);
}

void write_msr(uint32_t msr, uint64_t value){
    uint32_t lower = value & 0xffffffff;
    uint32_t higher = value >> 32;
    __asm__ volatile(
        "wrmsr"
        :
        :"a"(lower), "d"(higher), "c"(msr)
    );
}

uint64_t read_cr0(){
    uint64_t cr0 = 0;
    __asm__ volatile(
        "mov %%cr0, %0"
        : "=r"(cr0)
        :
    );
    return cr0;
}

void write_cr0(uint64_t cr0){
    __asm__ volatile(
        "mov %0, %%cr0"
        :
        : "r"(cr0)
        : "memory"
    );
}

uint64_t read_cr4(){
    uint64_t cr4;
    __asm__ volatile(
        "mov %%cr4, %0"
        : "=r"(cr4)
        :
    );
    return cr4;
}

void write_cr4(uint64_t cr4){
    __asm__ volatile(
        "mov %0, %%cr4"
        :
        : "r"(cr4)
        : "memory"
    );
}