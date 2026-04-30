#ifndef PAGING
#define PAGING

#include "globals.h"

#define LARGE_MASK (0x40000000-1)
#define MEDIUM_MASK (0x400000-1)
#define SMALL_MASK (0x1000-1)

#define PAGE_TABLE_ENTRIES 512
#define PAGE_TABLE_ENTRIES_MASK (PAGE_TABLE_ENTRIES - 1)

#define PAGE_TABLE_BASE_BITS 52
#define PAGE_TABLE_BASE_MASK ((0x1ULL << PAGE_TABLE_BASE_BITS) - 1)

#define PT_BASE_UNUSED_BITS (12)
#define PT_BASE_MASK ( PAGE_TABLE_BASE_MASK & ~((0x1 << PT_BASE_UNUSED_BITS) - 1))

#define PDT_SP_BASE_UNUSED_BITS (PT_BASE_UNUSED_BITS + 9)
#define PDT_SP_BASE_MASK ( PAGE_TABLE_BASE_MASK & ~((0x1 << PDT_SP_BASE_UNUSED_BITS) - 1) )

#define PDPT_SP_BASE_UNUSED_BITS (PDT_SP_BASE_UNUSED_BITS + 9)
#define PDPT_SP_BASE_MASK ( PAGE_TABLE_BASE_MASK & ~((0x1 << PDPT_SP_BASE_UNUSED_BITS) - 1) )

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




typedef enum PAGE_SIZE{

    SMALL = 0x1,        // 0x1000       4 KB
    MEDIUM = 0x2, // 0x400000     4 MB
    LARGE = 0x3       // 0x40000000   1 GB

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
    GLOBAL = 1 << 8
} PAGE_FLAGS;

typedef enum PAGE_TABLE_LEVEL{

    PML4 = 0x3,
    PDPT = 0x2,
    PDT = 0x1,
    PT = 0x0

} PAGE_TABLE_LEVEL;

typedef union PageTableEntry {
    struct{
        union{
            struct{
                uint64_t present : 1;
                uint64_t rw : 1;
                uint64_t us : 1;
                uint64_t pwt : 1;
                uint64_t pcd : 1;
                uint64_t A : 1;
                uint64_t D : 1;
                uint64_t pat : 1;
                uint64_t G : 1;
            } flags_bit;

            uint64_t flags : 9;
        };
        uint64_t avaiable : 3;
        uint64_t base : 40;
        uint64_t avaiable_2 : 7;
        uint64_t protection_key : 4;
        uint64_t xd : 1;
    }bits;

    uint64_t raw;
} PageTableEntry;

typedef union PageDirectoryEntry {
    struct{
        union{
            struct{
                uint64_t present : 1;
                uint64_t rw : 1;
                uint64_t us : 1;
                uint64_t pwt : 1;
                uint64_t pcd : 1;
                uint64_t A : 1;
                uint64_t avaiable : 1;
                uint64_t ps : 1;
            } flags_bit;

            uint64_t flags : 8;
        };
        uint64_t avaiable_2 : 4;
        uint64_t base : 40;
        uint64_t avaiable_3 : 11;
        uint64_t xd : 1;
    }non_sized;

    struct{
        union{
            struct{
                uint64_t present : 1;
                uint64_t rw : 1;
                uint64_t us : 1;
                uint64_t pwt : 1;
                uint64_t pcd : 1;
                uint64_t A : 1;
                uint64_t D : 1;
                uint64_t ps : 1;
                uint64_t G : 1;
            } flags_bit;

            uint64_t flags : 9;
        };
        uint64_t avaiable : 3;
        uint64_t pat : 1;
        uint64_t reserved : 8;
        uint64_t base : 31;
        uint64_t avaiable_2 : 7;
        uint64_t protection_key : 4;
        uint64_t xd : 1;
    }sized;

    uint64_t raw;
} PageDirectoryEntry;


typedef uint64_t PageDirectoryPointerTableEntry;
typedef uint64_t PageMapLevel4Entry;

extern PageMapLevel4Entry pml4[512];

extern void plm4_entry_init(PageMapLevel4Entry* plm4_entry, PAGE_FLAGS flags, char xd);
extern void pdpt_entry_init(PageDirectoryPointerTableEntry* entry, PAGE_FLAGS flags, char xd);

extern void map_page(uint64_t physical_address, uint64_t virtual_address, PAGE_SIZE page_size, PAGE_FLAGS flags, char xd);

extern void map_page_table(uint64_t physical_address, uint64_t virtual_address, PAGE_FLAGS flags, char xd);
extern void map_page_directory(uint64_t physical_address, uint64_t virtual_address, PAGE_FLAGS flags, char xd);
extern void map_page_directory_pointer(uint64_t physical_address, uint64_t virtual_address, PAGE_FLAGS flags, char xd);

#endif