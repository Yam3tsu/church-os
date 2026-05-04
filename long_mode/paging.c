#include <paging.h>
#include "summon.h"

PageMapLevel4Entry pml4[512] __attribute__((aligned(0x1000))) = {0};

static inline void flush(uint64_t virtual_address){
    __asm__ volatile(
        "invlpg (%0);"
        :
        : "r"(virtual_address)
        : "memory"
    );
}

static uint64_t get_entry_base(uint64_t table, PAGE_TABLE_LEVEL level){
    if (!PAGE_TABLE_PAGE_SIZE(table))
        return PHYS_TO_VIRT(table & PT_BASE_MASK);
    switch (level)
    {
        case PML4:
            panic("PML4 can't have PS bit set!");
            break;
        case PDPT:
            return PHYS_TO_VIRT(table & PDPT_SP_BASE_MASK);
            break;
        case PDT:
            return PHYS_TO_VIRT(table & PDT_SP_BASE_MASK);
            break;
        case PT:
            return PHYS_TO_VIRT(table & PT_BASE_MASK);
            break;
        default:
            return -1;
            break;
    }
}

static void pml4_entry_init(PageMapLevel4Entry* pml4_entry, PAGE_FLAGS flags, char xd){
    assert(!PAGE_TABLE_PRESENT(*pml4_entry) && !PAGE_TABLE_PAGE_SIZE(*pml4_entry));
    *pml4_entry = 0 | flags | (((uint64_t)xd & 1) << 63);
    *pml4_entry |= VIRT_TO_PHYS((uint64_t)summon_aligned(0x1000, 0x1000));
}

static void pdpt_entry_init(PageDirectoryPointerTableEntry* entry, PAGE_FLAGS flags, char xd){
    *entry = 0 | flags | (((uint64_t)xd & 1) << 63);
    if (!(flags & SIZED_PAGE)){
        *entry |= VIRT_TO_PHYS((uint64_t)summon_aligned(0x1000, 0x1000));
    }
}

static void pdt_entry_init(PageDirectoryEntry* entry, PAGE_FLAGS flags, char xd){
    *entry = 0 | flags | (((uint64_t)xd & 1) << 63);
    if (!(flags & SIZED_PAGE)){
        *entry |= VIRT_TO_PHYS((uint64_t)summon_aligned(0x1000, 0x1000));
    }
}

static void pt_entry_delete(PageTableEntry* entry){
    *entry = 0;
}

static void pt_delete(PageTableEntry* pt){
    for (int i = 0;i < PAGE_TABLE_ENTRIES;i++){
        if (pt[i] != 0) pt_entry_delete(&pt[i]);
    }
    exorcise(pt);
}

static void pdt_entry_delete(PageDirectoryEntry* entry){
    if (PAGE_TABLE_PAGE_SIZE(*entry)){
        *entry = 0;
        return;
    }
    PageTableEntry* pt = (PageTableEntry*)get_entry_base(*entry, PDT);
    pt_delete(pt);
    *entry = 0;
}

static void pdt_delete(PageDirectoryEntry* pdt){
    for (int i = 0;i < PAGE_TABLE_ENTRIES;i++){
        if (pdt[i] != 0) pt_entry_delete(&pdt[i]);
    }
    exorcise(pdt);
}

static void pdpt_entry_delete(PageDirectoryPointerTableEntry* entry){
    if (PAGE_TABLE_PAGE_SIZE(*entry)){
        *entry = 0;
        return;
    }
    PageDirectoryEntry* pdt = (PageDirectoryEntry*)get_entry_base(*entry, PDPT);
    pdt_delete(pdt);
}

static void pdpt_delete(PageDirectoryPointerTableEntry* pdpt){
    for (int i = 0;i < PAGE_TABLE_ENTRIES;i++){
        if (pdpt[i] != 0) pdpt_entry_delete(&pdpt[i]);
    }
    exorcise(pdpt);
}

