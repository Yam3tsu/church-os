#include "protected_allocator.h"

void* heap_base[HEAP_SIZE] __attribute__((aligned(0x1000))) = {0};
void* wilderness = heap_base;
void* heap_end = heap_base + HEAP_SIZE;

heap_node_t freelist = {0};

void* palloc(uint32_t size){
    void* result = NULL;

    if (freelist.next != NULL){
        result = freelist.next;
        freelist.next = freelist.next->next;
        return result;
    }

    result = wilderness;
    wilderness += size;
    if (wilderness >= heap_end){
        panic("Heap saturated!");
    }
    return result;
}

/* Broken */
void pfree(void* chunk){
    ((heap_node_t*)chunk)->next = freelist.next;
    freelist.next = chunk;
}
