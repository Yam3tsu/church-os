#ifndef IO
#define IO

#include "globals.h"

#define COM1 0x3f8
#define COM1LSR 0x3fd

extern void putc(char a);
extern void printf(char* s, ...);
extern void puts(char* s);
extern void print_pointer(void* ptr);

extern char getc();
extern void gets(char* s, unsigned int size);


#endif