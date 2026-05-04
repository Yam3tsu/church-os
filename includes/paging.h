#ifndef PAGING
#define PAGING

#include <globals.h>

#define LARGE_MASK (0x40000000-1)
#define MEDIUM_MASK (0x200000-1)
#define SMALL_MASK (0x1000-1)

#define PAGE_TABLE_ENTRIES 512ULL
#define PAGE_TABLE_ENTRIES_MASK (PAGE_TABLE_ENTRIES - 1ULL)

#define PAGE_TABLE_BASE_BITS 52
#define PAGE_TABLE_BASE_MASK ((0x1ULL << PAGE_TABLE_BASE_BITS) - 1ULL)

#define PT_BASE_UNUSED_BITS (12)
#define PT_BASE_MASK ( PAGE_TABLE_BASE_MASK & ~((0x1ULL << PT_BASE_UNUSED_BITS) - 1))

#define PDT_SP_BASE_UNUSED_BITS (PT_BASE_UNUSED_BITS + 9)
#define PDT_SP_BASE_MASK ( PAGE_TABLE_BASE_MASK & ~((0x1ULL << PDT_SP_BASE_UNUSED_BITS) - 1) )

#define PDPT_SP_BASE_UNUSED_BITS (PDT_SP_BASE_UNUSED_BITS + 9)
#define PDPT_SP_BASE_MASK ( PAGE_TABLE_BASE_MASK & ~((0x1ULL << PDPT_SP_BASE_UNUSED_BITS) - 1) )

#define PLM4_INDEX(address) ( ((address) >> 39) & PAGE_TABLE_ENTRIES_MASK )
#define PDPT_INDEX(address) ( ((address) >> 30) & PAGE_TABLE_ENTRIES_MASK )
#define PDT_INDEX(address) ( ((address) >> 21) & PAGE_TABLE_ENTRIES_MASK )
#define PT_INDEX(address) ( ((address) >> 12) & PAGE_TABLE_ENTRIES_MASK )

#define PAGE_TABLE_PRESENT(table) ((table) & 0x1)
#define PAGE_TABLE_READ_WRITE(table) (((table) >> 2) & 0x1 )
#define PAGE_TABLE_USER_SUPERVISOR(table) (((table) >> 3) & 0x1 )
#define PAGE_TABLE_WRITE_THROUGH(table) (((table) >> 4) & 0x1)
#define PAGE_TABLE_ACCESSED(table) (((table) >> 5) & 0x1)
#define PAGE_TABLE_DIRTY(table) (((table) >> 6) & 0x1)
#define PAGE_TABLE_PAGE_SIZE(table) (((table) >> 7) & 0x1)
#define PAGE_TABLE_GLOBAL(table) (((table) >> 8) & 0x1)
#define PAGE_TABLE_XD(table) (((table) >> 63) & (0x1))

#define VIRT_TO_PHYS(virtual_address) ((virtual_address) - 0xffffffff80000000)
#define PHYS_TO_VIRT(physical_address) ((physical_address) + 0xffffffff80000000)

#define PAT_REGISTER 0x277

typedef enum PAGE_SIZE{

    SMALL = 0x1000,        // 0x1000       4 KB
    MEDIUM = 0x200000,     // 0x200000     2 MB
    LARGE = 0x40000000     // 0x40000000   1 GB

} PAGE_SIZE;

typedef enum PAGE_FLAGS{
    PRESENT = 1 << 0,
    READ_WRITE = 1 << 1,
    USER_SUPERVISOR = 1 << 2,
    WRITE_THROUGH = 1 << 3,
    CACHE_DISABLE = 1 << 4,
    ACCESSED = 1 << 5,
    DIRTY = 1 << 6,
    SIZED_PAGE = 1 << 7,
    GLOBAL = 1 << 8,
    PAT_SIZED = 1 << 12
} PAGE_FLAGS;

typedef enum PAGE_TABLE_LEVEL{

    PML4 = 0x3,
    PDPT = 0x2,
    PDT = 0x1,
    PT = 0x0

} PAGE_TABLE_LEVEL;


typedef uint64_t PageTableEntry;
typedef uint64_t PageDirectoryEntry;
typedef uint64_t PageDirectoryPointerTableEntry;
typedef uint64_t PageMapLevel4Entry;

extern PageMapLevel4Entry pml4[512];

extern void map_page(uint64_t physical_address, uint64_t virtual_address, PAGE_SIZE page_size, PAGE_FLAGS flags, char xd);
extern void unmap_page(uint64_t virtual_address);

#endif