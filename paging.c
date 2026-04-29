#include "paging.h"
#include "protected_allocator.h"

PageMapLevel4Entry plm4[512] = {0};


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

void plm4_entry_init(PageMapLevel4Entry* plm4_entry, PAGE_FLAGS flags, char xd){
    plm4_entry->bits.flags_bit.present = (flags & PRESENT) ? 1 : 0;
    plm4_entry->bits.flags_bit.rw = (flags & READ_WRITE) ? 1 : 0;
    plm4_entry->bits.flags_bit.us = (flags & USER_SUPERVISOR) ? 1 : 0;
    plm4_entry->bits.flags_bit.pwt = (flags & WRITE_THROUGH) ? 1 : 0;
    plm4_entry->bits.flags_bit.pcd = (flags & CACHE_DISABLE) ? 1 : 0;
    plm4_entry->bits.flags_bit.A = (flags & ACCESSED) ? 1 : 0;

    plm4_entry->bits.reserved = 0;

    if ((uint32_t)wilderness & 0xfff != 0)
        wilderness = (void *)(((uint32_t)wilderness + 0x1000) & ~0xfff);

    plm4_entry->bits.base = (uint32_t)palloc(0x1000) >> 12;

    plm4_entry->bits.xd = xd;
}

void pdpt_entry_init(PageDirectoryPointerTableEntry* entry, PAGE_FLAGS flags, char xd){
    if (flags & SIZED_PAGE){
        entry->sized.flags_bit.ps = 1;
        entry->sized.flags_bit.present = (flags & PRESENT) ? 1 : 0;
        entry->sized.flags_bit.rw = (flags & READ_WRITE) ? 1 : 0;
        entry->sized.flags_bit.us = (flags & USER_SUPERVISOR) ? 1 : 0;
        entry->sized.flags_bit.pwt = (flags & WRITE_THROUGH) ? 1 : 0;
        entry->sized.flags_bit.pcd = (flags & CACHE_DISABLE) ? 1 : 0;
        entry->sized.flags_bit.A = (flags & ACCESSED) ? 1 : 0;
        entry->sized.flags_bit.D = (flags & DIRTY) ? 1 : 0;
        entry->sized.flags_bit.G = (flags & GLOBAL) ? 1 : 0;
        
        entry->sized.xd = xd;
        
        //  default pages will point to 0x0
        entry->sized.base = 0x0;

    }
    else{
        entry->non_sized.flags_bit.ps = 0;
        entry->non_sized.flags_bit.present = (flags & PRESENT) ? 1 : 0;
        entry->non_sized.flags_bit.rw = (flags & READ_WRITE) ? 1 : 0;
        entry->non_sized.flags_bit.us = (flags & USER_SUPERVISOR) ? 1 : 0;
        entry->non_sized.flags_bit.pwt = (flags & WRITE_THROUGH) ? 1 : 0;
        entry->non_sized.flags_bit.pcd = (flags & CACHE_DISABLE) ? 1 : 0;
        entry->non_sized.flags_bit.A = (flags & ACCESSED) ? 1 : 0;

        entry->non_sized.xd = xd;
        
        entry->non_sized.base = (uint32_t)palloc(0x1000) >> 12;
    }
}

void map_page_directory_pointer(uint64_t physical_address, uint64_t virtual_address, PAGE_FLAGS flags, char xd){
    uint64_t high_bits = virtual_address & 0xffff000000000000;
    assert(high_bits == 0ULL || high_bits == 0xffff000000000000ULL);
    assert(virtual_address & LARGE_MASK == 0);
    assert(flags & SIZED_PAGE);

    short plm4_index = PLM4_INDEX(virtual_address);
    short pdpt_index = PDPT_INDEX(virtual_address);

    PageMapLevel4Entry* plm4_entry = &plm4[plm4_index];

    if (plm4_entry->bits.flags_bit.present == 0){
        plm4_entry_init(plm4_entry, flags, xd);
    }
    PageDirectoryPointerTableEntry* pdpt_table = (PageDirectoryPointerTableEntry *)(uint32_t)(plm4_entry->bits.base << 12);
    PageDirectoryPointerTableEntry* pdpt_entry = &pdpt_table[pdpt_index];
    
    assert(pdpt_entry->sized.flags_bit.present == 0);
    pdpt_entry_init(pdpt_entry, flags, xd);
    pdpt_entry->sized.base = physical_address >> 30;


}

void map_page_directory(uint64_t physical_address, uint64_t virtual_address, PAGE_FLAGS flags, char xd){

}

void map_page_table(uint64_t physical_address, uint64_t virtual_address, PAGE_FLAGS flags, char xd){

}