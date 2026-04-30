#ifndef PROTECTED_ALLOCATOR
#define PROTECTED_ALLOCATOR

#include "globals.h"

#define HEAP_SIZE 0x10000


extern void* heap_base[HEAP_SIZE];
extern void* wilderness;
extern void* heap_end;

typedef struct heap_node_t heap_node_t;

struct heap_node_t{
    heap_node_t* next;
    // uint32_t size;
};

extern heap_node_t freelist;

void* palloc(uint32_t size);
void pfree (void* chunk); 

#endif