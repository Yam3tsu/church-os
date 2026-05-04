#ifndef STRING
#define STRING

#include <globals.h>

extern void memset(void* s, uint8_t set, uint32_t size);
extern void memset32(void* s, uint32_t set, uint32_t size);
extern void memcpy(void* dest, void* src, uint32_t size);

#endif