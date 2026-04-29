#define COM1 0x3f8
#define COM1LSR 0x3fd

void putc(char c){
    __asm__ volatile(
        "outb %0, %1"
        :
        : "a"(c), "Nd" (COM1)
    );
}

void printf(char* s){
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