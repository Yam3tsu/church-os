#include "pata.h"

__attribute__((section(".boot_text.pata.pata_read")))
void pata_read(uint64_t start_sector, uint16_t sectors_count, void* buffer){

    outb(PATA_DRIVE_REGISTER, 0x40);

    outb(PATA_SECTOR_COUNT_REGISTER, sectors_count >> 8);
    outb(PATA_LBAL_REGISTER, (start_sector >> 24) & 0xff);
    outb(PATA_LBAM_REGISTER, (start_sector >> 32) & 0xff);
    outb(PATA_LBAH_REGISTER, (start_sector >> 40) & 0xff);

    outb(PATA_SECTOR_COUNT_REGISTER, sectors_count & 0xff);
    outb(PATA_LBAL_REGISTER, (start_sector) & 0xff);
    outb(PATA_LBAM_REGISTER, (start_sector >> 8) & 0xff);
    outb(PATA_LBAH_REGISTER, (start_sector >> 16) & 0xff);

    outb(PATA_COMMAND_REGISTER, PATA_READ_COMMAND_48);
    for(int i = 0; i < sectors_count;i++)
    {
        io_wait();

        uint8_t status = 0;
        do{
            status = inb(PATA_STATUS_REGISTER);
            if (status & 0x1) return;
        }while((status & PATA_BSY) || !(status & PATA_DRQ));
        for(int j = 0;j < 512 / 2;j++){
            ((uint16_t *)buffer)[j + (i * 512 / 2)] = inw(PATA_DATA_REGISTER);
        }
    }
}