#include <string.h>

void memset(void* s, uint8_t set, uint32_t size){
    __asm__ volatile(
        "cld;"
        "rep stosb"
        : "+D"(s), "+c"(size)
        : "a"(set)
        : "memory"
    );
}

void memset32(void* s, uint32_t set, uint32_t size){
    __asm__ volatile(
        "cld;"
        "rep stosl"
        : "+D"(s), "+c"(size)
        : "a"(set)
        : "memory"
    );
}

void memcpy(void* dest, void* src, uint32_t size){
    __asm__ volatile(
        "cld;"
        "rep movsb"
        : "+D"(dest), "+S"(src), "+c"(size)
        :
        : "memory"
    );
}