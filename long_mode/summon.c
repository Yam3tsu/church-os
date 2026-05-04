#include "summon.h"
#include <string.h>

__attribute__((aligned(0x1000))) char heap[HEAP_SIZE] = {0};
heap_daemon_t deamon_cache[0x100] = {0};
char* wildernes = 0;
char* heap_end = 0;

void init_summon(){
    wildernes = (char*)heap + DAEMON_HEADER_SIZE;
    heap_end = &heap[HEAP_SIZE - 1];
}

static void* summon_from_wilderness(uint32_t size){
    heap_daemon_t* result = (heap_daemon_t*)wildernes;
    wildernes += DAEMON_SIZE(size + DAEMON_HEADER_SIZE);
    if (wildernes > heap_end) panic("summon: Heap limit reached");
    result->size = DAEMON_SIZE(size + DAEMON_HEADER_SIZE);
    memset(&result->mem, 0x0, result->size - DAEMON_HEADER_SIZE);
    return &result->mem;
}

void* summon(uint32_t size){
    uint32_t real_size = DAEMON_SIZE(size + DAEMON_HEADER_SIZE);
    heap_daemon_t* result = 0;
    
    if(real_size >= 0x1000){
        panic("summon: Can't allocate more than 0x1000");
    }

    uint16_t index = real_size / 0x10;
    if (!deamon_cache[index].next){
        result = (heap_daemon_t*)wildernes;
        wildernes += real_size;
        result->allocated = 1;
        if (wildernes > heap_end) panic("summon: Heap limit reached");
    }
    else{
        result = deamon_cache[index].next;
        deamon_cache[index].next = result->next;
        result->allocated = 1;
    }
    result->size = real_size;
    return &result->mem;
}

void* summon_aligned(uint32_t size, uint64_t alignment){
    if (alignment & 0xf)
        panic("summon_aligned: alignment is required to be 16 bit alligned");

    uint32_t real_size = DAEMON_SIZE(size);
    heap_daemon_t* cursor = &deamon_cache[HEAP_CACHE_INDEX(real_size)];
    heap_daemon_t* prev = cursor;
    while ((cursor = cursor->next) != NULL){
         if ( !(((uint64_t)cursor + DAEMON_HEADER_SIZE) & (alignment - 1)) ){
            prev->next = cursor->next;
            memset(&cursor->mem, 0x0, real_size - DAEMON_HEADER_SIZE);
            return &cursor->mem;
         }
         prev = prev->next;
    }

    if ( ((uint64_t)wildernes + DAEMON_HEADER_SIZE) & (alignment - 1))
    {
        char* old_wilderness = wildernes;
        wildernes = (char *)( ( ((uint64_t)wildernes + (alignment - 1)) & ~(alignment - 1) ) - DAEMON_HEADER_SIZE);
        uint32_t drop_size = DAEMON_SIZE( (uint32_t)(wildernes - old_wilderness) );
        ((heap_daemon_t *)old_wilderness)->size = drop_size;
        exorcise((char*)old_wilderness + DAEMON_HEADER_SIZE);
    }
    return summon_from_wilderness(size);
}

void exorcise(void* ptr){
    heap_daemon_t* daemon = (heap_daemon_t*)((uint64_t)ptr - DAEMON_HEADER_SIZE);
    assert(daemon->size <= 0x1000 && !(daemon->size & 0xf));

    uint32_t index = HEAP_CACHE_INDEX(daemon->size);
    daemon->next = deamon_cache[index].next;
    deamon_cache[index].next = daemon;
    daemon->allocated = 0;
}