static inline char is_valid_vaddress(uint64_t virtual_address){
    uint64_t high_bits = virtual_address >> 47;
    return (high_bits == 0 || high_bits == 0x1ffff);
}

static void map_page_directory_pointer(uint64_t physical_address, uint64_t virtual_address, PAGE_FLAGS flags, char xd){
    assert(is_valid_vaddress(virtual_address));
    assert((virtual_address & LARGE_MASK) == 0 && (physical_address & LARGE_MASK) == 0 && flags & SIZED_PAGE);
    
    uint16_t pml4_index = PLM4_INDEX(virtual_address);
    uint16_t pdpt_index = PDPT_INDEX(virtual_address);

    PageMapLevel4Entry* pml4_entry = &pml4[pml4_index];
    if ((*pml4_entry & PRESENT) == 0){
        pml4_entry_init(pml4_entry, flags & ~SIZED_PAGE & ~PAT_SIZED | READ_WRITE | USER_SUPERVISOR, xd);
    }
    PageDirectoryPointerTableEntry* pdpt_table = (PageDirectoryPointerTableEntry *)(get_entry_base(*pml4_entry, PML4));
    PageDirectoryPointerTableEntry* pdpt_entry = &pdpt_table[pdpt_index];
    
    if(PAGE_TABLE_PRESENT(*pdpt_entry)) pdpt_entry_delete(pdpt_entry);
    pdpt_entry_init(pdpt_entry, flags, xd);
    *pdpt_entry |= physical_address;
}

static void map_page_directory(uint64_t physical_address, uint64_t virtual_address, PAGE_FLAGS flags, char xd){
    assert(is_valid_vaddress(virtual_address));
    assert((virtual_address & MEDIUM_MASK) == 0 && (physical_address & MEDIUM_MASK) == 0 && flags & SIZED_PAGE);

    uint16_t pml4_index = PLM4_INDEX(virtual_address);
    uint16_t pdpt_index = PDPT_INDEX(virtual_address);
    uint16_t pdt_index = PDT_INDEX(virtual_address);

    PageMapLevel4Entry* pml4_entry = &pml4[pml4_index];
    if ((*pml4_entry & PRESENT) == 0){
        pml4_entry_init(pml4_entry, flags & ~SIZED_PAGE & ~PAT_SIZED | READ_WRITE | USER_SUPERVISOR, xd);
    }
    PageDirectoryPointerTableEntry* pdpt_table = (PageDirectoryPointerTableEntry *)(get_entry_base(*pml4_entry, PML4));
    PageDirectoryPointerTableEntry* pdpt_entry = &pdpt_table[pdpt_index];
    if(PAGE_TABLE_PRESENT(*pdpt_entry) == 0)
        pdpt_entry_init(pdpt_entry, flags & ~SIZED_PAGE & ~PAT_SIZED | READ_WRITE | USER_SUPERVISOR, xd);
    
    PageDirectoryEntry* pdt_table = (PageDirectoryEntry*)get_entry_base(*pdpt_entry, PDPT);
    PageDirectoryEntry* pdt_entry = &pdt_table[pdt_index];
    if(PAGE_TABLE_PRESENT(*pdt_entry))  pdt_entry_delete(pdt_entry);
    
    pdt_entry_init(pdt_entry, flags, xd);
    *pdt_entry |= physical_address;
}

