#include "graphics.h"
#include <io.h>
#include <string.h>

vga_mode_information_t* vga_mode_information = (vga_mode_information_t*)VGA_MODE_INFORMATION;
uint16_t graphic_pitch = 0;
uint32_t* graphic_buffer = (uint32_t*)GRAPHIC_BUFFER_ADDRESS;
uint16_t graphic_width = 0;
uint16_t graphic_heigth = 0;

void init_graphic(){
    uint32_t graphic_physical_buffer = vga_mode_information->video_buffer;
    printf("Graphic physical buffer: 0x%x\n", graphic_physical_buffer);
    graphic_pitch = vga_mode_information->bytes_per_scan / 4;
    graphic_width = vga_mode_information->width;
    graphic_heigth = vga_mode_information->heigth;

    uint64_t pat = read_msr(PAT_REGISTER);
    pat = (pat & ~0xff00000000) | (1ULL << 32);
    write_msr(PAT_REGISTER, pat);

    map_page((uint64_t)graphic_physical_buffer, GRAPHIC_BUFFER_ADDRESS, MEDIUM, PRESENT | READ_WRITE | GLOBAL | SIZED_PAGE | USER_SUPERVISOR | PAT_SIZED, 0x0);
    map_page((uint64_t)graphic_physical_buffer + MEDIUM, GRAPHIC_BUFFER_ADDRESS + MEDIUM, MEDIUM, PRESENT | READ_WRITE | GLOBAL | SIZED_PAGE | USER_SUPERVISOR | PAT_SIZED, 0x0);
}

void put_pixel(uint32_t rgb, uint32_t x, uint32_t y){
    graphic_buffer[x + y * graphic_pitch] = rgb;
}

void put_block(uint32_t rgb, uint32_t x, uint32_t y, uint32_t width, uint32_t heigth){
    for (int i = 0;i < heigth;i++){
        uint32_t* raw = &graphic_buffer[x + (y + i) * graphic_pitch];
        for (int j = 0;j < width;j++){
            raw[j] = rgb;
        }
    }
}