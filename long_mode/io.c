#include <io.h>

static inline void print_nibble(uint8_t nibble){
    if (nibble <= 0x9)
        putc(nibble + '0');
    else
        putc(nibble + ('A' - 0xA));
}
__attribute__((section(".boot_text.io.putc")))
void putc(char c){
    __asm__ volatile(
        "outb %0, %1"
        :
        : "a"(c), "Nd" (COM1)
    );
}

void printf(char* s, ...){
    __builtin_va_list va_list;
    __builtin_va_start(va_list, s);

    while (*s != 0){
        if (*s != '%'){
            putc(*(s++));
            continue;
        }
        switch (s[1])
        {
        case 'd': {
            int number = __builtin_va_arg(va_list, int);
            char digits[0x10];
            int i = 0;
            do{
                digits[i] = (number % 10) + '0';
                number /= 10;
                i++;
            }while(number != 0);
            for (int j = i - 1;j >= 0;j--) putc(digits[j]);
            s += 2;
            break;
        }
        case 'p': {
            void* ptr = __builtin_va_arg(va_list, void*);
            print_pointer(ptr);
            s += 2;
            break;
        }
        
        case 'x': {
            uint32_t number = __builtin_va_arg(va_list, uint32_t);
            uint8_t digits[0x10];
            int i = 0;
            do{
                digits[i] = number & 0xf;
                number >>= 4;
                i++;
            }while(number != 0);
            for (int j = i - 1;j >= 0;j--) print_nibble(digits[j]);
            s += 2;
            break;
        }

        case 'c': {
            char car = (char)__builtin_va_arg(va_list, int);
            putc(car);
            s += 2;
            break;
        }
        
        default:
            putc(*(s++));
            break;
        }
    }
    __builtin_va_end(va_list);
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

void print_pointer(void* ptr){
    printf("0x");
    uint64_t addr = __builtin_bswap64((uint64_t)ptr);
    for (int i = 0;i < 8;i++){
        char lower_nibble = (char)addr & 0xf;
        char higher_nibble = ((char)addr >> 4) & 0xf;
        
        print_nibble(higher_nibble);
        print_nibble(lower_nibble);

        addr >>= 8;
    }
}