#include <string.h>

static inline void aligned_memset(void* s, uint8_t set, uint32_t size){
    if (size < 8){
        for (int i = 0;i < size;i++) ((char*)s)[i] = set;
    }
    uint32_t long_aligned_size = size & ~(0x8 - 1);
    uint64_t long_set = (uint64_t)set | (uint64_t)set << 8 | (uint64_t)set << 16 | (uint64_t)set << 24 | \
                        (uint64_t)set << 32 | (uint64_t)set << 40 | (uint64_t)set << 48 | (uint64_t)set << 56;
    for (int i = 0;i < (long_aligned_size / 8);i++) ((uint64_t *)s)[i] = long_set;
    for (int i = long_aligned_size; i < size;i++) ((char*)s)[i] = set; 
} 

void memset(void* s, uint8_t set, uint32_t size){
    char misalignement = (uint64_t)s & (0x8 - 1);
    if (!misalignement || misalignement >= size){
        aligned_memset(s, set, size);
        return;
    }
    int i = 0;
    for (i = 0;i < (0x8 - misalignement);i++)   ((char*)s)[i] = set;
    aligned_memset((char*)s + i, set, size - i);
}