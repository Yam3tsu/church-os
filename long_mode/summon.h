/*

This is the dynamic allocator of Church OS

For now this is only a sketch and it will not support allocations of more than 4096 bytes

Enjoy!

*/

#ifndef SUMMON
#define SUMMON

#include <globals.h>

#define HEAP_SIZE 0x10000
#define DAEMON_SIZE(size) ( ((size) + 0xf) & ~0xf )
#define HEAP_CACHE_INDEX(size) ( DAEMON_SIZE(size) / 0x10 )
#define DAEMON_HEADER_SIZE 0x8


extern char heap[HEAP_SIZE];
extern char* wilderness;
extern char* heap_end;

typedef struct heap_daemon heap_daemon_t;

struct heap_daemon{
    uint32_t size;
    char allocated;
    union{
        heap_daemon_t* next;
        char mem[8];
    };
};

extern heap_daemon_t deamon_cache[0x100];

extern void* summon(uint32_t size);
extern void* summon_aligned(uint32_t size, uint64_t mask);
extern void exorcise(void* ptr);
extern void init_summon();

#endif