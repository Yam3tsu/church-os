#ifndef PATA
#define PATA

#include <globals.h>

#define PATA_PRIMARY_BUS 0x1f0

#define PATA_DATA_REGISTER PATA_PRIMARY_BUS
#define PATA_ERROR_REGISTER PATA_PRIMARY_BUS + 1
#define PATA_FEATURES_REGISTER PATA_PRIMARY_BUS + 1
#define PATA_SECTOR_COUNT_REGISTER PATA_PRIMARY_BUS + 2
#define PATA_LBAL_REGISTER PATA_PRIMARY_BUS + 3
#define PATA_LBAM_REGISTER PATA_PRIMARY_BUS + 4
#define PATA_LBAH_REGISTER PATA_PRIMARY_BUS + 5
#define PATA_DRIVE_REGISTER PATA_PRIMARY_BUS + 6
#define PATA_STATUS_REGISTER PATA_PRIMARY_BUS + 7
#define PATA_COMMAND_REGISTER PATA_PRIMARY_BUS + 7

#define PATA_BSY 0x80
#define PATA_DRQ 0x8

#define PATA_READ_COMMAND_48 0x24

#define REAL_MODE_SECTORS 0x3
#define PROTECTED_MODE_SECTORS 0x7

#define SECTOR_SIZE 0x200

extern uint8_t _kernel_start;
extern uint8_t _kernel_end;
extern uint8_t _boot_start;
extern uint8_t _boot_end;

extern uint32_t kernel_last_sector;

extern void pata_read(uint64_t start_sector, uint16_t sectors_count, void* buffer, uint32_t size);
extern void load_kernel();

#endif