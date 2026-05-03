#include <io.h>

void putc(char c){
    __asm__ volatile(
        "outb %0, %1"
        :
        : "a"(c), "Nd" (COM1)
    );
}

void printf(char* s, ...){
    while (*s != 0){
        putc(*(s++));
    }
}

void puts(char* s){
    printf(s);
    putc('\n');
}

char getc(){
    char result;
    char ok = 0;
    while (!(ok & 1)){
        __asm__ volatile(
            "inb %1, %0;"
            : "=a"(ok)
            : "Nd" (COM1LSR)
        );
    }
    __asm__ volatile(
        "inb %1, %0;"
        : "=a"(result)
        : "Nd" (COM1)
    );
    return result;
}

void gets(char* s, unsigned int size){
    for (int i = 0;i < size - 1;i++){
        s[i] = getc();
        putc(s[i]);
        if (s[i] == '\n' || s[i] == '\r')
            break;
    }
    s[size - 1] = 0x0;
}

static inline void print_nibble(uint8_t nibble){
    if (nibble <= 0x9)
        putc(nibble + '0');
    else
        putc(nibble + ('A' - 0xA));
}

void print_pointer(void* ptr){
    printf("0x");
    uint32_t addr = __builtin_bswap32((uint32_t)ptr);
    for (int i = 0;i < 4;i++){
        char lower_nibble = (char)addr & 0xf;
        char higher_nibble = ((char)addr >> 4) & 0xf;
        
        print_nibble(higher_nibble);
        print_nibble(lower_nibble);

        addr >>= 8;
    }
    putc('\n');
}