static void map_page_table(uint64_t physical_address, uint64_t virtual_address, PAGE_FLAGS flags, char xd){
    assert(is_valid_vaddress(virtual_address));
    assert((virtual_address & SMALL_MASK) == 0 && (physical_address & SMALL_MASK) == 0);

    uint16_t pml4_index = PLM4_INDEX(virtual_address);
    uint16_t pdpt_index = PDPT_INDEX(virtual_address);
    uint16_t pdt_index = PDT_INDEX(virtual_address);
    uint16_t pt_index = PT_INDEX(virtual_address);

    PageMapLevel4Entry* pml4_entry = &pml4[pml4_index];
    if ((*pml4_entry & PRESENT) == 0)
        pml4_entry_init(pml4_entry, flags & ~SIZED_PAGE & ~PAT_SIZED | READ_WRITE | USER_SUPERVISOR, xd);
    
    PageDirectoryPointerTableEntry* pdpt_table = (PageDirectoryPointerTableEntry *)(get_entry_base(*pml4_entry, PML4));
    PageDirectoryPointerTableEntry* pdpt_entry = &pdpt_table[pdpt_index];
    if(PAGE_TABLE_PRESENT(*pdpt_entry) == 0)
        pdpt_entry_init(pdpt_entry, flags & ~SIZED_PAGE & ~PAT_SIZED | READ_WRITE | USER_SUPERVISOR, xd);
    
    PageDirectoryEntry* pdt_table = (PageDirectoryEntry*)get_entry_base(*pdpt_entry, PDPT);
    PageDirectoryEntry* pdt_entry = &pdt_table[pdt_index];
    if(PAGE_TABLE_PAGE_SIZE(*pdt_entry) == 0)
        pdt_entry_init(pdt_entry, flags & ~SIZED_PAGE & ~PAT_SIZED | READ_WRITE | USER_SUPERVISOR, xd);

    PageTableEntry* pt = (PageTableEntry*)get_entry_base(*pdt_entry, PT);
    PageTableEntry* pt_entry = &pt[pt_index];
    if(PAGE_TABLE_PRESENT(*pt_entry)) pt_entry_delete(pt_entry);
    *pt_entry = physical_address | flags | ( ((uint64_t)xd & 1) << 63);
}


void map_page(uint64_t physical_address, uint64_t virtual_address, PAGE_SIZE page_size, PAGE_FLAGS flags, char xd){
    switch (page_size)
    {
    case SMALL:
        map_page_table(physical_address, virtual_address, flags, xd);
        break;
    
    case MEDIUM:
        map_page_directory(physical_address, virtual_address, flags, xd);
        break;
    
    case LARGE:
        map_page_directory_pointer(physical_address, virtual_address, flags, xd);
        break;
    
    default:
        panic("Can't map pages of size different from 0x1000, 0x400000, 0x40000000!");
        break;
    }
    flush(virtual_address);
}


void unmap_page(uint64_t virtual_address){
    uint16_t pml4_index = PLM4_INDEX(virtual_address);
    uint16_t pdpt_index = PDPT_INDEX(virtual_address);
    uint16_t pdt_index = PDT_INDEX(virtual_address);
    uint16_t pt_index = PT_INDEX(virtual_address);

    PageMapLevel4Entry* pml4_entry = &pml4[pml4_index];
    assert(PAGE_TABLE_PRESENT(*pml4_entry));
    PageDirectoryPointerTableEntry* pdpt = (PageDirectoryPointerTableEntry*)get_entry_base(*pml4_entry, PML4);
    PageDirectoryPointerTableEntry* pdpt_entry = &pdpt[pdpt_index];
    assert(PAGE_TABLE_PRESENT(*pdpt_entry));
    if (PAGE_TABLE_PAGE_SIZE(*pdpt_entry)){
        *pdpt_entry &= ~PRESENT;
        flush(virtual_address);
        return;
    }

    PageDirectoryEntry* pdt = (PageDirectoryEntry*)get_entry_base(*pdpt_entry, PDPT);
    PageDirectoryEntry* pdt_entry = &pdt[pdt_index];
    assert(PAGE_TABLE_PRESENT(*pdt_entry));
    if (PAGE_TABLE_PAGE_SIZE(*pdt_entry)){
        *pdt_entry &= ~PRESENT;
        flush(virtual_address);
        return;
    }

    PageTableEntry* pt = (PageTableEntry*)get_entry_base(*pdt_entry, PDT);
    PageTableEntry* pt_entry = &pt[pt_index];
    assert(PAGE_TABLE_PRESENT(*pt_entry));
    *pt_entry &= ~PRESENT;
    flush(virtual_address);
}