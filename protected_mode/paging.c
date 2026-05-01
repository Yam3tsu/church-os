#include <paging.h>
#include "protected_allocator.h"

PageMapLevel4Entry pml4[512] = {0};

static uint64_t get_entry_base(uint64_t table, PAGE_TABLE_LEVEL level){
    if (PAGE_TABLE_PAGE_SIZE(table)){
        switch (level)
        {
        case PML4:
            panic("PML4 can't have PS bit set!");
            break;
        case PDPT:
            return table & PDPT_SP_BASE_MASK;
            break;
        case PDT:
            return table & PDT_SP_BASE_MASK;
            break;
        case PT:
            return table & PT_BASE_MASK;
            break;
        default:
            return -1;
            break;
        }
    }
    else
        return table & PT_BASE_MASK;
}

static void pml4_entry_init(PageMapLevel4Entry* pml4_entry, PAGE_FLAGS flags, char xd){
    assert(!PAGE_TABLE_PRESENT(*pml4_entry) && !PAGE_TABLE_PAGE_SIZE(*pml4_entry));
    *pml4_entry = 0 | flags | (((uint64_t)xd & 1) << 63);

    if ((uint32_t)wilderness & 0xfff != 0)
        wilderness = (void *)( ((uint32_t)wilderness + 0x1000) & ~0xfff );
    *pml4_entry |= (uint64_t)(uint32_t)palloc(0x1000);
}

static void pdpt_entry_init(PageDirectoryPointerTableEntry* entry, PAGE_FLAGS flags, char xd){
    *entry = 0 | flags | (((uint64_t)xd & 1) << 63);
    if (!(flags & SIZED_PAGE)){
        if ((uint32_t)wilderness & 0xfff != 0)
            wilderness = (void *)( ((uint32_t)wilderness + 0x1000) & ~0xfff );
        *entry |= (uint64_t)(uint32_t)palloc(0x1000);
    }
}

static void map_page_directory_pointer(uint64_t physical_address, uint64_t virtual_address, PAGE_FLAGS flags, char xd){
    uint64_t high_bits = virtual_address & 0xffff800000000000;
    assert(high_bits == 0ULL || high_bits == 0xffff000000000000ULL);
    assert(virtual_address & LARGE_MASK == 0 && physical_address & LARGE_MASK == 0 && flags & SIZED_PAGE);

    short pml4_index = PLM4_INDEX(virtual_address);
    short pdpt_index = PDPT_INDEX(virtual_address);

    PageMapLevel4Entry* pml4_entry = &pml4[pml4_index];
    if ((*pml4_entry & PRESENT) == 0){
        pml4_entry_init(pml4_entry, flags & ~SIZED_PAGE, xd);
    }
    PageDirectoryPointerTableEntry* pdpt_table = (PageDirectoryPointerTableEntry *)(uint32_t)(get_entry_base(*pml4_entry, PML4));
    PageDirectoryPointerTableEntry* pdpt_entry = &pdpt_table[pdpt_index];
    
    assert(PAGE_TABLE_PRESENT(*pdpt_entry) == 0);
    pdpt_entry_init(pdpt_entry, flags, xd);
    *pdpt_entry |= physical_address;


}

static void map_page_directory(uint64_t physical_address, uint64_t virtual_address, PAGE_FLAGS flags, char xd){

}

static void map_page_table(uint64_t physical_address, uint64_t virtual_address, PAGE_FLAGS flags, char xd){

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
        break;
    }
}

void unmap_page(uint64_t virtual_address){}